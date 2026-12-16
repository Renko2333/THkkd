#pragma once
#include "simulation/Color.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/math/CrtSse2Trig.hpp"
#include "simulation/math/Angles.hpp"
#include "simulation/stages/omniverse/OmniverseBehaviorEngine.hpp"
namespace kaikeidou::omniverse_behavior_detail {
inline void Engine::enemy139(){
 auto& b=enemies.enemies[index];if(signedRemainder(b.age,300)==260){const auto y=b.position.y,x=b.position.x;const auto color=packedColor(0,255,0);allocate_effect(s.effects,pool.sounds,{12,color,x,y});b.animation = 3;b.animationTicks = 0;b.animationFrame = 0;p().integers[0]+=6u;}
 const auto step=signedRemainder(b.age,300);if(step==0||step==20||step==40||step==60||step==80){const auto group=static_cast<unsigned>(step/20);if(group==0)b.animation = 0;
  constexpr double centers[5][2]{{172.0,212.0},{132.0,252.0},{92.0,292.0},{52.0,332.0},{12.0,372.0}};
  constexpr double targets[5][2]{{192.0,192.0},{162.0,222.0},{122.0,262.0},{72.0,312.0},{12.0,372.0}};
  for(unsigned side=0;side<2;++side){const auto slot=allocate(2,0,{{0,255,0}},2,1);if(slot==-1)continue;auto& child=bullet(static_cast<std::uint32_t>(slot));child.position.x = b.position.x;child.position.y = m.store(m.sub(m.load(b.position.y),m.constant(40.0)));auto value=rnd(100.0);auto delta=m.mul(value,m.constant(0.1));child.values[0] = m.store(side==0?m.sub(m.constant(centers[group][side]),delta):m.add(delta,m.constant(centers[group][side])));value=rnd(100.0);child.values[1] = m.store(m.add(m.mul(value,m.constant(0.1)),m.constant(10.0)));child.values[2] = group==0?crt_sse2::bits(2.0):group==1?crt_sse2::bits(1.5):group==2?0x3ff0000000000000ull:group==3?crt_sse2::bits(0.5):0;
   const auto dx=m.store(m.sub(m.constant(targets[group][side]),m.load(child.values[0]))),dy=m.store(m.sub(m.constant(448.0),m.load(child.values[1])));child.values[3] = m.store(atan2(dy,dx));auto n=random_integer(3);child.counters[0] = n;n=random_integer(4);child.counters[1] = n;child.behavior = 194;child.clearProtected = 1;
  }
  if(group==4){b.parameters.values[0] = 0;b.parameters.counters[0] = 255;}
 }
 if(signedRemainder(b.age,300)<140||signedRemainder(b.age,300)>239||signedRemainder(b.age,3)!=0)return;
 emit({{11,0,{{255,b.parameters.counters[0],0}},0,255,1,41},b.position.x,b.position.y,3,b.parameters.values[0],crt_sse2::bits(7.0),0,0,0});
 emit({{11,0,{{255,0,0}},0,255,1,41},b.position.x,b.position.y,10,crt_sse2::bits(0.5),crt_sse2::bits(7.0),crt_sse2::bits(angle::pi),0,0});b.parameters.values[0] = m.store(m.add(m.load(b.parameters.values[0]),m.constant(0.01)));b.parameters.counters[0] = b.parameters.counters[0]-8u;
}
}
