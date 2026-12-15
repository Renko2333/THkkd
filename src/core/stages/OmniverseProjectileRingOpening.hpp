#pragma once
#include "core/stages/OmniverseBehaviorEngine.hpp"
namespace kaikeidou::omniverse_behavior_detail {
inline void Engine::ring_initial(){
 auto& b=pool.bullets[index];if(remainder(b.age,40)>19)return;auto angle=b.values[0];const auto radius=m.store(m.sub(m.c(0x6d1ae8),m.mul(m.i(static_cast<std::uint32_t>(remainder(b.age,40))),m.c(0x6d2488))));
 for(unsigned i=0;i<16;++i){const auto slot=allocate(0,0,{{240,240,240}});if(slot!=-1){auto& child=bullet(static_cast<std::uint32_t>(slot));auto value=cosine(angle);child.position.x = m.store(m.add(m.mul(value,m.q(radius)),m.q(b.position.x)));value=sine(angle);child.position.y = m.store(m.add(m.mul(value,m.q(radius)),m.q(b.position.y)));child.behavior = 220;value=cosine(angle);child.velocity.x = m.store(m.mul(value,m.c(0x6d2480)));value=sine(angle);child.velocity.y = m.store(m.mul(value,m.c(0x6d2480)));child.speed = 0x3ff0000000000000ull;}angle=m.store(m.add(m.q(angle),m.c(0x6d27f8)));}
 if(remainder(b.age,40)!=19)return;if(random_integer(1))b.values[0] = m.store(m.add(m.q(b.values[0]),m.c(0x6d27f0)));else{const auto positive=random_integer(1);const auto value=rnd(0x6d27e8);const auto change=m.mul(value,m.c(0x6d1950));b.values[0] = m.store(positive?m.add(change,m.q(b.values[0])):m.sub(m.q(b.values[0]),change));}
 if(signed_word(frame())>=800){b.age = 0xffffffd8u;b.counters[0] = 1;b.counters[1] = 0;}
}
inline void Engine::ring_waves(){
 auto& b=pool.bullets[index];if(signed_word(b.age)>=0&&remainder(b.age,34)==0){auto value=rnd(0x6d1c60);auto angle=m.store(m.mul(value,m.c(0x6d1950)));const auto radius=constant(0x6d1828);
  for(unsigned i=0;i<14;++i){const auto slot=allocate(0,0,{{240,240,240}});if(slot!=-1){auto& child=bullet(static_cast<std::uint32_t>(slot));value=cosine(angle);child.position.x = m.store(m.add(m.mul(value,m.q(radius)),m.q(b.position.x)));value=sine(angle);child.position.y = m.store(m.add(m.mul(value,m.q(radius)),m.q(b.position.y)));child.behavior = 220;value=cosine(angle);child.velocity.x = m.store(m.mul(value,m.c(0x6d1880)));value=sine(angle);child.velocity.y = m.store(m.mul(value,m.c(0x6d1880)));child.speed = 0x3ff0000000000000ull;}angle=m.store(m.add(m.q(angle),m.c(0x6d27e0)));}
 }
 if(signed_word(b.age)<120)return;const auto part=remainder(b.age,120);unsigned group;if(part>=0&&part<=19)group=0;else if(part>=20&&part<=39)group=1;else if(part>=60&&part<=79)group=2;else if(part>=80&&part<=99)group=3;else return;
 constexpr unsigned resets[4]{0,30,60,90};if(part==static_cast<std::int64_t>(resets[group])){auto value=rnd(0x6b25b8);auto change=m.mul(value,m.c(0x6d1950));b.values[0] = m.store(group==0?m.add(change,m.q(0)):group==1?m.sub(m.c(0x6d25b8),change):group==2?m.sub(m.c(0x6d1860),change):m.add(change,m.c(0x6d27d0)));value=rnd(0x6b25b8);b.values[1] = m.store(m.mul(value,m.c(0x6d1b40)));}
 const auto slot=allocate(0,0,{{240,240,240}});if(slot!=-1){auto& child=bullet(static_cast<std::uint32_t>(slot));child.values[0] = b.values[0];child.values[1] = b.values[1];child.values[2] = m.store(m.add(m.mul(m.i(19u-(static_cast<std::uint32_t>(remainder(b.age,120))-resets[group])),m.c(0x6d27d8)),m.c(0x6d1918)));child.counters[0] = group<2?1u:0xffffffffu;auto value=cosine(child.values[0]);child.position.x = m.store(m.add(m.mul(value,m.c(0x6d1ae8)),m.q(b.position.x)));value=sine(child.values[0]);child.position.y = m.store(m.add(m.mul(value,m.c(0x6d1ae8)),m.q(b.position.y)));child.behavior = 221;child.speed = constant(0x6d1b28);}
 if(group==3&&remainder(b.age,120)==99&&signed_word(b.age)>=1100){b.age = 0xffffffffu;b.counters[0] = 2;}
}
inline void Engine::ring_fade(){
 auto& b=pool.bullets[index];if(b.age==60){const auto y=b.position.y,x=b.position.x;ring_effect(255,x,y);}else if(b.age==103){const auto y=b.position.y,x=b.position.x;ring_effect(127,x,y);}else if(b.age==147){const auto y=b.position.y,x=b.position.x;ring_effect(0,x,y);for(auto a:{0x6b25f8u,0x6d2288u,0x6d1a60u})ring_effect(0,constant(a),constant(0x6d1f98));}
 if(signed_word(b.age)<60)return;const auto shade=255u-(b.age*2u-120u);s.background.reals[7]=m.store(m.add(m.q(s.background.reals[7]),m.c(0x6d27c8)));s.background.reals[8]=m.store(m.add(m.q(s.background.reals[8]),m.c(0x6d27c0)));s.background.reals[9]=m.store(m.add(m.q(s.background.reals[9]),m.c(0x6d27c0)));
 if(b.age==187){b.color[0] = 0;b.color[1] = 0;b.color[2] = 0;b.age = 0xffffffffu;b.counters[0] = 3;}else{b.color[0] = shade;b.color[1] = shade;b.color[2] = shade;}
}
}
