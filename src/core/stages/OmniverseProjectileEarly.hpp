#pragma once
#include "core/stages/OmniverseBehaviorEngine.hpp"
namespace kaikeidou::omniverse_behavior_detail {
inline void Engine::projectile194(){
 auto& b=pool.bullets[index];if(signed_word(b.age)<=49){ease(b.position.x,b.values[0],constant(0x6d1ba8));ease(b.position.y,b.values[1],constant(0x6d1ba8));}
 else{
  if(b.age==50){b.color={255,0,0};const auto dx=m.store(m.sub(m.q(s.player.position.x),m.q(b.position.x))),dy=m.store(m.sub(m.q(s.player.position.y),m.q(b.position.y)));b.values[3] = m.store(atan2(dy,dx));auto value=cosine(b.values[3]);b.values[4] = m.store(value);value=sine(b.values[3]);b.values[5] = m.store(value);}
  b.position.x = m.store(m.add(m.mul(m.q(b.values[4]),m.q(b.values[2])),m.q(b.position.x)));b.position.y = m.store(m.add(m.mul(m.q(b.values[5]),m.q(b.values[2])),m.q(b.position.y)));ease(b.values[2],constant(0x6d1908),constant(0x6d1a40));
  if(static_cast<std::uint32_t>(remainder(b.age,4))==b.counters[0]){const auto slot=allocate(9,0,{{0,0,255}},2,1);if(slot!=-1){auto& child=bullet(static_cast<std::uint32_t>(slot));child.position.x = b.position.x;child.position.y = b.position.y;child.behavior = 195;child.values[0] = b.values[4];child.values[1] = b.values[5];child.age = b.age;}}
 }clip(b,0x6d1840,0x6d1a38,0x6d1840,0x6d18c8);
}
inline void Engine::projectile195(){
 auto& b=pool.bullets[index];if(signed_word(b.age)>=signed_word(600u-p().integers[0])){
  if(b.age==600u-p().integers[0])b.color={255,0,255};
  b.position.x = m.store(m.sub(m.q(b.position.x),m.mul(m.q(b.values[0]),m.c(0x6d1908))));b.position.y = m.store(m.sub(m.q(b.position.y),m.mul(m.q(b.values[1]),m.c(0x6d1908))));
  if(ge(m.q(b.values[1]),m.q(0))){if(lt(m.q(b.position.y),m.c(0x6d1a80)))b.state = 0;}else if(gt(m.q(b.position.y),m.c(0x6d1a68)))b.state = 0;
  if(ge(m.q(b.values[0]),m.q(0))){if(lt(m.q(b.position.x),m.c(0x6d1a80)))b.state = 0;}else if(gt(m.q(b.position.x),m.c(0x6d1a78)))b.state = 0;
 }else if(signed_word(b.age)>=350){if(b.age==350)b.color={0,255,255};b.position.x = m.store(m.add(m.mul(m.q(b.values[0]),m.c(0x6d1908)),m.q(b.position.x)));b.position.y = m.store(m.add(m.mul(m.q(b.values[1]),m.c(0x6d1908)),m.q(b.position.y)));}
}
inline void Engine::projectile199_201(){
 auto& b=pool.bullets[index];auto value=cosine(b.values[0]);if(behavior==200)value=cosine(m.store(m.add(m.mul(value,m.q(b.values[4])),m.c(0x6d1b60))));b.position.x = m.store(m.add(m.mul(value,behavior==201?m.c(0x6d1ab0):m.q(b.values[1])),m.c(0x6d1a60)));
 if(behavior==201)b.position.y = m.store(m.add(m.c(0x6d1a88),m.q(b.values[1])));else{if(behavior==200){value=cosine(b.values[0]);value=sine(m.store(m.add(m.mul(value,m.q(b.values[4])),m.c(0x6d1b60))));}else value=sine(b.values[0]);b.position.y = m.store(m.add(m.mul(value,m.q(b.values[1])),m.c(0x6d1a88)));}
 if(signed_word(b.age)>=210){auto change=m.mul(m.mul(m.q(b.values[2]),m.c(behavior==199?0x6d24c0:behavior==200?0x6d1b18:0x6d2808)),m.i(b.counters[0]));b.angle = m.store(behavior==199?m.sub(m.q(b.angle),change):m.add(change,m.q(b.angle)));change=m.mul(m.i(b.counters[0]),m.q(b.values[2]));b.values[0] = m.store(behavior==199?m.sub(m.q(b.values[0]),change):m.add(change,m.q(b.values[0])));ease(b.values[2],behavior==199?b.values[4]:constant(behavior==200?0x6d1b68:0x6d2800),constant(0x6b25b8));
  const auto slot=allocate(9,0,behavior==199?std::array<std::uint32_t,3>{{0,255,0}}:behavior==200?std::array<std::uint32_t,3>{{0,0,255}}:std::array<std::uint32_t,3>{{255,0,0}},2,1);
  if(slot!=-1){auto& child=bullet(static_cast<std::uint32_t>(slot));value=cosine(b.angle);child.position.x = m.store(m.add(m.mul(value,m.c(0x6d1d18)),m.q(b.position.x)));value=sine(b.angle);child.position.y = m.store(m.add(m.mul(value,m.c(0x6d1d18)),m.q(b.position.y)));child.behavior = 202;child.counters[0] = remainder(b.age,21)==0?200u:behavior==199?60u:40u;}
 }if(gt(m.q(b.values[3]),m.q(b.values[1])))b.values[1] = m.store(m.add(m.q(b.values[1]),m.c(0x6d1948)));
}
}
