// 普通170..176；入口行为号与对象字段分离，固定槽写入保持原顺序。
#pragma once
#include "simulation/BattleActions.hpp"
#include "simulation/player/PlayerState.hpp"
#include "simulation/ThrowGuard.hpp"
#include "simulation/stages/extra/ExBossHeavy170.hpp"
#include "simulation/stages/extra/ExBossHeavy171.hpp"
#include "simulation/stages/extra/ExBossHeavyChildren.hpp"
namespace kaikeidou {
inline void update_ex_boss_heavy_projectile(ProjectilePools& pool,std::uint32_t index,std::uint32_t behavior,const PlayerState& player,const StageState& p,EffectPool& effects,Random& random,RandomPrecision precision,BattleActions& actions){
    ex_boss_heavy_detail::Engine e{pool,index,player,p,effects,random,precision,actions,{static_cast<unsigned>(precision)}};
    switch(behavior){case 170:e.normal170();break;case 171:e.normal171();break;case 172:e.normal172();break;case 173:e.normal173();break;case 174:e.normal174();break;case 175:e.normal175();break;case 176:e.normal176();break;default:THKKD_THROW((std::out_of_range("EX heavy behavior outside170..176")));}
}
}
