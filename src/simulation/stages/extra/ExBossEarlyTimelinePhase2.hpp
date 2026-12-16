#pragma once
#include "simulation/stages/extra/ExBossEarlyTimelinePhase2Reimu.hpp"
#include "simulation/stages/extra/ExBossEarlyTimelinePhase2Marisa.hpp"
#include "simulation/stages/extra/ExBossEarlyTimelinePhase2Sanae.hpp"
namespace kaikeidou { namespace ex_boss_early_timeline_detail {
inline void Engine::phase2(){
    if(player.bombTicks){protection.immunity=1;allocation.showMarker=0;}else{protection.immunity=0;allocation.showMarker=1;}
    if(character==0)phase2_reimu();else if(character==1)phase2_marisa();else phase2_sanae();
}
}}
