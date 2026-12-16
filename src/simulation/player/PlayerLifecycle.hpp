// 恢复 0x00660860..0x00660b10 的完整角色状态机；外部作用按原顺序交给服务接口。
#pragma once
#include "simulation/math/FloatBits.hpp"
#include "simulation/boss/BossState.hpp"
#include "simulation/BattleActions.hpp"
#include "simulation/Color.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/stages/StageState.hpp"
#include "simulation/player/PlayerState.hpp"
#include "simulation/math/Random.hpp"

namespace kaikeidou {
inline void update_player_lifecycle(PlayerState& player, StageState& context, BossAttack& attack,
                                    std::uint64_t& bubbleRadius, Random& random, RandomPrecision precision,
                                    BattleActions& actions) {
    using namespace binary_float;
    const auto working = static_cast<unsigned>(precision);

    if (player.state == 1) {
        context.flash = 80;
        random.integer_bits(1, precision, true);
        const auto threshold = context.loadout.character == 1 || context.loadout.character == 2 ? 8 : 16;
        if (signedWord(player.stateTicks) > threshold) {
            player.state = 2;
            player.stateTicks = 0;
            player.invincibility = 310;
            attack.playerHit = 1;
            context.flash = 255;
            if (context.difficulty == 5) {
                context.scene = 5;
                context.scene_phase = 0;
                context.scene_selection = 0;
            } else {
                const auto lives = player.lives;
                player.lives = lives - 1u;
                if (lives == 0) {
                    context.scene = (context.practice != 0 ? 1u : 0u) + 2u;
                    actions.output.playMusic(17);
                    context.scene_phase = 0;
                    context.scene_selection = 0;
                } else {
                    actions.dropItems();
                    const auto effect_y = player.position.y;
                    const auto effect_x = player.position.x;
                    const auto color = packedColor(255, 255, 255);
                    actions.effect(11, color, effect_x, effect_y);
                    player.power = 0;
                    actions.resetOptions(0, 0);
                    if (signedWord(player.bombs) < 2) player.bombs = 2;
                    player.position.x = fp::bits(192.0);
                    player.position.y = fp::bits(480.0);
                    if (context.index == 5 && context.part == 3 &&
                        context.phase<Stage6Attack>() == Stage6Attack::MarineBenefit && attack.casting())
                        bubbleRadius = fp::bits(50.0);
                }
            }
        }
    }
    if (player.state == 2) {
        random.integer_bits(1, precision, true);
        if (signedWord(player.stateTicks) < 40) {
            auto decrease = binary64(fp::bits(1.5));
            decrease.negative = true;
            player.position.y = to_binary64(add(binary64(player.position.y), decrease, working));
        } else if (signedWord(player.stateTicks) >= 280) {
            player.state = 0;
            player.stateTicks = 0;
        }
    }
    if (signedWord(player.invincibility) > 0) {
        player.invincibility = player.invincibility - 1u;
        if (signedWord(player.bombTicks) > 0) {
            player.bombTicks = player.bombTicks - 1u;
            if (player.bombTicks == 0) {
                context.flash = 255;
                actions.resetSpeed(fp::bits(1.0));
            }
        }
    }
    player.stateTicks = player.stateTicks + 1u;
    player.animationTicks = player.animationTicks + 1u;
    const auto phase = multiply(integer(player.stateTicks), binary64(fp::bits(0.1)), working);
    const auto converted = truncate(binary64(to_binary64(phase)));
    player.sprite = static_cast<std::uint32_t>(signedWord(converted) % 4);
    if (player.clearTicks != 0) {
        player.clearTicks = player.clearTicks - 1u;
        if (player.clearTicks == 0 && context.practice != 0) {
            context.scene = 4;
            context.scene_phase = 0;
            context.scene_selection = 0;
        }
    }
}
}
