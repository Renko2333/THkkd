#pragma once
#include "simulation/math/Trigonometry.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/math/CrtSse2Trig.hpp"
#include "simulation/math/Angles.hpp"
#include "simulation/stages/extra/ExBossLateTimelineEngine.hpp"
namespace kaikeidou { namespace ex_boss_late_timeline_detail {
inline void Engine::phase20_sanae(){
    if(stage.frame==200){actions.beginAttack(90,stage.bossHpMultiplier*35000u,spells::Present);enemy().behavior = 0;integer(0)=0;integer(1)=90000;}if(frame()<300)return;
    const auto tier=signedWord(enemy().hp)>21000?0u:signedWord(enemy().hp)>14000?1u:2u;
    if(tier==1&&signedWord(integer(1))>21000){integer(0)=0;clear_projectiles(pool,100);}else if(tier==2&&signedWord(integer(1))>14000){integer(0)=0;clear_projectiles(pool,100);}
    const auto flash=[&](bool burst){effect(burst?14u:12u,{{0,255,0}});effect_at(burst?14u:13u,{{0,255,0}},player.position.x,player.position.y);};
    const auto emit=[&](unsigned count,double spacing,std::uint64_t speed,std::uint64_t angle,bool absolute=false){emit_projectiles(pool,{{16,0,{{0,255,0}},0,255,1,41},enemy().position.x,enemy().position.y,count,crt_sse2::bits(spacing),speed,angle,absolute?1u:0u,0},player,stage,random,precision);};
    const auto pair=[&](std::uint64_t speed0,std::uint64_t speed1){emit(16,0.392699081698725,speed0,0);emit(16,0.392699081698725,speed1,crt_sse2::bits(0.1963495408493625));};
    const auto lattice=[&](unsigned variant){const auto selected=random.integer_bits(variant==4?2u:5u,precision,true);
        constexpr std::array<double,6> angles{{2.6179938779915,-2.6179938779915,3.6651914291881003,-3.6651914291881003,angle::pi,-angle::pi}};
        for(unsigned i=0;i<32;++i){const auto which=variant==4?(i%4u<=1?4u:5u):variant;const bool red=(which&1u)!=0;const auto slot=allocate_projectile(pool,{1,0,red?std::array<std::uint32_t,3>{{255,0,0}}:std::array<std::uint32_t,3>{{0,0,255}},2,255,0,41});if(slot==-1)continue;auto& b=bullet(static_cast<std::uint32_t>(slot));
            b.values[0] = 0;b.values[1] = crt_sse2::bits(angles[which]);b.values[2] = 0;b.values[3] = m.store(m.integer(i*12u+((which==1||which==3)?22u:16u)));b.values[4] = crt_sse2::bits(which<2?30.0:which<4?60.0:40.0);b.counters[0] = i%(variant==4?3u:6u)==selected?1u:0u;
            auto value=trig::cosine(b.values[0]);b.position.x = m.store(m.add(m.mul(value,m.load(b.values[2])),m.constant(192.0)));value=trig::sine(b.values[0]);b.position.y = m.store(m.add(m.mul(value,m.load(b.values[2])),m.constant(140.0)));b.behavior = 187;b.clearProtected = 1;
        }
    };
    const auto step=signedRemainder(integer(0),tier==0?300u:tier==1?440u:370u);
    if(step==0)flash(false);else if(step==40)flash(true);
    else if(tier==0){if(step==60)lattice(0);else if(step==120)lattice(1);else if(step==180)pair(crt_sse2::bits(2.0),0x3ff0000000000000ull);else if(step==230)pair(crt_sse2::bits(1.75),crt_sse2::bits(0.75));else if(step==280)pair(crt_sse2::bits(1.5),crt_sse2::bits(0.5));}
    else if(tier==1){if(step==60)lattice(2);else if(step==280)lattice(3);else if(step==100||step==320)pair(crt_sse2::bits(2.0),0x3ff0000000000000ull);else if(step==160||step==380)pair(crt_sse2::bits(1.5),crt_sse2::bits(0.5));}
    else if(step==60)lattice(4);
    if(tier==2){
        if(signedRemainder(integer(0),80)==0){emit(5,1.2566370614359201,crt_sse2::bits(1.5),0);emit(5,1.2566370614359201,crt_sse2::bits(0.7),crt_sse2::bits(angle::pi));
            for(unsigned i=1;i<=2;++i){emit(5,1.2566370614359201,crt_sse2::bits(1.5),m.store(m.mul(m.integer(i),m.constant(0.04))));emit(5,1.2566370614359201,crt_sse2::bits(1.5),m.store(m.mul(m.integer(i),m.constant(-0.04))));emit(5,1.2566370614359201,crt_sse2::bits(0.7),m.store(m.add(m.mul(m.integer(i),m.constant(0.04)),m.constant(angle::pi))));emit(5,1.2566370614359201,crt_sse2::bits(0.7),m.store(m.add(m.mul(m.integer(i),m.constant(-0.04)),m.constant(angle::pi))));}
        }
        if(signedRemainder(integer(0),160)==0)emit(19,0.33069396353576846,crt_sse2::bits(2.0),crt_sse2::bits(angle::halfPi),true);
    }
    ++integer(0);integer(1)=enemy().hp;
}
}}
