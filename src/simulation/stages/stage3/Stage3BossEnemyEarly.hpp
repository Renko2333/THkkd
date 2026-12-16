// 原敌55..58，保留入场移动、姿态写序、发射优先级与两次随机重定位。
#pragma once
#include "simulation/math/FloatBits.hpp"
#include "simulation/stages/Selection.hpp"
#include "simulation/math/PreciseMath.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/math/Angles.hpp"
#include "simulation/ThrowGuard.hpp"
#include "simulation/enemy/EnemyPool.hpp"
#include "simulation/projectile/ProjectilePattern.hpp"
#include "simulation/projectile/PatternTools.hpp"
#include "simulation/math/Trigonometry.hpp"
namespace kaikeidou {
inline void update_stage3_boss_enemy_early(EnemyBehavior behavior,Enemy& enemy,ProjectilePools& pools,
 std::uint64_t player_x,std::uint64_t player_y,StageState& parameters,Random& random,RandomPrecision precision){
 using namespace binary_float;const auto bits=static_cast<unsigned>(precision);
 const auto c=[](double a){return binary64(fp::bits(a));};const auto q=[&](std::uint64_t o){return binary64(o);};
 const auto pose=[&](){enemy.animation = 3;enemy.animationTicks = 0;enemy.animationFrame = 0;};
 const auto move=[&](){enemy.position.x = to_binary64(add(q(enemy.position.x),q(enemy.parameters.values[0]),bits));enemy.position.y = to_binary64(add(q(enemy.position.y),q(enemy.parameters.values[1]),bits));};
 const auto reset=[&](){
  enemy.age = 0xffffffffu;
  const auto rx=random.real_number(fp::bits(120.0),precision);
  enemy.parameters.values[0] = to_binary64(divide(subtract(add(rx,c(132.0),bits),q(enemy.position.x),bits),c(40.0),bits));
  const auto ry=random.real_number(fp::bits(40.0),precision);
  enemy.parameters.values[1] = to_binary64(divide(subtract(add(ry,c(70.0),bits),q(enemy.position.y),bits),c(40.0),bits));
 };
 const auto spawn=[&](){return allocate_projectile(pools,{2,1,{{64,64,64}},2,255,1,41});};
 const auto velocity=[&](Projectile& b,std::uint64_t angle){b.velocity.x = to_binary64(multiply(trig::cosine(angle),c(2.5),bits));b.velocity.y = to_binary64(multiply(trig::sine(angle),c(2.5),bits));b.values[0] = 0;b.values[1] = enemy.parameters.values[2];b.values[2] = angle;b.clearProtected = 1;};
 if(behavior == EnemyBehavior::SwallowEntrance){move();return;}
 if(behavior < EnemyBehavior::SwallowFirstNonspell||behavior > EnemyBehavior::SwallowThirdNonspell)THKKD_THROW((std::out_of_range("Stage3 early boss enemy outside 55..58")));
 if(behavior == EnemyBehavior::SwallowThirdNonspell&&enemy.age==10)pose();
 if(signedWord(enemy.age)<=39)move();
 if(behavior == EnemyBehavior::SwallowFirstNonspell){
  if(enemy.age==26)pose();
  if(enemy.age==56){
   const auto dx=to_binary64(subtract(binary64(player_x),q(enemy.position.x),bits)),dy=to_binary64(subtract(binary64(player_y),q(enemy.position.y),bits));auto angle=to_binary64(trig::atan2(dy,dx));
   for(unsigned i=0;i<=3;++i){const auto slot=spawn();if(slot!=-1){auto& b=pools.bullets[slot];b.behavior = ProjectileBehavior::SwallowFirstFan;b.position.x = enemy.position.x;b.position.y = enemy.position.y;velocity(b,angle);}angle=to_binary64(add(binary64(angle),c(angle::halfPi),bits));}
  }else if(enemy.age==enemy.parameters.counters[0])reset();return;
 }
 if(behavior == EnemyBehavior::SwallowSecondNonspell){
  const auto rem=signedRemainder(parameters.frame,60);
  if(rem==0||rem==30){
   const auto slot=spawn();if(slot!=-1){auto& b=pools.bullets[slot];b.behavior = ProjectileBehavior::SwallowSecondFan;
    const auto angle=to_binary64(rem?subtract(c(0.4),multiply(random.real_number(fp::bits(800.0),precision),c(0.001),bits),bits):add(multiply(random.real_number(fp::bits(800.0),precision),c(0.001),bits),c(2.7415926535898003),bits));
    b.position.x = fp::bits(rem?-16.0:400.0);b.position.y = to_binary64(add(random.real_number(fp::bits(40.0),precision),c(130.0),bits));velocity(b,angle);
   }
  }else if(enemy.age==enemy.parameters.counters[0])reset();return;
 }
 if(enemy.age==40){
  const auto count=selectRank<std::uint32_t>(parameters.difficulty,{{3,4,6,7,0,0}});
  auto position=to_binary64(add(random.real_number(fp::bits(32.0),precision),Number{},bits));
  // 原零分母生成局部+inf；此时循环只执行一次，首个有限出生位置仍保留。
  const auto stride=count?to_binary64(divide(c(352.0),integer(count),bits)):fp::infinity;
  for(std::uint32_t i=0;i<=count;++i){
   const auto slot=spawn();if(slot!=-1){auto& b=pools.bullets[slot];b.behavior = ProjectileBehavior::SwallowThirdFan;b.position.x = position;b.position.y = fp::bits(-10.0);b.velocity.y = 0;
    const auto distance=magnitudeBits(to_binary64(subtract(q(enemy.position.x),binary64(b.position.x),bits)));
    b.values[0] = to_binary64(add(multiply(binary64(distance),c(0.0008),bits),c(0.06),bits));b.clearProtected = 1;
   }
   position=count?to_binary64(add(binary64(position),binary64(stride),bits)):stride;
  }
 }else if(enemy.age==220)reset();
}
}
