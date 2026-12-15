#include "resources/archive/ArchiveFile.hpp"
#include <filesystem>

namespace thkkd {
bool ArchiveFile::open(const std::string& path) {
    size_ = 0;
#ifdef _WIN32
    file_.reset(_wfopen(std::filesystem::u8path(path).c_str(), L"rb"));
#else
    file_.reset(std::fopen(path.c_str(), "rb"));
#endif
    if (!file_ || std::fseek(file_.get(), 0, SEEK_END)) return false;
    auto end = std::ftell(file_.get());
    if (end <= 0) return false;
    size_ = static_cast<std::uint64_t>(end);
    return true;
}

bool ArchiveFile::read_at(std::uint64_t offset, std::size_t length, std::uint8_t* dest) {
    return offset <= size_ && length <= size_ - offset &&
           !std::fseek(file_.get(), static_cast<long>(offset), SEEK_SET) &&
           std::fread(dest, 1, length, file_.get()) == length;
}

bool ArchiveFile::decode_at(std::uint64_t offset, std::size_t length, std::uint8_t* dest) {
    constexpr std::uint8_t key[] = {0x55, 0xaa, 0x20, 0x55, 0x55, 0x06, 0x55, 0xaa, 0x55, 0xd5, 0x7c, 0x66};
    if (!read_at(offset, length, dest)) return false;
    const auto begin = static_cast<std::size_t>(offset);
    for (std::size_t i = 0; i < length; ++i) dest[i] ^= key[(begin + i) % sizeof(key)];
    return true;
}
}
