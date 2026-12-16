#pragma once
#include "simulation/effects/EffectUpdate.hpp"
#include "simulation/math/FloatBits.hpp"
#include "simulation/stages/omniverse/OmniverseBehaviorEngine.hpp"
namespace kaikeidou::omniverse_behavior_detail {
inline void Engine::projectile214(){
 auto& b=pool.bullets[index];const bool left=b.counters[0]!=0;const bool hit=left?le(m.load(b.position.x),m.constant(20.0)):ge(m.load(b.position.x),m.constant(364.0));
 if(!hit){auto value=cosine(b.values[0]);b.position.x = m.store(m.add(m.mul(value,m.load(b.speed)),m.load(b.position.x)));value=sine(b.values[0]);b.position.y = m.store(m.add(m.mul(value,m.load(b.speed)),m.load(b.position.y)));b.speed = m.store(m.add(m.load(b.speed),m.load(b.values[1])));b.values[1] = m.store(m.add(m.load(b.values[1]),m.constant(0.02)));return;}
 b.position.x = fp::bits(left?20.0:364.0);b.counters[0] = left?0u:1u;const auto dx=m.store(m.sub(m.constant(left?364.0:20.0),m.load(b.position.x)));auto value=rnd(1200.0);const auto dy=m.store(m.sub(m.sub(m.constant(468.0),m.mul(value,m.constant(0.1))),m.load(b.position.y)));b.values[0] = m.store(atan2(dy,dx));b.speed = s.stage.reals[2];b.values[1] = 0;
 for(unsigned i=0;i<26;++i){const auto red=random_integer(100);const auto blue=red+random_integer(35)+120u;const auto green=red+random_integer(90)+30u;const auto slot=allocate(0,0,{{red,green,blue}},0,0);if(slot==-1)continue;auto& child=bullet(static_cast<std::uint32_t>(slot));value=rnd(6283.0);const auto direction=m.store(m.mul(value,m.constant(0.001)));value=rnd(4000.0);const auto radius=m.store(m.mul(value,m.constant(0.01)));value=rnd(6283.0);const auto angle=m.store(m.mul(value,m.constant(0.001)));value=rnd(150.0);const auto speed=m.store(m.add(m.mul(value,m.constant(0.01)),m.constant(1.0)));
  value=cosine(direction);child.position.x = m.store(m.add(m.mul(value,m.load(radius)),m.load(b.position.x)));value=sine(direction);child.position.y = m.store(m.add(m.mul(value,m.load(radius)),m.load(b.position.y)));child.behavior = ProjectileBehavior::SaltShard;child.speed = 0;value=cosine(angle);child.values[0] = m.store(m.mul(value,m.load(speed)));value=sine(angle);child.values[1] = m.store(m.add(m.mul(value,m.load(speed)),m.constant(2.2)));value=rnd(100.0);child.values[2] = m.store(m.sub(m.constant(-0.1),m.mul(value,m.constant(0.001))));child.values[3] = fp::bits(0.98);value=rnd(100.0);child.values[4] = m.store(m.sub(m.constant(-0.95),m.mul(value,m.constant(0.001))));
 }
 if(s.shake.active==0)set_effect_screen_shake(s.shake,6,12);
}
}
