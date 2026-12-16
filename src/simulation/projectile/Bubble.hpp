#pragma once
#include "simulation/Position.hpp"
#include <array>
#include <cstdint>

namespace kaikeidou {
enum class BubbleBehavior : std::uint32_t {
    Inactive = 0,
    Tracking = 75,
    Fixed = 80,
    Boss = 82,
    Cider = 83,
    CiderBurst = 84,
    SilentSiren = 87,
    SirenPulse = 88,
    MarineBenefit = 106,
    BraneEntry = 146,
    Brane = 147,
    EggEntry = 149,
    ColdEquations = 151,
    CosmicDance = 158,
    Danse = 163,
    Rebirth = 166,
    Tree = 208,
};

enum class BubblePhase : std::uint32_t { Forming, Active, Burst, Clearing = UINT32_MAX };

struct Bubble {
    std::uint32_t active = 0;
    BubbleBehavior behavior = BubbleBehavior::Inactive;
    std::uint32_t age = 0, touching = 0;
    Position position;
    std::uint64_t radius = 0, targetRadius = 0;
    std::array<std::uint64_t, 3> color{};
    BubblePhase phase = BubblePhase::Forming;
    std::array<std::uint32_t, 9> counters{};
    std::array<std::uint64_t, 10> values{};

    void form(BubbleBehavior next) {
        behavior = next;
        touching = 0;
        phase = BubblePhase::Forming;
    }

    void activate(std::uint64_t size) {
        phase = BubblePhase::Active;
        radius = size;
    }
    void activate() { activate(targetRadius); }

    std::uint64_t& ciderTargetY() { return values[0]; }
    std::uint64_t& kaguraAngle() { return values[0]; }
    std::uint64_t& sirenInterval() { return values[0]; }
    std::uint64_t& braneAttraction() { return values[0]; }
    std::uint32_t& pulseTicks() { return counters[0]; }

    struct CosmicOrbit {
        std::uint64_t &angle, &distance, &step, &acceleration;
    };
    CosmicOrbit cosmic() { return {values[0], values[1], values[2], values[3]}; }

    struct RebirthOrbit {
        std::uint64_t &angle, &distance, &targetAngle, &targetDistance, &angleDivisor, &distanceDivisor;
    };
    RebirthOrbit rebirth() { return {values[0], values[1], values[2], values[3], values[4], values[5]}; }
};
}
