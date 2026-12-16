// 原5C50E0入口、阶段9..15及5E2635尾声；其余阶段由主侧组合。
#pragma once
#include "simulation/stages/StageState.hpp"
#include "simulation/boss/BossState.hpp"
#include "simulation/enemy/EnemyPool.hpp"
#include "simulation/BattleActions.hpp"
#include "simulation/Float3.hpp"
#include "simulation/player/PlayerState.hpp"
#include "simulation/ThrowGuard.hpp"
#include "simulation/stages/extra/ExBossMiddleTimelinePhase9.hpp"
#include "simulation/stages/extra/ExBossMiddleTimelinePhase10.hpp"
#include "simulation/stages/extra/ExBossMiddleTimelinePhase11.hpp"
#include "simulation/stages/extra/ExBossMiddleTimelinePhase11Marisa.hpp"
#include "simulation/stages/extra/ExBossMiddleTimelinePhase11Sanae.hpp"
#include "simulation/stages/extra/ExBossMiddleTimelinePhase12.hpp"
#include "simulation/stages/extra/ExBossMiddleTimelinePhase13.hpp"
#include "simulation/stages/extra/ExBossMiddleTimelinePhase14.hpp"
#include "simulation/stages/extra/ExBossMiddleTimelinePhase15.hpp"
namespace kaikeidou {
inline void ex_boss_middle_segment(StageState& stage,EnemyPool& enemies,ProjectilePools& projectiles,EffectPool& effects,const PlayerState& player,BossAttack& phase,BossActor& allocation,BossClock& protection,const std::uint32_t& character,
    Random& random,RandomPrecision precision,BattleActions& actions,ExtraPoints& ex_vectors){
    ex_boss_middle_timeline_detail::Engine e{stage,enemies,projectiles,effects,player,allocation,protection,character,random,precision,actions,ex_vectors,phase.enemyIndex,{static_cast<unsigned>(precision)}};
    switch(stage.phase<ExtraAttack>()){case ExtraAttack::Physics:e.phase9();break;case ExtraAttack::FifthNonspell:e.phase10();break;case ExtraAttack::Universe:e.phase11();break;case ExtraAttack::SixthNonspell:e.phase12();break;case ExtraAttack::DanceBubbles:e.phase13();break;case ExtraAttack::Dance:e.phase14();break;case ExtraAttack::SeventhNonspell:e.phase15();break;
    default:break;}
}
}
