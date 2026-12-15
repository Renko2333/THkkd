// 各既有Runtime共用同一批原址对象；新增资产区域先建立，再统一seal。
#pragma once
#include "core/frontend/MenuSceneBindings.hpp"
#include "resources/GameAssets.hpp"
#include "core/player/PlayerCollision.hpp"
#include "core/frontend/EndingCreditsAssets.hpp"
#include "core/frontend/EndingCreditsRuntime.hpp"
#include "core/frontend/PauseGameoverRuntime.hpp"
namespace kaikeidou {
template<class Memory>void bind_collision(Memory& m,CollisionContext& c){
 m.bind(0xa7ebf8,c.option_a7ebf8);m.bind(0xa7e618,c.mode_a7e618);m.bind(0xb3e2ec,c.stage_b3e2ec);
 m.bind(0xa77390,c.part_a77390);m.bind(0xa733c0,c.phase_a733c0);m.bind(0xa74c0c,c.character_a74c0c);
 m.bind(0xa7ea98,c.mode_a7ea98);m.bind(0xa78e2c,c.scene_a78e2c);m.bind(0xa87f48,c.scene_step_a87f48);m.bind(0xa87f50,c.scene_choice_a87f50);
 m.bind(0xa74c10,c.projectile_radii);
}

struct OuterSceneBindingCollector {
 GameStartEntryMemoryExtensions entries;
 void bind_bytes(std::uint32_t address,void* data,std::size_t size){entries.push_back({address,data,size});}
 template<class T>void bind(std::uint32_t address,T& object){bind_bytes(address,&object,sizeof(object));}
};
inline GameStartEntryMemoryExtensions unique_outer_scene_extensions(const GameStartEntryMemoryExtensions& entries){
 GameStartEntryMemoryExtensions out;for(auto x:entries){const auto found=std::find_if(out.begin(),out.end(),[&](const auto& y){return x.address==y.address&&x.data==y.data&&x.size==y.size;});if(found==out.end())out.push_back(x);}return out;
}
inline GameStartEntryMemoryExtensions outer_scene_extensions(GameStartEntryRefs& game,MenuSceneRuntimeContext& menu,
 CollisionContext& collision,EndingCreditsAssets& ending,GameAssets& assets,
 PauseGameoverContext& pause,GameStartEntryMachineFrame& frame,bool replay_variant,GameStartEntryMemoryExtensions extra={}){
 OuterSceneBindingCollector c;bind_menu_scene_state(c,game,menu,replay_variant);bind_collision(c,collision);bind_ending_credits_assets(c,ending);bind_ending_credits_title(c,menu.title);
 c.bind(0xa87f00,assets.boardFrame);
 c.bind(0xa74f48,assets.focusRing);
 c.bind(0xa75858,assets.spellResult);
 c.bind(0xa7586c,assets.dialoguePanel);
 c.bind(0xa75870,assets.enemyMarker);
 c.bind(0xa75874,assets.creditsBackground);
 c.bind(0xa75878,assets.lifeStar);
 c.bind(0xa7587c,assets.bombStar);
 c.bind(0xa75880,assets.oxygenBar);
 c.bind(0xa75888,assets.hydrogenBar);
 c.bind(0xa771b0,assets.projectiles);
 c.bind(0xa72f68,assets.players);
 c.bind(0xa87f10,assets.primaryShots);
 c.bind(0xa7906c,assets.weaponShots);
 c.bind(0xa7a210,assets.options);
 c.bind(0xa74be4,assets.bombs);
 c.bind(0xa78dc8,assets.enemies);
 c.bind(0xa7e800,assets.bosses);
 c.bind(0xa74ea8,assets.bossPortraits);
 c.bind(0xa78ff8,assets.bossMarkers);
 c.bind(0xa79050,assets.bossNames);
 c.bind(0xa72ff8,assets.playerPortraits);
 c.bind(0xa77394,assets.items);
 c.bind(0xa7e61c,assets.endings);
 c.bind(0xa78e34,assets.menuObjects);
 c.bind(0xa733c4,assets.difficulties);
 c.bind(0xa78e48,assets.sounds);
 c.bind(0xa74ba0,assets.fonts);
 c.bind(0xa72ff8,game.dialogue_context.player_portraits);c.bind(0xa74ea8,game.dialogue_context.boss_portraits);c.bind(0xa79050,game.dialogue_context.titles);
 c.bind(0xa7586c,game.dialogue_context.panel);c.bind(0xa74bd4,game.dialogue_context.font);c.bind(0xa74f48,game.gameplay.slow_graph);
 c.bind(0xa74bdc,pause.font);c.bind(0xb43c00,game.pause.eof_flags);c.bind_bytes(frame.stack_address,frame.stack.data(),frame.stack.size());
 c.entries.insert(c.entries.end(),extra.begin(),extra.end());return unique_outer_scene_extensions(c.entries);
}
}
