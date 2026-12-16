#pragma once
#include "simulation/math/Integer.hpp"
#include "simulation/math/CrtSse2Trig.hpp"
#include "simulation/math/Angles.hpp"
#include "simulation/stages/omniverse/OmniverseBehaviorEngine.hpp"
namespace kaikeidou::omniverse_behavior_detail {
inline void Engine::projectile197(){
 auto& b=pool.bullets[index];if(signedWord(b.age)<=120){ease(b.position.x,b.values[0],crt_sse2::bits(25.0));ease(b.position.y,b.values[1],crt_sse2::bits(25.0));return;}
 if(signedWord(b.age)<=220){if(signedRemainder(b.age,3)!=0)return;auto value=rnd(6283.0);const auto direction=m.store(m.mul(value,m.constant(0.001)));value=rnd(3000.0);const auto radius=m.store(m.add(m.mul(value,m.constant(0.01)),m.load(0x3ff0000000000000ull)));value=rnd(600.0);const auto angle=m.store(m.add(m.mul(value,m.constant(0.001)),m.constant(-1.8707963267949002)));value=rnd(149.0);const auto speed=m.store(m.add(m.mul(value,m.constant(0.001)),m.load(b.values[2])));const auto slot=allocate(10,0,{{b.color[0],b.color[1],b.color[2]}},0,1);if(slot==-1)return;auto& child=bullet(static_cast<std::uint32_t>(slot));value=cosine(direction);child.position.x = m.store(m.add(m.mul(value,m.load(radius)),m.load(b.position.x)));value=sine(direction);child.position.y = m.store(m.add(m.mul(value,m.load(radius)),m.load(b.position.y)));child.behavior = 198;child.angle = angle;value=cosine(angle);child.velocity.x = m.store(m.mul(value,m.load(speed)));value=sine(angle);child.velocity.y = m.store(m.mul(value,m.load(speed)));return;}
 if(signedWord(b.age)<250)return;if(b.age==250){const auto dx=m.store(m.sub(m.load(s.player.position.x),m.load(b.position.x))),dy=m.store(m.sub(m.load(s.player.position.y),m.load(b.position.y)));const auto angle=m.store(atan2(dy,dx));auto value=cosine(angle);b.velocity.x = m.store(value);value=sine(angle);b.velocity.y = m.store(value);}
 b.position.x = m.store(m.add(m.mul(m.load(b.velocity.x),m.load(b.values[3])),m.load(b.position.x)));b.position.y = m.store(m.add(m.mul(m.load(b.velocity.y),m.load(b.values[3])),m.load(b.position.y)));ease(b.values[3],crt_sse2::bits(0.5),crt_sse2::bits(50.0));clip(b,-32.0,416.0,-32.0,480.0);
}
inline void Engine::projectile207(){
 auto& b=pool.bullets[index];if(b.counters[0]==0){auto value=cosine(b.values[0]);b.position.x = m.store(m.add(m.mul(value,m.load(b.values[1])),m.constant(192.0)));value=sine(b.values[0]);b.position.y = m.store(m.add(m.mul(value,m.load(b.values[1])),m.constant(224.0)));if(!gt(m.load(b.values[1]),m.load(0)))return;b.values[1] = m.store(m.sub(m.load(b.values[1]),m.load(b.values[4])));ease(b.values[4],0x3ff0000000000000ull,crt_sse2::bits(100.0));if(!ge(m.load(0),m.load(b.values[1])))return;if(b.counters[1]==0){b.counters[0] = 1;b.values[1] = 0;return;}
  b.counters[0] = 2;if(b.counters[1]==1){const auto dx=m.store(m.sub(m.load(s.player.position.x),m.constant(192.0))),dy=m.store(m.sub(m.load(s.player.position.y),m.constant(224.0)));auto target=atan2(dy,dx);const auto angle=m.store(m.add(target,m.div(m.mul(m.integer(p().integers[0]),m.constant(angle::pi)),m.constant(5.0))));++p().integers[0];value=cosine(angle);b.velocity.x = m.store(m.mul(value,m.constant(1.5)));value=sine(angle);b.velocity.y = m.store(m.mul(value,m.constant(1.5)));b.color={255,255,0};}
  else{const auto dx=m.store(m.sub(m.load(s.player.position.x),m.constant(192.0))),dy=m.store(m.sub(m.load(s.player.position.y),m.constant(224.0)));const auto angle=m.store(atan2(dy,dx));value=cosine(angle);b.velocity.x = m.store(m.mul(value,m.constant(0.4)));value=sine(angle);b.velocity.y = m.store(m.mul(value,m.constant(0.4)));b.color={0,0,255};}
  b.position.x = crt_sse2::bits(192.0);b.position.y = crt_sse2::bits(224.0);return;
 }
 if(b.counters[0]==1){auto value=cosine(m.store(m.add(m.load(p().reals[0]),m.load(b.values[2]))));b.position.x = m.store(m.add(m.mul(value,m.load(b.values[1])),m.constant(192.0)));value=sine(m.store(m.add(m.load(p().reals[0]),m.load(b.values[2]))));b.position.y = m.store(m.add(m.mul(value,m.load(b.values[1])),m.constant(224.0)));b.values[1] = m.store(m.add(m.load(b.values[1]),m.constant(0.044)));return;}
 move(b,b.velocity.x,b.velocity.y);clip(b,-32.0,416.0,-32.0,480.0);
}
}
