#pragma once
#include "core/stages/ExBossMiddleTimelineEngine.hpp"
namespace kaikeidou { namespace ex_boss_middle_timeline_detail {
inline void Engine::phase13(){
    random.real_number(0,precision);const auto who=character==0?0u:character==1?1u:2u;
    if(stage.frame==1){target(who==0?0x6d1b20:0x6d1af0,0x6b25f8);protection.immunity=2;}
    else if(who==0&&stage.frame==60){
        auto& s=pool.secondary[1];s.active = 1;pool.sound_triggers[18]=1;s.values[0] = constant(0x6d2618);s.values[1] = constant(0x6d1f60);s.values[2] = constant(0x6d2ec0);s.values[3] = 0;
        auto value=math.cosine(s.values[0]);s.position.x = m.store(m.add(m.mul(value,m.q(s.values[1])),m.c(0x6d1a60)));value=math.sine(s.values[0]);s.position.y = m.store(m.add(m.mul(value,m.q(s.values[1])),m.c(0x6d1b38)));
        s.radius = constant(0x6d1e38);s.targetRadius = constant(0x6d1a90);s.color[0] = constant(0x6d18f0);s.color[1] = constant(0x6d1900);s.color[2] = constant(0x6d19d8);s.behavior = 158;s.touching = 0;s.phase = 0;costume(3);
    }else if(who==1&&frame()>=60&&frame()<=210&&remainder(stage.frame,10)==0){
        const auto index=stage.frame/10u-6u;const auto angle=m.store(m.add(m.mul(m.i(index),m.c(0x6d27f8)),m.c(0x6d1b60)));auto& s=pool.secondary[index];s.active = 1;pool.sound_triggers[18]=1;
        auto value=math.cosine(angle);s.position.x = m.store(m.add(m.mul(value,m.c(0x6d1cc0)),m.c(0x6d1a60)));value=math.sine(angle);s.position.y = m.store(m.add(m.mul(value,m.c(0x6d1cc0)),m.c(0x6d1af0)));
        s.radius = constant(0x6d1e38);s.targetRadius = constant(0x6d1a40);s.color[0] = constant(0x6d19c0);s.color[1] = constant(0x6d19c0);s.color[2] = constant(0x6d19c0);s.behavior = 163;s.touching = 0;s.phase = 0;s.counters[0] = 0;if(stage.frame==60)costume(3);
    }else if(who==2&&frame()>=60&&frame()<=198&&remainder(stage.frame,6)==0){
        const auto index=stage.frame/6u-10u;const auto angle=m.store(m.sub(m.mul(m.i(index),m.c(0x6d2198)),m.c(0x6d2140)));auto& s=pool.secondary[index];s.active = 1;pool.sound_triggers[18]=1;
        s.values[0] = angle;s.values[1] = constant(0x6d25c0);s.values[2] = s.values[0];s.values[3] = s.values[1];s.values[4] = constant(0x6b25b8);s.values[5] = constant(0x6b25b8);
        auto value=math.cosine(s.values[0]);s.position.x = m.store(m.add(m.mul(value,m.q(s.values[1])),m.c(0x6d1a60)));value=math.sine(s.values[0]);s.position.y = m.store(m.add(m.mul(value,m.q(s.values[1])),m.c(0x6d1af0)));
        s.radius = constant(0x6d1e38);s.targetRadius = constant(0x6b25f8);
        const auto one=m.i(1);const auto part=[&](unsigned base){return m.mul(m.i(index-base),m.c(0x6d1fb8));};
        if(index<=3){s.color[0] = m.store(one);s.color[1] = m.store(part(0));s.color[2] = 0;}
        else if(index<=7){s.color[0] = m.store(m.sub(one,part(4)));s.color[1] = m.store(one);s.color[2] = 0;}
        else if(index<=11){s.color[0] = 0;s.color[1] = m.store(one);s.color[2] = m.store(part(8));}
        else if(index<=15){s.color[0] = 0;s.color[1] = m.store(m.sub(one,part(12)));s.color[2] = m.store(one);}
        else if(index<=19){s.color[0] = m.store(part(16));s.color[1] = 0;s.color[2] = m.store(one);}
        else{s.color[0] = m.store(one);s.color[1] = 0;s.color[2] = m.store(m.sub(one,part(20)));}
        s.behavior = 166;s.touching = 0;s.phase = 0;if(stage.frame==60)costume(3);
    }
    auto& last=pool.secondary[who==0?1u:who==1?15u:23u];
    if((who==0||frame()>=(who==1?210:198))&&compare(m.add(m.q(last.targetRadius),m.c(0x6d1868)),m.q(last.radius))>0&&stage5_boss_secondary_contact(pool,player,m.precision)){
        ++stage.subphase;reset();if(who==0)pool.secondary[0].radius = pool.secondary[0].targetRadius;else for(unsigned i=0;i<(who==1?16u:24u);++i){auto& s=pool.secondary[i];s.phase = 1;s.radius = s.targetRadius;}
    }
}
}}
