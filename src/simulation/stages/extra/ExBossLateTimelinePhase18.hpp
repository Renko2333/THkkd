#pragma once
#include "simulation/math/Trigonometry.hpp"
#include "simulation/math/PreciseMath.hpp"
#include "simulation/math/CrtSse2Trig.hpp"
#include "simulation/ThrowGuard.hpp"
#include "simulation/stages/extra/ExBossLateTimelineEngine.hpp"
namespace kaikeidou { namespace ex_boss_late_timeline_detail {
inline void Engine::phase18(){
    if(stage.frame==60||stage.frame==70){
        const auto base=m.store(m.mul(random.real_number(crt_sse2::bits(6283.0),precision),m.constant(0.001)));std::array<std::uint32_t,3> color{};
        if(character==0)color={{254,254,254}};else if(character==1)color={{0,0,0}};else if(character==2){for(unsigned i=0;i<3;++i)color[i]=colorInteger(m.load(background.reals[7u+i]))*255u;}else THKKD_THROW((std::out_of_range("Original EX phase18 color locals require character0..2")));
        for(unsigned i=0;i<32;++i){const auto slot=allocate_projectile(pool,{31,3,color,0,255,1,41});if(slot==-1)continue;auto& b=bullet(static_cast<std::uint32_t>(slot));
            const auto initial=m.store(m.add(m.mul(m.integer(i),m.constant(0.1963495408493625)),m.load(base)));auto value=random.real_number(crt_sse2::bits(50.0),precision);const auto angle=m.store(m.sub(m.add(m.mul(value,m.constant(0.001)),m.load(initial)),m.constant(0.1)));b.behavior = 178;
            value=random.real_number(crt_sse2::bits(6283.0),precision);b.values[0] = m.store(m.mul(value,m.constant(0.001)));const auto positive=random.integer_bits(1,precision,true)!=0;value=random.real_number(crt_sse2::bits(200.0),precision);if(!positive)value.negative=!value.negative;b.values[1] = m.store(m.sub(m.mul(value,m.constant(0.0001)),m.constant(0.01)));
            value=random.real_number(crt_sse2::bits(100.0),precision);const auto speed=m.store(m.add(m.mul(value,m.constant(0.003)),m.constant(0.6)));
            value=trig::cosine(angle);b.velocity.x = m.store(m.mul(value,m.load(speed)));value=trig::sine(angle);b.velocity.y = m.store(m.mul(value,m.load(speed)));b.position.x = m.store(m.add(m.mul(m.load(b.velocity.x),m.constant(4.0)),m.constant(192.0)));b.position.y = m.store(m.add(m.mul(m.load(b.velocity.y),m.constant(4.0)),m.constant(224.0)));
            value=random.real_number(crt_sse2::bits(6283.0),precision);b.angle = m.store(m.mul(value,m.constant(0.001)));b.contactDisabled = 1;b.clearProtected = 1;
        }
    }else if(stage.frame==80){enemy().position.x = crt_sse2::bits(192.0);enemy().position.y = crt_sse2::bits(224.0);presentation.entryState=2;}
    else if(stage.frame==180){++stage.subphase;reset();}
}
}}
