// 普通弹117..120：转动锚点、绕锚点运动、双锚点插值和共享角度。
#pragma once
#include "simulation/math/FloatBits.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/math/PreciseMath.hpp"
#include "simulation/ThrowGuard.hpp"
#include "simulation/projectile/ProjectilePattern.hpp"
#include "simulation/math/Trigonometry.hpp"
namespace kaikeidou {
inline void update_ex_boss_opening_projectile(ProjectilePools& pool,std::uint32_t index,ProjectileBehavior behavior,const StageState& p,RandomPrecision precision){
 const PreciseMath m{static_cast<unsigned>(precision)};auto& b=pool.bullets[index];
 if(behavior == ProjectileBehavior::OrbitAnchor){b.angle = m.store(m.add(m.load(b.angle),m.load(b.values[1])));if(signedWord(b.age)<=60)b.position.y = easeToward(b.position.y,fp::bits(20.0),fp::bits(15.0),m.precision);else if(signedWord(b.age)<=120)b.position.x = easeToward(b.position.x,b.values[0],fp::bits(15.0),m.precision);else{b.position.y = m.store(m.add(m.load(b.position.y),m.load(b.velocity.y)));if(fp::real(b.position.y)>fp::real(b.values[9]))b.state = 0;}return;}
 if(behavior == ProjectileBehavior::OrbitChild){const auto anchor_index=b.counters[0];ProjectileLinks links(pool); auto& anchor = links[anchor_index];if(signedWord(b.age)>=50&&!anchor.state){b.state = 0;return;}b.angle = m.store(m.add(m.load(anchor.angle),m.load(b.values[0])));auto value=trig::cosine(b.angle);b.position.x = m.store(m.add(m.mul(value,m.load(b.values[1])),m.load(anchor.position.x)));value=trig::sine(b.angle);b.position.y = m.store(m.add(m.mul(value,m.load(b.values[1])),m.load(anchor.position.y)));return;}
 if(behavior == ProjectileBehavior::OrbitLink){const auto first=b.counters[0],second=b.counters[1];ProjectileLinks links(pool); const auto& a=links[first]; const auto& c=links[second];if(signedWord(b.age)>=50&&!a.state&&!c.state){b.state = 0;return;}b.position.x = m.store(m.add(m.mul(m.sub(m.load(c.position.x),m.load(a.position.x)),m.load(b.values[0])),m.load(a.position.x)));b.position.y = m.store(m.add(m.mul(m.sub(m.load(c.position.y),m.load(a.position.y)),m.load(b.values[0])),m.load(a.position.y)));return;}
 if(behavior == ProjectileBehavior::OrbitPivot){b.angle = p.reals[0];b.position.y = m.store(m.add(m.load(b.position.y),m.load(b.velocity.y)));if(fp::real(b.position.y)>fp::real(b.values[9]))b.state = 0;return;}
 THKKD_THROW((std::out_of_range("EX opening projectile outside117..120")));
}
}
