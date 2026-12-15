#pragma once
#include <cstdint>

namespace kaikeidou {
struct SpellCard {
    std::uint32_t number = 0;
};

struct RankedSpell {
    std::uint32_t first;
    std::uint32_t firstRank = 0;
    constexpr SpellCard operator()(std::uint32_t rank) const { return {first + (rank - firstRank)}; }
};

namespace spells {
inline constexpr RankedSpell Gamble{1, 2};
inline constexpr RankedSpell MudBoat{3};
inline constexpr RankedSpell TanukiWar{7};
inline constexpr RankedSpell MagneticWhirlpool{11};
inline constexpr RankedSpell Ammonite{15};
inline constexpr RankedSpell BubbleRing{19};
inline constexpr RankedSpell NarutoWhirlpool{23};
inline constexpr RankedSpell BottomlessLadle{27};
inline constexpr RankedSpell SwallowForecast{31};
inline constexpr RankedSpell Storm{35};
inline constexpr RankedSpell Biwa{39};
inline constexpr RankedSpell Mirage{43};
inline constexpr RankedSpell SensoryDeprivation{47};
inline constexpr RankedSpell Perspective{51};
inline constexpr RankedSpell DreamSeal{55};
inline constexpr RankedSpell AstralProjection{59};
inline constexpr RankedSpell PhantomMirror{63};
inline constexpr RankedSpell Chorus{67};
inline constexpr RankedSpell WaterDance{71};
inline constexpr RankedSpell SeasonalDance{75};
inline constexpr RankedSpell Cider{79};
inline constexpr RankedSpell Kagura{83};
inline constexpr SpellCard RedAndPurple{87};
inline constexpr SpellCard BlueAndRed{88};
inline constexpr SpellCard GreenAndPurple{89};
inline constexpr RankedSpell SilentSiren{90};
inline constexpr RankedSpell Birth{94};
inline constexpr RankedSpell Evolution{98};
inline constexpr RankedSpell OceanTrench{102};
inline constexpr RankedSpell Animal{106};
inline constexpr RankedSpell Mineral{110};
inline constexpr RankedSpell Plant{114};
inline constexpr RankedSpell MarineBenefit{118};
inline constexpr SpellCard HighTide{122};
inline constexpr SpellCard LowTide{123};
inline constexpr SpellCard SaltMill{124};
inline constexpr SpellCard SurpriseGarden{125};
inline constexpr SpellCard PandoraTurtle{126};
inline constexpr SpellCard ForbiddenPresent{127};
inline constexpr SpellCard HigherSelf{128};
inline constexpr SpellCard Projection{129};
inline constexpr SpellCard AscendedMaster{130};
inline constexpr SpellCard AkashicRecord{131};
inline constexpr SpellCard BroomStar{132};
inline constexpr SpellCard Rewind{133};
inline constexpr SpellCard Brane{134};
inline constexpr SpellCard ChickenAndEgg{135};
inline constexpr SpellCard ColdEquations{136};
inline constexpr SpellCard ParallelMaze{137};
inline constexpr SpellCard ReversibleUniverse{138};
inline constexpr SpellCard LayeredGravity{139};
inline constexpr SpellCard CosmicDance{140};
inline constexpr SpellCard DanseMacabre{141};
inline constexpr SpellCard RebirthDance{142};
inline constexpr SpellCard Skylark{143};
inline constexpr SpellCard Maelstrom{144};
inline constexpr SpellCard SpaceTimeWeapon{145};
inline constexpr SpellCard White{146};
inline constexpr SpellCard Black{147};
inline constexpr SpellCard Rainbow{148};
inline constexpr SpellCard Future{149};
inline constexpr SpellCard Past{150};
inline constexpr SpellCard Present{151};
inline constexpr SpellCard SpaceTime{152};
inline constexpr SpellCard TanukiSlumber{153};
inline constexpr SpellCard MotherAndDaughter{154};
inline constexpr SpellCard Flood{155};
inline constexpr SpellCard Creation{156};
inline constexpr SpellCard Samsara{157};
inline constexpr SpellCard BirthdayEve{158};
inline constexpr SpellCard TreeOfKnowledge{159};
inline constexpr SpellCard Lilith{160};
inline constexpr SpellCard WhiteStar{161};
inline constexpr SpellCard DefyingFate{162};
inline constexpr SpellCard SaltAndLight{163};
inline constexpr SpellCard BlackStar{164};
inline constexpr SpellCard LifeAndDeath{165};
inline constexpr SpellCard MoreLight{166};

constexpr SpellCard challenge(unsigned index, unsigned pilot) {
    constexpr SpellCard common[]{TanukiSlumber, MotherAndDaughter, Flood, Creation, Samsara};
    constexpr SpellCard byPilot[][3]{{BirthdayEve, TreeOfKnowledge, Lilith},
                                     {WhiteStar, DefyingFate, SaltAndLight},
                                     {BlackStar, LifeAndDeath, MoreLight}};
    return index < 5 ? common[index] : byPilot[index - 5][pilot];
}
}
}
