// 原普通弹79/81/86，保留FILD整数差值回绕和中间binary64存回。
#pragma once
#include "core/entities/ProjectilePool.hpp"
#include "core/shared/ThrowGuard.hpp"
#include "core/stages/Stage5BossFinalArithmetic.hpp"
#include "core/math/GameMath.hpp"
namespace kaikeidou {
inline void update_stage5_boss_final_projectile(ProjectilePools& pool,std::uint32_t index,std::uint32_t behavior,GameMath& math,RandomPrecision precision){
 using namespace stage5_boss_final_detail;const Arithmetic m{static_cast<unsigned>(precision)};auto& b=pool.bullets[index];


 if(behavior==79){const auto sine=math.sine(b.values[0]);b.position.x = m.store(m.add(m.mul(sine,m.c(0x6d1878)),m.q(b.values[1])));b.position.y = m.store(m.add(m.q(b.position.y),m.c(0x6d1868)));b.values[0] = m.store(m.add(m.q(b.values[0]),m.c(0x6d1be8)));if(crt_sse2::real(b.position.y)>=456.)b.state = 0;return;}
 if(behavior==81){
  if(signed_word(b.age)>=signed_word(b.counters[1])){b.position.x = m.store(m.add(m.q(b.position.x),m.q(b.velocity.x)));b.position.y = m.store(m.add(m.q(b.position.y),m.q(b.velocity.y)));if(crt_sse2::real(b.position.x)< -8.||crt_sse2::real(b.position.x)>392.||crt_sse2::real(b.position.y)< -8.||crt_sse2::real(b.position.y)>456.)b.state = 0;}
  else if(signed_word(b.age)>=signed_word(b.counters[0])){const auto factor=m.store(m.div(m.i(b.age-b.counters[0]),m.i(b.counters[1]-b.counters[0])));b.position.x = m.store(m.add(m.mul(m.q(b.velocity.x),m.q(factor)),m.q(b.position.x)));b.position.y = m.store(m.add(m.mul(m.q(b.velocity.y),m.q(factor)),m.q(b.position.y)));}return;
 }
 if(behavior==86){b.position.x = m.store(m.add(m.q(b.position.x),m.q(b.velocity.x)));b.position.y = m.store(m.add(m.q(b.position.y),m.q(b.velocity.y)));b.velocity.x = m.store(m.mul(m.q(b.velocity.x),m.c(0x6d1bd0)));if(crt_sse2::real(b.position.y)< -8.||crt_sse2::real(b.position.y)>456.)b.state = 0;return;}
 THKKD_THROW((std::out_of_range("Stage5 final projectile outside79/81/86")));
}
}
