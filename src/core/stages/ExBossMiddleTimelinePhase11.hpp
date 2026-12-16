#pragma once
#include "simulation/effects/Sound.hpp"
#include "simulation/math/Integer.hpp"
#include "core/math/CrtSse2Trig.hpp"
#include "simulation/math/Angles.hpp"
#include "core/stages/ExBossMiddleTimelineEngine.hpp"
namespace kaikeidou { namespace ex_boss_middle_timeline_detail {
inline void Engine::phase11(){
    if(player.bombTicks){protection.immunity=1;allocation.showMarker=0;}else{protection.immunity=0;allocation.showMarker=1;}
    if(character==0)phase11_reimu();else if(character==1)phase11_marisa();else phase11_sanae();
}
inline void Engine::phase11_reimu(){
    if(stage.frame==1)target(120.0,30.0);
    else if(stage.frame==80){effect(12,{{0,0,255}});costume(3);}
    else if(stage.frame==110){effect(12,{{0,255,0}});integer(3)=random.integer_bits(1,precision,true);real(0)=crt_sse2::bits(-angle::halfPi);}
    else if(stage.frame==150){actions.beginAttack(90,stage.bossHpMultiplier*24000u,spells::ParallelMaze);enemy().parameters.values[0] = crt_sse2::bits(-230.0);enemy().parameters.values[1] = 0;enemy().parameters.values[2] = crt_sse2::bits(60.0);enemy().parameters.values[3] = crt_sse2::bits(30.0);}
    else if(frame()>=280){
        if(stage.frame==900){enemy().parameters.values[0] = crt_sse2::bits(212.0);enemy().parameters.values[1] = crt_sse2::bits(90.0);enemy().parameters.values[2] = crt_sse2::bits(100.0);enemy().parameters.values[3] = crt_sse2::bits(30.0);}
        else if(stage.frame==1160){effect(12,{{255,0,0}});enemy().parameters.values[0] = crt_sse2::bits(192.0);costume(3);}
        else if(frame()>=1200&&signedRemainder(stage.frame,6)==0){
            ex_boss_middle_timeline_emit(pool,{{12,2,{{255,0,0}},0,255,1,41},enemy().position.x,m.store(m.sub(q(enemy().position.y),m.constant(50.0))),2,crt_sse2::bits(angle::pi),crt_sse2::bits(1.5),real(0),1,0},player,stage,random,precision);
            auto negative=m.load(real(0));negative.negative=!negative.negative;
            ex_boss_middle_timeline_emit(pool,{{12,2,{{255,0,0}},0,255,1,41},enemy().position.x,m.store(m.sub(q(enemy().position.y),m.constant(50.0))),2,crt_sse2::bits(angle::pi),crt_sse2::bits(1.7),m.store(m.mul(negative,m.constant(1.3))),1,0},player,stage,random,precision);
            real(0)=m.store(m.add(m.load(real(0)),m.constant(0.18)));
        }
        const auto residue=signedRemainder(stage.frame,240);
        if(residue==40||residue==160){
            const bool reverse=residue==160;auto value=random.real_number(crt_sse2::bits(800.0),precision);const auto shift=m.store(m.mul(value,m.constant(0.01)));
            value=random.real_number(crt_sse2::bits(400.0),precision);const auto speed=m.store(m.add(m.mul(value,m.constant(0.001)),m.constant(1.2)));const auto top=random.integer_bits(24,precision,true),bottom=random.integer_bits(24,precision,true);
            const auto spawn=[&](unsigned i,std::uint64_t y){const auto slot=allocate_projectile(pool,{21,1,reverse?std::array<std::uint32_t,3>{{0,255,0}}:std::array<std::uint32_t,3>{{0,0,255}},0,255,1,41});if(slot==-1)return;auto& b=bullet(static_cast<std::uint32_t>(slot));
                b.position.x = m.store(reverse?m.sub(m.add(m.constant(384.0),m.load(shift)),m.integer(i*16u)):m.add(m.sub(m.integer(0),m.load(shift)),m.integer(i*16u)));b.position.y = y;b.velocity.x = reverse?(speed^0x8000000000000000ull):speed;b.velocity.y = crt_sse2::bits(0.4);b.behavior = reverse?153u:152u;b.clearProtected = 1;b.counters[0] = reverse?1u:0u;
            };
            for(unsigned i=0;i<=24;++i){spawn(i,crt_sse2::bits(-8.0));if(i==top)for(unsigned j=1;j<=2;++j)spawn(i,m.store(m.integer(j*16u-8u)));if(i==bottom)for(unsigned j=1;j<=2;++j)spawn(i,m.store(m.integer(0xfffffff8u-j*16u)));}
        }
        if(signedRemainder(stage.frame,100)==0){integer(3)=1u-integer(3);pool.sounds.raise(SoundCue::Switch);}
    }
}
}}
