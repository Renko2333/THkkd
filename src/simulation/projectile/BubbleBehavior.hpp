#pragma once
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
}
