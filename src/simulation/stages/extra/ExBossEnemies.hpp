// 原敌136/137及普通弹190，保留追踪、死亡回调和两类环形发射顺序。
#pragma once
#include "simulation/math/FloatBits.hpp"
#include "simulation/stages/StageState.hpp"
#include "simulation/boss/BossState.hpp"
#include "simulation/effects/Sound.hpp"
#include "simulation/BattleActions.hpp"
#include "simulation/math/Trigonometry.hpp"
#include "simulation/math/FiniteSqrt.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/math/PreciseMath.hpp"
#include "simulation/math/Angles.hpp"
#include "simulation/projectile/ProjectilePool.hpp"
#include "simulation/player/PlayerState.hpp"
#include "simulation/ThrowGuard.hpp"
#include "simulation/projectile/ProjectileEmitter.hpp"
#include "simulation/enemy/EnemyDamage.hpp"
namespace kaikeidou {
inline void update_ex_boss_enemy(EnemyBehavior behavior,std::uint32_t index,EnemyPool& enemies,
    ProjectilePools& pool,PlayerState& player,StageState& p,const BossClock& protection,Random& random,RandomPrecision precision,BattleActions& actions){
    const PreciseMath m{static_cast<unsigned>(precision)};
    auto& e = enemies.enemies[index];
    if(behavior == EnemyBehavior::ColdEquations){
        auto& center=pool.bubbles[0];
        const auto dx=m.store(m.sub(m.load(center.position.x),m.load(e.position.x)));
        const auto dy=m.store(m.sub(m.load(center.position.y),m.load(e.position.y)));
        const auto angle=m.store(trig::atan2(dy,dx));
        const auto squared=m.store(m.add(m.mul(m.load(dx),m.load(dx)),m.mul(m.load(dy),m.load(dy))));
        const auto distance=m.store(finite_square_root(squared,m.precision));
        const auto speed=m.store(m.mul(m.load(distance),m.load(p.reals[0])));
        auto value=trig::cosine(angle);e.position.x = m.store(m.add(m.mul(value,m.load(speed)),m.load(e.position.x)));
        value=trig::sine(angle);e.position.y = m.store(m.add(m.mul(value,m.load(speed)),m.load(e.position.y)));
        if(compare(m.add(m.load(center.radius),m.constant(4.0)),m.load(distance))<0){
            e.hp = 0;player.score = player.score+10u;actions.defeatEnemy(index);
            p.integers[2]=140;p.reals[0]=fp::bits(0.005);p.reals[1]=0;
            center.targetRadius = fp::bits(160.0);pool.sounds.raise(SoundCue::Bubble);return;
        }
        if(signedWord(e.age)<30)return;
        e.parameters.counters[0] = e.parameters.counters[0]-1u;if(e.parameters.counters[0])return;
        p.integers[0]=0;p.integers[1]=120;
        emit_projectiles(pool,{{9,0,{{0,0,255}},2,255,1,41},e.position.x,e.position.y,11,
            fp::bits(0.5711986642890546),fp::bits(2.6),e.parameters.values[0],0,LaunchPattern::Ramp},player,p,random,precision);
        p.integers[0]=0;p.integers[1]=40;
        emit_projectiles(pool,{{9,0,{{255,0,0}},2,255,1,41},e.position.x,e.position.y,8,
            fp::bits(angle::quarterPi),fp::bits(1.5),e.parameters.values[1],0,LaunchPattern::Ramp},player,p,random,precision);
        e.parameters.counters[0] = e.parameters.counters[1];if(signedWord(e.parameters.counters[1])>20)e.parameters.counters[1] = e.parameters.counters[1]-4u;
        e.parameters.values[0] = m.store(m.add(m.load(e.parameters.values[0]),m.constant(0.2855993321445273)));
        e.parameters.values[1] = m.store(m.add(m.load(e.parameters.values[1]),m.constant(0.392699081698725)));return;
    }
    if(behavior == EnemyBehavior::SpaceTime){
        if(e.parameters.counters[1]||signedRemainder(e.age,120)!=0)return;
        auto angle=m.store(m.mul(random.real_number(fp::bits(6283.0),precision),m.constant(0.001)));
        const bool early=signedWord(protection.secondsRemaining)>=30;
        for(unsigned j=0;j<(early?42u:72u);++j){
            const auto slot=allocate_projectile(pool,early?ProjectileAllocation{1,2,{{255,0,0}},2,255,0,41}:ProjectileAllocation{33,2,{{0,0,0}},0,255,0,41});
            if(slot!=-1){
                auto& b=pool.bullets[static_cast<std::uint32_t>(slot)];
                b.position.x = e.position.x;b.position.y = e.position.y;b.values[0] = angle;
                b.values[1] = fp::bits(early?2.1:3.5);
                b.values[2] = m.store(m.mul(m.integer(e.parameters.counters[2]),m.constant(0.024)));b.behavior = ProjectileBehavior::SpaceTimeLink;
                if(early&&e.parameters.counters[0]==1)pool.bullets[slot].color={0,0,255};
                else if(early&&e.parameters.counters[0]==2)pool.bullets[slot].color={0,255,0};
            }
            angle=m.store(m.add(m.load(angle),m.constant(early?0.14959965017094287:0.08726646259971667)));
        }
        e.parameters.counters[2] = 0u-e.parameters.counters[2];return;
    }
    THKKD_THROW((std::out_of_range("EX boss enemy outside136..137")));
}
inline void update_ex_boss_enemy_projectile(ProjectilePools& pool,std::uint32_t index,RandomPrecision precision){
    const PreciseMath m{static_cast<unsigned>(precision)};
    auto& b=pool.bullets[index];
    auto value=trig::cosine(b.values[0]);b.position.x = m.store(m.add(m.mul(value,m.load(b.values[1])),m.load(b.position.x)));
    value=trig::sine(b.values[0]);b.position.y = m.store(m.add(m.mul(value,m.load(b.values[1])),m.load(b.position.y)));
    const auto age=signedWord(b.age);
    if(age>=30&&age<=59){b.values[0] = m.store(m.add(m.load(b.values[0]),m.load(b.values[2])));b.values[1] = m.store(m.mul(m.load(b.values[1]),m.constant(0.98)));}
    if(compare(m.constant(464.0),m.load(b.position.y))<0||compare(m.constant(-16.0),m.load(b.position.y))>0||
       compare(m.constant(400.0),m.load(b.position.x))<0||compare(m.constant(-16.0),m.load(b.position.x))>0)b.state = 0;
}
}
