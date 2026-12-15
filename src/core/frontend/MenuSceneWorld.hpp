// 最小宿主可用的状态所有者；生产也可直接提供自身GameStartEntryRefs。
#pragma once
#include "simulation/player/PlayerState.hpp"
#include "core/frontend/MenuSceneRuntimeContext.hpp"
#include "core/runtime/GameStartEntryContext.hpp"
namespace kaikeidou {
struct MenuSceneWorld {
 PlayerState player;EnemyPool enemies;ProjectilePools projectiles;ItemPool items;EffectPool effects;EffectShake shake;
 OptionsPool options;OptionsContext options_context;PlayerShotPools shots;PlayerBombPool bombs;PlayerShotFireContext fire;
 DialogueState dialogue;DialogueContext dialogue_context;LifecycleContext lifecycle;PatternParameters patterns;EnemyDeathContext death;
 StagePatternContext stage_patterns;Stage3BossTimelineContext extended_patterns;Stage4PatternContext stage4_patterns;
 BossAllocationContext boss_allocation;BossPhaseContext boss_phase;BossPresentationContext boss_presentation;BossStageContext boss_stage;EnemyDamageContext protection;Stage6RuntimeContext runtime;
 MusicPresentationContext music;StageTitleContext title;StageResourceContext resources;BackgroundMeshPool meshes;SaveData savedata;Random random{0};MenuStartContext menu;
 GameplayPresentationDispatchContext gameplay;ReplayPauseEntryContext pause;PlayerBombContext bomb_context;
 GameStartEntryGaps gaps;ReplayState replay;MenuSceneRuntimeContext scene;
 GameStartEntryRefs references(){return {player,enemies,projectiles,items,effects,shake,options,options_context,shots,bombs,fire,dialogue,dialogue_context,lifecycle,patterns,death,stage_patterns,extended_patterns,stage4_patterns,boss_allocation,boss_phase,boss_presentation,boss_stage,protection,runtime,music,title,resources,meshes,savedata,random,menu,gameplay,pause,bomb_context,scene.selection.practice_selected,scene.selection.weapon};}
};
}
