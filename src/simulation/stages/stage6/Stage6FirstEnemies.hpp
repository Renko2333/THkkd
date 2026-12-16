// 原六面首段敌99..103；两路发射保留独立随机、参数与玩家坐标重读。
#pragma once
#include "simulation/math/FloatBits.hpp"
#include "simulation/math/Trigonometry.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/math/PreciseMath.hpp"
#include "simulation/math/Angles.hpp"
#include "simulation/player/PlayerState.hpp"
#include "simulation/ThrowGuard.hpp"
#include "simulation/projectile/ProjectileEmitter.hpp"
namespace kaikeidou {
inline void update_stage6_first_enemy(EnemyBehavior behavior,Enemy& e,ProjectilePools& pool,const PlayerState& player,
 StageState& p,Random& random,RandomPrecision precision){
 const PreciseMath m{static_cast<unsigned>(precision)};const auto q=[&](std::uint64_t off){return m.load(off);};const auto put=[&](std::uint64_t& off,binary_float::Number v){off = m.store(v);};const auto value=[&](std::uint64_t off){return fp::real(off);};
 const auto emit=[&](std::uint32_t kind,std::array<std::uint32_t,3> color,std::uint32_t count,std::uint64_t spacing,std::uint64_t speed,std::uint64_t angle,std::uint32_t absolute,LaunchPattern pattern){const auto y=e.position.y,x=e.position.x;emit_projectiles(pool,{{kind,0,color,0,255,1,41},x,y,count,spacing,speed,angle,absolute,pattern},player,p,random,precision);};
 if(behavior == EnemyBehavior::SixthStageGuard){
  if(signedWord(e.age)<=119){e.position.x = easeToward(e.position.x, fp::bits(192.0), fp::bits(20.0), m.precision);const auto divisor=m.store(m.integer(120u-e.age));e.position.y = easeToward(e.position.y, fp::bits(224.0), divisor, m.precision);return;}
  if(signedWord(e.age)>=1600){put(e.position.x,m.sub(q(e.position.x),m.constant(3.5)));const auto target=m.store(m.add(q(e.position.y),m.constant(10.0)));e.position.y = easeToward(e.position.y, target, fp::bits(60.0), m.precision);if(value(e.position.x)< -20.)e.active = 0;return;}
  if(signedRemainder(e.age,120)==0||signedRemainder(e.age,120)==10||signedRemainder(e.age,120)==20||signedRemainder(e.age,120)==30){
   if(signedRemainder(e.age,120)==0){put(e.parameters.values[0],m.mul(random.real_number(fp::bits(6283.0),precision),m.constant(0.001)));put(e.parameters.values[1],m.mul(q(e.parameters.values[1]),m.constant(-1.8)));}
   put(e.parameters.values[0],m.add(q(e.parameters.values[0]),q(e.parameters.values[1])));
   for(std::uint32_t i=0;signedWord(i)<signedWord(e.parameters.counters[0]);++i){const auto slot=allocate_projectile(pool,{1,0,{{64,64,255}},0,255,1,41});if(slot==-1)continue;auto& b=pool.bullets[static_cast<std::size_t>(slot)];b.values[0] = e.position.x;b.values[1] = e.position.y;b.counters[0] = 60;b.counters[1] = 40;b.values[2] = m.store(m.add(m.mul(m.div(m.constant(angle::twoPi),m.integer(e.parameters.counters[0])),m.integer(i)),q(e.parameters.values[0])));b.values[3] = fp::bits(48.0);b.values[4] = fp::bits(-2.6);b.values[5] = 0;b.behavior = ProjectileBehavior::SixthStageGuard;const auto cosine=trig::cosine(b.values[2]);b.position.x = m.store(m.add(m.mul(cosine,m.load(b.values[3])),m.load(b.values[0])));const auto sine=trig::sine(b.values[2]);b.position.y = m.store(m.add(m.mul(sine,m.load(b.values[3])),m.load(b.values[1])));}
  }return;
 }
 if(behavior == EnemyBehavior::SixthStageCross){put(e.position.x,m.add(q(e.position.x),q(e.parameters.values[0])));if(signedWord(e.age)<=20)put(e.parameters.values[0],m.mul(q(e.parameters.values[0]),m.constant(0.96)));if(e.age==30){emit(10,{{96,96,255}},p.integers[2],p.reals[2],p.reals[1],0,0,LaunchPattern::Ramp);const auto speed=m.store(m.sub(m.load(p.reals[1]),m.constant(0.2)));const auto spacing=p.reals[2]^fp::signMask;emit(10,{{96,96,255}},p.integers[3],spacing,speed,0,0,LaunchPattern::Ramp);}if(value(e.position.x)< -20.||value(e.position.x)>404.)e.active = 0;return;}
 if(behavior == EnemyBehavior::SixthStageDive){put(e.position.y,m.add(q(e.position.y),q(e.parameters.values[0])));put(e.parameters.values[0],m.sub(q(e.parameters.values[0]),q(e.parameters.values[1])));if(value(e.parameters.values[0])<=0.&&e.parameters.counters[0]==0){e.parameters.counters[0] = 1;
  if(e.parameters.counters[1]==0){if(p.difficulty==3)emit(1,{{0,0,255}},1,0,fp::bits(1.0),0,0,LaunchPattern::Straight);emit(1,{{64,0,255}},1,0,fp::bits(1.5),0,0,LaunchPattern::Straight);emit(1,{{128,0,255}},1,0,fp::bits(2.0),0,0,LaunchPattern::Straight);if(signedWord(p.difficulty)>=1){emit(1,{{192,0,255}},1,0,fp::bits(2.5),0,0,LaunchPattern::Straight);if(signedWord(p.difficulty)>=2)emit(1,{{255,0,255}},1,0,fp::bits(3.0),0,0,LaunchPattern::Straight);}}
  else{if(signedWord(p.difficulty)>=1){if(signedWord(p.difficulty)>=2){if(p.difficulty==3)emit(20,{{0,255,255}},2,fp::bits(1.2),fp::bits(3.02907079),0,0,LaunchPattern::Straight);emit(20,{{0,192,255}},2,fp::bits(0.9),fp::bits(2.77639852),0,0,LaunchPattern::Straight);}emit(20,{{0,128,255}},2,fp::bits(0.6),fp::bits(2.616879),0,0,LaunchPattern::Straight);}emit(20,{{0,64,255}},2,fp::bits(0.3),fp::bits(2.52839111),0,0,LaunchPattern::Straight);emit(20,{{0,0,255}},1,0,fp::bits(2.5),0,0,LaunchPattern::Straight);}
 }if(value(e.position.y)< -20.)e.active = 0;return;}
 if(behavior == EnemyBehavior::CurveLeft||behavior == EnemyBehavior::CurveRight){const bool right=behavior == EnemyBehavior::CurveRight;put(e.position.x,right?m.add(q(e.position.x),q(e.parameters.values[0])):m.sub(q(e.position.x),q(e.parameters.values[0])));if(signedRemainder(e.age,e.parameters.counters[0])==0){const std::array<std::uint32_t,3> color=right?std::array<std::uint32_t,3>{{255,128,128}}:std::array<std::uint32_t,3>{{128,128,255}};
   auto a=m.div(random.real_number(fp::bits(450.0),precision),m.constant(1000.0));auto angle=m.store(right?m.sub(m.constant(1.7207963267949),a):m.add(a,m.constant(1.4207963267949002)));emit(0,color,1,0,p.reals[0],angle,1,LaunchPattern::Straight);
   a=m.div(random.real_number(fp::bits(450.0),precision),m.constant(1000.0));angle=m.store(right?m.add(a,m.constant(-1.7207963267949)):m.sub(m.constant(-1.4207963267949002),a));emit(0,color,1,0,p.reals[0],angle,1,LaunchPattern::Straight);
  }if(right?value(e.position.x)>404.:value(e.position.x)< -20.)e.active = 0;return;}
 THKKD_THROW((std::out_of_range("Stage6 first enemy outside99..103")));
}
}
