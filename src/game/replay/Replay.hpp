#pragma once
#include "simulation/background/Video.hpp"
#include "game/session/Run.hpp"
#include <array>
#include <string>
#include <vector>

namespace kaikeidou {
struct MoviePosition {
    std::uint32_t ticks = 0;
    bool playing = false;

    constexpr std::uint32_t encode() const { return (ticks << 1) | std::uint32_t(playing); }
    static constexpr MoviePosition decode(std::uint32_t value) { return {value >> 1, (value & 1) != 0}; }
};

struct MediaPosition {
    std::uint32_t music = 0;
    std::array<MoviePosition, movieLayers.size()> movies{};
};

struct GameCheckpoint {
    std::uint32_t stage = 0, cursor = 0, music = 0, platformSeed = 0;
    MediaPosition position;
    std::vector<std::uint8_t> state;
};

enum class ReplayFormat { Invalid, EightWay, Structured };

struct ReplayInfo {
    RunSpec run;
    std::array<char, 8> name{};
    std::uint32_t count = 0, lastStage = 0;
    ReplayFormat format = ReplayFormat::Invalid;
};

struct ReplayMotionEntry {
    std::uint32_t cursor;
    float x, y;
};

struct ReplayData : ReplayInfo {
    std::vector<std::uint8_t> inputs;
    std::vector<ReplayMotionEntry> motion;
    std::vector<GameCheckpoint> checkpoints;
};

constexpr unsigned maxReplaySteps = 1u << 20;
constexpr unsigned maxReplayBytes = 24u << 20;
std::string player_name(const ReplayInfo&);
ReplayInfo describe_replay(const std::string& path);
bool load_replay(const std::string& path, ReplayData& data, int requested = -1);
std::string save_replay(const std::string& path, const ReplayData& data);
bool same_recording(const std::string& path, const ReplayInfo& info, const ReplayData& incoming);
}
