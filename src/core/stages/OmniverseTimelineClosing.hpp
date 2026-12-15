#pragma once
#include "core/stages/OmniverseTimelineEngine.hpp"
namespace kaikeidou::omniverse_timeline_detail {
inline void Engine::closing(){
 if(t().subphase==2){
  if(frame()==1){if(s.phase.result==0)t().subphase=3;s.allocation.field_a7ea5c=255;s.protection.boss_state_a7ea60=0;
   if(enemy().kind-10u==7&&character()==1){enemy_at(integer(0)).behavior = 0;enemy_at(integer(0)).contactDisabled = 1;enemy_at(integer(0)).animation = 0;}}
  else if(frame()==32){if(enemy().kind-10u==7){if(character()==0)effect_at(1,{{0,0,0}},constant(0x6d1a60),constant(0x6d1a90));else if(character()==1&&enemy_at(integer(0)).active==1){enemy_at(integer(0)).hp = 0;enemy_at(integer(0)).drops = 0;enemy_at(integer(0)).active = 0;const auto y=enemy_at(integer(0)).position.y,x=enemy_at(integer(0)).position.x;effect_at(1,{{0,0,0}},x,y);}}services.retire_boss(0);}
  else if(frame()==256)s.runtime.ending.word(32,1);
  else if(frame()==511){services.pause_background();services.stop_music();s.runtime.outer_scene=10;services.return_to_title(fire.replay_variant);services.initialize_title_visuals();}
  return;
 }
 if(t().subphase!=3)return;
 if(frame()==32){enemy().behavior = 17;
  if(lt(m.c(0x6d2c60),m.q(enemy().position.y))&&gt(m.c(0x6d2c10),m.q(enemy().position.y))&&lt(m.c(0x6d2c58),m.q(enemy().position.x))&&gt(m.c(0x6d2c08),m.q(enemy().position.x))){enemy().parameters.values[0] = m.store(m.i(lt(m.q(s.player.position.x),m.q(enemy().position.x))?544u:0u-160u));const auto base=m.store(m.sub(m.q(enemy().position.y),m.c(0x6d1aa8)));const auto value=rnd(0x6d1f20);enemy().parameters.values[1] = m.store(m.add(m.mul(value,m.c(0x6d1960)),m.q(base)));}
  else if(ge(m.c(0x6d1c58),m.q(enemy().position.x))){enemy().parameters.values[0] = constant(0x6d1dd0);const bool subtract=ge(m.c(0x6d2398),m.q(enemy().position.y));const auto value=rnd(0x6d2028);enemy().parameters.values[1] = m.store(subtract?m.sub(m.q(enemy().position.y),m.mul(value,m.c(0x6d1960))):m.add(m.mul(value,m.c(0x6d1960)),m.q(enemy().position.y)));}
  else if(lt(m.c(0x6d1dc8),m.q(enemy().position.x))){enemy().parameters.values[0] = constant(0x6d1dc0);const bool subtract=ge(m.c(0x6d2398),m.q(enemy().position.y));const auto value=rnd(0x6d2028);enemy().parameters.values[1] = m.store(subtract?m.sub(m.q(enemy().position.y),m.mul(value,m.c(0x6d1960))):m.add(m.mul(value,m.c(0x6d1960)),m.q(enemy().position.y)));}
  else{const auto base=m.store(m.sub(m.q(enemy().position.x),m.c(0x6d1aa8)));const auto value=rnd(0x6d1f20);enemy().parameters.values[0] = m.store(m.add(m.mul(value,m.c(0x6d1960)),m.q(base)));enemy().parameters.values[1] = gt(m.c(0x6d2398),m.q(enemy().position.y))?constant(0x6d1dd0):constant(0x6d2c00);}
  auto value=rnd(0x6b25b8);enemy().parameters.values[2] = m.store(m.add(m.mul(value,m.c(0x6d1960)),m.c(0x6b25f8)));value=rnd(0x6b25b8);enemy().parameters.values[3] = m.store(m.add(m.mul(value,m.c(0x6d1960)),m.c(0x6b25f8)));
 }else if(frame()==140)services.retire_boss(2);else if(frame()==170){s.lifecycle.scene=6;s.boss.enemy_prefix.transition.phase = 0;s.boss.enemy_prefix.transition.selection = 0;}
}
}
