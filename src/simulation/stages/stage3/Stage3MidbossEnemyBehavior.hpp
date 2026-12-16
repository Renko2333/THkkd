// 原敌51/52；按原分配顺序写入弹37、40、41，保留失败分配及阶段回绕。
#pragma once
#include "simulation/math/FloatBits.hpp"
#include "simulation/math/Trigonometry.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/math/PreciseMath.hpp"
#include "simulation/math/Angles.hpp"
#include "simulation/ThrowGuard.hpp"
#include "simulation/enemy/EnemyPool.hpp"
#include "simulation/projectile/ProjectilePattern.hpp"
#include "simulation/player/OptionsMotion.hpp"
namespace kaikeidou {
inline void update_stage3_midboss_enemy(EnemyBehavior behavior,Enemy& enemy,ProjectilePools& pools,
 std::uint64_t player_x,std::uint64_t player_y,StageState& parameters,Random& random,RandomPrecision precision){
 using namespace binary_float;(void)player_y;(void)random;const auto bits=static_cast<unsigned>(precision);
 const auto c=[](double a){return binary64(fp::bits(a));};
 const auto q=[&](std::uint64_t o){return binary64(o);};
 const auto spawn=[&](std::uint32_t kind,std::int32_t group,std::array<std::uint32_t,3> color,std::uint32_t blend,std::uint32_t delayed){return allocate_projectile(pools,{kind,group,color,blend,255,delayed,41});};
 if(behavior == EnemyBehavior::LadleRings){
  enemy.position.x = easeToward(enemy.position.x,enemy.parameters.values[0],fp::bits(15.0),bits);
  if(signedRemainder(enemy.age,parameters.integers[2])==40){
   const auto slot=spawn(2,0,enemy.parameters.counters[0]?std::array<std::uint32_t,3>{{255,0,0}}:std::array<std::uint32_t,3>{{0,255,0}},2,1);
   if(slot!=-1){auto& bullet=pools.bullets[slot];bullet.behavior = ProjectileBehavior::LadleRing;
    bullet.values[0] = to_binary64(divide(subtract(binary64(player_x),q(enemy.position.x),bits),c(80.0),bits));
    bullet.values[1] = fp::bits(-5.0);bullet.position.x = enemy.position.x;bullet.position.y = enemy.position.y;bullet.counters[0] = enemy.parameters.counters[0];enemy.parameters.counters[0] = 1u-enemy.parameters.counters[0];
   }
  }
  if(static_cast<std::uint32_t>(signedRemainder(enemy.age,parameters.integers[2]))==parameters.integers[2]-1u)
   enemy.parameters.values[0] = to_binary64(divide(add(binary64(player_x),q(enemy.position.x),bits),c(2.0),bits));
  return;
 }
 if(behavior != EnemyBehavior::BottomlessLadle)THKKD_THROW((std::out_of_range("Stage3 midboss enemy outside 51..52")));
 const auto age=signedWord(enemy.age);
 if(age<=39){enemy.position.x = easeToward(enemy.position.x,enemy.parameters.values[0],fp::bits(12.0),bits);return;}
 const auto ring=[&](std::uint32_t delay,double right,double left,std::int32_t group){
  const auto slot=spawn(1,group,{{200,100,0}},0,0);if(slot==-1)return;auto& b=pools.bullets[slot];
  b.behavior = ProjectileBehavior::LadleWait;b.position.x = enemy.position.x;b.position.y = enemy.position.y;b.counters[0] = delay-enemy.age;b.values[4] = enemy.parameters.counters[0]==1?fp::bits(right):fp::bits(left);
  b.values[0] = to_binary64(multiply(trig::cosine(b.values[4]),c(12.0),bits));
  b.values[1] = to_binary64(multiply(trig::sine(b.values[4]),c(12.0),bits));
  b.values[2] = to_binary64(add(multiply(trig::cosine(b.values[4]),c(184.0),bits),q(enemy.position.x),bits));
  b.values[3] = to_binary64(add(multiply(trig::sine(b.values[4]),c(184.0),bits),q(enemy.position.y),bits));
  b.values[4] = to_binary64(add(binary64(b.values[4]),c(angle::pi),bits));
 };
 const auto aimed=[&](bool circle){
  const auto slot=spawn(2,2,{{255,0,0}},2,1);if(slot==-1)return;auto& b=pools.bullets[slot];b.behavior = ProjectileBehavior::LadleRelease;
  if(!circle){b.position.x = to_binary64(add(integer(enemy.parameters.counters[0]*45u),q(enemy.position.x),bits));b.position.y = enemy.position.y;}
  else{
   const bool right=enemy.parameters.counters[0]==1;
   const auto base=to_binary64(right?subtract(q(enemy.position.x),c(184.0),bits):add(q(enemy.position.x),c(184.0),bits));
   auto angle=multiply(integer(enemy.age-40u),c(angle::quarterPi),bits);if(!right)angle=add(angle,c(angle::pi),bits);
   b.position.x = to_binary64(add(multiply(trig::cosine(to_binary64(angle)),c(32.0),bits),binary64(base),bits));
   angle=multiply(integer(enemy.age-40u),c(angle::quarterPi),bits);if(!right)angle=add(angle,c(angle::pi),bits);
   b.position.y = to_binary64(add(multiply(trig::sine(to_binary64(angle)),c(32.0),bits),q(enemy.position.y),bits));
  }
  b.values[0] = fp::bits(7.3);b.values[1] = fp::bits(0.93);b.values[2] = fp::bits(2.0);b.age = circle?(47u-enemy.age)*4u-90u:0xffffff92u;
 };
 switch(parameters.difficulty){
 case 0:if(age>=80&&age<=129)ring(160,angle::pi,0.0,0);break;
 case 1:if(age>=40&&age<=79)ring(110,2.8415926535898004,0.3,0);if(age>=80&&age<=129)ring(160,3.3715926535898,-0.23,0);break;
 case 2:
  if(age>=40&&age<=74){if(age==40)aimed(false);ring(105,2.5415926535898,0.6,0);}
  if(age>=70&&age<=104)ring(135,3.0415926535898,-0.1,0);
  if(age>=100&&age<=134)ring(165,3.5415926535898,-0.4,0);break;
 case 3:if(age>=40&&age<=134){if(age<=47)aimed(true);const auto end=age>=85?1u:0u;for(std::uint32_t i=0;i<=end;++i)ring(165,angle::pi,0.0,1);}break;
 default:break;
 }
 if(enemy.age==enemy.parameters.counters[1]){enemy.parameters.counters[0] = 0u-enemy.parameters.counters[0];enemy.parameters.values[0] = to_binary64(integer(enemy.parameters.counters[0]*120u+192u));enemy.age = 0xffffffffu;}
}
}
