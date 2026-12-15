// 原109/111撞边生成110，112追踪玩家并清除附近零号外观普通弹。
#pragma once
#include "simulation/player/PlayerState.hpp"
#include "core/shared/ThrowGuard.hpp"
#include "core/stages/ExMidbossArithmetic.hpp"
#include "core/shared/FinalProjectileRecord.hpp"
#include "core/entities/ProjectilePattern.hpp"
#include "core/shared/EffectUpdate.hpp"
namespace kaikeidou {
inline void update_ex_midboss_projectile(ProjectilePools& pool,std::uint32_t index,std::uint32_t behavior,const PlayerState& player,PatternParameters& p,EffectShake& shake,Random& random,RandomPrecision precision,GameMath& math){
    using namespace ex_midboss_detail;
    const Arithmetic m{{static_cast<unsigned>(precision)}};
    auto& b=pool.bullets[index];

    if(behavior==109||behavior==111){
        const bool left=b.counters[0]!=0;
        const auto wall=left?0x6d1a40u:0x6d2160u;
        const auto comparison=compare(m.c(wall),m.q(b.position.x));
        const bool bounce=left?comparison>=0:comparison<=0;
        if(!bounce){
            const auto cosine=math.cosine(b.values[0]);b.position.x = m.store(m.add(m.mul(cosine,m.q(b.speed)),m.q(b.position.x)));
            const auto sine=math.sine(b.values[0]);b.position.y = m.store(m.add(m.mul(sine,m.q(b.speed)),m.q(b.position.y)));
            b.speed = m.store(m.add(m.q(b.speed),m.q(b.values[1])));return;
        }
        b.position.x = constant(wall);b.counters[0] = left?0u:1u;
        const auto dx=m.store(m.sub(m.c(left?0x6d2160:0x6d1a40),m.q(b.position.x)));
        const auto destination=random.real_number(constant(behavior==109?0x6d1f20:0x6d2870),precision);
        const auto dy=m.store(m.sub(m.add(m.mul(destination,m.c(0x6d1960)),m.c(0x6d19f0)),m.q(b.position.y)));
        const auto angle=math.atan2(dy,dx);b.values[0] = m.store(angle);b.speed = 0;
        if(behavior==109)b.values[1] = m.store(m.add(m.q(b.values[1]),m.c(0x6d2878)));
        else if(compare(m.c(0x6d1ce8),m.q(b.values[1]))>0)b.values[1] = m.store(m.add(m.q(b.values[1]),m.c(0x6d1900)));
        for(unsigned i=0;i<(behavior==109?26u:32u);++i){
            const auto red=random.integer_bits(100,precision,true);
            const auto blue=red+random.integer_bits(35,precision,true)+120u;
            const auto green=red+random.integer_bits(90,precision,true)+30u;
            const auto slot=allocate_projectile(pool,{0,0,{{red,green,blue}},0,255,0,41});
            if(slot==-1)continue;
            auto& spawned=pool.bullets[slot];
            const auto direction1=m.store(m.mul(random.real_number(constant(0x6d1c60),precision),m.c(0x6d1950)));
            const auto radius=m.store(m.mul(random.real_number(constant(0x6d2188),precision),m.c(0x6a7708)));
            const auto direction2=m.store(m.mul(random.real_number(constant(0x6d1c60),precision),m.c(0x6d1950)));
            const auto speed=m.store(m.add(m.mul(random.real_number(constant(0x6d1cc0),precision),m.c(0x6a7708)),m.n(1.)));
            const auto xcos=math.cosine(direction1);spawned.position.x = m.store(m.add(m.mul(xcos,m.q(radius)),m.q(b.position.x)));
            const auto ysin=math.sine(direction1);spawned.position.y = m.store(m.add(m.mul(ysin,m.q(radius)),m.q(b.position.y)));
            spawned.behavior = 110;spawned.speed = 0;
            const auto vx=math.cosine(direction2);spawned.values[0] = m.store(m.mul(vx,m.q(speed)));
            const auto vy=math.sine(direction2);spawned.values[1] = m.store(m.sub(m.mul(vy,m.q(speed)),m.c(0x6d2660)));
            spawned.values[2] = m.store(m.add(m.mul(random.real_number(constant(0x6b25b8),precision),m.c(0x6d1950)),m.c(0x6d1960)));
            spawned.values[3] = constant(0x6d1940);
            spawned.values[4] = m.store(m.add(m.mul(random.real_number(constant(0x6b25b8),precision),m.c(0x6d1950)),m.c(0x6d1a20)));
        }
        if(shake.active==0)set_effect_screen_shake(shake,6,12);
        return;
    }
    if(behavior==110){
        b.position.x = m.store(m.add(m.q(b.position.x),m.q(b.values[0])));b.position.y = m.store(m.add(m.q(b.position.y),m.q(b.values[1])));
        b.values[1] = m.store(m.add(m.q(b.values[1]),m.q(b.values[2])));b.values[2] = m.store(m.mul(m.q(b.values[2]),m.q(b.values[3])));
        if(compare(m.q(p.reals[0]),m.q(b.position.y))<0&&compare(m.q(b.values[4]),m.q(b.values[1]))<0){b.values[0] = m.store(m.mul(m.q(b.values[0]),m.c(0x6d18f8)));b.values[1] = m.store(m.mul(m.q(b.values[1]),m.c(0x6d18f8)));}
        if(compare(m.c(0x6d1a30),m.q(b.position.x))>0||compare(m.c(0x6d1a28),m.q(b.position.x))<0||compare(m.c(0x6d1a48),m.q(b.position.y))<0)b.state = 0;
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
        if(compare(m.c(0x6d1fa0),m.q(b.values[0]))>0)b.values[0] = m.store(m.add(m.q(b.values[0]),m.c(0x6a7888)));
        for(std::size_t i=0;i<pool.bullets.size();++i){
            const auto& other=pool.bullets[i];if(other.state!=1||other.kind!=0)continue;
            const auto x=m.store(m.sub(m.q(other.position.x),m.q(b.position.x)));
            const auto y=m.store(m.sub(m.q(other.position.y),m.q(b.position.y)));
            const auto s=m.store(m.add(m.mul(m.q(x),m.q(x)),m.mul(m.q(y),m.q(y))));
            if(compare(ex_midboss_sqrt(s,m.precision),m.c(0x6d1c58))<=0)remove_projectile(pool,i,100);
        }
        return;
    }
    THKKD_THROW((std::out_of_range("EX midboss projectile behavior")));
}
}
