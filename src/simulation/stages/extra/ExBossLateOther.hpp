// EX其余后段22个普通弹行为；行为分派值与对象内部字段分开。
#pragma once
#include "simulation/stages/StageState.hpp"
#include "simulation/boss/BossState.hpp"
#include "simulation/enemy/EnemyPool.hpp"
#include "simulation/player/PlayerState.hpp"
#include "simulation/ThrowGuard.hpp"
#include "simulation/stages/extra/ExBossLateOtherOrbit.hpp"
#include "simulation/stages/extra/ExBossLateOtherTransport.hpp"
#include "simulation/stages/extra/ExBossLateOtherMotion.hpp"
#include "simulation/stages/extra/ExBossLateOther182.hpp"
#include "simulation/stages/extra/ExBossLateOtherSpawn.hpp"
namespace kaikeidou {
inline void update_ex_boss_late_other_projectile(ProjectilePools& pool,std::uint32_t index,ProjectileBehavior behavior,const PlayerState& player,const StageState& parameters,const EnemyPool& enemies,const BossAttack& phase,Random& random,RandomPrecision precision){
    ex_boss_late_other_detail::Engine e{pool,index,player,parameters,enemies,phase,random,precision,{static_cast<unsigned>(precision)}};
    switch(behavior){case ProjectileBehavior::SatelliteAnchor:e.normal123();break;case ProjectileBehavior::SatelliteRing:e.normal124();break;case ProjectileBehavior::SatelliteSpoke:e.normal125();break;case ProjectileBehavior::SatelliteLoop:e.normal126();break;case ProjectileBehavior::SatelliteFollower:e.normal127();break;case ProjectileBehavior::SkylarkAnchor:e.normal167();break;case ProjectileBehavior::SkylarkWing:e.normal168();break;case ProjectileBehavior::SkylarkTrail:e.normal169();break;case ProjectileBehavior::White:e.normal177();break;case ProjectileBehavior::WhiteFragment:e.normal178();break;case ProjectileBehavior::Black:e.normal179();break;case ProjectileBehavior::BlackFragment:e.normal180();break;case ProjectileBehavior::Rainbow:e.normal181();break;case ProjectileBehavior::Future:e.normal182();break;case ProjectileBehavior::FutureOrbit:e.normal183();break;case ProjectileBehavior::FutureShard:e.normal184();break;case ProjectileBehavior::Past:e.normal185();break;case ProjectileBehavior::PastShard:e.normal186();break;case ProjectileBehavior::Present:e.normal187();break;case ProjectileBehavior::PresentShard:e.normal188();break;case ProjectileBehavior::SpaceTimeFinale:e.normal192();break;case ProjectileBehavior::SpaceTimeFinalShard:e.normal193();break;default:THKKD_THROW((std::out_of_range("EX late other behavior outside batch")));}
}
}
