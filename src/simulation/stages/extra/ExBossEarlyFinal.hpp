// EX关底阶段0..8余下普通弹140..145与副弹146/149/151。
#pragma once
#include "simulation/stages/StageState.hpp"
#include "simulation/boss/BossState.hpp"
#include "simulation/enemy/EnemyPool.hpp"
#include "simulation/Color.hpp"
#include "simulation/math/Trigonometry.hpp"
#include "simulation/math/FiniteSqrt.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/math/PreciseMath.hpp"
#include "simulation/math/CrtSse2Trig.hpp"
#include "simulation/math/Angles.hpp"
#include "simulation/projectile/ProjectilePool.hpp"
#include "simulation/player/PlayerState.hpp"
#include "simulation/ThrowGuard.hpp"
#include "simulation/projectile/ProjectileEmitter.hpp"
#include "simulation/effects/EffectUpdate.hpp"

namespace kaikeidou {
inline void update_ex_boss_early_final_projectile(ProjectilePools& pool,std::uint32_t index,std::uint32_t behavior,EnemyPool& enemies,EffectPool& effects,EffectShake& shake,PlayerState& player,StageState& p,const BossAttack& phase,Random& random,RandomPrecision precision){
 const PreciseMath m{static_cast<unsigned>(precision)};
 const bool secondary=behavior==146||behavior==149||behavior==151;

 const auto c=[](double a){return a;};
 const auto enemy=[&]()->Enemy&{return enemies.slot(phase.enemyIndex);};
 if(secondary){
  auto& b = pool.secondary[index];
  if(b.phase==0){b.radius = easeToward(b.radius,b.targetRadius,crt_sse2::bits(20.0),m.precision);return;}
  if(b.phase==1){
   b.radius = easeToward(b.radius,b.targetRadius,crt_sse2::bits(behavior==146?10.0:20.0),m.precision);
   if(behavior==146)return;
   const auto dx=m.store(m.sub(m.load(player.position.x),m.load(b.position.x))),dy=m.store(m.sub(m.load(player.position.y),m.load(b.position.y)));
   const auto angle=m.store(trig::atan2(dy,dx));
   const auto squared=m.store(m.add(m.mul(m.load(dx),m.load(dx)),m.mul(m.load(dy),m.load(dy))));
   auto distance=finite_square_root(squared,m.precision);const auto speed=m.store(m.mul(distance,behavior==149?m.constant(0.006):m.load(p.reals[1])));
   auto trig=trig::cosine(angle);b.position.x = m.store(m.add(m.mul(trig,m.load(speed)),m.load(b.position.x)));
   trig=trig::sine(angle);b.position.y = m.store(m.add(m.mul(trig,m.load(speed)),m.load(b.position.y)));
   if(behavior==151&&crt_sse2::real(p.reals[1])<c(0.015))p.reals[1]=m.store(m.add(m.load(p.reals[1]),m.constant(1e-05)));
   return;
  }
  if(b.phase==0xffffffffu){b.radius = easeToward(b.radius,0,crt_sse2::bits(20.0),m.precision);if(crt_sse2::real(b.radius)<=1.)b.active = 0;}return;
 }
 auto& b=pool.bullets[index];
 if(behavior==140){
  if(signedWord(b.age)<=120){b.position.x = easeToward(b.position.x,crt_sse2::bits(-20.0),crt_sse2::bits(40.0),m.precision);b.position.y = easeToward(b.position.y,crt_sse2::bits(50.0),crt_sse2::bits(40.0),m.precision);return;}
  if(signedWord(b.age)<=200){b.position.x = easeToward(b.position.x,crt_sse2::bits(-20.0),crt_sse2::bits(20.0),m.precision);b.position.y = easeToward(b.position.y,crt_sse2::bits(224.0),crt_sse2::bits(20.0),m.precision);
   if(b.age==160){const auto y=enemy().position.y,x=enemy().position.x;const auto color=packedColor(255,255,255);allocate_effect(effects,pool.sounds,{12,color,x,y});}
   else if(b.age==200){b.position.x = crt_sse2::bits(-20.0);b.position.y = crt_sse2::bits(224.0);}return;
  }
  enemy().position.x = m.store(m.sub(m.load(enemy().position.x),m.constant(0.0578)));enemy().position.y = m.store(m.add(m.load(enemy().position.y),m.constant(0.0228)));
  b.angle = m.store(m.add(m.load(b.angle),m.load(p.reals[0])));
  const auto ring=[&](std::uint64_t radius,bool red){for(std::uint32_t j=0;j<6;++j){const auto slot=allocate_projectile(pool,{10,0,{{red?255u:0u,red?0u:255u,red?0u:255u}},0,255,0,41});if(slot==-1)continue;
   auto& target=pool.bullets[slot];target.behavior = 141;target.values[0] = radius;
   auto angle=m.sub(m.constant(-angle::halfPi),m.mul(m.integer(j),m.add(m.mul(m.sub(m.constant(211600.0),m.mul(m.load(radius),m.load(radius))),m.constant(3e-07)),m.constant(0.01))));target.values[1] = m.store(angle);
   auto trig=trig::cosine(target.values[1]);target.position.x = m.store(m.add(m.mul(trig,m.load(target.values[0])),m.constant(-20.0)));
   trig=trig::sine(target.values[1]);target.position.y = m.store(m.add(m.mul(trig,m.load(target.values[0])),m.constant(224.0)));target.angle = m.store(m.add(m.load(target.values[1]),m.constant(angle::halfPi)));
  }};
  if(!signedRemainder(b.age,6)){const auto radius=m.store(m.add(random.real_number(crt_sse2::bits(380.0),precision),m.constant(80.0)));ring(radius,false);}
  if(!signedRemainder(b.age,36)){const auto dx=m.sub(m.load(player.position.x),m.constant(-20.0)),dy=m.sub(m.load(player.position.y),m.constant(224.0));auto radius=m.store(finite_square_root(m.store(m.add(m.mul(dx,dx),m.mul(dy,dy))),m.precision));if(crt_sse2::real(radius)<c(80.0))radius=m.store(m.add(random.real_number(crt_sse2::bits(380.0),precision),m.constant(80.0)));ring(radius,true);}return;
 }
 if(behavior==141){auto trig=trig::cosine(b.values[1]);b.position.x = m.store(m.add(m.mul(trig,m.load(b.values[0])),m.constant(-20.0)));trig=trig::sine(b.values[1]);b.position.y = m.store(m.add(m.mul(trig,m.load(b.values[0])),m.constant(224.0)));b.angle = m.store(m.add(m.load(b.values[1]),m.constant(angle::halfPi)));b.values[1] = m.store(m.add(m.load(b.values[1]),m.load(p.reals[0])));if(crt_sse2::real(b.values[1])>c(angle::halfPi))b.state = 0;return;}
 if(behavior==142){
  const auto ellipse=[&](){auto trig=trig::cosine(b.values[0]);auto a=m.store(m.mul(trig,m.load(p.reals[0])));trig=trig::cosine(p.reals[2]);auto left=m.store(m.mul(trig,m.load(a)));trig=trig::sine(b.values[0]);a=m.store(m.mul(trig,m.load(p.reals[1])));trig=trig::sine(p.reals[2]);b.position.x = m.store(m.add(m.sub(m.load(left),m.mul(trig,m.load(a))),m.load(p.reals[3])));
   trig=trig::cosine(b.values[0]);a=m.store(m.mul(trig,m.load(p.reals[0])));trig=trig::sine(p.reals[2]);left=m.store(m.mul(trig,m.load(a)));trig=trig::sine(b.values[0]);a=m.store(m.mul(trig,m.load(p.reals[1])));trig=trig::cosine(p.reals[2]);b.position.y = m.store(m.add(m.add(m.mul(trig,m.load(a)),m.load(left)),m.load(p.reals[4])));};
  if(signedWord(b.age)<=200){ellipse();b.values[0] = m.store(m.add(m.load(b.values[0]),m.load(b.values[1])));const auto dx=m.store(m.sub(m.load(b.position.x),m.load(enemy().position.x))),dy=m.store(m.sub(m.load(b.position.y),m.load(enemy().position.y)));const auto angle=m.store(trig::atan2(dy,dx));
   const auto emit=[&](std::uint32_t kind,std::uint32_t red,std::uint32_t green,std::uint32_t blue,double speed,std::uint64_t direction){const auto y=b.position.y,x=b.position.x;emit_projectiles(pool,{{kind,0,{{red,green,blue}},0,255,1,41},x,y,1,0,crt_sse2::bits(speed),direction,1,0},player,p,random,precision);};
   if(signedRemainder(b.age,4)==0){constexpr double speeds[]{2.4,3.0,3.6,4.2,4.8};for(unsigned j=0;j<5;++j)emit(11,j*32,j*32,255,speeds[j],angle);}
   else if(signedRemainder(b.age,4)==2){constexpr double speeds[]{3.4,4.1,4.8,5.5,6.2};for(unsigned j=0;j<5;++j)emit(11,j*32,j*32,255,speeds[j],angle);}
   if(!signedRemainder(b.age,3))emit(4,0,255,0,2.0,m.store(m.add(m.load(angle),m.constant(angle::pi))));
   if(b.age==200){b.values[2] = b.position.x;b.values[3] = b.position.y;}return;
  }
  if(b.age==201){ellipse();const auto dx=m.store(m.sub(m.load(b.position.x),m.load(b.values[2]))),dy=m.store(m.sub(m.load(b.position.y),m.load(b.values[3])));const auto angle=m.store(trig::atan2(dy,dx));auto trig=trig::cosine(angle);b.values[4] = m.store(m.mul(trig,m.constant(7.0)));trig=trig::sine(angle);b.values[5] = m.store(m.mul(trig,m.constant(7.0)));}
  b.position.x = m.store(m.add(m.load(b.position.x),m.load(b.values[4])));b.position.y = m.store(m.add(m.load(b.position.y),m.load(b.values[5])));if(crt_sse2::real(b.position.x)<c(-100.0)||crt_sse2::real(b.position.y)<c(-100.0)||crt_sse2::real(b.position.x)>c(484.0)||crt_sse2::real(b.position.y)>c(548.0))b.state = 0;return;
 }
 if(behavior==143||behavior==145){
  if(signedWord(b.age)>=signedWord(b.counters[1])){b.position.x = m.store(m.add(m.load(b.position.x),m.load(b.velocity.x)));b.position.y = m.store(m.add(m.load(b.position.y),m.load(b.velocity.y)));if(behavior==143){if(crt_sse2::real(b.position.y)>=c(428.0)){b.behavior = 144;if(!shake.active)set_effect_screen_shake(shake,4,8);}}else if(crt_sse2::real(b.position.y)<c(-30.0))b.state = 0;}
  else if(signedWord(b.age)>=signedWord(b.counters[0])){const auto scale=m.store(m.div(m.integer(b.age-b.counters[0]),m.integer(b.counters[1]-b.counters[0])));b.position.x = m.store(m.add(m.mul(m.load(b.velocity.x),m.load(scale)),m.load(b.position.x)));b.position.y = m.store(m.add(m.mul(m.load(b.velocity.y),m.load(scale)),m.load(b.position.y)));}return;
 }
 if(behavior==144){
  if(b.color[0]==255){for(std::uint32_t j=0;j<3000;++j){auto& other=pool.bullets[j];if(other.state!=1||other.kind!=9)continue;const auto dx=m.store(m.sub(m.load(other.position.x),m.load(b.position.x))),dy=m.store(m.sub(m.load(other.position.y),m.load(b.position.y)));const auto distance=finite_square_root(m.store(m.add(m.mul(m.load(dx),m.load(dx)),m.mul(m.load(dy),m.load(dy)))),m.precision);if(compare(distance,m.constant(80.0))<=0)b.color[0] = 254;}
   if((crt_sse2::real(b.position.x)<c(-90.0)||crt_sse2::real(b.position.x)>c(474.0))&&signedWord(b.age)>=600)b.state = 0;return;
  }
  b.color[0] = b.color[0]-4;if(signedWord(b.color[0])>3)return;
  for(unsigned j=0;j<5;++j){const auto slot=allocate_projectile(pool,{11,0,{{0,255,0}},0,255,1,41});if(slot==-1)continue;auto& target=pool.bullets[slot];target.counters[0] = 0;target.counters[1] = 60;
   const auto angle=m.store(m.mul(random.real_number(crt_sse2::bits(6283.0),precision),m.constant(0.001)));const auto radius=m.store(m.add(m.mul(random.real_number(crt_sse2::bits(200.0),precision),m.constant(0.1)),m.constant(40.0)));
   auto trig=trig::cosine(angle);target.position.x = m.store(m.add(m.mul(trig,m.load(radius)),m.load(b.position.x)));trig=trig::sine(angle);target.position.y = m.store(m.add(m.mul(trig,m.load(radius)),m.load(b.position.y)));
   auto velocity=b.velocity.x^0x8000000000000000ull;auto number=random.real_number(crt_sse2::bits(400.0),precision);target.velocity.x = m.store(m.mul(m.add(m.mul(number,m.constant(0.0012)),m.constant(0.2)),m.load(velocity)));
   velocity=b.velocity.y^0x8000000000000000ull;number=random.real_number(crt_sse2::bits(400.0),precision);target.velocity.y = m.store(m.mul(m.add(m.mul(number,m.constant(0.0012)),m.constant(0.2)),m.load(velocity)));target.angle = b.angle;target.behavior = 145;
  }
  remove_projectile(pool,index,100);return;
 }
 THKKD_THROW((std::out_of_range("EX early final projectile closure")));
}
}
