// 完整65e330/65d7b0炸弹更新和65d470初始化，原屏震、速度及屏内筛选依赖同序执行。
#pragma once
#include "simulation/boss/BossState.hpp"
#include "simulation/math/Trigonometry.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/math/PreciseMath.hpp"
#include "simulation/player/PlayerState.hpp"
#include "simulation/player/PlayerBombPool.hpp"
#include "simulation/BattleInput.hpp"
#include "simulation/enemy/EnemyDamage.hpp"
#include "simulation/effects/EffectUpdate.hpp"
#include "simulation/player/OptionsMotion.hpp"
#include "simulation/player/PlayerOptions.hpp"
#include "simulation/math/FiniteSqrt.hpp"
#include "simulation/math/FloorToInt32.hpp"
namespace kaikeidou {
inline void reset_player_bomb_speed(PlayerState& player, std::uint32_t character, std::uint64_t multiplier,
                                    unsigned precision) {
    const PreciseMath m{precision};
    player.fastSpeed = m.store(m.mul(m.constant(character == 1 ? 5. : 4.5), m.load(multiplier)));
    player.slowSpeed = m.store(m.mul(m.constant(2.), m.load(multiplier)));
    player.fastDiagonal =
        m.store(m.div(m.load(player.fastSpeed), finite_square_root(crt_sse2::bits(2.), precision)));
    player.slowDiagonal =
        m.store(m.div(m.load(player.slowSpeed), finite_square_root(crt_sse2::bits(2.), precision)));
}
inline bool player_bomb_enemy_visible(const Enemy& enemy) {
    const auto x = crt_sse2::real(enemy.position.x), y = crt_sse2::real(enemy.position.y);
    return x > 0. && x < 384. && y > 0. && y < 448.;
}
inline void initialize_player_bomb(PlayerState& player, PlayerBombPool& pool, const OptionsContext& loadout,
                                   BossAttack& boss, EffectShake& shake, unsigned precision) {
    const PreciseMath m{precision};
    auto& b = pool.bombs[0];
    player.bombs = player.bombs - 1u;
    player.state = 0;
    player.bombTicks = player_bomb_durations.at(loadout.character * 3u + loadout.weapon);
    player.bombCaption.x = crt_sse2::bits(-384.);
    player.bombCaption.y = crt_sse2::bits(128.);
    boss.usedBomb = 1;
    const auto selector = loadout.character * 10u + loadout.weapon;
    const auto at_player = [&]() {
        b.position.x = options_detail::stored_bits(player.position.x);
        b.position.y = options_detail::stored_bits(player.position.y);
    };
    if (selector == 0) {
        player.invincibility = player.bombTicks + 20u;
        at_player();
        b.scale = crt_sse2::bits(0.);
        b.radius = crt_sse2::bits(.1);
        b.phase = crt_sse2::bits(0.);
        b.rotation = crt_sse2::bits(14.);
        b.intensity = crt_sse2::bits(255.);
        b.spin = m.store(m.mul(trig::sine(b.phase), m.load(b.rotation)));
    } else if (selector == 1) {
        player.invincibility = player.bombTicks + 20u;
        b.center.x = options_detail::stored_bits(player.position.x);
        b.center.y = options_detail::stored_bits(player.position.y);
        b.scale = 0x3fe921fb54442d28ull;
        b.radius = crt_sse2::bits(128.);
        b.phase = crt_sse2::bits(10.);
        b.rotation = crt_sse2::bits(0.);
        b.intensity = crt_sse2::bits(10.);
        b.spin = crt_sse2::bits(.18);
        b.orbScale = crt_sse2::bits(1.);
    } else if (selector == 2) {
        player.invincibility = player.bombTicks + 20u;
        at_player();
        b.scale = crt_sse2::bits(0.);
        b.radius = crt_sse2::bits(0.);
    } else if (selector == 10) {
        player.invincibility = player.bombTicks + 20u;
        b.scale = crt_sse2::bits(0.);
        pool.bombs[1].scale = crt_sse2::bits(2.);
        b.phase = crt_sse2::bits(0.);
        b.rotation = crt_sse2::bits(0.);
        b.intensity = crt_sse2::bits(0.);
        b.spin = crt_sse2::bits(0.);
    } else if (selector == 11 || selector == 12 || selector == 20) {
        player.invincibility = player.bombTicks + 60u;
        reset_player_bomb_speed(player, loadout.character, crt_sse2::bits(selector == 11 ? .1 : .3), precision);
        set_effect_screen_shake(shake, 4, player_bomb_durations[selector == 11 ? 4 : selector == 12 ? 5 : 6]);
    } else if (selector == 21)
        player.invincibility = player.bombTicks + 20u;
    else if (selector == 22) {
        player.invincibility = player.bombTicks + 20u;
        at_player();
        b.scale = crt_sse2::bits(0.);
        b.radius = crt_sse2::bits(0.);
        b.strength = 32;
    }
}
inline void update_player_bombs(PlayerState& player, PlayerBombPool& pool, bool locked, std::uint8_t& tint,
                                const OptionsContext& loadout, BossAttack& boss,
                                const BossClock& damage, const EnemyPool& enemies, EffectShake& shake,
                                Random& random, BattleInput& input, unsigned precision) {
    const PreciseMath m{precision};
    auto& b = pool.bombs[0];
    if (player.bombs != 0 &&
        (player.state == 0 || player.state == 1 || (player.state == 2 && signedWord(player.stateTicks) >= 40)) &&
        player.bombTicks == 0) {
        if (input.record(BattleKey::Bomb) && !locked)
            initialize_player_bomb(player, pool, loadout, boss, shake, precision);
    }
    if (player.bombTicks == 0) return;
    if (signedWord(damage.duration - damage.secondsRemaining) > signedWord(damage.graceSeconds)) boss.usedBomb = 1;
    if (signedWord(player.bombTicks) < 30)
        player.bombCaption.x =
            easeToward(player.bombCaption.x, crt_sse2::bits(-384.), crt_sse2::bits(20.), precision);
    else if (crt_sse2::real(player.bombCaption.y) < 428.) {
        if (crt_sse2::real(player.bombCaption.x) < 0.)
            player.bombCaption.x =
                easeToward(player.bombCaption.x, crt_sse2::bits(1.), crt_sse2::bits(12.), precision);
        else
            player.bombCaption.y =
                easeToward(player.bombCaption.y, crt_sse2::bits(429.), crt_sse2::bits(12.), precision);
    }
    const auto duration = player_bomb_durations.at(loadout.character * 3u + loadout.weapon);
    if (signedWord(player.bombTicks) > signedWord(duration - 32u))
        tint = static_cast<std::uint8_t>((player.bombTicks - (duration - 32u)) * 6u + 63u);
    else if (signedWord(player.bombTicks) < 32)
        tint = static_cast<std::uint8_t>((32u - player.bombTicks) * 6u + 63u);
    const auto add = [&](std::uint64_t& field, binary_float::Number value) {
        field = m.store(m.add(m.load(field), value));
    };
    const auto addc = [&](std::uint64_t& field, double value) { add(field, m.constant(value)); };
    const auto mulc = [&](std::uint64_t& field, double value) {
        field = m.store(m.mul(m.load(field), m.constant(value)));
    };
    const auto selector = loadout.character * 10u + loadout.weapon;
    const auto timer = signedWord(player.bombTicks);
    if (selector == 0) {
        if (timer <= 40) {
            mulc(b.rotation, .707);
            addc(b.intensity, -6.2);
        } else {
            add(b.scale, m.load(b.radius));
            mulc(b.radius, .96);
            addc(b.phase, .043);
        }
        b.spin = m.store(m.mul(trig::sine(b.phase), m.load(b.rotation)));
    } else if (selector == 1) {
        if (timer <= signedWord(player_bomb_durations[1] - 10u)) {
            addc(b.spin, .0001);
            if (timer < 20) addc(b.orbScale, -.05);
        }
        for (const auto& e : enemies.enemies)
            if (e.active == 1 && player_bomb_enemy_visible(e)) {
                const auto x = m.store(m.sub(m.load(e.position.x), m.load(b.center.x)));
                const auto y = m.store(m.sub(m.load(e.position.y), m.load(b.center.y)));
                const auto angle = m.store(trig::atan2(y, x));
                add(b.center.x, m.mul(trig::cosine(angle), m.load(b.intensity)));
                add(b.center.y, m.mul(trig::sine(angle), m.load(b.intensity)));
                break;
            }
        for (std::uint32_t i = 0; i < 8; ++i) {
            const auto angle = m.store(
                m.add(m.div(m.mul(m.integer(i), m.load(0x400921fb54442d28ull)), m.constant(4.)), m.load(b.scale)));
            const auto radius = m.store(m.mul(trig::sine(b.rotation), m.load(b.radius)));
            pool.bombs[i].position.x =
                m.store(m.add(m.mul(trig::cosine(angle), m.load(radius)), m.load(b.center.x)));
            pool.bombs[i].position.y = m.store(m.add(m.mul(trig::sine(angle), m.load(radius)), m.load(b.center.y)));
        }
        add(b.scale, m.load(b.spin));
        addc(b.rotation, .05);
    } else if (selector == 2) {
        addc(b.position.y, -2.);
        addc(b.scale, -.07);
        if (timer >= signedWord(player_bomb_durations[2] - 20u))
            addc(b.radius, .05);
        else if (timer < 20)
            addc(b.radius, -.05);
    } else if (selector == 10) {
        if (timer >= signedWord(player_bomb_durations[3] - 19u))
            addc(b.phase, 12.75);
        else if (timer < 20)
            addc(b.phase, -12.75);
        const auto dx = m.store(m.mul(trig::cosine(b.rotation), m.constant(128.))),
                   dy = m.store(m.mul(trig::sine(b.rotation), m.constant(128.)));
        b.position.x = m.store(m.add(m.load(player.position.x), m.load(dx)));
        b.position.y = m.store(m.add(m.load(player.position.y), m.load(dy)));
        pool.bombs[1].position.x = m.store(m.sub(m.load(player.position.x), m.load(dx)));
        pool.bombs[1].position.y = m.store(m.sub(m.load(player.position.y), m.load(dy)));
        addc(b.rotation, -.1);
        addc(b.scale, .00714);
        add(pool.bombs[1].scale, m.constant(-.00714));
    } else if (selector == 11) {
        for (auto& v : pool.bombs)
            if (v.active == 1) {
                add(v.position.y, m.constant(-32.));
                add(v.scale, m.load(v.radius));
                v.radius = m.store(m.mul(m.load(v.radius), m.constant(.6)));
                if (crt_sse2::real(v.position.y) < -256.) v.active = 0;
            }
        if (timer >= 20)
            for (auto& v : pool.bombs)
                if (v.active == 0) {
                    v.active = 1;
                    v.position.x = options_detail::stored_bits(player.position.x);
                    v.position.y = options_detail::stored_bits(player.position.y);
                    v.scale = crt_sse2::bits(.6);
                    v.radius = crt_sse2::bits(.4);
                    return;
                }
    } else if (selector == 12) {
        b.column() =
            floor_to_int32(m.store(m.div(m.add(m.load(player.position.x), m.constant(32.)), m.constant(64.))));
        b.row = floor_to_int32(m.store(m.div(m.load(player.position.y), m.constant(64.))));
    } else if (selector == 20) {
        for (auto& v : pool.bombs)
            if (v.active == 1) {
                add(v.position.x, m.load(v.radius));
                add(v.position.y, m.load(v.phase));
                if (crt_sse2::real(v.position.x) < -32.) v.active = 0;
            }
        if (timer >= 40)
            for (auto& v : pool.bombs)
                if (v.active == 0) {
                    v.active = 1;
                    v.position.x = crt_sse2::bits(416.);
                    const auto offset = m.store(
                        m.sub(random.real_number(crt_sse2::bits(128.), static_cast<RandomPrecision>(precision)),
                              m.constant(64.)));
                    v.position.y = m.store(m.add(m.load(player.position.y), m.load(offset)));
                    const auto angle = m.store(m.mul(m.integer(player.bombTicks), m.constant(.1)));
                    v.scale =
                        m.store(m.add(m.mul(trig::sine(angle), m.constant(.2)), m.load(0x400921fb54442d28ull)));
                    v.radius = m.store(m.mul(trig::cosine(v.scale), m.constant(16.)));
                    v.phase = m.store(m.mul(trig::sine(v.scale), m.constant(16.)));
                    v.rotation = m.store(
                        m.sub(m.constant(255.), m.mul(m.load(offset & 0x7fffffffffffffffull), m.constant(3.))));
                    return;
                }
    } else if (selector == 21) {
        for (auto& v : pool.bombs)
            if (v.active == 1) {
                add(v.position.y, m.load(v.scale));
                if (crt_sse2::real(v.position.y) < -90.) v.active = 0;
            }
        if (timer >= 20 && player.bombTicks % 4u != 0)
            for (auto& v : pool.bombs)
                if (v.active == 0) {
                    v.active = 1;
                    v.position.x = m.store(
                        m.add(random.real_number(crt_sse2::bits(400.), static_cast<RandomPrecision>(precision)),
                              m.constant(-8.)));
                    v.position.y = crt_sse2::bits(538.);
                    v.scale = m.store(
                        m.sub(m.mul(m.integer(player.bombTicks - player_bomb_durations[7]), m.constant(.07)),
                              m.constant(17.)));
                    v.radius = crt_sse2::bits(90.);
                    return;
                }
    } else if (selector == 22) {
        if (timer >= signedWord(player_bomb_durations[8] - 99u)) {
            add(b.scale, m.load(b.radius));
            addc(b.radius, .00015);
        } else if (timer >= signedWord(player_bomb_durations[8] - 119u)) {
            mulc(b.scale, 1.147);
            if (player.bombTicks == player_bomb_durations[8] - 100u)
                set_effect_screen_shake(shake, 4, player.bombTicks);
        } else if (timer < 21) {
            mulc(b.scale, .85);
            if (player.bombTicks == 20) b.strength = 16;
        } else if (player.bombTicks == player_bomb_durations[8] - 120u)
            b.strength = 20;
    }
}
}
