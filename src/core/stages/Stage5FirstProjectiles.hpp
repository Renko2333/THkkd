// 原弹68..70；定帧退场与首帧背景偏移保留原读取顺序。
#pragma once
#include "simulation/math/PreciseMath.hpp"
#include "core/shared/ThrowGuard.hpp"
#include "core/stages/Stage5FirstArithmetic.hpp"
#include "core/entities/ProjectilePool.hpp"
#include "core/stages/StageResourceContext.hpp"
#include "core/math/GameMath.hpp"
namespace kaikeidou {
inline void update_stage5_first_projectile(std::uint32_t behavior,ProjectilePools& pool,std::size_t index,const StageResourceContext& background,
 const std::uint32_t& frame,RandomPrecision precision,GameMath& math){
 using namespace stage5_first_detail;const PreciseMath m{static_cast<unsigned>(precision)};auto& b=pool.bullets.at(index);
 if(behavior==68){if(signed_word(b.age)<signed_word(b.counters[0])){b.position.x = m.store(m.add(m.load(b.position.x),m.load(b.values[0])));b.position.y = m.store(m.add(m.load(b.position.y),m.load(b.values[1])));if(b.age==b.counters[0]-1u){b.values[0] = m.store(m.sub(m.load(b.position.x),m.load(background.reals[5])));b.values[1] = m.store(m.sub(m.load(b.position.y),m.load(background.reals[6])));}}else{b.position.x = m.store(m.add(m.load(background.reals[5]),m.load(b.values[0])));b.position.y = m.store(m.add(m.load(background.reals[6]),m.load(b.values[1])));}if(frame==b.counters[1])remove_projectile(pool,index,100);return;}
 if(behavior==69){if(b.age==0){b.values[0] = m.store(m.sub(m.load(b.position.x),m.load(background.reals[5])));b.values[1] = m.store(m.sub(m.load(b.position.y),m.load(background.reals[6])));}else{b.position.x = m.store(m.add(m.load(background.reals[5]),m.load(b.values[0])));b.position.y = m.store(m.add(m.load(background.reals[6]),m.load(b.values[1])));}if(frame==b.counters[1])remove_projectile(pool,index,100);return;}
 if(behavior==70){if(signed_word(b.age)<0)return;auto sine=math.sine(b.values[0]);b.angle = m.store(m.add(m.div(m.mul(m.mul(sine,m.constant(0.5)),m.load(b.speed)),m.constant(4.0)),m.load(b.values[1])));b.values[0] = m.store(m.add(m.div(m.mul(m.constant(0.09),m.load(b.speed)),m.constant(4.0)),m.load(b.values[0])));auto cosine=math.cosine(b.angle);b.position.x = m.store(m.add(m.mul(cosine,m.load(b.speed)),m.load(b.position.x)));sine=math.sine(b.angle);b.position.y = m.store(m.add(m.mul(sine,m.load(b.speed)),m.load(b.position.y)));const auto x=crt_sse2::real(b.position.x),y=crt_sse2::real(b.position.y);if(x< -40.||y< -40.||x>424.||y>488.)b.state = 0;return;}
 THKKD_THROW((std::out_of_range("Stage5 first projectile outside 68..70")));
}
}
