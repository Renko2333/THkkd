#pragma once
#include "simulation/math/Integer.hpp"
#include "simulation/math/CrtSse2Trig.hpp"
#include "simulation/stages/extra/ExBossMiddleTimelineEngine.hpp"
namespace kaikeidou { namespace ex_boss_middle_timeline_detail {
inline void Engine::phase10(){
    if(stage.frame==40){target();actions.beginAttack(40,stage.bossHpMultiplier*17000u);effect(12,{{255,0,0}});integer(0)=random.integer_bits(1,precision,true)*2u-1u;costume(3);}
    if(frame()<80)return;
    if(signedRemainder(stage.frame,160)==80){
        const auto angle=m.store(m.mul(random.real_number(crt_sse2::bits(6283.0),precision),m.constant(0.001)));std::array<std::uint32_t,2> parents{};
        for(unsigned side=0;side<2;++side){parents[side]=static_cast<std::uint32_t>(allocate_projectile(pool,{18,1,{{255,0,0}},2,255,1,41}));if(parents[side]==0xffffffffu)continue;auto& b=bullet(parents[side]);
            b.position.x = enemy().position.x;b.position.y = enemy().position.y;b.behavior = 117;b.angle = angle;b.velocity.y = crt_sse2::bits(1.6);b.values[0] = crt_sse2::bits(side?364.0:20.0);b.values[1] = m.store(m.mul(m.integer(integer(0)),m.constant(0.05)));b.values[9] = crt_sse2::bits(528.0);b.clearProtected = 1;
        }
        for(unsigned i=0;i<16;++i){const auto first=orbit_child(parents[0],i,{{255,0,0}},10,false);const auto second=orbit_child(parents[1],i,{{255,0,0}},10,true);if(i>=6&&i<=10)for(unsigned j=1;j<7;++j)link(first,second,j,7.0,{{255,0,0}});}
        integer(0)=0u-integer(0);
    }
    if(signedRemainder(stage.frame,300)==79)move_target();
}
}}
