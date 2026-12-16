#include "simulation/stages/AttackPhase.hpp"
#include "game/session/GameHost.hpp"
#include "game/training/Training.hpp"
#include "game/session/Session.hpp"
#include "simulation/item/ItemPickup.hpp"
#include <algorithm>
#include <filesystem>
#include <fstream>

namespace kaikeidou {
namespace {
constexpr Section sections[]{Section::Opening, Section::FirstHalf, Section::Midboss, Section::SecondHalf,
                             Section::Boss};
constexpr const char* labels[]{"关卡开头", "道中 Boss", "道中后半", "关底 Boss", "道中前半"};
constexpr std::uint32_t RunSpec::*settings[]{&RunSpec::difficulty, &RunSpec::character, &RunSpec::weapon,
                                             &RunSpec::stage,      &RunSpec::challenge, &RunSpec::section,
                                             &RunSpec::attack,     &RunSpec::lives,     &RunSpec::bombs,
                                             &RunSpec::power,      &RunSpec::oxygen,    &RunSpec::hydrogen};
}

const char* section_name(unsigned section) {
    return labels[section];
}

unsigned adjacent_section(const RunSpec& spec, int direction) {
    auto current = std::find(std::begin(sections), std::end(sections), Section(spec.section)) - sections;
    constexpr int count = int(std::size(sections));
    do
        current = (current + count + direction) % count;
    while (spec.stage == 5 && sections[current] == Section::SecondHalf);
    return unsigned(sections[current]);
}

bool valid_training(const RunSpec& s) {
    if (s.difficulty > 5 || s.character >= 3 || s.weapon >= 3 || s.challenge >= 8 ||
        (s.difficulty < 4 ? s.stage >= 6 : s.stage != s.difficulty + 2) || s.section >= std::size(sections) ||
        (s.stage == 5 && s.section == 2) || (s.stage == 7 && s.section) || s.lives > 8 || s.bombs > 8 ||
        s.power > 400 || s.oxygen >= 64 || s.hydrogen >= 384)
        return false;
    if (!s.attack) return true;
    const auto attacks = training_attacks(s);
    return attacks.find(s.attack) != nullptr;
}

bool load_training(const std::string& root, RunSpec& spec) {
    RunSpec s;
    std::ifstream input(std::filesystem::u8path(root) / "training.ini");
    for (auto field : settings)
        if (!(input >> s.*field)) return false;
    if (!valid_training(s)) return false;
    spec = s;
    return true;
}

bool save_training(const std::string& root, const RunSpec& spec) {
    const auto path = std::filesystem::u8path(root) / "training.ini";
    auto temp = path;
    temp += ".writing";
    std::ofstream out(temp, std::ios::trunc);
    for (auto field : settings)
        out << spec.*field << '\n';
    out.close();
    if (!out) return false;
    std::error_code ec;
    std::filesystem::rename(temp, path, ec);
    return !ec;
}

const Attack* Attacks::find(unsigned phase) const {
    for (const auto& attack : *this)
        if (attack.entry == phase) return &attack;
    return nullptr;
}

Attacks training_attacks(const RunSpec& spec) {
    using namespace spells;
    const auto d = spec.difficulty, c = spec.character;
    Attacks list;
    if (spec.section == unsigned(Section::Midboss)) {
        switch (spec.stage) {
        case 0:
            list.add(Stage1Midboss::Nonspell);
            list.add(Stage1Midboss::GambleOrNonspell, d < 2 ? SpellCard{} : Gamble(d));
            break;
        case 1:
            list.add(Stage2Midboss::Nonspell);
            list.add(Stage2Midboss::MagneticWhirlpool, MagneticWhirlpool(d));
            break;
        case 2:
            list.add(Stage3Midboss::Nonspell);
            list.add(Stage3Midboss::BottomlessLadle, BottomlessLadle(d));
            break;
        case 3: list.add(Stage4Midboss::Nonspell); break;
        case 4:
            list.add(Stage5Midboss::Nonspell);
            list.add(Stage5Midboss::Chorus, Chorus(d));
            break;
        case 5: {
            constexpr SpellCard first[]{RedAndPurple, BlueAndRed, GreenAndPurple};
            if (d == 3) list.add(Stage6Midboss::PilotSpell, first[c]);
            list.add(Stage6Midboss::SilentSirenBubble, SilentSiren(d));
            break;
        }
        case 6:
            list.add(ExtraMidboss::HighTide, HighTide);
            list.add(ExtraMidboss::LowTide, LowTide);
            list.add(ExtraMidboss::SaltMill, SaltMill);
            break;
        }
    } else if (spec.section == unsigned(Section::Boss)) {
        switch (spec.stage) {
        case 0:
            list.add(Stage1Attack::FirstNonspell);
            list.add(Stage1Attack::MudBoat, MudBoat(d));
            list.add(Stage1Attack::SecondNonspell);
            list.add(Stage1Attack::TanukiWar, TanukiWar(d));
            break;
        case 1:
            list.add(Stage2Attack::FirstNonspell);
            list.add(Stage2Attack::Ammonite, Ammonite(d));
            list.add(Stage2Attack::SecondNonspell);
            list.add(Stage2Attack::BubbleRing, BubbleRing(d));
            list.add(Stage2Attack::NarutoWhirlpool, NarutoWhirlpool(d));
            break;
        case 2:
            list.add(Stage3Attack::FirstNonspell);
            list.add(Stage3Attack::SwallowForecast, SwallowForecast(d));
            list.add(Stage3Attack::SecondNonspell);
            list.add(Stage3Attack::Storm, Storm(d));
            list.add(Stage3Attack::ThirdNonspell);
            list.add(Stage3Attack::Biwa, Biwa(d));
            break;
        case 3: {
            constexpr RankedSpell final[]{DreamSeal, AstralProjection, PhantomMirror};
            list.add(Stage4Attack::FirstNonspell);
            list.add(Stage4Attack::Mirage, Mirage(d));
            list.add(Stage4Attack::SecondNonspell);
            list.add(Stage4Attack::SensoryDeprivation, SensoryDeprivation(d));
            list.add(Stage4Attack::ThirdNonspell);
            list.add(Stage4Attack::Perspective, Perspective(d));
            list.add(Stage4Attack::PilotSpell, final[c](d));
            break;
        }
        case 4:
            list.add(Stage5Attack::FirstNonspell);
            list.add(Stage5Attack::WaterDanceBubble, WaterDance(d));
            list.add(Stage5Attack::SecondNonspell);
            list.add(Stage5Attack::SeasonalDanceBubble, SeasonalDance(d));
            list.add(Stage5Attack::ThirdNonspell);
            list.add(Stage5Attack::CiderBubbles, Cider(d));
            list.add(Stage5Attack::KaguraBubbles, Kagura(d));
            break;
        case 5: {
            constexpr RankedSpell fourth[]{Animal, Mineral, Plant};
            list.add(Stage6Attack::FirstNonspell);
            list.add(Stage6Attack::Birth, Birth(d));
            list.add(Stage6Attack::SecondNonspell);
            list.add(Stage6Attack::Evolution, Evolution(d));
            list.add(Stage6Attack::ThirdNonspell);
            list.add(Stage6Attack::OceanTrench, OceanTrench(d));
            list.add(Stage6Attack::FourthNonspell);
            list.add(Stage6Attack::PilotSpell, fourth[c](d));
            list.add(Stage6Attack::MarineBenefitBubble, MarineBenefit(d));
            break;
        }
        case 6: {
            constexpr SpellCard cards[][3]{{SurpriseGarden, PandoraTurtle, ForbiddenPresent},
                                           {HigherSelf, Projection, AscendedMaster},
                                           {AkashicRecord, BroomStar, Rewind},
                                           {Brane, ChickenAndEgg, ColdEquations},
                                           {ParallelMaze, ReversibleUniverse, LayeredGravity},
                                           {CosmicDance, DanseMacabre, RebirthDance},
                                           {Skylark, Maelstrom, SpaceTimeWeapon},
                                           {White, Black, Rainbow},
                                           {Future, Past, Present}};
            list.add(ExtraAttack::FirstNonspell);
            list.add(ExtraAttack::Gift, cards[0][c]);
            list.add(ExtraAttack::SecondNonspell);
            list.add(ExtraAttack::Ascension, cards[1][c]);
            list.add(ExtraAttack::ThirdNonspell);
            list.add(ExtraAttack::Memory, cards[2][c]);
            list.add(ExtraAttack::FourthNonspell);
            list.add(ExtraAttack::PhysicsBubble, cards[3][c]);
            list.add(ExtraAttack::FifthNonspell);
            list.add(ExtraAttack::Universe, cards[4][c]);
            list.add(ExtraAttack::SixthNonspell);
            list.add(ExtraAttack::DanceBubbles, cards[5][c]);
            list.add(ExtraAttack::SeventhNonspell);
            list.add(ExtraAttack::Sky, cards[6][c]);
            list.add(ExtraAttack::Light, cards[7][c]);
            list.add(ExtraAttack::EighthNonspell);
            list.add(ExtraAttack::Time, cards[8][c]);
            list.add(ExtraAttack::SpaceTime, SpaceTime);
            break;
        }
        }
    }
    return list;
}

bool GameSession::start_section() {
    const auto& spec = tape_.run;
    if (spec.section) {
        if (!entries_.ready() && !entries_.open(host_.trainingData())) return fail("练习入口数据读取失败");
        MediaPosition media;
        std::uint32_t track;
        if (!entries_.restore(spec, world_, media, host_.platform_seed, track)) return fail("练习入口数据无效");
        host_.restoreScenery();
        host_.music.restore(track, false);
        host_.position(media);
        host_.sync_video();
    }
    auto& player = world_.player;
    player.lives = spec.lives;
    player.bombs = spec.bombs;
    player.power = spec.power;
    player.oxygen = spec.oxygen;
    player.hydrogen = spec.hydrogen;
    reset_player_options(world_.options, player, world_.options_context, 0,
                         item_pickup_detail::power_level(spec.power, 24));
    return snapshot();
}
}
