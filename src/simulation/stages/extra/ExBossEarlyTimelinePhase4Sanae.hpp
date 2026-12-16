#pragma once
#include "simulation/math/Trigonometry.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/math/CrtSse2Trig.hpp"
#include "simulation/stages/extra/ExBossEarlyTimelineEngine.hpp"
namespace kaikeidou { namespace ex_boss_early_timeline_detail {
inline void Engine::phase4_sanae(){
    if(stage.frame==1)target(120.0,30.0);
    else if(stage.frame==160){actions.beginAttack(60,stage.bossHpMultiplier*20000u,spells::AscendedMaster);}
    else if(stage.frame==260){real(0)=0;real(1)=crt_sse2::bits(-75.0);real(2)=m.store(m.mul(random.real_number(crt_sse2::bits(360.0),precision),m.constant(0.1)));real(3)=0;real(4)=m.store(m.add(m.mul(random.real_number(crt_sse2::bits(80.0),precision),m.constant(0.1)),m.constant(-2.0)));costume(3);}
    if(frame()<290)return;
    integer(0)=static_cast<std::uint32_t>(signedRemainder(stage.frame,270));
    if(integer(0)==20||integer(0)==155){
        const bool second=integer(0)==155;
        if(compare(m.constant(420.0),m.load(real(1)))>0)real(1)=m.store(m.add(m.load(real(1)),m.constant(125.0)));
        real(2)=m.store(m.mul(random.real_number(crt_sse2::bits(300.0),precision),m.constant(0.1)));
        const auto shift=random.real_number(crt_sse2::bits(100.0),precision);real(3)=m.store(m.add(m.mul(shift,m.constant(0.01)),m.load(real(3))));
        real(4)=m.store(m.add(m.mul(random.real_number(crt_sse2::bits(80.0),precision),m.constant(0.1)),m.constant(-2.0)));
        const auto y=m.store(m.add(m.load(real(1)),m.load(real(2))));effect_at(10,second?std::array<std::uint32_t,3>{{0,255,127}}:std::array<std::uint32_t,3>{{255,127,0}},crt_sse2::bits(second?354.0:30.0),y);
    }else if((signedWord(integer(0))>=60&&signedWord(integer(0))<=79)||(signedWord(integer(0))>=195&&signedWord(integer(0))<=214)){
        const bool second=signedWord(integer(0))>=195;
        const auto slot=allocate_projectile(pool,{1,0,second?std::array<std::uint32_t,3>{{0,255,127}}:std::array<std::uint32_t,3>{{255,127,0}},0,255,0,41});
        if(slot!=-1){auto& b=bullet(static_cast<std::uint32_t>(slot));b.behavior = 134;
            const auto offset=m.integer((integer(0)-(second?195u:60u))*20u);b.position.x = m.store(second?m.sub(m.sub(m.constant(384.0),m.load(real(4))),offset):m.add(m.add(m.constant(0.),m.load(real(4))),offset));
            const auto base=m.store(m.add(m.load(real(1)),m.load(real(2))));auto value=trig::sine(real(3));b.position.y = m.store(m.add(m.mul(value,m.constant(4.0)),m.load(base)));b.velocity.x = 0;
            value=trig::sine(real(3));b.velocity.y = m.store(m.add(m.add(value,value),m.constant(-50.0)));b.counters[0] = 50;b.counters[1] = 49;
        }
        real(3)=m.store(m.add(m.load(real(3)),m.constant(0.5)));
    }else if(integer(0)==19){auto value=random.real_number(crt_sse2::bits(100.0),precision);put(enemy().parameters.values[0],m.add(value,m.constant(142.0)));value=random.real_number(crt_sse2::bits(400.0),precision);put(enemy().parameters.values[1],m.add(m.mul(value,m.constant(0.1)),m.constant(100.0)));}
}
}}
