#pragma once
#include "simulation/Color.hpp"
#include "simulation/math/Trigonometry.hpp"
#include "simulation/math/PreciseMath.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/math/CrtSse2Trig.hpp"
#include "simulation/math/Angles.hpp"
#include "simulation/stages/extra/ExBossEarlyTimelineEngine.hpp"
namespace kaikeidou { namespace ex_boss_early_timeline_detail {
inline void Engine::phase6_marisa(){
    if(stage.frame==1){target(80.0,30.0);return;}
    if(stage.frame==150){actions.beginAttack(60,stage.bossHpMultiplier*16000u,spells::BroomStar);return;}
    if(stage.frame==210){effect(12,{{0,0,255}});integer(1)=random.integer_bits(1,precision,true)*2u-1u;real(2)=crt_sse2::bits(-angle::quarterPi);costume(3);return;}
    if(frame()<250)return;
    integer(0)=static_cast<std::uint32_t>(signedRemainder(stage.frame,250));real(0)=crt_sse2::bits(280.0);real(1)=crt_sse2::bits(190.0);real(2)=m.store(m.sub(m.load(real(2)),m.constant(0.0075)));
    auto value=trig::cosine(real(2));real(3)=m.store(m.add(m.mul(value,m.constant(180.0)),q(enemy().position.x)));value=trig::sine(real(2));real(4)=m.store(m.add(m.mul(value,m.constant(180.0)),q(enemy().position.y)));
    for(std::uint64_t theta=0;compare(m.constant(angle::twoPi),m.load(theta))>0;theta=m.store(m.add(m.load(theta),m.constant(0.0015)))){
        const auto color=packedColor(255,255,255);
        const auto y=colorInteger(m.add(ellipse(true,[&](){return theta;},[&](){return real(2);},[&](){return m.load(real(0));},[&](){return m.load(real(1));},[&](){return m.load(real(4));}),m.constant(16.0)));
        const auto x=colorInteger(m.add(ellipse(false,[&](){return theta;},[&](){return real(2);},[&](){return m.load(real(0));},[&](){return m.load(real(1));},[&](){return m.load(real(3));}),m.constant(32.0)));
        actions.output.drawPixel(x,y,color);
    }
    if(integer(0)==0){
        const auto slot=allocate_projectile(pool,{26,1,{{0,0,255}},2,255,1,41});
        if(slot!=-1){auto& b=bullet(static_cast<std::uint32_t>(slot));b.values[0] = crt_sse2::bits(angle::pi);b.values[1] = m.store(m.mul(m.integer(integer(1)),m.constant(0.06)));
            b.position.x = m.store(ellipse(false,[&](){return b.values[0];},[&](){return real(2);},[&](){return m.load(real(0));},[&](){return m.load(real(1));},[&](){return m.load(real(3));}));
            b.position.y = m.store(ellipse(true,[&](){return b.values[0];},[&](){return real(2);},[&](){return m.load(real(0));},[&](){return m.load(real(1));},[&](){return m.load(real(4));}));
            b.behavior = 142;b.clearProtected = 1;
        }
        integer(1)=0u-integer(1);
    }
}
}}
