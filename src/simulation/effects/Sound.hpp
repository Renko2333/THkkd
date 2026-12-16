#pragma once
#include <bitset>
namespace kaikeidou {
enum class SoundCue : unsigned {
    Confirm = 0,
    Cancel = 1,
    Select = 2,
    PlayerShot = 10,
    PlayerDeath = 11,
    Graze = 14,
    PowerUp = 15,
    Oxygen = 16,
    Hydrogen = 17,
    Bubble = 18,
    EnemyDeath = 21,
    EnemyHit = 22,
    Charge = 23,
    BossDeath = 30,
    Shot = 43,
    Switch = 44
};

struct SoundRequests {
    static constexpr unsigned channels = 100;
    std::bitset<channels> pending;

    void raise(unsigned channel) { pending[channel] = true; }
    void raise(SoundCue cue) { raise(static_cast<unsigned>(cue)); }
    bool contains(SoundCue cue) const { return pending[static_cast<unsigned>(cue)]; }
};
}
