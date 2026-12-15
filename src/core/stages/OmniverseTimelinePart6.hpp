#pragma once
#include "core/math/CrtSse2Trig.hpp"
#include "core/stages/OmniverseTimelineEngine.hpp"
namespace kaikeidou::omniverse_timeline_detail {
inline void Engine::part6(){
 if(t().subphase==0){if(frame()==1){if(s.player.continues==0)services.music(12,1);boss=static_cast<std::uint32_t>(services.allocate_boss(6));enemy().behavior = 14;enemy().position.x = crt_sse2::bits(192.0);const auto y=omniverse_timeline_character(s.stage.character,{{0u-30u,0u-30u,478}});enemy().position.y = m.store(m.i(y));enemy().parameters.values[0] = crt_sse2::bits(192.0);const auto target=omniverse_timeline_character(s.stage.character,{{80,80,368}});enemy().parameters.values[1] = m.store(m.i(target));}else if(frame()==10)services.begin_boss_effect();else if(frame()==60){t().subphase=1;reset(0xffffffffu);}return;}
 if(t().subphase!=1)return;if(character()==0)part6_reimu();else if(character()==1)part6_marisa();else part6_sanae();
}
}
