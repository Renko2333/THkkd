// 普通弹128..139；原效果、发射、参数别名和同对象行为切换。
#pragma once
#include "core/entities/BossStageContext.hpp"
#include "core/entities/ProjectilePool.hpp"
#include "simulation/player/PlayerState.hpp"
#include "core/shared/ThrowGuard.hpp"
#include "core/stages/ExBossMiddleProjectileArithmetic.hpp"
#include "core/stages/ExBossMiddleProjectileEmitter.hpp"
#include "core/shared/EffectPool.hpp"

namespace kaikeidou::ex_boss_middle_projectile_detail {
inline std::uint32_t integer_slot(const PatternParameters& p,const EnemyDeathContext& death,const StagePatternContext& extra,std::uint32_t index){const auto a=0xa78558u+index*4u;if(a>=0xa78558u&&a<0xa7856cu)return p.integers[(a-0xa78558u)/4u];if(a==0xa7856cu)return death.pattern_integer_5;if(a>=0xa78570u&&a<0xa785a8u)return extra.integers_6_to_19[(a-0xa78570u)/4u];THKKD_THROW((std::out_of_range("EX middle global integer outside0..19")));}
}
namespace kaikeidou {
inline void update_ex_boss_middle_projectile(ProjectilePools& pool,std::uint32_t index,std::uint32_t behavior,EffectPool& effects,const PlayerState& player,const PatternParameters& p,const BossStageContext& context,const EnemyDeathContext& death,const StagePatternContext& extra,Random& random,RandomPrecision precision,GameMath& math,BossStageServices& services){
 using namespace ex_boss_middle_projectile_detail;const Arithmetic m{static_cast<unsigned>(precision)};auto& b=pool.bullets[index];const auto c=[](std::uint32_t a){return crt_sse2::real(constant(a));};
 if(behavior==128){b.position.x = m.store(m.add(m.mul(m.q(b.velocity.x),m.q(b.values[0])),m.q(b.position.x)));b.position.y = m.store(m.add(m.mul(m.q(b.velocity.y),m.q(b.values[0])),m.q(b.position.y)));b.values[0] = ease_option_value(b.values[0],constant(0x6d1900),constant(0x6b25f8),m.precision);if(b.age==350)remove_projectile(pool,index,0);return;}
 if(behavior==129){b.position.x = ease_option_value(b.position.x,constant(0x6d1a60),constant(0x6d1ba8),m.precision);b.position.y = ease_option_value(b.position.y,constant(0x6d1af0),constant(0x6d1ba8),m.precision);
  const auto effect=[&](std::uint32_t kind){const auto blue=255u-p.integers[4],green=255u-p.integers[3],red=255u-p.integers[2];const auto color=services.color(red,green,blue);allocate_effect(effects,pool.sound_triggers,{kind,color,constant(0x6d1a60),constant(0x6d1af0)});};
  if(b.age==60)effect(10);
  else if(b.age==100){effect(14);for(unsigned j=0;j<30;++j){for(unsigned slow=0;slow<2;++slow){const auto angle=m.store(m.mul(random.real_number(constant(0x6d1c60),precision),m.c(0x6d1950)));const auto v=m.mul(random.real_number(constant(0x6b25b8),precision),m.c(0x6a7708));const auto speed=m.store(m.add(v,slow?m.q(0x3ff0000000000000ull):m.c(0x6d1948)));const auto blue=255u-p.integers[4],green=255u-p.integers[3],red=255u-p.integers[2];ex_boss_middle_projectile_emit(pool,{{11,1,{{red,green,blue}},2,255,0,41},constant(0x6d1a60),constant(0x6d1af0),1,0,speed,angle,1,0},player,p,random,precision,math);}}}
  else if(b.age==101)remove_projectile(pool,index,100);return;
 }
 if(behavior==130){auto angle=m.store(m.add(m.q(context.extra_reals[0]),m.q(b.values[0])));auto v=math.cosine(angle);b.position.x = m.store(m.add(m.mul(v,m.q(b.values[1])),m.q(p.reals[0])));angle=m.store(m.add(m.q(context.extra_reals[0]),m.q(b.values[0])));v=math.sine(angle);b.position.y = m.store(m.add(m.mul(v,m.q(b.values[1])),m.q(p.reals[1])));return;}
 if(behavior==131) {
     ProjectileLinks links(pool);
     for(auto axis : {&Position::x, &Position::y}) {
         const auto& start = links[integer_slot(p,death,extra,b.counters[0])];
         const auto& end = links[integer_slot(p,death,extra,b.counters[1])];
         b.position.*axis = m.store(m.add(m.mul(m.div(m.sub(m.q(end.position.*axis),m.q(start.position.*axis)),m.c(0x6d1910)),m.i(b.counters[2])),m.q(start.position.*axis)));
     }
     return;
 }
 if(behavior==132){b.position.x = m.store(m.add(m.q(b.position.x),m.q(b.values[0])));b.position.y = m.store(m.add(m.q(b.position.y),m.q(b.values[1])));if(signed_word(b.counters[0])>=0){if(crt_sse2::real(b.position.x)<c(0x6d18e8)||crt_sse2::real(b.position.x)>c(0x6d1b80)){b.values[0] = m.store(m.mul(m.q(b.values[0]),m.c(0x6aca58)));b.counters[0] = b.counters[0]-1;}if(crt_sse2::real(b.position.y)<c(0x6d18e8)||crt_sse2::real(b.position.y)>c(0x6d1b78)){b.values[1] = m.store(m.mul(m.q(b.values[1]),m.c(0x6aca58)));b.counters[0] = b.counters[0]-1;}}else if(crt_sse2::real(b.position.y)>c(0x6d19f8)||crt_sse2::real(b.position.x)<c(0x6d19f0)||crt_sse2::real(b.position.x)>c(0x6d19e8)||crt_sse2::real(b.position.y)<c(0x6d19f0))b.state = 0;return;}
 if(behavior==133){b.values[0] = m.store(m.sub(m.q(b.values[0]),m.c(0x6d1b70)));b.values[1] = m.store(m.add(m.q(b.values[1]),m.c(0x6d1968)));b.values[2] = m.store(m.add(m.q(b.values[2]),m.c(0x6d1b68)));auto v=math.sine(b.values[1]);const auto first=m.store(m.mul(v,m.c(0x6d1ae8)));v=math.sine(b.values[2]);const auto radius=m.store(m.add(m.mul(v,m.c(0x6d1a40)),m.q(first)));v=math.cosine(b.values[0]);b.position.x = m.store(m.add(m.mul(v,m.q(radius)),m.q(p.reals[0])));v=math.sine(b.values[0]);b.position.y = m.store(m.add(m.mul(v,m.q(radius)),m.q(p.reals[1])));return;}
 if(behavior==135){b.position.x = m.store(m.add(m.q(b.position.x),m.q(b.velocity.x)));b.position.y = m.store(m.add(m.q(b.position.y),m.q(b.velocity.y)));b.velocity.x = m.store(m.mul(m.q(b.velocity.x),m.c(0x6d1b10)));b.velocity.y = m.store(m.mul(m.q(b.velocity.y),m.c(0x6d1b10)));if(b.age==90){if(!b.counters[2]){remove_projectile(pool,index,100);return;}b.behavior = crt_sse2::real(b.values[0])>=0.?(crt_sse2::real(b.values[1])>=0.?139u:138u):(crt_sse2::real(b.values[1])>=0.?137u:136u);b.color[0] = 255;b.color[1] = 255;b.color[2] = 0;b.angle = m.store(m.add(m.q(b.angle),m.c(0x6d1860)));}return;}
 if(behavior==134||(behavior>=136&&behavior<=139)){if(remainder(b.age,b.counters[0])!=signed_word(b.counters[1]))return;b.position.x = m.store(m.add(m.q(b.position.x),m.q(behavior==134?b.velocity.x:b.values[0])));b.position.y = m.store(m.add(m.q(b.position.y),m.q(behavior==134?b.velocity.y:b.values[1])));bool outside=false;
  if(behavior==134)outside=crt_sse2::real(b.position.x)<c(0x6d1840)||crt_sse2::real(b.position.y)<c(0x6d1840)||crt_sse2::real(b.position.x)>c(0x6d1a38)||crt_sse2::real(b.position.y)>c(0x6d18c8);
  else if(behavior==136)outside=crt_sse2::real(b.position.x)<c(0x6d1840)||crt_sse2::real(b.position.y)<c(0x6d1840);
  else if(behavior==137)outside=crt_sse2::real(b.position.x)<c(0x6d1840)||crt_sse2::real(b.position.y)>c(0x6d18c8);
  else if(behavior==138)outside=crt_sse2::real(b.position.x)>c(0x6d1a38)||crt_sse2::real(b.position.y)<c(0x6d1840);
  else outside=crt_sse2::real(b.position.x)>c(0x6d1a38)||crt_sse2::real(b.position.y)>c(0x6d18c8);
  if(outside)b.state = 0;return;
 }
 THKKD_THROW((std::out_of_range("EX middle projectile outside128..139")));
}
}
