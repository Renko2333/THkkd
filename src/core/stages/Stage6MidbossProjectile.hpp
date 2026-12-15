// 原普通弹90..92、副弹87/88，保留副弹阶段写入和发弹前颜色转换顺序。
#pragma once
#include "simulation/player/PlayerState.hpp"
#include "core/shared/ThrowGuard.hpp"
#include "core/stages/Stage6MidbossArithmetic.hpp"
#include "core/stages/Stage3InitialMath.hpp"
#include "core/stages/Stage6MidbossEmission.hpp"
#include "core/shared/FinalProjectileRecord.hpp"
namespace kaikeidou {
inline void update_stage6_midboss_projectile(ProjectilePools& pool,std::uint32_t index,std::uint32_t behavior,const PlayerState& player,PatternParameters& p,Random& random,RandomPrecision precision,GameMath& math){
 using namespace stage6_midboss_detail;const Arithmetic m{{static_cast<unsigned>(precision)}};const auto real=[](std::uint64_t v){return crt_sse2::real(v);};
 if(behavior==87||behavior==88){auto& s=pool.secondary.at(index);
  if(s.phase==0){s.radius = stage6_midboss_approach(s.radius,s.targetRadius,constant(0x6d1a40),m.precision);if(behavior==88&&stage5_boss_final_detail::compare(m.sub(m.q(s.targetRadius),m.c(0x6d1960)),m.q(s.radius))<=0)s.phase = 1;}
  else if(s.phase==1){if(behavior==87){if(signed_word(p.game_frame)>=200){s.radius = m.store(m.mul(m.q(s.radius),m.c(0x6d1bd0)));if(real(s.radius)<=1.)s.active = 0;}}
   else{s.radius = m.store(m.mul(m.q(s.radius),m.c(0x6d1a20)));if(real(s.radius)<=real(constant(0x6d1a00))){const auto spacing=stage3_initial_turn_rate(p.integers[0],m.precision);const auto count=p.integers[0];const auto y=s.position.y,x=s.position.x;const auto blue=stage6_midboss_convert(m.mul(m.q(s.color[2]),m.c(0x6a7eb8)));const auto green=stage6_midboss_convert(m.mul(m.q(s.color[1]),m.c(0x6a7eb8)));const auto red=stage6_midboss_convert(m.mul(m.q(s.color[0]),m.c(0x6a7eb8)));stage6_midboss_emit(pool,{{4,0,{{red,green,blue}},0,255,0,40},x,y,count,spacing,constant(0x6d19c0),0,0,0},player,p,random,precision,math);s.active = 0;}}
  }else if(s.phase==0xffffffffu){s.radius = stage6_midboss_approach(s.radius,0,constant(0x6d1a40),m.precision);if(real(s.radius)<=1.)s.active = 0;}return;
 }
 final_projectile_detail::Record b{pool,index};const auto q=[&](std::size_t o){return m.q(b.quad(o));};const auto put=[&](std::size_t o,binary_float::Number v){b.quad(o,m.store(v));};
 if(behavior==90){put(0x48,m.add(q(0x48),q(0xa0)));if(real(b.quad(0x48))>real(constant(0x6d1a48)))b.word(0,0);b.word(0x3c,p.integers[3]!=b.word(0x78));}
 else if(behavior==91){put(0x40,m.add(m.mul(m.i(b.word(0x7c)),m.q(p.reals[1])),q(0xb0)));put(0xa8,m.add(q(0xa8),q(0xa0)));put(0x48,m.add(m.mul(m.i(b.word(0x7c)),m.q(p.reals[0])),q(0xa8)));if(real(b.quad(0xa8))>real(constant(0x6d1bc8)))b.word(0,0);b.word(0x3c,p.integers[3]!=b.word(0x78));}
 else if(behavior==92){const auto cosine=math.cosine(m.store(m.add(m.q(p.reals[0]),q(0xa0))));put(0x40,m.add(m.mul(cosine,q(0xa8)),m.c(0x6d1a60)));const auto sine=math.sine(m.store(m.add(m.q(p.reals[0]),q(0xa0))));put(0x48,m.add(m.mul(sine,q(0xa8)),m.c(0x6d1af0)));put(0xa8,m.add(q(0xa8),q(0xb0)));if(real(b.quad(0xa8))>real(constant(0x6d1bc0)))b.word(0,0);}
 else THKKD_THROW((std::out_of_range("Stage6 midboss projectile behavior")));
}
}
