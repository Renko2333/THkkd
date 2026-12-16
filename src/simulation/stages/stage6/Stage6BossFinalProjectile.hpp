// 原普通100/102..105及副106；103保留源索引缓存，105移除自身后继续扫描。
#pragma once
#include "simulation/math/FloatBits.hpp"
#include "simulation/math/Trigonometry.hpp"
#include "simulation/math/FiniteSqrt.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/math/PreciseMath.hpp"
#include "simulation/player/PlayerState.hpp"
#include "simulation/ThrowGuard.hpp"
#include "simulation/projectile/ProjectileEmitter.hpp"
namespace kaikeidou {
inline void update_stage6_boss_final_projectile(ProjectilePools& pool,std::uint32_t index,ProjectileBehavior behavior,const PlayerState& player,StageState& p,Random& random,RandomPrecision precision){
 const PreciseMath m{static_cast<unsigned>(precision)};const auto real=[](std::uint64_t v){return fp::real(v);};
 auto& b=pool.bullets[index];
 if(behavior == ProjectileBehavior::TrenchStream){b.position.y = easeAllowZero(b.position.y,b.values[0],b.values[1],m.precision);if(compare(m.integer(b.age),m.load(b.values[2]))==0)pool.bullets[index].clear(BulletClear::All);const auto y=b.position.y;const auto difference=((y>>52)&2047u)==2047u?y:m.store(m.sub(m.load(y),m.load(b.values[0])));const auto magnitude=magnitudePreservingNaN(difference);if(real(magnitude)<=real(fp::bits(30.0)))final_projectile_recolor(pool,index,255,0,0);return;}
 if(behavior == ProjectileBehavior::Animal){if(!signedRemainder(b.age,b.counters[0])){const auto angle=b.values[1],speed=b.values[0],y=b.position.y,x=b.position.x;emit_projectiles(pool,{{9,0,{{255,0,0}},2,255,1,41},x,y,1,0,speed,angle,1,LaunchPattern::Ramp},player,p,random,precision);b.values[1] = m.store(m.add(m.load(b.values[1]),m.constant(0.111)));}return;}
 if(behavior == ProjectileBehavior::Mineral){const auto first=b.counters[0],second=b.counters[1];ProjectileLinks links(pool);auto& a=links[first];auto& z=links[second];b.position.x = m.store(m.add(m.mul(m.sub(m.load(z.position.x),m.load(a.position.x)),m.load(b.values[0])),m.load(a.position.x)));b.position.y = m.store(m.add(m.mul(m.sub(m.load(z.position.y),m.load(a.position.y)),m.load(b.values[0])),m.load(a.position.y)));const auto difference=z.opacity-a.opacity;const auto scaled=colorInteger(m.mul(m.integer(difference),m.load(b.values[0])));b.opacity = scaled+a.opacity;return;}
 if(behavior == ProjectileBehavior::PlantSeed){b.position.x = m.store(m.add(m.load(b.position.x),m.load(b.velocity.x)));if(real(b.position.x)>real(fp::bits(414.0))||real(b.position.x)<real(fp::bits(-30.0)))b.state = 0;return;}
 if(behavior == ProjectileBehavior::PlantLeaf){b.position.x = m.store(m.add(m.load(b.position.x),m.load(b.velocity.x)));b.position.y = m.store(m.add(m.load(b.position.y),m.load(b.velocity.y)));for(auto& other:pool.bullets){if(other.state!=1||other.kind!=11)continue;const auto dx=magnitudePreservingNaN(m.store(m.sub(m.load(b.position.x),m.load(other.position.x))));if(real(dx)>real(fp::bits(8.0)))continue;const auto dy=magnitudePreservingNaN(m.store(m.sub(m.load(b.position.y),m.load(other.position.y))));if(real(dy)>real(fp::bits(8.0)))continue;const auto speed=m.store(m.add(m.load(p.reals[0]),m.constant(0.1)));const auto y=b.position.y,x=b.position.x;emit_projectiles(pool,{{9,2,{{0,255,0}},2,255,1,41},x,y,1,0,speed,0,0,LaunchPattern::Straight},player,p,random,precision);pool.bullets[index].clear(BulletClear::All);}if(real(b.position.y)>real(fp::bits(480.0)))b.state = 0;return;}
 THKKD_THROW((std::out_of_range("Stage6 final projectile behavior")));
}
}
