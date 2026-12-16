#include "storage/ReplayStore.hpp"
#include "game/replay/Codec.hpp"
#include <cerrno>
#include <filesystem>
#include <fstream>

namespace kaikeidou::replay {
namespace {
namespace fs = std::filesystem;
using Bytes = std::vector<std::uint8_t>;

std::uint32_t replayLength(std::istream& file) {
    const auto size = file.tellg();
    return size > tailSize && size <= maxReplayBytes ? static_cast<std::uint32_t>(size) : 0;
}

Bytes readFile(const std::string& path) {
    std::ifstream file(fs::u8path(path), std::ios::binary | std::ios::ate);
    Bytes bytes(replayLength(file));
    if (!bytes.empty()) {
        file.seekg(0);
        if (!file.read(reinterpret_cast<char*>(bytes.data()), bytes.size())) return {};
    }
    return bytes;
}

const char* writeErrorMessage(int code) {
    return code == ENOSPC ? "存储空间不足，无法写入录像" : "无法写入录像，请检查文件占用和目录权限";
}
}

ReplayInfo describe(const std::string& path) {
    std::ifstream file(fs::u8path(path), std::ios::binary | std::ios::ate);
    const auto size = replayLength(file);
    if (!size) return {};
    return inspect(file, size);
}

bool load(const std::string& path, ReplayData& data, int requested) {
    data = {};
    const auto bytes = readFile(path);
    return !bytes.empty() && decode(bytes, data, requested);
}

Bytes readValidated(const std::string& path) {
    auto bytes = readFile(path);
    ReplayData data;
    if (bytes.empty() || !decode(bytes, data, -1)) return {};
    return bytes;
}

std::string save(const std::string& path, const ReplayData& data) {
    Bytes bytes;
    if (!encode(data, bytes)) return "录像数据超出限制";
    const auto dest = fs::u8path(path);
    auto temp = dest;
    temp += ".writing";
    std::error_code ec;
    fs::create_directories(dest.parent_path(), ec);
    if (ec) return "无法创建录像目录";
    errno = 0;
    std::ofstream file(temp, std::ios::binary | std::ios::trunc);
    if (!file) return writeErrorMessage(errno);
    file.write(reinterpret_cast<const char*>(bytes.data()), bytes.size());
    const int writeError = file ? 0 : errno;
    file.close();
    if (!file) {
        const auto message = writeErrorMessage(writeError ? writeError : errno);
        fs::remove(temp, ec);
        return message;
    }
    ReplayData checked;
    if (!load(temp.u8string(), checked)) {
        fs::remove(temp, ec);
        return "新录像校验失败，未替换原文件";
    }
    fs::rename(temp, dest, ec);
    if (!ec) return {};
    fs::remove(temp, ec);
    return "无法替换录像文件";
}
}
