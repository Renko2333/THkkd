// 恢复完整0x61D280..0x61D448，保留旧计时值判断、32位回绕及超时前写入。
#pragma once
#include "simulation/boss/BossState.hpp"
#include "simulation/BattleActions.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/math/PreciseMath.hpp"
#include "simulation/enemy/EnemyDamage.hpp"
#include "simulation/player/OptionsMotion.hpp"
#include "simulation/player/PlayerOptions.hpp"
namespace kaikeidou {
inline void update_boss_timer(BossAttack& phase, BossClock& damage, BossAnimation& presentation,
                              BattleActions& actions, unsigned precision) {
    if (phase.resultTicks != 0) --phase.resultTicks;
    if (!phase.active()) return;
    if (phase.casting()) {
        auto& panel = presentation.panel;
        const auto subtract = [&](std::uint64_t& field, std::uint64_t operand) {
            auto negative = binary_float::binary64(operand);
            negative.negative = !negative.negative;
            field =
                binary_float::to_binary64(binary_float::add(binary_float::binary64(field), negative, precision));
        };
        if (presentation.portraitVisible != 0) {
            const auto value = crt_sse2::real(panel.portraitX);
            if (value < 184. || value > 216.) {
                if (value > 0.)
                    subtract(panel.portraitX, 0x4028000000000000ull);
                else {
                    subtract(panel.portraitX, 0x4028000000000000ull);
                    subtract(panel.portraitOpacity, 0x4008000000000000ull);
                    if (crt_sse2::real(panel.portraitOpacity) <= 0.) presentation.portraitVisible = 0;
                }
            } else {
                subtract(panel.portraitX, 0x3fe3333333333333ull);
                subtract(panel.portraitOpacity, 0x3ff8000000000000ull);
            }
        }
        if (crt_sse2::real(panel.textY) > 19.) {
            if (crt_sse2::real(panel.textX) > 384.)
                panel.textX = easeToward(panel.textX, 0x4077f00000000000ull, 0x4028000000000000ull, precision);
            else
                panel.textY = easeToward(panel.textY, 0x4033000000000000ull, 0x4028000000000000ull, precision);
        }
        if (signedWord(damage.secondsRemaining) < signedWord(damage.duration - 5u)) phase.bonus -= phase.bonusLoss;
    }
    const auto old_tick = damage.frameInSecond++;
    if (old_tick == 59) {
        damage.frameInSecond = 0;
        const auto old_seconds = damage.secondsRemaining--;
        if (old_seconds == 0) actions.advancePhase(1);
    }
}
}
