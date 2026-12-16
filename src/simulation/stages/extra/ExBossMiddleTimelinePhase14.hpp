#pragma once
#include "simulation/effects/Sound.hpp"
#include "simulation/math/Trigonometry.hpp"
#include "simulation/math/PreciseMath.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/math/CrtSse2Trig.hpp"
#include "simulation/math/Angles.hpp"
#include "simulation/stages/extra/ExBossMiddleTimelineEngine.hpp"
namespace kaikeidou { namespace ex_boss_middle_timeline_detail {
inline void Engine::phase14(){
    if(player.bombTicks){protection.immunity=1;allocation.showMarker=0;}else{protection.immunity=0;allocation.showMarker=1;}
    if(character==0)phase14_reimu();else if(character==1)phase14_marisa();else phase14_sanae();
}
inline void Engine::phase14_reimu(){
    if(stage.frame==1){actions.beginAttack(70,20000,spells::CosmicDance);real(0)=m.store(m.mul(random.real_number(crt_sse2::bits(6283.0),precision),m.constant(0.001)));}
    else if(stage.frame==120){
        const auto initialize=[&](unsigned i,bool outer){auto& s=pool.secondary[i];s.active = 1;s.values[0] = m.store(m.mul(m.integer(i),m.constant(1.2566370614359201)));s.values[1] = crt_sse2::bits(outer?145.0:280.0);s.values[2] = crt_sse2::bits(outer?-0.0048:0.0062);s.values[3] = 0;
            auto value=trig::cosine(s.values[0]);s.position.x = m.store(m.add(m.mul(value,m.load(s.values[1])),m.constant(192.0)));value=trig::sine(s.values[0]);s.position.y = m.store(m.add(m.mul(value,m.load(s.values[1])),m.constant(90.0)));
            s.radius = 0;s.targetRadius = crt_sse2::bits(80.0);s.color[0] = crt_sse2::bits(0.9);s.color[1] = crt_sse2::bits(0.2);s.color[2] = crt_sse2::bits(0.7);s.behavior = 158;s.touching = 0;s.phase = 0;
        };
        for(unsigned i=0;i<=4;++i)if(i!=1)initialize(i,false);for(unsigned i=10;i<=14;++i)initialize(i,true);pool.sounds.raise(SoundCue::Bubble);costume(3);
    }else if(stage.frame==240){effect(12,{{240,0,200}});costume(3);}
    else if(stage.frame==280){for(unsigned i=0;i<5;++i){auto& a=pool.secondary[i];a.phase = 1;a.radius = a.targetRadius;auto& b=pool.secondary[i+10u];b.phase = 1;b.radius = b.targetRadius;}}
    else if(stage.frame==540){effect(12,{{200,0,240}});costume(3);}
    if(frame()>=580&&signedRemainder(stage.frame,20)==0){
        for(unsigned i=0;i<12;++i){const auto slot=allocate_projectile(pool,{0,0,{{200,0,240}},0,255,1,41});if(slot==-1)continue;auto& b=bullet(static_cast<std::uint32_t>(slot));b.values[0] = m.store(m.add(m.mul(m.integer(i),m.constant(0.5235987755983)),m.load(real(0))));b.values[1] = crt_sse2::bits(40.0);
            auto value=trig::cosine(b.values[0]);b.position.x = m.store(m.add(m.mul(value,m.load(b.values[1])),q(enemy().position.x)));value=trig::sine(b.values[0]);b.position.y = m.store(m.add(m.mul(value,m.load(b.values[1])),q(enemy().position.y)));b.behavior = 159;
        }
        const auto value=random.real_number(crt_sse2::bits(180.0),precision);real(0)=m.store(m.sub(m.load(real(0)),m.add(m.mul(value,m.constant(0.001)),m.constant(0.11))));
    }
}
inline void Engine::phase14_marisa(){
    if(stage.frame==1){actions.beginAttack(70,6000,spells::DanseMacabre);protection.graceSeconds=9;integer(1)=0;real(0)=crt_sse2::bits(20.4203522483337);integer(2)=0;real(1)=0;integer(3)=0;}
    else if(stage.frame==120){effect_at(12,{{255,255,255}},crt_sse2::bits(192.0),crt_sse2::bits(224.0));costume(3);}
    else if(stage.frame==500){effect_at(12,{{0,0,255}},crt_sse2::bits(192.0),crt_sse2::bits(224.0));costume(3);}
    if(frame()>=160&&signedRemainder(stage.frame,20)==0){for(unsigned i=0;i<16;++i)if(static_cast<std::int64_t>(i)==signedRemainder(integer(0),16)){auto& s=pool.secondary[i];s.counters[0] = 100;s.color[0] = 0x3ff0000000000000ull;s.color[1] = 0x3ff0000000000000ull;s.color[2] = 0x3ff0000000000000ull;pool.sounds.raise(SoundCue::Bubble);}++integer(0);}
    if(frame()<540||signedRemainder(stage.frame,10)!=0)return;
    if(integer(3))--integer(3);++integer(2);
    if(signedRemainder(integer(2),8)<=5&&integer(3)==0){const auto slot=allocate_projectile(pool,{2,1,{{0,0,255}},2,255,1,41});if(slot!=-1){auto& b=bullet(static_cast<std::uint32_t>(slot));auto value=trig::cosine(real(0));b.velocity.x = m.store(m.mul(value,m.constant(3.2)));value=trig::sine(real(0));b.velocity.y = m.store(m.mul(value,m.constant(3.2)));b.position.x = enemy().position.x;b.position.y = enemy().position.y;b.behavior = 164;}}
    if(integer(1)==0){real(0)=m.store(m.sub(m.load(real(0)),m.constant(0.22)));if(compare(m.constant(angle::halfPi),m.load(real(0)))>0){integer(1)=1;integer(3)=6;}}
    else{real(0)=m.store(m.add(m.load(real(0)),m.constant(0.22)));if(compare(m.constant(20.4203522483337),m.load(real(0)))<0){integer(1)=0;integer(3)=6;}}
    if(signedRemainder(stage.frame,20)==0)for(unsigned i=0;i<3;++i){const auto slot=allocate_projectile(pool,{3,2,{{255,127,255}},0,255,1,41});if(slot==-1)continue;auto& b=bullet(static_cast<std::uint32_t>(slot));
        const auto dx=m.store(m.sub(m.load(player.position.x),q(enemy().position.x))),dy=m.store(m.sub(m.load(player.position.y),q(enemy().position.y)));auto value=trig::atan2(dy,dx);b.values[0] = m.store(m.add(m.add(value,m.constant(0.65)),m.mul(m.integer(i),m.constant(0.15))));b.values[1] = crt_sse2::bits(40.0);
        value=trig::cosine(b.values[0]);b.position.x = m.store(m.add(m.mul(value,m.load(b.values[1])),q(enemy().position.x)));value=trig::sine(b.values[0]);b.position.y = m.store(m.add(m.mul(value,m.load(b.values[1])),q(enemy().position.y)));b.behavior = 165;
    }
}
inline void Engine::phase14_sanae(){
    if(stage.frame==1){actions.beginAttack(77,20000,spells::RebirthDance);}if(frame()<120)return;
    auto step=signedRemainder(stage.frame,1800)-120;if(step<0)step+=1800;
    const auto radial=[&](unsigned first,unsigned last,double radius){pool.sounds.raise(SoundCue::Bubble);for(unsigned i=0;i<6;++i){for(unsigned j=first;j<=last;++j)pool.secondary[i*4u+j].values[3] = crt_sse2::bits(radius);for(unsigned j=first;j<=last;++j)pool.secondary[i*4u+j].values[5] = crt_sse2::bits(100.0);}};
    const auto turn_one=[&](unsigned j,bool subtract,double angle,double rate){pool.sounds.raise(SoundCue::Bubble);for(unsigned i=0;i<6;++i){auto& s=pool.secondary[i*4u+j];s.values[2] = m.store(subtract?m.sub(m.load(s.values[2]),m.constant(angle)):m.add(m.load(s.values[2]),m.constant(angle)));s.values[4] = crt_sse2::bits(rate);}};
    const auto turn_pair=[&](unsigned j,bool subtract,double angle){pool.sounds.raise(SoundCue::Bubble);for(unsigned i=0;i<6;++i){for(unsigned k=0;k<2;++k){auto& s=pool.secondary[i*4u+j+k*2u];s.values[2] = m.store(subtract?m.sub(m.load(s.values[2]),m.constant(angle)):m.add(m.load(s.values[2]),m.constant(angle)));}pool.secondary[i*4u+j].values[4] = crt_sse2::bits(540.0);pool.secondary[i*4u+j+2u].values[4] = crt_sse2::bits(540.0);}};
    const auto emit=[&](unsigned i,double speed){auto& s=pool.secondary[i];const auto angle=s.values[0],y=enemy().position.y,x=enemy().position.x;
        const auto blue=colorInteger(m.mul(m.load(s.color[2]),m.constant(254.0)));const auto green=colorInteger(m.mul(m.load(s.color[1]),m.constant(254.0)));const auto red=colorInteger(m.mul(m.load(s.color[0]),m.constant(254.0)));
        emit_projectiles(pool,{{10,0,{{red,green,blue}},0,255,1,41},x,y,1,0,crt_sse2::bits(speed),angle,1,0},player,stage,random,precision);
    };
    if(step==0||step==900){effect_at(12,{{255,255,255}},crt_sse2::bits(192.0),crt_sse2::bits(224.0));costume(3);}
    else if(step==40||step==940){radial(step==40?1u:0u,step==40?3u:2u,127.0);for(unsigned i=0;i<24;++i){if((i&1u)==(step==40?0u:1u))emit(i,0.24);emit(i,0.46);emit(i,0.68);}}
    else if(step==120)radial(2,2,190.0);
    else if(step==180)turn_one(0,true,3.6651914291881003,590.0);
    else if(step==220)turn_pair(1,false,2.0943951023932);
    else if(step==260)turn_one(2,true,angle::halfPi,480.0);
    else if(step==550||step==1450){for(unsigned i=0;i<24;++i)emit(i,0.29);}
    else if(step==650)radial(2,2,127.0);
    else if(step==720||step==1620){radial(step==720?1u:0u,step==720?3u:2u,65.0);for(unsigned i=0;i<24;++i)emit(i,0.38);}
    else if(step==1020)radial(1,1,190.0);
    else if(step==1080)turn_one(3,false,4.1887902047864,590.0);
    else if(step==1120)turn_pair(0,true,2.6179938779915);
    else if(step==1160)turn_one(1,false,1.0471975511966,480.0);
    else if(step==1550)radial(1,1,127.0);
}
}}
