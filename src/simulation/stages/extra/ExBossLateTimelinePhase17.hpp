#pragma once
#include "simulation/math/Trigonometry.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/math/CrtSse2Trig.hpp"
#include "simulation/math/Angles.hpp"
#include "simulation/stages/extra/ExBossLateTimelineEngine.hpp"
namespace kaikeidou { namespace ex_boss_late_timeline_detail {
inline void Engine::phase17(){
    if(player.bombTicks){protection.immunity=1;allocation.showMarker=0;}else{protection.immunity=0;allocation.showMarker=1;}
    if(stage.frame==1){enemy().position.x = crt_sse2::bits(90000.0);enemy().position.y = crt_sse2::bits(90000.0);enemy().behavior = 0;presentation.entryState=2;}
    if(character==0)phase17_reimu();else if(character==1)phase17_marisa();else phase17_sanae();
}
inline void Engine::phase17_reimu(){
    if(stage.frame==200){actions.beginAttack(62,0,spells::White);enemy().behavior = 0;}
    else if(stage.frame==300){effect_at(10,{{254,254,254}},crt_sse2::bits(192.0),crt_sse2::bits(224.0));real(0)=crt_sse2::bits(0.05);integer(0)=6;}
    if(frame()<340||signedRemainder(stage.frame,150)!=40)return;
    effect_at(14,{{254,254,254}},crt_sse2::bits(192.0),crt_sse2::bits(224.0));auto value=random.real_number(crt_sse2::bits(6283.0),precision);enemy().parameters.values[0] = m.store(m.mul(value,m.constant(0.001)));value=random.real_number(crt_sse2::bits(6283.0),precision);enemy().parameters.values[1] = m.store(m.mul(value,m.constant(0.001)));
    for(unsigned i=0;i<16;++i){
        for(unsigned j=0;j<10;++j){const auto slot=allocate_projectile(pool,{14,2,{{254,254,254}},0,255,0,41});if(slot==-1)continue;auto& b=bullet(static_cast<std::uint32_t>(slot));b.behavior = 177;b.values[0] = m.store(m.add(m.mul(m.integer(j),m.constant(0.6283185307179601)),m.load(enemy().parameters.values[0])));b.values[1] = enemy().parameters.values[1];b.values[2] = crt_sse2::bits(0.01);b.values[3] = 0x3ff0000000000000ull;b.position.x = crt_sse2::bits(192.0);b.position.y = crt_sse2::bits(224.0);
            value=trig::sine(b.values[1]);b.angle = m.store(m.add(m.mul(value,m.constant(0.1)),m.load(b.values[0])));b.age = 0xfffffffeu-i*5u;
        }
        enemy().parameters.values[1] = m.store(m.add(m.load(enemy().parameters.values[1]),m.load(real(0))));
    }
    real(0)=m.store(m.mul(m.load(real(0)),m.constant(-1.0)));if(frame()<700)return;
    value=random.real_number(crt_sse2::bits(6283.0),precision);enemy().parameters.values[0] = m.store(m.mul(value,m.constant(0.001)));
    for(std::uint32_t i=0;signedWord(i)<signedWord(integer(0));++i){const auto slot=allocate_projectile(pool,{31,1,{{254,254,254}},0,255,1,41});if(slot==-1)continue;auto& b=bullet(static_cast<std::uint32_t>(slot));
        const auto angle=m.store(m.add(m.mul(m.div(m.constant(angle::twoPi),m.integer(integer(0))),m.integer(i)),m.load(enemy().parameters.values[0])));b.behavior = 178;value=random.real_number(crt_sse2::bits(6283.0),precision);b.values[0] = m.store(m.mul(value,m.constant(0.001)));
        const auto positive=random.integer_bits(1,precision,true)!=0;value=random.real_number(crt_sse2::bits(100.0),precision);value=m.add(m.mul(value,m.constant(0.0001)),m.constant(0.003));if(!positive)value.negative=!value.negative;b.values[1] = m.store(value);b.position.x = crt_sse2::bits(192.0);b.position.y = crt_sse2::bits(224.0);
        value=trig::cosine(angle);b.velocity.x = m.store(m.mul(value,m.constant(0.3)));value=trig::sine(angle);b.velocity.y = m.store(m.mul(value,m.constant(0.3)));value=random.real_number(crt_sse2::bits(6283.0),precision);b.angle = m.store(m.mul(value,m.constant(0.001)));b.contactDisabled = 1;b.clearProtected = 1;
    }
    integer(0)+=2;
}
}}
