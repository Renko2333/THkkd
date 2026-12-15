#pragma once
#include "core/math/CrtSse2Trig.hpp"
#include "core/stages/ExBossLateTimelineEngine.hpp"
namespace kaikeidou { namespace ex_boss_late_timeline_detail {
inline void Engine::phase16_sanae(){
    if(stage.frame==1)target(150.0,20.0);
    else if(stage.frame==60){presentation.entry_state=4;real(0)=crt_sse2::bits(192.0);real(1)=crt_sse2::bits(150.0);real(2)=0x3ff0000000000000ull;real(3)=0x3ff0000000000000ull;real(4)=crt_sse2::bits(400.0);integer(0)=1;integer(1)=20;integer(2)=integer(1);}
    else if(frame()>=61&&frame()<=299){enemy().position.x = m.store(m.add(m.mul(m.integer(integer(0)),m.load(real(2))),m.constant(192.0)));if(--integer(2)==0){real(2)=m.store(m.add(m.load(real(2)),m.load(real(3))));real(3)=m.store(m.add(m.load(real(3)),m.constant(0.15)));integer(0)=0u-integer(0);if(signed_word(integer(1))>=2){--integer(1);integer(2)=integer(1);}else integer(2)=1;}costume(3);ex_boss_late_timeline_ease(real(0),crt_sse2::bits(192.0),real(4),m.precision);ex_boss_late_timeline_ease(real(1),crt_sse2::bits(-250.0),real(4),m.precision);ex_boss_late_timeline_ease(real(4),crt_sse2::bits(160.0),crt_sse2::bits(50.0),m.precision);}
    else if(stage.frame==300){enemy().behavior = 0;enemy().position.x = crt_sse2::bits(90000.0);enemy().position.y = crt_sse2::bits(90000.0);}
    else if(stage.frame==350){services.beginAttack(100,0,spells::SpaceTimeWeapon);integer(0)=0xffffffffu;integer(1)=0;auto value=random.real_number(crt_sse2::bits(6283.0),precision);integer(3)=ex_boss_late_timeline_convert(m.mul(value,m.constant(0.001)));value=random.real_number(crt_sse2::bits(6283.0),precision);integer(4)=ex_boss_late_timeline_convert(m.mul(value,m.constant(0.001)));
        constexpr std::array<std::array<std::uint32_t,3>,6> colors{{{{255,0,0}},{{0,255,0}},{{0,0,255}},{{0,255,255}},{{255,0,255}},{{255,255,0}}}};
        for(unsigned i=2000;i<=2005;++i){auto& b=bullet(i);b.state = 1;b.age = 0;b.transitionTicks = 0;b.grazeCooldown = 0;b.kind = 0;b.blend = 1;b.opacity = 0;b.clearProtected = 1;b.contactDisabled = 1;b.scale = 0x3ff0000000000000ull;b.slot = i;const auto color=colors[i-2000];ex_boss_late_timeline_color(pool,i,color[0],color[1],color[2]);if(i==2003){b.counters[3] = 200;b.counters[4] = 400;}else if(i==2004){b.counters[3] = 400;b.counters[4] = 0;}else if(i==2005){b.counters[3] = 0;b.counters[4] = 200;}pool.sound_triggers[40]=1;b.counters[0] = 0;b.counters[1] = (i-2000u)*200u;b.behavior = 171;}
    }
    if(frame()<360)return;
    if(frame()<=3200){if(remainder(stage.frame,480)==360){
            constexpr std::array<double,6> first{{30.0,30.0,80.0,192.0,182.0,304.0}},second{{354.0,369.0,304.0,192.0,202.0,80.0}};
            if(integer(1)<6){real(2)=crt_sse2::bits(first[integer(1)]);real(3)=crt_sse2::bits(-16.0);integer(2)=integer(1)==5?67u:100u;if(integer(1)<=1)bullet(2000).values[0] = 0;}
            auto& a=bullet(2000);a.counters[0] = 1;a.counters[2] = 0xffffffffu;a.counters[3] = integer(1);a.counters[5] = integer(2);a.beamOrigin() = ex_boss_late_timeline_convert(m.load(real(2)));a.beamLength() = 0;a.position.x = real(2);a.position.y = real(3);a.age = 0;
            if(integer(1)<6){real(2)=crt_sse2::bits(second[integer(1)]);real(3)=crt_sse2::bits(-16.0);if(integer(1)<=1)bullet(2002).values[0] = 0;}
            auto& b=bullet(2002);b.counters[0] = 1;b.counters[2] = 1;b.counters[3] = 0u-integer(1);b.counters[5] = integer(2);b.beamOrigin() = ex_boss_late_timeline_convert(m.load(real(2)));b.beamLength() = 0;b.position.x = real(2);b.position.y = real(3);b.age = 0;
            if(integer(1)<6){real(2)=crt_sse2::bits(192.0);real(3)=crt_sse2::bits(-16.0);}auto& c=bullet(2004);c.counters[0] = 2;c.counters[5] = integer(2);c.beamOrigin() = ex_boss_late_timeline_convert(m.load(real(2)));c.beamLength() = 0;c.position.x = real(2);c.position.y = real(3);c.age = 0;++integer(1);
        }return;
    }
    if(frame()<=4400){phase16_sanae_moves();return;}phase16_sanae_final();
}
}}
