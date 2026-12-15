#pragma once
#include "simulation/math/PreciseMath.hpp"
#include "core/shared/ThrowGuard.hpp"
#include "core/stages/Stage4FirstDependenciesArithmetic.hpp"
#include "core/shared/FinalProjectileRecord.hpp"
namespace kaikeidou {
inline void update_stage4_first_projectile(ProjectilePools& pool,std::uint32_t index,std::uint32_t behavior,
 std::uint64_t px,std::uint64_t py,StageState& p,Random&,RandomPrecision precision,GameMath& math){
 if(behavior!=51)THKKD_THROW((std::out_of_range("Stage4 first projectile outside 51")));using namespace stage4_first_dependencies_detail;const PreciseMath m{static_cast<unsigned>(precision)};auto& b=pool.bullets[index];
 b.position.x = m.store(m.add(m.load(b.position.x),m.load(b.velocity.x)));b.position.y = m.store(m.add(m.load(b.position.y),m.load(b.velocity.y)));const auto age=signed_word(b.age);
 if(age>=60&&age<=86){if(b.age==60)final_projectile_recolor(pool,index,255,0,0);const auto dx=m.store(m.sub(m.load(px),m.load(b.position.x))),dy=m.store(m.sub(m.load(py),m.load(b.position.y)));const auto angle=m.store(math.atan2(dy,dx));const auto cosine=math.cosine(angle);b.velocity.x = m.store(m.add(m.mul(cosine,m.load(p.reals[0])),m.load(b.velocity.x)));const auto sine=math.sine(angle);b.velocity.y = m.store(m.add(m.mul(sine,m.constant(0.12)),m.load(b.velocity.y)));}
 else if(age>=87&&age<=130){b.velocity.x = m.store(m.mul(m.load(b.velocity.x),m.constant(0.99)));b.velocity.y = m.store(m.mul(m.load(b.velocity.y),m.constant(0.99)));}
 const auto x=crt_sse2::real(b.position.x),y=crt_sse2::real(b.position.y);if(y>480.||x< -32.||x>416.||y< -64.)b.state = 0;
}
}
