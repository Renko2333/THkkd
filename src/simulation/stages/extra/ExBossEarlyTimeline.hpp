// 原5C50E0入口及阶段0..8；完整26阶段分派由主侧组合。
#pragma once
#include "simulation/stages/StageState.hpp"
#include "simulation/boss/BossState.hpp"
#include "simulation/enemy/EnemyPool.hpp"
#include "simulation/BattleActions.hpp"
#include "simulation/player/PlayerState.hpp"
#include "simulation/ThrowGuard.hpp"
#include "simulation/stages/extra/ExBossEarlyTimelineNormals.hpp"
#include "simulation/stages/extra/ExBossEarlyTimelinePhase2.hpp"
#include "simulation/stages/extra/ExBossEarlyTimelinePhase4.hpp"
#include "simulation/stages/extra/ExBossEarlyTimelinePhase6.hpp"
#include "simulation/stages/extra/ExBossEarlyTimelinePhase7.hpp"
#include "simulation/stages/extra/ExBossEarlyTimelinePhase8.hpp"
namespace kaikeidou {
inline void ex_boss_early_segment(StageState& stage,EnemyPool& enemies,ProjectilePools& projectiles,EffectPool& effects,const PlayerState& player,BossAttack& phase,BossActor& allocation,BossClock& protection,const std::uint32_t& character,
    Random& random,RandomPrecision precision,BattleActions& actions,const BattleInput& input){
    ex_boss_early_timeline_detail::Engine e{stage,enemies,projectiles,effects,player,allocation,protection,character,random,precision,actions,input,phase.enemyIndex,{static_cast<unsigned>(precision)}};
    switch(stage.phase<ExtraAttack>()){
    case ExtraAttack::Dialogue:e.phase0();break;case ExtraAttack::FirstNonspell:e.normals(1);break;case ExtraAttack::Gift:e.phase2();break;case ExtraAttack::SecondNonspell:e.normals(3);break;case ExtraAttack::Ascension:e.phase4();break;
    case ExtraAttack::ThirdNonspell:e.normals(5);break;case ExtraAttack::Memory:e.phase6();break;case ExtraAttack::FourthNonspell:e.phase7();break;case ExtraAttack::PhysicsBubble:e.phase8();break;
    default:break;
    }
}
}
