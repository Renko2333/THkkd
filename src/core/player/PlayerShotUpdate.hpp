// 恢复 0x005c4580、通用及七个武器更新函数和 0x00643be0 目标检查。
#pragma once
#include "simulation/player/PlayerState.hpp"
#include "core/player/PlayerShotPools.hpp"
#include "core/player/OptionsPool.hpp"
#include "core/entities/EnemyPool.hpp"
#include "core/player/PlayerShotEnemyView.hpp"
#include "core/math/Random.hpp"
#include "core/math/GameMath.hpp"

namespace kaikeidou {
template<class Target> inline bool player_shot_target_in_view(const Target& enemy) {
    const auto x = enemy.quad(0x38), y = enemy.quad(0x40);
    if ((x & 0x7fffffffffffffffull) > 0x7ff0000000000000ull ||
        (y & 0x7fffffffffffffffull) > 0x7ff0000000000000ull) return false;
    return crt_sse2::real(x) > 0. && crt_sse2::real(x) < 384. &&
        crt_sse2::real(y) > 0. && crt_sse2::real(y) < 448.;
}
namespace player_shot_detail {
struct Arithmetic {
    unsigned precision;
    using Number = binary_float::Number;
    Number q(std::uint64_t value) const { return binary_float::binary64(value); }
    Number n(double value) const { return q(crt_sse2::bits(value)); }
    Number add(Number a, Number b) const { return binary_float::add(a, b, precision); }
    Number sub(Number a, Number b) const { b.negative = !b.negative; return add(a, b); }
    Number mul(Number a, Number b) const { return binary_float::multiply(a, b, precision); }
    std::uint64_t store(Number value) const { return binary_float::to_binary64(value); }
};
// 原 FLD/FSTP 的复制会静默化 sNaN，保留符号及其余 payload，不按精度控制字舍入。
inline std::uint64_t copied_bits(std::uint64_t value) {
    return (value & 0x7fffffffffffffffull) > 0x7ff0000000000000ull ? value | 0x0008000000000000ull : value;
}
inline void update_common(PlayerShotPools& pools, RandomPrecision precision) {
    const Arithmetic m{static_cast<unsigned>(precision)};
    for (auto& shot : pools.common) if (shot.active == 1) {
        shot.position.y = m.store(m.sub(m.q(shot.position.y), m.n(24.)));
        if (crt_sse2::real(shot.position.y) < -56.) shot.active = 0;
    }
}
inline void update_straight(PlayerShotPools& pools, double threshold, RandomPrecision precision) {
    const Arithmetic m{static_cast<unsigned>(precision)};
    for (std::size_t index = 0; index < 40; ++index) {
        auto& shot = pools.weapon[index];
        if (shot.active != 1) continue;
        shot.position.y = m.store(m.sub(m.q(shot.position.y), m.n(24.)));
        if (crt_sse2::real(shot.position.y) < threshold) shot.active = 0;
    }
}
inline void update_angled_shots(PlayerShotPools& pools, RandomPrecision precision, GameMath& functions) {
    const Arithmetic m{static_cast<unsigned>(precision)};
    for (std::size_t index = 0; index < 40; ++index) {
        auto& shot = pools.weapon[index];
        if (shot.active != 1) continue;
        shot.position.x = m.store(m.add(m.mul(functions.cosine(shot.angle), m.n(24.)), m.q(shot.position.x)));
        shot.position.y = m.store(m.add(m.mul(functions.sine(shot.angle), m.n(24.)), m.q(shot.position.y)));
        const auto x = crt_sse2::real(shot.position.x), y = crt_sse2::real(shot.position.y);
        if (y < -48. || x < -48. || x > 432.) shot.active = 0;
    }
}
inline void update_sanae_a_shots(PlayerShotPools& pools, RandomPrecision precision) {
    const Arithmetic m{static_cast<unsigned>(precision)};
    for (auto& shot : pools.weapon) if (shot.active == 1) {
        shot.position.x = m.store(m.add(m.q(shot.position.x), m.q(shot.speed)));
        shot.position.y = m.store(m.sub(m.q(shot.position.y), m.n(24.)));
        if (crt_sse2::real(shot.position.y) < -46.) shot.active = 0;
    }
}
inline void update_sanae_c_shots(PlayerShotPools& pools, RandomPrecision precision) {
    const Arithmetic m{static_cast<unsigned>(precision)};
    for (std::size_t index = 0; index < 16; ++index) {
        auto& shot = pools.weapon[index];
        if (shot.active != 1) continue;
        shot.position.y = m.store(m.sub(m.q(shot.position.y), m.q(shot.speed)));
        const auto old_timer = shot.phase; shot.phase = old_timer + 1u;
        shot.scale = m.store(old_timer <= 7 || old_timer >= 0x80000000u ?
            m.add(m.q(shot.scale), m.n(.24)) : m.sub(m.q(shot.scale), m.n(.04)));
        if (crt_sse2::real(shot.scale) < .04) shot.active = 0;
    }
}
inline void update_homing_shots(PlayerShotPools& pools, OptionsPool& options, const EnemyPool& enemies,
    RandomPrecision precision, GameMath& functions, const Enemy* enemy_prefix = nullptr, const PlayerState* enemy_suffix = nullptr) {
    const Arithmetic m{static_cast<unsigned>(precision)};
    for (std::size_t group = 0; group < 4; ++group) {
        auto& option = options.options[group];
        for (std::size_t index = 19; index != 0; --index) {
            auto& trail = option.trail;
            trail.x[index] = copied_bits(trail.x[index - 1]);
            trail.y[index] = copied_bits(trail.y[index - 1]);
            trail.angle[index] = copied_bits(trail.angle[index - 1]);
        }
        bool have_head = false;
        for (std::size_t index = 0; index < 20; ++index) {
            auto& shot = pools.weapon[group * 20 + index];
            if (shot.active != 1) continue;
            if (shot.phase != 0) { shot.phase = shot.phase - 1u; continue; }
            if (have_head) {
                shot.position.x = copied_bits(option.trail.x[index]);
                shot.position.y = copied_bits(option.trail.y[index]);
                shot.angle = copied_bits(option.trail.angle[index]);
                continue;
            }
            have_head = true;
            const auto target_index = option.target;
            const PlayerShotEnemyView target(enemies,target_index,enemy_prefix,enemy_suffix);
            if (target.word(0) != 0 && target.word(0x24) == option.targetId && player_shot_target_in_view(target)) {
                const auto dx = m.store(m.sub(m.q(target.quad(0x38)), m.q(shot.position.x)));
                const auto dy = m.store(m.sub(m.q(target.quad(0x40)), m.q(shot.position.y)));
                shot.angle = m.store(functions.atan2(dy, dx));
            }
            shot.position.x = m.store(m.add(m.mul(functions.cosine(shot.angle), m.q(shot.speed)), m.q(shot.position.x)));
            shot.position.y = m.store(m.add(m.mul(functions.sine(shot.angle), m.q(shot.speed)), m.q(shot.position.y)));
            option.trail.x[0] = copied_bits(shot.position.x);
            option.trail.y[0] = copied_bits(shot.position.y);
            option.trail.angle[0] = copied_bits(shot.angle);
            const auto x = crt_sse2::real(shot.position.x), y = crt_sse2::real(shot.position.y);
            if (x < -20. || x > 404. || y < -20. || y > 468.) shot.active = 0;
        }
    }
}
}
inline void update_player_shots(PlayerShotPools& pools, OptionsPool& options, const EnemyPool& enemies,
    const OptionsContext& context, RandomPrecision precision, GameMath& functions, const Enemy* enemy_prefix = nullptr, const PlayerState* enemy_suffix = nullptr) {
    using namespace player_shot_detail;
    update_common(pools, precision);
    switch (context.character * 10u + context.weapon) {
    case 0: update_straight(pools, -56., precision); break;
    case 1: update_homing_shots(pools, options, enemies, precision, functions, enemy_prefix, enemy_suffix); break;
    case 2: update_straight(pools, -40., precision); break;
    case 10: update_straight(pools, -32., precision); break;
    case 12: update_angled_shots(pools, precision, functions); break;
    case 20: update_sanae_a_shots(pools, precision); break;
    case 22: update_sanae_c_shots(pools, precision); break;
    default: break;
    }
}
}
