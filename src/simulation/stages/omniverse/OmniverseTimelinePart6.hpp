#pragma once
#include "simulation/math/CrtSse2Trig.hpp"
#include "simulation/stages/omniverse/OmniverseTimelineEngine.hpp"
namespace kaikeidou::omniverse_timeline_detail {
inline void Engine::part6(){
 if(t().subphase==0){if(frame()==1){if(s.player.continues==0)actions.output.playMusic(12);boss=static_cast<std::uint32_t>(actions.spawnBoss(6));enemy().behavior = 14;enemy().position.x = crt_sse2::bits(192.0);const auto y=extended::byPilot(s.stage.character,{{0u-30u,0u-30u,478}});enemy().position.y = m.store(m.integer(y));enemy().parameters.values[0] = crt_sse2::bits(192.0);const auto target=extended::byPilot(s.stage.character,{{80,80,368}});enemy().parameters.values[1] = m.store(m.integer(target));}else if(frame()==10)actions.beginBossEffect();else if(frame()==60){t().subphase=1;reset(0xffffffffu);}return;}
 if(t().subphase!=1)return;if(character()==0)part6_reimu();else if(character()==1)part6_marisa();else part6_sanae();
}
}
