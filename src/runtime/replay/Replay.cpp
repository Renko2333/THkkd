#include "runtime/replay/Checkpoint.hpp"
#include "runtime/training/Training.hpp"
#include "core/frontend/Replay.hpp"
#include "miniz.h"
#include <cerrno>
#include <filesystem>
#include <fstream>

namespace kaikeidou {
namespace {
namespace fs = std::filesystem;
using Bytes = std::vector<std::uint8_t>;
using Word = std::uint32_t;
constexpr char signature[] = "THKKDRP2";
constexpr Word version = 2;
constexpr Word headerSize = 8 + 18 * 4 + 8;
constexpr Word recordSize = (6 + MediaPosition::slots.size()) * 4;

void put(Bytes& bytes, Word v) {
    for (unsigned i = 0; i < 32; i += 8) bytes.push_back(static_cast<std::uint8_t>(v >> i));
}

Word bits(float v) {
    Word u;
    std::memcpy(&u, &v, 4);
    return u;
}

float real(Word v) {
    float f;
    std::memcpy(&f, &v, 4);
    return f;
}

bool current(const std::uint8_t* src) { return !std::memcmp(src, signature, 8); }

ReplayInfo header(const std::uint8_t* src, Word len) {
    ReplayInfo info;
    if (len < headerSize + 4 || read_u32(src + 8) != version) return info;
    auto& s = info.run;
    s.mode = static_cast<GameMode>(read_u32(src + 12));
    s.difficulty = read_u32(src + 16);
    s.character = read_u32(src + 20);
    s.weapon = read_u32(src + 24);
    s.stage = read_u32(src + 28);
    s.challenge = read_u32(src + 32);
    s.section = read_u32(src + 36);
    s.attack = read_u32(src + 40);
    s.lives = read_u32(src + 44);
    s.bombs = read_u32(src + 48);
    s.power = read_u32(src + 52);
    s.oxygen = read_u32(src + 56);
    s.hydrogen = read_u32(src + 60);
    s.matchless = read_u32(src + 64) != 0;
    info.count = read_u32(src + 68);
    const Word motions = read_u32(src + 72), stages = read_u32(src + 76);
    if (s.mode > GameMode::Training || s.difficulty > 5 || s.character >= 3 || s.weapon >= 3 ||
        s.stage > 7 || s.challenge > 7 || s.lives > 8 || s.bombs > 8 || s.power > 400 ||
        s.oxygen >= 64 || s.hydrogen >= 384 || !info.count || info.count > maxReplaySteps ||
        motions > info.count || !stages || stages > 6 || (stages > 1 && s.mode != GameMode::Story) ||
        (s.difficulty < 4 ? s.stage >= 6 : s.stage != s.difficulty + 2) ||
        (s.mode == GameMode::Story && (s.stage || s.difficulty >= 4)) ||
        (s.mode == GameMode::Extra && s.stage != 6) ||
        (s.mode == GameMode::Omniverse && s.stage != 7) ||
        (s.mode == GameMode::Training ? !valid_training(s) : (s.section || s.attack)) ||
        (s.matchless && s.mode != GameMode::Practice) ||
        headerSize + info.count + motions * 12 + stages * recordSize + 4 > len) return info;
    info.lastStage = s.stage + stages - 1;
    std::memcpy(info.name.data(), src + 80, 8);
    info.format = ReplayFormat::Current;
    return info;
}

ReplayInfo legacy(const std::uint8_t* tail, Word len) {
    ReplayInfo info;
    auto& s = info.run;
    s.difficulty = read_u32(tail);
    const Word mode = read_u32(tail + 4);
    s.weapon = read_u32(tail + 8);
    info.lastStage = read_u32(tail + 12);
    info.count = read_u32(tail + 20);
    s.character = read_u32(tail + 24);
    if (!info.count || info.count > maxReplaySteps || info.count + 62 > len || s.difficulty > 5 ||
        mode > 2 || s.weapon > 2 || info.lastStage > 7 || s.character > 2 ||
        replay_checksum(read_u32(tail + 54), read_u32(tail + 28), read_u32(tail + 32)) != read_u32(tail + 58)) return info;
    s.mode = info.lastStage == 7 ? GameMode::Omniverse : info.lastStage == 6 ? GameMode::Extra :
             mode == 2 ? GameMode::Practice : GameMode::Story;
    s.stage = s.mode == GameMode::Story ? 0 : info.lastStage;
    if (s.difficulty < 4 ? s.stage >= 6 : s.stage != s.difficulty + 2) return {};
    if (s.stage == 7) {
        s.challenge = read_u32(tail + 16);
        if (s.challenge >= 8) return {};
    }
    std::memcpy(info.name.data(), tail + 28, 8);
    info.format = len == info.count + 62 ? ReplayFormat::Legacy : ReplayFormat::OldTouch;
    return info;
}

bool valid_point(const GameCheckpoint& p, const RunSpec& spec) {
    const auto u = [&](Word a) { return checkpoint::value(p.state, a); };
    if (p.state.size() != checkpoint::stateBytes || u(0xa74c08) >= 1024 ||
        u(0xa77390) > 7 || u(0xa733c0) > 25 || u(0xa8cd70) > 400 ||
        u(0xa78fe8)>3000 || u(0xa78fec)>1000 ||
        u(0xa78ff0)<1000 || u(0xa78ff0)>2000 || u(0xa78ff4)<2000 || u(0xa78ff4)>3000 ||
        u(0xa8ce48) == 0 || u(0xa7a234) >= 1000 || u(0xa7ea40) >= 80 ||
        u(0xa7eba4) > 166 || u(0xa7ea98) > 2 || p.music > 16) return false;
    if (spec.mode != GameMode::Training && p.stage < 7 && (u(0xa77390) || u(0xa733c0))) return false;
    if (p.stage == 7 && u(0xa77390) != spec.challenge) return false;
    const auto* bullet = p.state.data() + checkpoint::offset(0xa8e660);
    for (unsigned i = 0; i < 3000; ++i, bullet += 240)
        if (read_u32(bullet) && read_u32(bullet + 4) >= 40) return false;
    return true;
}

bool decode(const Bytes& bytes, ReplayData& data, int requested) {
    const auto* p = bytes.data();
    if (!current(p)) {
        static_cast<ReplayInfo&>(data) = legacy(p + bytes.size() - 62, Word(bytes.size()));
        if (data.format != ReplayFormat::Legacy) return false;
        data.inputs.assign(p, p + data.count);
        return true;
    }
    static_cast<ReplayInfo&>(data) = header(p, Word(bytes.size()));
    const auto* end = p + bytes.size() - 4;
    if (data.format != ReplayFormat::Current || mz_crc32(0, p, bytes.size() - 4) != read_u32(end)) return false;
    const Word motions = read_u32(p + 72), stages = read_u32(p + 76);
    if (requested >= int(stages)) return false;
    p += headerSize;
    data.inputs.assign(p, p + data.count);
    p += data.count;
    data.motion.reserve(motions);
    for (Word i = 0; i < motions; ++i, p += 12) {
        Word cursor = read_u32(p);
        float x = real(read_u32(p + 4)), y = real(read_u32(p + 8));
        if (cursor >= data.count || (i && data.motion.back().cursor >= cursor) ||
            !(x >= 8 && x <= 376 && y >= 16 && y <= 432)) return false;
        data.motion.push_back({cursor, x, y});
    }
    data.checkpoints.resize(stages);
    for (Word i = 0; i < stages; ++i) {
        if (end - p < recordSize) return false;
        auto& point = data.checkpoints[i];
        point.stage = read_u32(p);
        point.cursor = read_u32(p + 4);
        point.music = read_u32(p + 8);
        point.position.music = read_u32(p + 12);
        point.platformSeed = read_u32(p + 16);
        if (point.position.music > maxReplaySteps) return false;
        for (unsigned j=0; j<point.position.movies.size(); ++j) {
            auto& ticks = point.position.movies[j];
            ticks = read_u32(p + 20 + 4*j);
            if (ticks != MediaPosition::inactive && ticks > maxReplaySteps) return false;
        }
        const Word size = read_u32(p + recordSize - 4);
        p += recordSize;
        if (point.stage != data.run.stage + i || point.cursor >= data.count ||
            (i ? data.checkpoints[i-1].cursor >= point.cursor : point.cursor != 0) ||
            !size || end - p < size) return false;
        if (requested < 0 || int(i) == requested) {
            point.state.resize(checkpoint::stateBytes);
            mz_ulong out = point.state.size();
            if (mz_uncompress(point.state.data(), &out, p, size) != MZ_OK ||
                out != point.state.size() || !valid_point(point, data.run)) return false;
        }
        p += size;
    }
    return p == end;
}

const char* write_error(int code) {
    return code == ENOSPC ? "存储空间不足，无法写入录像" : "无法写入录像，请检查文件占用和目录权限";
}

bool encode(const ReplayData& data, Bytes& out) {
    const auto& s = data.run;
    out.insert(out.end(), signature, signature + 8);
    for (Word v : {version, Word(s.mode), s.difficulty, s.character, s.weapon, s.stage, s.challenge,
                   s.section, s.attack, s.lives, s.bombs, s.power, s.oxygen, s.hydrogen, Word(s.matchless),
                   Word(data.inputs.size()), Word(data.motion.size()), Word(data.checkpoints.size())}) put(out, v);
    out.insert(out.end(), data.name.begin(), data.name.end());
    out.insert(out.end(), data.inputs.begin(), data.inputs.end());
    for (const auto& e : data.motion) {
        put(out, e.cursor);
        put(out, bits(float(e.x)));
        put(out, bits(float(e.y)));
    }
    for (const auto& point : data.checkpoints) {
        if (point.state.size() != checkpoint::stateBytes) return false;
        for (Word v : {point.stage,point.cursor,point.music,point.position.music,point.platformSeed}) put(out,v);
        for (auto ticks : point.position.movies) put(out,ticks);
        const auto start = out.size();
        mz_ulong n = mz_compressBound(point.state.size());
        out.resize(start + 4 + n);
        if (mz_compress2(out.data() + start + 4, &n, point.state.data(), point.state.size(), MZ_BEST_SPEED) != MZ_OK) return false;
        for (unsigned i = 0; i < 4; ++i) out[start + i] = static_cast<std::uint8_t>(n >> (i * 8));
        out.resize(start + 4 + n);
    }
    put(out, Word(mz_crc32(0, out.data(), out.size())));
    return out.size() <= maxReplayBytes;
}
}

ReplayInfo describe_replay(const std::string& path) {
    std::ifstream file(fs::u8path(path), std::ios::binary | std::ios::ate);
    const auto len = file.tellg();
    if (len < 63 || len > maxReplayBytes) return {};
    std::uint8_t buf[headerSize]{};
    file.seekg(0);
    if (len >= headerSize && file.read(reinterpret_cast<char*>(buf), headerSize) && current(buf))
        return header(buf, Word(len));
    file.seekg(-62, std::ios::end);
    if (!file.read(reinterpret_cast<char*>(buf), 62)) return {};
    auto meta = legacy(buf, Word(len));
    if (meta.format == ReplayFormat::OldTouch) {
        if (len < meta.count + 82) return {};
        file.seekg(meta.count);
        if (!file.read(reinterpret_cast<char*>(buf), 20) || std::memcmp(buf, "THKKDM1", 8) ||
            read_u32(buf + 8) != 1 || read_u32(buf + 16) > meta.count ||
            len != std::streamoff(meta.count + 82 + 20 * read_u32(buf + 16))) return {};
    }
    return meta;
}

bool load_replay(const std::string& path, ReplayData& data, int requested) {
    data = {};
    std::ifstream file(fs::u8path(path), std::ios::binary | std::ios::ate);
    const auto len = file.tellg();
    if (len < 63 || len > maxReplayBytes) return false;
    Bytes bytes(static_cast<std::size_t>(len));
    file.seekg(0);
    return file.read(reinterpret_cast<char*>(bytes.data()), bytes.size()) && decode(bytes, data, requested);
}

bool same_recording(const std::string& path, const ReplayInfo& info, const ReplayData& incoming) {
    if (info.format != ReplayFormat::Current && info.format != ReplayFormat::Legacy) return false;
    if (info.format == ReplayFormat::Legacy && incoming.format == ReplayFormat::Current) return false;
    const auto& a = info.run;
    const auto& b = incoming.run;
    if (info.count != incoming.count || info.name != incoming.name || a.mode != b.mode ||
        a.difficulty != b.difficulty || a.character != b.character || a.weapon != b.weapon ||
        a.stage != b.stage || (a.stage == 7 && a.challenge != b.challenge) || a.matchless != b.matchless ||
        a.section != b.section || a.attack != b.attack) return false;
    ReplayData existing;
    if (!load_replay(path,existing) || existing.inputs != incoming.inputs ||
        existing.motion.size() != incoming.motion.size()) return false;
    if (existing.format == ReplayFormat::Legacy || incoming.format == ReplayFormat::Legacy)
        return existing.motion.empty();
    if (existing.checkpoints.size() != incoming.checkpoints.size()) return false;
    for (std::size_t i=0; i<existing.checkpoints.size(); ++i) {
        const auto& left = existing.checkpoints[i];
        const auto& right = incoming.checkpoints[i];
        if (left.cursor != right.cursor || left.state != right.state) return false;
    }
    return std::equal(existing.motion.begin(),existing.motion.end(),incoming.motion.begin(),
        [](const auto& l, const auto& r){return l.cursor==r.cursor && l.x==r.x && l.y==r.y;});
}

std::string preserve_original(const std::string& path) {
    const auto source = fs::u8path(path);
    const auto parent = source.parent_path();
    const bool imported = parent.filename() == "import";
    const auto root = imported ? parent.parent_path().parent_path() : parent.parent_path();
    auto dir = root / "replay-originals";
    if (imported) dir /= "import";
    std::error_code ec;
    fs::create_directories(dir,ec);
    auto dest = dir / source.filename();
    for (unsigned i=1; !ec && fs::exists(dest,ec); ++i) {
        std::ifstream a(source,std::ios::binary), b(dest,std::ios::binary);
        if (a && b && std::equal(std::istreambuf_iterator<char>(a),{},std::istreambuf_iterator<char>(b),{})) return {};
        dest = dir / fs::u8path(source.stem().u8string() + " (" + std::to_string(i) + ").rpy");
    }
    if (ec) return "无法访问旧录像备份目录";
    auto temp = dest;
    temp += ".writing";
    fs::copy_file(source,temp,fs::copy_options::overwrite_existing,ec);
    if (!ec) fs::rename(temp,dest,ec);
    if (!ec) return {};
    const bool full = ec == std::errc::no_space_on_device;
    if (fs::is_regular_file(temp,ec)) fs::remove(temp,ec);
    return full ? "存储空间不足，无法备份旧录像" : "旧录像备份失败，已保留原文件";
}

std::string save_replay(const std::string& path, const ReplayData& data) {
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
    if (!file) return write_error(errno);
    file.write(reinterpret_cast<const char*>(bytes.data()), bytes.size());
    const int writeError = file ? 0 : errno;
    file.close();
    if (!file) {
        const auto message = write_error(writeError ? writeError : errno);
        fs::remove(temp, ec);
        return message;
    }
    ReplayData checked;
    if (!load_replay(temp.u8string(), checked)) {
        fs::remove(temp, ec);
        return "新录像校验失败，未替换原文件";
    }
    fs::rename(temp, dest, ec);
    if (!ec) return {};
    fs::remove(temp, ec);
    return "无法替换录像文件";
}
}
