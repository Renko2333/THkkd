#include "simulation/boss/SpellCard.hpp"
#include "game/session/Runtime.hpp"
#include "core/shared/FloorToInt32.hpp"
#include "core/player/PlayerOptions.hpp"

namespace kaikeidou {
namespace {
constexpr std::array<std::uint64_t, 9> shotFallbackY{
    0xecbab8a1fbb7e0b3ull,
    0xcec3b8a1fbb7ecd6ull,
    0xf5d2b8a1fbb7b3e7ull,
    0xecccb8a1fbb7e0c7ull,
    0xbfd5b8a1fbb7b6c0ull,
    0xd4b2b8a1fbb7d4b2ull,
    0xbab4b8a1fbb7ccc2ull,
    0xe4f4b8a1fbb7e4b4ull,
    0xccb1b8a1fbb7ccb1ull};

void resetBoss(GameState& world) {
    world.boss_allocation = {};
    auto& phase = world.boss_phase;
    phase = {};
    phase.weapon = world.options_context.weapon;
    phase.replay_mode = world.replay.mode;
    phase.replay_variant = true;
    world.stage.hit_flag = 0;
    world.boss_presentation = {};
    world.protection = {};
    auto& prefix = world.boss_stage.enemy_prefix;
    prefix.active = prefix.kind = prefix.behavior = prefix.age = 0;
    world.stage.boss_state = 0;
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
    world.stage.integers.fill(0);
    world.stage.reals.fill(0);
    world.stage.frame = 0;
    world.stage.bossHpMultiplier = 1;
    world.resources.integers.fill(0);
    world.resources.reals.fill(0);
    resetBoss(world);
}

void configurePlayer(GameState& world) {
    using namespace binary_float;
    using crt_sse2::bits;
    constexpr std::array<std::uint32_t, 6> grazeCost{6, 8, 10, 12, 10, 12};
    constexpr std::array<std::uint32_t, 6> hydrogen{160, 128, 96, 64, 96, 64};
    const auto& life = world.stage;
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
        const auto challenge = life.part;
        world.boss_phase.spell_index = spells::challenge(challenge, pilot).number;
    } else {
        player.lives = player.bombs = 2;
        player.power = 200;
    }
    const auto scale = to_binary64(multiply(integer(player.power), binary64(bits(0.01)), 24));
    reset_player_options(world.options, player, world.options_context, 0, floor_to_int32(scale));
    player.shotFallbackY = shotFallbackY[pilot * 3 + weapon];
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
    auto& life = world_.stage;
    life.scene = 0;
    life.part = life.index == 7 ? tape_.run.challenge : 0;
    life.subphase = 0;
    resetObjects(world_);
    configurePlayer(world_);
    world_.resources.stage = life.index;
    world_.resources.character = life.character;
    world_.resources.part = life.part;
    change_stage_resources(life.index, world_.resources, world_.meshes, world_.player, world_.random,
                           RandomPrecision::bits24, host_.math, host_);
    control_stage_movies(1, world_.resources, host_);
    life.flash = 255;
}
}
