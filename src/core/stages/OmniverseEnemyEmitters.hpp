#pragma once
#include "core/stages/OmniverseBehaviorEngine.hpp"
namespace kaikeidou::omniverse_behavior_detail {
inline void Engine::enemy143(){
 auto& b=enemies.enemies[index];b.position.x = m.store(m.add(m.q(b.position.x),m.q(b.velocity.x)));b.position.y = m.store(m.add(m.q(b.position.y),m.q(b.velocity.y)));if(remainder(b.age,45)!=40)return;
 emit({{11,2,{{0,0,0}},0,255,1,41},b.position.x,b.position.y,5,constant(0x6d2618),constant(0x6d1c18),0,0,0});
 const auto value=rnd(0x6d1c60);const auto angle=m.store(m.mul(value,m.c(0x6d1950)));
 emit({{10,3,{{0,0,0}},0,255,1,41},b.position.x,b.position.y,5,constant(0x6d2618),constant(0x6d1a98),angle,1,0});
}
inline void Engine::enemy144(){
 auto& b=enemies.enemies[index];ease(b.position.x,s.player.position.x,constant(0x6d1a90));ease(b.position.y,constant(0x6d1d50),constant(0x6d1a90));const auto previous=b.parameters.counters[1],limit=b.parameters.counters[0];b.parameters.counters[1] = b.parameters.counters[1]+1u;if(previous!=limit)return;
 emit({{2,2,{{0,0,0}},0,255,1,41},b.position.x,b.position.y,7,constant(0x6d2970),constant(0x6d1ad8),0,0,0});b.parameters.counters[1] = 0;if(signed_word(b.parameters.counters[0])>2)b.parameters.counters[0] = b.parameters.counters[0]-1u;
}
inline void Engine::enemy146_150(){
 auto& b=enemies.enemies[index];b.position.x = m.store(m.add(m.q(b.position.x),m.q(b.velocity.x)));
 if(gt(m.q(b.position.x),m.q(0))&&lt(m.q(b.position.x),m.c(0x6d1cb0))&&remainder(b.age,100)==0){
  if(behavior==146||behavior==147)emit({{35,1,{{0,0,0}},0,255,0,41},b.position.x,b.position.y,15,constant(0x6d2978),constant(behavior==146?0x6d1ad8:0x6d1d60),behavior==146?0:constant(0x6d27e0),0,0});
  else if(behavior==148){const auto value=rnd(0x6d1c60);const auto angle=m.store(m.mul(value,m.c(0x6d1950)));emit({{35,1,{{0,0,0}},0,255,0,41},b.position.x,b.position.y,7,constant(0x6d2970),constant(0x6d1ce0),angle,0,0});}
  else if(behavior==149){for(auto speed:{0x6d1ad0u,0x6d1948u,0x6d1b18u,0x6d1ad8u})emit({{35,1,{{0,0,0}},0,255,0,41},b.position.x,b.position.y,1,0,constant(speed),0,0,0});}
  else{for(auto angle:{0x6d2008u,0x6d2968u})emit({{35,1,{{0,0,0}},0,255,0,41},b.position.x,b.position.y,2,constant(0x6d1918),constant(0x6d1ce0),constant(angle),0,0});}
 }
 if(gt(m.q(b.position.x),m.c(0x6d19e8))||lt(m.q(b.position.x),m.c(0x6d19f0)))b.active = 0;
}
}
