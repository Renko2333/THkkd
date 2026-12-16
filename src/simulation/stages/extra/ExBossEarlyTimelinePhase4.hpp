#pragma once
#include "simulation/stages/extra/ExBossEarlyTimelinePhase4Reimu.hpp"
#include "simulation/stages/extra/ExBossEarlyTimelinePhase4Marisa.hpp"
#include "simulation/stages/extra/ExBossEarlyTimelinePhase4Sanae.hpp"
namespace kaikeidou { namespace ex_boss_early_timeline_detail {
inline void Engine::phase4(){
    if(player.bombTicks){protection.immunity=1;allocation.showMarker=0;}else{protection.immunity=0;allocation.showMarker=1;}
    if(character==0)phase4_reimu();else if(character==1)phase4_marisa();else phase4_sanae();
}
}}
