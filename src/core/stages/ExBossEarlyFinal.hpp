// EX关底阶段0..8余下普通弹140..145与副弹146/149/151。
#pragma once
#include "core/entities/BossStageContext.hpp"
#include "core/entities/ProjectilePool.hpp"
#include "simulation/player/PlayerState.hpp"
#include "core/shared/ThrowGuard.hpp"
#include "core/stages/ExBossEarlyFinalArithmetic.hpp"
#include "core/stages/ExBossEarlyFinalEmitter.hpp"
#include "core/shared/EffectUpdate.hpp"
#include "core/entities/BossPhaseContext.hpp"

namespace kaikeidou {
inline void update_ex_boss_early_final_projectile(ProjectilePools& pool,std::uint32_t index,std::uint32_t behavior,EnemyPool& enemies,EffectPool& effects,EffectShake& shake,PlayerState& player,PatternParameters& p,const BossPhaseContext& phase,BossStageContext& boss,const StagePatternContext& extra,Random& random,RandomPrecision precision,GameMath& math,BossStageServices& services){
 using namespace ex_boss_early_final_detail;const Arithmetic m{static_cast<unsigned>(precision)};
 const bool secondary=behavior==146||behavior==149||behavior==151;

 const auto c=[](std::uint32_t a){return crt_sse2::real(constant(a));};
 const auto enemy=[&]()->Enemy&{return stageEnemy(enemies,boss,phase.boss_index);};
 if(secondary){
  auto& b = pool.secondary[index];
  if(b.phase==0){b.radius = ease_option_value(b.radius,b.targetRadius,constant(0x6d1a40),m.precision);return;}
  if(b.phase==1){
   b.radius = ease_option_value(b.radius,b.targetRadius,constant(behavior==146?0x6d1898:0x6d1a40),m.precision);
   if(behavior==146)return;
   const auto dx=m.store(m.sub(m.q(player.position.x),m.q(b.position.x))),dy=m.store(m.sub(m.q(player.position.y),m.q(b.position.y)));
   const auto angle=m.store(math.atan2(dy,dx));
   const auto squared=m.store(m.add(m.mul(m.q(dx),m.q(dx)),m.mul(m.q(dy),m.q(dy))));
   auto distance=ex_boss_early_final_sqrt(squared,m.precision);const auto speed=m.store(m.mul(distance,behavior==149?m.c(0x6d1aa0):m.q(p.reals[1])));
   auto trig=math.cosine(angle);b.position.x = m.store(m.add(m.mul(trig,m.q(speed)),m.q(b.position.x)));
   trig=math.sine(angle);b.position.y = m.store(m.add(m.mul(trig,m.q(speed)),m.q(b.position.y)));
   if(behavior==151&&crt_sse2::real(p.reals[1])<c(0x6d1b48))p.reals[1]=m.store(m.add(m.q(p.reals[1]),m.c(0x6d1b40)));
   return;
  }
  if(b.phase==0xffffffffu){b.radius = ease_option_value(b.radius,0,constant(0x6d1a40),m.precision);if(crt_sse2::real(b.radius)<=1.)b.active = 0;}return;
 }
 auto& b=pool.bullets[index];
 if(behavior==140){
  if(signed_word(b.age)<=120){b.position.x = ease_option_value(b.position.x,constant(0x6d19f0),constant(0x6d1ae8),m.precision);b.position.y = ease_option_value(b.position.y,constant(0x6d1a88),constant(0x6d1ae8),m.precision);return;}
  if(signed_word(b.age)<=200){b.position.x = ease_option_value(b.position.x,constant(0x6d19f0),constant(0x6d1a40),m.precision);b.position.y = ease_option_value(b.position.y,constant(0x6d1af0),constant(0x6d1a40),m.precision);
   if(b.age==160){const auto y=enemy().position.y,x=enemy().position.x;const auto color=services.color(255,255,255);allocate_effect(effects,pool.sound_triggers,{12,color,x,y});}
   else if(b.age==200){b.position.x = constant(0x6d19f0);b.position.y = constant(0x6d1af0);}return;
  }
  enemy().position.x = m.store(m.sub(m.q(enemy().position.x),m.c(0x6d2868)));enemy().position.y = m.store(m.add(m.q(enemy().position.y),m.c(0x6d2860)));
  b.angle = m.store(m.add(m.q(b.angle),m.q(p.reals[0])));
  const auto ring=[&](std::uint64_t radius,bool red){for(std::uint32_t j=0;j<6;++j){const auto slot=allocate_projectile(pool,{10,0,{{red?255u:0u,red?0u:255u,red?0u:255u}},0,255,0,41});if(slot==-1)continue;
   auto& target=pool.bullets[slot];target.behavior = 141;target.values[0] = radius;
   auto angle=m.sub(m.c(0x6d1de0),m.mul(m.i(j),m.add(m.mul(m.sub(m.c(0x6d2850),m.mul(m.q(radius),m.q(radius))),m.c(0x6d2848)),m.c(0x6a7708))));target.values[1] = m.store(angle);
   auto trig=math.cosine(target.values[1]);target.position.x = m.store(m.add(m.mul(trig,m.q(target.values[0])),m.c(0x6d19f0)));
   trig=math.sine(target.values[1]);target.position.y = m.store(m.add(m.mul(trig,m.q(target.values[0])),m.c(0x6d1af0)));target.angle = m.store(m.add(m.q(target.values[1]),m.c(0x6d1b60)));
  }};
  if(!remainder(b.age,6)){const auto radius=m.store(m.add(random.real_number(constant(0x6d2858),precision),m.c(0x6d1a90)));ring(radius,false);}
  if(!remainder(b.age,36)){const auto dx=m.sub(m.q(player.position.x),m.c(0x6d19f0)),dy=m.sub(m.q(player.position.y),m.c(0x6d1af0));auto radius=m.store(ex_boss_early_final_sqrt(m.store(m.add(m.mul(dx,dx),m.mul(dy,dy))),m.precision));if(crt_sse2::real(radius)<c(0x6d1a90))radius=m.store(m.add(random.real_number(constant(0x6d2858),precision),m.c(0x6d1a90)));ring(radius,true);}return;
 }
 if(behavior==141){auto trig=math.cosine(b.values[1]);b.position.x = m.store(m.add(m.mul(trig,m.q(b.values[0])),m.c(0x6d19f0)));trig=math.sine(b.values[1]);b.position.y = m.store(m.add(m.mul(trig,m.q(b.values[0])),m.c(0x6d1af0)));b.angle = m.store(m.add(m.q(b.values[1]),m.c(0x6d1b60)));b.values[1] = m.store(m.add(m.q(b.values[1]),m.q(p.reals[0])));if(crt_sse2::real(b.values[1])>c(0x6d1b60))b.state = 0;return;}
 if(behavior==142){
  const auto ellipse=[&](){auto trig=math.cosine(b.values[0]);auto a=m.store(m.mul(trig,m.q(p.reals[0])));trig=math.cosine(boss.extra_reals[0]);auto left=m.store(m.mul(trig,m.q(a)));trig=math.sine(b.values[0]);a=m.store(m.mul(trig,m.q(p.reals[1])));trig=math.sine(boss.extra_reals[0]);b.position.x = m.store(m.add(m.sub(m.q(left),m.mul(trig,m.q(a))),m.q(boss.extra_reals[1])));
   trig=math.cosine(b.values[0]);a=m.store(m.mul(trig,m.q(p.reals[0])));trig=math.sine(boss.extra_reals[0]);left=m.store(m.mul(trig,m.q(a)));trig=math.sine(b.values[0]);a=m.store(m.mul(trig,m.q(p.reals[1])));trig=math.cosine(boss.extra_reals[0]);b.position.y = m.store(m.add(m.add(m.mul(trig,m.q(a)),m.q(left)),m.q(extra.real_4)));};
  if(signed_word(b.age)<=200){ellipse();b.values[0] = m.store(m.add(m.q(b.values[0]),m.q(b.values[1])));const auto dx=m.store(m.sub(m.q(b.position.x),m.q(enemy().position.x))),dy=m.store(m.sub(m.q(b.position.y),m.q(enemy().position.y)));const auto angle=m.store(math.atan2(dy,dx));
   const auto emit=[&](std::uint32_t kind,std::uint32_t red,std::uint32_t green,std::uint32_t blue,std::uint32_t speed,std::uint64_t direction){const auto y=b.position.y,x=b.position.x;ex_boss_early_final_emit(pool,{{kind,0,{{red,green,blue}},0,255,1,41},x,y,1,0,constant(speed),direction,1,0},player,p,random,precision,math);};
   if(remainder(b.age,4)==0){constexpr std::uint32_t speeds[]{0x6d2548,0x6d1ad8,0x6d26e0,0x6d31a0,0x6d1f68};for(unsigned j=0;j<5;++j)emit(11,j*32,j*32,255,speeds[j],angle);}
   else if(remainder(b.age,4)==2){constexpr std::uint32_t speeds[]{0x6d2480,0x6d26e8,0x6d1f68,0x6d2cb8,0x6d2be8};for(unsigned j=0;j<5;++j)emit(11,j*32,j*32,255,speeds[j],angle);}
   if(!remainder(b.age,3))emit(4,0,255,0,0x6d1948,m.store(m.add(m.q(angle),m.c(0x6d1860))));
   if(b.age==200){b.values[2] = b.position.x;b.values[3] = b.position.y;}return;
  }
  if(b.age==201){ellipse();const auto dx=m.store(m.sub(m.q(b.position.x),m.q(b.values[2]))),dy=m.store(m.sub(m.q(b.position.y),m.q(b.values[3])));const auto angle=m.store(math.atan2(dy,dx));auto trig=math.cosine(angle);b.values[4] = m.store(m.mul(trig,m.c(0x6d2410)));trig=math.sine(angle);b.values[5] = m.store(m.mul(trig,m.c(0x6d2410)));}
  b.position.x = m.store(m.add(m.q(b.position.x),m.q(b.values[4])));b.position.y = m.store(m.add(m.q(b.position.y),m.q(b.values[5])));if(crt_sse2::real(b.position.x)<c(0x6d1ff0)||crt_sse2::real(b.position.y)<c(0x6d1ff0)||crt_sse2::real(b.position.x)>c(0x6d2000)||crt_sse2::real(b.position.y)>c(0x6d3198))b.state = 0;return;
 }
 if(behavior==143||behavior==145){
  if(signed_word(b.age)>=signed_word(b.counters[1])){b.position.x = m.store(m.add(m.q(b.position.x),m.q(b.velocity.x)));b.position.y = m.store(m.add(m.q(b.position.y),m.q(b.velocity.y)));if(behavior==143){if(crt_sse2::real(b.position.y)>=c(0x6d1f98)){b.behavior = 144;if(!shake.active)set_effect_screen_shake(shake,4,8);}}else if(crt_sse2::real(b.position.y)<c(0x6d1b58))b.state = 0;}
  else if(signed_word(b.age)>=signed_word(b.counters[0])){const auto scale=m.store(m.div(m.i(b.age-b.counters[0]),m.i(b.counters[1]-b.counters[0])));b.position.x = m.store(m.add(m.mul(m.q(b.velocity.x),m.q(scale)),m.q(b.position.x)));b.position.y = m.store(m.add(m.mul(m.q(b.velocity.y),m.q(scale)),m.q(b.position.y)));}return;
 }
 if(behavior==144){
  if(b.color[0]==255){for(std::uint32_t j=0;j<3000;++j){auto& other=pool.bullets[j];if(other.state!=1||other.kind!=9)continue;const auto dx=m.store(m.sub(m.q(other.position.x),m.q(b.position.x))),dy=m.store(m.sub(m.q(other.position.y),m.q(b.position.y)));const auto distance=ex_boss_early_final_sqrt(m.store(m.add(m.mul(m.q(dx),m.q(dx)),m.mul(m.q(dy),m.q(dy)))),m.precision);if(compare(distance,m.c(0x6d1a90))<=0)b.color[0] = 254;}
   if((crt_sse2::real(b.position.x)<c(0x6d2840)||crt_sse2::real(b.position.x)>c(0x6d2838))&&signed_word(b.age)>=600)b.state = 0;return;
  }
  b.color[0] = b.color[0]-4;if(signed_word(b.color[0])>3)return;
  for(unsigned j=0;j<5;++j){const auto slot=allocate_projectile(pool,{11,0,{{0,255,0}},0,255,1,41});if(slot==-1)continue;auto& target=pool.bullets[slot];target.counters[0] = 0;target.counters[1] = 60;
   const auto angle=m.store(m.mul(random.real_number(constant(0x6d1c60),precision),m.c(0x6d1950)));const auto radius=m.store(m.add(m.mul(random.real_number(constant(0x6d1ab0),precision),m.c(0x6d1960)),m.c(0x6d1ae8)));
   auto trig=math.cosine(angle);target.position.x = m.store(m.add(m.mul(trig,m.q(radius)),m.q(b.position.x)));trig=math.sine(angle);target.position.y = m.store(m.add(m.mul(trig,m.q(radius)),m.q(b.position.y)));
   auto velocity=b.velocity.x^0x8000000000000000ull;auto number=random.real_number(constant(0x6d1a78),precision);target.velocity.x = m.store(m.mul(m.add(m.mul(number,m.c(0x6d2830)),m.c(0x6d1900)),m.q(velocity)));
   velocity=b.velocity.y^0x8000000000000000ull;number=random.real_number(constant(0x6d1a78),precision);target.velocity.y = m.store(m.mul(m.add(m.mul(number,m.c(0x6d2830)),m.c(0x6d1900)),m.q(velocity)));target.angle = b.angle;target.behavior = 145;
  }
  remove_projectile(pool,index,100);return;
 }
 THKKD_THROW((std::out_of_range("EX early final projectile closure")));
}
}
