// 原普通100/102..105及副106；103保留源索引缓存，105移除自身后继续扫描。
#pragma once
#include "simulation/math/Trigonometry.hpp"
#include "simulation/math/FiniteSqrt.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/math/PreciseMath.hpp"
#include "simulation/math/CrtSse2Trig.hpp"
#include "simulation/player/PlayerState.hpp"
#include "simulation/ThrowGuard.hpp"
#include "simulation/projectile/ProjectileEmitter.hpp"
namespace kaikeidou {
inline void update_stage6_boss_final_projectile(ProjectilePools& pool,std::uint32_t index,std::uint32_t behavior,const PlayerState& player,StageState& p,Random& random,RandomPrecision precision){
 const PreciseMath m{static_cast<unsigned>(precision)};const auto real=[](std::uint64_t v){return crt_sse2::real(v);};
 if(behavior==106){auto& s=pool.secondary.at(index);if(!s.phase)s.radius = easeAllowZero(s.radius,s.targetRadius,crt_sse2::bits(20.0),m.precision);else if(s.phase==1){const auto dx=m.store(m.sub(m.load(player.position.x),m.load(s.position.x))),dy=m.store(m.sub(m.load(player.position.y),m.load(s.position.y)));const auto angle=m.store(trig::atan2(dy,dx));const auto square=m.store(m.add(m.mul(m.load(dx),m.load(dx)),m.mul(m.load(dy),m.load(dy))));const auto distance=m.store(m.mul(finite_square_root(square,m.precision),m.constant(0.01)));const auto cosine=trig::cosine(angle);s.position.x = m.store(m.add(m.mul(cosine,m.load(distance)),m.load(s.position.x)));const auto sine=trig::sine(angle);s.position.y = m.store(m.add(m.mul(sine,m.load(distance)),m.load(s.position.y)));s.radius = easeAllowZero(s.radius,pool.secondary[0].targetRadius,crt_sse2::bits(50.0),m.precision);}else if(s.phase==0xffffffffu){s.radius = easeAllowZero(s.radius,0,crt_sse2::bits(20.0),m.precision);if(real(s.radius)<=1.)s.active = 0;}return;}
 auto& b=pool.bullets[index];
 if(behavior==100){b.position.y = easeAllowZero(b.position.y,b.values[0],b.values[1],m.precision);if(compare(m.integer(b.age),m.load(b.values[2]))==0)remove_projectile(pool,index,100);const auto y=b.position.y;const auto difference=((y>>52)&2047u)==2047u?y:m.store(m.sub(m.load(y),m.load(b.values[0])));const auto magnitude=magnitudePreservingNaN(difference);if(real(magnitude)<=real(crt_sse2::bits(30.0)))final_projectile_recolor(pool,index,255,0,0);return;}
 if(behavior==102){if(!signedRemainder(b.age,b.counters[0])){const auto angle=b.values[1],speed=b.values[0],y=b.position.y,x=b.position.x;emit_projectiles(pool,{{9,0,{{255,0,0}},2,255,1,41},x,y,1,0,speed,angle,1,2},player,p,random,precision);b.values[1] = m.store(m.add(m.load(b.values[1]),m.constant(0.111)));}return;}
 if(behavior==103){const auto first=b.counters[0],second=b.counters[1];ProjectileLinks links(pool);auto& a=links[first];auto& z=links[second];b.position.x = m.store(m.add(m.mul(m.sub(m.load(z.position.x),m.load(a.position.x)),m.load(b.values[0])),m.load(a.position.x)));b.position.y = m.store(m.add(m.mul(m.sub(m.load(z.position.y),m.load(a.position.y)),m.load(b.values[0])),m.load(a.position.y)));const auto difference=z.opacity-a.opacity;const auto scaled=colorInteger(m.mul(m.integer(difference),m.load(b.values[0])));b.opacity = scaled+a.opacity;return;}
 if(behavior==104){b.position.x = m.store(m.add(m.load(b.position.x),m.load(b.velocity.x)));if(real(b.position.x)>real(crt_sse2::bits(414.0))||real(b.position.x)<real(crt_sse2::bits(-30.0)))b.state = 0;return;}
 if(behavior==105){b.position.x = m.store(m.add(m.load(b.position.x),m.load(b.velocity.x)));b.position.y = m.store(m.add(m.load(b.position.y),m.load(b.velocity.y)));for(auto& other:pool.bullets){if(other.state!=1||other.kind!=11)continue;const auto dx=magnitudePreservingNaN(m.store(m.sub(m.load(b.position.x),m.load(other.position.x))));if(real(dx)>real(crt_sse2::bits(8.0)))continue;const auto dy=magnitudePreservingNaN(m.store(m.sub(m.load(b.position.y),m.load(other.position.y))));if(real(dy)>real(crt_sse2::bits(8.0)))continue;const auto speed=m.store(m.add(m.load(p.reals[0]),m.constant(0.1)));const auto y=b.position.y,x=b.position.x;emit_projectiles(pool,{{9,2,{{0,255,0}},2,255,1,41},x,y,1,0,speed,0,0,0},player,p,random,precision);remove_projectile(pool,index,100);}if(real(b.position.y)>real(crt_sse2::bits(480.0)))b.state = 0;return;}
 THKKD_THROW((std::out_of_range("Stage6 final projectile behavior")));
}
}
