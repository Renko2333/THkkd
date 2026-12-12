#include "runtime/resources/DxaArchive.hpp"
#include "miniz.h"

#define STB_IMAGE_IMPLEMENTATION
#define STBI_NO_HDR
#define STBI_NO_LINEAR
#define STBI_NO_PNM
#define STBI_NO_PSD
#define STBI_NO_TGA
#define STBI_NO_PIC
#define STBI_NO_GIF
#include "stb_image.h"

#include <algorithm>
#include <cctype>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <set>

namespace fs = std::filesystem;

namespace thkkd {
namespace {

constexpr std::uint8_t kDxaKey[12] = {0x55, 0xaa, 0x20, 0x55, 0x55, 0x06, 0x55, 0xaa, 0x55, 0xd5, 0x7c, 0x66};

void dxa_xor_decode(std::uint8_t* dst, const std::uint8_t* src, std::size_t len, std::size_t file_offset) {
    for (std::size_t i = 0; i < len; ++i) {
        dst[i] = src[i] ^ kDxaKey[(file_offset + i) % 12];
    }
}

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
    if (src_len < 9) { err = "DXA compressed header incomplete"; return false; }
    if (rd_u32(src) != expected || rd_u32(src + 4) != src_len) {
        err = "DXA compressed size mismatch";
        return false;
    }
    out.resize(expected);
    const std::uint8_t marker = src[8];
    std::size_t from = 9, to = 0;
    while (from < src_len) {
        const std::uint8_t value = src[from++];
        if (value != marker) {
            if (to >= out.size()) { err = "DXA unpack overflow"; return false; }
            out[to++] = value;
            continue;
        }
        if (from >= src_len) { err = "DXA control byte incomplete"; return false; }
        std::uint32_t token = src[from++];
        if (token == marker) {
            if (to >= out.size()) { err = "DXA unpack overflow"; return false; }
            out[to++] = marker;
            continue;
        }
        if (token > marker) --token;
        std::uint32_t count = token >> 3;
        if (token & 4u) {
            if (from >= src_len) { err = "DXA repeat count incomplete"; return false; }
            count |= static_cast<std::uint32_t>(src[from++]) << 5;
        }
        count += 4;
        const std::uint32_t mode = token & 3u;
        if (mode == 3u || from + mode + 1 > src_len) {
            err = "DXA lookback distance invalid";
            return false;
        }
        std::uint32_t distance = 0;
        for (std::uint32_t i = 0; i <= mode; ++i) {
            distance |= static_cast<std::uint32_t>(src[from++]) << (8u * i);
        }
        ++distance;
        if (distance > to || to + count > out.size()) {
            err = "DXA lookback out of range";
            return false;
        }
        for (std::uint32_t i = 0; i < count; ++i) {
            out[to] = out[to - distance];
            ++to;
        }
    }
    if (to != expected) { err = "DXA unpacked length mismatch"; return false; }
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
    std::string rel_path; // lowercase relative inside archive e.g. "img/title.png"
    std::uint32_t abs_offset = 0;
    std::uint32_t uncompressed_size = 0;
    std::int32_t packed_size = -1;
};

class ArchiveReader {
public:
    virtual ~ArchiveReader() = default;
    virtual std::uint64_t size() const = 0;
    virtual bool read_at(std::uint64_t offset, std::size_t len, std::uint8_t* dst) = 0;
};

class FileReader final : public ArchiveReader {
    std::ifstream f_;
    std::uint64_t sz_ = 0;
public:
    explicit FileReader(const std::string& path) : f_(path, std::ios::binary | std::ios::ate) {
        if (f_.is_open()) {
            const auto pos = f_.tellg();
            if (pos > 0) sz_ = static_cast<std::uint64_t>(pos);
        }
    }
    bool ok() const { return f_.is_open() && sz_ >= 28; }
    std::uint64_t size() const override { return sz_; }
    bool read_at(std::uint64_t offset, std::size_t len, std::uint8_t* dst) override {
        if (offset + len > sz_) return false;
        f_.clear();
        f_.seekg(static_cast<std::streamoff>(offset), std::ios::beg);
        return static_cast<bool>(f_.read(reinterpret_cast<char*>(dst), static_cast<std::streamsize>(len)));
    }
};

class MemoryReader final : public ArchiveReader {
    std::vector<std::uint8_t> buf_;
public:
    explicit MemoryReader(std::vector<std::uint8_t> data) : buf_(std::move(data)) {}
    std::uint64_t size() const override { return buf_.size(); }
    bool read_at(std::uint64_t offset, std::size_t len, std::uint8_t* dst) override {
        if (offset + len > buf_.size()) return false;
        std::memcpy(dst, buf_.data() + offset, len);
        return true;
    }
};

bool parse_dxa_index(ArchiveReader& reader, std::vector<DxaEntry>& out_entries, std::string& err) {
    const std::uint64_t total_size = reader.size();
    if (total_size < 28 || total_size > 512ull * 1024ull * 1024ull) {
        err = "Invalid DXA file size";
        return false;
    }
    std::uint8_t head[28]{};
    if (!reader.read_at(0, 28, head)) { err = "Failed reading DXA header"; return false; }
    dxa_xor_decode(head, head, 28, 0);

    const std::uint16_t magic = rd_u16(head);
    const std::uint16_t version = rd_u16(head + 2);
    const std::uint32_t index_size = rd_u32(head + 4);
    const std::uint32_t base = rd_u32(head + 8);
    const std::uint32_t index_offset = rd_u32(head + 12);
    const std::uint32_t file_table = rd_u32(head + 16);
    const std::uint32_t dir_table = rd_u32(head + 20);

    if (magic != 0x5844u || (version != 3 && version != 4) || base != (version == 4 ? 28u : 24u)) {
        err = "Not a valid DXA v3/v4 archive";
        return false;
    }
    if (index_size > 8u * 1024u * 1024u || index_offset < base ||
        static_cast<std::uint64_t>(index_offset) + index_size != total_size ||
        file_table >= dir_table || dir_table >= index_size) {
        err = "DXA index bounds invalid";
        return false;
    }

    std::vector<std::uint8_t> idx(index_size);
    if (!reader.read_at(index_offset, index_size, idx.data())) {
        err = "Failed reading DXA index";
        return false;
    }
    dxa_xor_decode(idx.data(), idx.data(), index_size, index_offset);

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
            err = "DXA directory cycle or depth exceeded";
            return false;
        }
        visited_dirs.insert(dir_off);
        const std::uint32_t at = dir_table + dir_off;
        if (at < dir_table || std::uint64_t(at) + 16u > idx.size()) {
            err = "DXA directory out of range";
            return false;
        }
        const std::uint32_t count = rd_u32(idx.data() + at + 8);
        const std::uint32_t start = file_table + rd_u32(idx.data() + at + 12);
        if (count > 4096u || start < file_table || std::uint64_t(start) + count * 44u > dir_table) {
            err = "DXA file table out of range";
            return false;
        }
        for (std::uint32_t i = 0; i < count; ++i) {
            const std::uint32_t p = start + i * 44u;
            std::string entry_name;
            if (!name_at(rd_u32(idx.data() + p), entry_name)) {
                err = "DXA filename invalid";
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
            if (size == 0 || size > 96u * 1024u * 1024u || stored < 0 ||
                absolute + static_cast<std::uint64_t>(stored) > index_offset ||
                total_expanded > 512ull * 1024ull * 1024ull) {
                err = "DXA entry size invalid";
                return false;
            }
            const std::string lower = to_lower_ascii(path);
            if (!seen_names.insert(lower).second) {
                err = "Duplicate DXA entry: " + lower;
                return false;
            }
            out_entries.push_back({lower, static_cast<std::uint32_t>(absolute), size, packed});
        }
        return true;
    };

    return walk_dir(0, "", 0);
}

bool extract_dxa_entry(ArchiveReader& reader, const DxaEntry& e, std::vector<std::uint8_t>& out, std::string& err) {
    const std::size_t stored = (e.packed_size == -1) ? e.uncompressed_size : static_cast<std::size_t>(e.packed_size);
    std::vector<std::uint8_t> raw(stored);
    if (!reader.read_at(e.abs_offset, stored, raw.data())) {
        err = "Failed reading DXA payload: " + e.rel_path;
        return false;
    }
    dxa_xor_decode(raw.data(), raw.data(), stored, e.abs_offset);
    if (e.packed_size == -1) {
        out = std::move(raw);
        return true;
    }
    return unpack_dxlz(raw.data(), stored, e.uncompressed_size, out, err);
}

bool write_thimg_file(const fs::path& dst_path,
                      const std::uint8_t* img_bytes, std::size_t img_len,
                      const std::uint8_t* mask_bytes, std::size_t mask_len,
                      bool& out_intrinsic_alpha, std::string& err) {
    int iw = 0, ih = 0, icomp = 0;
    if (!stbi_info_from_memory(img_bytes, static_cast<int>(img_len), &iw, &ih, &icomp)) {
        err = "Invalid image header";
        return false;
    }
    if (iw <= 0 || ih <= 0 || std::uint64_t(iw) * ih > 16777216) { err = "Image dimensions invalid"; return false; }
    const bool has_src_alpha = (icomp == 4 || icomp == 2);
    int w = 0, h = 0, comp = 0;
    stbi_uc* rgba = stbi_load_from_memory(img_bytes, static_cast<int>(img_len), &w, &h, &comp, 4);
    if (!rgba || w <= 0 || h <= 0) {
        if (rgba) stbi_image_free(rgba);
        err = "Failed decoding image pixels";
        return false;
    }

    out_intrinsic_alpha = has_src_alpha || (mask_bytes != nullptr && mask_len > 0);
    if (mask_bytes && mask_len > 0) {
        int mw = 0, mh = 0, mcomp = 0;
        stbi_uc* mrgba = stbi_load_from_memory(mask_bytes, static_cast<int>(mask_len), &mw, &mh, &mcomp, 4);
        if (!mrgba || mw != w || mh != h) {
            stbi_image_free(rgba);
            stbi_image_free(mrgba);
            err = "Image mask invalid";
            return false;
        }
        {
                const std::size_t count = static_cast<std::size_t>(w) * static_cast<std::size_t>(h);
                for (std::size_t i = 0; i < count; ++i) {
                    const std::uint32_t a = rgba[i * 4 + 3];
                    const std::uint32_t r = mrgba[i * 4 + 0];
                    rgba[i * 4 + 3] = static_cast<std::uint8_t>((a * r + 127u) / 255u);
                }
            stbi_image_free(mrgba);
        }
    }

    std::error_code ec;
    fs::create_directories(dst_path.parent_path(), ec);
    std::ofstream out(dst_path, std::ios::binary | std::ios::trunc);
    if (!out.is_open()) {
        stbi_image_free(rgba);
        err = "Failed creating .thimg file: " + dst_path.string();
        return false;
    }
    std::uint8_t header[13]{'T', 'H', 'I', 'M'};
    const std::uint32_t uw = static_cast<std::uint32_t>(w);
    const std::uint32_t uh = static_cast<std::uint32_t>(h);
    std::memcpy(header + 4, &uw, 4);
    std::memcpy(header + 8, &uh, 4);
    header[12] = out_intrinsic_alpha ? 1u : 0u;
    out.write(reinterpret_cast<const char*>(header), 13);
    out.write(reinterpret_cast<const char*>(rgba), static_cast<std::streamsize>(std::size_t(w) * std::size_t(h) * 4u));
    stbi_image_free(rgba);
    if (!out.good()) {
        err = "Failed writing .thimg file";
        return false;
    }
    return true;
}

} // namespace

AssetStore::AssetStore(std::string assets_root) : root_(std::move(assets_root)) {}

std::string AssetStore::normalize_key(const std::string& raw) {
    std::string s = raw;
    std::replace(s.begin(), s.end(), '\\', '/');
    while (s.size() >= 2 && s[0] == '.' && s[1] == '/') s.erase(0, 2);
    if (s.rfind("assets/", 0) == 0) s.erase(0, 7);
    return to_lower_ascii(s);
}

bool AssetStore::is_ready() const {
    std::error_code ec;
    return fs::exists(fs::path(root_) / ".ready", ec) &&
           fs::exists(fs::path(root_) / "manifest.tsv", ec);
}

bool AssetStore::load_index() {
    entries_.clear();
    if (!is_ready()) return false;
    std::ifstream in(fs::path(root_) / "manifest.tsv");
    if (!in.is_open()) return false;
    std::string line;
    while (std::getline(in, line)) {
        if (line.empty()) continue;
        // Format: key \t disk_rel \t alpha(0/1) \t kind(i/v/a)
        const auto p1 = line.find('\t');
        const auto p2 = p1 == std::string::npos ? std::string::npos : line.find('\t', p1 + 1);
        const auto p3 = p2 == std::string::npos ? std::string::npos : line.find('\t', p2 + 1);
        if (p3 == std::string::npos) continue;
        AssetEntry e;
        e.rel_path = line.substr(0, p1);
        e.disk_path = (fs::path(root_) / line.substr(p1 + 1, p2 - p1 - 1)).string();
        e.intrinsic_alpha = (line[p2 + 1] == '1');
        const char kind = line[p3 + 1];
        e.is_image = (kind == 'i');
        e.is_video = (kind == 'v');
        e.is_audio = (kind == 'a');
        entries_.emplace(e.rel_path, std::move(e));
    }
    return !entries_.empty();
}

const AssetEntry* AssetStore::find(const std::string& raw_name) const {
    const std::string key = normalize_key(raw_name);
    auto it = entries_.find(key);
    if (it != entries_.end()) return &it->second;
    return nullptr;
}

bool AssetStore::write_index() const {
    std::error_code ec;
    fs::create_directories(root_, ec);
    std::ofstream out(fs::path(root_) / "manifest.tsv", std::ios::binary | std::ios::trunc);
    if (!out.is_open()) return false;
    for (const auto& [k, e] : entries_) {
        fs::path rel = fs::relative(e.disk_path, root_, ec);
        std::string rel_str = ec ? e.disk_path : rel.generic_string();
        const char kind = e.is_image ? 'i' : (e.is_video ? 'v' : (e.is_audio ? 'a' : 'o'));
        out << k << '\t' << rel_str << '\t' << (e.intrinsic_alpha ? '1' : '0') << '\t' << kind << '\n';
    }
    out.flush();
    if (!out.good()) return false;
    std::ofstream ready(fs::path(root_) / ".ready", std::ios::binary | std::ios::trunc);
    ready << "ok\n";
    return ready.good();
}

bool AssetStore::import_from_paths(
    const std::vector<std::string>& input_paths,
    std::string& out_error,
    const std::function<void(int done, int total, const char* status)>& progress_cb) {

    std::unique_ptr<ArchiveReader> dat_reader;
    std::unique_ptr<ArchiveReader> bgm_reader;

    for (const auto& p : input_paths) {
        const std::string lower = to_lower_ascii(fs::path(p).filename().string());
        if (lower == "dat.dxa" && !dat_reader) {
            auto r = std::make_unique<FileReader>(p);
            if (!r->ok()) { out_error = "Cannot open dat.dxa"; return false; }
            dat_reader = std::move(r);
        } else if (lower == "bgm.dxa" && !bgm_reader) {
            auto r = std::make_unique<FileReader>(p);
            if (!r->ok()) { out_error = "Cannot open bgm.dxa"; return false; }
            bgm_reader = std::move(r);
        } else if (ends_with(lower, ".zip")) {
            mz_zip_archive zip{};
            if (!mz_zip_reader_init_file(&zip, p.c_str(), 0)) {
                out_error = "Failed opening ZIP archive";
                return false;
            }
            const mz_uint num = mz_zip_reader_get_num_files(&zip);
            for (mz_uint i = 0; i < num; ++i) {
                mz_zip_archive_file_stat st{};
                if (!mz_zip_reader_file_stat(&zip, i, &st) || st.m_is_directory) continue;
                std::string fname = to_lower_ascii(st.m_filename);
                std::replace(fname.begin(), fname.end(), '\\', '/');
                const auto slash = fname.rfind('/');
                const std::string base = (slash == std::string::npos) ? fname : fname.substr(slash + 1);
                if (base != "dat.dxa" && base != "bgm.dxa") continue;
                if ((base == "dat.dxa" ? bool(dat_reader) : bool(bgm_reader)) ||
                    st.m_uncomp_size < 28 || st.m_uncomp_size > 512ull * 1024 * 1024) {
                    mz_zip_reader_end(&zip);
                    out_error = "ZIP 中的资源重复或大小不合法";
                    return false;
                }
                if (base == "dat.dxa") {
                    std::size_t out_sz = 0;
                    void* ptr = mz_zip_reader_extract_to_heap(&zip, i, &out_sz, 0);
                    if (ptr) {
                        std::vector<std::uint8_t> buf(static_cast<const std::uint8_t*>(ptr),
                                                      static_cast<const std::uint8_t*>(ptr) + out_sz);
                        mz_free(ptr);
                        dat_reader = std::make_unique<MemoryReader>(std::move(buf));
                    }
                } else if (base == "bgm.dxa" && !bgm_reader) {
                    std::size_t out_sz = 0;
                    void* ptr = mz_zip_reader_extract_to_heap(&zip, i, &out_sz, 0);
                    if (ptr) {
                        std::vector<std::uint8_t> buf(static_cast<const std::uint8_t*>(ptr),
                                                      static_cast<const std::uint8_t*>(ptr) + out_sz);
                        mz_free(ptr);
                        bgm_reader = std::make_unique<MemoryReader>(std::move(buf));
                    }
                }
            }
            mz_zip_reader_end(&zip);
        }
    }

    if (!dat_reader || !bgm_reader) {
        out_error = !dat_reader && !bgm_reader
            ? "Please select both dat.dxa and bgm.dxa (or a ZIP containing both)"
            : (!dat_reader ? "Missing dat.dxa" : "Missing bgm.dxa");
        return false;
    }

    std::vector<DxaEntry> dat_entries, bgm_entries;
    if (!parse_dxa_index(*dat_reader, dat_entries, out_error)) return false;
    if (!parse_dxa_index(*bgm_reader, bgm_entries, out_error)) return false;

    std::error_code ec;
    fs::remove_all(fs::path(root_) / ".ready", ec);
    fs::create_directories(root_, ec);

    struct PackedSource {
        std::string full_key; // "dat/..." or "bgm/..."
        ArchiveReader* reader;
        DxaEntry entry;
    };
    std::unordered_map<std::string, PackedSource> masks;
    std::vector<PackedSource> primaries;

    for (const auto& e : dat_entries) {
        std::string key = "dat/" + e.rel_path;
        bool is_mask = false;
        std::string base_key = strip_a_mask_name(key, is_mask);
        if (is_mask) masks.emplace(base_key, PackedSource{key, dat_reader.get(), e});
        else primaries.push_back({key, dat_reader.get(), e});
    }
    for (const auto& e : bgm_entries) {
        std::string key = "bgm/" + e.rel_path;
        primaries.push_back({key, bgm_reader.get(), e});
    }

    entries_.clear();
    const int total = static_cast<int>(primaries.size());
    int done = 0;

    for (const auto& src : primaries) {
        if (cancelled && cancelled()) { out_error = "已取消"; return false; }
        if (progress_cb && (done % 8 == 0 || done + 1 == total)) {
            progress_cb(done, total, src.full_key.c_str());
        }
        std::vector<std::uint8_t> bytes;
        if (!extract_dxa_entry(*src.reader, src.entry, bytes, out_error)) return false;

        AssetEntry out_entry;
        out_entry.rel_path = src.full_key;

        if (is_image_ext(src.full_key)) {
            std::vector<std::uint8_t> mask_bytes;
            auto mit = masks.find(src.full_key);
            if (mit != masks.end()) {
                if (!extract_dxa_entry(*mit->second.reader, mit->second.entry, mask_bytes, out_error)) return false;
            }
            const fs::path target = fs::path(root_) / (src.full_key + ".thimg");
            bool intrinsic_alpha = false;
            if (!write_thimg_file(target, bytes.data(), bytes.size(),
                                  mask_bytes.empty() ? nullptr : mask_bytes.data(), mask_bytes.size(),
                                  intrinsic_alpha, out_error)) {
                return false;
            }
            out_entry.disk_path = target.string();
            out_entry.intrinsic_alpha = intrinsic_alpha;
            out_entry.is_image = true;
        } else {
            const fs::path target = fs::path(root_) / src.full_key;
            fs::create_directories(target.parent_path(), ec);
            std::ofstream out(target, std::ios::binary | std::ios::trunc);
            if (!out.is_open()) {
                out_error = "Failed writing asset file: " + target.string();
                return false;
            }
            out.write(reinterpret_cast<const char*>(bytes.data()), static_cast<std::streamsize>(bytes.size()));
            if (!out.good()) {
                out_error = "Failed writing asset bytes";
                return false;
            }
            out_entry.disk_path = target.string();
            out_entry.is_video = ends_with(src.full_key, ".wmv");
            out_entry.is_audio = ends_with(src.full_key, ".mp3") || ends_with(src.full_key, ".wav") || ends_with(src.full_key, ".ogg");
        }
        if (on_entry) on_entry(out_entry);
        entries_.emplace(out_entry.rel_path, std::move(out_entry));
        ++done;
    }

    if (progress_cb) progress_cb(total, total, "Finalizing asset index...");
    if (!write_index()) {
        out_error = "Failed writing asset manifest";
        return false;
    }
    return true;
}

} // namespace thkkd
