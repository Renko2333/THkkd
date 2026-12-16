#pragma once
#include "simulation/math/Trigonometry.hpp"
#include "simulation/math/FiniteSqrt.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/math/CrtSse2Trig.hpp"
#include "simulation/stages/extra/ExBossEarlyTimelineEngine.hpp"
namespace kaikeidou { namespace ex_boss_early_timeline_detail {
inline void Engine::phase6_sanae(){
    if(stage.frame==1){target(110.0,30.0);return;}
    if(stage.frame==150){actions.beginAttack(60,stage.bossHpMultiplier*24000u,spells::Rewind);integer(3)=random.integer_bits(1,precision,true)*2u-1u;return;}
    if(frame()<210)return;
    integer(2)=static_cast<std::uint32_t>(signedRemainder(stage.frame,600));
    if(integer(2)==210){effect(12,{{255,255,0}});integer(3)=0u-integer(3);costume(3);}
    else if(signedWord(integer(2))>=250&&signedWord(integer(2))<=400){
        if(signedRemainder(integer(2),10)!=0)return;
        const auto slot=allocate_projectile(pool,{18,1,{{255,255,0}},0,255,1,41});if(slot==-1)return;auto& b=bullet(static_cast<std::uint32_t>(slot));b.counters[0] = 0;b.counters[1] = static_cast<std::uint32_t>(signedWord(integer(2)-160u)/2)+40u;
        b.values[0] = m.store(m.add(m.mul(random.real_number(crt_sse2::bits(4240.0),precision),m.constant(0.1)),m.constant(-20.0)));
        b.values[1] = m.store(m.add(m.mul(random.real_number(crt_sse2::bits(600.0),precision),m.constant(0.1)),m.constant(0.)));
        b.values[2] = m.store(m.add(m.mul(random.real_number(crt_sse2::bits(60.0),precision),m.constant(0.01)),m.constant(1.2707963267949)));b.position.x = b.values[0];b.position.y = b.values[1];
        auto value=trig::cosine(b.values[2]);b.velocity.x = m.store(m.mul(value,m.constant(4.8)));value=trig::sine(b.values[2]);b.velocity.y = m.store(m.mul(value,m.constant(4.8)));b.angle = b.values[2];b.behavior = 143;b.clearProtected = 1;
    }else if(integer(2)==460){effect(12,{{0,255,255}});costume(3);}
    else if(signedWord(integer(2))>=500&&signedWord(integer(2))<=548){
        if(signedRemainder(integer(2),2)!=0)return;
        if(integer(2)==500){real(0)=m.store(m.mul(random.real_number(crt_sse2::bits(6283.0),precision),m.constant(0.001)));real(1)=m.store(m.mul(random.real_number(crt_sse2::bits(6283.0),precision),m.constant(0.001)));}
        for(unsigned i=0;i<=4;++i){
            const auto rx=m.store(m.integer(i*30u+25u)),ry=m.store(m.integer(i*18u+15u));const auto rotation=m.store(m.add(m.mul(m.mul(m.integer(i),m.constant(0.08)),m.integer(integer(3))),m.load(real(0))));
            const auto slot=allocate_projectile(pool,{9,0,{{0,255,255}},2,255,1,41});if(slot==-1)continue;auto& b=bullet(static_cast<std::uint32_t>(slot));
            b.position.x = m.store(ellipse(false,[&](){return real(1);},[&](){return rotation;},[&](){return m.load(rx);},[&](){return m.load(ry);},[&](){return q(enemy().position.x);}));
            b.position.y = m.store(ellipse(true,[&](){return real(1);},[&](){return rotation;},[&](){return m.load(rx);},[&](){return m.load(ry);},[&](){return q(enemy().position.y);}));
            const auto dx=m.store(m.sub(m.load(b.position.x),q(enemy().position.x))),dy=m.store(m.sub(m.load(b.position.y),q(enemy().position.y)));
            auto value=trig::atan2(dy,dx);const auto direction=m.store(m.sub(value,m.mul(m.integer(integer(3)),m.constant(0.9))));
            const auto x=m.sub(m.load(b.position.x),q(enemy().position.x)),y=m.sub(m.load(b.position.y),q(enemy().position.y));const auto square=m.store(m.add(m.mul(x,x),m.mul(y,y)));
            value=finite_square_root(square,m.precision);const auto speed=m.store(m.mul(value,m.constant(0.03)));
            value=trig::cosine(direction);b.velocity.x = m.store(m.mul(value,m.add(m.constant(1.8),m.load(speed))));value=trig::sine(direction);b.velocity.y = m.store(m.mul(value,m.add(m.constant(1.8),m.load(speed))));
            b.age = integer(2)-550u;b.counters[0] = 0;b.counters[1] = 60;if(i==0)b.clearProtected = 1;
            b.behavior = 8u+(compare(m.load(b.velocity.x),m.constant(0.))>=0?2u:0u)+(compare(m.load(b.velocity.y),m.constant(0.))>=0?1u:0u);
        }
        real(1)=m.store(m.add(m.load(real(1)),m.constant(0.251327412287184)));
    }else if(integer(2)==160){auto value=random.real_number(crt_sse2::bits(260.0),precision);put(enemy().parameters.values[0],m.add(value,m.constant(62.0)));value=random.real_number(crt_sse2::bits(400.0),precision);put(enemy().parameters.values[1],m.add(m.mul(value,m.constant(0.1)),m.constant(90.0)));}
}
}}
