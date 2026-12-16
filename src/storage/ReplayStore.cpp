#include "storage/AtomicWrite.hpp"
#include "storage/ReplayStore.hpp"
#include "game/replay/Codec.hpp"
#include <filesystem>
#include <fstream>

namespace kaikeidou::replay {
namespace {
namespace fs = std::filesystem;
using Bytes = std::vector<std::uint8_t>;
constexpr std::string_view prefix = "replay/thkkd";
constexpr std::string_view suffix = ".rpy";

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

}

std::string slotPath(unsigned slot) {
    std::string name(prefix);
    name += char('0' + slot / 10);
    name += char('0' + slot % 10);
    name += suffix;
    return name;
}

int localSlot(std::string_view relative) {
    if (relative.size() != prefix.size() + 2 + suffix.size() || relative.substr(0, prefix.size()) != prefix ||
        relative.substr(prefix.size() + 2) != suffix)
        return -1;
    const auto tens = unsigned(relative[prefix.size()] - '0');
    const auto ones = unsigned(relative[prefix.size() + 1] - '0');
    const auto slot = tens * 10 + ones;
    return tens <= 9 && ones <= 9 && slot < slotCount ? int(slot) : -1;
}

std::string resolve(const std::string& root, const std::string& relative) {
    return (fs::u8path(root) / fs::u8path(relative)).u8string();
}

void prepareDirectory(const std::string& root) {
    std::error_code ec;
    fs::create_directories(fs::u8path(root) / "replay", ec);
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
    std::error_code ec;
    fs::create_directories(dest.parent_path(), ec);
    if (ec) return "无法创建录像目录";
    const auto write = [&](std::ostream& out) {
        out.write(reinterpret_cast<const char*>(bytes.data()), bytes.size());
    };
    const auto verify = [](const fs::path& file) {
        ReplayData checked;
        return load(file.u8string(), checked);
    };
    using storage::WriteResult;
    switch (storage::replaceFile(dest, write, verify)) {
    case WriteResult::Saved: return {};
    case WriteResult::NoSpace: return "存储空间不足，无法写入录像";
    case WriteResult::Invalid: return "新录像校验失败，未替换原文件";
    case WriteResult::ReplaceFailed: return "无法替换录像文件";
    default: return "无法写入录像，请检查文件占用和目录权限";
    }
}
}
