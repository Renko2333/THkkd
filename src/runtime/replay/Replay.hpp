#pragma once
#include "runtime/input/DirectInput.hpp"
#include "game/session/Run.hpp"
#include <array>
#include <string>
#include <vector>

namespace kaikeidou {
struct MediaPosition {
    static constexpr std::array<unsigned,4> slots{0,2,3,4};
    static constexpr std::uint32_t inactive = 0xffffffffu;
    std::uint32_t music = 0;
    std::array<std::uint32_t,slots.size()> movies{};
};

struct GameCheckpoint {
    std::uint32_t stage = 0, cursor = 0, music = 0, platformSeed = 0;
    MediaPosition position;
    std::vector<std::uint8_t> state;
};

enum class ReplayFormat { Invalid, Legacy, Current, OldTouch };

struct ReplayInfo {
    RunSpec run;
    std::array<char, 8> name{};
    std::uint32_t count = 0, lastStage = 0;
    ReplayFormat format = ReplayFormat::Invalid;
};

struct ReplayData : ReplayInfo {
    std::vector<std::uint8_t> inputs;
    std::vector<ReplayMotionEntry> motion;
    std::vector<GameCheckpoint> checkpoints;
};

constexpr unsigned maxReplaySteps = 1u << 20;
constexpr unsigned maxReplayBytes = 24u << 20;
ReplayInfo describe_replay(const std::string& path);
bool load_replay(const std::string& path, ReplayData& data, int requested = -1);
std::string save_replay(const std::string& path, const ReplayData& data);
bool same_recording(const std::string& path, const ReplayInfo& info, const ReplayData& incoming);
std::string preserve_original(const std::string& path);
}
