// 原弹37..41完整依赖链；子弹分配可别名当前槽，所有源字段在原位置重读。
#pragma once
#include "simulation/math/FloatBits.hpp"
#include "simulation/effects/Sound.hpp"
#include "simulation/math/PreciseMath.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/ThrowGuard.hpp"
#include "simulation/projectile/PatternTools.hpp"
#include "simulation/math/Trigonometry.hpp"
#include "simulation/projectile/ProjectilePattern.hpp"
namespace kaikeidou {
inline void update_stage3_midboss_projectile(ProjectilePools& pools,std::uint32_t index,ProjectileBehavior behavior,
 std::uint64_t player_x,std::uint64_t player_y,const StageState& parameters,Random& random,RandomPrecision precision){
 using namespace binary_float;const auto bits=static_cast<unsigned>(precision);auto& b=pools.bullets[index];
 const auto c=[](double a){return binary64(fp::bits(a));};
 const auto move=[&](){b.position.x = to_binary64(add(binary64(b.position.x),binary64(b.values[0]),bits));b.position.y = to_binary64(add(binary64(b.position.y),binary64(b.values[1]),bits));};
 const auto bounce=[&](double low,double high){const auto x=fp::real(b.position.x);if(x<low){b.values[0] = to_binary64(multiply(binary64(b.values[0]),c(-1.0),bits));b.position.x = fp::bits(low);}else if(x>high){b.values[0] = to_binary64(multiply(binary64(b.values[0]),c(-1.0),bits));b.position.x = fp::bits(high);}};
 if(behavior == ProjectileBehavior::LadleRing||behavior == ProjectileBehavior::LadleFork){
  move();b.values[1] = to_binary64(add(binary64(b.values[1]),c(behavior == ProjectileBehavior::LadleRing?0.09:0.06),bits));bounce(behavior == ProjectileBehavior::LadleRing?14.0:12.0,behavior == ProjectileBehavior::LadleRing?370.0:372.0);
  if(b.age==80){
   for(std::uint32_t i=0;signedWord(i)<=signedWord(parameters.integers[behavior == ProjectileBehavior::LadleRing?0:1]);++i){
    const auto slot=allocate_projectile(pools,{behavior == ProjectileBehavior::LadleRing?1u:0u,0,b.counters[0]?std::array<std::uint32_t,3>{{255,0,0}}:std::array<std::uint32_t,3>{{0,255,0}},0,255,0,41});
    if(slot==-1)continue;auto& child=pools.bullets[slot];child.behavior = behavior == ProjectileBehavior::LadleRing?ProjectileBehavior::LadleFork:ProjectileBehavior::LadleSpray;
    std::uint64_t angle;
    if(behavior == ProjectileBehavior::LadleRing)angle=final_projectile_degrees(to_binary64(random.real_number(fp::bits(359.0),precision)),bits);
    else{const auto base=to_binary64(subtract(trig::atan2(b.values[1],b.values[0]),c(0.4),bits));angle=to_binary64(add(multiply(random.real_number(fp::bits(80.0),precision),c(0.01),bits),binary64(base),bits));}
    const auto speed=to_binary64(multiply(random.real_number(fp::bits(200.0),precision),c(0.01),bits));
    child.values[0] = to_binary64(multiply(trig::cosine(angle),binary64(speed),bits));
    child.values[1] = to_binary64(subtract(multiply(trig::sine(angle),binary64(speed),bits),c(behavior == ProjectileBehavior::LadleRing?1.0:2.0),bits));
    if(behavior == ProjectileBehavior::LadleFork)child.values[2] = fp::bits(0.06);child.position.x = b.position.x;child.position.y = b.position.y;if(behavior == ProjectileBehavior::LadleRing)child.counters[0] = b.counters[0];
   }
   b.state = 0;
  }
  return;
 }
 if(behavior == ProjectileBehavior::LadleSpray){move();b.values[1] = to_binary64(add(binary64(b.values[1]),binary64(b.values[2]),bits));b.values[2] = to_binary64(multiply(binary64(b.values[2]),c(0.986),bits));bounce(8.0,376.0);if(fp::real(b.position.y)>468.0)b.state = 0;return;}
 const auto age=signedWord(b.age);
 if(behavior == ProjectileBehavior::LadleWait){
  if(age<=9){move();return;}
  if(age<=29){b.position.x = to_binary64(add(multiply(trig::cosine(b.values[4]),c(64.0),bits),binary64(b.values[2]),bits));b.position.y = to_binary64(add(multiply(trig::sine(b.values[4]),c(64.0),bits),binary64(b.values[3]),bits));b.values[4] = to_binary64(add(binary64(b.values[4]),c(0.314),bits));return;}
  if(age<=signedWord(b.counters[0])){
   if(age==30){
    final_projectile_recolor(pools,index,0,255,255);b.blend = 2;b.kind = 9;
    const auto angle=final_projectile_degrees(to_binary64(random.real_number(fp::bits(359.0),precision)),bits);
    const auto distance=to_binary64(multiply(random.real_number(fp::bits(580.0),precision),c(0.1),bits));
    b.position.x = to_binary64(add(multiply(trig::cosine(angle),binary64(distance),bits),binary64(b.values[2]),bits));b.position.y = to_binary64(add(multiply(trig::sine(angle),binary64(distance),bits),binary64(b.values[3]),bits));
   }else if(b.age==b.counters[0]){
    const bool low=signedWord(parameters.difficulty)<=2;
    const auto offset=to_binary64(add(multiply(random.real_number(fp::bits(260.0),precision),c(0.01),bits),c(-1.3),bits));
    const auto dx=to_binary64(subtract(binary64(player_x),binary64(b.position.x),bits)),dy=to_binary64(subtract(binary64(player_y),binary64(b.position.y),bits));
    b.values[5] = to_binary64(add(trig::atan2(dy,dx),binary64(offset),bits));
    const auto base=to_binary64(add(multiply(random.real_number(fp::bits(low?100.0:230.0),precision),c(0.01),bits),c(1.2),bits));
    b.values[6] = to_binary64(multiply(subtract(binary64(base),multiply(binary64(magnitudeBits(offset)),c(0.25),bits),bits),c(low?1.1:0.7),bits));
   }
   const auto angle=final_projectile_degrees(to_binary64(random.real_number(fp::bits(359.0),precision)),bits);
   b.position.x = to_binary64(add(multiply(trig::cosine(angle),c(1.5),bits),binary64(b.position.x),bits));b.position.y = to_binary64(add(multiply(trig::sine(angle),c(1.5),bits),binary64(b.position.y),bits));return;
  }
  b.position.x = to_binary64(add(multiply(trig::cosine(b.values[5]),binary64(b.values[6]),bits),binary64(b.position.x),bits));b.position.y = to_binary64(add(multiply(trig::sine(b.values[5]),binary64(b.values[6]),bits),binary64(b.position.y),bits));
  const auto x=fp::real(b.position.x),y=fp::real(b.position.y);if(x< -16.||y< -16.||x>400.||y>464.)b.state = 0;return;
 }
 if(behavior == ProjectileBehavior::LadleRelease){
  if(age<0)return;
  if(age==0){const auto dx=to_binary64(subtract(binary64(player_x),binary64(b.position.x),bits)),dy=to_binary64(subtract(binary64(player_y),binary64(b.position.y),bits));const auto angle=to_binary64(trig::atan2(dy,dx));b.velocity.x = to_binary64(multiply(trig::cosine(angle),binary64(b.values[2]),bits));b.velocity.y = to_binary64(multiply(trig::sine(angle),binary64(b.values[2]),bits));pools.sounds.raise(SoundCue::Shot);}
  b.position.x = to_binary64(add(multiply(add(integer(1),binary64(b.values[0]),bits),binary64(b.velocity.x),bits),binary64(b.position.x),bits));b.position.y = to_binary64(add(multiply(add(integer(1),binary64(b.values[0]),bits),binary64(b.velocity.y),bits),binary64(b.position.y),bits));b.values[0] = to_binary64(multiply(binary64(b.values[0]),binary64(b.values[1]),bits));
  const auto x=fp::real(b.position.x),y=fp::real(b.position.y);if(y>480.||x< -32.||x>416.||y< -32.)b.state = 0;return;
 }
 THKKD_THROW((std::out_of_range("Stage3 midboss projectile outside 37..41")));
}
}
