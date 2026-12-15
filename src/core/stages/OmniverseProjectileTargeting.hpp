#pragma once
#include "core/math/CrtSse2Trig.hpp"
#include "core/stages/OmniverseBehaviorEngine.hpp"
#include "core/stages/OmniverseBehaviorCollision.hpp"
namespace kaikeidou::omniverse_behavior_detail {
inline void Engine::projectile213(){
 auto& b=pool.bullets[index];move(b,b.velocity.x,b.velocity.y);
 for(std::uint32_t i=1;i<80;++i){auto& e=enemy(i);if(e.active!=1)continue;if(omniverse_behavior_overlap(b.position.x,b.position.y,e.position.x,e.position.y,crt_sse2::bits(32.0),crt_sse2::bits(16.0),m.precision)){e.hp = 0;e.drops = 0;services.kill_enemy(i);}}
 if(gt(m.q(b.position.y),m.c(448.0))||lt(m.q(b.position.y),m.q(0))||gt(m.q(b.position.x),m.c(384.0))||lt(m.q(b.position.x),m.q(0))){b.velocity.x = 0;b.velocity.y = 0;}
}
inline void Engine::projectile225(){
 auto& b=pool.bullets[index];auto value=sine(b.values[6]);const auto radius=m.store(m.add(m.mul(value,m.c(30.0)),m.q(b.values[4])));
 value=sine(b.values[3]);const auto dx=m.store(m.sub(m.add(m.mul(value,m.q(radius)),m.q(s.player.position.x)),m.q(b.position.x)));
 value=cosine(b.values[3]);const auto dy=m.store(m.sub(m.add(m.mul(value,m.q(radius)),m.q(s.player.position.y)),m.q(b.position.y)));
 const auto angle=m.store(atan2(dy,dx));value=sine(b.values[0]);const auto first=m.store(m.add(m.mul(value,m.c(0.23)),m.c(0.5)));
 value=sine(b.values[1]);const auto speed=m.store(m.add(m.add(m.mul(value,m.c(0.18)),m.q(first)),m.q(b.values[8])));
 value=cosine(angle);b.position.x = m.store(m.add(m.mul(value,m.q(speed)),m.q(b.position.x)));value=sine(angle);b.position.y = m.store(m.add(m.mul(value,m.q(speed)),m.q(b.position.y)));
 b.values[0] = m.store(m.add(m.q(b.values[0]),m.q(b.values[2])));b.values[1] = m.store(m.add(m.q(b.values[1]),m.c(0.0081)));b.values[3] = m.store(m.add(m.q(b.values[3]),m.q(b.values[5])));b.values[6] = m.store(m.add(m.q(b.values[6]),m.q(b.values[7])));b.values[8] = m.store(m.mul(m.q(b.values[8]),m.c(0.98)));if(b.age==b.counters[0])b.state = 0;
}
}
