#pragma once
#include "simulation/stages/extra/ExBossEarlyTimelinePhase6Reimu.hpp"
#include "simulation/stages/extra/ExBossEarlyTimelinePhase6Marisa.hpp"
#include "simulation/stages/extra/ExBossEarlyTimelinePhase6Sanae.hpp"
namespace kaikeidou { namespace ex_boss_early_timeline_detail {
inline void Engine::phase6(){
    if(player.bombTicks){protection.immunity=1;allocation.showMarker=0;}else{protection.immunity=0;allocation.showMarker=1;}
    if(character==0)phase6_reimu();else if(character==1)phase6_marisa();else phase6_sanae();
}
}}
