#pragma once
#include "simulation/math/Integer.hpp"
#include "simulation/math/CrtSse2Trig.hpp"
#include "simulation/stages/omniverse/OmniverseBehaviorEngine.hpp"
namespace kaikeidou::omniverse_behavior_detail {
inline void Engine::enemy143(){
 auto& b=enemies.enemies[index];b.position.x = m.store(m.add(m.load(b.position.x),m.load(b.velocity.x)));b.position.y = m.store(m.add(m.load(b.position.y),m.load(b.velocity.y)));if(signedRemainder(b.age,45)!=40)return;
 emit({{11,2,{{0,0,0}},0,255,1,41},b.position.x,b.position.y,5,crt_sse2::bits(1.2566370614359201),crt_sse2::bits(4.0),0,0,0});
 const auto value=rnd(6283.0);const auto angle=m.store(m.mul(value,m.constant(0.001)));
 emit({{10,3,{{0,0,0}},0,255,1,41},b.position.x,b.position.y,5,crt_sse2::bits(1.2566370614359201),crt_sse2::bits(2.9),angle,1,0});
}
inline void Engine::enemy144(){
 auto& b=enemies.enemies[index];ease(b.position.x,s.player.position.x,crt_sse2::bits(80.0));ease(b.position.y,crt_sse2::bits(70.0),crt_sse2::bits(80.0));const auto previous=b.parameters.counters[1],limit=b.parameters.counters[0];b.parameters.counters[1] = b.parameters.counters[1]+1u;if(previous!=limit)return;
 emit({{2,2,{{0,0,0}},0,255,1,41},b.position.x,b.position.y,7,crt_sse2::bits(0.8975979010256572),crt_sse2::bits(3.0),0,0,0});b.parameters.counters[1] = 0;if(signedWord(b.parameters.counters[0])>2)b.parameters.counters[0] = b.parameters.counters[0]-1u;
}
inline void Engine::enemy146_150(){
 auto& b=enemies.enemies[index];b.position.x = m.store(m.add(m.load(b.position.x),m.load(b.velocity.x)));
 if(gt(m.load(b.position.x),m.load(0))&&lt(m.load(b.position.x),m.constant(384.0))&&signedRemainder(b.age,100)==0){
  if(behavior==146||behavior==147)emit({{35,1,{{0,0,0}},0,255,0,41},b.position.x,b.position.y,15,crt_sse2::bits(0.41887902047864),crt_sse2::bits(behavior==146?3.0:3.3),behavior==146?0:crt_sse2::bits(0.4487989505128286),0,0});
  else if(behavior==148){const auto value=rnd(6283.0);const auto angle=m.store(m.mul(value,m.constant(0.001)));emit({{35,1,{{0,0,0}},0,255,0,41},b.position.x,b.position.y,7,crt_sse2::bits(0.8975979010256572),crt_sse2::bits(2.8),angle,0,0});}
  else if(behavior==149){for(auto speed:{1.5,2.0,2.5,3.0})emit({{35,1,{{0,0,0}},0,255,0,41},b.position.x,b.position.y,1,0,crt_sse2::bits(speed),0,0,0});}
  else{for(auto angle:{0.15,-0.15})emit({{35,1,{{0,0,0}},0,255,0,41},b.position.x,b.position.y,2,crt_sse2::bits(0.05),crt_sse2::bits(2.8),crt_sse2::bits(angle),0,0});}
 }
 if(gt(m.load(b.position.x),m.constant(404.0))||lt(m.load(b.position.x),m.constant(-20.0)))b.active = 0;
}
}
