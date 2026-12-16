#pragma once
#include "simulation/math/FloatBits.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/stages/omniverse/OmniverseBehaviorEngine.hpp"
namespace kaikeidou::omniverse_behavior_detail {
inline void Engine::enemy143(){
 auto& b=enemies.enemies[index];b.position.x = m.store(m.add(m.load(b.position.x),m.load(b.velocity.x)));b.position.y = m.store(m.add(m.load(b.position.y),m.load(b.velocity.y)));if(signedRemainder(b.age,45)!=40)return;
 emit({{11,2,{{0,0,0}},0,255,1,41},b.position.x,b.position.y,5,fp::bits(1.2566370614359201),fp::bits(4.0),0,0,LaunchPattern::Straight});
 const auto value=rnd(6283.0);const auto angle=m.store(m.mul(value,m.constant(0.001)));
 emit({{10,3,{{0,0,0}},0,255,1,41},b.position.x,b.position.y,5,fp::bits(1.2566370614359201),fp::bits(2.9),angle,1,LaunchPattern::Straight});
}
inline void Engine::enemy144(){
 auto& b=enemies.enemies[index];ease(b.position.x,s.player.position.x,fp::bits(80.0));ease(b.position.y,fp::bits(70.0),fp::bits(80.0));const auto previous=b.parameters.counters[1],limit=b.parameters.counters[0];b.parameters.counters[1] = b.parameters.counters[1]+1u;if(previous!=limit)return;
 emit({{2,2,{{0,0,0}},0,255,1,41},b.position.x,b.position.y,7,fp::bits(0.8975979010256572),fp::bits(3.0),0,0,LaunchPattern::Straight});b.parameters.counters[1] = 0;if(signedWord(b.parameters.counters[0])>2)b.parameters.counters[0] = b.parameters.counters[0]-1u;
}
inline void Engine::enemy146_150(){
 auto& b=enemies.enemies[index];b.position.x = m.store(m.add(m.load(b.position.x),m.load(b.velocity.x)));
 if(gt(m.load(b.position.x),m.load(0))&&lt(m.load(b.position.x),m.constant(384.0))&&signedRemainder(b.age,100)==0){
  if(enemies.enemies[index].behavior == EnemyBehavior::LightRing||enemies.enemies[index].behavior == EnemyBehavior::LightOffsetRing)emit({{35,1,{{0,0,0}},0,255,0,41},b.position.x,b.position.y,15,fp::bits(0.41887902047864),fp::bits(enemies.enemies[index].behavior == EnemyBehavior::LightRing?3.0:3.3),enemies.enemies[index].behavior == EnemyBehavior::LightRing?0:fp::bits(0.4487989505128286),0,LaunchPattern::Straight});
  else if(enemies.enemies[index].behavior == EnemyBehavior::LightRandomRing){const auto value=rnd(6283.0);const auto angle=m.store(m.mul(value,m.constant(0.001)));emit({{35,1,{{0,0,0}},0,255,0,41},b.position.x,b.position.y,7,fp::bits(0.8975979010256572),fp::bits(2.8),angle,0,LaunchPattern::Straight});}
  else if(enemies.enemies[index].behavior == EnemyBehavior::LightStream){for(auto speed:{1.5,2.0,2.5,3.0})emit({{35,1,{{0,0,0}},0,255,0,41},b.position.x,b.position.y,1,0,fp::bits(speed),0,0,LaunchPattern::Straight});}
  else{for(auto angle:{0.15,-0.15})emit({{35,1,{{0,0,0}},0,255,0,41},b.position.x,b.position.y,2,fp::bits(0.05),fp::bits(2.8),fp::bits(angle),0,LaunchPattern::Straight});}
 }
 if(gt(m.load(b.position.x),m.constant(404.0))||lt(m.load(b.position.x),m.constant(-20.0)))b.active = 0;
}
}
