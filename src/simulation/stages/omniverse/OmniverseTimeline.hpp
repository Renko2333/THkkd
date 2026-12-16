// 原67F710..68ABE9完整八项选择及共同结束流程。
#pragma once
#include "simulation/math/FloatBits.hpp"
#include "simulation/BattleActions.hpp"
#include "simulation/BattleWorld.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/stages/omniverse/OmniverseTimelinePart012.hpp"
#include "simulation/stages/omniverse/OmniverseTimelinePart3.hpp"
#include "simulation/stages/omniverse/OmniverseTimelinePart4.hpp"
#include "simulation/stages/omniverse/OmniverseTimelinePart5.hpp"
#include "simulation/stages/omniverse/OmniverseTimelinePart5Marisa.hpp"
#include "simulation/stages/omniverse/OmniverseTimelinePart5Sanae.hpp"
#include "simulation/stages/omniverse/OmniverseTimelinePart6.hpp"
#include "simulation/stages/omniverse/OmniverseTimelinePart6Reimu.hpp"
#include "simulation/stages/omniverse/OmniverseTimelinePart6Marisa.hpp"
#include "simulation/stages/omniverse/OmniverseTimelinePart6Sanae.hpp"
#include "simulation/stages/omniverse/OmniverseTimelinePart7.hpp"
#include "simulation/stages/omniverse/OmniverseTimelinePart7Sanae.hpp"
#include "simulation/stages/omniverse/OmniverseTimelinePart7Opacity.hpp"
#include "simulation/stages/omniverse/OmniverseTimelineClosing.hpp"
namespace kaikeidou {
inline void update_omniverse_timeline(BattleWorld& state,Random& random,RandomPrecision precision,BattleActions& actions,const BattleInput& input){
 constexpr std::array<unsigned,6> counts{{7,1,3,10,5,6}};
 for(unsigned i=0;i<6;++i)if(input.down(patternKeys[i]))for(unsigned j=0;j<counts[i];++j)random.real_number(fp::bits(1.0),precision);
 omniverse_timeline_detail::Engine e{state,random,precision,actions,input,state.boss.attack.enemyIndex,{static_cast<unsigned>(precision)}};
 switch(state.stage.part){case 0:e.part0();break;case 1:e.part1();break;case 2:e.part2();break;case 3:e.part3();break;case 4:e.part4();break;case 5:e.part5();break;case 6:e.part6();break;case 7:e.part7();break;default:break;}e.closing();
}
}
