#pragma once
#include <cstdint>

namespace kaikeidou {
enum class BulletKind : std::uint32_t {
    Pellet = 0,
    Round = 1,
    Orb = 2,
    Stud = 3,
    Bead = 4,
    Disc = 5,
    Pearl = 9,
    Rice = 10,
    Oval = 11,
    Petal = 12,
    SolidRice = 14,
    SolidOval = 15,
    Tile = 16,
    Panel = 17,
    LargeOrb = 18,
    ColossalOrb = 19,
    InsetPellet = 20,
    Core = 21,
    Familiar = 22,
    SmallCore = 23,
    LargeCore = 24,
    Hexagram = 25,
    GiantOrb = 26,
    InnerOrb = 27,
    OuterOrb = 28,
    PulseRing = 29,
    HeavyOrb = 30,
    Halo = 31,
    PlayerImage = 32,
    InvertedRound = 33,
    Oxygen = 34,
    DarkPellet = 35,
    DarkBead = 36,
    DarkHalo = 37,
    Count
};
}
