// 普通170..176；入口行为号与对象字段分离，固定槽写入保持原顺序。
#pragma once
#include "simulation/BattleActions.hpp"
#include "simulation/player/PlayerState.hpp"
#include "simulation/ThrowGuard.hpp"
#include "simulation/stages/extra/ExBossHeavy170.hpp"
#include "simulation/stages/extra/ExBossHeavy171.hpp"
#include "simulation/stages/extra/ExBossHeavyChildren.hpp"
namespace kaikeidou {
inline void update_ex_boss_heavy_projectile(ProjectilePools& pool,std::uint32_t index,ProjectileBehavior behavior,const PlayerState& player,const StageState& p,EffectPool& effects,Random& random,RandomPrecision precision,BattleActions& actions){
    ex_boss_heavy_detail::Engine e{pool,index,player,p,effects,random,precision,actions,{static_cast<unsigned>(precision)}};
    switch(behavior){case ProjectileBehavior::Maelstrom:e.normal170();break;case ProjectileBehavior::SpaceTimeWeapon:e.normal171();break;case ProjectileBehavior::VerticalLineChild:e.normal172();break;case ProjectileBehavior::VerticalLineBurst:e.normal173();break;case ProjectileBehavior::HorizontalLineChild:e.normal174();break;case ProjectileBehavior::HorizontalLineBurst:e.normal175();break;case ProjectileBehavior::SpaceTimeSpiral:e.normal176();break;default:THKKD_THROW((std::out_of_range("EX heavy behavior outside170..176")));}
}
}
