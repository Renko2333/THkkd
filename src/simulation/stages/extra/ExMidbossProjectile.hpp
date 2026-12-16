// 原109/111撞边生成110，112追踪玩家并清除附近零号外观普通弹。
#pragma once
#include "simulation/math/FloatBits.hpp"
#include "simulation/math/Trigonometry.hpp"
#include "simulation/math/FiniteSqrt.hpp"
#include "simulation/math/PreciseMath.hpp"
#include "simulation/player/PlayerState.hpp"
#include "simulation/ThrowGuard.hpp"
#include "simulation/projectile/PatternTools.hpp"
#include "simulation/projectile/ProjectilePattern.hpp"
#include "simulation/effects/EffectUpdate.hpp"
namespace kaikeidou {
inline void update_ex_midboss_projectile(ProjectilePools& pool,std::uint32_t index,ProjectileBehavior behavior,const PlayerState& player,StageState& p,EffectShake& shake,Random& random,RandomPrecision precision){
    const PreciseMath m{static_cast<unsigned>(precision)};
    auto& b=pool.bullets[index];

    if(behavior == ProjectileBehavior::HighTide||behavior == ProjectileBehavior::LowTide){
        const bool left=b.counters[0]!=0;
        const auto wall=left?20.0:364.0;
        const auto comparison=compare(m.constant(wall),m.load(b.position.x));
        const bool bounce=left?comparison>=0:comparison<=0;
        if(!bounce){
            const auto cosine=trig::cosine(b.values[0]);b.position.x = m.store(m.add(m.mul(cosine,m.load(b.speed)),m.load(b.position.x)));
            const auto sine=trig::sine(b.values[0]);b.position.y = m.store(m.add(m.mul(sine,m.load(b.speed)),m.load(b.position.y)));
            b.speed = m.store(m.add(m.load(b.speed),m.load(b.values[1])));return;
        }
        b.position.x = fp::bits(wall);b.counters[0] = left?0u:1u;
        const auto dx=m.store(m.sub(m.constant(left?364.0:20.0),m.load(b.position.x)));
        const auto destination=random.real_number(fp::bits(behavior == ProjectileBehavior::HighTide?1200.0:1400.0),precision);
        const auto dy=m.store(m.sub(m.add(m.mul(destination,m.constant(0.1)),m.constant(-20.0)),m.load(b.position.y)));
        const auto angle=trig::atan2(dy,dx);b.values[0] = m.store(angle);b.speed = 0;
        if(behavior == ProjectileBehavior::HighTide)b.values[1] = m.store(m.add(m.load(b.values[1]),m.constant(0.016)));
        else if(compare(m.constant(2.3),m.load(b.values[1]))>0)b.values[1] = m.store(m.add(m.load(b.values[1]),m.constant(0.2)));
        for(unsigned i=0;i<(behavior == ProjectileBehavior::HighTide?26u:32u);++i){
            const auto red=random.integer_bits(100,precision,true);
            const auto blue=red+random.integer_bits(35,precision,true)+120u;
            const auto green=red+random.integer_bits(90,precision,true)+30u;
            const auto slot=allocate_projectile(pool,{0,0,{{red,green,blue}},0,255,0,41});
            if(slot==-1)continue;
            auto& spawned=pool.bullets[slot];
            const auto direction1=m.store(m.mul(random.real_number(fp::bits(6283.0),precision),m.constant(0.001)));
            const auto radius=m.store(m.mul(random.real_number(fp::bits(4000.0),precision),m.constant(0.01)));
            const auto direction2=m.store(m.mul(random.real_number(fp::bits(6283.0),precision),m.constant(0.001)));
            const auto speed=m.store(m.add(m.mul(random.real_number(fp::bits(150.0),precision),m.constant(0.01)),m.constant(1.)));
            const auto xcos=trig::cosine(direction1);spawned.position.x = m.store(m.add(m.mul(xcos,m.load(radius)),m.load(b.position.x)));
            const auto ysin=trig::sine(direction1);spawned.position.y = m.store(m.add(m.mul(ysin,m.load(radius)),m.load(b.position.y)));
            spawned.behavior = ProjectileBehavior::HighTideFragment;spawned.speed = 0;
            const auto vx=trig::cosine(direction2);spawned.values[0] = m.store(m.mul(vx,m.load(speed)));
            const auto vy=trig::sine(direction2);spawned.values[1] = m.store(m.sub(m.mul(vy,m.load(speed)),m.constant(2.2)));
            spawned.values[2] = m.store(m.add(m.mul(random.real_number(fp::bits(100.0),precision),m.constant(0.001)),m.constant(0.1)));
            spawned.values[3] = fp::bits(0.98);
            spawned.values[4] = m.store(m.add(m.mul(random.real_number(fp::bits(100.0),precision),m.constant(0.001)),m.constant(0.95)));
        }
        if(shake.active==0)set_effect_screen_shake(shake,6,12);
        return;
    }
    if(behavior == ProjectileBehavior::HighTideFragment){
        b.position.x = m.store(m.add(m.load(b.position.x),m.load(b.values[0])));b.position.y = m.store(m.add(m.load(b.position.y),m.load(b.values[1])));
        b.values[1] = m.store(m.add(m.load(b.values[1]),m.load(b.values[2])));b.values[2] = m.store(m.mul(m.load(b.values[2]),m.load(b.values[3])));
        if(compare(m.load(p.reals[0]),m.load(b.position.y))<0&&compare(m.load(b.values[4]),m.load(b.values[1]))<0){b.values[0] = m.store(m.mul(m.load(b.values[0]),m.constant(0.92)));b.values[1] = m.store(m.mul(m.load(b.values[1]),m.constant(0.92)));}
        if(compare(m.constant(-8.0),m.load(b.position.x))>0||compare(m.constant(392.0),m.load(b.position.x))<0||compare(m.constant(456.0),m.load(b.position.y))<0)b.state = 0;
        return;
    }
    if(behavior == ProjectileBehavior::SaltMill){
        const auto dx=m.store(m.sub(m.load(player.position.x),m.load(b.position.x)));
        const auto dy=m.store(m.sub(m.load(player.position.y),m.load(b.position.y)));
        const auto angle=m.store(trig::atan2(dy,dx));
        const auto square=m.store(m.add(m.mul(m.load(dx),m.load(dx)),m.mul(m.load(dy),m.load(dy))));
        const auto distance=finite_square_root(square,m.precision);
        const auto speed=m.store(m.mul(distance,m.load(b.values[0])));
        const auto cosine=trig::cosine(angle);b.position.x = m.store(m.add(m.mul(cosine,m.load(speed)),m.load(b.position.x)));
        const auto sine=trig::sine(angle);b.position.y = m.store(m.add(m.mul(sine,m.load(speed)),m.load(b.position.y)));
        if(compare(m.constant(0.035),m.load(b.values[0]))>0)b.values[0] = m.store(m.add(m.load(b.values[0]),m.constant(0.0001)));
        for(std::size_t i=0;i<pool.bullets.size();++i){
            const auto& other=pool.bullets[i];if(other.state!=1||other.kind!=0)continue;
            const auto x=m.store(m.sub(m.load(other.position.x),m.load(b.position.x)));
            const auto y=m.store(m.sub(m.load(other.position.y),m.load(b.position.y)));
            const auto s=m.store(m.add(m.mul(m.load(x),m.load(x)),m.mul(m.load(y),m.load(y))));
            if(compare(finite_square_root(s,m.precision),m.constant(96.0))<=0)pool.bullets[i].clear(BulletClear::All);
        }
        return;
    }
    THKKD_THROW((std::out_of_range("EX midboss projectile behavior")));
}
}
