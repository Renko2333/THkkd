#include "runtime/replay/Replay.hpp"
#include <cstring>
#include <filesystem>

namespace kaikeidou {
namespace {
using U = std::uint32_t;
using Bytes = std::vector<std::uint8_t>;
constexpr char kReplayExtMagic[8] = {'T', 'H', 'K', 'K', 'D', 'M', '1', '\0'};
U read_le32(const std::uint8_t* p) { U v; std::memcpy(&v, p, 4); return v; }
void write_le32(std::uint8_t* p, U v) { std::memcpy(p, &v, 4); }
double read_le64(const std::uint8_t* p) { double v; std::memcpy(&v, p, 8); return v; }
void write_le64(std::uint8_t* p, double v) { std::memcpy(p, &v, 8); }

bool ends_with_rpy(const std::string& path) {
    if (path.size() < 4) return false;
    const auto* e = path.data() + path.size() - 4;
    return e[0] == '.' && (e[1] == 'r' || e[1] == 'R') && (e[2] == 'p' || e[2] == 'P') && (e[3] == 'y' || e[3] == 'Y');
}

}

void append_replay_extension(const std::string& path, const DirectMotionState& dm) {
    if (!ends_with_rpy(path) || dm.recorded_entries.empty()) return;
    std::ifstream in(std::filesystem::u8path(path), std::ios::binary | std::ios::ate);
    if (!in.is_open()) return;
    const auto end_pos = in.tellg();
    if (end_pos < 63) return;
    const auto total = static_cast<std::size_t>(end_pos);
    Bytes data(total);
    in.seekg(0, std::ios::beg);
    if (!in.read(reinterpret_cast<char*>(data.data()), std::streamsize(total))) return;
    in.close();
    const U native_count = read_le32(data.data() + total - 62 + 20);
    if (native_count == 0 || std::size_t(native_count) + 62 != total) return;

    std::vector<ReplayMotionEntry> entries;
    entries.reserve(dm.recorded_entries.size());
    for (const auto& e : dm.recorded_entries) {
        if (e.cursor < native_count && std::isfinite(e.x) && std::isfinite(e.y)) {
            entries.push_back(e);
        }
    }
    if (entries.empty()) return;
    std::sort(entries.begin(), entries.end(), [](const ReplayMotionEntry& a, const ReplayMotionEntry& b) {
        return a.cursor < b.cursor;
    });
    std::size_t write_idx = 0;
    for (std::size_t i = 0; i < entries.size(); ++i) {
        if (write_idx > 0 && entries[write_idx - 1].cursor == entries[i].cursor) {
            entries[write_idx - 1] = entries[i];
        } else {
            entries[write_idx++] = entries[i];
        }
    }
    entries.resize(write_idx);

    std::ofstream out(std::filesystem::u8path(path), std::ios::binary | std::ios::trunc);
    if (!out.is_open()) return;
    out.write(reinterpret_cast<const char*>(data.data()), std::streamsize(native_count));
    std::uint8_t header[20]{};
    std::memcpy(header, kReplayExtMagic, 8);
    write_le32(header + 8, 1u);
    write_le32(header + 12, dm.buf.unlimited_used ? 1u : 0u);
    write_le32(header + 16, U(entries.size()));
    out.write(reinterpret_cast<const char*>(header), 20);
    Bytes payload(entries.size() * 20);
    for (std::size_t i = 0; i < entries.size(); ++i) {
        auto* dst = payload.data() + i * 20;
        write_le32(dst, entries[i].cursor);
        write_le64(dst + 4, entries[i].x);
        write_le64(dst + 12, entries[i].y);
    }
    out.write(reinterpret_cast<const char*>(payload.data()), std::streamsize(payload.size()));
    out.write(reinterpret_cast<const char*>(data.data() + native_count), 62);
}

void load_replay_extension(std::fstream& file, DirectMotionState& dm) {
    dm.replay_entries.clear();
    dm.buf.replay_has_motion = 0;
    file.clear();
    file.seekg(0, std::ios::end);
    const auto end_pos = file.tellg();
    if (end_pos >= 63) {
        const auto total = static_cast<std::uint64_t>(end_pos);
        std::uint8_t trailer[62]{};
        file.seekg(static_cast<std::streamoff>(total - 62), std::ios::beg);
        if (file.read(reinterpret_cast<char*>(trailer), 62)) {
            const std::uint64_t native_count = read_le32(trailer + 20);
            if (native_count >= 1 && native_count + 20 + 62 <= total && total - 62 > native_count) {
                file.seekg(static_cast<std::streamoff>(native_count), std::ios::beg);
                std::uint8_t header[20]{};
                if (file.read(reinterpret_cast<char*>(header), 20) &&
                    std::memcmp(header, kReplayExtMagic, 8) == 0 &&
                    read_le32(header + 8) == 1u) {
                    const std::uint64_t motion_count = read_le32(header + 16);
                    if (native_count + 20 + motion_count * 20 + 62 == total && motion_count <= 2000000) {
                        Bytes payload(static_cast<std::size_t>(motion_count * 20));
                        if (motion_count == 0 || file.read(reinterpret_cast<char*>(payload.data()), std::streamsize(payload.size()))) {
                            dm.replay_entries.reserve(static_cast<std::size_t>(motion_count));
                            for (std::uint64_t i = 0; i < motion_count; ++i) {
                                const auto* src = payload.data() + i * 20;
                                const U cursor = read_le32(src);
                                const double x = read_le64(src + 4);
                                const double y = read_le64(src + 12);
                                if (cursor < native_count && std::isfinite(x) && std::isfinite(y)) {
                                    dm.replay_entries.push_back({cursor, x, y});
                                }
                            }
                            std::sort(dm.replay_entries.begin(), dm.replay_entries.end(),
                                [](const ReplayMotionEntry& a, const ReplayMotionEntry& b) { return a.cursor < b.cursor; });
                            dm.buf.replay_has_motion = dm.replay_entries.empty() ? 0 : 1;
                        }
                    }
                }
            }
        }
    }
    file.clear();
    file.seekg(0, std::ios::beg);
    file.seekp(0, std::ios::beg);
}

bool replay_mode(const std::string& path, unsigned& mode) {
    std::ifstream file(std::filesystem::u8path(path), std::ios::binary | std::ios::ate);
    const auto total = file.tellg();
    if (total < 63) return false;
    std::uint8_t trailer[62];
    file.seekg(-62, std::ios::end);
    if (!file.read(reinterpret_cast<char*>(trailer), sizeof(trailer))) return false;
    const U count = read_le32(trailer + 20);
    mode = read_le32(trailer + 4);
    if (!count || count > 1048576 || read_le32(trailer) > 5 || mode > 2 ||
        read_le32(trailer + 8) > 2 || read_le32(trailer + 12) > 7 || read_le32(trailer + 24) > 2) return false;
    if (read_le32(trailer + 54) % 119 + (read_le32(trailer + 28) + read_le32(trailer + 32)) % 119 != read_le32(trailer + 58)) return false;
    if (total == std::streamoff(count + 62)) return true;
    std::uint8_t header[20];
    file.seekg(count);
    if (!file.read(reinterpret_cast<char*>(header), sizeof(header)) ||
        std::memcmp(header, kReplayExtMagic, 8) || read_le32(header + 8) != 1) return false;
    const U n = read_le32(header + 16);
    if (n > count || total != std::streamoff(count + 82 + n * 20)) return false;
    U prev = 0;
    for (U i = 0; i < n; ++i) {
        if (!file.read(reinterpret_cast<char*>(header), sizeof(header))) return false;
        const U cursor = read_le32(header);
        const double x = read_le64(header + 4), y = read_le64(header + 12);
        if ((i && cursor <= prev) || cursor >= count || !(x >= 8 && x <= 376 && y >= 16 && y <= 432)) return false;
        prev = cursor;
    }
    return true;
}
}
