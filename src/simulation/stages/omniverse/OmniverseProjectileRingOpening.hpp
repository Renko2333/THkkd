#pragma once
#include "simulation/math/FloatBits.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/math/Angles.hpp"
#include "simulation/stages/omniverse/OmniverseBehaviorEngine.hpp"
namespace kaikeidou::omniverse_behavior_detail {
inline void Engine::ring_initial(){
 auto& b=pool.bullets[index];if(signedRemainder(b.age,40)>19)return;auto angle=b.values[0];const auto radius=m.store(m.sub(m.constant(40.0),m.mul(m.integer(static_cast<std::uint32_t>(signedRemainder(b.age,40))),m.constant(1.3))));
 for(unsigned i=0;i<16;++i){const auto slot=allocate(0,0,{{240,240,240}});if(slot!=-1){auto& child=bullet(static_cast<std::uint32_t>(slot));auto value=cosine(angle);child.position.x = m.store(m.add(m.mul(value,m.load(radius)),m.load(b.position.x)));value=sine(angle);child.position.y = m.store(m.add(m.mul(value,m.load(radius)),m.load(b.position.y)));child.behavior = ProjectileBehavior::BlackStarRay;value=cosine(angle);child.velocity.x = m.store(m.mul(value,m.constant(3.4)));value=sine(angle);child.velocity.y = m.store(m.mul(value,m.constant(3.4)));child.speed = fp::bits(1.0);}angle=m.store(m.add(m.load(angle),m.constant(0.392699081698725)));}
 if(signedRemainder(b.age,40)!=19)return;if(random_integer(1))b.values[0] = m.store(m.add(m.load(b.values[0]),m.constant(0.15707963267949002)));else{const auto positive=random_integer(1);const auto value=rnd(157.0);const auto change=m.mul(value,m.constant(0.001));b.values[0] = m.store(positive?m.add(change,m.load(b.values[0])):m.sub(m.load(b.values[0]),change));}
 if(signedWord(frame())>=800){b.age = 0xffffffd8u;b.counters[0] = 1;b.counters[1] = 0;}
}
inline void Engine::ring_waves(){
 auto& b=pool.bullets[index];if(signedWord(b.age)>=0&&signedRemainder(b.age,34)==0){auto value=rnd(6283.0);auto angle=m.store(m.mul(value,m.constant(0.001)));const auto radius=fp::bits(24.0);
  for(unsigned i=0;i<14;++i){const auto slot=allocate(0,0,{{240,240,240}});if(slot!=-1){auto& child=bullet(static_cast<std::uint32_t>(slot));value=cosine(angle);child.position.x = m.store(m.add(m.mul(value,m.load(radius)),m.load(b.position.x)));value=sine(angle);child.position.y = m.store(m.add(m.mul(value,m.load(radius)),m.load(b.position.y)));child.behavior = ProjectileBehavior::BlackStarRay;value=cosine(angle);child.velocity.x = m.store(m.mul(value,m.constant(0.8)));value=sine(angle);child.velocity.y = m.store(m.mul(value,m.constant(0.8)));child.speed = fp::bits(1.0);}angle=m.store(m.add(m.load(angle),m.constant(0.4487989505128286)));}
 }
 if(signedWord(b.age)<120)return;const auto part=signedRemainder(b.age,120);unsigned group;if(part>=0&&part<=19)group=0;else if(part>=20&&part<=39)group=1;else if(part>=60&&part<=79)group=2;else if(part>=80&&part<=99)group=3;else return;
 constexpr unsigned resets[4]{0,30,60,90};if(part==static_cast<std::int64_t>(resets[group])){auto value=rnd(100.0);auto change=m.mul(value,m.constant(0.001));b.values[0] = m.store(group==0?m.add(change,m.load(0)):group==1?m.sub(m.constant(-0.2),change):group==2?m.sub(m.constant(angle::pi),change):m.add(change,m.constant(3.3415926535898004)));value=rnd(100.0);b.values[1] = m.store(m.mul(value,m.constant(1e-05)));}
 const auto slot=allocate(0,0,{{240,240,240}});if(slot!=-1){auto& child=bullet(static_cast<std::uint32_t>(slot));child.values[0] = b.values[0];child.values[1] = b.values[1];child.values[2] = m.store(m.add(m.mul(m.integer(19u-(static_cast<std::uint32_t>(signedRemainder(b.age,120))-resets[group])),m.constant(0.0017)),m.constant(0.05)));child.counters[0] = group<2?1u:0xffffffffu;auto value=cosine(child.values[0]);child.position.x = m.store(m.add(m.mul(value,m.constant(40.0)),m.load(b.position.x)));value=sine(child.values[0]);child.position.y = m.store(m.add(m.mul(value,m.constant(40.0)),m.load(b.position.y)));child.behavior = ProjectileBehavior::BlackStarOrbit;child.speed = fp::bits(1.4);}
 if(group==3&&signedRemainder(b.age,120)==99&&signedWord(b.age)>=1100){b.age = 0xffffffffu;b.counters[0] = 2;}
}
inline void Engine::ring_fade(){
 auto& b=pool.bullets[index];if(b.age==60){const auto y=b.position.y,x=b.position.x;ring_effect(255,x,y);}else if(b.age==103){const auto y=b.position.y,x=b.position.x;ring_effect(127,x,y);}else if(b.age==147){const auto y=b.position.y,x=b.position.x;ring_effect(0,x,y);for(auto a:{30.0,354.0,192.0})ring_effect(0,fp::bits(a),fp::bits(428.0));}
 if(signedWord(b.age)<60)return;const auto shade=255u-(b.age*2u-120u);s.background.reals[7]=m.store(m.add(m.load(s.background.reals[7]),m.constant(0.0011811023622047244)));s.background.reals[8]=m.store(m.add(m.load(s.background.reals[8]),m.constant(0.00039370078740157496)));s.background.reals[9]=m.store(m.add(m.load(s.background.reals[9]),m.constant(0.00039370078740157496)));
 if(b.age==187){b.color[0] = 0;b.color[1] = 0;b.color[2] = 0;b.age = 0xffffffffu;b.counters[0] = 3;}else{b.color[0] = shade;b.color[1] = shade;b.color[2] = shade;}
}
}
