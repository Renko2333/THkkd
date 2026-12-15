#pragma once
#include "resources/archive/ArchiveFile.hpp"
#include "resources/image/Image.hpp"
#include <array>
#include <unordered_map>

namespace thkkd {
enum class Archive : unsigned { Data, Music };
enum class AssetKind { Image, Effect, Music, Movie, Other };
inline constexpr std::array<const char*, 2> archive_names{"dat.dxa", "bgm.dxa"};

struct DxaRange {
    std::uint32_t offset = 0;
    std::uint32_t size = 0;
    std::int32_t packed = -1;
};

struct AssetEntry {
    std::string path;
    Archive archive;
    AssetKind kind;
    DxaRange data;
    DxaRange mask;
};

class AssetStore {
public:
    bool mount(const std::string& directory, std::string& error);
    void close();
    const AssetEntry* find(const std::string& name) const;
    const auto& entries() const { return entries_; }
    bool read(const AssetEntry& entry, std::vector<std::uint8_t>& bytes, std::string& error);
    bool image(const AssetEntry& entry, ImageData& image, std::string& error);
    ArchiveSlice movie(const AssetEntry& entry) const;

private:
    std::array<ArchiveFile, 2> archives_;
    std::array<std::string, 2> paths_;
    std::unordered_map<std::string, AssetEntry> entries_;
    bool mount_file(unsigned index, std::string& error);
};
}
