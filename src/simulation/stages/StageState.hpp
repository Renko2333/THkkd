#pragma once
#include "simulation/player/Loadout.hpp"
#include "simulation/stages/AttackPhase.hpp"
#include <array>
#include <cstdint>

namespace kaikeidou {
enum class StagePart : std::uint32_t { FirstHalf, Midboss, SecondHalf, Boss };

struct StageState {
    std::uint32_t index = 0, part = 0, subphase = 0, frame = 0;
    Loadout loadout;
    std::uint32_t difficulty = 0, practice = 0;
    std::uint32_t scene = 0, scene_phase = 0, scene_selection = 0;
    std::uint8_t flash = 0;
    std::uint32_t bossHpMultiplier = 0;
    std::array<std::uint32_t, 40> integers{};
    std::array<std::uint64_t, 30> reals{};

    constexpr StagePart section() const { return static_cast<StagePart>(part); }
    template <class Phase> constexpr Phase phase() const { return static_cast<Phase>(subphase); }
    template <class Phase> void enter(Phase target, std::uint32_t initialFrame = 0) {
        subphase = static_cast<std::uint32_t>(target);
        frame = initialFrame;
    }
    void advancePhase() {
        ++subphase;
        frame = 0;
    }
    void advancePart() {
        ++part;
        subphase = 0;
        frame = 0;
    }
    void advanceStage() {
        ++index;
        part = subphase = frame = 0;
    }
};
}
