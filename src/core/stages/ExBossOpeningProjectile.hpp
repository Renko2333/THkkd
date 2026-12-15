// 普通弹117..120：转动锚点、绕锚点运动、双锚点插值和共享角度。
#pragma once
#include "simulation/math/PreciseMath.hpp"
#include "core/math/CrtSse2Trig.hpp"
#include "core/shared/ThrowGuard.hpp"
#include "core/stages/ExBossOpeningProjectileArithmetic.hpp"
#include "core/entities/ProjectilePattern.hpp"
#include "core/math/GameMath.hpp"
namespace kaikeidou {
inline void update_ex_boss_opening_projectile(ProjectilePools& pool,std::uint32_t index,std::uint32_t behavior,const StageState& p,RandomPrecision precision,GameMath& math){
 using namespace ex_boss_opening_projectile_detail;const PreciseMath m{static_cast<unsigned>(precision)};auto& b=pool.bullets[index];
 if(behavior==117){b.angle = m.store(m.add(m.load(b.angle),m.load(b.values[1])));if(signed_word(b.age)<=60)b.position.y = easeToward(b.position.y,crt_sse2::bits(20.0),crt_sse2::bits(15.0),m.precision);else if(signed_word(b.age)<=120)b.position.x = easeToward(b.position.x,b.values[0],crt_sse2::bits(15.0),m.precision);else{b.position.y = m.store(m.add(m.load(b.position.y),m.load(b.velocity.y)));if(crt_sse2::real(b.position.y)>crt_sse2::real(b.values[9]))b.state = 0;}return;}
 if(behavior==118){const auto anchor_index=b.counters[0];ProjectileLinks links(pool); auto& anchor = links[anchor_index];if(signed_word(b.age)>=50&&!anchor.state){b.state = 0;return;}b.angle = m.store(m.add(m.load(anchor.angle),m.load(b.values[0])));auto value=math.cosine(b.angle);b.position.x = m.store(m.add(m.mul(value,m.load(b.values[1])),m.load(anchor.position.x)));value=math.sine(b.angle);b.position.y = m.store(m.add(m.mul(value,m.load(b.values[1])),m.load(anchor.position.y)));return;}
 if(behavior==119){const auto first=b.counters[0],second=b.counters[1];ProjectileLinks links(pool); const auto& a=links[first]; const auto& c=links[second];if(signed_word(b.age)>=50&&!a.state&&!c.state){b.state = 0;return;}b.position.x = m.store(m.add(m.mul(m.sub(m.load(c.position.x),m.load(a.position.x)),m.load(b.values[0])),m.load(a.position.x)));b.position.y = m.store(m.add(m.mul(m.sub(m.load(c.position.y),m.load(a.position.y)),m.load(b.values[0])),m.load(a.position.y)));return;}
 if(behavior==120){b.angle = p.reals[0];b.position.y = m.store(m.add(m.load(b.position.y),m.load(b.velocity.y)));if(crt_sse2::real(b.position.y)>crt_sse2::real(b.values[9]))b.state = 0;return;}
 THKKD_THROW((std::out_of_range("EX opening projectile outside117..120")));
}
}
