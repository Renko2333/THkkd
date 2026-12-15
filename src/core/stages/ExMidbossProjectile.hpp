// 原109/111撞边生成110，112追踪玩家并清除附近零号外观普通弹。
#pragma once
#include "core/math/CrtSse2Trig.hpp"
#include "simulation/player/PlayerState.hpp"
#include "core/shared/ThrowGuard.hpp"
#include "core/stages/ExMidbossArithmetic.hpp"
#include "core/shared/FinalProjectileRecord.hpp"
#include "core/entities/ProjectilePattern.hpp"
#include "core/shared/EffectUpdate.hpp"
namespace kaikeidou {
inline void update_ex_midboss_projectile(ProjectilePools& pool,std::uint32_t index,std::uint32_t behavior,const PlayerState& player,StageState& p,EffectShake& shake,Random& random,RandomPrecision precision,GameMath& math){
    using namespace ex_midboss_detail;
    const Arithmetic m{{static_cast<unsigned>(precision)}};
    auto& b=pool.bullets[index];

    if(behavior==109||behavior==111){
        const bool left=b.counters[0]!=0;
        const auto wall=left?20.0:364.0;
        const auto comparison=compare(m.c(wall),m.q(b.position.x));
        const bool bounce=left?comparison>=0:comparison<=0;
        if(!bounce){
            const auto cosine=math.cosine(b.values[0]);b.position.x = m.store(m.add(m.mul(cosine,m.q(b.speed)),m.q(b.position.x)));
            const auto sine=math.sine(b.values[0]);b.position.y = m.store(m.add(m.mul(sine,m.q(b.speed)),m.q(b.position.y)));
            b.speed = m.store(m.add(m.q(b.speed),m.q(b.values[1])));return;
        }
        b.position.x = crt_sse2::bits(wall);b.counters[0] = left?0u:1u;
        const auto dx=m.store(m.sub(m.c(left?364.0:20.0),m.q(b.position.x)));
        const auto destination=random.real_number(crt_sse2::bits(behavior==109?1200.0:1400.0),precision);
        const auto dy=m.store(m.sub(m.add(m.mul(destination,m.c(0.1)),m.c(-20.0)),m.q(b.position.y)));
        const auto angle=math.atan2(dy,dx);b.values[0] = m.store(angle);b.speed = 0;
        if(behavior==109)b.values[1] = m.store(m.add(m.q(b.values[1]),m.c(0.016)));
        else if(compare(m.c(2.3),m.q(b.values[1]))>0)b.values[1] = m.store(m.add(m.q(b.values[1]),m.c(0.2)));
        for(unsigned i=0;i<(behavior==109?26u:32u);++i){
            const auto red=random.integer_bits(100,precision,true);
            const auto blue=red+random.integer_bits(35,precision,true)+120u;
            const auto green=red+random.integer_bits(90,precision,true)+30u;
            const auto slot=allocate_projectile(pool,{0,0,{{red,green,blue}},0,255,0,41});
            if(slot==-1)continue;
            auto& spawned=pool.bullets[slot];
            const auto direction1=m.store(m.mul(random.real_number(crt_sse2::bits(6283.0),precision),m.c(0.001)));
            const auto radius=m.store(m.mul(random.real_number(crt_sse2::bits(4000.0),precision),m.c(0.01)));
            const auto direction2=m.store(m.mul(random.real_number(crt_sse2::bits(6283.0),precision),m.c(0.001)));
            const auto speed=m.store(m.add(m.mul(random.real_number(crt_sse2::bits(150.0),precision),m.c(0.01)),m.n(1.)));
            const auto xcos=math.cosine(direction1);spawned.position.x = m.store(m.add(m.mul(xcos,m.q(radius)),m.q(b.position.x)));
            const auto ysin=math.sine(direction1);spawned.position.y = m.store(m.add(m.mul(ysin,m.q(radius)),m.q(b.position.y)));
            spawned.behavior = 110;spawned.speed = 0;
            const auto vx=math.cosine(direction2);spawned.values[0] = m.store(m.mul(vx,m.q(speed)));
            const auto vy=math.sine(direction2);spawned.values[1] = m.store(m.sub(m.mul(vy,m.q(speed)),m.c(2.2)));
            spawned.values[2] = m.store(m.add(m.mul(random.real_number(crt_sse2::bits(100.0),precision),m.c(0.001)),m.c(0.1)));
            spawned.values[3] = crt_sse2::bits(0.98);
            spawned.values[4] = m.store(m.add(m.mul(random.real_number(crt_sse2::bits(100.0),precision),m.c(0.001)),m.c(0.95)));
        }
        if(shake.active==0)set_effect_screen_shake(shake,6,12);
        return;
    }
    if(behavior==110){
        b.position.x = m.store(m.add(m.q(b.position.x),m.q(b.values[0])));b.position.y = m.store(m.add(m.q(b.position.y),m.q(b.values[1])));
        b.values[1] = m.store(m.add(m.q(b.values[1]),m.q(b.values[2])));b.values[2] = m.store(m.mul(m.q(b.values[2]),m.q(b.values[3])));
        if(compare(m.q(p.reals[0]),m.q(b.position.y))<0&&compare(m.q(b.values[4]),m.q(b.values[1]))<0){b.values[0] = m.store(m.mul(m.q(b.values[0]),m.c(0.92)));b.values[1] = m.store(m.mul(m.q(b.values[1]),m.c(0.92)));}
        if(compare(m.c(-8.0),m.q(b.position.x))>0||compare(m.c(392.0),m.q(b.position.x))<0||compare(m.c(456.0),m.q(b.position.y))<0)b.state = 0;
        return;
    }
    if(behavior==112){
        const auto dx=m.store(m.sub(m.q(player.position.x),m.q(b.position.x)));
        const auto dy=m.store(m.sub(m.q(player.position.y),m.q(b.position.y)));
        const auto angle=m.store(math.atan2(dy,dx));
        const auto square=m.store(m.add(m.mul(m.q(dx),m.q(dx)),m.mul(m.q(dy),m.q(dy))));
        const auto distance=ex_midboss_sqrt(square,m.precision);
        const auto speed=m.store(m.mul(distance,m.q(b.values[0])));
        const auto cosine=math.cosine(angle);b.position.x = m.store(m.add(m.mul(cosine,m.q(speed)),m.q(b.position.x)));
        const auto sine=math.sine(angle);b.position.y = m.store(m.add(m.mul(sine,m.q(speed)),m.q(b.position.y)));
        if(compare(m.c(0.035),m.q(b.values[0]))>0)b.values[0] = m.store(m.add(m.q(b.values[0]),m.c(0.0001)));
        for(std::size_t i=0;i<pool.bullets.size();++i){
            const auto& other=pool.bullets[i];if(other.state!=1||other.kind!=0)continue;
            const auto x=m.store(m.sub(m.q(other.position.x),m.q(b.position.x)));
            const auto y=m.store(m.sub(m.q(other.position.y),m.q(b.position.y)));
            const auto s=m.store(m.add(m.mul(m.q(x),m.q(x)),m.mul(m.q(y),m.q(y))));
            if(compare(ex_midboss_sqrt(s,m.precision),m.c(96.0))<=0)remove_projectile(pool,i,100);
        }
        return;
    }
    THKKD_THROW((std::out_of_range("EX midboss projectile behavior")));
}
}
