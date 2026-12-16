#pragma once
#include "simulation/math/CrtSse2Trig.hpp"
#include "simulation/stages/omniverse/OmniverseBehaviorEngine.hpp"
#include "simulation/stages/omniverse/OmniverseBehaviorCollision.hpp"
namespace kaikeidou::omniverse_behavior_detail {
inline void Engine::projectile213(){
 auto& b=pool.bullets[index];move(b,b.velocity.x,b.velocity.y);
 for(std::uint32_t i=1;i<80;++i){auto& e=enemy(i);if(e.active!=1)continue;if(omniverse_behavior_overlap(b.position.x,b.position.y,e.position.x,e.position.y,crt_sse2::bits(32.0),crt_sse2::bits(16.0),m.precision)){e.hp = 0;e.drops = 0;actions.defeatEnemy(i);}}
 if(gt(m.load(b.position.y),m.constant(448.0))||lt(m.load(b.position.y),m.load(0))||gt(m.load(b.position.x),m.constant(384.0))||lt(m.load(b.position.x),m.load(0))){b.velocity.x = 0;b.velocity.y = 0;}
}
inline void Engine::projectile225(){
 auto& b=pool.bullets[index];auto value=sine(b.values[6]);const auto radius=m.store(m.add(m.mul(value,m.constant(30.0)),m.load(b.values[4])));
 value=sine(b.values[3]);const auto dx=m.store(m.sub(m.add(m.mul(value,m.load(radius)),m.load(s.player.position.x)),m.load(b.position.x)));
 value=cosine(b.values[3]);const auto dy=m.store(m.sub(m.add(m.mul(value,m.load(radius)),m.load(s.player.position.y)),m.load(b.position.y)));
 const auto angle=m.store(atan2(dy,dx));value=sine(b.values[0]);const auto first=m.store(m.add(m.mul(value,m.constant(0.23)),m.constant(0.5)));
 value=sine(b.values[1]);const auto speed=m.store(m.add(m.add(m.mul(value,m.constant(0.18)),m.load(first)),m.load(b.values[8])));
 value=cosine(angle);b.position.x = m.store(m.add(m.mul(value,m.load(speed)),m.load(b.position.x)));value=sine(angle);b.position.y = m.store(m.add(m.mul(value,m.load(speed)),m.load(b.position.y)));
 b.values[0] = m.store(m.add(m.load(b.values[0]),m.load(b.values[2])));b.values[1] = m.store(m.add(m.load(b.values[1]),m.constant(0.0081)));b.values[3] = m.store(m.add(m.load(b.values[3]),m.load(b.values[5])));b.values[6] = m.store(m.add(m.load(b.values[6]),m.load(b.values[7])));b.values[8] = m.store(m.mul(m.load(b.values[8]),m.constant(0.98)));if(b.age==b.counters[0])b.state = 0;
}
}
