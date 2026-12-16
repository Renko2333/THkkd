// 原敌60..67；保留移动后的除法故障、两次独立发射判定与趋近调用落点。
#pragma once
#include "simulation/math/FloatBits.hpp"
#include "simulation/math/Trigonometry.hpp"
#include "simulation/stages/Selection.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/math/PreciseMath.hpp"
#include "simulation/math/Angles.hpp"
#include "simulation/ThrowGuard.hpp"
#include "simulation/enemy/EnemyPool.hpp"
#include "simulation/projectile/ProjectileEmitter.hpp"
namespace kaikeidou {
inline void update_stage4_first_enemy(EnemyBehavior behavior,Enemy& e,ProjectilePools& pool,std::uint64_t px,std::uint64_t py,
 StageState& p,Random& random,RandomPrecision precision){
 const PreciseMath m{static_cast<unsigned>(precision)};
 const auto q=[&](std::uint64_t o){return m.load(o);};const auto put=[&](std::uint64_t& o,binary_float::Number n){o = m.store(n);};
 const auto age=[&](){return signedWord(e.age);};const auto num=[&](std::array<std::uint32_t,6> v){return selectRank<std::uint32_t>(p.difficulty,v);};const auto real=[&](std::array<std::uint64_t,6> v){return selectRank<std::uint64_t>(p.difficulty,v);};
 const auto emit=[&](std::uint32_t kind,std::int32_t group,std::array<std::uint32_t,3> color,std::uint32_t blend,std::uint32_t count,std::uint64_t spacing,std::uint64_t speed,std::uint64_t angle,std::uint32_t absolute,LaunchPattern pattern){emit_projectiles(pool,{{kind,group,color,blend,255,1,41},e.position.x,e.position.y,count,spacing,speed,angle,absolute,pattern},px,py,p,random,precision);};
 const auto cull_x=[&](){const auto x=fp::real(e.position.x);if(x< -30.||x>414.)e.active = 0;};
 if(behavior == EnemyBehavior::FourthStageFormation){put(e.position.x,m.add(q(e.position.x),q(e.parameters.values[0])));put(e.position.y,m.add(q(e.position.y),q(e.parameters.values[1])));if(!signedRemainder(e.age,p.integers[0])){emit(3,0,{{255,0,255}},0,3,fp::bits(2.0943951023932),p.reals[2],e.parameters.values[2],1,LaunchPattern::Accelerating);put(e.parameters.values[2],m.add(q(e.parameters.values[2]),m.constant(0.35)));}cull_x();return;}
 if(behavior == EnemyBehavior::OrbitGuard){
  const auto cosine=m.store(trig::cosine(e.parameters.values[2]));const auto sx=trig::sine(e.parameters.values[3]);put(e.position.x,m.add(m.mul(m.mul(sx,m.load(cosine)),m.constant(128.0)),q(e.parameters.values[0])));
  const auto sine=m.store(trig::sine(e.parameters.values[2]));const auto sy=trig::sine(e.parameters.values[3]);put(e.position.y,m.add(m.mul(m.mul(sy,m.load(sine)),m.constant(128.0)),q(e.parameters.values[1])));
  e.parameters.values[0] = easeToward(e.parameters.values[0],px,fp::bits(60.0),m.precision);const auto distance=magnitudeBits(m.store(m.sub(q(e.parameters.values[0]),m.load(px))));put(e.parameters.values[2],m.add(m.mul(m.sub(m.constant(384.0),m.load(distance)),m.constant(0.0001)),q(e.parameters.values[2])));put(e.parameters.values[3],m.add(q(e.parameters.values[3]),m.constant(0.009)));
  if(fp::real(e.parameters.values[0])>0.&&!signedRemainder(e.age,e.parameters.counters[0]))emit(2,0,{{210,16,230}},2,1,0,fp::bits(1.2),fp::bits(angle::halfPi),1,LaunchPattern::Straight);
  if(signedWord(p.frame)>=3600){put(e.parameters.values[1],m.sub(q(e.parameters.values[1]),m.constant(2.0)));if(fp::real(e.parameters.values[1])< -170.)e.active = 0;}
  else if(fp::real(e.parameters.values[1])<60.)put(e.parameters.values[1],m.add(q(e.parameters.values[1]),m.constant(2.0)));return;
 }
 if(behavior == EnemyBehavior::SineDescent){const auto sine=trig::sine(e.parameters.values[1]);put(e.position.x,m.add(m.mul(sine,m.constant(9.0)),q(e.parameters.values[0])));put(e.parameters.values[0],m.add(q(e.parameters.values[0]),m.constant(1.6)));put(e.parameters.values[1],m.add(q(e.parameters.values[1]),m.constant(0.05)));if(!signedRemainder(e.age,p.integers[0])){emit(1,0,{{255,0,0}},0,4,fp::bits(angle::pi),p.reals[2],e.parameters.values[2],1,LaunchPattern::Accelerating);put(e.parameters.values[2],m.add(q(e.parameters.values[2]),m.constant(0.3)));}if(fp::real(e.position.x)>424.)e.active = 0;return;}
 if(behavior == EnemyBehavior::StraightDescent){put(e.position.y,m.add(q(e.position.y),m.constant(2.0)));if(!signedRemainder(e.age,p.integers[0])&&fp::real(e.position.y)<268.){const auto count=num({{3,5,7,7,0,0}});emit(10,0,{{16,16,255}},0,count,fp::bits(0.35),p.reals[0],0,0,LaunchPattern::Straight);}if(fp::real(e.position.y)>478.)e.active = 0;return;}
 if(behavior == EnemyBehavior::DiagonalVolley){put(e.position.x,m.add(q(e.position.x),q(e.parameters.values[0])));put(e.position.y,m.add(q(e.position.y),q(e.parameters.values[1])));put(e.parameters.values[1],m.add(q(e.parameters.values[1]),q(e.parameters.values[2])));if(!signedRemainder(e.age,p.integers[2])&&fp::real(e.position.y)<328.){const auto angle=real({{0,0,fp::bits(angle::quarterPi),fp::bits(angle::quarterPi),0,0}});const auto speed=p.reals[0];const auto spacing=real({{fp::bits(angle::pi),fp::bits(angle::pi),fp::bits(angle::halfPi),fp::bits(angle::halfPi),0,0}});const auto count=num({{2,2,4,4,0,0}});emit(16,0,{{100,200,0}},0,count,spacing,speed,angle,1,LaunchPattern::Ramp);}cull_x();return;}
 if(behavior == EnemyBehavior::SideGuard){
  if(age()<=50){put(e.position.x,m.sub(q(e.position.x),q(e.parameters.values[0])));put(e.position.y,m.add(q(e.position.y),m.constant(2.5)));}
  else if(age()<=200){if(e.age==100){e.maxHp = 40;e.hp = 40;}if(age()>=100&&!signedRemainder(e.age,num({{60,50,35,20,0,0}}))){const auto blue=truncateTowardZero(e.parameters.values[4]),green=truncateTowardZero(e.parameters.values[3]),red=truncateTowardZero(e.parameters.values[2]);emit(11,0,{{red,green,blue}},0,5,fp::bits(0.32),fp::bits(1.1),0,0,LaunchPattern::Ramp);}}
  else{put(e.position.x,m.add(q(e.position.x),q(e.parameters.values[0])));put(e.position.y,m.add(q(e.position.y),q(e.parameters.values[1])));const auto x=fp::real(e.position.x),y=fp::real(e.position.y);if(x< -30.||x>414.||y< -30.)e.active = 0;}return;
 }
 if(behavior == EnemyBehavior::DownwardGuard){
  if(age()<=50)put(e.position.y,m.add(q(e.position.y),m.constant(3.0)));
  else if(age()<=990){if(age()>=100){if(!signedRemainder(e.age,e.parameters.counters[0])){const auto angle=e.parameters.values[0];const auto speed=real({{fp::bits(2.4),fp::bits(2.7),fp::bits(3.0),fp::bits(3.3),0,0}});emit(1,1,{{255,0,0}},0,5,fp::bits(1.2566370614359201),speed,angle,1,LaunchPattern::Straight);const auto second_angle=m.store(m.add(q(e.parameters.values[0]),q(e.parameters.values[0])));const auto second_speed=real({{fp::bits(2.1),fp::bits(2.4),fp::bits(2.7),fp::bits(3.0),0,0}});emit(0,3,{{0,255,255}},0,5,fp::bits(1.2566370614359201),second_speed,second_angle,1,LaunchPattern::Straight);put(e.parameters.values[0],m.sub(q(e.parameters.values[0]),m.constant(0.15)));}if(!signedRemainder(e.age,e.parameters.counters[1])){const auto speed=real({{fp::bits(3.1),fp::bits(3.4),fp::bits(3.7),fp::bits(4.0),0,0}});emit(11,2,{{170,0,255}},0,1,0,speed,0,0,LaunchPattern::Straight);}}}
  else{put(e.position.x,m.sub(q(e.position.x),m.constant(2.0)));put(e.position.y,m.add(q(e.position.y),m.constant(0.8)));if(fp::real(e.position.x)< -30.)e.active = 0;}return;
 }
 if(behavior == EnemyBehavior::CenterGuard){
  if(age()<=99){e.position.x = easeToward(e.position.x,fp::bits(192.0),fp::bits(20.0),m.precision);e.position.y = easeToward(e.position.y,fp::bits(80.0),fp::bits(30.0),m.precision);}
  else if(age()<=1200){e.position.x = easeToward(e.position.x,px,fp::bits(40.0),m.precision);if(age()>=100&&!signedRemainder(e.age,e.parameters.counters[0])){emit(3,0,{{128,0,0}},0,5,fp::bits(1.2566370614359201),fp::bits(1.5),e.parameters.values[0],0,LaunchPattern::FourthStageWave);put(e.parameters.values[0],m.sub(q(e.parameters.values[0]),m.constant(0.3)));}}
  else if(age()>=1350){e.position.x = easeToward(e.position.x,fp::bits(434.0),fp::bits(50.0),m.precision);e.position.y = easeToward(e.position.y,fp::bits(10.0),fp::bits(20.0),m.precision);put(e.position.x,m.add(q(e.position.x),m.constant(0.2)));if(fp::real(e.position.x)>414.)e.active = 0;}return;
 }
 THKKD_THROW((std::out_of_range("Stage4 first enemy outside 60..67")));
}
}
