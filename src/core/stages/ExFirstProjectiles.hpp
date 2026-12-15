// 原普通弹108：5F27F0..5F2947。
#pragma once
#include "simulation/math/PreciseMath.hpp"
#include "core/math/CrtSse2Trig.hpp"
#include "core/entities/ProjectilePool.hpp"
#include "core/shared/ThrowGuard.hpp"
#include "core/stages/ExFirstArithmetic.hpp"
#include "core/math/GameMath.hpp"
namespace kaikeidou {
inline void update_ex_first_projectile(ProjectilePools& pool,std::uint32_t index,std::uint32_t behavior,GameMath& math,RandomPrecision precision){
 if(behavior!=108)THKKD_THROW((std::out_of_range("EX first projectile outside108")));using namespace ex_first_detail;const PreciseMath m{static_cast<unsigned>(precision)};auto& b=pool.bullets[index];
 auto v=math.cosine(b.angle);b.position.x = m.store(m.add(m.mul(v,m.load(b.speed)),m.load(b.position.x)));v=math.sine(b.angle);b.position.y = m.store(m.add(m.mul(v,m.load(b.speed)),m.load(b.position.y)));b.speed = easeToward(b.speed,b.values[0],crt_sse2::bits(30.0),m.precision);
 const auto x=crt_sse2::real(b.position.x),y=crt_sse2::real(b.position.y);if(x<-8.0||y<-8.0||x>392.0||y>456.0)b.state = 0;
}
}
