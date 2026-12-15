#pragma once
#include "core/math/CrtSse2Trig.hpp"
#include "core/stages/ExBossLateTimelineEngine.hpp"
namespace kaikeidou { namespace ex_boss_late_timeline_detail {
inline void Engine::phase17_marisa(){
    if(stage.frame==200){ex_boss_late_timeline_name(context.spell_name,0x6c5f04);services.configure_phase(1,62,0,147);enemy().behavior = 0;}
    else if(stage.frame==300){effect_at(13,{{0,0,0}},player.position.x,player.position.y);integer(0)=1;real(4)=crt_sse2::bits(300.0);}
    if(frame()<340)return;
    if(remainder(stage.frame,340)<=27){
        if(remainder(stage.frame,340)==0){real(0)=player.position.x;real(1)=player.position.y;const auto dx=m.store(m.sub(m.c(192.0),m.q(player.position.x))),dy=m.store(m.sub(m.c(224.0),m.q(player.position.y)));real(2)=m.store(math.atan2(dy,dx));real(3)=0;integer(0)=0u-integer(0);real(4)=m.store(m.sub(m.q(real(4)),m.c(20.0)));}
        std::uint32_t last=0;for(unsigned i=0;i<4;++i){const auto radius=m.store(m.i(i*30u+160u));const auto slot=allocate_projectile(pool,{14,2,{{0,0,0}},0,255,0,41});last=static_cast<std::uint32_t>(slot);if(slot!=-1){auto& b=bullet(static_cast<std::uint32_t>(slot));b.behavior = 179;b.values[0] = 0;
                auto value=math.cosine(real(2));b.position.x = m.store(m.add(m.mul(value,m.q(radius)),m.q(real(0))));value=math.sine(real(2));b.position.y = m.store(m.add(m.mul(value,m.q(radius)),m.q(real(1))));
                const auto dx=m.store(m.sub(m.q(real(0)),m.q(b.position.x))),dy=m.store(m.sub(m.q(real(1)),m.q(b.position.y)));value=math.atan2(dy,dx);b.angle = m.store(m.add(value,m.mul(m.sub(m.c(0.3),m.mul(m.i(i),m.c(0.1))),m.i(integer(0)))));
                value=math.cosine(b.angle);b.velocity.x = m.store(m.mul(value,m.c(0.7)));value=math.sine(b.angle);b.velocity.y = m.store(m.mul(value,m.c(0.7)));b.age = static_cast<std::uint32_t>(remainder(stage.frame,340)-28);
            }
            integer(0)=0u-integer(0);
        }
        for(unsigned i=0;i<3;++i){const auto slot=allocate_projectile(pool,{31,1,{{0,0,0}},0,255,1,41});if(slot==-1)continue;auto& b=bullet(static_cast<std::uint32_t>(slot));b.behavior = 180;b.values[0] = 0;
            const auto positive=random.integer_bits(1,precision,true)!=0;auto value=random.real_number(crt_sse2::bits(100.0),precision);value=m.add(m.mul(value,m.c(0.0001)),m.c(0.003));if(!positive)value.negative=!value.negative;b.values[1] = m.store(value);
            value=math.cosine(real(2));b.position.x = m.store(m.add(m.mul(value,m.add(m.i(i*60u),m.q(real(4)))),m.q(real(0))));value=math.sine(real(2));b.position.y = m.store(m.add(m.mul(value,m.add(m.i(i*60u),m.q(real(4)))),m.q(real(1))));
            value=math.cosine(bullet(last).angle);value.negative=!value.negative;b.velocity.x = m.store(m.mul(value,m.c(0.2)));value=math.sine(bullet(last).angle);value.negative=!value.negative;b.velocity.y = m.store(m.mul(value,m.c(0.2)));
            value=random.real_number(crt_sse2::bits(6283.0),precision);b.angle = m.store(m.mul(value,m.c(0.001)));b.age = static_cast<std::uint32_t>(remainder(stage.frame,340)-28);b.contactDisabled = 1;b.clearProtected = 1;
        }
        real(2)=m.store(m.add(m.q(real(2)),m.c(0.2243994752564143)));
    }else if(remainder(stage.frame,340)==300)effect_at(13,{{0,0,0}},player.position.x,player.position.y);
}
}}
