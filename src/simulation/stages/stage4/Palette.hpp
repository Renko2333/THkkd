#pragma once
#include "simulation/stages/StageState.hpp"

namespace kaikeidou::stages::stage4 {
inline std::array<std::uint32_t, 3> patternColor(const StageState& stage, std::uint32_t group) {
    const auto base = 10u + 10u * group;
    return {stage.integers[base], stage.integers[base + 1], stage.integers[base + 2]};
}
}
