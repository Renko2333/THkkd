#pragma once
#include "simulation/math/Trigonometry.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/math/CrtSse2Trig.hpp"
#include "simulation/math/Angles.hpp"
#include "simulation/stages/extra/ExBossMiddleTimelineEngine.hpp"
namespace kaikeidou { namespace ex_boss_middle_timeline_detail {
inline void Engine::phase12(){
    if(stage.frame==40){target();actions.beginAttack(60,stage.bossHpMultiplier*12000u);integer(0)=random.integer_bits(1,precision,true)*2u-1u;const auto a=random.real_number(crt_sse2::bits(6283.0),precision);real(0)=m.store(m.mul(a,m.constant(0.001)));effect_at(10,{{255,0,255}},m.store(m.integer(integer(0)*90u+192u)),crt_sse2::bits(20.0));costume(3);}
    if(frame()<80)return;
    if(signedRemainder(stage.frame,150)==80){
        const auto parent=static_cast<std::uint32_t>(allocate_projectile(pool,{26,1,{{255,0,255}},2,255,0,41}));if(parent!=0xffffffffu){auto& b=bullet(parent);
            b.position.x = m.store(m.integer(integer(0)*90u+192u));b.position.y = crt_sse2::bits(-150.0);b.behavior = 121;b.angle = m.store(m.add(m.mul(m.integer(integer(0)),m.load(real(0))),m.constant(0.1963495408493625)));b.velocity.y = crt_sse2::bits(1.2);b.counters[0] = integer(0);b.values[9] = crt_sse2::bits(598.0);b.clearProtected = 1;
        }
        for(unsigned i=0;i<8;++i)for(unsigned j=0;j<3;++j){
            const auto slot=allocate_projectile(pool,{1,2,{{255,0,255}},0,255,0,41});if(slot==-1)continue;auto& b=bullet(static_cast<std::uint32_t>(slot));b.counters[0] = parent;b.counters[1] = i;b.values[0] = m.store(m.add(m.mul(m.integer(b.counters[1]),m.constant(angle::quarterPi)),m.constant(angle::halfPi)));b.values[1] = m.store(m.add(m.mul(m.integer(j),m.constant(20.0)),m.constant(90.0)));b.angle = m.store(m.add(m.load(bullet(b.counters[0]).angle),m.load(b.values[0])));
            const auto& px=bullet(b.counters[0]);auto value=trig::cosine(b.angle);b.position.x = m.store(m.add(m.mul(value,m.load(b.values[1])),m.load(px.position.x)));
            const auto& py=bullet(b.counters[0]);value=trig::sine(b.angle);b.position.y = m.store(m.add(m.mul(value,m.load(b.values[1])),m.load(py.position.y)));b.behavior = 118;b.clearProtected = 1;
        }
        integer(0)=0u-integer(0);
    }
    real(0)=m.store(m.add(m.load(real(0)),m.constant(0.021)));if(signedRemainder(stage.frame,300)==79)move_target(70.0,100.0);
}
}}
