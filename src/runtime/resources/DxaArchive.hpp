#pragma once
#include <cstdint>
#include <functional>
#include <string>
#include <unordered_map>
#include <vector>

namespace thkkd {

struct AssetEntry {
    std::string rel_path; // e.g. "dat/img/title.png.thimg" or "dat/bgm/01.wmv"
    std::string disk_path;
    bool intrinsic_alpha = false;
    bool is_image = false;
    bool is_video = false;
    bool is_audio = false;
};

struct AssetBytes {
    const std::uint8_t* bytes;
    std::size_t size;
    const std::uint8_t* header = nullptr;
    std::size_t header_size = 0;
};

class AssetStore {
public:
    explicit AssetStore(std::string assets_root);

    std::function<void(const AssetEntry&, const AssetBytes&)> on_entry;
    std::function<bool()> cancelled;
    bool load_index();
    const AssetEntry* find(const std::string& raw_name) const;

    // Imports from one or more file paths (dat.dxa + bgm.dxa, or a .zip containing both).
    // Returns true on success; sets out_error on failure.
    bool import_from_paths(const std::vector<std::string>& input_paths,
                           std::string& out_error,
                           const std::function<void(int done, int total)>& progress_cb = nullptr);

private:
    std::string root_;
    std::unordered_map<std::string, AssetEntry> entries_;

    static std::string normalize_key(const std::string& raw);
    bool write_index() const;
};

} // namespace thkkd
