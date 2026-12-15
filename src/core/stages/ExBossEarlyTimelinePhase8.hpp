#pragma once
#include "core/stages/ExBossEarlyTimelineEngine.hpp"
namespace kaikeidou { namespace ex_boss_early_timeline_detail {
inline void Engine::phase8(){
    random.real_number(0,precision);
    const auto who=character==0?0u:character==1?1u:2u;
    auto& s=pool.secondary[0];
    if(stage.frame==1){enemy().behavior = 17;enemy().parameters.values[0] = constant(who==2?0x6d1ae8:0x6d1a60);enemy().parameters.values[1] = constant(who==1?0x6d1a90:0x6d1aa8);enemy().parameters.values[2] = constant(0x6b25f8);enemy().parameters.values[3] = constant(0x6b25f8);protection.immunity=2;}
    else if(stage.frame==60){
        if(who==2)real(1)=0;
        s.active = 1;pool.sound_triggers[18]=1;s.position.x = constant(who==2?0x6d23e0:0x6d1a60);s.position.y = constant(0x6d1af0);s.radius = constant(0x6d1e38);s.targetRadius = constant(0x6d1e48);
        s.color[0] = 0x3ff0000000000000ull;s.color[1] = who==0?constant(0x6d18b0):0x3ff0000000000000ull;s.color[2] = 0x3ff0000000000000ull;s.behavior = who==0?146u:who==1?149u:151u;s.touching = 0;s.phase = 0;costume(3);
    }
    if(compare(m.add(m.q(s.targetRadius),m.c(0x6d1868)),m.q(s.radius))>0&&stage5_boss_secondary_contact(pool,player,m.precision)){
        ++stage.subphase;reset();s.phase = 1;s.radius = s.targetRadius;
    }
}
}}
