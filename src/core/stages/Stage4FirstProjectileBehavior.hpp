#pragma once
#include "core/shared/ThrowGuard.hpp"
#include "core/stages/Stage4FirstDependenciesArithmetic.hpp"
#include "core/shared/FinalProjectileRecord.hpp"
namespace kaikeidou {
inline void update_stage4_first_projectile(ProjectilePools& pool,std::uint32_t index,std::uint32_t behavior,
 std::uint64_t px,std::uint64_t py,PatternParameters& p,Random&,RandomPrecision precision,GameMath& math){
 if(behavior!=51)THKKD_THROW((std::out_of_range("Stage4 first projectile outside 51")));using namespace stage4_first_dependencies_detail;const Arithmetic m{{static_cast<unsigned>(precision)}};auto& b=pool.bullets[index];
 b.position.x = m.store(m.add(m.q(b.position.x),m.q(b.velocity.x)));b.position.y = m.store(m.add(m.q(b.position.y),m.q(b.velocity.y)));const auto age=signed_word(b.age);
 if(age>=60&&age<=86){if(b.age==60)final_projectile_recolor(pool,index,255,0,0);const auto dx=m.store(m.sub(m.q(px),m.q(b.position.x))),dy=m.store(m.sub(m.q(py),m.q(b.position.y)));const auto angle=m.store(math.atan2(dy,dx));const auto cosine=math.cosine(angle);b.velocity.x = m.store(m.add(m.mul(cosine,m.q(p.reals[0])),m.q(b.velocity.x)));const auto sine=math.sine(angle);b.velocity.y = m.store(m.add(m.mul(sine,m.c(0x6d1fa8)),m.q(b.velocity.y)));}
 else if(age>=87&&age<=130){b.velocity.x = m.store(m.mul(m.q(b.velocity.x),m.c(0x6d1bd0)));b.velocity.y = m.store(m.mul(m.q(b.velocity.y),m.c(0x6d1bd0)));}
 const auto x=crt_sse2::real(b.position.x),y=crt_sse2::real(b.position.y);if(y>480.||x< -32.||x>416.||y< -64.)b.state = 0;
}
}
