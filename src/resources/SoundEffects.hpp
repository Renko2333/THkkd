#pragma once
#include "simulation/effects/Sound.hpp"
#include <string_view>
namespace kaikeidou {
struct SoundSource {
    SoundCue cue;
    std::string_view path;
};

inline constexpr SoundSource effectSounds[] = {{SoundCue::Confirm, "dat/se/ok.wav"},
                                               {SoundCue::Cancel, "dat/se/back.wav"},
                                               {SoundCue::Select, "dat/se/select.wav"},
                                               {SoundCue::PlayerDeath, "dat/se/pDeath.wav"},
                                               {SoundCue::Graze, "dat/se/graze.wav"},
                                               {SoundCue::PowerUp, "dat/se/powerUp.wav"},
                                               {SoundCue::Oxygen, "dat/se/oUp.wav"},
                                               {SoundCue::Hydrogen, "dat/se/hUp.wav"},
                                               {SoundCue::Bubble, "dat/se/awa00.wav"},
                                               {SoundCue::EnemyDeath, "dat/se/qDeath.wav"},
                                               {SoundCue::EnemyHit, "dat/se/qHit.wav"},
                                               {SoundCue::Charge, "dat/se/tame.wav"},
                                               {SoundCue::BossDeath, "dat/se/bDeath.wav"},
                                               {SoundCue::Shot, "dat/se/qShot02.wav"},
                                               {SoundCue::Switch, "dat/se/maborosiKirikae.wav"}};

inline constexpr auto effectMask = [] {
    std::uint32_t mask = 0;
    for (const auto& effect : effectSounds) mask |= soundBit(effect.cue);
    return mask;
}();
}
