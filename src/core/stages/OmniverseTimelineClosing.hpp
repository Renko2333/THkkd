#pragma once
#include "core/math/CrtSse2Trig.hpp"
#include "core/stages/OmniverseTimelineEngine.hpp"
namespace kaikeidou::omniverse_timeline_detail {
inline void Engine::closing(){
 if(t().subphase==2){
  if(frame()==1){if(s.phase.result==0)t().subphase=3;s.allocation.opacity=255;s.protection.immunity=0;
   if(enemy().kind-10u==7&&character()==1){enemy_at(integer(0)).behavior = 0;enemy_at(integer(0)).contactDisabled = 1;enemy_at(integer(0)).animation = 0;}}
  else if(frame()==32){if(enemy().kind-10u==7){if(character()==0)effect_at(1,{{0,0,0}},crt_sse2::bits(192.0),crt_sse2::bits(80.0));else if(character()==1&&enemy_at(integer(0)).active==1){enemy_at(integer(0)).hp = 0;enemy_at(integer(0)).drops = 0;enemy_at(integer(0)).active = 0;const auto y=enemy_at(integer(0)).position.y,x=enemy_at(integer(0)).position.x;effect_at(1,{{0,0,0}},x,y);}}services.retire_boss(0);}
  else if(frame()==256)s.runtime.ending.fade=1;
  else if(frame()==511){services.pause_background();services.stop_music();services.return_to_title(fire.replay_variant);services.initialize_title_visuals();}
  return;
 }
 if(t().subphase!=3)return;
 if(frame()==32){enemy().behavior = 17;
  if(lt(m.c(214.0),m.q(enemy().position.y))&&gt(m.c(234.0),m.q(enemy().position.y))&&lt(m.c(182.0),m.q(enemy().position.x))&&gt(m.c(202.0),m.q(enemy().position.x))){enemy().parameters.values[0] = m.store(m.i(lt(m.q(s.player.position.x),m.q(enemy().position.x))?544u:0u-160u));const auto base=m.store(m.sub(m.q(enemy().position.y),m.c(60.0)));const auto value=rnd(1200.0);enemy().parameters.values[1] = m.store(m.add(m.mul(value,m.c(0.1)),m.q(base)));}
  else if(ge(m.c(96.0),m.q(enemy().position.x))){enemy().parameters.values[0] = crt_sse2::bits(-160.0);const bool subtract=ge(m.c(324.0),m.q(enemy().position.y));const auto value=rnd(500.0);enemy().parameters.values[1] = m.store(subtract?m.sub(m.q(enemy().position.y),m.mul(value,m.c(0.1))):m.add(m.mul(value,m.c(0.1)),m.q(enemy().position.y)));}
  else if(lt(m.c(288.0),m.q(enemy().position.x))){enemy().parameters.values[0] = crt_sse2::bits(544.0);const bool subtract=ge(m.c(324.0),m.q(enemy().position.y));const auto value=rnd(500.0);enemy().parameters.values[1] = m.store(subtract?m.sub(m.q(enemy().position.y),m.mul(value,m.c(0.1))):m.add(m.mul(value,m.c(0.1)),m.q(enemy().position.y)));}
  else{const auto base=m.store(m.sub(m.q(enemy().position.x),m.c(60.0)));const auto value=rnd(1200.0);enemy().parameters.values[0] = m.store(m.add(m.mul(value,m.c(0.1)),m.q(base)));enemy().parameters.values[1] = gt(m.c(324.0),m.q(enemy().position.y))?crt_sse2::bits(-160.0):crt_sse2::bits(608.0);}
  auto value=rnd(100.0);enemy().parameters.values[2] = m.store(m.add(m.mul(value,m.c(0.1)),m.c(30.0)));value=rnd(100.0);enemy().parameters.values[3] = m.store(m.add(m.mul(value,m.c(0.1)),m.c(30.0)));
 }else if(frame()==140)services.retire_boss(2);else if(frame()==170){s.stage.scene=6;s.boss.enemy_prefix.transition.phase = 0;s.boss.enemy_prefix.transition.selection = 0;}
}
}
