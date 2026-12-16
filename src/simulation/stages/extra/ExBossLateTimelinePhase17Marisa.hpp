#pragma once
#include "simulation/math/Trigonometry.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/math/CrtSse2Trig.hpp"
#include "simulation/stages/extra/ExBossLateTimelineEngine.hpp"
namespace kaikeidou { namespace ex_boss_late_timeline_detail {
inline void Engine::phase17_marisa(){
    if(stage.frame==200){actions.beginAttack(62,0,spells::Black);enemy().behavior = 0;}
    else if(stage.frame==300){effect_at(13,{{0,0,0}},player.position.x,player.position.y);integer(0)=1;real(4)=crt_sse2::bits(300.0);}
    if(frame()<340)return;
    if(signedRemainder(stage.frame,340)<=27){
        if(signedRemainder(stage.frame,340)==0){real(0)=player.position.x;real(1)=player.position.y;const auto dx=m.store(m.sub(m.constant(192.0),m.load(player.position.x))),dy=m.store(m.sub(m.constant(224.0),m.load(player.position.y)));real(2)=m.store(trig::atan2(dy,dx));real(3)=0;integer(0)=0u-integer(0);real(4)=m.store(m.sub(m.load(real(4)),m.constant(20.0)));}
        std::uint32_t last=0;for(unsigned i=0;i<4;++i){const auto radius=m.store(m.integer(i*30u+160u));const auto slot=allocate_projectile(pool,{14,2,{{0,0,0}},0,255,0,41});last=static_cast<std::uint32_t>(slot);if(slot!=-1){auto& b=bullet(static_cast<std::uint32_t>(slot));b.behavior = 179;b.values[0] = 0;
                auto value=trig::cosine(real(2));b.position.x = m.store(m.add(m.mul(value,m.load(radius)),m.load(real(0))));value=trig::sine(real(2));b.position.y = m.store(m.add(m.mul(value,m.load(radius)),m.load(real(1))));
                const auto dx=m.store(m.sub(m.load(real(0)),m.load(b.position.x))),dy=m.store(m.sub(m.load(real(1)),m.load(b.position.y)));value=trig::atan2(dy,dx);b.angle = m.store(m.add(value,m.mul(m.sub(m.constant(0.3),m.mul(m.integer(i),m.constant(0.1))),m.integer(integer(0)))));
                value=trig::cosine(b.angle);b.velocity.x = m.store(m.mul(value,m.constant(0.7)));value=trig::sine(b.angle);b.velocity.y = m.store(m.mul(value,m.constant(0.7)));b.age = static_cast<std::uint32_t>(signedRemainder(stage.frame,340)-28);
            }
            integer(0)=0u-integer(0);
        }
        for(unsigned i=0;i<3;++i){const auto slot=allocate_projectile(pool,{31,1,{{0,0,0}},0,255,1,41});if(slot==-1)continue;auto& b=bullet(static_cast<std::uint32_t>(slot));b.behavior = 180;b.values[0] = 0;
            const auto positive=random.integer_bits(1,precision,true)!=0;auto value=random.real_number(crt_sse2::bits(100.0),precision);value=m.add(m.mul(value,m.constant(0.0001)),m.constant(0.003));if(!positive)value.negative=!value.negative;b.values[1] = m.store(value);
            value=trig::cosine(real(2));b.position.x = m.store(m.add(m.mul(value,m.add(m.integer(i*60u),m.load(real(4)))),m.load(real(0))));value=trig::sine(real(2));b.position.y = m.store(m.add(m.mul(value,m.add(m.integer(i*60u),m.load(real(4)))),m.load(real(1))));
            value=trig::cosine(bullet(last).angle);value.negative=!value.negative;b.velocity.x = m.store(m.mul(value,m.constant(0.2)));value=trig::sine(bullet(last).angle);value.negative=!value.negative;b.velocity.y = m.store(m.mul(value,m.constant(0.2)));
            value=random.real_number(crt_sse2::bits(6283.0),precision);b.angle = m.store(m.mul(value,m.constant(0.001)));b.age = static_cast<std::uint32_t>(signedRemainder(stage.frame,340)-28);b.contactDisabled = 1;b.clearProtected = 1;
        }
        real(2)=m.store(m.add(m.load(real(2)),m.constant(0.2243994752564143)));
    }else if(signedRemainder(stage.frame,340)==300)effect_at(13,{{0,0,0}},player.position.x,player.position.y);
}
}}
