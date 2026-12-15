#pragma once
#include "core/math/CrtSse2Trig.hpp"
#include "core/stages/ExBossEarlyTimelineEngine.hpp"
namespace kaikeidou { namespace ex_boss_early_timeline_detail {
inline void Engine::phase4_sanae(){
    if(stage.frame==1)target(120.0,30.0);
    else if(stage.frame==160){ex_boss_early_timeline_name(context.spell_name,0x6c5ce8);services.configure_phase(1,60,extra.boss_hp_multiplier*20000u,130);}
    else if(stage.frame==260){real(0)=0;real(1)=crt_sse2::bits(-75.0);real(2)=m.store(m.mul(random.real_number(crt_sse2::bits(360.0),precision),m.c(0.1)));real(3)=0;real(4)=m.store(m.add(m.mul(random.real_number(crt_sse2::bits(80.0),precision),m.c(0.1)),m.c(-2.0)));costume(3);}
    if(frame()<290)return;
    integer(0)=static_cast<std::uint32_t>(remainder(stage.frame,270));
    if(integer(0)==20||integer(0)==155){
        const bool second=integer(0)==155;
        if(compare(m.c(420.0),m.q(real(1)))>0)real(1)=m.store(m.add(m.q(real(1)),m.c(125.0)));
        real(2)=m.store(m.mul(random.real_number(crt_sse2::bits(300.0),precision),m.c(0.1)));
        const auto shift=random.real_number(crt_sse2::bits(100.0),precision);real(3)=m.store(m.add(m.mul(shift,m.c(0.01)),m.q(real(3))));
        real(4)=m.store(m.add(m.mul(random.real_number(crt_sse2::bits(80.0),precision),m.c(0.1)),m.c(-2.0)));
        const auto y=m.store(m.add(m.q(real(1)),m.q(real(2))));effect_at(10,second?std::array<std::uint32_t,3>{{0,255,127}}:std::array<std::uint32_t,3>{{255,127,0}},crt_sse2::bits(second?354.0:30.0),y);
    }else if((signed_word(integer(0))>=60&&signed_word(integer(0))<=79)||(signed_word(integer(0))>=195&&signed_word(integer(0))<=214)){
        const bool second=signed_word(integer(0))>=195;
        const auto slot=allocate_projectile(pool,{1,0,second?std::array<std::uint32_t,3>{{0,255,127}}:std::array<std::uint32_t,3>{{255,127,0}},0,255,0,41});
        if(slot!=-1){auto& b=bullet(static_cast<std::uint32_t>(slot));b.behavior = 134;
            const auto offset=m.i((integer(0)-(second?195u:60u))*20u);b.position.x = m.store(second?m.sub(m.sub(m.c(384.0),m.q(real(4))),offset):m.add(m.add(m.n(0.),m.q(real(4))),offset));
            const auto base=m.store(m.add(m.q(real(1)),m.q(real(2))));auto value=math.sine(real(3));b.position.y = m.store(m.add(m.mul(value,m.c(4.0)),m.q(base)));b.velocity.x = 0;
            value=math.sine(real(3));b.velocity.y = m.store(m.add(m.add(value,value),m.c(-50.0)));b.counters[0] = 50;b.counters[1] = 49;
        }
        real(3)=m.store(m.add(m.q(real(3)),m.c(0.5)));
    }else if(integer(0)==19){auto value=random.real_number(crt_sse2::bits(100.0),precision);put(enemy().parameters.values[0],m.add(value,m.c(142.0)));value=random.real_number(crt_sse2::bits(400.0),precision);put(enemy().parameters.values[1],m.add(m.mul(value,m.c(0.1)),m.c(100.0)));}
}
}}
