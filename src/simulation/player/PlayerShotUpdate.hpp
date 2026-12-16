#pragma once
#include "simulation/player/Loadout.hpp"
#include "simulation/math/FloatBits.hpp"
#include "simulation/math/PreciseMath.hpp"
#include "simulation/player/PlayerState.hpp"
#include "simulation/player/PlayerShotPools.hpp"
#include "simulation/player/OptionsPool.hpp"
#include "simulation/enemy/EnemyPool.hpp"
#include "simulation/player/PlayerShotEnemyView.hpp"
#include "simulation/math/Random.hpp"
#include "simulation/math/Trigonometry.hpp"

namespace kaikeidou {
template <class Target> inline bool player_shot_target_in_view(const Target& enemy) {
    const auto x = enemy.position.x, y = enemy.position.y;
    if ((x & fp::magnitudeMask) > fp::infinity || (y & fp::magnitudeMask) > fp::infinity) return false;
    return fp::real(x) > 0. && fp::real(x) < 384. && fp::real(y) > 0. && fp::real(y) < 448.;
}
namespace player_shot_detail {

// 原 FLD/FSTP 的复制会静默化 sNaN，保留符号及其余 payload，不按精度控制字舍入。
inline void update_common(PlayerShotPools& pools, RandomPrecision precision) {
    const PreciseMath m{static_cast<unsigned>(precision)};
    for (auto& shot : pools.common)
        if (shot.active == 1) {
            shot.position.y = m.store(m.sub(m.load(shot.position.y), m.constant(24.)));
            if (fp::real(shot.position.y) < -56.) shot.active = 0;
        }
}
inline void update_straight(PlayerShotPools& pools, double threshold, RandomPrecision precision) {
    const PreciseMath m{static_cast<unsigned>(precision)};
    for (std::size_t index = 0; index < 40; ++index) {
        auto& shot = pools.weapon[index];
        if (shot.active != 1) continue;
        shot.position.y = m.store(m.sub(m.load(shot.position.y), m.constant(24.)));
        if (fp::real(shot.position.y) < threshold) shot.active = 0;
    }
}
inline void update_angled_shots(PlayerShotPools& pools, RandomPrecision precision) {
    const PreciseMath m{static_cast<unsigned>(precision)};
    for (std::size_t index = 0; index < 40; ++index) {
        auto& shot = pools.weapon[index];
        if (shot.active != 1) continue;
        shot.position.x = m.store(m.add(m.mul(trig::cosine(shot.angle), m.constant(24.)), m.load(shot.position.x)));
        shot.position.y = m.store(m.add(m.mul(trig::sine(shot.angle), m.constant(24.)), m.load(shot.position.y)));
        const auto x = fp::real(shot.position.x), y = fp::real(shot.position.y);
        if (y < -48. || x < -48. || x > 432.) shot.active = 0;
    }
}
inline void update_sanae_a_shots(PlayerShotPools& pools, RandomPrecision precision) {
    const PreciseMath m{static_cast<unsigned>(precision)};
    for (auto& shot : pools.weapon)
        if (shot.active == 1) {
            shot.position.x = m.store(m.add(m.load(shot.position.x), m.load(shot.speed)));
            shot.position.y = m.store(m.sub(m.load(shot.position.y), m.constant(24.)));
            if (fp::real(shot.position.y) < -46.) shot.active = 0;
        }
}
inline void update_sanae_c_shots(PlayerShotPools& pools, RandomPrecision precision) {
    const PreciseMath m{static_cast<unsigned>(precision)};
    for (std::size_t index = 0; index < 16; ++index) {
        auto& shot = pools.weapon[index];
        if (shot.active != 1) continue;
        shot.position.y = m.store(m.sub(m.load(shot.position.y), m.load(shot.speed)));
        const auto old_timer = shot.phase;
        shot.phase = old_timer + 1u;
        shot.scale =
            m.store(old_timer <= 7 || old_timer >= 0x80000000u ? m.add(m.load(shot.scale), m.constant(.24))
                                                               : m.sub(m.load(shot.scale), m.constant(.04)));
        if (fp::real(shot.scale) < .04) shot.active = 0;
    }
}
inline void update_homing_shots(PlayerShotPools& pools, OptionsPool& options, const EnemyPool& enemies,
                                RandomPrecision precision, const PlayerState& player) {
    const PreciseMath m{static_cast<unsigned>(precision)};
    for (std::size_t group = 0; group < 4; ++group) {
        auto& option = options.options[group];
        for (std::size_t index = 19; index != 0; --index) {
            auto& trail = option.trail;
            trail.x[index] = fp::stored(trail.x[index - 1]);
            trail.y[index] = fp::stored(trail.y[index - 1]);
            trail.angle[index] = fp::stored(trail.angle[index - 1]);
        }
        bool have_head = false;
        for (std::size_t index = 0; index < 20; ++index) {
            auto& shot = pools.weapon[group * 20 + index];
            if (shot.active != 1) continue;
            if (shot.phase != 0) {
                shot.phase = shot.phase - 1u;
                continue;
            }
            if (have_head) {
                shot.position.x = fp::stored(option.trail.x[index]);
                shot.position.y = fp::stored(option.trail.y[index]);
                shot.angle = fp::stored(option.trail.angle[index]);
                continue;
            }
            have_head = true;
            const auto target_index = option.target;
            const PlayerShotEnemyView target(enemies, target_index, player);
            if (target.active != 0 && target.id == option.targetId && player_shot_target_in_view(target)) {
                const auto dx = m.store(m.sub(m.load(target.position.x), m.load(shot.position.x)));
                const auto dy = m.store(m.sub(m.load(target.position.y), m.load(shot.position.y)));
                shot.angle = m.store(trig::atan2(dy, dx));
            }
            shot.position.x =
                m.store(m.add(m.mul(trig::cosine(shot.angle), m.load(shot.speed)), m.load(shot.position.x)));
            shot.position.y =
                m.store(m.add(m.mul(trig::sine(shot.angle), m.load(shot.speed)), m.load(shot.position.y)));
            option.trail.x[0] = fp::stored(shot.position.x);
            option.trail.y[0] = fp::stored(shot.position.y);
            option.trail.angle[0] = fp::stored(shot.angle);
            const auto x = fp::real(shot.position.x), y = fp::real(shot.position.y);
            if (x < -20. || x > 404. || y < -20. || y > 468.) shot.active = 0;
        }
    }
}
}
inline void update_player_shots(PlayerShotPools& pools, OptionsPool& options, const EnemyPool& enemies,
                                const Loadout& loadout, RandomPrecision precision, const PlayerState& player) {
    using namespace player_shot_detail;
    update_common(pools, precision);
    switch (loadout.type()) {
    case ShotType::ReimuA: update_straight(pools, -56., precision); break;
    case ShotType::ReimuB: update_homing_shots(pools, options, enemies, precision, player); break;
    case ShotType::ReimuC: update_straight(pools, -40., precision); break;
    case ShotType::MarisaA: update_straight(pools, -32., precision); break;
    case ShotType::MarisaC: update_angled_shots(pools, precision); break;
    case ShotType::SanaeA: update_sanae_a_shots(pools, precision); break;
    case ShotType::SanaeC: update_sanae_c_shots(pools, precision); break;
    default: break;
    }
}
}
