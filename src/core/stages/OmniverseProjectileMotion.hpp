#pragma once
#include "core/math/CrtSse2Trig.hpp"
#include "simulation/math/Angles.hpp"
#include "core/stages/OmniverseBehaviorEngine.hpp"
namespace kaikeidou::omniverse_behavior_detail {
inline void Engine::projectile197(){
 auto& b=pool.bullets[index];if(signed_word(b.age)<=120){ease(b.position.x,b.values[0],crt_sse2::bits(25.0));ease(b.position.y,b.values[1],crt_sse2::bits(25.0));return;}
 if(signed_word(b.age)<=220){if(remainder(b.age,3)!=0)return;auto value=rnd(6283.0);const auto direction=m.store(m.mul(value,m.c(0.001)));value=rnd(3000.0);const auto radius=m.store(m.add(m.mul(value,m.c(0.01)),m.q(0x3ff0000000000000ull)));value=rnd(600.0);const auto angle=m.store(m.add(m.mul(value,m.c(0.001)),m.c(-1.8707963267949002)));value=rnd(149.0);const auto speed=m.store(m.add(m.mul(value,m.c(0.001)),m.q(b.values[2])));const auto slot=allocate(10,0,{{b.color[0],b.color[1],b.color[2]}},0,1);if(slot==-1)return;auto& child=bullet(static_cast<std::uint32_t>(slot));value=cosine(direction);child.position.x = m.store(m.add(m.mul(value,m.q(radius)),m.q(b.position.x)));value=sine(direction);child.position.y = m.store(m.add(m.mul(value,m.q(radius)),m.q(b.position.y)));child.behavior = 198;child.angle = angle;value=cosine(angle);child.velocity.x = m.store(m.mul(value,m.q(speed)));value=sine(angle);child.velocity.y = m.store(m.mul(value,m.q(speed)));return;}
 if(signed_word(b.age)<250)return;if(b.age==250){const auto dx=m.store(m.sub(m.q(s.player.position.x),m.q(b.position.x))),dy=m.store(m.sub(m.q(s.player.position.y),m.q(b.position.y)));const auto angle=m.store(atan2(dy,dx));auto value=cosine(angle);b.velocity.x = m.store(value);value=sine(angle);b.velocity.y = m.store(value);}
 b.position.x = m.store(m.add(m.mul(m.q(b.velocity.x),m.q(b.values[3])),m.q(b.position.x)));b.position.y = m.store(m.add(m.mul(m.q(b.velocity.y),m.q(b.values[3])),m.q(b.position.y)));ease(b.values[3],crt_sse2::bits(0.5),crt_sse2::bits(50.0));clip(b,-32.0,416.0,-32.0,480.0);
}
inline void Engine::projectile207(){
 auto& b=pool.bullets[index];if(b.counters[0]==0){auto value=cosine(b.values[0]);b.position.x = m.store(m.add(m.mul(value,m.q(b.values[1])),m.c(192.0)));value=sine(b.values[0]);b.position.y = m.store(m.add(m.mul(value,m.q(b.values[1])),m.c(224.0)));if(!gt(m.q(b.values[1]),m.q(0)))return;b.values[1] = m.store(m.sub(m.q(b.values[1]),m.q(b.values[4])));ease(b.values[4],0x3ff0000000000000ull,crt_sse2::bits(100.0));if(!ge(m.q(0),m.q(b.values[1])))return;if(b.counters[1]==0){b.counters[0] = 1;b.values[1] = 0;return;}
  b.counters[0] = 2;if(b.counters[1]==1){const auto dx=m.store(m.sub(m.q(s.player.position.x),m.c(192.0))),dy=m.store(m.sub(m.q(s.player.position.y),m.c(224.0)));auto target=atan2(dy,dx);const auto angle=m.store(m.add(target,m.div(m.mul(m.i(p().integers[0]),m.c(angle::pi)),m.c(5.0))));++p().integers[0];value=cosine(angle);b.velocity.x = m.store(m.mul(value,m.c(1.5)));value=sine(angle);b.velocity.y = m.store(m.mul(value,m.c(1.5)));b.color={255,255,0};}
  else{const auto dx=m.store(m.sub(m.q(s.player.position.x),m.c(192.0))),dy=m.store(m.sub(m.q(s.player.position.y),m.c(224.0)));const auto angle=m.store(atan2(dy,dx));value=cosine(angle);b.velocity.x = m.store(m.mul(value,m.c(0.4)));value=sine(angle);b.velocity.y = m.store(m.mul(value,m.c(0.4)));b.color={0,0,255};}
  b.position.x = crt_sse2::bits(192.0);b.position.y = crt_sse2::bits(224.0);return;
 }
 if(b.counters[0]==1){auto value=cosine(m.store(m.add(m.q(p().reals[0]),m.q(b.values[2]))));b.position.x = m.store(m.add(m.mul(value,m.q(b.values[1])),m.c(192.0)));value=sine(m.store(m.add(m.q(p().reals[0]),m.q(b.values[2]))));b.position.y = m.store(m.add(m.mul(value,m.q(b.values[1])),m.c(224.0)));b.values[1] = m.store(m.add(m.q(b.values[1]),m.c(0.044)));return;}
 move(b,b.velocity.x,b.velocity.y);clip(b,-32.0,416.0,-32.0,480.0);
}
}
