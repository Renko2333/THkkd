// 原637400..638E2A：终符敌59，保留共用计时器、20次轨迹随机与两组分配顺序。
#pragma once
#include "simulation/math/FloatBits.hpp"
#include "simulation/Color.hpp"
#include "simulation/math/Trigonometry.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/math/PreciseMath.hpp"
#include "simulation/enemy/EnemyPool.hpp"
#include "simulation/effects/EffectPool.hpp"
#include "simulation/projectile/ProjectileEmitter.hpp"
namespace kaikeidou {
inline void update_stage3_boss_enemy_final(Enemy& e,ProjectilePools& pool,EffectPool& effects,
    std::uint64_t px,std::uint64_t py,StageState& p,Random& random,RandomPrecision precision){
 const PreciseMath m{static_cast<unsigned>(precision)};
 const auto age=[&](){return signedWord(e.age);};
 const auto set_real=[&](unsigned i,std::uint64_t value){p.reals[i]=value;};
 const auto fire=[&](std::uint32_t count,double spacing,std::uint64_t angle){
  emit_projectiles(pool,{{12,0,{{0,0,180}},0,255,1,41},p.reals[1],fp::bits(448.0),count,fp::bits(spacing),fp::bits(1.2),angle,1,LaunchPattern::Straight},px,py,p,random,precision);
 };
 if(age()<=69){
  e.position.x = m.store(m.add(m.load(e.position.x),m.load(e.parameters.values[0])));e.position.y = m.store(m.add(m.load(e.position.y),m.load(e.parameters.values[1])));
  if(e.age==62){p.reals[1]=m.store(m.integer(!(fp::real(p.reals[1])<=192.)?0u:384u));const auto x=p.reals[1];const auto color=packedColor(0,0,255);allocate_effect(effects,pool.sounds,{10,color,x,fp::bits(448.0)});}
 }else if(e.age==100){
  const auto dx=m.store(m.sub(m.load(px),m.load(p.reals[1]))),dy=m.store(m.sub(m.load(py),m.constant(448.0)));e.parameters.values[2] = m.store(trig::atan2(dy,dx));fire(1,0.05,e.parameters.values[2]);
 }else if(e.age==110)fire(2,0.05,e.parameters.values[2]);
 else if(e.age==120)fire(2,0.04,e.parameters.values[2]);
 else if(e.age==130)fire(1,0.03,e.parameters.values[2]);
 else if(e.age==140){
  fire(4,0.04,e.parameters.values[2]);
  if(signedWord(p.difficulty)>=2){
   p.integers[0]=1;
   const std::array<double,4> subtracts{{20.0,40.0,60.0,80.0}},maxima{{40.0,80.0,120.0,160.0}};
   for(unsigned i=0;i<4;++i){const auto offset=m.store(m.sub(m.load(e.position.x),m.constant(subtracts[i])));const auto value=random.real_number(fp::bits(maxima[i]),precision);set_real(10+i,m.store(m.add(value,m.load(offset))));}
   const std::array<double,3> subtracts2{{100.0,120.0,140.0}},maxima2{{200.0,240.0,280.0}};
   for(unsigned i=0;i<3;++i){const auto offset=m.store(m.sub(m.div(m.add(m.load(e.position.x),m.constant(192.0)),m.constant(2.0)),m.constant(subtracts2[i])));const auto value=random.real_number(fp::bits(maxima2[i]),precision);set_real(14+i,m.store(m.add(value,m.load(offset))));}
   const std::array<double,3> offsets{{92.0,72.0,52.0}};
   for(unsigned i=0;i<3;++i){const auto value=random.real_number(fp::bits(maxima2[i]),precision);set_real(17+i,m.store(m.add(value,m.constant(offsets[i]))));}
   const std::array<double,10> y_offsets{{-60.0,30.0,120.0,210.0,300.0,390.0,480.0,300.0,390.0,480.0}};
   for(unsigned i=0;i<10;++i){const auto value=random.real_number(fp::bits(40.0),precision);set_real(20+i,m.store(m.add(value,m.constant(y_offsets[i]))));}
  }
 }else if(e.age==150)fire(6,0.045,e.parameters.values[2]);
 else if(e.age==160)fire(8,0.05,e.parameters.values[2]);
 else if(e.age==170||e.age==180||e.age==190){
  const auto n=e.age==170?3u:e.age==180?2u:1u;const auto spacing=e.age==170?0.04:0.03;const auto offset=e.age==170?0.18:e.age==180?0.23:0.28;
  fire(n,spacing,e.parameters.values[2]);fire(n,spacing,m.store(m.sub(m.load(e.parameters.values[2]),m.constant(offset))));fire(n,spacing,m.store(m.add(m.load(e.parameters.values[2]),m.constant(offset))));
 }else if(e.age==200)fire(2,0.05,e.parameters.values[2]);
 else if(e.age==210)fire(2,0.09,e.parameters.values[2]);
 else if(e.age==220)fire(2,0.12,e.parameters.values[2]);
 else if(e.age==e.parameters.counters[0]){
  e.age = 0xffffffffu;const bool left=fp::real(e.position.x)<=192.;const auto value=random.real_number(fp::bits(60.0),precision);
  const auto target=left?m.sub(m.constant(312.0),value):m.add(value,m.constant(72.0));e.parameters.values[0] = m.store(m.div(m.sub(target,m.load(e.position.x)),m.constant(70.0)));
  const auto y=random.real_number(fp::bits(30.0),precision);e.parameters.values[1] = m.store(m.div(m.sub(m.add(y,m.constant(140.0)),m.load(e.position.y)),m.constant(70.0)));
 }
 if(!signedRemainder(p.frame,e.parameters.counters[1])){
  for(unsigned side=0;side<2;++side){
   const auto height_bits=random.integer_bits(side?30u:60u,precision,true)+(side?15u:0u);const auto height=m.store(m.integer(height_bits));const auto shade=250u-truncateBits(height)*4u;
   const auto slot=allocate_projectile(pool,{5,2,{{shade,shade,shade}},0,255,0,41});if(slot==-1)continue;auto& b=pool.bullets[static_cast<std::size_t>(slot)];b.behavior = ProjectileBehavior::SwallowForecast;
   const auto offset=m.store(m.sub(m.load(e.position.x),m.constant(side?40.0:80.0)));const auto x=random.real_number(fp::bits(side?80.0:160.0),precision);b.position.x = m.store(m.add(x,m.load(offset)));b.position.y = height;
   const auto degrees=m.store(random.real_number(fp::bits(359.0),precision));const auto angle=radians(degrees,m.precision);
   const auto cosine=trig::cosine(angle);b.velocity.x = m.store(m.mul(cosine,m.constant(side?0.3:0.5)));const auto sine=trig::sine(angle);b.velocity.y = m.store(m.mul(sine,m.constant(side?0.1:0.14)));
  }
 }
 p.reals[0]=m.store(m.add(m.load(p.reals[0]),m.constant(0.051)));if(signedWord(p.difficulty)<2)return;
 const auto trails=[&](ProjectileBehavior behavior,bool visible){
  const std::array<std::uint64_t,3> offsets{{0,fp::bits(0.333),fp::bits(0.666)}};
  for(unsigned i=0;i<(visible?6u:3u);++i){const auto slot=allocate_projectile(pool,{visible?(i<3?2u:1u):0u,visible||i==0?1:0,{{255,255,200}},2,visible?255u:128u,0,41});if(slot==-1)continue;auto& b=pool.bullets[static_cast<std::size_t>(slot)];b.behavior = behavior;b.values[0] = offsets[i%3];if(!visible)b.contactDisabled = 1;}
 };
 if(age()>=180&&age()<=209&&age()%2==0)trails(ProjectileBehavior::ShortTrail,false);
 else if(p.difficulty==3&&age()>=220&&age()<=249&&age()%2==0)trails(ProjectileBehavior::LongTrail,false);
 else if(p.integers[0]==1&&age()>=30&&age()<=49&&age()%2==0){if(e.age==30){e.animation = 3;e.animationTicks = 0;e.animationFrame = 0;}trails(ProjectileBehavior::ShortTrail,true);}
 else if(p.difficulty==3&&p.integers[0]==1&&age()>=70&&age()<=89&&age()%2==0){if(e.age==70){e.animation = 3;e.animationTicks = 0;e.animationFrame = 0;}trails(ProjectileBehavior::LongTrail,true);}
}
}
