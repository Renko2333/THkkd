#pragma once
#include <cstdint>
#include <cstdio>
#include <memory>
#include <string>

namespace thkkd {
struct ArchiveSlice {
    std::string path;
    std::uint32_t offset;
    std::uint32_t size;
};

class ArchiveFile {
public:
    bool open(const std::string& path);
    std::uint64_t size() const { return size_; }
    bool read_at(std::uint64_t offset, std::size_t length, std::uint8_t* dest);
    bool decode_at(std::uint64_t offset, std::size_t length, std::uint8_t* dest);

private:
    std::unique_ptr<std::FILE, decltype(&std::fclose)> file_{nullptr, std::fclose};
    std::uint64_t size_ = 0;
};
}
