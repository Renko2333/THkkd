#pragma once
#include <cstdint>

namespace kaikeidou {
enum class SoundCue : unsigned {
    Confirm,
    Cancel,
    Select,
    PlayerDeath,
    Graze,
    PowerUp,
    Oxygen,
    Hydrogen,
    Bubble,
    EnemyDeath,
    EnemyHit,
    Charge,
    BossDeath,
    Shot,
    Switch,
    PlayerShot,
    Burst,
    Volley,
    Count
};

constexpr std::uint32_t soundBit(SoundCue cue) { return 1u << static_cast<unsigned>(cue); }

class SoundRequests {
    std::uint32_t pending = 0;

public:
    void raise(SoundCue cue) { pending |= soundBit(cue); }
    void reset() { pending = 0; }
    bool contains(SoundCue cue) const { return pending & soundBit(cue); }
    bool anyOf(std::uint32_t mask) const { return pending & mask; }
};
}
