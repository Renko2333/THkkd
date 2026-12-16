#pragma once
#include "simulation/effects/Sound.hpp"
#include "simulation/math/CrtSse2Trig.hpp"
#include "simulation/stages/extra/ExBossEarlyTimelineEngine.hpp"
namespace kaikeidou { namespace ex_boss_early_timeline_detail {
inline void Engine::phase8(){
    random.real_number(0,precision);
    const auto who=character==0?0u:character==1?1u:2u;
    auto& s=pool.secondary[0];
    if(stage.frame==1){enemy().behavior = 17;enemy().parameters.values[0] = crt_sse2::bits(who==2?40.0:192.0);enemy().parameters.values[1] = crt_sse2::bits(who==1?80.0:60.0);enemy().parameters.values[2] = crt_sse2::bits(30.0);enemy().parameters.values[3] = crt_sse2::bits(30.0);protection.immunity=2;}
    else if(stage.frame==60){
        if(who==2)real(1)=0;
        s.active = 1;pool.sounds.raise(SoundCue::Bubble);s.position.x = crt_sse2::bits(who==2?344.0:192.0);s.position.y = crt_sse2::bits(224.0);s.radius = crt_sse2::bits(800.0);s.targetRadius = crt_sse2::bits(32.0);
        s.color[0] = 0x3ff0000000000000ull;s.color[1] = who==0?crt_sse2::bits(0.6):0x3ff0000000000000ull;s.color[2] = 0x3ff0000000000000ull;s.behavior = who==0?146u:who==1?149u:151u;s.touching = 0;s.phase = 0;costume(3);
    }
    if(compare(m.add(m.load(s.targetRadius),m.constant(1.0)),m.load(s.radius))>0&&markBubbleContacts(pool,player,m.precision)){
        ++stage.subphase;reset();s.phase = 1;s.radius = s.targetRadius;
    }
}
}}
