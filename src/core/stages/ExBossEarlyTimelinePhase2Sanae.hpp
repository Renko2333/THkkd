#pragma once
#include "simulation/Color.hpp"
#include "simulation/math/Trigonometry.hpp"
#include "simulation/math/PreciseMath.hpp"
#include "simulation/math/Integer.hpp"
#include "core/math/CrtSse2Trig.hpp"
#include "core/stages/ExBossEarlyTimelineEngine.hpp"
namespace kaikeidou { namespace ex_boss_early_timeline_detail {
inline void Engine::phase2_sanae(){
    if(stage.frame==1)target(224.0);
    else if(stage.frame==150){actions.beginAttack(70,stage.bossHpMultiplier*7000u,spells::ForbiddenPresent);}
    else if(stage.frame==250){const auto color=packedColor(255,255,255);allocate_effect(effects,pool.sound_triggers,{10,color,crt_sse2::bits(192.0),crt_sse2::bits(224.0)});integer(0)=60;real(2)=crt_sse2::bits(192.0);real(3)=crt_sse2::bits(224.0);real(0)=real(2);real(1)=real(3);costume(3);}
    if(frame()<290)return;
    if(stage.frame==290)effect(14,{{255,255,255}});
    easeInPlace(real(2),player.position.x,crt_sse2::bits(20.0),m.precision);easeInPlace(real(3),player.position.y,crt_sse2::bits(20.0),m.precision);
    easeInPlace(real(0),real(2),crt_sse2::bits(40.0),m.precision);easeInPlace(real(1),real(3),crt_sse2::bits(40.0),m.precision);
    const auto emit=[&](bool reflected){
        const auto angle=m.store(m.mul(random.real_number(crt_sse2::bits(6283.0),precision),m.constant(0.001)));
        const auto direction=m.store(m.mul(random.real_number(crt_sse2::bits(6283.0),precision),m.constant(0.001)));
        const auto radius=m.store(m.mul(random.real_number(crt_sse2::bits(600.0),precision),m.constant(0.1)));
        const auto color=random.integer_bits(97,precision,true);integer(1)=random.integer_bits(80,precision,true)+120u;
        std::uint64_t x,y;
        if(reflected){const auto base=m.store(m.add(m.sub(m.constant(224.0),m.load(real(1))),m.constant(224.0)));const auto value=trig::sine(angle);y=m.store(m.add(m.mul(value,m.load(radius)),m.load(base)));}
        else{const auto value=trig::sine(angle);y=m.store(m.add(m.mul(value,m.load(radius)),m.load(real(1))));}
        if(reflected){const auto base=m.store(m.add(m.sub(m.constant(192.0),m.load(real(0))),m.constant(192.0)));const auto value=trig::cosine(angle);x=m.store(m.add(m.mul(value,m.load(radius)),m.load(base)));}
        else{const auto value=trig::cosine(angle);x=m.store(m.add(m.mul(value,m.load(radius)),m.load(real(0))));}
        ex_boss_early_timeline_emit(pool,{{0,0,{{color+(reflected?97u:157u),color+97u,color+(reflected?157u:97u)}},0,255,1,41},x,y,1,0,crt_sse2::bits(2.0),direction,1,2},player,stage,random,precision);
    };
    if(signedRemainder(stage.frame,4)==0)emit(false);else if(signedRemainder(stage.frame,4)==2)emit(true);
    if(signedRemainder(stage.frame,300)==269)move_target(100.0);
}
}}
