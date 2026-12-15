#include "resources/archive/DxaArchive.hpp"
#include <algorithm>
#include <cstring>
#include <filesystem>
#include <functional>
#include <set>

namespace fs = std::filesystem;

namespace thkkd {
namespace {
std::uint16_t rd_u16(const std::uint8_t* p) {
    return static_cast<std::uint16_t>(p[0] | (p[1] << 8));
}
std::uint32_t rd_u32(const std::uint8_t* p) {
    return static_cast<std::uint32_t>(p[0]) |
           (static_cast<std::uint32_t>(p[1]) << 8) |
           (static_cast<std::uint32_t>(p[2]) << 16) |
           (static_cast<std::uint32_t>(p[3]) << 24);
}
std::int32_t rd_i32(const std::uint8_t* p) {
    return static_cast<std::int32_t>(rd_u32(p));
}

bool unpack_dxlz(const std::uint8_t* src, std::size_t src_len, std::uint32_t expected,
                 std::vector<std::uint8_t>& out, std::string& err) {
    if (src_len < 9) { err = "DXA 压缩头不完整"; return false; }
    if (rd_u32(src) != expected || rd_u32(src + 4) != src_len) {
        err = "DXA 压缩数据长度不匹配";
        return false;
    }
    out.resize(expected);
    const std::uint8_t marker = src[8];
    std::size_t from = 9, to = 0;
    while (from < src_len) {
        const std::uint8_t value = src[from++];
        if (value != marker) {
            if (to >= out.size()) { err = "DXA 解压超出长度"; return false; }
            out[to++] = value;
            continue;
        }
        if (from >= src_len) { err = "DXA 控制字节不完整"; return false; }
        std::uint32_t token = src[from++];
        if (token == marker) {
            if (to >= out.size()) { err = "DXA 解压超出长度"; return false; }
            out[to++] = marker;
            continue;
        }
        if (token > marker) --token;
        std::uint32_t count = token >> 3;
        if (token & 4u) {
            if (from >= src_len) { err = "DXA 重复长度不完整"; return false; }
            count |= static_cast<std::uint32_t>(src[from++]) << 5;
        }
        count += 4;
        const std::uint32_t mode = token & 3u;
        if (mode == 3u || from + mode + 1 > src_len) {
            err = "DXA 压缩引用无效";
            return false;
        }
        std::uint32_t distance = 0;
        for (std::uint32_t i = 0; i <= mode; ++i) {
            distance |= static_cast<std::uint32_t>(src[from++]) << (8u * i);
        }
        ++distance;
        if (distance > to || to + count > out.size()) {
            err = "DXA 压缩引用越界";
            return false;
        }
        for (std::uint32_t i = 0; i < count; ++i) {
            out[to] = out[to - distance];
            ++to;
        }
    }
    if (to != expected) { err = "DXA 解压长度不匹配"; return false; }
    return true;
}

std::string to_lower_ascii(std::string s) {
    for (char& c : s) {
        if (c >= 'A' && c <= 'Z') c = static_cast<char>(c - 'A' + 'a');
    }
    return s;
}

bool ends_with(const std::string& s, const char* suffix) {
    const std::size_t slen = std::strlen(suffix);
    return s.size() >= slen && s.compare(s.size() - slen, slen, suffix) == 0;
}

bool is_image_ext(const std::string& lower_path) {
    return ends_with(lower_path, ".png") || ends_with(lower_path, ".bmp") || ends_with(lower_path, ".jpg");
}

std::string strip_a_mask_name(const std::string& lower_path, bool& is_mask) {
    is_mask = false;
    auto dot = lower_path.rfind('.');
    if (dot != std::string::npos && dot >= 2 && lower_path.compare(dot - 2, 2, "_a") == 0) {
        if (is_image_ext(lower_path)) {
            is_mask = true;
            return lower_path.substr(0, dot - 2) + lower_path.substr(dot);
        }
    }
    return lower_path;
}

struct DxaEntry {
    std::string path;
    DxaRange data;
};

bool parse_dxa_index(ArchiveFile& reader, std::vector<DxaEntry>& out_entries, std::string& err) {
    const std::uint64_t total_size = reader.size();
    if (total_size < 28 || total_size > 512ull * 1024ull * 1024ull) {
        err = "DXA 文件大小无效";
        return false;
    }
    std::uint8_t head[28]{};
    if (!reader.decode_at(0, 28, head)) { err = "读取 DXA 文件头失败"; return false; }

    const std::uint16_t magic = rd_u16(head);
    const std::uint16_t version = rd_u16(head + 2);
    const std::uint32_t index_size = rd_u32(head + 4);
    const std::uint32_t base = rd_u32(head + 8);
    const std::uint32_t index_offset = rd_u32(head + 12);
    const std::uint32_t file_table = rd_u32(head + 16);
    const std::uint32_t dir_table = rd_u32(head + 20);

    if (magic != 0x5844u || (version != 3 && version != 4) || base != (version == 4 ? 28u : 24u)) {
        err = "请选择原版 DXA 文件";
        return false;
    }
    if (index_size > 8u * 1024u * 1024u || index_offset < base ||
        static_cast<std::uint64_t>(index_offset) + index_size != total_size ||
        file_table >= dir_table || dir_table >= index_size) {
        err = "DXA 索引范围无效";
        return false;
    }

    std::vector<std::uint8_t> idx(index_size);
    if (!reader.decode_at(index_offset, index_size, idx.data())) {
        err = "读取 DXA 索引失败";
        return false;
    }

    auto name_at = [&](std::uint32_t offset, std::string& out_name) -> bool {
        if (std::uint64_t(offset) + 4 > file_table) return false;
        const std::uint32_t start = offset + 4u + static_cast<std::uint32_t>(rd_u16(idx.data() + offset)) * 4u;
        if (start >= file_table) return false;
        std::uint32_t end = start;
        while (end < file_table && idx[end] != 0) ++end;
        if (end == file_table || end == start) return false;
        out_name.assign(reinterpret_cast<const char*>(idx.data() + start), end - start);
        for (char c : out_name) {
            const unsigned char uc = static_cast<unsigned char>(c);
            if (uc < 0x20 || c == '\\' || c == '/' || c == ':') return false;
        }
        return out_name != "." && out_name != "..";
    };

    std::set<std::uint32_t> visited_dirs;
    std::set<std::string> seen_names;
    std::uint64_t total_expanded = 0;

    std::function<bool(std::uint32_t, const std::string&, int)> walk_dir;
    walk_dir = [&](std::uint32_t dir_off, const std::string& parent, int depth) -> bool {
        if (depth > 16 || visited_dirs.count(dir_off) || visited_dirs.size() > 2048) {
            err = "DXA 目录层级异常";
            return false;
        }
        visited_dirs.insert(dir_off);
        const std::uint32_t at = dir_table + dir_off;
        if (at < dir_table || std::uint64_t(at) + 16u > idx.size()) {
            err = "DXA 目录范围无效";
            return false;
        }
        const std::uint32_t count = rd_u32(idx.data() + at + 8);
        const std::uint32_t start = file_table + rd_u32(idx.data() + at + 12);
        if (count > 4096u || start < file_table || std::uint64_t(start) + count * 44u > dir_table) {
            err = "DXA 文件表无效";
            return false;
        }
        for (std::uint32_t i = 0; i < count; ++i) {
            const std::uint32_t p = start + i * 44u;
            std::string entry_name;
            if (!name_at(rd_u32(idx.data() + p), entry_name)) {
                err = "DXA 文件名无效";
                return false;
            }
            if (parent.size() + entry_name.size() > 1024 || out_entries.size() >= 8192) {
                err = "DXA 目录过大";
                return false;
            }
            const std::string path = parent + entry_name;
            const std::uint32_t attr = rd_u32(idx.data() + p + 4);
            const std::uint32_t off = rd_u32(idx.data() + p + 32);
            const std::uint32_t size = rd_u32(idx.data() + p + 36);
            const std::int32_t packed = rd_i32(idx.data() + p + 40);
            if (attr & 16u) {
                if (!walk_dir(off, path + "/", depth + 1)) return false;
                continue;
            }
            const std::int64_t stored = (packed == -1) ? static_cast<std::int64_t>(size) : static_cast<std::int64_t>(packed);
            const std::uint64_t absolute = static_cast<std::uint64_t>(base) + off;
            total_expanded += size;
            if (size == 0 || size > 96u * 1024u * 1024u || stored <= 0 || stored > 96 * 1024 * 1024 ||
                absolute + static_cast<std::uint64_t>(stored) > index_offset ||
                total_expanded > 512ull * 1024ull * 1024ull) {
                err = "DXA 条目大小无效";
                return false;
            }
            const std::string lower = to_lower_ascii(path);
            if (!seen_names.insert(lower).second) {
                err = "DXA 条目重名：" + lower;
                return false;
            }
            out_entries.push_back({lower, {static_cast<std::uint32_t>(absolute), size, packed}});
        }
        return true;
    };

    return walk_dir(0, "", 0);
}

bool extract(ArchiveFile& reader, const DxaRange& range, std::vector<std::uint8_t>& bytes, std::string& error) {
    if (range.packed < 0) {
        bytes.resize(range.size);
        if (reader.decode_at(range.offset, bytes.size(), bytes.data())) return true;
    } else {
        std::vector<std::uint8_t> packed(range.packed);
        if (reader.decode_at(range.offset, packed.size(), packed.data()))
            return unpack_dxlz(packed.data(), packed.size(), range.size, bytes, error);
    }
    error = "读取 DXA 数据失败";
    return false;
}

AssetKind kind_of(const std::string& name) {
    if (is_image_ext(name)) return AssetKind::Image;
    if (ends_with(name, ".wmv")) return AssetKind::Movie;
    if (ends_with(name, ".mp3")) return AssetKind::Music;
    if (ends_with(name, ".wav")) return AssetKind::Effect;
    return AssetKind::Other;
}
}

bool AssetStore::mount_file(unsigned index, std::string& error) {
    const auto archive = static_cast<Archive>(index);
    if (!archives_[index].open(paths_[index])) {
        error = std::string("无法打开 ") + archive_names[index];
        return false;
    }
    std::vector<DxaEntry> entries;
    if (!parse_dxa_index(archives_[index], entries, error)) return false;
    std::unordered_map<std::string, DxaRange> masks;
    const char* prefix = archive == Archive::Data ? "dat/" : "bgm/";
    for (const auto& entry : entries) {
        bool is_mask;
        const auto key = prefix + strip_a_mask_name(entry.path, is_mask);
        if (is_mask) {
            masks.emplace(key, entry.data);
            continue;
        }
        const auto kind = kind_of(key);
        if (kind == AssetKind::Movie && entry.data.packed >= 0) {
            error = "不支持压缩的 DXA 视频条目";
            return false;
        }
        entries_.emplace(key, AssetEntry{key, archive, kind, entry.data, {}});
    }
    for (const auto& pair : masks) {
        const auto found = entries_.find(pair.first);
        if (found == entries_.end()) {
            error = "图像蒙版缺少原图";
            return false;
        }
        found->second.mask = pair.second;
    }
    return true;
}

bool AssetStore::mount(const std::string& directory, std::string& error) {
    AssetStore next;
    for (unsigned index = 0; index < archive_names.size(); ++index) {
        next.paths_[index] = (fs::u8path(directory) / archive_names[index]).u8string();
        if (!next.mount_file(index, error)) return false;
    }
    if (!next.entries_.count("dat/img/board/frame00.png") || !next.entries_.count("bgm/bgm00.mp3")) {
        error = "资源内容不匹配，请检查 dat.dxa 和 bgm.dxa";
        return false;
    }
    *this = std::move(next);
    return true;
}

void AssetStore::close() {
    *this = AssetStore{};
}

const AssetEntry* AssetStore::find(const std::string& name) const {
    auto key = to_lower_ascii(name);
    std::replace(key.begin(), key.end(), '\\', '/');
    if (key.rfind("./", 0) == 0) key.erase(0, 2);
    if (key.rfind("assets/", 0) == 0) key.erase(0, 7);
    const auto found = entries_.find(key);
    return found == entries_.end() ? nullptr : &found->second;
}

bool AssetStore::read(const AssetEntry& entry, std::vector<std::uint8_t>& bytes, std::string& error) {
    return extract(archives_[static_cast<unsigned>(entry.archive)], entry.data, bytes, error);
}

bool AssetStore::image(const AssetEntry& entry, ImageData& result, std::string& error) {
    std::vector<std::uint8_t> source, mask;
    auto& file = archives_[static_cast<unsigned>(entry.archive)];
    if (!extract(file, entry.data, source, error)) return false;
    if (entry.mask.size && !extract(file, entry.mask, mask, error)) return false;
    return decode_image(source, mask, result, error);
}

ArchiveSlice AssetStore::movie(const AssetEntry& entry) const {
    return {paths_[static_cast<unsigned>(entry.archive)], entry.data.offset, entry.data.size};
}
}
