#pragma once
#include "simulation/math/FloatBits.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/math/Angles.hpp"
#include "simulation/stages/omniverse/OmniverseBehaviorEngine.hpp"
namespace kaikeidou::omniverse_behavior_detail {
inline void Engine::projectile194(){
 auto& b=pool.bullets[index];if(signedWord(b.age)<=49){ease(b.position.x,b.values[0],fp::bits(15.0));ease(b.position.y,b.values[1],fp::bits(15.0));}
 else{
  if(b.age==50){b.color={255,0,0};const auto dx=m.store(m.sub(m.load(s.player.position.x),m.load(b.position.x))),dy=m.store(m.sub(m.load(s.player.position.y),m.load(b.position.y)));b.values[3] = m.store(atan2(dy,dx));auto value=cosine(b.values[3]);b.values[4] = m.store(value);value=sine(b.values[3]);b.values[5] = m.store(value);}
  b.position.x = m.store(m.add(m.mul(m.load(b.values[4]),m.load(b.values[2])),m.load(b.position.x)));b.position.y = m.store(m.add(m.mul(m.load(b.values[5]),m.load(b.values[2])),m.load(b.position.y)));ease(b.values[2],fp::bits(6.0),fp::bits(20.0));
  if(static_cast<std::uint32_t>(signedRemainder(b.age,4))==b.counters[0]){const auto slot=allocate(9,0,{{0,0,255}},2,1);if(slot!=-1){auto& child=bullet(static_cast<std::uint32_t>(slot));child.position.x = b.position.x;child.position.y = b.position.y;child.behavior = ProjectileBehavior::SlumberBurst;child.values[0] = b.values[4];child.values[1] = b.values[5];child.age = b.age;}}
 }clip(b,-32.0,416.0,-32.0,480.0);
}
inline void Engine::projectile195(){
 auto& b=pool.bullets[index];if(signedWord(b.age)>=signedWord(600u-p().integers[0])){
  if(b.age==600u-p().integers[0])b.color={255,0,255};
  b.position.x = m.store(m.sub(m.load(b.position.x),m.mul(m.load(b.values[0]),m.constant(6.0))));b.position.y = m.store(m.sub(m.load(b.position.y),m.mul(m.load(b.values[1]),m.constant(6.0))));
  if(ge(m.load(b.values[1]),m.load(0))){if(lt(m.load(b.position.y),m.constant(-16.0)))b.state = 0;}else if(gt(m.load(b.position.y),m.constant(464.0)))b.state = 0;
  if(ge(m.load(b.values[0]),m.load(0))){if(lt(m.load(b.position.x),m.constant(-16.0)))b.state = 0;}else if(gt(m.load(b.position.x),m.constant(400.0)))b.state = 0;
 }else if(signedWord(b.age)>=350){if(b.age==350)b.color={0,255,255};b.position.x = m.store(m.add(m.mul(m.load(b.values[0]),m.constant(6.0)),m.load(b.position.x)));b.position.y = m.store(m.add(m.mul(m.load(b.values[1]),m.constant(6.0)),m.load(b.position.y)));}
}
inline void Engine::projectile199_201(){
    const auto behavior=pool.bullets[index].behavior;
 auto& b=pool.bullets[index];auto value=cosine(b.values[0]);if(behavior == ProjectileBehavior::CreationSecond)value=cosine(m.store(m.add(m.mul(value,m.load(b.values[4])),m.constant(angle::halfPi))));b.position.x = m.store(m.add(m.mul(value,behavior == ProjectileBehavior::CreationThird?m.constant(200.0):m.load(b.values[1])),m.constant(192.0)));
 if(behavior == ProjectileBehavior::CreationThird)b.position.y = m.store(m.add(m.constant(50.0),m.load(b.values[1])));else{if(behavior == ProjectileBehavior::CreationSecond){value=cosine(b.values[0]);value=sine(m.store(m.add(m.mul(value,m.load(b.values[4])),m.constant(angle::halfPi))));}else value=sine(b.values[0]);b.position.y = m.store(m.add(m.mul(value,m.load(b.values[1])),m.constant(50.0)));}
 if(signedWord(b.age)>=210){auto change=m.mul(m.mul(m.load(b.values[2]),m.constant(behavior == ProjectileBehavior::CreationFirst?3.1:behavior == ProjectileBehavior::CreationSecond?2.5:2.85)),m.integer(b.counters[0]));b.angle = m.store(behavior == ProjectileBehavior::CreationFirst?m.sub(m.load(b.angle),change):m.add(change,m.load(b.angle)));change=m.mul(m.integer(b.counters[0]),m.load(b.values[2]));b.values[0] = m.store(behavior == ProjectileBehavior::CreationFirst?m.sub(m.load(b.values[0]),change):m.add(change,m.load(b.values[0])));ease(b.values[2],behavior == ProjectileBehavior::CreationFirst?b.values[4]:fp::bits(behavior == ProjectileBehavior::CreationSecond?0.013:0.022),fp::bits(100.0));
  const auto slot=allocate(9,0,behavior == ProjectileBehavior::CreationFirst?std::array<std::uint32_t,3>{{0,255,0}}:behavior == ProjectileBehavior::CreationSecond?std::array<std::uint32_t,3>{{0,0,255}}:std::array<std::uint32_t,3>{{255,0,0}},2,1);
  if(slot!=-1){auto& child=bullet(static_cast<std::uint32_t>(slot));value=cosine(b.angle);child.position.x = m.store(m.add(m.mul(value,m.constant(48.0)),m.load(b.position.x)));value=sine(b.angle);child.position.y = m.store(m.add(m.mul(value,m.constant(48.0)),m.load(b.position.y)));child.behavior = ProjectileBehavior::TimedShard;child.counters[0] = signedRemainder(b.age,21)==0?200u:behavior == ProjectileBehavior::CreationFirst?60u:40u;}
 }if(gt(m.load(b.values[3]),m.load(b.values[1])))b.values[1] = m.store(m.add(m.load(b.values[1]),m.constant(2.0)));
}
}
