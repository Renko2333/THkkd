#pragma once
#include "core/stages/OmniverseBehaviorEngine.hpp"
namespace kaikeidou::omniverse_behavior_detail {
inline void Engine::projectile214(){
 auto& b=pool.bullets[index];const bool left=b.counters[0]!=0;const bool hit=left?le(m.q(b.position.x),m.c(0x6d1a40)):ge(m.q(b.position.x),m.c(0x6d2160));
 if(!hit){auto value=cosine(b.values[0]);b.position.x = m.store(m.add(m.mul(value,m.q(b.speed)),m.q(b.position.x)));value=sine(b.values[0]);b.position.y = m.store(m.add(m.mul(value,m.q(b.speed)),m.q(b.position.y)));b.speed = m.store(m.add(m.q(b.speed),m.q(b.values[1])));b.values[1] = m.store(m.add(m.q(b.values[1]),m.c(0x6d1a08)));return;}
 b.position.x = constant(left?0x6d1a40:0x6d2160);b.counters[0] = left?0u:1u;const auto dx=m.store(m.sub(m.c(left?0x6d2160:0x6d1a40),m.q(b.position.x)));auto value=rnd(0x6d1f20);const auto dy=m.store(m.sub(m.sub(m.c(0x6d19f8),m.mul(value,m.c(0x6d1960))),m.q(b.position.y)));b.values[0] = m.store(atan2(dy,dx));b.speed = s.boss.extra_reals[0];b.values[1] = 0;
 for(unsigned i=0;i<26;++i){const auto red=random_integer(100);const auto blue=red+random_integer(35)+120u;const auto green=red+random_integer(90)+30u;const auto slot=allocate(0,0,{{red,green,blue}},0,0);if(slot==-1)continue;auto& child=bullet(static_cast<std::uint32_t>(slot));value=rnd(0x6d1c60);const auto direction=m.store(m.mul(value,m.c(0x6d1950)));value=rnd(0x6d2188);const auto radius=m.store(m.mul(value,m.c(0x6a7708)));value=rnd(0x6d1c60);const auto angle=m.store(m.mul(value,m.c(0x6d1950)));value=rnd(0x6d1cc0);const auto speed=m.store(m.add(m.mul(value,m.c(0x6a7708)),m.q(0x3ff0000000000000ull)));
  value=cosine(direction);child.position.x = m.store(m.add(m.mul(value,m.q(radius)),m.q(b.position.x)));value=sine(direction);child.position.y = m.store(m.add(m.mul(value,m.q(radius)),m.q(b.position.y)));child.behavior = 215;child.speed = 0;value=cosine(angle);child.values[0] = m.store(m.mul(value,m.q(speed)));value=sine(angle);child.values[1] = m.store(m.add(m.mul(value,m.q(speed)),m.c(0x6d2660)));value=rnd(0x6b25b8);child.values[2] = m.store(m.sub(m.c(0x6d22a0),m.mul(value,m.c(0x6d1950))));child.values[3] = constant(0x6d1940);value=rnd(0x6b25b8);child.values[4] = m.store(m.sub(m.c(0x6d2340),m.mul(value,m.c(0x6d1950))));
 }
 if(s.shake.active==0)set_effect_screen_shake(s.shake,6,12);
}
}
