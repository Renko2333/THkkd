// 原普通弹108：5F27F0..5F2947。
#pragma once
#include "simulation/math/FloatBits.hpp"
#include "simulation/math/PreciseMath.hpp"
#include "simulation/projectile/ProjectilePool.hpp"
#include "simulation/ThrowGuard.hpp"
#include "simulation/math/Trigonometry.hpp"
namespace kaikeidou {
inline void update_ex_first_projectile(ProjectilePools& pool,std::uint32_t index,ProjectileBehavior behavior,RandomPrecision precision){
 if(behavior != ProjectileBehavior::ExtraOpening)THKKD_THROW((std::out_of_range("EX first projectile outside108")));const PreciseMath m{static_cast<unsigned>(precision)};auto& b=pool.bullets[index];
 auto v=trig::cosine(b.angle);b.position.x = m.store(m.add(m.mul(v,m.load(b.speed)),m.load(b.position.x)));v=trig::sine(b.angle);b.position.y = m.store(m.add(m.mul(v,m.load(b.speed)),m.load(b.position.y)));b.speed = easeToward(b.speed,b.values[0],fp::bits(30.0),m.precision);
 const auto x=fp::real(b.position.x),y=fp::real(b.position.y);if(x<-8.0||y<-8.0||x>392.0||y>456.0)b.state = 0;
}
}
