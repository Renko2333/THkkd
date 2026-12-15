// 普通弹128..139；原效果、发射、参数别名和同对象行为切换。
#pragma once
#include "simulation/math/PreciseMath.hpp"
#include "core/math/CrtSse2Trig.hpp"
#include "simulation/math/Angles.hpp"
#include "core/entities/ProjectilePool.hpp"
#include "simulation/player/PlayerState.hpp"
#include "core/shared/ThrowGuard.hpp"
#include "core/stages/ExBossMiddleProjectileArithmetic.hpp"
#include "core/stages/ExBossMiddleProjectileEmitter.hpp"
#include "core/shared/EffectPool.hpp"

namespace kaikeidou::ex_boss_middle_projectile_detail {
}
namespace kaikeidou {
inline void update_ex_boss_middle_projectile(ProjectilePools& pool,std::uint32_t index,std::uint32_t behavior,EffectPool& effects,const PlayerState& player,const StageState& stage,Random& random,RandomPrecision precision,GameMath& math,BossStageServices& services){
 using namespace ex_boss_middle_projectile_detail;const PreciseMath m{static_cast<unsigned>(precision)};auto& b=pool.bullets[index];const auto c=[](double a){return a;};
 if(behavior==128){b.position.x = m.store(m.add(m.mul(m.load(b.velocity.x),m.load(b.values[0])),m.load(b.position.x)));b.position.y = m.store(m.add(m.mul(m.load(b.velocity.y),m.load(b.values[0])),m.load(b.position.y)));b.values[0] = easeToward(b.values[0],crt_sse2::bits(0.2),crt_sse2::bits(30.0),m.precision);if(b.age==350)remove_projectile(pool,index,0);return;}
 if(behavior==129){b.position.x = easeToward(b.position.x,crt_sse2::bits(192.0),crt_sse2::bits(15.0),m.precision);b.position.y = easeToward(b.position.y,crt_sse2::bits(224.0),crt_sse2::bits(15.0),m.precision);
  const auto effect=[&](std::uint32_t kind){const auto blue=255u-stage.integers[4],green=255u-stage.integers[3],red=255u-stage.integers[2];const auto color=services.color(red,green,blue);allocate_effect(effects,pool.sound_triggers,{kind,color,crt_sse2::bits(192.0),crt_sse2::bits(224.0)});};
  if(b.age==60)effect(10);
  else if(b.age==100){effect(14);for(unsigned j=0;j<30;++j){for(unsigned slow=0;slow<2;++slow){const auto angle=m.store(m.mul(random.real_number(crt_sse2::bits(6283.0),precision),m.constant(0.001)));const auto v=m.mul(random.real_number(crt_sse2::bits(100.0),precision),m.constant(0.01));const auto speed=m.store(m.add(v,slow?m.load(0x3ff0000000000000ull):m.constant(2.0)));const auto blue=255u-stage.integers[4],green=255u-stage.integers[3],red=255u-stage.integers[2];ex_boss_middle_projectile_emit(pool,{{11,1,{{red,green,blue}},2,255,0,41},crt_sse2::bits(192.0),crt_sse2::bits(224.0),1,0,speed,angle,1,0},player,stage,random,precision,math);}}}
  else if(b.age==101)remove_projectile(pool,index,100);return;
 }
 if(behavior==130){auto angle=m.store(m.add(m.load(stage.reals[2]),m.load(b.values[0])));auto v=math.cosine(angle);b.position.x = m.store(m.add(m.mul(v,m.load(b.values[1])),m.load(stage.reals[0])));angle=m.store(m.add(m.load(stage.reals[2]),m.load(b.values[0])));v=math.sine(angle);b.position.y = m.store(m.add(m.mul(v,m.load(b.values[1])),m.load(stage.reals[1])));return;}
 if(behavior==131) {
     ProjectileLinks links(pool);
     for(auto axis : {&Position::x, &Position::y}) {
         const auto& start = links[stage.integers[b.counters[0]]];
         const auto& end = links[stage.integers[b.counters[1]]];
         b.position.*axis = m.store(m.add(m.mul(m.div(m.sub(m.load(end.position.*axis),m.load(start.position.*axis)),m.constant(5.0)),m.integer(b.counters[2])),m.load(start.position.*axis)));
     }
     return;
 }
 if(behavior==132){b.position.x = m.store(m.add(m.load(b.position.x),m.load(b.values[0])));b.position.y = m.store(m.add(m.load(b.position.y),m.load(b.values[1])));if(signed_word(b.counters[0])>=0){if(crt_sse2::real(b.position.x)<c(8.0)||crt_sse2::real(b.position.x)>c(376.0)){b.values[0] = m.store(m.mul(m.load(b.values[0]),m.constant(-1.0)));b.counters[0] = b.counters[0]-1;}if(crt_sse2::real(b.position.y)<c(8.0)||crt_sse2::real(b.position.y)>c(440.0)){b.values[1] = m.store(m.mul(m.load(b.values[1]),m.constant(-1.0)));b.counters[0] = b.counters[0]-1;}}else if(crt_sse2::real(b.position.y)>c(468.0)||crt_sse2::real(b.position.x)<c(-20.0)||crt_sse2::real(b.position.x)>c(404.0)||crt_sse2::real(b.position.y)<c(-20.0))b.state = 0;return;}
 if(behavior==133){b.values[0] = m.store(m.sub(m.load(b.values[0]),m.constant(0.07)));b.values[1] = m.store(m.add(m.load(b.values[1]),m.constant(0.03)));b.values[2] = m.store(m.add(m.load(b.values[2]),m.constant(0.013)));auto v=math.sine(b.values[1]);const auto first=m.store(m.mul(v,m.constant(40.0)));v=math.sine(b.values[2]);const auto radius=m.store(m.add(m.mul(v,m.constant(20.0)),m.load(first)));v=math.cosine(b.values[0]);b.position.x = m.store(m.add(m.mul(v,m.load(radius)),m.load(stage.reals[0])));v=math.sine(b.values[0]);b.position.y = m.store(m.add(m.mul(v,m.load(radius)),m.load(stage.reals[1])));return;}
 if(behavior==135){b.position.x = m.store(m.add(m.load(b.position.x),m.load(b.velocity.x)));b.position.y = m.store(m.add(m.load(b.position.y),m.load(b.velocity.y)));b.velocity.x = m.store(m.mul(m.load(b.velocity.x),m.constant(0.96)));b.velocity.y = m.store(m.mul(m.load(b.velocity.y),m.constant(0.96)));if(b.age==90){if(!b.counters[2]){remove_projectile(pool,index,100);return;}b.behavior = crt_sse2::real(b.values[0])>=0.?(crt_sse2::real(b.values[1])>=0.?139u:138u):(crt_sse2::real(b.values[1])>=0.?137u:136u);b.color[0] = 255;b.color[1] = 255;b.color[2] = 0;b.angle = m.store(m.add(m.load(b.angle),m.constant(angle::pi)));}return;}
 if(behavior==134||(behavior>=136&&behavior<=139)){if(remainder(b.age,b.counters[0])!=signed_word(b.counters[1]))return;b.position.x = m.store(m.add(m.load(b.position.x),m.load(behavior==134?b.velocity.x:b.values[0])));b.position.y = m.store(m.add(m.load(b.position.y),m.load(behavior==134?b.velocity.y:b.values[1])));bool outside=false;
  if(behavior==134)outside=crt_sse2::real(b.position.x)<c(-32.0)||crt_sse2::real(b.position.y)<c(-32.0)||crt_sse2::real(b.position.x)>c(416.0)||crt_sse2::real(b.position.y)>c(480.0);
  else if(behavior==136)outside=crt_sse2::real(b.position.x)<c(-32.0)||crt_sse2::real(b.position.y)<c(-32.0);
  else if(behavior==137)outside=crt_sse2::real(b.position.x)<c(-32.0)||crt_sse2::real(b.position.y)>c(480.0);
  else if(behavior==138)outside=crt_sse2::real(b.position.x)>c(416.0)||crt_sse2::real(b.position.y)<c(-32.0);
  else outside=crt_sse2::real(b.position.x)>c(416.0)||crt_sse2::real(b.position.y)>c(480.0);
  if(outside)b.state = 0;return;
 }
 THKKD_THROW((std::out_of_range("EX middle projectile outside128..139")));
}
}
