// 六面关底普通弹93..99；每个原浮点存回与服务后读取分别保留。
#pragma once
#include "simulation/math/FloatBits.hpp"
#include "simulation/math/Trigonometry.hpp"
#include "simulation/math/FiniteSqrt.hpp"
#include "simulation/stages/Selection.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/math/PreciseMath.hpp"
#include "simulation/player/PlayerState.hpp"
#include "simulation/ThrowGuard.hpp"
#include "simulation/projectile/ProjectileEmitter.hpp"
namespace kaikeidou {
inline void update_stage6_boss_early_projectile(ProjectilePools& pool,std::uint32_t index,ProjectileBehavior behavior,const PlayerState& player,
 StageState& p,Random& random,RandomPrecision precision){
 const PreciseMath m{static_cast<unsigned>(precision)};auto& b=pool.bullets[index];

 const auto selector=[&](){return selectRank<std::uint64_t>(p.difficulty,{{fp::bits(0.7),fp::bits(0.8),fp::bits(0.9),fp::bits(1.0),0,0}});};
 const auto random_shot=[&](bool green){
  const auto position_angle=m.store(m.mul(random.real_number(fp::bits(6283.0),precision),m.constant(0.001)));
  const auto direction=m.store(m.mul(random.real_number(fp::bits(6283.0),precision),m.constant(0.001)));
  const auto radius=m.store(m.mul(random.real_number(fp::bits(4000.0),precision),m.constant(0.01)));
  const bool blue=!green&&b.counters[0]==1;const auto speed=p.reals[0];
  const auto sine=trig::sine(position_angle);const auto y=m.store(m.add(m.mul(sine,m.load(radius)),m.load(b.position.y)));
  const auto cosine=trig::cosine(position_angle);const auto x=m.store(m.add(m.mul(cosine,m.load(radius)),m.load(b.position.x)));
  emit_projectiles(pool,{{9,0,{{green?32u:blue?32u:255u,green?255u:32u,blue?255u:32u}},2,255,1,41},x,y,1,0,speed,direction,1,LaunchPattern::Ramp},player,p,random,precision);
 };
 if(behavior == ProjectileBehavior::BirthArc){
  const auto cosine=trig::cosine(b.values[0]);b.position.x = m.store(m.add(m.mul(cosine,m.load(b.values[1])),m.load(b.position.x)));
  const auto sine=trig::sine(b.values[0]);b.position.y = m.store(m.add(m.mul(sine,m.load(b.values[1])),m.load(b.position.y)));b.values[0] = m.store(m.add(m.load(b.values[0]),m.load(b.values[2])));
  if(signedWord(b.age)<=60){b.values[1] = m.store(m.mul(m.load(b.values[1]),m.constant(0.97)));b.values[2] = m.store(m.mul(m.load(b.values[2]),m.constant(0.99)));}
  else{b.values[1] = easeToward(b.values[1],fp::bits(4.0),fp::bits(40.0),m.precision);b.values[2] = m.store(m.mul(m.load(b.values[2]),m.constant(0.99)));}
  if(signedRemainder(b.age,p.integers[2])==0)random_shot(false);if(signedRemainder(b.age,p.integers[4])==0)random_shot(false);
  if(fp::real(b.position.x)<-80.||fp::real(b.position.x)>464.||fp::real(b.position.y)<-80.||fp::real(b.position.y)>528.)b.state = 0;return;
 }
 if(behavior == ProjectileBehavior::Ribbon){
  if(signedWord(b.age)<=60){const auto cosine=trig::cosine(b.values[4]);b.position.x = m.store(m.add(m.mul(cosine,m.load(b.values[0])),m.constant(192.0)));const auto sine=trig::sine(b.values[4]);b.position.y = m.store(m.add(m.mul(sine,m.load(b.values[0])),m.constant(224.0)));b.values[0] = easeToward(b.values[0],b.values[1],fp::bits(20.0),m.precision);}
  else{const auto cosine=trig::cosine(b.values[4]);b.position.x = m.store(m.add(m.mul(cosine,m.load(b.values[1])),m.constant(192.0)));const auto sine=trig::sine(b.values[4]);b.position.y = m.store(m.add(m.mul(sine,m.load(b.values[1])),m.constant(224.0)));b.values[4] = m.store(m.add(m.load(b.values[4]),m.load(b.values[2])));b.values[2] = easeToward(b.values[2],b.values[3],fp::bits(40.0),m.precision);}
  if(signedRemainder(b.age,p.integers[2])==0)random_shot(false);if(signedRemainder(b.age,p.integers[3])==0)random_shot(false);return;
 }
 if(behavior == ProjectileBehavior::Spiral){
  if(signedWord(b.age)<=59){b.position.x = easeToward(b.position.x,b.values[0],fp::bits(20.0),m.precision);b.position.y = easeToward(b.position.y,b.values[1],fp::bits(20.0),m.precision);return;}
  if(signedRemainder(b.age,p.integers[2])==0||signedRemainder(b.age,p.integers[3])==0){const bool blue=b.counters[0]==0;const auto angle=b.values[2],speed=b.values[4],y=b.position.y,x=b.position.x;emit_projectiles(pool,{{9,0,{{blue?32u:255u,32,blue?255u:32u}},2,255,1,41},x,y,1,0,speed,angle,1,LaunchPattern::DelayRamp},player,p,random,precision);}
  b.values[2] = m.store(m.add(m.load(b.values[2]),m.load(b.values[3])));if(b.age!=200)return;
  const auto offset=fp::bits(random.integer_bits(1,precision,true)?0.9:-0.9);
  for(std::uint32_t i=0;signedWord(i)<=signedWord(p.integers[5]);++i){
   const auto angle=m.store(m.mul(random.real_number(fp::bits(6283.0),precision),m.constant(0.001)));const bool blue=b.counters[0]==0;
   const auto direction=m.store(m.add(m.load(angle),m.load(offset)));const auto selected=selector();const auto speed=m.store(m.mul(m.load(selected),m.load(p.reals[0])));
   const auto sine=trig::sine(angle);const auto y=m.store(m.add(m.mul(sine,m.constant(40.0)),m.load(b.position.y)));const auto cosine=trig::cosine(angle);const auto x=m.store(m.add(m.mul(cosine,m.constant(40.0)),m.load(b.position.x)));
   emit_projectiles(pool,{{9,0,{{blue?32u:255u,32,blue?255u:32u}},2,255,1,41},x,y,1,0,speed,direction,1,LaunchPattern::Ramp},player,p,random,precision);
  }
  if(p.difficulty==2||p.difficulty==3){const bool third=p.difficulty==3;const bool blue=b.counters[0]==0;const auto y=b.position.y,x=b.position.x;emit_projectiles(pool,{{1,0,{{blue?0u:255u,0,blue?255u:0u}},2,255,1,41},x,y,third?13u:5u,fp::bits(third?0.4833219467061231:0.6981317007977333),fp::bits(1.0),0,0,LaunchPattern::Ramp},player,p,random,precision);}
  pool.bullets[index].clear(BulletClear::All);return;
 }
 if(behavior == ProjectileBehavior::DelayRamp){
  if(signedWord(b.age)>=signedWord(b.counters[1])){b.position.x = m.store(m.add(m.load(b.position.x),m.load(b.velocity.x)));b.position.y = m.store(m.add(m.load(b.position.y),m.load(b.velocity.y)));}
  else if(signedWord(b.age)>=signedWord(b.counters[0])){
   if(b.age==b.counters[0]){const auto x=selector();b.velocity.x = m.store(m.mul(m.load(x),m.load(b.velocity.x)));const auto y=selector();b.velocity.y = m.store(m.mul(m.load(y),m.load(b.velocity.y)));}
   const auto factor=m.store(m.div(m.integer(b.age-b.counters[0]),m.integer(b.counters[1]-b.counters[0])));b.position.x = m.store(m.add(m.mul(m.load(b.velocity.x),m.load(factor)),m.load(b.position.x)));b.position.y = m.store(m.add(m.mul(m.load(b.velocity.y),m.load(factor)),m.load(b.position.y)));
  }else{b.position.x = m.store(m.add(m.mul(m.load(b.velocity.x),m.load(b.values[0])),m.load(b.position.x)));b.position.y = m.store(m.add(m.mul(m.load(b.velocity.y),m.load(b.values[0])),m.load(b.position.y)));b.values[0] = m.store(m.mul(m.load(b.values[0]),m.load(p.reals[1])));}
  if(fp::real(b.position.x)<-8.||fp::real(b.position.y)<-8.||fp::real(b.position.x)>392.||fp::real(b.position.y)>456.)b.state = 0;return;
 }
 if(behavior == ProjectileBehavior::OceanArc){
  const auto x_angle=m.store(m.add(m.load(p.reals[1]),m.load(b.values[1])));const auto cosine=trig::cosine(x_angle);b.position.x = m.store(m.add(m.mul(cosine,m.constant(140.0)),m.constant(192.0)));
  const auto base=m.add(m.load(p.reals[1]),m.load(b.values[1]));const auto y_angle=m.store(m.add(base,base));const auto sine=trig::sine(y_angle);b.position.y = m.store(m.add(m.mul(sine,m.constant(80.0)),m.constant(130.0)));
  if(signedRemainder(b.age,p.integers[2])==0)random_shot(false);if(signedRemainder(b.age,p.integers[3])==0)random_shot(false);return;
 }
 if(behavior == ProjectileBehavior::OceanHoming){
  const auto dx=m.store(m.sub(m.load(player.position.x),m.load(b.position.x))),dy=m.store(m.sub(m.load(player.position.y),m.load(b.position.y)));const auto angle=m.store(trig::atan2(dy,dx));
  const auto distance2=m.store(m.add(m.mul(m.load(dx),m.load(dx)),m.mul(m.load(dy),m.load(dy))));const auto root=finite_square_root(distance2,m.precision);const auto speed=m.store(m.mul(root,m.constant(0.007)));
  const auto cosine=trig::cosine(angle);b.position.x = m.store(m.add(m.mul(cosine,m.load(speed)),m.load(b.position.x)));const auto sine=trig::sine(angle);b.position.y = m.store(m.add(m.mul(sine,m.load(speed)),m.load(b.position.y)));
  if(p.difficulty==0)return;if(signedRemainder(b.age,p.integers[2])==0)random_shot(true);if(signedRemainder(b.age,p.integers[3])==0)random_shot(true);return;
 }
 if(behavior == ProjectileBehavior::BirthTarget){b.position.x = easeToward(b.position.x,b.values[0],b.values[1],m.precision);if(compare(m.integer(b.age),m.load(b.values[2]))==0)pool.bullets[index].clear(BulletClear::All);const auto absolute=magnitudeBits(m.store(m.sub(m.load(b.position.x),m.load(b.values[0]))));if(fp::real(absolute)<=30.)b.color = {255,0,0};return;}
 THKKD_THROW((std::out_of_range("Stage6 boss early projectile outside93..99")));
}
}
