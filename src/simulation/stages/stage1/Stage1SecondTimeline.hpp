// 一面part1的完整0x67d7d0..0x67e2cd；Boss分配/配置/演出/退场由同场景服务承接。
#pragma once
#include "simulation/math/Angles.hpp"
#include "simulation/math/FloatBits.hpp"
#include "simulation/stages/StageState.hpp"
#include "simulation/boss/BossState.hpp"
#include "simulation/enemy/EnemyPool.hpp"
#include "simulation/BattleActions.hpp"
#include "simulation/Color.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/effects/EffectPool.hpp"
#include "simulation/projectile/ProjectilePattern.hpp"
#include "simulation/math/Trigonometry.hpp"

namespace kaikeidou {
namespace stage1_second_detail {

template<class T> inline T select(std::uint32_t difficulty, const std::array<T,6>& values) { return values[difficulty < 6 ? difficulty : 3]; }
}
inline void stage1_second_segment(StageState& stage, EnemyPool& enemies, ProjectilePools& projectiles,
    EffectPool& effects, BossAttack& phase, Random& random, RandomPrecision precision, BattleActions& actions) {
    using namespace binary_float;
    const auto bits = static_cast<unsigned>(precision);
    auto boss = phase.enemyIndex;
    const auto enemy_at = [&](std::uint32_t index) -> Enemy& { return enemies.slot(index); };
    const auto pick = [&](std::array<std::uint32_t,6> values) { return stage1_second_detail::select(stage.difficulty,values); };
    const auto speed = [&]() { return stage1_second_detail::select(stage.difficulty,
        std::array<std::uint64_t,6>{{fp::bits(1.1),fp::bits(1.4),fp::bits(1.9),fp::bits(2.0),0,0}}); };
    const auto transition_effect = [&](std::uint64_t y) {
        const auto color = packedColor(0,255,0);
        allocate_effect(effects,projectiles.sounds,{12,color,fp::bits(192.0),y});
        auto& enemy=enemy_at(boss); enemy.animation = 3; enemy.animationTicks = 0; enemy.animationFrame = 0;
    };
    const auto origin = [&]() { stage.reals[0]=fp::bits(192.0); stage.reals[1]=fp::bits(80.0); };
    const auto degrees = [&](std::uint64_t value) {
        return to_binary64(divide(multiply(binary64(value),binary64(fp::bits(angle::pi)),bits),integer(180),bits));
    };
    switch(stage.phase<Stage1Midboss>()) {
    case Stage1Midboss::Entrance:
        if(stage.frame==1) {
            boss=static_cast<std::uint32_t>(actions.spawnBoss(0));
            auto& enemy=enemy_at(boss);
            enemy.behavior = 14;enemy.position.x = fp::bits(192.0);enemy.position.y = fp::bits(-30.0);
            enemy.parameters.values[0] = fp::bits(192.0);enemy.parameters.values[1] = fp::bits(80.0);
        } else if(stage.frame==10) actions.beginBossEffect();
        else if(stage.frame==60) { stage.enter(Stage1Midboss::Nonspell);transition_effect(fp::bits(80.0)); }
        break;
    case Stage1Midboss::Nonspell:
        if(stage.frame==1) {
            actions.beginAttack(30,11000);
            auto& enemy=enemy_at(boss);enemy.behavior = 15;enemy.age = 0;origin();
            stage.integers[0]=pick({{40,40,40,40,0,0}});
            stage.integers[1]=pick({{130,100,70,60,0,0}});
            stage.integers[2]=pick({{220,160,100,80,0,0}});
            stage.integers[3]=pick({{310,220,130,100,0,0}});
            stage.integers[4]=pick({{4,6,12,16,0,0}});
            stage.reals[2]=to_binary64(divide(integer(360),add(integer(stage.integers[4]),integer(1),bits),bits));
            stage.reals[3]=speed();
        } else if(stage.frame==40) enemy_at(boss).animation = 0;
        break;
    case Stage1Midboss::GambleOrNonspell:
        if(signedWord(stage.difficulty)<=1) {
            if(stage.frame==1) { enemy_at(boss).behavior = 14;origin(); }
            else if(stage.frame==40) transition_effect(fp::bits(80.0));
            else if(stage.frame==80) {
                actions.beginAttack(32,9500);
                auto& enemy=enemy_at(boss);enemy.behavior = 16;enemy.age = 150;
                stage.integers[0]=pick({{4,6,8,8,0,0}});origin();stage.reals[3]=speed();enemy.animation = 0;
            }
        } else if(signedWord(stage.frame)<=32) {
            if(stage.frame==1) {auto& enemy=enemy_at(boss);enemy.behavior = 14;enemy.age = 0;stage.reals[0]=fp::bits(192.0);stage.reals[1]=fp::bits(70.0);}
            else if(stage.frame==8) {
                actions.beginAttack(40,pick({{0,0,14000,9000,0,0}}),spells::Gamble(stage.difficulty));
                enemy_at(boss).age = 0;stage.integers[0]=0;
            } else if(stage.frame==20) transition_effect(fp::bits(70.0));
        } else {
            if(stage.frame==60)enemy_at(boss).animation = 0;
            const auto remainder=signedWord(stage.frame)%180;
            if(remainder>=60&&remainder<=86) {
                if(remainder==86) {
                    const auto slot=allocate_projectile(projectiles,{2,2,{{255,0,0}},2,255,0,41});
                    if(slot!=-1) {
                        auto& bullet=projectiles.bullets[static_cast<std::size_t>(slot)];bullet.behavior = 13;
                        bullet.position.x = enemy_at(boss).position.x;bullet.position.y = enemy_at(boss).position.y;
                        auto angle=to_binary64(add(random.real_number(fp::bits(90.0),precision),integer(0xffffffd3u),bits));
                        if(random.integer_bits(1,precision,true))angle=to_binary64(add(binary64(angle),integer(180),bits));
                        angle=degrees(angle);
                        bullet.velocity.x = to_binary64(multiply(trig::cosine(angle),integer(15),bits));
                        bullet.velocity.y = to_binary64(multiply(trig::sine(angle),binary64(fp::bits(0.25)),bits));
                        bullet.age = 86;bullet.clearProtected = 1;
                    }
                } else {
                    const auto slot=allocate_projectile(projectiles,{1,1,{{0,0,255}},0,255,0,41});
                    if(slot!=-1) {
                        auto& bullet=projectiles.bullets[static_cast<std::size_t>(slot)];
                        bullet.position.x = enemy_at(boss).position.x;bullet.position.y = enemy_at(boss).position.y;
                        const auto angle=degrees(to_binary64(random.real_number(fp::bits(359.0),precision)));
                        bullet.velocity.x = to_binary64(multiply(trig::cosine(angle),integer(30),bits));bullet.velocity.y = to_binary64(trig::sine(angle));
                        bullet.age = static_cast<std::uint32_t>(remainder);bullet.behavior = 14;
                    }
                }
            }
            if(stage.difficulty==2) {
                if(remainder==150)for(std::uint32_t i=0;i<=20;++i) {
                    const auto slot=allocate_projectile(projectiles,{0,3,{{255,0,255}},0,255,1,41});
                    if(slot==-1)continue;
                    auto& bullet=projectiles.bullets[static_cast<std::size_t>(slot)];
                    bullet.position.x = enemy_at(boss).position.x;bullet.position.y = enemy_at(boss).position.y;bullet.velocity.x = 0;
                    bullet.velocity.y = to_binary64(add(multiply(integer(i),binary64(fp::bits(0.14)),bits),integer(1),bits));bullet.behavior = 3;
                }
            } else if(signedWord(stage.frame)%17==0) {
                const auto slot=allocate_projectile(projectiles,{0,3,{{255,0,255}},0,255,0,41});
                if(slot!=-1) {
                    auto& bullet=projectiles.bullets[static_cast<std::size_t>(slot)];bullet.position.x = fp::bits(192.0);bullet.position.y = fp::bits(-20.0);
                    bullet.velocity.x = 0;bullet.velocity.y = fp::bits(2.0);bullet.behavior = 3;
                }
            }
        }
        break;
    case Stage1Midboss::Retreat:
        if(stage.frame==32) {
            auto& enemy=enemy_at(boss);const double x=fp::real(enemy.position.x);
            enemy.parameters.values[0] = x<192.?fp::bits(-100.0):fp::bits(484.0);
            enemy.parameters.values[1] = fp::bits(-160.0);enemy.parameters.values[2] = fp::bits(45.0);enemy.parameters.values[3] = fp::bits(35.0);
            enemy.age = 0;enemy.behavior = 17;
        } else if(stage.frame==114)actions.retireBoss(2);
        else if(stage.frame==128){stage.advancePart();}
        break;
    default:break;
    }
}
}
