#pragma once
#include "runtime/input/DirectInput.hpp"
#include <array>
#include <string>
#include <vector>

namespace kaikeidou {
enum class RunMode : std::uint32_t { Story, Extra, Omniverse, Practice, Training };

struct RunSpec {
    RunMode mode = RunMode::Story;
    std::uint32_t difficulty = 1, character = 0, weapon = 0, stage = 0, challenge = 0;
    std::uint32_t section = 0, attack = 0;
    std::uint32_t lives = 8, bombs = 8, power = 400, oxygen = 0, hydrogen = 0;
    bool matchless = false;
};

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
