// 原5C50E0入口、阶段16..25及5E2635尾声；行为更新和菜单实现由外层组合。
#pragma once
#include "simulation/stages/StageState.hpp"
#include "simulation/boss/BossState.hpp"
#include "core/entities/EnemyPool.hpp"
#include "simulation/BattleActions.hpp"
#include "simulation/player/PlayerState.hpp"
#include "core/shared/ThrowGuard.hpp"
#include "core/stages/ExBossLateTimelinePhase16.hpp"
#include "core/stages/ExBossLateTimelinePhase16Marisa.hpp"
#include "core/stages/ExBossLateTimelinePhase16Sanae.hpp"
#include "core/stages/ExBossLateTimelinePhase16SanaeMoves.hpp"
#include "core/stages/ExBossLateTimelinePhase16SanaeFinal.hpp"
#include "core/stages/ExBossLateTimelinePhase17.hpp"
#include "core/stages/ExBossLateTimelinePhase17Marisa.hpp"
#include "core/stages/ExBossLateTimelinePhase17Sanae.hpp"
#include "core/stages/ExBossLateTimelinePhase18.hpp"
#include "core/stages/ExBossLateTimelinePhase19.hpp"
#include "core/stages/ExBossLateTimelinePhase20.hpp"
#include "core/stages/ExBossLateTimelinePhase20Reimu.hpp"
#include "core/stages/ExBossLateTimelinePhase20Marisa.hpp"
#include "core/stages/ExBossLateTimelinePhase20Sanae.hpp"
#include "core/stages/ExBossLateTimelineClosing.hpp"
namespace kaikeidou {
inline void ex_boss_late_segment(StageState& stage,EnemyPool& enemies,ProjectilePools& projectiles,EffectPool& effects,PlayerState& player,BossAttack& phase,BossActor& allocation,BossClock& protection,const std::uint32_t& character,
    Random& random,RandomPrecision precision,BattleActions& actions,ItemPool& items,BossAnimation& presentation,
    BackgroundState& background,EffectShake& shake,EndingState& ending,const BattleInput& input){
    ex_boss_late_timeline_detail::Engine e{stage,enemies,projectiles,effects,player,allocation,protection,character,random,precision,actions,items,presentation,background,shake,ending,input,phase.enemyIndex,{static_cast<unsigned>(precision)}};
    switch(stage.subphase){case 16:e.phase16();break;case 17:e.phase17();break;case 18:e.phase18();break;case 19:e.phase19();break;case 20:e.phase20();break;case 21:e.phase21();break;case 22:e.phase22();break;case 23:e.phase23();break;case 24:e.phase24();break;case 25:e.phase25();break;
    default:if(stage.subphase<=25)THKKD_THROW((std::out_of_range("EX boss phase outside late stage")));break;}
}
}
