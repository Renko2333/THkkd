#include "game/session/GameHost.hpp"
#include "game/training/Training.hpp"
#include "game/session/Session.hpp"
#include "core/player/ItemPickup.hpp"
#include "core/stages/ExBossEarlyTimelineConstants.hpp"
#include "core/stages/ExBossLateTimelineConstants.hpp"
#include "core/stages/ExBossMiddleTimelineConstants.hpp"
#include "core/stages/ExMidbossConstants.hpp"
#include "core/stages/Stage1BossConstants.hpp"
#include "core/stages/Stage2BossConstants.hpp"
#include "core/stages/Stage3BossTimelineConstants.hpp"
#include "core/stages/Stage3SecondConstants.hpp"
#include "core/stages/Stage4BossTimelineConstants.hpp"
#include "core/stages/Stage5BossTimelineConstants.hpp"
#include "core/stages/Stage5MidbossTimelineConstants.hpp"
#include "core/stages/Stage6BossTimelineConstants.hpp"
#include "core/stages/Stage6MidbossConstants.hpp"
#include <algorithm>
#include <filesystem>
#include <fstream>

namespace kaikeidou {
namespace {
constexpr Section sections[]{Section::Opening, Section::FirstHalf, Section::Midboss, Section::SecondHalf, Section::Boss};
constexpr const char* labels[]{"关卡开头","道中 Boss","道中后半","关底 Boss","道中前半"};
constexpr std::uint32_t RunSpec::*settings[]{
    &RunSpec::difficulty,&RunSpec::character,&RunSpec::weapon,&RunSpec::stage,&RunSpec::challenge,
    &RunSpec::section,&RunSpec::attack,&RunSpec::lives,&RunSpec::bombs,&RunSpec::power,&RunSpec::oxygen,&RunSpec::hydrogen
};
template<class... Names>
std::string by_rank(unsigned difficulty, const Names&... names) {
    const char* table[]{reinterpret_cast<const char*>(names.data())...};
    return table[difficulty];
}

bool bubble(unsigned stage, unsigned part, unsigned phase) {
    if (stage == 5 && part == 1) return phase == 4;
    if (part != 3) return false;
    if (stage == 4) return phase == 2 || phase == 5 || phase == 8 || phase == 10;
    if (stage == 5) return phase == 10;
    return stage == 6 && (phase == 8 || phase == 13);
}
}

const char* section_name(unsigned section) { return labels[section]; }

unsigned adjacent_section(const RunSpec& spec, int direction) {
    auto current = std::find(std::begin(sections),std::end(sections),Section(spec.section)) - sections;
    constexpr int count = int(std::size(sections));
    do current = (current + count + direction) % count;
    while (spec.stage == 5 && sections[current] == Section::SecondHalf);
    return unsigned(sections[current]);
}

bool valid_training(const RunSpec& s) {
    if (s.difficulty > 5 || s.character >= 3 || s.weapon >= 3 || s.challenge >= 8 ||
        (s.difficulty < 4 ? s.stage >= 6 : s.stage != s.difficulty + 2) ||
        s.section >= std::size(sections) || (s.stage == 5 && s.section == 2) || (s.stage == 7 && s.section) ||
        s.lives > 8 || s.bombs > 8 || s.power > 400 || s.oxygen >= 64 || s.hydrogen >= 384) return false;
    if (!s.attack) return true;
    const auto attacks = training_attacks(s);
    return std::any_of(attacks.begin(),attacks.end(),[&](const auto& a){return a.entry == s.attack;});
}

bool load_training(const std::string& root, RunSpec& spec) {
    RunSpec s;
    std::ifstream input(std::filesystem::u8path(root) / "training.ini");
    for (auto field : settings) if (!(input >> s.*field)) return false;
    if (!valid_training(s)) return false;
    spec = s;
    return true;
}

bool save_training(const std::string& root, const RunSpec& spec) {
    const auto path = std::filesystem::u8path(root) / "training.ini";
    auto temp = path;
    temp += ".writing";
    std::ofstream out(temp,std::ios::trunc);
    for (auto field : settings) out << spec.*field << '\n';
    out.close();
    if (!out) return false;
    std::error_code ec;
    std::filesystem::rename(temp,path,ec);
    return !ec;
}

std::vector<Attack> training_attacks(const RunSpec& spec) {
    const auto d = spec.difficulty, c = spec.character;
    std::vector<Attack> result{{0, "从头开始", false}};
    int index = 0;
    auto normal = [&](unsigned phase) { result.push_back({phase, "非符 " + std::to_string(++index), false}); };
    auto spell = [&](unsigned phase, std::string name) { result.push_back({phase, std::move(name), true}); };
    auto rank = [&](unsigned phase, const auto&... names) { spell(phase, by_rank(d,names...)); };
    if (spec.section == 1) {
        switch (spec.stage) {
        case 0:
            normal(1);
            if (d < 2) normal(2);
            else result.push_back({2,d == 2 ? "赌符「奇偶豪赌」" : "危险「高风险高回报」",false});
            break;
        case 1:
            normal(1);
            result.push_back({2,d < 2 ? "磁符「看不见的漩涡」" : "磁怪「俄勒冈漩涡」",false});
            break;
        case 2: {
            using namespace stage3_second_detail;
            normal(2);
            rank(3,name_6c6930,name_6c6948,name_6c6960,name_6c6978);
            break;
        }
        case 3: normal(1); break;
        case 4: {
            normal(1);
            BossStageContext b;
            stage5_midboss_timeline_detail::copy_spell_name(b,d);
            spell(2,reinterpret_cast<const char*>(b.spell_name.data()));
            break;
        }
        case 5: {
            constexpr unsigned first[]{0x6c62b0,0x6c62c4,0x6c62d8};
            constexpr unsigned second[]{0x6c62ec,0x6c6304,0x6c631c,0x6c632c};
            if (d == 3) spell(1,stage6_midboss_detail::spell_name(first[c]));
            spell(4,stage6_midboss_detail::spell_name(second[d]));
            break;
        }
        case 6:
            spell(1,ex_midboss_detail::spell_name(0x6c5f8c));
            spell(2,ex_midboss_detail::spell_name(0x6c5f9c));
            spell(3,ex_midboss_detail::spell_name(0x6c5fac));
            break;
        }
    } else if (spec.section == 3) {
        switch (spec.stage) {
        case 0:
            for (unsigned n = 0; n < 2; ++n) {
                std::uint8_t label[64]{};
                stage1_boss_detail::spell_name(label,n,d);
                normal(2*n+1);
                spell(2*n+2,reinterpret_cast<const char*>(label));
            }
            break;
        case 1: {
            using namespace stage2_boss_detail;
            normal(1);
            rank(2,name_6c6994,name_6c69a8,name_6c69bc,name_6c69d8);
            normal(3);
            rank(4,name_6c69f4,name_6c6a14,name_6c6a34,name_6c6a50);
            rank(5,name_6c6a70,name_6c6a88,name_6c6aa0,name_6c6ab8);
            break;
        }
        case 2: {
            using namespace stage3_boss_timeline_detail;
            normal(1);
            rank(3,name_6c67f4,name_6c6818,name_6c683c,name_6c6858);
            normal(4);
            rank(5,name_6c686c,name_6c6884,name_6c689c,name_6c68b4);
            normal(6);
            rank(7,name_6c68d0,name_6c68e8,name_6c6900,name_6c6918);
            break;
        }
        case 3: {
            using namespace stage4_boss_timeline_detail;
            normal(1);
            rank(2,name_6c653c,name_6c6558,name_6c6574,name_6c6588);
            normal(3);
            rank(4,name_6c659c,name_6c65bc,name_6c65dc,name_6c65f4);
            normal(5);
            rank(6,name_6c660c,name_6c6634,name_6c665c,name_6c6684);
            if (!c) rank(8,name_6c66ac,name_6c66c0,name_6c66d4,name_6c66e8);
            else if (c == 1) rank(8,name_6c66fc,name_6c6720,name_6c6744,name_6c6760);
            else rank(8,name_6c677c,name_6c67a0,name_6c67c4,name_6c67dc);
            break;
        }
        case 4: {
            using namespace stage5_boss_timeline_detail;
            normal(1);
            rank(2,name_6c633c,name_6c634c,name_6c635c,name_6c6374);
            normal(4);
            rank(5,name_6c6390,name_6c63ac,name_6c63c8,name_6c63e4);
            normal(7);
            rank(8,name_6c6400,name_6c641c,name_6c6438,name_6c6458);
            rank(10,name_6c6474,name_6c6488,name_6c64a4,name_6c64c0);
            break;
        }
        case 5: {
            using namespace stage6_boss_timeline_detail;
            normal(1);
            rank(2,name_6c5fc8,name_6c5fe4,name_6c6000,name_b410be);
            normal(3);
            rank(4,name_6c602c,name_6c6044,name_6c605c,name_6c6074);
            normal(5);
            rank(6,name_6c608c,name_6c60ac,name_6c60cc,name_6c60f0);
            normal(7);
            if (!c) rank(9,name_6c6108,name_6c6120,name_6c6138,name_6c6154);
            else if (c == 1) rank(9,name_6c6170,name_6c6190,name_6c61b0,name_6c61cc);
            else rank(9,name_6c61e8,name_6c6208,name_6c6228,name_6c6244);
            rank(10,name_6c6260,name_6c6278,name_6c6290,name_6c62a0);
            break;
        }
        case 6: {
            constexpr unsigned entry[]{2,4,6,8,11,13,16,17,20,22};
            constexpr unsigned labels[][3]{
                {0x6c5c54,0x6c5c78,0x6c5c94},{0x6c5cb4,0x6c5ccc,0x6c5ce8},{0x6c5d08,0x6c5d30,0x6c5d50},
                {0x6c5d68,0x6c5d80,0x6c5d98},{0x6c5db0,0x6c5dcc,0x6c5dec},{0x6c5e0c,0x6c5e28,0x6c5e48},
                {0x6c5e6c,0x6c5e94,0x6c5ec4},{0x6c5ef0,0x6c5f04,0x6c5f18},{0x6c5f2c,0x6c5f40,0x6c5f54},
                {0x6c5f6c,0x6c5f6c,0x6c5f6c}
            };
            constexpr unsigned nonspell[]{1,3,5,7,10,12,15,0,19,0};
            for (unsigned i = 0; i < std::size(entry); ++i) {
                if (nonspell[i]) normal(nonspell[i]);
                auto lookup = i < 3 ? ex_boss_early_timeline_detail::spell_name :
                    i < 6 ? ex_boss_middle_timeline_detail::spell_name : ex_boss_late_timeline_detail::spell_name;
                spell(entry[i],lookup(labels[i][c]));
            }
            break;
        }
        }
    }
    return result;
}

void GameSession::apply_resources() {
    auto& s = tape_.run;
    auto& player = world_.player;
    player = initial_player_;
    player.lives = s.lives;
    player.bombs = s.bombs;
    player.power = s.power;
    player.oxygen = s.oxygen;
    player.hydrogen = s.hydrogen;
    world_.shots = {};
    world_.options = initial_options_;
    reset_player_options(world_.options,player,world_.options_context,0,item_pickup_detail::power_level(s.power,24));
    synchronize();
}

bool GameSession::start_section() {
    initial_player_ = world_.player;
    initial_options_ = world_.options;
    if (tape_.run.section != 0 && tape_.run.stage != 7) {
        preparing_ = true;
        world_.savedata.options[0] = 1;
        synchronize();
        speed(true);
        return true;
    }
    apply_resources();
    return snapshot();
}

bool GameSession::prepare_section() {
    const auto& spec = tape_.run;
    const auto& l = world_.lifecycle;
    auto& input = host_.direct_motion.buf;
    input.keys.fill(0);
    input.pad_state = 0;
    input.touch_enabled = input.pointer_active = 0;
    const bool start = Section(spec.section) == Section::FirstHalf ?
        world_.enemies.next_id != 0 : (l.part == spec.section && l.subphase == spec.attack);
    if (start) {
        preparing_ = false;
        auto media = host_.position();
        media.music = 0;
        reset_progress();
        host_.position(media);
        world_.savedata.options[0] = 0;
        apply_resources();
        speed(false);
        return snapshot();
    }
    if (l.stage != spec.stage || l.scene || world_.menu.outer_scene != 100 || world_.replay.cursor >= 150000)
        return fail("该练习段落无法进入");
    if (bubble(l.stage,l.part,l.subphase)) {
        for (auto& circle : world_.projectiles.secondary) {
            if (circle.active == 1 && !circle.phase && circle.targetRadius) {
                world_.player.position = circle.position;
                break;
            }
        }
    } else {
        input.keys[44] = 1;
        input.keys[29] = world_.fire.fire_lock && !(world_.replay.cursor & 1);
    }
    return step() || fail("练习准备中断");
}
}
