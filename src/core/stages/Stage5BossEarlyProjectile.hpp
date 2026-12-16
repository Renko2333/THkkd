// 原普通弹73/74/76/77/78与副弹75；73分别在两次三角调用前缓存Boss槽。
#pragma once
#include "simulation/math/Trigonometry.hpp"
#include "core/math/FiniteSqrt.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/math/PreciseMath.hpp"
#include "core/math/CrtSse2Trig.hpp"
#include "simulation/math/Angles.hpp"
#include "simulation/player/PlayerState.hpp"
#include "core/shared/ThrowGuard.hpp"
#include "core/entities/ProjectileEmitter.hpp"
#include "core/shared/FinalProjectileRecord.hpp"
#include "core/entities/EnemyPool.hpp"
#include "core/entities/BossPhaseContext.hpp"
#include "core/entities/BossStageContext.hpp"
namespace kaikeidou {
inline void update_stage5_boss_early_projectile(ProjectilePools& pool,std::uint32_t index,std::uint32_t behavior,const EnemyPool& enemies,
 const BossPhaseContext& phase,BossStageContext& boss,const PlayerState& player,StageState& p,Random& random,RandomPrecision precision){
 using namespace stage5_boss_early_detail;const PreciseMath m{static_cast<unsigned>(precision)};
 if(behavior==75){auto& s=pool.secondary.at(index);
  if(s.phase==0)s.radius = easeAllowZero(s.radius,s.targetRadius,crt_sse2::bits(20.0),m.precision);
  else if(s.phase==1){const auto dx=m.store(m.sub(m.load(player.position.x),m.load(s.position.x))),dy=m.store(m.sub(m.load(player.position.y),m.load(s.position.y)));const auto angle=m.store(trig::atan2(dy,dx));const auto square=m.store(m.add(m.mul(m.load(dx),m.load(dx)),m.mul(m.load(dy),m.load(dy))));const auto distance=m.store(m.mul(finite_square_root(square,m.precision),m.constant(0.01)));const auto cosine=trig::cosine(angle);s.position.x = m.store(m.add(m.mul(cosine,m.load(distance)),m.load(s.position.x)));const auto sine=trig::sine(angle);s.position.y = m.store(m.add(m.mul(sine,m.load(distance)),m.load(s.position.y)));}
  else if(s.phase==0xffffffffu){s.radius = easeAllowZero(s.radius,0,crt_sse2::bits(20.0),m.precision);if(crt_sse2::real(s.radius)<=1.)s.active = 0;}return;
 }
 auto& b=pool.bullets[index];
 if(behavior==73){const auto enemy=[&](std::uint32_t at)->const Enemy&{return at==0xffffffffu?boss.enemy_prefix:enemies.enemies.at(at);};b.angle = p.reals[0];const auto x_boss=phase.boss_index;const auto x_argument=m.store(m.add(m.load(p.reals[0]),m.load(b.values[1])));const auto cosine=trig::cosine(x_argument);b.position.x = m.store(m.add(m.mul(cosine,m.load(b.values[0])),m.load(enemy(x_boss).position.x)));const auto y_boss=phase.boss_index;const auto y_argument=m.store(m.add(m.load(p.reals[0]),m.load(b.values[1])));const auto sine=trig::sine(y_argument);b.position.y = m.store(m.add(m.mul(sine,m.load(b.values[0])),m.load(enemy(y_boss).position.y)));return;}
 if(behavior==74){const auto cosine=trig::cosine(p.reals[0]);b.position.x = m.store(m.add(m.mul(cosine,m.load(p.reals[1])),m.load(b.position.x)));const auto sine=trig::sine(p.reals[0]);b.position.y = m.store(m.add(m.mul(sine,m.load(p.reals[1])),m.load(b.position.y)));if(b.age==420)b.state = 0;return;}
 const auto speed=[&](double scale,double base,double second_scale){const auto first_sine=trig::sine(p.reals[2]);const auto first=m.store(m.add(m.mul(first_sine,m.constant(scale)),m.constant(base)));const auto second_sine=trig::sine(p.reals[3]);return m.store(m.add(m.mul(second_sine,m.constant(second_scale)),m.load(first)));};
 const auto emit=[&](std::uint32_t kind,std::int32_t group,std::array<std::uint32_t,3> color,std::uint64_t x,std::uint64_t y,std::uint64_t velocity,std::uint64_t angle){emit_projectiles(pool,{{kind,group,color,0,255,1,41},x,y,1,0,velocity,angle,1,1},player.position.x,player.position.y,p,random,precision);};
 const auto phase_step=[&](double first,double second){p.reals[2]=m.store(m.add(m.load(p.reals[2]),m.constant(first)));p.reals[3]=m.store(m.add(m.load(p.reals[3]),m.constant(second)));};
 if(behavior==76||behavior==77){b.position.x = m.store(m.add(m.load(b.position.x),m.load(b.values[0])));const auto first_period=behavior==76?8u:b.counters[0];if(!signedRemainder(p.frame,first_period)){
   const auto velocity=speed(behavior==76?0.6:0.7,behavior==76?1.1:1.18,behavior==76?0.4:0.45);bool odd=false;if(behavior==77){odd=(b.counters[1]&1u)!=0;b.counters[1] = b.counters[1]+1;}
   emit(odd?0:1,odd?2:1,odd?std::array<std::uint32_t,3>{{0,230,230}}:std::array<std::uint32_t,3>{{0,255,255}},b.position.x,0,velocity,crt_sse2::bits(angle::halfPi));phase_step(0.28,behavior==76?0.45:0.57);
  }
  if((behavior==77||p.difficulty==1)&&!signedRemainder(p.frame,behavior==76?10u:b.counters[2])){emit(4,3,{{255,190,64}},b.position.x,0,b.values[1],crt_sse2::bits(angle::halfPi));b.values[1] = m.store(m.add(m.load(b.values[1]),m.constant(0.037)));}
  const auto x=crt_sse2::real(b.position.x);if(x<=-25.||x>=409.)b.state = 0;return;
 }
 if(behavior!=78)THKKD_THROW((std::out_of_range("Stage5 early projectile outside73..78")));const auto raw_side=b.counters[3];const auto side=raw_side<3?raw_side:3u;const bool horizontal=(side&1u)==0;auto& coordinate=horizontal?b.position.x:b.position.y;
 coordinate = m.store(side<2?m.add(m.load(coordinate),m.constant(horizontal?2.2:2.7)):m.sub(m.load(coordinate),m.constant(horizontal?2.2:2.7)));
 const auto angle=side==0?crt_sse2::bits(angle::halfPi):side==1?crt_sse2::bits(angle::pi):side==2?crt_sse2::bits(-angle::halfPi):0;
 const auto x=[&](){return horizontal?b.position.x:side==1?crt_sse2::bits(384.0):0;};const auto y=[&](){return horizontal?(side==2?crt_sse2::bits(448.0):0):b.position.y;};
 if(!signedRemainder(p.frame,horizontal?6u:5u)){const auto velocity=speed(0.55,1.02,0.45);const bool odd=(b.counters[1]&1u)!=0;b.counters[1] = b.counters[1]+1;emit(odd?0:1,odd?2:1,odd?std::array<std::uint32_t,3>{{0,230,230}}:std::array<std::uint32_t,3>{{0,255,255}},x(),y(),velocity,angle);phase_step(0.21,0.52);}
 if(!signedRemainder(p.frame,horizontal?8u:7u)){emit(4,3,{{255,190,64}},x(),y(),b.values[1],angle);b.values[1] = m.store(m.add(m.load(b.values[1]),m.constant(0.037)));}
 const auto v=crt_sse2::real(coordinate);if(side<2?v>=(horizontal?409.:473.):v<=-25.)b.state = 0;
}
}
