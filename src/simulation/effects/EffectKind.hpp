#pragma once
#include <cstdint>

namespace kaikeidou {
enum class EffectKind : std::uint32_t {
    EnemyBurst = 0,
    BossBurst = 1,
    AttackEnd = 2,
    Charge = 10,
    PlayerBurst = 11,
    BossCharge = 12,
    PlayerCharge = 13,
    Flash = 14,
    BubbleCharge = 15
};
constexpr bool chargeEffect(EffectKind kind) {
    return kind == EffectKind::Charge || kind == EffectKind::BossCharge || kind == EffectKind::PlayerCharge ||
           kind == EffectKind::BubbleCharge;
}
constexpr unsigned effectDuration(EffectKind kind) {
    if (kind == EffectKind::EnemyBurst || kind == EffectKind::PlayerBurst) return 20;
    if (chargeEffect(kind)) return 40;
    return 32;
}
}
