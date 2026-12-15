#include "resources/archive/Import.hpp"
#include "miniz.h"
#include <algorithm>
#include <cstring>

namespace thkkd {
namespace {
constexpr std::uint64_t max_archive_size = 512ull * 1024 * 1024;

std::string file_name(std::string name) {
    name.erase(0, name.find_last_of("/\\") + 1);
    for (char& c : name) if (c >= 'A' && c <= 'Z') c += 'a' - 'A';
    return name;
}

struct Copy {
    const ArchiveWriter& write;
    const ImportProgress& progress;
    const CancelImport& cancelled;
    unsigned index = 0;
    std::uint64_t transferred = 0, total = 0;
    int percent = -1;
    std::string error;

    bool append(const std::uint8_t* bytes, std::size_t count) {
        if (cancelled()) {
            error = "已取消";
            return false;
        }
        if (!write(index, bytes, count)) {
            error = "无法写入原包，请检查剩余空间";
            return false;
        }
        transferred += count;
        const int current = static_cast<int>(transferred * 100 / total);
        if (current != percent) progress(percent = current, 100);
        return true;
    }
};

struct ZipReader {
    ArchiveFile source;
    mz_zip_archive zip{};
    bool open(const std::string& path) {
        if (!source.open(path)) return false;
        zip.m_pIO_opaque = &source;
        zip.m_pRead = [](void* context, mz_uint64 offset, void* buffer, std::size_t count) -> std::size_t {
            const auto file = static_cast<ArchiveFile*>(context);
            return file->read_at(offset, count, static_cast<std::uint8_t*>(buffer)) ? count : 0;
        };
        return mz_zip_reader_init(&zip, source.size(), 0);
    }
    ~ZipReader() {
        if (zip.m_pState) mz_zip_reader_end(&zip);
    }
};

std::string import_zip(const std::string& path, Copy& copy) {
    ZipReader reader;
    if (!reader.open(path)) return "无法打开 ZIP 压缩包";
    auto* zip = &reader.zip;
    const auto count = mz_zip_reader_get_num_files(zip);
    std::array<mz_uint, 2> indices{count, count};
    for (mz_uint index = 0; index < count; ++index) {
        mz_zip_archive_file_stat file;
        if (!mz_zip_reader_file_stat(zip, index, &file) || file.m_is_directory) continue;
        const auto name = file_name(file.m_filename);
        for (unsigned i = 0; i < archive_names.size(); ++i) {
            if (name != archive_names[i]) continue;
            if (indices[i] != count || file.m_uncomp_size < 28 || file.m_uncomp_size > max_archive_size)
                return "ZIP 中的资源重复或大小不合法";
            indices[i] = index;
            copy.total += file.m_uncomp_size;
        }
    }
    if (indices[0] == count || indices[1] == count) return "ZIP 中缺少 dat.dxa 或 bgm.dxa";
    auto sink = [](void* context, mz_uint64, const void* buffer, std::size_t size) -> std::size_t {
        auto& copy = *static_cast<Copy*>(context);
        return copy.append(static_cast<const std::uint8_t*>(buffer), size) ? size : 0;
    };
    for (unsigned i = 0; i < archive_names.size(); ++i) {
        copy.index = i;
        if (!mz_zip_reader_extract_to_callback(zip, indices[i], sink, &copy, 0))
            return copy.error.empty() ? std::string("无法解压 ") + archive_names[i] : copy.error;
    }
    return {};
}

bool playable(AssetKind kind, const std::vector<std::uint8_t>& bytes) {
    if (kind == AssetKind::Other) return true;
    if (bytes.size() < 12) return false;
    const auto* p = bytes.data();
    if (kind == AssetKind::Music) return !std::memcmp(p, "ID3", 3) || (p[0] == 0xff && (p[1] & 0xe0) == 0xe0);
    if (kind == AssetKind::Effect) return !std::memcmp(p, "RIFF", 4) && !std::memcmp(p + 8, "WAVE", 4);
    constexpr std::uint8_t asf[] = {0x30, 0x26, 0xb2, 0x75, 0x8e, 0x66, 0xcf, 0x11};
    return !std::memcmp(p, asf, sizeof(asf));
}
}

std::string import_archives(const std::vector<std::string>& paths, const ArchiveWriter& write,
                            const ImportProgress& progress, const CancelImport& cancelled) {
    Copy copy{write, progress, cancelled};
    if (paths.size() == 1) {
        const auto name = file_name(paths.front());
        if (name.size() >= 4 && name.compare(name.size() - 4, 4, ".zip") == 0)
            return import_zip(paths.front(), copy);
    }
    std::array<ArchiveFile, 2> sources;
    for (const auto& path : paths) {
        const auto name = file_name(path);
        for (unsigned i = 0; i < sources.size(); ++i) {
            if (name != archive_names[i]) continue;
            auto& file = sources[i];
            if (file.size() || !file.open(path) || file.size() < 28 || file.size() > max_archive_size)
                return "DXA 文件重复或大小无效";
            copy.total += file.size();
        }
    }
    if (!sources[0].size() || !sources[1].size()) return "请选择 dat.dxa 和 bgm.dxa，或包含两者的 ZIP";
    std::vector<std::uint8_t> chunk(1024 * 1024);
    for (unsigned i = 0; i < sources.size(); ++i) {
        copy.index = i;
        auto& file = sources[i];
        for (std::uint64_t offset = 0; offset < file.size();) {
            auto count = static_cast<std::size_t>(std::min<std::uint64_t>(file.size() - offset, chunk.size()));
            if (!file.read_at(offset, count, chunk.data())) return "读取 DXA 文件失败";
            if (!copy.append(chunk.data(), count)) return copy.error;
            offset += count;
        }
    }
    return {};
}

std::string validate_archives(AssetStore& store, const ImportProgress& progress, const CancelImport& cancelled) {
    std::string error;
    const int count = static_cast<int>(store.entries().size());
    int done = 0;
    for (const auto& pair : store.entries()) {
        if (cancelled()) return "已取消";
        const auto& entry = pair.second;
        if (entry.kind == AssetKind::Image) {
            ImageData image;
            if (!store.image(entry, image, error)) return error + " " + entry.path;
        } else {
            std::vector<std::uint8_t> bytes;
            if (!store.read(entry, bytes, error)) return error + " " + entry.path;
            if (!playable(entry.kind, bytes)) return "音视频文件无效 " + entry.path;
        }
        progress(++done, count);
    }
    return {};
}
}
