// 原弹42..44及配置2发射链；保留发射后的源字段重读和整数除法故障前写入。
#pragma once
#include "simulation/math/FloatBits.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/math/Angles.hpp"
#include "simulation/ThrowGuard.hpp"
#include "simulation/projectile/PatternTools.hpp"
#include "simulation/projectile/ProjectileEmitter.hpp"
namespace kaikeidou {
inline void update_stage3_boss_projectile_early(ProjectilePools& pools,std::uint32_t index,ProjectileBehavior behavior,
 std::uint64_t player_x,std::uint64_t player_y,const StageState& parameters,Random& random,RandomPrecision precision){
 using namespace binary_float;const auto bits=static_cast<unsigned>(precision);auto& b=pools.bullets[index];
 const auto c=[](double a){return binary64(fp::bits(a));};
 if(behavior == ProjectileBehavior::SwallowFirstFan){
  b.position.x = to_binary64(add(multiply(binary64(b.velocity.x),binary64(b.values[0]),bits),binary64(b.position.x),bits));b.position.y = to_binary64(add(multiply(binary64(b.velocity.y),binary64(b.values[0]),bits),binary64(b.position.y),bits));b.values[0] = to_binary64(add(binary64(b.values[0]),binary64(b.values[1]),bits));
  if(signedWord(parameters.difficulty)>=2){if(b.age==40)b.values[1] = to_binary64(multiply(binary64(b.values[1]),c(-0.8),bits));else if(signedWord(b.age)>=90)b.values[1] = to_binary64(multiply(binary64(b.values[1]),c(0.99),bits));}
 }else if(behavior == ProjectileBehavior::SwallowSecondFan){b.position.x = to_binary64(add(binary64(b.position.x),binary64(b.velocity.x),bits));b.position.y = to_binary64(add(binary64(b.position.y),binary64(b.velocity.y),bits));}
 else if(behavior == ProjectileBehavior::SwallowThirdFan){b.position.y = to_binary64(add(binary64(b.position.y),binary64(b.velocity.y),bits));b.velocity.y = to_binary64(add(binary64(b.velocity.y),binary64(b.values[0]),bits));b.values[0] = to_binary64(multiply(binary64(b.values[0]),c(0.97),bits));}
 else THKKD_THROW((std::out_of_range("Stage3 early boss projectile outside 42..44")));
 if(!signedRemainder(b.age,parameters.integers[2])){
  ProjectileEmission in{{12,2,{{128,128,128}},0,255,1,41},b.position.x,b.position.y,2,fp::bits(angle::pi),parameters.reals[0],behavior == ProjectileBehavior::SwallowThirdFan?fp::bits(angle::halfPi):b.values[2],1,LaunchPattern::Ramp};
  emit_projectiles(pools,in,player_x,player_y,parameters,random,precision);
 }
 const auto x=fp::real(b.position.x),y=fp::real(b.position.y);
 if(behavior == ProjectileBehavior::SwallowFirstFan){if(y>704.||x< -256.||x>640.||y< -256.)b.state = 0;}
 else if(behavior == ProjectileBehavior::SwallowSecondFan){if(x< -128.||x>512.)b.state = 0;}
 else if(y>480.)b.state = 0;
}
}
