#pragma once
#include <cstdint>

namespace kaikeidou {
enum class Challenge : std::uint32_t {
    TanukiSlumber,
    MotherAndDaughter,
    Flood,
    Creation,
    Samsara,
    Origin,
    Stars,
    Light
};
enum class ChallengePhase : std::uint32_t { Entrance, Attack, Result, Retreat };

enum class Stage1Midboss : std::uint32_t { Entrance, Nonspell, GambleOrNonspell, Retreat };
enum class Stage1Attack : std::uint32_t {
    Dialogue,
    FirstNonspell,
    MudBoat,
    SecondNonspell,
    TanukiWar,
    Defeat,
    Clear
};

enum class Stage2Midboss : std::uint32_t { Entrance, Nonspell, MagneticWhirlpool, Retreat };
enum class Stage2Attack : std::uint32_t {
    Dialogue,
    FirstNonspell,
    Ammonite,
    SecondNonspell,
    BubbleRing,
    NarutoWhirlpool,
    Defeat,
    Clear
};

enum class Stage3Midboss : std::uint32_t { Entrance, Prepare, Nonspell, BottomlessLadle, Retreat };
enum class Stage3Attack : std::uint32_t {
    Entrance,
    FirstNonspell,
    Dialogue,
    SwallowForecast,
    SecondNonspell,
    Storm,
    ThirdNonspell,
    Biwa,
    Defeat,
    Clear
};

enum class Stage4Midboss : std::uint32_t { Entrance, Nonspell, Retreat };
enum class Stage4Attack : std::uint32_t {
    Dialogue,
    FirstNonspell,
    Mirage,
    SecondNonspell,
    SensoryDeprivation,
    ThirdNonspell,
    Perspective,
    Transition,
    PilotSpell,
    Defeat,
    Clear
};

enum class Stage5Midboss : std::uint32_t { Entrance, Nonspell, Chorus, Retreat };
enum class Stage5Attack : std::uint32_t {
    Entrance,
    FirstNonspell,
    WaterDanceBubble,
    WaterDance,
    SecondNonspell,
    SeasonalDanceBubble,
    SeasonalDance,
    ThirdNonspell,
    CiderBubbles,
    Cider,
    KaguraBubbles,
    Kagura,
    Defeat,
    Clear
};

enum class Stage6Midboss : std::uint32_t {
    LunaticEntrance,
    PilotSpell,
    Retreat,
    Entrance,
    SilentSirenBubble,
    SilentSiren,
    Defeat
};
enum class Stage6Attack : std::uint32_t {
    Dialogue,
    FirstNonspell,
    Birth,
    SecondNonspell,
    Evolution,
    ThirdNonspell,
    OceanTrench,
    FourthNonspell,
    Transition,
    PilotSpell,
    MarineBenefitBubble,
    MarineBenefit,
    Defeat,
    Clear
};

enum class ExtraMidboss : std::uint32_t { Entrance, HighTide, LowTide, SaltMill, Retreat };
enum class ExtraAttack : std::uint32_t {
    Dialogue,
    FirstNonspell,
    Gift,
    SecondNonspell,
    Ascension,
    ThirdNonspell,
    Memory,
    FourthNonspell,
    PhysicsBubble,
    Physics,
    FifthNonspell,
    Universe,
    SixthNonspell,
    DanceBubbles,
    Dance,
    SeventhNonspell,
    Sky,
    Light,
    Split,
    EighthNonspell,
    Time,
    Defeat,
    SpaceTime,
    Collapse,
    ClosingDialogue,
    Clear
};
}
