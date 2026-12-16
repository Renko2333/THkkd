#pragma once
#include "simulation/math/PreciseMath.hpp"
#include "simulation/math/CrtSse2Trig.hpp"
#include "simulation/stages/extra/ExBossLateTimelineEngine.hpp"
namespace kaikeidou { namespace ex_boss_late_timeline_detail {
inline void Engine::phase16_sanae_moves(){
    struct Event{std::uint32_t frame,slot,mode;bool right;unsigned extra;bool advance;};
    constexpr std::array<Event,11> events{{{3300,2000,3,false,0,false},{3500,2001,3,true,0,false},{3600,2005,4,true,0,true},{3700,2002,3,false,1,false},{3800,2003,4,false,0,false},{3900,2000,3,true,1,false},{4000,2004,4,true,0,true},{4100,2001,3,false,2,false},{4200,2005,4,false,0,false},{4300,2002,3,true,3,false},{4400,2003,4,true,0,true}}};
    for(const auto& e:events)if(stage.frame==e.frame){
        real(2)=crt_sse2::bits(e.right?400.0:-16.0);real(3)=crt_sse2::bits(e.mode==4?224.0:e.right?348.0:100.0);integer(2)=83;auto& b=bullet(e.slot);b.counters[0] = e.mode;
        if(e.mode==3){b.counters[2] = e.right?1u:0xffffffffu;b.counters[3] = e.right?0u-integer(1):integer(1);b.counters[5] = integer(2);if(e.extra==2)b.counters[6] = random.integer_bits(1,precision,true);}
        else{b.counters[5] = integer(2);b.counters[6] = e.right?0u-integer(1):integer(1);b.counters[7] = random.integer_bits(7,precision,true);}
        b.beamOrigin() = colorInteger(m.load(real(3)));b.beamLength() = 0;
        if(e.extra==1){const auto value=random.real_number(crt_sse2::bits(6283.0),precision);b.values[1] = m.store(m.mul(value,m.constant(0.001)));}
        else if(e.extra==2){b.values[0] = m.store(m.integer(random.integer_bits(6,precision,true)*5u-15u));b.values[1] = 0;}
        else if(e.extra==3)b.values[0] = crt_sse2::bits(40.0);
        b.position.x = real(2);b.position.y = real(3);b.age = 0;if(e.advance)++integer(1);return;
    }
}
}}
