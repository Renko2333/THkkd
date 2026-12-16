#pragma once
#include "simulation/math/FloatBits.hpp"
#include "simulation/effects/Sound.hpp"
#include "simulation/stages/extra/ExBossEarlyTimelineEngine.hpp"
namespace kaikeidou { namespace ex_boss_early_timeline_detail {
inline void Engine::phase8(){
    random.real_number(0,precision);
    const auto who=character==0?0u:character==1?1u:2u;
    auto& s=pool.secondary[0];
    if(stage.frame==1){enemy().behavior = 17;enemy().parameters.values[0] = fp::bits(who==2?40.0:192.0);enemy().parameters.values[1] = fp::bits(who==1?80.0:60.0);enemy().parameters.values[2] = fp::bits(30.0);enemy().parameters.values[3] = fp::bits(30.0);protection.immunity=2;}
    else if(stage.frame==60){
        if(who==2)real(1)=0;
        s.active = 1;pool.sounds.raise(SoundCue::Bubble);s.position.x = fp::bits(who==2?344.0:192.0);s.position.y = fp::bits(224.0);s.radius = fp::bits(800.0);s.targetRadius = fp::bits(32.0);
        s.color[0] = fp::bits(1.0);s.color[1] = who==0?fp::bits(0.6):fp::bits(1.0);s.color[2] = fp::bits(1.0);s.behavior = who==0?146u:who==1?149u:151u;s.touching = 0;s.phase = 0;costume(3);
    }
    if(compare(m.add(m.load(s.targetRadius),m.constant(1.0)),m.load(s.radius))>0&&markBubbleContacts(pool,player,m.precision)){
        ++stage.subphase;reset();s.phase = 1;s.radius = s.targetRadius;
    }
}
}}
