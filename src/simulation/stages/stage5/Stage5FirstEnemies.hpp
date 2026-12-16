// 原敌79..84；背景、玩家与参数按服务返回后的原顺序重读。
#pragma once
#include "simulation/math/FloatBits.hpp"
#include "simulation/math/Trigonometry.hpp"
#include "simulation/stages/Selection.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/math/PreciseMath.hpp"
#include "simulation/math/Angles.hpp"
#include "simulation/player/PlayerState.hpp"
#include "simulation/ThrowGuard.hpp"
#include "simulation/projectile/ProjectileEmitter.hpp"
#include "simulation/background/State.hpp"
namespace kaikeidou {
inline void update_stage5_first_enemy(EnemyBehavior behavior,Enemy& e,ProjectilePools& pool,const PlayerState& player,
 StageState& p,const BackgroundState& background,Random& random,RandomPrecision precision){
 const PreciseMath m{static_cast<unsigned>(precision)};const auto c=[](double a){return fp::bits(a);};const auto q=[&](std::uint64_t o){return m.load(o);};const auto put=[&](std::uint64_t& o,binary_float::Number n){o = m.store(n);};
 const auto age=[&](){return signedWord(e.age);};const auto pick=[&](std::array<std::uint32_t,6> v){return selectRank<std::uint32_t>(p.difficulty,v);};const auto real=[&](std::array<std::uint64_t,6> v){return selectRank<std::uint64_t>(p.difficulty,v);};
 const auto emit=[&](std::uint32_t kind,std::array<std::uint32_t,3> color,std::uint32_t blend,std::uint32_t count,std::uint64_t spacing,std::uint64_t speed,std::uint64_t angle,std::uint32_t absolute,LaunchPattern pattern,std::uint32_t delayed){const auto y=e.position.y,x=e.position.x;emit_projectiles(pool,{{kind,2,color,blend,255,delayed,41},x,y,count,spacing,speed,angle,absolute,pattern},player,p,random,precision);};
 const auto spawn69=[&](std::uint32_t kind,std::array<std::uint32_t,3> color,std::uint32_t last){auto index=allocate_projectile(pool,{kind,1,color,0,255,1,41});if(index!=-1){auto& b=pool.bullets[static_cast<std::size_t>(index)];b.position.x = e.position.x;b.position.y = e.position.y;b.behavior = ProjectileBehavior::VortexPair;b.counters[1] = e.age+last;b.clearProtected = 1;}};
 if(behavior == EnemyBehavior::VortexTrio){
  if(age()>=1900){e.position.x = easeToward(e.position.x, background.reals[5], c(30.0), m.precision);e.position.y = easeToward(e.position.y, background.reals[6], c(30.0), m.precision);if(e.age==1990)e.active = 0;}
  else if(age()>=50){if(signedRemainder(e.age,p.integers[3])==0){auto index=allocate_projectile(pool,{2,1,{{e.parameters.counters[0],e.parameters.counters[1],e.parameters.counters[2]}},2,255,1,41});if(index!=-1){auto& b=pool.bullets[static_cast<std::size_t>(index)];b.position.x = e.position.x;b.position.y = e.position.y;b.behavior = ProjectileBehavior::VortexTrio;b.counters[0] = 180;b.counters[1] = 2360;b.values[0] = m.store(m.div(m.sub(m.load(player.position.x),q(e.position.x)),m.integer(b.counters[0])));b.values[1] = m.store(m.div(m.sub(m.load(player.position.y),q(e.position.y)),m.integer(b.counters[0])));b.clearProtected = 1;}}
   if(signedRemainder(e.age,p.integers[4])==0&&signedWord(p.difficulty)>=1){const auto spacing=real({{c(0.5),c(0.5),c(0.4),c(0.35),0,0}});const auto count=pick({{4,4,5,7,0,0}});emit(10,{{e.parameters.counters[0],e.parameters.counters[1],e.parameters.counters[2]}},0,count,spacing,c(1.4),0,0,LaunchPattern::Accelerating,1);}
  }else{e.position.x = easeToward(e.position.x, e.parameters.values[0], c(20.0), m.precision);e.position.y = easeToward(e.position.y, e.parameters.values[1], c(20.0), m.precision);}return;
 }
 if(behavior == EnemyBehavior::VortexPair){auto sine=trig::sine(e.parameters.values[0]);put(e.position.x,m.add(m.mul(sine,m.constant(32.0)),m.load(background.reals[5])));put(e.position.y,m.add(m.mul(m.integer(e.parameters.counters[1]),m.constant(0.8)),q(e.position.y)));put(e.parameters.values[0],m.add(m.mul(m.integer(e.parameters.counters[1]),m.constant(0.035)),q(e.parameters.values[0])));const auto y=fp::real(e.position.y);if(y< -80.||y>528.)e.active = 0;else if(signedRemainder(e.age,e.parameters.counters[0])==8)spawn69(1,{{0,255,0}},3250);return;}
 if(behavior == EnemyBehavior::VortexDrift){put(e.position.x,m.add(q(e.position.x),q(e.parameters.values[0])));put(e.position.y,m.sub(q(e.position.y),m.constant(1.3)));const auto x=fp::real(e.position.x);if(x< -20.||x>404.){e.active = 0;return;}if(e.age!=40&&(e.age!=100||signedWord(p.difficulty)<1))return;
  const auto speed=real({{c(2.7),c(2.7),c(3.15),c(3.6),0,0}});p.reals[0]=c(random.integer_bits(1,precision,true)?angle::halfPi:-angle::halfPi);const auto count=pick({{11,11,15,19,0,0}});
  for(std::uint32_t i=0;signedWord(i)<=signedWord(count);++i){p.integers[0]=0u-i;emit(15,{{128,24,8}},2,1,0,speed,0,0,LaunchPattern::VortexWave,0);}p.reals[0]=m.store(m.add(m.load(p.reals[0]),m.constant(angle::pi)));for(std::uint32_t i=0;signedWord(i)<=signedWord(count);++i){p.integers[0]=0u-i;emit(15,{{8,24,128}},2,1,0,speed,0,0,LaunchPattern::VortexWave,0);}return;
 }
 if(behavior == EnemyBehavior::VortexRing||behavior == EnemyBehavior::VortexFan){put(e.position.x,m.add(q(e.position.x),q(e.parameters.values[0])));put(e.position.y,m.add(q(e.position.y),q(e.parameters.values[1])));if(behavior == EnemyBehavior::VortexRing){put(e.parameters.values[0],m.mul(q(e.parameters.values[0]),m.constant(1.005)));put(e.parameters.values[1],m.mul(q(e.parameters.values[1]),m.constant(1.005)));}const auto x=fp::real(e.position.x),y=fp::real(e.position.y);if(x< -80.||x>464.||y< -80.||y>528.)e.active = 0;else{const auto rem=signedRemainder(e.age,e.parameters.counters[0]);if(behavior == EnemyBehavior::VortexRing?rem==0:static_cast<std::uint32_t>(rem)==e.parameters.counters[1])spawn69(behavior == EnemyBehavior::VortexRing?1u:0u,behavior == EnemyBehavior::VortexRing?std::array<std::uint32_t,3>{{255,0,0}}:std::array<std::uint32_t,3>{{0,0,255}},behavior == EnemyBehavior::VortexRing?4300u:9000u);}return;}
 if(behavior == EnemyBehavior::VortexGuard){e.position.x = background.reals[5];e.position.y = background.reals[6];if(p.frame==5540)e.active = 0;else if(signedRemainder(e.age,2)==0){emit(9,{{255,16,16}},2,1,0,c(3.5),m.store(m.sub(q(e.parameters.values[0]),m.constant(2.0943951023932))),1,LaunchPattern::Straight,0);emit(9,{{16,255,16}},2,1,0,c(3.5),e.parameters.values[0],1,LaunchPattern::Straight,0);emit(9,{{16,16,255}},2,1,0,c(3.5),m.store(m.add(q(e.parameters.values[0]),m.constant(2.0943951023932))),1,LaunchPattern::Straight,0);put(e.parameters.values[0],m.add(q(e.parameters.values[0]),m.constant(0.032)));}return;}
 THKKD_THROW((std::out_of_range("Stage5 first enemy outside 79..84")));
}
}
