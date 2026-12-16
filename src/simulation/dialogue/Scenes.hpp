#pragma once
#include "simulation/dialogue/Script.hpp"
#include "simulation/stages/stage1/Dialogue.hpp"
#include "simulation/stages/stage2/Dialogue.hpp"
#include "simulation/stages/stage3/Dialogue.hpp"
#include "simulation/stages/stage4/Dialogue.hpp"
#include "simulation/stages/stage5/Dialogue.hpp"
#include "simulation/stages/stage6/Dialogue.hpp"
#include "simulation/stages/extra/Dialogue.hpp"

namespace kaikeidou::dialogue {
inline constexpr Script scripts[][3]{
    {stage1::reimu_before, stage1::marisa_before, stage1::sanae_before},
    {stage1::reimu_after, stage1::marisa_after, stage1::sanae_after},
    {stage2::reimu_before, stage2::marisa_before, stage2::sanae_before},
    {stage2::reimu_after, stage2::marisa_after, stage2::sanae_after},
    {stage3::midboss, stage3::midboss, stage3::midboss},
    {stage3::reimu_before, stage3::marisa_before, stage3::sanae_before},
    {stage3::reimu_after, stage3::marisa_after, stage3::sanae_after},
    {stage4::reimu_before, stage4::marisa_before, stage4::sanae_before},
    {stage4::reimu_after, stage4::marisa_after, stage4::sanae_after},
    {stage5::reimu_mid, stage5::marisa_mid, stage5::sanae_mid},
    {stage5::reimu_before, stage5::marisa_before, stage5::sanae_before},
    {stage5::reimu_after, stage5::marisa_after, stage5::sanae_after},
    {stage6::reimu_before, stage6::marisa_before, stage6::sanae_before},
    {extra::reimu_before, extra::marisa_before, extra::sanae_before},
    {extra::reimu_trio, extra::marisa_trio, extra::sanae_trio},
    {extra::reimu_after, extra::marisa_after, extra::sanae_after},
    {},
    {},
    {},
    {},
    {stage5::interlude20, stage5::interlude20, stage5::interlude20},
    {stage5::interlude21, stage5::interlude21, stage5::interlude21},
    {stage5::interlude22, stage5::interlude22, stage5::interlude22},
    {stage5::interlude23, stage5::interlude23, stage5::interlude23},
};

inline const Line& line(unsigned mode, unsigned character, unsigned number, bool playing) {
    const auto& script = scripts[mode][character];
    if (number - 1u >= script.length) return empty;
    const auto& row = script.lines[number - 1];
    return !playing && row.playingOnly ? empty : row;
}
}
