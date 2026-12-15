#include "game/session/GameHost.hpp"
#include "game/training/Training.hpp"
#include "game/session/Session.hpp"
#include "core/player/ItemPickup.hpp"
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
            list.add(1);
            list.add(2, d < 2 ? SpellCard{} : Gamble(d));
            break;
        case 1:
            list.add(1);
            list.add(2, MagneticWhirlpool(d));
            break;
        case 2:
            list.add(2);
            list.add(3, BottomlessLadle(d));
            break;
        case 3: list.add(1); break;
        case 4:
            list.add(1);
            list.add(2, Chorus(d));
            break;
        case 5: {
            constexpr SpellCard first[]{RedAndPurple, BlueAndRed, GreenAndPurple};
            if (d == 3) list.add(1, first[c]);
            list.add(4, SilentSiren(d));
            break;
        }
        case 6:
            list.add(1, HighTide);
            list.add(2, LowTide);
            list.add(3, SaltMill);
            break;
        }
    } else if (spec.section == unsigned(Section::Boss)) {
        switch (spec.stage) {
        case 0:
            list.add(1);
            list.add(2, MudBoat(d));
            list.add(3);
            list.add(4, TanukiWar(d));
            break;
        case 1:
            list.add(1);
            list.add(2, Ammonite(d));
            list.add(3);
            list.add(4, BubbleRing(d));
            list.add(5, NarutoWhirlpool(d));
            break;
        case 2:
            list.add(1);
            list.add(3, SwallowForecast(d));
            list.add(4);
            list.add(5, Storm(d));
            list.add(6);
            list.add(7, Biwa(d));
            break;
        case 3: {
            constexpr RankedSpell final[]{DreamSeal, AstralProjection, PhantomMirror};
            list.add(1);
            list.add(2, Mirage(d));
            list.add(3);
            list.add(4, SensoryDeprivation(d));
            list.add(5);
            list.add(6, Perspective(d));
            list.add(8, final[c](d));
            break;
        }
        case 4:
            list.add(1);
            list.add(2, WaterDance(d));
            list.add(4);
            list.add(5, SeasonalDance(d));
            list.add(7);
            list.add(8, Cider(d));
            list.add(10, Kagura(d));
            break;
        case 5: {
            constexpr RankedSpell fourth[]{Animal, Mineral, Plant};
            list.add(1);
            list.add(2, Birth(d));
            list.add(3);
            list.add(4, Evolution(d));
            list.add(5);
            list.add(6, OceanTrench(d));
            list.add(7);
            list.add(9, fourth[c](d));
            list.add(10, MarineBenefit(d));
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
            list.add(1);
            list.add(2, cards[0][c]);
            list.add(3);
            list.add(4, cards[1][c]);
            list.add(5);
            list.add(6, cards[2][c]);
            list.add(7);
            list.add(8, cards[3][c]);
            list.add(10);
            list.add(11, cards[4][c]);
            list.add(12);
            list.add(13, cards[5][c]);
            list.add(15);
            list.add(16, cards[6][c]);
            list.add(17, cards[7][c]);
            list.add(19);
            list.add(20, cards[8][c]);
            list.add(22, SpaceTime);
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
        world_.resources.part = world_.stage.part;
        if (world_.stage.index == 1 && world_.resources.integers[0] >= 2)
            host_.delete_graph(world_.resources.handles[2], 0);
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
