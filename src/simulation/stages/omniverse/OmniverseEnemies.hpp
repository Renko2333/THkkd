// 原敌139..150，年龄由外部调度递增。
#pragma once
#include "simulation/BattleActions.hpp"
#include "simulation/BattleWorld.hpp"
#include "simulation/ThrowGuard.hpp"
#include "simulation/stages/omniverse/OmniverseEnemySimple.hpp"
#include "simulation/stages/omniverse/OmniverseEnemyEmitters.hpp"
#include "simulation/stages/omniverse/OmniverseEnemyBounce.hpp"
#include "simulation/stages/omniverse/OmniverseEnemyWaves.hpp"
#include "simulation/stages/omniverse/OmniverseEnemyTargets.hpp"
namespace kaikeidou {
inline void update_omniverse_enemy(EnemyPool& enemies,std::uint32_t index,EnemyBehavior behavior,ProjectilePools& pool,BattleWorld& context,Random& random,RandomPrecision precision,BattleActions& actions){
 omniverse_behavior_detail::Engine e{enemies,pool,context,random,precision,actions,index,static_cast<std::uint32_t>(behavior),{static_cast<unsigned>(precision)}};
 switch(behavior){case EnemyBehavior::TanukiSlumber:e.enemy139();break;case EnemyBehavior::MotherAndDaughter:case EnemyBehavior::RevolvingEmitter:e.simple_enemy();break;case EnemyBehavior::Flood:e.enemy141();break;case EnemyBehavior::DefyingFatePair:e.enemy142();break;case EnemyBehavior::DefyingFateFan:e.enemy143();break;case EnemyBehavior::LifeAndDeath:e.enemy144();break;case EnemyBehavior::LightRing:case EnemyBehavior::LightOffsetRing:case EnemyBehavior::LightRandomRing:case EnemyBehavior::LightStream:case EnemyBehavior::LightPairs:e.enemy146_150();break;default:THKKD_THROW((std::out_of_range("Omniverse enemy behavior")));}
}
}
