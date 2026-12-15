// EX关底9..15的17个普通/次弹行为；保留固定槽读取及缓存敌索引。
#pragma once
#include "core/entities/BossStageContext.hpp"
#include "core/entities/ProjectilePool.hpp"
#include "simulation/player/PlayerState.hpp"
#include "core/shared/ThrowGuard.hpp"
#include "core/stages/ExBossMiddleFinalArithmetic.hpp"
#include "core/stages/ExBossMiddleFinalEmitter.hpp"
#include "core/entities/BossPhaseContext.hpp"
namespace kaikeidou {
inline void update_ex_boss_middle_final_projectile(ProjectilePools& pool,std::uint32_t index,std::uint32_t behavior,EnemyPool& enemies,PlayerState& player,const PatternParameters& p,const BossPhaseContext& phase,BossStageContext& boss,Random& random,RandomPrecision precision,GameMath& math){
 using namespace ex_boss_middle_final_detail;const Arithmetic m{static_cast<unsigned>(precision)};
 const bool secondary=behavior==147||behavior==158||behavior==163||behavior==166;

 const auto c=[](std::uint32_t a){return crt_sse2::real(constant(a));};
 auto& zero=pool.secondary[0];
 if(secondary){
  auto& b = pool.secondary[index];
  if(b.phase==0){b.radius = ease_option_value(b.radius,b.targetRadius,constant(0x6d1a40),m.precision);return;}
  if(b.phase==0xffffffffu){b.radius = ease_option_value(b.radius,0,constant(0x6d1a40),m.precision);if(crt_sse2::real(b.radius)<=1.)b.active = 0;return;}
  if(b.phase!=1)return;
  if(behavior==147){
   const auto dx=m.store(m.sub(m.q(player.position.x),m.q(b.position.x))),dy=m.store(m.sub(m.q(player.position.y),m.q(b.position.y)));const auto angle=m.store(math.atan2(dy,dx));
   if(crt_sse2::real(b.values[0])<c(0x6a7708))b.values[0] = m.store(m.add(m.q(b.values[0]),m.c(0x6d1b50)));
   auto distance=ex_boss_middle_final_sqrt(m.store(m.add(m.mul(m.q(dx),m.q(dx)),m.mul(m.q(dy),m.q(dy)))),m.precision);const auto speed=m.store(m.mul(distance,m.q(b.values[0])));
   auto trig=math.cosine(angle);b.position.x = m.store(m.add(m.mul(trig,m.q(speed)),m.q(b.position.x)));trig=math.sine(angle);b.position.y = m.store(m.add(m.mul(trig,m.q(speed)),m.q(b.position.y)));return;
  }
  if(behavior==163){
   if(b.counters[0]==0){b.radius = ease_option_value(b.radius,b.targetRadius,constant(0x6b25f8),m.precision);return;}
   b.counters[0] = b.counters[0]-1;if(b.counters[0]==0){b.color[0] = constant(0x6d19c0);b.color[1] = constant(0x6d19c0);b.color[2] = constant(0x6d19c0);}
   b.radius = ease_option_value(b.radius,constant(0x6d1a90),constant(0x6d1898),m.precision);return;
  }
  auto trig=math.cosine(b.values[0]);b.position.x = m.store(m.add(m.mul(trig,m.q(b.values[1])),m.c(0x6d1a60)));
  trig=math.sine(b.values[0]);b.position.y = m.store(m.add(m.mul(trig,m.q(b.values[1])),m.c(behavior==158?0x6d1b38:0x6d1af0)));
  if(behavior==158){b.values[0] = m.store(m.add(m.mul(m.q(b.values[2]),m.q(zero.values[3])),m.q(b.values[0])));if(crt_sse2::real(zero.values[3])<1.)zero.values[3] = m.store(m.add(m.q(zero.values[3]),m.c(0x6d1950)));}
  else{
   const auto divisor=b.values[4],target=b.values[2];b.values[0] = ease_option_value(b.values[0],target,divisor,m.precision);
   const auto radial_divisor=b.values[5],radius=b.values[3];b.values[1] = ease_option_value(b.values[1],radius,radial_divisor,m.precision);
   b.values[4] = ease_option_value(b.values[4],constant(0x6d1ae8),constant(0x6d1ae8),m.precision);b.values[5] = ease_option_value(b.values[5],constant(0x6d1ae8),constant(0x6d1ae8),m.precision);
  }return;
 }
 auto& b=pool.bullets[index];
 if(behavior==121){b.angle = m.store(m.add(m.mul(m.i(b.counters[0]),m.q(p.reals[0])),m.c(0x6d1ba0)));b.position.y = m.store(m.add(m.q(b.position.y),m.q(b.velocity.y)));if(crt_sse2::real(b.position.y)>crt_sse2::real(b.values[9]))b.state = 0;return;}
 if(behavior==122){b.angle = m.store(m.add(m.mul(m.q(b.values[0]),m.q(b.values[2])),m.q(b.angle)));if(crt_sse2::real(b.values[2])<1.)b.values[2] = m.store(m.add(m.q(b.values[2]),m.c(0x6a7708)));const auto target=m.store(m.add(m.q(player.position.x),m.q(b.values[1])));b.position.x = ease_option_value(b.position.x,target,constant(0x6b25f8),m.precision);return;}
 if(behavior==148){
  const auto position=[&](){auto angle=m.store(m.add(m.q(p.reals[0]),m.q(b.values[0])));auto trig=math.cosine(angle);b.position.x = m.store(m.add(m.mul(trig,m.q(b.values[2])),m.q(zero.position.x)));angle=m.store(m.add(m.q(p.reals[0]),m.q(b.values[0])));trig=math.sine(angle);b.position.y = m.store(m.add(m.mul(trig,m.q(b.values[2])),m.q(zero.position.y)));};
  if(b.counters[0]==0){b.values[2] = ease_option_value(b.values[2],boss.extra_reals[0],constant(0x6d1ba8),m.precision);position();return;}
  if(b.counters[0]!=1)return;
  b.values[2] = ease_option_value(b.values[2],constant(0x6d1a90),constant(0x6d1898),m.precision);
  if(crt_sse2::real(b.values[2])<=c(0x6d1cc0)){
   b.values[2] = constant(0x6d1cc0);b.counters[0] = 0;const bool alternate=b.counters[1]!=0;
   for(unsigned j=0;j<6;++j){
    const auto direction=m.store(m.add(m.add(m.q(p.reals[0]),m.q(b.values[0])),m.c(0x6d1860)));
    auto angle=m.store(m.add(m.q(p.reals[0]),m.q(b.values[0])));auto trig=math.sine(angle);const auto y=m.store(m.add(m.mul(trig,m.c(0x6d1d00)),m.q(zero.position.y)));
    angle=m.store(m.add(m.q(p.reals[0]),m.q(b.values[0])));trig=math.cosine(angle);const auto x=m.store(m.add(m.mul(trig,m.c(0x6d1d00)),m.q(zero.position.x)));
    ex_boss_middle_final_emit(pool,{{10,2,{{255,alternate?0u:255u,0}},0,255,1,41},x,y,alternate?7u:8u,constant(0x6d18e0),constant(alternate?0x6d1f50:0x6d1ad0),direction,1,0},player,p,random,precision,math);
   }
   if(alternate)b.counters[1] = 0;
  }
  position();return;
 }
 if(behavior==150){const auto dx=m.store(m.sub(m.q(zero.position.x),m.q(b.position.x))),dy=m.store(m.sub(m.q(zero.position.y),m.q(b.position.y)));const auto angle=m.store(math.atan2(dy,dx));const auto distance=ex_boss_middle_final_sqrt(m.store(m.add(m.mul(m.q(dx),m.q(dx)),m.mul(m.q(dy),m.q(dy)))),m.precision);const auto speed=m.store(m.mul(distance,m.c(0x6a7708)));auto trig=math.cosine(angle);b.position.x = m.store(m.add(m.mul(trig,m.q(speed)),m.q(b.position.x)));trig=math.sine(angle);b.position.y = m.store(m.add(m.mul(trig,m.q(speed)),m.q(b.position.y)));return;}
 if(behavior==152||behavior==153){b.position.x = m.store(m.add(m.q(b.position.x),m.q(b.velocity.x)));b.position.y = m.store(m.add(m.q(b.position.y),m.q(b.velocity.y)));
  if(behavior==152){if(crt_sse2::real(b.position.x)>=c(0x6d1a28))b.position.x = m.store(m.sub(m.q(b.position.x),m.c(0x6d1a78)));}else if(crt_sse2::real(b.position.x)<=c(0x6d1a30))b.position.x = m.store(m.add(m.q(b.position.x),m.c(0x6d1a78)));
  if(crt_sse2::real(b.position.y)>c(0x6d1a68))b.state = 0;b.contactDisabled = p.integers[3]!=b.counters[0];return;
 }
 if(behavior==154||behavior==155){const bool ordinary=behavior==154?b.gridCell()==0xffffffffu:pool.bullets[index-200u].gridCell()==1;b.position.x = m.store(m.i(b.counters[0]*48u+(ordinary?24u:0u-2976u)));const auto& anchor=pool.bullets[1000];b.position.y = m.store(m.add(m.add(m.q(anchor.values[9]),m.c(0x6d1828)),m.i(b.counters[1]*48u)));return;}
 if(behavior==156||behavior==159||behavior==165){
  if(behavior==156)b.angle = m.store(m.add(m.q(p.reals[0]),m.q(b.values[2])));
  auto enemy_index=phase.boss_index;auto angle=behavior==156?m.store(m.add(m.add(m.q(p.reals[0]),m.q(b.values[2])),m.q(b.values[1]))):b.values[0];auto trig=math.cosine(angle);
  b.position.x = m.store(m.add(m.mul(trig,m.q(b.values[behavior==156?0:1])),m.q(stageEnemy(enemies,boss,enemy_index).position.x)));
  enemy_index=phase.boss_index;angle=behavior==156?m.store(m.add(m.add(m.q(p.reals[0]),m.q(b.values[2])),m.q(b.values[1]))):b.values[0];trig=math.sine(angle);
  b.position.y = m.store(m.add(m.mul(trig,m.q(b.values[behavior==156?0:1])),m.q(stageEnemy(enemies,boss,enemy_index).position.y)));
  if(behavior==159){b.values[0] = m.store(m.add(m.q(b.values[0]),m.c(0x6d1b30)));b.values[1] = m.store(m.add(m.q(b.values[1]),m.c(0x6d1b28)));if(crt_sse2::real(b.values[1])>c(0x6d19d0))b.state = 0;}
  else if(behavior==165){b.values[0] = m.store(m.sub(m.q(b.values[0]),m.c(0x6d1aa0)));b.values[1] = m.store(m.add(m.q(b.values[1]),m.c(0x6d1b00)));if(crt_sse2::real(b.values[1])>c(0x6d1af8))b.state = 0;}return;
 }
 if(behavior==157){auto trig=math.cosine(m.store(m.add(m.q(p.reals[0]),m.q(b.values[0]))));b.position.x = m.store(m.add(m.mul(trig,m.q(p.reals[1])),m.q(b.position.x)));trig=math.sine(m.store(m.add(m.q(p.reals[0]),m.q(b.values[0]))));b.position.y = m.store(m.add(m.mul(trig,m.q(p.reals[1])),m.q(b.position.y)));if(b.age==420)b.state = 0;return;}
 if(behavior==164){b.position.x = m.store(m.add(m.q(b.position.x),m.q(b.velocity.x)));b.position.y = m.store(m.add(m.q(b.position.y),m.q(b.velocity.y)));if(signed_word(b.age)<=50){b.velocity.x = m.store(m.mul(m.q(b.velocity.x),m.c(0x6d1b08)));b.velocity.y = m.store(m.mul(m.q(b.velocity.y),m.c(0x6d1b08)));return;}
  if(crt_sse2::real(b.velocity.y)>=0.){if(crt_sse2::real(b.position.y)>c(0x6d18c8))b.state = 0;}else if(crt_sse2::real(b.position.y)<c(0x6d1840))b.state = 0;
  if(crt_sse2::real(b.velocity.x)>=0.){if(crt_sse2::real(b.position.x)>c(0x6d1a38))b.state = 0;}else if(crt_sse2::real(b.position.x)<c(0x6d1840))b.state = 0;return;
 }
 THKKD_THROW((std::out_of_range("EX middle final behavior outside verified closure")));
}
}
