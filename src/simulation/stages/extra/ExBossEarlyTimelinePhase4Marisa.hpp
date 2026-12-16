#pragma once
#include "simulation/math/Trigonometry.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/math/CrtSse2Trig.hpp"
#include "simulation/stages/extra/ExBossEarlyTimelineEngine.hpp"
namespace kaikeidou { namespace ex_boss_early_timeline_detail {
inline void Engine::phase4_marisa(){
    if(stage.frame==1)target(80.0,30.0);
    else if(stage.frame==150){actions.beginAttack(60,stage.bossHpMultiplier*17000u,spells::Projection);}
    else if(stage.frame==250){const auto y=player.position.y,x=player.position.x;effect_at(13,{{0,0,255}},x,y);real(0)=crt_sse2::bits(-2.0943951023932);costume(3);}
    if(frame()<290)return;
    if(signedRemainder(stage.frame,2)==0){
        const auto slot=allocate_projectile(pool,{12,1,{{0,0,255}},0,255,1,41});
        if(slot!=-1){auto& b=bullet(static_cast<std::uint32_t>(slot));b.behavior = 135;
            auto value=trig::cosine(real(0));b.velocity.x = m.store(m.mul(value,m.constant(5.0)));value=trig::sine(real(0));b.velocity.y = m.store(m.mul(value,m.constant(5.0)));
            b.position.x = m.store(m.add(m.mul(m.load(b.velocity.x),m.constant(16.0)),m.load(player.position.x)));b.position.y = m.store(m.add(m.mul(m.load(b.velocity.y),m.constant(16.0)),m.load(player.position.y)));
            const auto dx=m.store(m.sub(m.load(b.position.x),m.load(player.position.x)));const auto dy=m.store(m.sub(m.load(b.position.y),m.load(player.position.y)));b.angle = m.store(trig::atan2(dy,dx));
            value=m.load(b.velocity.x);value.negative=!value.negative;b.values[0] = m.store(m.mul(value,m.constant(4.0)));value=m.load(b.velocity.y);value.negative=!value.negative;b.values[1] = m.store(m.mul(value,m.constant(4.0)));
            b.counters[0] = 30;b.counters[1] = 0;b.counters[2] = signedRemainder(stage.frame,8)==0?1u:0u;
        }
        real(0)=m.store(m.add(m.load(real(0)),m.constant(0.09)));
    }
    if(signedRemainder(stage.frame,200)==80){auto value=random.real_number(crt_sse2::bits(280.0),precision);put(enemy().parameters.values[0],m.add(value,m.constant(52.0)));value=random.real_number(crt_sse2::bits(300.0),precision);put(enemy().parameters.values[1],m.add(m.mul(value,m.constant(0.1)),m.constant(80.0)));}
}
}}
