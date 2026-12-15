#pragma once
#include "core/stages/ExBossEarlyTimelineEngine.hpp"
namespace kaikeidou { namespace ex_boss_early_timeline_detail {
inline void Engine::phase7(){
    if(stage.frame==40){target();services.configure_phase(0,40,extra.boss_hp_multiplier*16000u,0xfffffff6u);integer(0)=random.integer_bits(1,precision,true)*2u-1u;real(0)=m.store(m.mul(random.real_number(constant(0x6d1c60),precision),m.c(0x6d1950)));const auto x=m.store(m.i(integer(0)==1?20u:364u));effect_at(10,{{255,255,0}},x,constant(0x6d1a40));costume(3);}
    if(frame()<80)return;
    const std::array<std::uint32_t,3> yellow{{255,255,0}};
    const auto anchor=[&](std::uint32_t y){
        const auto slot=static_cast<std::uint32_t>(allocate_projectile(pool,{18,1,yellow,2,255,0,41}));if(slot==0xffffffffu)return slot;
        auto& b=bullet(slot);b.position.x = m.store(m.i(integer(0)==1?20u:364u));b.position.y = constant(y);b.behavior = 120;b.angle = real(0);b.velocity.y = constant(0x6d1ad0);b.values[9] = constant(0x6d2f38);b.clearProtected = 1;return slot;
    };
    if(remainder(stage.frame,100)==80){
        if(stage.frame==80){const auto parent=anchor(0x6d1bf8);for(unsigned i=0;i<8;++i){const auto slot=orbit_child(parent,i,yellow,7,false,0);if(i==0)integer(1)=slot;else if(i==4)integer(2)=slot;}integer(0)=0u-integer(0);}
        const auto parent=anchor(0x6d2f30);integer(3)=integer(1);integer(4)=integer(2);
        for(unsigned i=0;i<8;++i){
            const auto slot=orbit_child(parent,i,yellow,7,false,0);
            if(i==0){for(unsigned j=1;j<9;++j)link(integer(3),slot,j,0x6d2658,yellow,0);integer(1)=slot;}
            else if(i==4){for(unsigned j=1;j<9;++j)link(integer(4),slot,j,0x6d2658,yellow,0);integer(2)=slot;}
        }
        integer(0)=0u-integer(0);
    }
    real(0)=m.store(m.add(m.q(real(0)),m.c(0x6d2fb0)));
    if(remainder(stage.frame,300)==79)move_target();
}
}}
