#include "simulation/Systems.hpp"
#include "simulation/BattleActions.hpp"
#include "simulation/BattleWorld.hpp"
#include "simulation/Color.hpp"
#include "simulation/Rules.hpp"
#include "simulation/math/FloatBits.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/player/AnalogMotion.hpp"
#include "simulation/player/PlayerMovement.hpp"
#include "simulation/player/OptionsMotion.hpp"
#include "simulation/player/PlayerOptions.hpp"
#include "simulation/player/PlayerShotUpdate.hpp"
#include "simulation/player/PlayerShotFire.hpp"
#include "simulation/player/PlayerBomb.hpp"
#include "simulation/player/Power.hpp"

namespace kaikeidou {
namespace {
void resolvePlayerHit(BattleActions& actions) {
    auto& world = actions.world;
    auto& player = world.player;
    auto& stage = world.stage;
    player.life = PlayerLife::Respawning;
    player.stateTicks = 0;
    player.invincibility = 310;
    world.boss.attack.playerHit = 1;
    stage.flash = 255;
    if (stage.difficulty == 5) {
        stage.status = BattleStatus::ChallengeDefeated;
        return;
    }
    const auto lives = player.lives--;
    if (lives == 0) {
        stage.status = stage.practice ? BattleStatus::PracticeDefeated : BattleStatus::Defeated;
        actions.output.playMusic(17);
        return;
    }
    actions.dropItems();
    actions.effect(EffectKind::PlayerBurst, packedColor(255, 255, 255), player.position.x, player.position.y);
    player.power = 0;
    reset_player_options(world.options, player, stage.loadout, 0, 0);
    if (signedWord(player.bombs) < 2) player.bombs = 2;
    player.position = {fp::bits(192.0), fp::bits(480.0)};
    if (stage.marineBenefit() && world.boss.attack.casting())
        world.projectiles.bubbles.front().targetRadius = fp::bits(50.0);
}
void advanceLife(BattleActions& actions) {
    using namespace binary_float;
    auto& world = actions.world;
    auto& player = world.player;
    auto& stage = world.stage;
    if (player.life == PlayerLife::Hit) {
        stage.flash = 80;
        world.random.integer_bits(1, battlePrecision, true);
        const auto deathbombWindow = stage.loadout.character == 0 ? 16 : 8;
        if (signedWord(player.stateTicks) > deathbombWindow) resolvePlayerHit(actions);
    }
    if (player.life == PlayerLife::Respawning) {
        world.random.integer_bits(1, battlePrecision, true);
        if (signedWord(player.stateTicks) < 40) {
            auto decrease = binary64(fp::bits(1.5));
            decrease.negative = true;
            player.position.y = to_binary64(add(binary64(player.position.y), decrease, battleBits));
        } else if (signedWord(player.stateTicks) >= 280) {
            player.life = PlayerLife::Active;
            player.stateTicks = 0;
        }
    }
    if (signedWord(player.invincibility) > 0) {
        --player.invincibility;
        if (signedWord(player.bombTicks) > 0 && --player.bombTicks == 0) {
            stage.flash = 255;
            reset_player_bomb_speed(player, stage.loadout.character, fp::bits(1.0), battleBits);
        }
    }
    ++player.stateTicks;
    ++player.animationTicks;
    const auto phase = multiply(integer(player.stateTicks), binary64(fp::bits(0.1)), battleBits);
    const auto converted = truncate(binary64(to_binary64(phase)));
    player.sprite = static_cast<std::uint32_t>(signedWord(converted) % 4);
    if (player.clearTicks != 0) {
        --player.clearTicks;
        if (player.clearTicks == 0 && stage.practice) stage.status = BattleStatus::PracticeCleared;
    }
}
}

void updatePlayer(BattleActions& actions, AnalogMotion* motion) {
    auto& world = actions.world;
    auto& player = world.player;
    auto& stage = world.stage;
    auto& input = world.input;
    const auto& loadout = world.stage.loadout;
    advanceLife(actions);
    const auto previous = player.position;
    movePlayer(player, input);
    if (motion) motion->apply(player, input, previous);
    const bool locked = world.dialogue.fields.line != 0;
    const auto level = powerLevel(player.power, battleBits);
    update_player_options(world.options, player, loadout, input, level, battleBits);
    update_player_shots(world.shots, world.options, world.enemies, loadout, battlePrecision, player);
    fire_player_shots(world.shots, player, world.options, world.enemies, loadout, locked, input,
                      world.projectiles.sounds, level, battleBits);
    update_player_bombs(player, world.bombs, locked, stage.flash, loadout, world.boss.attack, world.boss.clock,
                        world.enemies, world.shake, world.random, input, battleBits);
}
}
