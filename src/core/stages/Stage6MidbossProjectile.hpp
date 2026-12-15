// 原普通弹90..92、副弹87/88，保留副弹阶段写入和发弹前颜色转换顺序。
#pragma once
#include "simulation/math/PreciseMath.hpp"
#include "core/math/CrtSse2Trig.hpp"
#include "simulation/player/PlayerState.hpp"
#include "core/shared/ThrowGuard.hpp"
#include "core/stages/Stage6MidbossArithmetic.hpp"
#include "core/stages/Stage3InitialMath.hpp"
#include "core/stages/Stage6MidbossEmission.hpp"
#include "core/shared/FinalProjectileRecord.hpp"
namespace kaikeidou {
inline void update_stage6_midboss_projectile(ProjectilePools& pool,std::uint32_t index,std::uint32_t behavior,const PlayerState& player,StageState& p,Random& random,RandomPrecision precision,GameMath& math){
 using namespace stage6_midboss_detail;const PreciseMath m{static_cast<unsigned>(precision)};const auto real=[](std::uint64_t v){return crt_sse2::real(v);};
 if(behavior==87||behavior==88){auto& s=pool.secondary.at(index);
  if(s.phase==0){s.radius = stage6_midboss_approach(s.radius,s.targetRadius,crt_sse2::bits(20.0),m.precision);if(behavior==88&&stage5_boss_final_detail::compare(m.sub(m.load(s.targetRadius),m.constant(0.1)),m.load(s.radius))<=0)s.phase = 1;}
  else if(s.phase==1){if(behavior==87){if(signed_word(p.frame)>=200){s.radius = m.store(m.mul(m.load(s.radius),m.constant(0.99)));if(real(s.radius)<=1.)s.active = 0;}}
   else{s.radius = m.store(m.mul(m.load(s.radius),m.constant(0.95)));if(real(s.radius)<=real(crt_sse2::bits(1.2))){const auto spacing=stage3_initial_turn_rate(p.integers[0],m.precision);const auto count=p.integers[0];const auto y=s.position.y,x=s.position.x;const auto blue=stage6_midboss_convert(m.mul(m.load(s.color[2]),m.constant(255.0)));const auto green=stage6_midboss_convert(m.mul(m.load(s.color[1]),m.constant(255.0)));const auto red=stage6_midboss_convert(m.mul(m.load(s.color[0]),m.constant(255.0)));stage6_midboss_emit(pool,{{4,0,{{red,green,blue}},0,255,0,40},x,y,count,spacing,crt_sse2::bits(0.5),0,0,0},player,p,random,precision,math);s.active = 0;}}
  }else if(s.phase==0xffffffffu){s.radius = stage6_midboss_approach(s.radius,0,crt_sse2::bits(20.0),m.precision);if(real(s.radius)<=1.)s.active = 0;}return;
 }
 auto& b=pool.bullets[index];
 if(behavior==90){b.position.y = m.store(m.add(m.load(b.position.y),m.load(b.values[0])));if(real(b.position.y)>real(crt_sse2::bits(456.0)))b.state = 0;b.contactDisabled = p.integers[3]!=b.counters[0];}
 else if(behavior==91){b.position.x = m.store(m.add(m.mul(m.integer(b.counters[1]),m.load(p.reals[1])),m.load(b.values[2])));b.values[1] = m.store(m.add(m.load(b.values[1]),m.load(b.values[0])));b.position.y = m.store(m.add(m.mul(m.integer(b.counters[1]),m.load(p.reals[0])),m.load(b.values[1])));if(real(b.values[1])>real(crt_sse2::bits(506.0)))b.state = 0;b.contactDisabled = p.integers[3]!=b.counters[0];}
 else if(behavior==92){const auto cosine=math.cosine(m.store(m.add(m.load(p.reals[0]),m.load(b.values[0]))));b.position.x = m.store(m.add(m.mul(cosine,m.load(b.values[1])),m.constant(192.0)));const auto sine=math.sine(m.store(m.add(m.load(p.reals[0]),m.load(b.values[0]))));b.position.y = m.store(m.add(m.mul(sine,m.load(b.values[1])),m.constant(224.0)));b.values[1] = m.store(m.add(m.load(b.values[1]),m.load(b.values[2])));if(real(b.values[1])>real(crt_sse2::bits(310.0)))b.state = 0;}
 else THKKD_THROW((std::out_of_range("Stage6 midboss projectile behavior")));
}
}
