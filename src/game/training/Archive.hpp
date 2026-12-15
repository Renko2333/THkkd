#pragma once
#include "game/replay/Replay.hpp"
#include "storage/Binary.hpp"

namespace kaikeidou {
struct GameState;
namespace training {
inline constexpr char signature[] = "THKTRAIN";
inline constexpr unsigned version = 1;
inline constexpr unsigned headerBytes = 24;
inline constexpr unsigned entryBytes = (5 + MediaPosition::slots.size()) * 4;

constexpr std::uint32_t key(const RunSpec& spec) {
    const auto route = (spec.difficulty * 3 + spec.character) * 3 + spec.weapon;
    const auto location = (route * 8 + spec.stage) * 8 + (spec.stage == 7 ? spec.challenge : 0u);
    return (location * 5 + spec.section) * 32 + spec.attack;
}

class Archive {
    std::vector<std::uint8_t> bytes_;

public:
    bool ready() const { return !bytes_.empty(); }
    bool open(std::vector<std::uint8_t> bytes);
    bool restore(const RunSpec& spec, GameState& world, MediaPosition& media, std::uint32_t& seed,
                 std::uint32_t& music) const;
};
}
}
