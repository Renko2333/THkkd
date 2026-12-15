// 原弹37..41完整依赖链；子弹分配可别名当前槽，所有源字段在原位置重读。
#pragma once
#include "core/shared/ThrowGuard.hpp"
#include "core/stages/Stage3MidbossDependenciesArithmetic.hpp"
#include "core/shared/FinalProjectileRecord.hpp"
#include "core/math/GameMath.hpp"
#include "core/entities/ProjectilePattern.hpp"
namespace kaikeidou {
inline void update_stage3_midboss_projectile(ProjectilePools& pools,std::uint32_t index,std::uint32_t behavior,
 std::uint64_t player_x,std::uint64_t player_y,const PatternParameters& parameters,Random& random,RandomPrecision precision,GameMath& math){
 using namespace binary_float;using namespace stage3_midboss_dependencies_detail;const auto bits=static_cast<unsigned>(precision);auto& b=pools.bullets[index];
 const auto c=[](std::uint32_t a){return binary64(constant(a));};
 const auto move=[&](){b.position.x = to_binary64(add(binary64(b.position.x),binary64(b.values[0]),bits));b.position.y = to_binary64(add(binary64(b.position.y),binary64(b.values[1]),bits));};
 const auto bounce=[&](std::uint32_t low,std::uint32_t high){const auto x=crt_sse2::real(b.position.x);if(x<crt_sse2::real(constant(low))){b.values[0] = to_binary64(multiply(binary64(b.values[0]),c(0x6aca58),bits));b.position.x = constant(low);}else if(x>crt_sse2::real(constant(high))){b.values[0] = to_binary64(multiply(binary64(b.values[0]),c(0x6aca58),bits));b.position.x = constant(high);}};
 if(behavior==37||behavior==38){
  move();b.values[1] = to_binary64(add(binary64(b.values[1]),c(behavior==37?0x6d1c10:0x6d1e00),bits));bounce(behavior==37?0x6d2400:0x6d1b88,behavior==37?0x6d28b8:0x6d28b0);
  if(b.age==80){
   for(std::uint32_t i=0;signed_word(i)<=signed_word(parameters.integers[behavior==37?0:1]);++i){
    const auto slot=allocate_projectile(pools,{behavior==37?1u:0u,0,b.counters[0]?std::array<std::uint32_t,3>{{255,0,0}}:std::array<std::uint32_t,3>{{0,255,0}},0,255,0,41});
    if(slot==-1)continue;auto& child=pools.bullets[slot];child.behavior = behavior==37?38u:39u;
    std::uint64_t angle;
    if(behavior==37)angle=final_projectile_degrees(to_binary64(random.real_number(constant(0x6d1fc8),precision)),bits);
    else{const auto base=to_binary64(subtract(math.atan2(b.values[1],b.values[0]),c(0x6d18e0),bits));angle=to_binary64(add(multiply(random.real_number(constant(0x6d1a90),precision),c(0x6a7708),bits),binary64(base),bits));}
    const auto speed=to_binary64(multiply(random.real_number(constant(0x6d1ab0),precision),c(0x6a7708),bits));
    child.values[0] = to_binary64(multiply(math.cosine(angle),binary64(speed),bits));
    child.values[1] = to_binary64(subtract(multiply(math.sine(angle),binary64(speed),bits),c(behavior==37?0x6d1868:0x6d1948),bits));
    if(behavior==38)child.values[2] = constant(0x6d1e00);child.position.x = b.position.x;child.position.y = b.position.y;if(behavior==37)child.counters[0] = b.counters[0];
   }
   b.state = 0;
  }
  return;
 }
 if(behavior==39){move();b.values[1] = to_binary64(add(binary64(b.values[1]),binary64(b.values[2]),bits));b.values[2] = to_binary64(multiply(binary64(b.values[2]),c(0x6d1c78),bits));bounce(0x6d18e8,0x6d1b80);if(crt_sse2::real(b.position.y)>crt_sse2::real(constant(0x6d19f8)))b.state = 0;return;}
 const auto age=signed_word(b.age);
 if(behavior==40){
  if(age<=9){move();return;}
  if(age<=29){b.position.x = to_binary64(add(multiply(math.cosine(b.values[4]),c(0x6d1878),bits),binary64(b.values[2]),bits));b.position.y = to_binary64(add(multiply(math.sine(b.values[4]),c(0x6d1878),bits),binary64(b.values[3]),bits));b.values[4] = to_binary64(add(binary64(b.values[4]),c(0x6d1fd0),bits));return;}
  if(age<=signed_word(b.counters[0])){
   if(age==30){
    final_projectile_recolor(pools,index,0,255,255);b.blend = 2;b.kind = 9;
    const auto angle=final_projectile_degrees(to_binary64(random.real_number(constant(0x6d1fc8),precision)),bits);
    const auto distance=to_binary64(multiply(random.real_number(constant(0x6d1930),precision),c(0x6d1960),bits));
    b.position.x = to_binary64(add(multiply(math.cosine(angle),binary64(distance),bits),binary64(b.values[2]),bits));b.position.y = to_binary64(add(multiply(math.sine(angle),binary64(distance),bits),binary64(b.values[3]),bits));
   }else if(b.age==b.counters[0]){
    const bool low=signed_word(parameters.difficulty)<=2;
    const auto offset=to_binary64(add(multiply(random.real_number(constant(0x6d1888),precision),c(0x6a7708),bits),c(0x6d1fc0),bits));
    const auto dx=to_binary64(subtract(binary64(player_x),binary64(b.position.x),bits)),dy=to_binary64(subtract(binary64(player_y),binary64(b.position.y),bits));
    b.values[5] = to_binary64(add(math.atan2(dy,dx),binary64(offset),bits));
    const auto base=to_binary64(add(multiply(random.real_number(constant(low?0x6b25b8:0x6d1fb0),precision),c(0x6a7708),bits),c(0x6d1a00),bits));
    b.values[6] = to_binary64(multiply(subtract(binary64(base),multiply(binary64(final_projectile_absolute(offset)),c(0x6d1fb8),bits),bits),c(low?0x6d1f50:0x6d19d8),bits));
   }
   const auto angle=final_projectile_degrees(to_binary64(random.real_number(constant(0x6d1fc8),precision)),bits);
   b.position.x = to_binary64(add(multiply(math.cosine(angle),c(0x6d1ad0),bits),binary64(b.position.x),bits));b.position.y = to_binary64(add(multiply(math.sine(angle),c(0x6d1ad0),bits),binary64(b.position.y),bits));return;
  }
  b.position.x = to_binary64(add(multiply(math.cosine(b.values[5]),binary64(b.values[6]),bits),binary64(b.position.x),bits));b.position.y = to_binary64(add(multiply(math.sine(b.values[5]),binary64(b.values[6]),bits),binary64(b.position.y),bits));
  const auto x=crt_sse2::real(b.position.x),y=crt_sse2::real(b.position.y);if(x< -16.||y< -16.||x>400.||y>464.)b.state = 0;return;
 }
 if(behavior==41){
  if(age<0)return;
  if(age==0){const auto dx=to_binary64(subtract(binary64(player_x),binary64(b.position.x),bits)),dy=to_binary64(subtract(binary64(player_y),binary64(b.position.y),bits));const auto angle=to_binary64(math.atan2(dy,dx));b.velocity.x = to_binary64(multiply(math.cosine(angle),binary64(b.values[2]),bits));b.velocity.y = to_binary64(multiply(math.sine(angle),binary64(b.values[2]),bits));pools.sound_triggers[43]=1;}
  b.position.x = to_binary64(add(multiply(add(integer(1),binary64(b.values[0]),bits),binary64(b.velocity.x),bits),binary64(b.position.x),bits));b.position.y = to_binary64(add(multiply(add(integer(1),binary64(b.values[0]),bits),binary64(b.velocity.y),bits),binary64(b.position.y),bits));b.values[0] = to_binary64(multiply(binary64(b.values[0]),binary64(b.values[1]),bits));
  const auto x=crt_sse2::real(b.position.x),y=crt_sse2::real(b.position.y);if(y>480.||x< -32.||x>416.||y< -32.)b.state = 0;return;
 }
 THKKD_THROW((std::out_of_range("Stage3 midboss projectile outside 37..41")));
}
}
