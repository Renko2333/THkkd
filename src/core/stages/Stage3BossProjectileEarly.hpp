// 原弹42..44及配置2发射链；保留发射后的源字段重读和整数除法故障前写入。
#pragma once
#include "core/math/CrtSse2Trig.hpp"
#include "simulation/math/Angles.hpp"
#include "core/shared/ThrowGuard.hpp"
#include "core/stages/Stage3BossEarlyArithmetic.hpp"
#include "core/shared/FinalProjectileRecord.hpp"
#include "core/entities/ProjectileEmitter.hpp"
namespace kaikeidou {
inline void update_stage3_boss_projectile_early(ProjectilePools& pools,std::uint32_t index,std::uint32_t behavior,
 std::uint64_t player_x,std::uint64_t player_y,const StageState& parameters,Random& random,RandomPrecision precision,GameMath& math){
 using namespace binary_float;using namespace stage3_boss_early_detail;const auto bits=static_cast<unsigned>(precision);auto& b=pools.bullets[index];
 const auto c=[](double a){return binary64(crt_sse2::bits(a));};
 if(behavior==42){
  b.position.x = to_binary64(add(multiply(binary64(b.velocity.x),binary64(b.values[0]),bits),binary64(b.position.x),bits));b.position.y = to_binary64(add(multiply(binary64(b.velocity.y),binary64(b.values[0]),bits),binary64(b.position.y),bits));b.values[0] = to_binary64(add(binary64(b.values[0]),binary64(b.values[1]),bits));
  if(signed_word(parameters.difficulty)>=2){if(b.age==40)b.values[1] = to_binary64(multiply(binary64(b.values[1]),c(-0.8),bits));else if(signed_word(b.age)>=90)b.values[1] = to_binary64(multiply(binary64(b.values[1]),c(0.99),bits));}
 }else if(behavior==43){b.position.x = to_binary64(add(binary64(b.position.x),binary64(b.velocity.x),bits));b.position.y = to_binary64(add(binary64(b.position.y),binary64(b.velocity.y),bits));}
 else if(behavior==44){b.position.y = to_binary64(add(binary64(b.position.y),binary64(b.velocity.y),bits));b.velocity.y = to_binary64(add(binary64(b.velocity.y),binary64(b.values[0]),bits));b.values[0] = to_binary64(multiply(binary64(b.values[0]),c(0.97),bits));}
 else THKKD_THROW((std::out_of_range("Stage3 early boss projectile outside 42..44")));
 if(!remainder(b.age,parameters.integers[2])){
  ProjectileEmission in{{12,2,{{128,128,128}},0,255,1,41},b.position.x,b.position.y,2,crt_sse2::bits(angle::pi),parameters.reals[0],behavior==44?crt_sse2::bits(angle::halfPi):b.values[2],1,2};
  emit_projectiles(pools,in,player_x,player_y,parameters,random,precision,math);
 }
 const auto x=crt_sse2::real(b.position.x),y=crt_sse2::real(b.position.y);
 if(behavior==42){if(y>704.||x< -256.||x>640.||y< -256.)b.state = 0;}
 else if(behavior==43){if(x< -128.||x>512.)b.state = 0;}
 else if(y>480.)b.state = 0;
}
}
