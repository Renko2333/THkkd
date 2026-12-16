#pragma once
#include "simulation/effects/Sound.hpp"
#include "simulation/math/Trigonometry.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/math/CrtSse2Trig.hpp"
#include "simulation/math/Angles.hpp"
#include "simulation/stages/extra/ExBossMiddleTimelineEngine.hpp"
namespace kaikeidou { namespace ex_boss_middle_timeline_detail {
inline void Engine::phase13(){
    random.real_number(0,precision);const auto who=character==0?0u:character==1?1u:2u;
    if(stage.frame==1){target(who==0?76.0:224.0,30.0);protection.immunity=2;}
    else if(who==0&&stage.frame==60){
        auto& s=pool.secondary[1];s.active = 1;pool.sounds.raise(SoundCue::Bubble);s.values[0] = crt_sse2::bits(1.2566370614359201);s.values[1] = crt_sse2::bits(280.0);s.values[2] = crt_sse2::bits(0.0062);s.values[3] = 0;
        auto value=trig::cosine(s.values[0]);s.position.x = m.store(m.add(m.mul(value,m.load(s.values[1])),m.constant(192.0)));value=trig::sine(s.values[0]);s.position.y = m.store(m.add(m.mul(value,m.load(s.values[1])),m.constant(90.0)));
        s.radius = crt_sse2::bits(800.0);s.targetRadius = crt_sse2::bits(80.0);s.color[0] = crt_sse2::bits(0.9);s.color[1] = crt_sse2::bits(0.2);s.color[2] = crt_sse2::bits(0.7);s.behavior = 158;s.touching = 0;s.phase = 0;costume(3);
    }else if(who==1&&frame()>=60&&frame()<=210&&signedRemainder(stage.frame,10)==0){
        const auto index=stage.frame/10u-6u;const auto angle=m.store(m.add(m.mul(m.integer(index),m.constant(0.392699081698725)),m.constant(angle::halfPi)));auto& s=pool.secondary[index];s.active = 1;pool.sounds.raise(SoundCue::Bubble);
        auto value=trig::cosine(angle);s.position.x = m.store(m.add(m.mul(value,m.constant(150.0)),m.constant(192.0)));value=trig::sine(angle);s.position.y = m.store(m.add(m.mul(value,m.constant(150.0)),m.constant(224.0)));
        s.radius = crt_sse2::bits(800.0);s.targetRadius = crt_sse2::bits(20.0);s.color[0] = crt_sse2::bits(0.5);s.color[1] = crt_sse2::bits(0.5);s.color[2] = crt_sse2::bits(0.5);s.behavior = 163;s.touching = 0;s.phase = 0;s.counters[0] = 0;if(stage.frame==60)costume(3);
    }else if(who==2&&frame()>=60&&frame()<=198&&signedRemainder(stage.frame,6)==0){
        const auto index=stage.frame/6u-10u;const auto angle=m.store(m.sub(m.mul(m.integer(index),m.constant(0.26179938779915)),m.constant(0.5235987755983)));auto& s=pool.secondary[index];s.active = 1;pool.sounds.raise(SoundCue::Bubble);
        s.values[0] = angle;s.values[1] = crt_sse2::bits(65.0);s.values[2] = s.values[0];s.values[3] = s.values[1];s.values[4] = crt_sse2::bits(100.0);s.values[5] = crt_sse2::bits(100.0);
        auto value=trig::cosine(s.values[0]);s.position.x = m.store(m.add(m.mul(value,m.load(s.values[1])),m.constant(192.0)));value=trig::sine(s.values[0]);s.position.y = m.store(m.add(m.mul(value,m.load(s.values[1])),m.constant(224.0)));
        s.radius = crt_sse2::bits(800.0);s.targetRadius = crt_sse2::bits(30.0);
        const auto one=m.integer(1);const auto part=[&](unsigned base){return m.mul(m.integer(index-base),m.constant(0.25));};
        if(index<=3){s.color[0] = m.store(one);s.color[1] = m.store(part(0));s.color[2] = 0;}
        else if(index<=7){s.color[0] = m.store(m.sub(one,part(4)));s.color[1] = m.store(one);s.color[2] = 0;}
        else if(index<=11){s.color[0] = 0;s.color[1] = m.store(one);s.color[2] = m.store(part(8));}
        else if(index<=15){s.color[0] = 0;s.color[1] = m.store(m.sub(one,part(12)));s.color[2] = m.store(one);}
        else if(index<=19){s.color[0] = m.store(part(16));s.color[1] = 0;s.color[2] = m.store(one);}
        else{s.color[0] = m.store(one);s.color[1] = 0;s.color[2] = m.store(m.sub(one,part(20)));}
        s.behavior = 166;s.touching = 0;s.phase = 0;if(stage.frame==60)costume(3);
    }
    auto& last=pool.secondary[who==0?1u:who==1?15u:23u];
    if((who==0||frame()>=(who==1?210:198))&&compare(m.add(m.load(last.targetRadius),m.constant(1.0)),m.load(last.radius))>0&&markBubbleContacts(pool,player,m.precision)){
        ++stage.subphase;reset();if(who==0)pool.secondary[0].radius = pool.secondary[0].targetRadius;else for(unsigned i=0;i<(who==1?16u:24u);++i){auto& s=pool.secondary[i];s.phase = 1;s.radius = s.targetRadius;}
    }
}
}}
