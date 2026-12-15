// 原普通弹79/81/86，保留FILD整数差值回绕和中间binary64存回。
#pragma once
#include "simulation/math/PreciseMath.hpp"
#include "core/entities/ProjectilePool.hpp"
#include "core/shared/ThrowGuard.hpp"
#include "core/stages/Stage5BossFinalArithmetic.hpp"
#include "core/math/GameMath.hpp"
namespace kaikeidou {
inline void update_stage5_boss_final_projectile(ProjectilePools& pool,std::uint32_t index,std::uint32_t behavior,GameMath& math,RandomPrecision precision){
 using namespace stage5_boss_final_detail;const PreciseMath m{static_cast<unsigned>(precision)};auto& b=pool.bullets[index];


 if(behavior==79){const auto sine=math.sine(b.values[0]);b.position.x = m.store(m.add(m.mul(sine,m.constant(64.0)),m.load(b.values[1])));b.position.y = m.store(m.add(m.load(b.position.y),m.constant(1.0)));b.values[0] = m.store(m.add(m.load(b.values[0]),m.constant(0.0195)));if(crt_sse2::real(b.position.y)>=456.)b.state = 0;return;}
 if(behavior==81){
  if(signed_word(b.age)>=signed_word(b.counters[1])){b.position.x = m.store(m.add(m.load(b.position.x),m.load(b.velocity.x)));b.position.y = m.store(m.add(m.load(b.position.y),m.load(b.velocity.y)));if(crt_sse2::real(b.position.x)< -8.||crt_sse2::real(b.position.x)>392.||crt_sse2::real(b.position.y)< -8.||crt_sse2::real(b.position.y)>456.)b.state = 0;}
  else if(signed_word(b.age)>=signed_word(b.counters[0])){const auto factor=m.store(m.div(m.integer(b.age-b.counters[0]),m.integer(b.counters[1]-b.counters[0])));b.position.x = m.store(m.add(m.mul(m.load(b.velocity.x),m.load(factor)),m.load(b.position.x)));b.position.y = m.store(m.add(m.mul(m.load(b.velocity.y),m.load(factor)),m.load(b.position.y)));}return;
 }
 if(behavior==86){b.position.x = m.store(m.add(m.load(b.position.x),m.load(b.velocity.x)));b.position.y = m.store(m.add(m.load(b.position.y),m.load(b.velocity.y)));b.velocity.x = m.store(m.mul(m.load(b.velocity.x),m.constant(0.99)));if(crt_sse2::real(b.position.y)< -8.||crt_sse2::real(b.position.y)>456.)b.state = 0;return;}
 THKKD_THROW((std::out_of_range("Stage5 final projectile outside79/81/86")));
}
}
