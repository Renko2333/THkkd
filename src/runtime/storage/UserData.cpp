#include "runtime/storage/UserData.hpp"
#include "core/frontend/SaveData.hpp"
#include "runtime/replay/Replay.hpp"
#include "miniz.h"
#include <algorithm>
#include <array>
#include <fstream>
#include <set>

namespace thkkd {
namespace {
namespace fs = std::filesystem;
using kaikeidou::SaveData;
using kaikeidou::save_names;
using kaikeidou::ReplayFormat;
constexpr unsigned max_entries = 4096;
constexpr std::uint64_t max_archive = 512u << 20;
constexpr std::array<std::size_t, 5> lengths{
    sizeof(SaveData::bindings) + sizeof(SaveData::options) + sizeof(SaveData::progress),
    sizeof(SaveData::scores), sizeof(SaveData::extra_scores),
    sizeof(SaveData::spells), sizeof(SaveData::extra_spells)
};

std::string lower(std::string_view text) {
    std::string s(text);
    for (auto& c : s) if (c >= 'A' && c <= 'Z') c += 'a' - 'A';
    return s;
}

bool safe_name(std::string_view name) {
    if (name.empty() || name.size() > 240 || name.front() == '.' || name.back() == ' ' ||
        name.find_first_of("\\/:*?\"<>|") != std::string_view::npos) return false;
    return std::none_of(name.begin(), name.end(), [](unsigned char c) { return c < 32; });
}

bool valid_data(std::string_view name, const fs::path& path, std::vector<std::string>* legacy = nullptr) {
    std::error_code ec;
    const auto size = fs::file_size(path, ec);
    if (ec) return false;
    if (UserData::is_replay(name)) {
        const auto file = path.u8string();
        const auto format = kaikeidou::describe_replay(file).format;
        if (format == ReplayFormat::Legacy && legacy) legacy->emplace_back(name);
        if (format == ReplayFormat::Legacy || format == ReplayFormat::OldTouch) return true;
        kaikeidou::ReplayData data;
        return format == ReplayFormat::Current && kaikeidou::load_replay(file,data);
    }
    if (name == "config.txt") {
        if (!size || size > 64) return false;
        std::ifstream file(path, std::ios::binary);
        std::string s(size, '\0');
        return file.read(s.data(), s.size()) && s.find_first_not_of("0123456789\r\n") == std::string::npos;
    }
    const auto it = std::find(save_names.begin(), save_names.end(), name);
    if (it == save_names.end() || size != lengths[it - save_names.begin()]) return false;
    if (it != save_names.begin()) return true;
    decltype(SaveData::bindings) bindings;
    std::ifstream file(path, std::ios::binary);
    return file.read(reinterpret_cast<char*>(bindings.data()), sizeof(bindings)) &&
           std::all_of(bindings.begin(), bindings.end(), [](auto key) { return key < 16; });
}

struct ZipReader {
    mz_zip_archive zip{};
    ~ZipReader() { mz_zip_reader_end(&zip); }
};

class Import {
    fs::path root_, stage_;
    std::vector<std::string> names_;
    std::set<std::string> seen_;
    std::uint64_t total_ = 0;

    bool prepare(std::string name, std::uint64_t bytes, fs::path& path) {
        if (UserData::is_replay(name)) {
            if (bytes > kaikeidou::maxReplayBytes) return false;
        } else {
            name = lower(name);
            if (name != "config.txt" && std::find(save_names.begin(), save_names.end(), name) == save_names.end()) return false;
            if (bytes > SaveData::byte_count) return false;
        }
        if (bytes > max_archive - total_ || !seen_.insert(lower(name)).second) return false;
        total_ += bytes;
        names_.push_back(name);
        path = stage_ / fs::u8path(name);
        std::error_code ec;
        fs::create_directories(path.parent_path(), ec);
        return !ec;
    }

public:
    explicit Import(fs::path root) : root_(std::move(root)), stage_(root_ / ".import") {}
    ~Import() {
        std::error_code ec;
        fs::remove_all(stage_, ec);
    }

    bool extract(const std::string& source) {
        ZipReader reader;
        auto* zip = &reader.zip;
        if (!mz_zip_reader_init_file(zip, source.c_str(), 0)) return false;
        const auto count = mz_zip_reader_get_num_files(zip);
        if (count > max_entries) return false;
        for (mz_uint i = 0; i < count; ++i) {
            mz_zip_archive_file_stat st{};
            if (!mz_zip_reader_file_stat(zip, i, &st)) return false;
            if (st.m_is_directory) continue;
            std::string name(st.m_filename);
            std::replace(name.begin(), name.end(), '\\', '/');
            fs::path out;
            if (!prepare(name, st.m_uncomp_size, out) ||
                !mz_zip_reader_extract_to_file(zip, i, out.u8string().c_str(), 0)) return false;
        }
        return true;
    }

    bool stage(const std::string& source) {
        const auto path = fs::u8path(source);
        std::error_code ec;
        const auto size = fs::file_size(path, ec);
        fs::path out;
        return !ec && prepare(path.filename().u8string(), size, out) &&
               fs::copy_file(path, out, fs::copy_options::overwrite_existing, ec);
    }

    std::string commit(std::vector<std::string>& legacy) {
        if (names_.empty()) return "未找到存档或录像";
        for (const auto& name : names_) {
            if (!valid_data(name, stage_ / fs::u8path(name), &legacy)) return "文件格式或校验无效：" + name;
        }
        std::error_code ec;
        std::vector<fs::path> applied;
        for (const auto& name : names_) {
            const auto rel = fs::u8path(name);
            const auto dest = root_ / rel;
            const auto prev = stage_ / ".previous" / rel;
            fs::create_directories(dest.parent_path(), ec);
            if (ec) break;
            if (fs::exists(dest, ec)) {
                fs::create_directories(prev.parent_path(), ec);
                if (ec) break;
                fs::rename(dest, prev, ec);
            }
            if (ec) break;
            applied.push_back(rel);
            fs::rename(stage_ / rel, dest, ec);
            if (ec) break;
        }
        if (!ec) return {};
        const bool full = ec == std::errc::no_space_on_device;
        for (const auto& rel : applied) {
            fs::remove(root_ / rel, ec);
            const auto prev = stage_ / ".previous" / rel;
            if (fs::exists(prev, ec)) fs::rename(prev, root_ / rel, ec);
        }
        return full ? "可用空间不足，无法写入存档" : "无法写入存档，请检查文件占用和目录权限";
    }
};
}

bool UserData::is_replay(std::string_view name) {
    if (name.substr(0, 7) != "replay/") return false;
    name.remove_prefix(7);
    if (name.substr(0, 7) == "import/") name.remove_prefix(7);
    return name.size() > 4 && safe_name(name) && lower(name.substr(name.size() - 4)) == ".rpy";
}

std::vector<std::string> UserData::replays() const {
    std::vector<std::string> result;
    std::error_code ec;
    for (const char* dir : {"replay", "replay/import"}) {
        fs::directory_iterator it(root_ / dir, ec), end;
        for (; it != end; it.increment(ec)) {
            if (!fs::is_regular_file(it->symlink_status(ec))) continue;
            auto name = it->path().lexically_relative(root_).generic_u8string();
            if (is_replay(name)) result.push_back(std::move(name));
        }
    }
    std::sort(result.begin(), result.end());
    return result;
}

std::string UserData::export_zip(const std::string& output, unsigned& skipped) const {
    skipped = 0;
    std::vector<std::string> names;
    std::error_code ec;
    for (auto name : save_names) if (fs::is_regular_file(root_ / name, ec)) names.emplace_back(name);
    if (fs::is_regular_file(root_ / "config.txt", ec)) names.emplace_back("config.txt");
    for (const auto& name : names) {
        if (!valid_data(name, root_ / fs::u8path(name))) return "文件格式或校验无效：" + name;
    }
    for (auto& name : replays()) {
        if (valid_data(name, root_ / fs::u8path(name))) names.push_back(std::move(name));
        else ++skipped;
    }
    if (names.empty()) return "还没有可导出的有效存档或录像";
    if (names.size() > max_entries) return "存档与录像数量超过 ZIP 导入上限";
    std::uint64_t remaining = max_archive;
    for (const auto& name : names) {
        const auto size = fs::file_size(root_ / fs::u8path(name),ec);
        if (ec || size > remaining) return "存档与录像超过 ZIP 导入容量";
        remaining -= size;
    }
    mz_zip_archive zip{};
    if (!mz_zip_writer_init_file(&zip, output.c_str(), 0)) return "无法创建存档包";
    bool ok = true;
    for (const auto& name : names) {
        const auto path = root_ / fs::u8path(name);
        if (!mz_zip_writer_add_file(&zip, name.c_str(), path.u8string().c_str(), nullptr, 0, MZ_BEST_SPEED)) {
            ok = false;
            break;
        }
    }
    ok = ok && mz_zip_writer_finalize_archive(&zip);
    mz_zip_writer_end(&zip);
    if (ok) return {};
    fs::remove(fs::u8path(output), ec);
    return "无法写入存档包";
}

std::string UserData::import_saves(const std::vector<std::string>& files, std::vector<std::string>& legacy) const {
    legacy.clear();
    Import transaction(root_);
    for (const auto& source : files) {
        if (files.size() == 1 && lower(fs::u8path(source).extension().u8string()) == ".zip") {
            if (!transaction.extract(source)) return "请选择由本游戏导出的存档 ZIP，或选择原版存档文件";
        } else if (!transaction.stage(source)) return "请选择原版存档文件";
    }
    return transaction.commit(legacy);
}

std::string UserData::import_replay(const std::string& source, std::string& relative) const {
    const auto path = fs::u8path(source);
    const auto filename = path.filename().u8string();
    kaikeidou::ReplayData incoming;
    if (!is_replay("replay/import/" + filename)) return "录像文件名无效";
    if (!kaikeidou::load_replay(source,incoming)) {
        if (kaikeidou::describe_replay(source).format == ReplayFormat::OldTouch) return "不支持旧版扩展触控录像";
        return "录像格式或校验无效";
    }
    const auto dir = root_ / "replay" / "import";
    std::error_code ec;
    fs::create_directories(dir, ec);
    if (ec) return "无法创建录像目录";
    std::set<std::string> used;
    bool existingLegacy = false;
    for (const auto& name : replays()) {
        const auto entry = (root_ / fs::u8path(name)).u8string();
        const auto info = kaikeidou::describe_replay(entry);
        if (kaikeidou::same_recording(entry, info, incoming)) {
            if (info.format == ReplayFormat::Current) {
                relative = name;
                return {};
            }
            existingLegacy = true;
        }
        used.insert(lower(name));
    }
    if (existingLegacy) return "该旧版录像已存在，请在 Replay 中选择备份并转换";
    relative = "replay/import/" + filename;
    for (int i=1; used.count(lower(relative)); ++i) {
        relative = "replay/import/" + path.stem().u8string() + " (" + std::to_string(i) + ").rpy";
        if (!is_replay(relative)) return "录像文件名过长";
    }
    const auto dest = root_ / fs::u8path(relative);
    const auto temp = dir / ".incoming";
    if (!fs::copy_file(path,temp,fs::copy_options::overwrite_existing,ec))
        return "无法保存录像，请检查可用空间";
    if (!fs::exists(dest,ec) && !ec) fs::rename(temp,dest,ec);
    else ec = std::make_error_code(std::errc::file_exists);
    if (!ec) return {};
    fs::remove(temp,ec);
    return "无法保存录像";
}
}
