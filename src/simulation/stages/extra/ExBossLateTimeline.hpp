// 原5C50E0入口、阶段16..25及5E2635尾声；行为更新和菜单实现由外层组合。
#pragma once
#include "simulation/stages/StageState.hpp"
#include "simulation/boss/BossState.hpp"
#include "simulation/enemy/EnemyPool.hpp"
#include "simulation/BattleActions.hpp"
#include "simulation/player/PlayerState.hpp"
#include "simulation/ThrowGuard.hpp"
#include "simulation/stages/extra/ExBossLateTimelinePhase16.hpp"
#include "simulation/stages/extra/ExBossLateTimelinePhase16Marisa.hpp"
#include "simulation/stages/extra/ExBossLateTimelinePhase16Sanae.hpp"
#include "simulation/stages/extra/ExBossLateTimelinePhase16SanaeMoves.hpp"
#include "simulation/stages/extra/ExBossLateTimelinePhase16SanaeFinal.hpp"
#include "simulation/stages/extra/ExBossLateTimelinePhase17.hpp"
#include "simulation/stages/extra/ExBossLateTimelinePhase17Marisa.hpp"
#include "simulation/stages/extra/ExBossLateTimelinePhase17Sanae.hpp"
#include "simulation/stages/extra/ExBossLateTimelinePhase18.hpp"
#include "simulation/stages/extra/ExBossLateTimelinePhase19.hpp"
#include "simulation/stages/extra/ExBossLateTimelinePhase20.hpp"
#include "simulation/stages/extra/ExBossLateTimelinePhase20Reimu.hpp"
#include "simulation/stages/extra/ExBossLateTimelinePhase20Marisa.hpp"
#include "simulation/stages/extra/ExBossLateTimelinePhase20Sanae.hpp"
#include "simulation/stages/extra/ExBossLateTimelineClosing.hpp"
namespace kaikeidou {
inline void ex_boss_late_segment(StageState& stage,EnemyPool& enemies,ProjectilePools& projectiles,EffectPool& effects,PlayerState& player,BossAttack& phase,BossActor& allocation,BossClock& protection,const std::uint32_t& character,
    Random& random,RandomPrecision precision,BattleActions& actions,ItemPool& items,BossAnimation& presentation,
    BackgroundState& background,EffectShake& shake,EndingState& ending,const BattleInput& input){
    ex_boss_late_timeline_detail::Engine e{stage,enemies,projectiles,effects,player,allocation,protection,character,random,precision,actions,items,presentation,background,shake,ending,input,phase.enemyIndex,{static_cast<unsigned>(precision)}};
    switch(stage.phase<ExtraAttack>()){case ExtraAttack::Sky:e.phase16();break;case ExtraAttack::Light:e.phase17();break;case ExtraAttack::Split:e.phase18();break;case ExtraAttack::EighthNonspell:e.phase19();break;case ExtraAttack::Time:e.phase20();break;case ExtraAttack::Defeat:e.phase21();break;case ExtraAttack::SpaceTime:e.phase22();break;case ExtraAttack::Collapse:e.phase23();break;case ExtraAttack::ClosingDialogue:e.phase24();break;case ExtraAttack::Clear:e.phase25();break;
    default:break;}
}
}
