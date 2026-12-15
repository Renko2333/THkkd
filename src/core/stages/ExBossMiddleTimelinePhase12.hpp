#pragma once
#include "core/stages/ExBossMiddleTimelineEngine.hpp"
namespace kaikeidou { namespace ex_boss_middle_timeline_detail {
inline void Engine::phase12(){
    if(stage.frame==40){target();services.configure_phase(0,60,extra.boss_hp_multiplier*12000u,0xfffffff6u);integer(0)=random.integer_bits(1,precision,true)*2u-1u;const auto a=random.real_number(constant(0x6d1c60),precision);real(0)=m.store(m.mul(a,m.c(0x6d1950)));effect_at(10,{{255,0,255}},m.store(m.i(integer(0)*90u+192u)),constant(0x6d1a40));costume(3);}
    if(frame()<80)return;
    if(remainder(stage.frame,150)==80){
        const auto parent=static_cast<std::uint32_t>(allocate_projectile(pool,{26,1,{{255,0,255}},2,255,0,41}));if(parent!=0xffffffffu){auto& b=bullet(parent);
            b.position.x = m.store(m.i(integer(0)*90u+192u));b.position.y = constant(0x6d1d40);b.behavior = 121;b.angle = m.store(m.add(m.mul(m.i(integer(0)),m.q(real(0))),m.c(0x6d1ba0)));b.velocity.y = constant(0x6d1a00);b.counters[0] = integer(0);b.values[9] = constant(0x6d2ec8);b.clearProtected = 1;
        }
        for(unsigned i=0;i<8;++i)for(unsigned j=0;j<3;++j){
            const auto slot=allocate_projectile(pool,{1,2,{{255,0,255}},0,255,0,41});if(slot==-1)continue;auto& b=bullet(static_cast<std::uint32_t>(slot));b.counters[0] = parent;b.counters[1] = i;b.values[0] = m.store(m.add(m.mul(m.i(b.counters[1]),m.c(0x6d22d8)),m.c(0x6d1b60)));b.values[1] = m.store(m.add(m.mul(m.i(j),m.c(0x6d1a40)),m.c(0x6d1b38)));b.angle = m.store(m.add(m.q(bullet(b.counters[0]).angle),m.q(b.values[0])));
            const auto& px=bullet(b.counters[0]);auto value=math.cosine(b.angle);b.position.x = m.store(m.add(m.mul(value,m.q(b.values[1])),m.q(px.position.x)));
            const auto& py=bullet(b.counters[0]);value=math.sine(b.angle);b.position.y = m.store(m.add(m.mul(value,m.q(b.values[1])),m.q(py.position.y)));b.behavior = 118;b.clearProtected = 1;
        }
        integer(0)=0u-integer(0);
    }
    real(0)=m.store(m.add(m.q(real(0)),m.c(0x6d2500)));if(remainder(stage.frame,300)==79)move_target(0x6d1d50,0x6b25b8);
}
}}
