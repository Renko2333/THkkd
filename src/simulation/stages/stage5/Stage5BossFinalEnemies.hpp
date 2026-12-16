// 五面关底敌94..98；字段与随机服务顺序按原指令保留。
#pragma once
#include "simulation/math/FloatBits.hpp"
#include "simulation/effects/Sound.hpp"
#include "simulation/math/Trigonometry.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/math/PreciseMath.hpp"
#include "simulation/math/Angles.hpp"
#include "simulation/projectile/ProjectilePool.hpp"
#include "simulation/player/PlayerState.hpp"
#include "simulation/ThrowGuard.hpp"
#include "simulation/projectile/ProjectileEmitter.hpp"
namespace kaikeidou {
inline void update_stage5_boss_final_enemy(EnemyBehavior behavior,Enemy& e,ProjectilePools& pool,const PlayerState& player,
 StageState& p,Random& random,RandomPrecision precision){
 const PreciseMath m{static_cast<unsigned>(precision)};
 const auto q=[&](std::uint64_t off){return m.load(off);};const auto put=[&](std::uint64_t& off,binary_float::Number v){off = m.store(v);};const auto value=[&](std::uint64_t off){return fp::real(off);};
 const auto emit=[&](std::uint32_t kind,std::array<std::uint32_t,3> color,std::uint32_t count,std::uint64_t spacing,std::uint64_t speed,std::uint64_t angle,std::uint32_t absolute,std::uint32_t delayed,std::uint64_t x,std::uint64_t y){emit_projectiles(pool,{{kind,0,color,0,255,delayed,41},x,y,count,spacing,speed,angle,absolute,LaunchPattern::Straight},player,p,random,precision);};
 if(behavior == EnemyBehavior::SeasonalDanceEasy){
  auto sine=trig::sine(e.parameters.values[2]);put(e.position.x,m.add(m.mul(sine,m.constant(170.0)),m.constant(192.0)));
  sine=trig::sine(e.parameters.values[1]);put(e.position.y,m.add(m.mul(sine,m.constant(80.0)),m.constant(100.0)));
  put(e.parameters.values[0],m.add(q(e.parameters.values[0]),m.constant(0.002)));sine=trig::sine(e.parameters.values[0]);put(e.parameters.values[2],m.add(m.add(m.mul(sine,m.constant(0.0045)),m.constant(0.007)),q(e.parameters.values[2])));put(e.parameters.values[1],m.add(q(e.parameters.values[1]),m.constant(0.008)));
  if(signedRemainder(e.age,24)==0){const auto angle=m.store(m.mul(random.real_number(fp::bits(6283.0),precision),m.constant(0.001)));
   for(unsigned side=0;side<2;++side){const auto slot=allocate_projectile(pool,{0,0,{{128,255,128}},0,255,0,41});if(slot==-1)continue;auto& b=pool.bullets[static_cast<std::size_t>(slot)];b.values[0] = side?m.store(m.add(m.load(angle),m.constant(angle::pi))):angle;b.values[1] = m.store(m.add(random.real_number(fp::bits(512.0),precision),m.constant(-64.0)));sine=trig::sine(b.values[0]);b.position.x = m.store(m.mul(sine,m.constant(64.0)));b.position.y = fp::bits(-8.0);b.behavior = ProjectileBehavior::SeasonalWave;}
  }return;
 }
 if(behavior == EnemyBehavior::SeasonalDanceNormal){
  auto direction=trig::sine(e.parameters.values[0]);auto angle_value=m.mul(direction,m.constant(angle::pi));const auto angle=m.store(m.add(angle_value,angle_value));direction=trig::sine(angle);put(e.position.x,m.add(m.mul(direction,m.constant(180.0)),m.constant(192.0)));direction=trig::cosine(angle);put(e.position.y,m.sub(m.constant(224.0),m.mul(direction,m.constant(180.0))));put(e.parameters.values[0],m.add(q(e.parameters.values[0]),m.constant(0.01512)));
  if(signedRemainder(e.age,3)==0){const auto slot=allocate_projectile(pool,{3,2,{{255,255,0}},0,255,1,41});if(slot!=-1){auto& b=pool.bullets[static_cast<std::size_t>(slot)];b.position.x = e.position.x;b.position.y = e.position.y;const auto dx=m.store(m.sub(m.constant(192.0),m.load(b.position.x))),dy=m.store(m.sub(m.constant(224.0),m.load(b.position.y)));const auto target=m.store(trig::atan2(dy,dx));direction=trig::cosine(target);b.velocity.x = m.store(m.mul(direction,m.constant(1.2)));direction=trig::sine(target);b.velocity.y = m.store(m.mul(direction,m.constant(1.2)));b.counters[0] = 120;b.counters[1] = 180;b.behavior = ProjectileBehavior::SeasonalDelay;}}return;
 }
 if(behavior == EnemyBehavior::SeasonalDanceHard){
  auto direction=trig::cosine(e.parameters.values[0]);auto base=m.store(m.add(m.mul(direction,m.add(m.load(p.reals[0]),m.load(p.reals[1]))),m.constant(192.0)));auto angle=m.store(m.mul(m.div(m.add(m.load(p.reals[0]),m.load(p.reals[1])),m.load(p.reals[1])),q(e.parameters.values[1])));direction=trig::cosine(angle);put(e.position.x,m.sub(m.load(base),m.mul(direction,m.load(p.reals[2]))));
  direction=trig::sine(e.parameters.values[0]);base=m.store(m.add(m.mul(direction,m.add(m.load(p.reals[0]),m.load(p.reals[1]))),m.constant(112.0)));angle=m.store(m.mul(m.div(m.add(m.load(p.reals[0]),m.load(p.reals[1])),m.load(p.reals[1])),q(e.parameters.values[1])));direction=trig::sine(angle);put(e.position.y,m.sub(m.load(base),m.mul(direction,m.load(p.reals[2]))));
  put(e.parameters.values[0],m.add(m.mul(m.constant(0.011),q(e.parameters.values[2])),q(e.parameters.values[0])));put(e.parameters.values[1],m.add(m.mul(m.constant(0.024),q(e.parameters.values[2])),q(e.parameters.values[1])));if(value(e.parameters.values[2])<1.)put(e.parameters.values[2],m.add(q(e.parameters.values[2]),m.constant(0.0015)));
  if(signedRemainder(e.age,3)==0){const auto slot=allocate_projectile(pool,{12,0,{{255,64,64}},0,255,1,41});if(slot!=-1){auto& b=pool.bullets[static_cast<std::size_t>(slot)];b.position.x = e.position.x;b.position.y = e.position.y;direction=trig::cosine(p.reals[3]);b.velocity.x = m.store(m.mul(direction,m.constant(2.2)));direction=trig::sine(p.reals[3]);b.velocity.y = m.store(m.mul(direction,m.constant(2.2)));b.angle = p.reals[3];b.counters[0] = 500;b.counters[1] = 540;b.behavior = ProjectileBehavior::SeasonalDelay;}}
  p.reals[3]=m.store(m.sub(m.load(p.reals[3]),m.constant(0.06)));
  if(signedWord(e.age)>=300&&signedRemainder(e.age,40)==0)emit(10,{{0,200,30}},5,fp::bits(1.2566370614359201),fp::bits(2.0),0,0,1,fp::bits(192.0),fp::bits(112.0));return;
 }
 if(behavior == EnemyBehavior::SeasonalDanceLunatic){
  const auto random_shot=[&](double maximum,double bias,std::array<std::uint32_t,3> color,std::uint32_t absolute){const auto angle=m.store(m.add(m.mul(random.real_number(fp::bits(maximum),precision),m.constant(0.01)),m.constant(bias)));const auto speed=m.store(m.add(m.mul(random.real_number(fp::bits(200.0),precision),m.constant(0.001)),m.constant(1.0)));const auto y=e.position.y,x=e.position.x;emit(4,color,1,fp::bits(0.2),speed,angle,absolute,1,x,y);};
  if(e.parameters.counters[0]==0){put(e.position.y,m.sub(q(e.position.y),q(e.parameters.values[1])));put(e.parameters.values[1],m.add(q(e.parameters.values[1]),m.constant(0.08)));random_shot(200.0,-1.0,{{0,0,255}},0);random_shot(160.0,-0.8,{{0,0,255}},0);if(value(e.position.y)< -150.){e.parameters.counters[0] = 1;e.position.x = fp::bits(534.0);e.position.y = fp::bits(20.0);e.parameters.values[0] = fp::bits(2.5);e.parameters.values[1] = 0;}return;}
  if(e.parameters.counters[0]==1||e.parameters.counters[0]==2){const bool left=e.parameters.counters[0]==1;put(e.position.x,left?m.sub(q(e.position.x),q(e.parameters.values[0])):m.add(q(e.position.x),q(e.parameters.values[0])));put(e.position.y,m.add(q(e.position.y),q(e.parameters.values[1])));put(e.parameters.values[0],m.add(q(e.parameters.values[0]),m.constant(0.032)));put(e.parameters.values[1],m.add(q(e.parameters.values[1]),m.constant(0.05)));const std::array<std::uint32_t,3> color=left?std::array<std::uint32_t,3>{{0,255,0}}:std::array<std::uint32_t,3>{{255,0,0}};
   random_shot(180.0,left?-0.9:2.2415926535898003,color,1);if(signedRemainder(p.frame,4)==0)random_shot(220.0,left?-1.1:2.0415926535898,color,1);else if(signedRemainder(p.frame,4)==2)random_shot(140.0,left?-0.7:2.4415926535898,color,1);
   if(left&&value(e.position.x)< -150.){e.parameters.counters[0] = 2;e.position.x = fp::bits(-150.0);e.position.y = fp::bits(20.0);e.parameters.values[0] = fp::bits(2.5);e.parameters.values[1] = 0;}
   else if(!left&&value(e.position.x)>534.){e.parameters.counters[0] = 3;e.position.x = fp::bits(192.0);e.position.y = fp::bits(-150.0);e.parameters.values[0] = 0;e.parameters.values[1] = fp::bits(10.0);emit(1,{{255,255,0}},25,fp::bits(0.13),fp::bits(1.35),fp::bits(angle::halfPi),1,0,fp::bits(192.0),fp::bits(-16.0));emit(1,{{255,255,0}},26,fp::bits(0.11),fp::bits(1.58),fp::bits(angle::halfPi),1,0,fp::bits(192.0),fp::bits(-64.0));}return;
  }
  if(e.parameters.counters[0]==3){put(e.position.y,m.add(q(e.position.y),q(e.parameters.values[1])));put(e.parameters.values[1],m.mul(q(e.parameters.values[1]),m.constant(0.96)));if(value(e.parameters.values[1])<=.02){e.parameters.counters[0] = 0;e.parameters.values[0] = 0;e.parameters.values[1] = 0;}}return;
 }
 if(behavior == EnemyBehavior::Cider){
  const auto phase=e.parameters.counters[0];
  const auto approach=[&](std::uint64_t target,double divisor){e.position.x = easeToward(e.position.x, target, fp::bits(divisor), m.precision);};
  const auto signal=[&](std::uint32_t column){auto& target=pool.bubbles[e.parameters.counters[1]*4u+column];target.phase = BubblePhase::Burst;};
  const auto create_secondaries=[&](bool reverse){
   for(unsigned row=0;row<4;++row)for(unsigned column=0;column<4;++column){auto& b=pool.bubbles[column+row*4];b.values[0] = m.store(m.sub(m.load(b.values[0]),m.constant(82.0)));}
   if(signedWord(p.difficulty)<1)return;
   for(unsigned i=0;i<3;++i){if(i==1&&signedWord(p.difficulty)<2)break;if(i==2&&p.difficulty!=3)break;auto& b=pool.bubbles[20+i];b.active = 1;if(i==0)pool.sounds.raise(SoundCue::Bubble);b.position.x = fp::bits(i==0?192.0:i==1?(reverse?128.0:256.0):(reverse?64.0:320.0));b.position.y = fp::bits(418.0);b.radius = 0;b.targetRadius = fp::bits(48.0);b.behavior = BubbleBehavior::CiderBurst;b.touching = 0;b.phase = BubblePhase::Forming;b.color[0] = fp::bits(0.9);b.color[1] = fp::bits(0.9);b.color[2] = fp::bits(0.9);}
  };
  if(phase==0){approach(fp::bits(-160.0),10.0);if(value(e.position.x)<= -150.){e.parameters.counters[0] = 1;e.position.y = fp::bits(64.0);e.parameters.values[0] = fp::bits(96.0);signal(0);}return;}
  if(phase>=1&&phase<=3){approach(e.parameters.values[0],10.0);if(compare(q(e.position.x),m.sub(q(e.parameters.values[0]),m.constant(0.1)))>0){e.parameters.counters[0] = phase+1;if(phase<3){e.parameters.values[0] = fp::bits(phase==1?192.0:288.0);signal(phase);}}return;}
  if(phase==4){approach(fp::bits(544.0),10.0);if(value(e.position.x)>534.){e.parameters.counters[0] = 5;e.position.y = fp::bits(408.0);create_secondaries(false);}return;}
  if(phase==5){approach(fp::bits(192.0),20.0);if(value(e.position.x)<=193.){e.parameters.counters[0] = 10;e.parameters.counters[1] = e.parameters.counters[1]+1u;if(e.parameters.counters[1]==4)e.parameters.counters[1] = 0;}return;}
  if(phase==10){approach(fp::bits(544.0),10.0);if(value(e.position.x)>534.){e.parameters.counters[0] = 11;e.position.y = fp::bits(64.0);e.parameters.values[0] = fp::bits(336.0);signal(3);}return;}
  if(phase>=11&&phase<=14){approach(e.parameters.values[0],10.0);if(compare(q(e.position.x),m.add(q(e.parameters.values[0]),m.constant(0.1)))<=0){e.parameters.counters[0] = phase+1;if(phase<14){e.parameters.values[0] = fp::bits(phase==11?240.0:phase==12?144.0:48.0);signal(13-phase);}}return;}
  if(phase==15){approach(fp::bits(-160.0),10.0);if(value(e.position.x)<= -150.){e.parameters.counters[0] = 16;e.position.y = fp::bits(408.0);create_secondaries(true);}return;}
  if(phase==16){approach(fp::bits(192.0),20.0);if(value(e.position.x)>191.){e.parameters.counters[0] = 0;e.parameters.counters[1] = e.parameters.counters[1]+1u;if(e.parameters.counters[1]==4)e.parameters.counters[1] = 0;}return;}
  return;
 }
 THKKD_THROW((std::out_of_range("Stage5 final enemy outside94..98")));
}
}
