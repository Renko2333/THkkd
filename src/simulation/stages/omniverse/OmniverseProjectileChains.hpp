#pragma once
#include "simulation/math/FloatBits.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/stages/omniverse/OmniverseBehaviorEngine.hpp"
namespace kaikeidou::omniverse_behavior_detail {
inline void Engine::projectile209(){
 auto& b=pool.bullets[index];b.values[7] = b.position.x;b.values[8] = b.position.y;b.values[9] = b.angle;const auto base=m.store(m.add(m.load(p().reals[0]),m.load(b.values[1])));auto value=sine(b.values[0]);b.angle = m.store(m.add(m.div(m.mul(m.mul(value,m.load(b.values[2])),m.load(b.speed)),m.load(b.values[3])),m.load(base)));
 if(signedWord(b.age)>=0){b.values[0] = m.store(m.add(m.div(m.mul(m.constant(0.2),m.load(b.speed)),m.load(b.values[3])),m.load(b.values[0])));value=cosine(b.angle);b.position.x = m.store(m.add(m.mul(value,m.load(b.speed)),m.load(b.position.x)));value=sine(b.angle);b.position.y = m.store(m.add(m.mul(value,m.load(b.speed)),m.load(b.position.y)));}
 if(lt(m.load(b.position.x),m.constant(-32.0)))b.position.x = m.store(m.add(m.load(b.position.x),m.constant(448.0)));else if(gt(m.load(b.position.x),m.constant(416.0)))b.position.x = m.store(m.sub(m.load(b.position.x),m.constant(448.0)));
 if(lt(m.load(b.position.y),m.constant(-32.0)))b.position.y = m.store(m.add(m.load(b.position.y),m.constant(512.0)));else if(gt(m.load(b.position.y),m.constant(480.0)))b.position.y = m.store(m.sub(m.load(b.position.y),m.constant(512.0)));
 if(static_cast<std::uint32_t>(signedRemainder(frame(),216))!=b.counters[0])return;
 const auto dx=m.store(m.sub(m.load(s.player.position.x),m.load(b.position.x))),dy=m.store(m.sub(m.load(s.player.position.y),m.load(b.position.y)));const auto angle=m.store(atan2(dy,dx));const auto slot=allocate(1,0,{{200,0,0}},0,1);if(slot==-1)return;auto& child=bullet(static_cast<std::uint32_t>(slot));child.position.x = b.position.x;child.position.y = b.position.y;child.behavior = ProjectileBehavior::Lilith;value=cosine(angle);child.velocity.x = m.store(value);value=sine(angle);child.velocity.y = m.store(value);child.speed = 0;child.values[0] = fp::bits(150.0);child.values[1] = fp::bits(2.0);
}
inline void Engine::projectile212(){
 auto& b=pool.bullets[index];auto value=sine(b.values[0]);b.angle = m.store(m.add(m.div(m.mul(m.mul(value,m.load(b.values[2])),m.load(b.speed)),m.load(b.values[3])),m.load(b.values[1])));b.values[0] = m.store(m.add(m.div(m.mul(m.constant(0.2),m.load(b.speed)),m.load(b.values[3])),m.load(b.values[0])));value=cosine(b.angle);b.position.x = m.store(m.add(m.mul(value,m.load(b.speed)),m.load(b.position.x)));value=sine(b.angle);b.position.y = m.store(m.add(m.mul(value,m.load(b.speed)),m.load(b.position.y)));clip(b,-32.0,416.0,-32.0,480.0);
}
}
