// 原普通弹108：5F27F0..5F2947。
#pragma once
#include "core/entities/ProjectilePool.hpp"
#include "core/shared/ThrowGuard.hpp"
#include "core/stages/ExFirstArithmetic.hpp"
#include "core/math/GameMath.hpp"
namespace kaikeidou {
inline void update_ex_first_projectile(ProjectilePools& pool,std::uint32_t index,std::uint32_t behavior,GameMath& math,RandomPrecision precision){
 if(behavior!=108)THKKD_THROW((std::out_of_range("EX first projectile outside108")));using namespace ex_first_detail;const Arithmetic m{static_cast<unsigned>(precision)};auto& b=pool.bullets[index];
 auto v=math.cosine(b.angle);b.position.x = m.store(m.add(m.mul(v,m.q(b.speed)),m.q(b.position.x)));v=math.sine(b.angle);b.position.y = m.store(m.add(m.mul(v,m.q(b.speed)),m.q(b.position.y)));b.speed = ease_option_value(b.speed,b.values[0],constant(0x6b25f8),m.precision);
 const auto x=crt_sse2::real(b.position.x),y=crt_sse2::real(b.position.y);if(x<crt_sse2::real(constant(0x6d1a30))||y<crt_sse2::real(constant(0x6d1a30))||x>crt_sse2::real(constant(0x6d1a28))||y>crt_sse2::real(constant(0x6d1a48)))b.state = 0;
}
}
