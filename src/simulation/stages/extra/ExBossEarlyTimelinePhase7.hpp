#pragma once
#include "simulation/math/Integer.hpp"
#include "simulation/math/CrtSse2Trig.hpp"
#include "simulation/stages/extra/ExBossEarlyTimelineEngine.hpp"
namespace kaikeidou { namespace ex_boss_early_timeline_detail {
inline void Engine::phase7(){
    if(stage.frame==40){target();actions.beginAttack(40,stage.bossHpMultiplier*16000u);integer(0)=random.integer_bits(1,precision,true)*2u-1u;real(0)=m.store(m.mul(random.real_number(crt_sse2::bits(6283.0),precision),m.constant(0.001)));const auto x=m.store(m.integer(integer(0)==1?20u:364u));effect_at(10,{{255,255,0}},x,crt_sse2::bits(20.0));costume(3);}
    if(frame()<80)return;
    const std::array<std::uint32_t,3> yellow{{255,255,0}};
    const auto anchor=[&](double y){
        const auto slot=static_cast<std::uint32_t>(allocate_projectile(pool,{18,1,yellow,2,255,0,41}));if(slot==0xffffffffu)return slot;
        auto& b=bullet(slot);b.position.x = m.store(m.integer(integer(0)==1?20u:364u));b.position.y = crt_sse2::bits(y);b.behavior = 120;b.angle = real(0);b.velocity.y = crt_sse2::bits(1.5);b.values[9] = crt_sse2::bits(678.0);b.clearProtected = 1;return slot;
    };
    if(signedRemainder(stage.frame,100)==80){
        if(stage.frame==80){const auto parent=anchor(-80.0);for(unsigned i=0;i<8;++i){const auto slot=orbit_child(parent,i,yellow,7,false,0);if(i==0)integer(1)=slot;else if(i==4)integer(2)=slot;}integer(0)=0u-integer(0);}
        const auto parent=anchor(-230.0);integer(3)=integer(1);integer(4)=integer(2);
        for(unsigned i=0;i<8;++i){
            const auto slot=orbit_child(parent,i,yellow,7,false,0);
            if(i==0){for(unsigned j=1;j<9;++j)link(integer(3),slot,j,9.0,yellow,0);integer(1)=slot;}
            else if(i==4){for(unsigned j=1;j<9;++j)link(integer(4),slot,j,9.0,yellow,0);integer(2)=slot;}
        }
        integer(0)=0u-integer(0);
    }
    real(0)=m.store(m.add(m.load(real(0)),m.constant(0.033)));
    if(signedRemainder(stage.frame,300)==79)move_target();
}
}}
