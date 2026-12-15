#pragma once
#include "core/math/CrtSse2Trig.hpp"
#include "simulation/math/Angles.hpp"
#include "core/stages/ExBossLateTimelineEngine.hpp"
namespace kaikeidou { namespace ex_boss_late_timeline_detail {
inline void Engine::phase20(){
    if(player.bombTicks){protection.immunity=1;allocation.showMarker=0;}else{protection.immunity=0;allocation.showMarker=1;}
    if(stage.frame==100){
        const auto initialize=[&](std::uint32_t slot,std::uint32_t kind){auto& item=items.items[slot];item.active = 1;item.reward = 0;item.kind = kind;item.age = 0;item.homing = 0;item.position.x = enemy().position.x;if(compare(m.i(0),m.q(item.position.x))>0)item.position.x = 0;else if(compare(m.c(384.0),m.q(item.position.x))<0)item.position.x = crt_sse2::bits(384.0);item.position.y = enemy().position.y;};
        for(unsigned i=0;i<3;++i){const auto base=m.store(m.mul(random.real_number(crt_sse2::bits(6283.0),precision),m.c(0.001)));
            for(unsigned j=0;j<20;++j){const auto slot=find_free_item(items);if(slot==-1)continue;initialize(static_cast<std::uint32_t>(slot),0);auto& item=items.items[static_cast<std::uint32_t>(slot)];const auto half=m.mul(m.i(j),m.c(angle::pi));const auto angle=m.store(m.add(m.div(m.add(half,half),m.c(20.0)),m.q(base))),speed=m.store(m.div(m.i(i*12u+48u),m.c(20.0)));
                auto value=math.cosine(angle);item.drift.x = m.store(m.mul(value,m.q(speed)));value=math.sine(angle);item.drift.y = m.store(m.mul(value,m.q(speed)));item.fallSpeed = crt_sse2::bits(-3.0);
            }
        }
        const auto slot=find_free_item(items);if(slot!=-1){initialize(static_cast<std::uint32_t>(slot),1);auto& item=items.items[static_cast<std::uint32_t>(slot)];auto value=math.cosine(0);item.drift.x = m.store(m.mul(value,m.i(0)));value=math.sine(0);item.drift.y = m.store(m.mul(value,m.i(0)));item.fallSpeed = crt_sse2::bits(-3.0);}
    }else if(stage.frame==130){enemy().behavior = 17;const auto side=random.integer_bits(1,precision,true)?20u:364u;const auto x=stage6_boss_timeline_pick_character(character,{{192,side,192}});enemy().parameters.values[0] = m.store(m.i(x));const auto y=stage6_boss_timeline_pick_character(character,{{90,120,140}});enemy().parameters.values[1] = m.store(m.i(y));enemy().parameters.values[2] = crt_sse2::bits(16.0);enemy().parameters.values[3] = crt_sse2::bits(16.0);}
    if(character==0)phase20_reimu();else if(character==1)phase20_marisa();else phase20_sanae();
}
}}
