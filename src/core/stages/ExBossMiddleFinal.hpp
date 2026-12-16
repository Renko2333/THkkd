// EX关底9..15的17个普通/次弹行为；保留固定槽读取及缓存敌索引。
#pragma once
#include "simulation/math/Trigonometry.hpp"
#include "core/math/FiniteSqrt.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/math/PreciseMath.hpp"
#include "core/math/CrtSse2Trig.hpp"
#include "simulation/math/Angles.hpp"
#include "core/entities/BossStageContext.hpp"
#include "core/entities/ProjectilePool.hpp"
#include "simulation/player/PlayerState.hpp"
#include "core/shared/ThrowGuard.hpp"
#include "core/stages/ExBossMiddleFinalEmitter.hpp"
#include "core/entities/BossPhaseContext.hpp"
namespace kaikeidou {
inline void update_ex_boss_middle_final_projectile(ProjectilePools& pool,std::uint32_t index,std::uint32_t behavior,EnemyPool& enemies,PlayerState& player,const StageState& p,const BossPhaseContext& phase,BossStageContext& boss,Random& random,RandomPrecision precision){
 const PreciseMath m{static_cast<unsigned>(precision)};
 const bool secondary=behavior==147||behavior==158||behavior==163||behavior==166;

 const auto c=[](double a){return a;};
 auto& zero=pool.secondary[0];
 if(secondary){
  auto& b = pool.secondary[index];
  if(b.phase==0){b.radius = easeToward(b.radius,b.targetRadius,crt_sse2::bits(20.0),m.precision);return;}
  if(b.phase==0xffffffffu){b.radius = easeToward(b.radius,0,crt_sse2::bits(20.0),m.precision);if(crt_sse2::real(b.radius)<=1.)b.active = 0;return;}
  if(b.phase!=1)return;
  if(behavior==147){
   const auto dx=m.store(m.sub(m.load(player.position.x),m.load(b.position.x))),dy=m.store(m.sub(m.load(player.position.y),m.load(b.position.y)));const auto angle=m.store(trig::atan2(dy,dx));
   if(crt_sse2::real(b.values[0])<c(0.01))b.values[0] = m.store(m.add(m.load(b.values[0]),m.constant(1e-06)));
   auto distance=finite_square_root(m.store(m.add(m.mul(m.load(dx),m.load(dx)),m.mul(m.load(dy),m.load(dy)))),m.precision);const auto speed=m.store(m.mul(distance,m.load(b.values[0])));
   auto trig=trig::cosine(angle);b.position.x = m.store(m.add(m.mul(trig,m.load(speed)),m.load(b.position.x)));trig=trig::sine(angle);b.position.y = m.store(m.add(m.mul(trig,m.load(speed)),m.load(b.position.y)));return;
  }
  if(behavior==163){
   if(b.counters[0]==0){b.radius = easeToward(b.radius,b.targetRadius,crt_sse2::bits(30.0),m.precision);return;}
   b.counters[0] = b.counters[0]-1;if(b.counters[0]==0){b.color[0] = crt_sse2::bits(0.5);b.color[1] = crt_sse2::bits(0.5);b.color[2] = crt_sse2::bits(0.5);}
   b.radius = easeToward(b.radius,crt_sse2::bits(80.0),crt_sse2::bits(10.0),m.precision);return;
  }
  auto trig=trig::cosine(b.values[0]);b.position.x = m.store(m.add(m.mul(trig,m.load(b.values[1])),m.constant(192.0)));
  trig=trig::sine(b.values[0]);b.position.y = m.store(m.add(m.mul(trig,m.load(b.values[1])),m.constant(behavior==158?90.0:224.0)));
  if(behavior==158){b.values[0] = m.store(m.add(m.mul(m.load(b.values[2]),m.load(zero.values[3])),m.load(b.values[0])));if(crt_sse2::real(zero.values[3])<1.)zero.values[3] = m.store(m.add(m.load(zero.values[3]),m.constant(0.001)));}
  else{
   const auto divisor=b.values[4],target=b.values[2];b.values[0] = easeToward(b.values[0],target,divisor,m.precision);
   const auto radial_divisor=b.values[5],radius=b.values[3];b.values[1] = easeToward(b.values[1],radius,radial_divisor,m.precision);
   b.values[4] = easeToward(b.values[4],crt_sse2::bits(40.0),crt_sse2::bits(40.0),m.precision);b.values[5] = easeToward(b.values[5],crt_sse2::bits(40.0),crt_sse2::bits(40.0),m.precision);
  }return;
 }
 auto& b=pool.bullets[index];
 if(behavior==121){b.angle = m.store(m.add(m.mul(m.integer(b.counters[0]),m.load(p.reals[0])),m.constant(0.1963495408493625)));b.position.y = m.store(m.add(m.load(b.position.y),m.load(b.velocity.y)));if(crt_sse2::real(b.position.y)>crt_sse2::real(b.values[9]))b.state = 0;return;}
 if(behavior==122){b.angle = m.store(m.add(m.mul(m.load(b.values[0]),m.load(b.values[2])),m.load(b.angle)));if(crt_sse2::real(b.values[2])<1.)b.values[2] = m.store(m.add(m.load(b.values[2]),m.constant(0.01)));const auto target=m.store(m.add(m.load(player.position.x),m.load(b.values[1])));b.position.x = easeToward(b.position.x,target,crt_sse2::bits(30.0),m.precision);return;}
 if(behavior==148){
  const auto position=[&](){auto angle=m.store(m.add(m.load(p.reals[0]),m.load(b.values[0])));auto trig=trig::cosine(angle);b.position.x = m.store(m.add(m.mul(trig,m.load(b.values[2])),m.load(zero.position.x)));angle=m.store(m.add(m.load(p.reals[0]),m.load(b.values[0])));trig=trig::sine(angle);b.position.y = m.store(m.add(m.mul(trig,m.load(b.values[2])),m.load(zero.position.y)));};
  if(b.counters[0]==0){b.values[2] = easeToward(b.values[2],p.reals[2],crt_sse2::bits(15.0),m.precision);position();return;}
  if(b.counters[0]!=1)return;
  b.values[2] = easeToward(b.values[2],crt_sse2::bits(80.0),crt_sse2::bits(10.0),m.precision);
  if(crt_sse2::real(b.values[2])<=c(150.0)){
   b.values[2] = crt_sse2::bits(150.0);b.counters[0] = 0;const bool alternate=b.counters[1]!=0;
   for(unsigned j=0;j<6;++j){
    const auto direction=m.store(m.add(m.add(m.load(p.reals[0]),m.load(b.values[0])),m.constant(angle::pi)));
    auto angle=m.store(m.add(m.load(p.reals[0]),m.load(b.values[0])));auto trig=trig::sine(angle);const auto y=m.store(m.add(m.mul(trig,m.constant(120.0)),m.load(zero.position.y)));
    angle=m.store(m.add(m.load(p.reals[0]),m.load(b.values[0])));trig=trig::cosine(angle);const auto x=m.store(m.add(m.mul(trig,m.constant(120.0)),m.load(zero.position.x)));
    ex_boss_middle_final_emit(pool,{{10,2,{{255,alternate?0u:255u,0}},0,255,1,41},x,y,alternate?7u:8u,crt_sse2::bits(0.4),crt_sse2::bits(alternate?1.1:1.5),direction,1,0},player,p,random,precision);
   }
   if(alternate)b.counters[1] = 0;
  }
  position();return;
 }
 if(behavior==150){const auto dx=m.store(m.sub(m.load(zero.position.x),m.load(b.position.x))),dy=m.store(m.sub(m.load(zero.position.y),m.load(b.position.y)));const auto angle=m.store(trig::atan2(dy,dx));const auto distance=finite_square_root(m.store(m.add(m.mul(m.load(dx),m.load(dx)),m.mul(m.load(dy),m.load(dy)))),m.precision);const auto speed=m.store(m.mul(distance,m.constant(0.01)));auto trig=trig::cosine(angle);b.position.x = m.store(m.add(m.mul(trig,m.load(speed)),m.load(b.position.x)));trig=trig::sine(angle);b.position.y = m.store(m.add(m.mul(trig,m.load(speed)),m.load(b.position.y)));return;}
 if(behavior==152||behavior==153){b.position.x = m.store(m.add(m.load(b.position.x),m.load(b.velocity.x)));b.position.y = m.store(m.add(m.load(b.position.y),m.load(b.velocity.y)));
  if(behavior==152){if(crt_sse2::real(b.position.x)>=c(392.0))b.position.x = m.store(m.sub(m.load(b.position.x),m.constant(400.0)));}else if(crt_sse2::real(b.position.x)<=c(-8.0))b.position.x = m.store(m.add(m.load(b.position.x),m.constant(400.0)));
  if(crt_sse2::real(b.position.y)>c(464.0))b.state = 0;b.contactDisabled = p.integers[3]!=b.counters[0];return;
 }
 if(behavior==154||behavior==155){const bool ordinary=behavior==154?b.gridCell()==0xffffffffu:pool.bullets[index-200u].gridCell()==1;b.position.x = m.store(m.integer(b.counters[0]*48u+(ordinary?24u:0u-2976u)));const auto& anchor=pool.bullets[1000];b.position.y = m.store(m.add(m.add(m.load(anchor.values[9]),m.constant(24.0)),m.integer(b.counters[1]*48u)));return;}
 if(behavior==156||behavior==159||behavior==165){
  if(behavior==156)b.angle = m.store(m.add(m.load(p.reals[0]),m.load(b.values[2])));
  auto enemy_index=phase.boss_index;auto angle=behavior==156?m.store(m.add(m.add(m.load(p.reals[0]),m.load(b.values[2])),m.load(b.values[1]))):b.values[0];auto trig=trig::cosine(angle);
  b.position.x = m.store(m.add(m.mul(trig,m.load(b.values[behavior==156?0:1])),m.load(stageEnemy(enemies,boss,enemy_index).position.x)));
  enemy_index=phase.boss_index;angle=behavior==156?m.store(m.add(m.add(m.load(p.reals[0]),m.load(b.values[2])),m.load(b.values[1]))):b.values[0];trig=trig::sine(angle);
  b.position.y = m.store(m.add(m.mul(trig,m.load(b.values[behavior==156?0:1])),m.load(stageEnemy(enemies,boss,enemy_index).position.y)));
  if(behavior==159){b.values[0] = m.store(m.add(m.load(b.values[0]),m.constant(0.0038)));b.values[1] = m.store(m.add(m.load(b.values[1]),m.constant(1.4)));if(crt_sse2::real(b.values[1])>c(420.0))b.state = 0;}
  else if(behavior==165){b.values[0] = m.store(m.sub(m.load(b.values[0]),m.constant(0.006)));b.values[1] = m.store(m.add(m.load(b.values[1]),m.constant(0.75)));if(crt_sse2::real(b.values[1])>c(300.0))b.state = 0;}return;
 }
 if(behavior==157){auto trig=trig::cosine(m.store(m.add(m.load(p.reals[0]),m.load(b.values[0]))));b.position.x = m.store(m.add(m.mul(trig,m.load(p.reals[1])),m.load(b.position.x)));trig=trig::sine(m.store(m.add(m.load(p.reals[0]),m.load(b.values[0]))));b.position.y = m.store(m.add(m.mul(trig,m.load(p.reals[1])),m.load(b.position.y)));if(b.age==420)b.state = 0;return;}
 if(behavior==164){b.position.x = m.store(m.add(m.load(b.position.x),m.load(b.velocity.x)));b.position.y = m.store(m.add(m.load(b.position.y),m.load(b.velocity.y)));if(signedWord(b.age)<=50){b.velocity.x = m.store(m.mul(m.load(b.velocity.x),m.constant(0.97)));b.velocity.y = m.store(m.mul(m.load(b.velocity.y),m.constant(0.97)));return;}
  if(crt_sse2::real(b.velocity.y)>=0.){if(crt_sse2::real(b.position.y)>c(480.0))b.state = 0;}else if(crt_sse2::real(b.position.y)<c(-32.0))b.state = 0;
  if(crt_sse2::real(b.velocity.x)>=0.){if(crt_sse2::real(b.position.x)>c(416.0))b.state = 0;}else if(crt_sse2::real(b.position.x)<c(-32.0))b.state = 0;return;
 }
 THKKD_THROW((std::out_of_range("EX middle final behavior outside verified closure")));
}
}
