#include "game/session/Runtime.hpp"
#include "core/shared/FloorToInt32.hpp"
#include "core/player/PlayerOptions.hpp"
#include <cstring>

namespace kaikeidou {
namespace {
constexpr std::array<std::string_view, 9> bombNames{
    "\xb3\xe0\xb7\xfb\xa1\xb8\xba\xec\xcd\xe2\xbd\xe1\xbd\xe7\xa1\xb9",
    "\xd6\xec\xb7\xfb\xa1\xb8\xc3\xce\xcf\xeb\xc3\xee\xd6\xec\xa1\xb9",
    "\xe7\xb3\xb7\xfb\xa1\xb8\xd2\xf5\xd1\xf4\xe7\xb3\xd3\xf1\xa1\xb9",
    "\xc7\xe0\xb7\xfb\xa1\xb8\xcc\xec\xc0\xc7\xd0\xc7\xb5\xc4\xd4\xcb\xb6\xaf\xa1\xb9",
    "\xc0\xb6\xb7\xfb\xa1\xb8\xd5\xbf\xc0\xb6\xbb\xf0\xbb\xa8\xa1\xb9",
    "\xb2\xd4\xb7\xfb\xa1\xb8\xb2\xd4\xcc\xec\xc8\xd5\xd5\xd5\xa1\xb9",
    "\xc2\xcc\xb7\xfb\xa1\xb8\xb4\xba\xd6\xae\xb6\xab\xb7\xe7\xa1\xb9",
    "\xb4\xe4\xb7\xfb\xa1\xb8\xf4\xe4\xb4\xe4\xc9\xab\xd6\xae\xba\xa3\xa1\xb9",
    "\xb1\xcc\xb7\xfb\xa1\xb8\xb1\xcc\xc2\xcc\xc9\xc1\xb9\xe2\xa1\xb9"};

void resetBoss(GameState& world) {
    auto& boss = world.boss_allocation;
    boss.field_a7ea44 = boss.field_a7ea48 = boss.field_a7ea50 = boss.field_a7ea58 = boss.field_a7ea5c = 0;
    auto& phase = world.boss_phase;
    const auto weapon = phase.weapon;
    const auto playback = phase.replay_mode;
    phase = {};
    phase.weapon = weapon;
    phase.replay_mode = playback;
    phase.replay_variant = true;
    world.boss_presentation = {};
    world.protection = {};
    world.boss_stage.spell_name.fill(0);
    world.boss_stage.extra_reals.fill(0);
    auto& prefix = world.boss_stage.enemy_prefix;
    prefix.active = prefix.kind = prefix.behavior = prefix.age = 0;
    world.lifecycle.boss_state = 0;
}

void resetObjects(GameState& world) {
    world.random = Random(0);
    world.enemies = {};
    auto& projectiles = world.projectiles;
    projectiles.cursors = {0, 0, 1000, 2000};
    projectiles.bullets.fill({});
    projectiles.secondary.fill({});
    world.shots = {};
    world.options = {};
    world.effects = {};
    world.bombs = {};
    world.dialogue.fields = {};
    world.dialogue.titleTicks = 0;
    world.runtime.ending = {};
    world.shake = {};
    world.title = {};
    world.items = {};
    world.music.banner = {};
    world.patterns.integers.fill(0);
    world.patterns.reals.fill(0);
    world.patterns.game_frame = 0;
    world.death.pattern_integer_5 = 0;
    world.stage_patterns = {};
    world.stage_patterns.boss_hp_multiplier = 1;
    world.stage4_patterns = {};
    world.extended_patterns = {};
    world.resources.integers.fill(0);
    world.resources.reals.fill(0);
    resetBoss(world);
}

void configurePlayer(GameState& world) {
    using namespace binary_float;
    using crt_sse2::bits;
    constexpr std::array<std::uint32_t, 6> grazeCost{6, 8, 10, 12, 10, 12};
    constexpr std::array<std::uint32_t, 6> hydrogen{160, 128, 96, 64, 96, 64};
    const auto& life = world.lifecycle;
    const auto pilot = life.character;
    const auto weapon = world.options_context.weapon;
    auto& player = world.player;
    player = {};
    player.position = {bits(192.0), bits(384.0)};
    reset_player_bomb_speed(player, pilot, bits(1.0), 24);
    player.attractionRadius = to_binary64(integer(pilot == 1 ? 96 : 48));
    player.hitRadius = bits(pilot == 0 ? 0.1 : 0.2);
    player.grazePerOxygen = grazeCost[life.difficulty];
    player.hydrogen = player.startingHydrogen = hydrogen[life.difficulty];
    if (life.practice) {
        player.lives = player.bombs = 8;
        player.power = 200;
    } else if (life.difficulty == 5) {
        player.power = 400;
        const auto challenge = world.scene.selection.practice_selected;
        world.boss_phase.spell_index = challenge <= 4 ? challenge + 153u : (challenge - 5u) * 3u + 158u + pilot;
    } else {
        player.lives = player.bombs = 2;
        player.power = 200;
    }
    const auto scale = to_binary64(multiply(integer(player.power), binary64(bits(0.01)), 24));
    reset_player_options(world.options, player, world.options_context, 0, floor_to_int32(scale));
    const auto bomb = bombNames[pilot * 3 + weapon];
    std::memcpy(player.bombName.data(), bomb.data(), bomb.size());
    auto& options = world.options.options;
    if (pilot == 2 && weapon == 0) {
        auto& angle = options[0].trail.angle;
        angle[0] = 0;
        angle[1] = bits(1.5707963267949);
        angle[2] = 0;
    } else if (pilot == 2 && weapon == 2) {
        constexpr std::array<double, 4> radius{32, 48, 64, 80};
        constexpr std::array<double, 4> rate{0.08, 0.05, 0.03, 0.02};
        for (unsigned i = 0; i < 4; ++i)
            options[i].normal.x = bits(radius[i]);
        for (unsigned i = 0; i < 4; ++i)
            options[i].focused.x = bits(rate[i]);
    }
}
}

void GameSession::start_stage() {
    auto& life = world_.lifecycle;
    life.scene = 0;
    life.part = life.stage == 7 ? world_.scene.selection.practice_selected : 0;
    life.subphase = 0;
    world_.replay.cursor = 0;
    resetObjects(world_);
    configurePlayer(world_);
    synchronize();
    change_stage_resources(life.stage, world_.resources, world_.meshes, world_.player, world_.random,
                           RandomPrecision::bits24, host_.math, host_);
    control_stage_movies(1, world_.resources, host_);
    life.flash = 255;
    synchronize();
}
}
