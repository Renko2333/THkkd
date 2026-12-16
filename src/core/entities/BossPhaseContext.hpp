// Boss阶段本体的独立字段；关卡、子阶段和发弹参数由既有Context共同持有。
#pragma once
#include "core/entities/EnemyDeathContext.hpp"

namespace kaikeidou {
struct BossPhaseContext {
    std::uint32_t boss_index = 0, bomb_flag = 0;
    std::uint32_t spell_remaining = 0, spell_index = 0, result = 0, result_timer = 0, bonus = 0, spell_overlay = 0;
};
struct BossPhaseServices : EnemyDeathServices {
    virtual void restore_stage_music(std::uint32_t mode) = 0;
    virtual void recordSpell(bool timeout, bool captured) = 0;
};
}
