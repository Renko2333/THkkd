#include "native/application/Installation.hpp"
#include "resources/archive/Import.hpp"
#include <fstream>

namespace thkkd {
namespace fs = std::filesystem;

namespace {
fs::path staging(const fs::path& root) { return root / ".thkkd-archives"; }

void discard(const fs::path& directory) {
    std::error_code ec;
    for (const char* name : archive_names) fs::remove(directory / name, ec);
    fs::remove(directory, ec);
}

bool rollback(const fs::path& root, const fs::path& stage) {
    const auto old = stage / "previous";
    std::error_code ec;
    for (const char* name : archive_names) {
        if (!fs::exists(stage / name, ec) && !ec) fs::rename(root / name, stage / name, ec);
        if (ec) return false;
        if (fs::exists(old / name, ec)) fs::rename(old / name, root / name, ec);
        if (ec) return false;
    }
    return fs::remove(old, ec);
}
}

Installation::Installation(fs::path root) : root_(std::move(root)) {}

Installation::~Installation() {
    if (!stage_.empty()) discard(stage_);
}

void Installation::recover(const fs::path& root) {
    const auto stage = staging(root);
    std::error_code ec;
    if (!fs::is_directory(stage, ec)) return;
    if (fs::is_directory(stage / "previous", ec) && !rollback(root, stage)) return;
    discard(stage / "retired");
    discard(stage);
}

std::string Installation::prepare(const std::vector<std::string>& paths, const std::function<bool()>& cancelled,
                                  const std::function<void(int, int)>& progress) {
    std::error_code ec;
    const auto stage = staging(root_);
    if (!fs::create_directories(stage, ec)) return "无法创建临时资源目录";
    stage_ = stage;
    std::array<std::ofstream, archive_names.size()> files;
    for (unsigned i = 0; i < files.size(); ++i) {
        files[i].open(stage_ / archive_names[i], std::ios::binary);
        if (!files[i]) return "无法创建资源文件";
    }
    auto write = [&](unsigned i, const std::uint8_t* data, std::size_t size) {
        return files[i].write(reinterpret_cast<const char*>(data), static_cast<std::streamsize>(size)).good();
    };
    auto error = import_archives(paths, write, [&](int done, int total) { progress(done * 80 / total, 100); }, cancelled);
    if (!error.empty()) return error;
    for (auto& file : files) {
        file.close();
        if (!file) return "无法保存原包，请检查剩余空间";
    }
    AssetStore store;
    if (!store.mount(stage_.u8string(), error)) return error;
    error = validate_archives(store, [&](int done, int total) { progress(80 + done * 20 / total, 100); }, cancelled);
    if (!error.empty()) return error;
    return cancelled() ? "已取消" : "";
}

std::string Installation::activate() {
    const auto old = stage_ / "previous";
    const auto retired = stage_ / "retired";
    std::error_code ec;
    if (!fs::create_directory(old, ec)) return "无法创建资源暂存目录";
    for (const char* name : archive_names) {
        const auto dest = root_ / name;
        if (fs::exists(dest, ec)) {
            if (fs::is_regular_file(dest, ec))
                fs::rename(dest, old / name, ec);
            else
                ec = std::make_error_code(std::errc::invalid_argument);
        }
        if (!ec) fs::rename(stage_ / name, dest, ec);
        if (ec) break;
    }
    if (!ec) fs::rename(old, retired, ec);
    if (ec) {
        if (!rollback(root_, stage_)) {
            stage_.clear();
            return "无法恢复原包，请关闭占用文件的程序后重启游戏";
        }
        return "无法替换原包，请检查文件占用和目录权限";
    }
    discard(retired);
    return {};
}
}
