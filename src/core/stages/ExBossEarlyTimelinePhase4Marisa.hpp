#pragma once
#include "core/math/CrtSse2Trig.hpp"
#include "core/stages/ExBossEarlyTimelineEngine.hpp"
namespace kaikeidou { namespace ex_boss_early_timeline_detail {
inline void Engine::phase4_marisa(){
    if(stage.frame==1)target(80.0,30.0);
    else if(stage.frame==150){ex_boss_early_timeline_name(context.spell_name,0x6c5ccc);services.configure_phase(1,60,extra.boss_hp_multiplier*17000u,129);}
    else if(stage.frame==250){const auto y=player.position.y,x=player.position.x;effect_at(13,{{0,0,255}},x,y);real(0)=crt_sse2::bits(-2.0943951023932);costume(3);}
    if(frame()<290)return;
    if(remainder(stage.frame,2)==0){
        const auto slot=allocate_projectile(pool,{12,1,{{0,0,255}},0,255,1,41});
        if(slot!=-1){auto& b=bullet(static_cast<std::uint32_t>(slot));b.behavior = 135;
            auto value=math.cosine(real(0));b.velocity.x = m.store(m.mul(value,m.c(5.0)));value=math.sine(real(0));b.velocity.y = m.store(m.mul(value,m.c(5.0)));
            b.position.x = m.store(m.add(m.mul(m.q(b.velocity.x),m.c(16.0)),m.q(player.position.x)));b.position.y = m.store(m.add(m.mul(m.q(b.velocity.y),m.c(16.0)),m.q(player.position.y)));
            const auto dx=m.store(m.sub(m.q(b.position.x),m.q(player.position.x)));const auto dy=m.store(m.sub(m.q(b.position.y),m.q(player.position.y)));b.angle = m.store(math.atan2(dy,dx));
            value=m.q(b.velocity.x);value.negative=!value.negative;b.values[0] = m.store(m.mul(value,m.c(4.0)));value=m.q(b.velocity.y);value.negative=!value.negative;b.values[1] = m.store(m.mul(value,m.c(4.0)));
            b.counters[0] = 30;b.counters[1] = 0;b.counters[2] = remainder(stage.frame,8)==0?1u:0u;
        }
        real(0)=m.store(m.add(m.q(real(0)),m.c(0.09)));
    }
    if(remainder(stage.frame,200)==80){auto value=random.real_number(crt_sse2::bits(280.0),precision);put(enemy().parameters.values[0],m.add(value,m.c(52.0)));value=random.real_number(crt_sse2::bits(300.0),precision);put(enemy().parameters.values[1],m.add(m.mul(value,m.c(0.1)),m.c(80.0)));}
}
}}
