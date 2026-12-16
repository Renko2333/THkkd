#pragma once
#include "simulation/math/Trigonometry.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/math/CrtSse2Trig.hpp"
#include "simulation/math/Angles.hpp"
#include "simulation/stages/extra/ExBossEarlyTimelineEngine.hpp"
namespace kaikeidou { namespace ex_boss_early_timeline_detail {
inline void Engine::phase4_reimu(){
    if(stage.frame==1)target(120.0,30.0);
    else if(stage.frame==150){actions.beginAttack(60,stage.bossHpMultiplier*23000u,spells::HigherSelf);integer(1)=1;}
    if(frame()<250)return;
    integer(0)=static_cast<std::uint32_t>(signedRemainder(stage.frame,600));
    const auto period=integer(0);
    if(period==250||period==350||period==450||period==550){
        auto value=m.mul(random.real_number(crt_sse2::bits(200.0),precision),m.constant(0.1));real(0)=m.store(period==350||period==450?m.sub(m.constant(344.0),value):m.add(value,m.constant(40.0)));
        value=m.mul(random.real_number(crt_sse2::bits(200.0),precision),m.constant(0.1));real(1)=m.store(period==450||period==550?m.sub(m.constant(408.0),value):m.add(value,m.constant(40.0)));
        effect_at(10,{{255,0,0}},real(0),real(1));if(period==250)integer(1)=0u-integer(1);
    }else if(period==290||period==390||period==490||period==590){
        const auto start=m.store(m.mul(random.real_number(crt_sse2::bits(6283.0),precision),m.constant(0.001)));
        for(unsigned i=0;i<32;++i){
            const auto slot=allocate_projectile(pool,{1,period>=490?3:2,{{255,0,0}},0,255,0,41});if(slot==-1)continue;auto& b=bullet(static_cast<std::uint32_t>(slot));
            b.behavior = 134;b.position.x = real(0);b.position.y = real(1);const auto direction=m.store(m.add(m.mul(m.mul(m.integer(i),m.constant(0.1963495408493625)),m.integer(integer(1))),m.load(start)));
            auto value=trig::cosine(direction);b.velocity.x = m.store(m.mul(value,m.constant(20.0)));value=trig::sine(direction);b.velocity.y = m.store(m.mul(value,m.constant(20.0)));b.counters[0] = 32;b.counters[1] = i;
        }
    }else if(period==50){effect(12,{{255,0,255}});costume(3);}
    else if(period==90){
        // 原横向差也减Boss纵坐标，保留这个坐标混用。
        const auto dx=m.store(m.sub(m.load(player.position.x),q(enemy().position.y)));const auto dy=m.store(m.sub(m.load(player.position.y),q(enemy().position.y)));
        const auto start=m.store(m.sub(trig::atan2(dy,dx),m.constant(angle::pi)));
        for(unsigned i=0;i<48;++i){
            const auto slot=allocate_projectile(pool,{2,1,{{255,0,255}},2,255,0,41});if(slot==-1)continue;auto& b=bullet(static_cast<std::uint32_t>(slot));
            b.behavior = 134;b.position.x = enemy().position.x;b.position.y = enemy().position.y;const auto direction=m.store(m.sub(m.load(start),m.mul(m.mul(m.integer(i),m.constant(0.130899693899575)),m.integer(integer(1)))));
            auto value=trig::cosine(direction);b.velocity.x = m.store(m.mul(value,m.constant(65.0)));value=trig::sine(direction);b.velocity.y = m.store(m.mul(value,m.constant(65.0)));b.counters[0] = 96;b.counters[1] = i*2u;
        }
    }else if(period==150){auto value=random.real_number(crt_sse2::bits(260.0),precision);put(enemy().parameters.values[0],m.add(value,m.constant(62.0)));value=random.real_number(crt_sse2::bits(400.0),precision);put(enemy().parameters.values[1],m.add(m.mul(value,m.constant(0.1)),m.constant(120.0)));}
}
}}
