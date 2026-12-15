#pragma once
#include "core/stages/OmniverseBehaviorEngine.hpp"
namespace kaikeidou::omniverse_behavior_detail {
inline void Engine::projectile209(){
 auto& b=pool.bullets[index];b.values[7] = b.position.x;b.values[8] = b.position.y;b.values[9] = b.angle;const auto base=m.store(m.add(m.q(p().reals[0]),m.q(b.values[1])));auto value=sine(b.values[0]);b.angle = m.store(m.add(m.div(m.mul(m.mul(value,m.q(b.values[2])),m.q(b.speed)),m.q(b.values[3])),m.q(base)));
 if(signed_word(b.age)>=0){b.values[0] = m.store(m.add(m.div(m.mul(m.c(0x6d1900),m.q(b.speed)),m.q(b.values[3])),m.q(b.values[0])));value=cosine(b.angle);b.position.x = m.store(m.add(m.mul(value,m.q(b.speed)),m.q(b.position.x)));value=sine(b.angle);b.position.y = m.store(m.add(m.mul(value,m.q(b.speed)),m.q(b.position.y)));}
 if(lt(m.q(b.position.x),m.c(0x6d1840)))b.position.x = m.store(m.add(m.q(b.position.x),m.c(0x6d19a0)));else if(gt(m.q(b.position.x),m.c(0x6d1a38)))b.position.x = m.store(m.sub(m.q(b.position.x),m.c(0x6d19a0)));
 if(lt(m.q(b.position.y),m.c(0x6d1840)))b.position.y = m.store(m.add(m.q(b.position.y),m.c(0x6d1998)));else if(gt(m.q(b.position.y),m.c(0x6d18c8)))b.position.y = m.store(m.sub(m.q(b.position.y),m.c(0x6d1998)));
 if(static_cast<std::uint32_t>(remainder(frame(),216))!=b.counters[0])return;
 const auto dx=m.store(m.sub(m.q(s.player.position.x),m.q(b.position.x))),dy=m.store(m.sub(m.q(s.player.position.y),m.q(b.position.y)));const auto angle=m.store(atan2(dy,dx));const auto slot=allocate(1,0,{{200,0,0}},0,1);if(slot==-1)return;auto& child=bullet(static_cast<std::uint32_t>(slot));child.position.x = b.position.x;child.position.y = b.position.y;child.behavior = 211;value=cosine(angle);child.velocity.x = m.store(value);value=sine(angle);child.velocity.y = m.store(value);child.speed = 0;child.values[0] = constant(0x6d1cc0);child.values[1] = constant(0x6d1948);
}
inline void Engine::projectile212(){
 auto& b=pool.bullets[index];auto value=sine(b.values[0]);b.angle = m.store(m.add(m.div(m.mul(m.mul(value,m.q(b.values[2])),m.q(b.speed)),m.q(b.values[3])),m.q(b.values[1])));b.values[0] = m.store(m.add(m.div(m.mul(m.c(0x6d1900),m.q(b.speed)),m.q(b.values[3])),m.q(b.values[0])));value=cosine(b.angle);b.position.x = m.store(m.add(m.mul(value,m.q(b.speed)),m.q(b.position.x)));value=sine(b.angle);b.position.y = m.store(m.add(m.mul(value,m.q(b.speed)),m.q(b.position.y)));clip(b,0x6d1840,0x6d1a38,0x6d1840,0x6d18c8);
}
}
