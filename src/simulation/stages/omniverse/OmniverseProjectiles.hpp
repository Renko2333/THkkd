// 原普通194..207/209..226与副弹208，复用池的地址别名与既有数学。
#pragma once
#include "simulation/BattleActions.hpp"
#include "simulation/BattleWorld.hpp"
#include "simulation/stages/omniverse/OmniverseProjectileSimple.hpp"
#include "simulation/stages/omniverse/OmniverseProjectileEarly.hpp"
#include "simulation/stages/omniverse/OmniverseProjectileTargeting.hpp"
#include "simulation/stages/omniverse/OmniverseProjectileChains.hpp"
#include "simulation/stages/omniverse/OmniverseProjectileMotion.hpp"
#include "simulation/stages/omniverse/OmniverseProjectileSpawners.hpp"
#include "simulation/stages/omniverse/OmniverseProjectileBounce.hpp"
#include "simulation/stages/omniverse/OmniverseProjectileRingOpening.hpp"
#include "simulation/stages/omniverse/OmniverseProjectileRingClosing.hpp"
namespace kaikeidou {
inline void update_omniverse_projectile(ProjectilePools& pool,std::uint32_t index,ProjectileBehavior behavior,EnemyPool& enemies,BattleWorld& context,Random& random,RandomPrecision precision,BattleActions& actions){
 omniverse_behavior_detail::Engine e{enemies,pool,context,random,precision,actions,index,{static_cast<unsigned>(precision)}};
 switch(behavior){case ProjectileBehavior::TanukiSlumber:e.projectile194();break;case ProjectileBehavior::SlumberBurst:e.projectile195();break;case ProjectileBehavior::Flood:e.projectile197();break;case ProjectileBehavior::CreationFirst:case ProjectileBehavior::CreationSecond:case ProjectileBehavior::CreationThird:e.projectile199_201();break;case ProjectileBehavior::BirthdayEve:e.projectile207();break;case ProjectileBehavior::TreeOfKnowledge:e.projectile209();break;case ProjectileBehavior::CreationBurst:e.projectile212();break;case ProjectileBehavior::DefyingFate:e.projectile213();break;case ProjectileBehavior::SaltAndLight:e.projectile214();break;case ProjectileBehavior::LightAnchor:e.projectile216();break;case ProjectileBehavior::BlackStar:e.projectile219();break;case ProjectileBehavior::LifeAndDeath:e.projectile224();break;case ProjectileBehavior::DeathBurst:e.projectile225();break;default:e.simple_projectile();break;}
}
}
