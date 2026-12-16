// 普通弹128..139；原效果、发射、参数别名和同对象行为切换。
#pragma once
#include "simulation/math/FloatBits.hpp"
#include "simulation/Color.hpp"
#include "simulation/math/Trigonometry.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/math/PreciseMath.hpp"
#include "simulation/math/Angles.hpp"
#include "simulation/projectile/ProjectilePool.hpp"
#include "simulation/player/PlayerState.hpp"
#include "simulation/ThrowGuard.hpp"
#include "simulation/projectile/ProjectileEmitter.hpp"
#include "simulation/effects/EffectPool.hpp"

namespace kaikeidou {
inline void update_ex_boss_middle_projectile(ProjectilePools& pool,std::uint32_t index,ProjectileBehavior behavior,EffectPool& effects,const PlayerState& player,const StageState& stage,Random& random,RandomPrecision precision){
 const PreciseMath m{static_cast<unsigned>(precision)};auto& b=pool.bullets[index];const auto c=[](double a){return a;};
 if(behavior == ProjectileBehavior::SurpriseBurst){b.position.x = m.store(m.add(m.mul(m.load(b.velocity.x),m.load(b.values[0])),m.load(b.position.x)));b.position.y = m.store(m.add(m.mul(m.load(b.velocity.y),m.load(b.values[0])),m.load(b.position.y)));b.values[0] = easeToward(b.values[0],fp::bits(0.2),fp::bits(30.0),m.precision);if(b.age==350)pool.bullets[index].clear(BulletClear::RespectProtection);return;}
 if(behavior == ProjectileBehavior::SurpriseReturn){b.position.x = easeToward(b.position.x,fp::bits(192.0),fp::bits(15.0),m.precision);b.position.y = easeToward(b.position.y,fp::bits(224.0),fp::bits(15.0),m.precision);
  const auto effect=[&](std::uint32_t kind){const auto blue=255u-stage.integers[4],green=255u-stage.integers[3],red=255u-stage.integers[2];const auto color=packedColor(red,green,blue);allocate_effect(effects,pool.sounds,{kind,color,fp::bits(192.0),fp::bits(224.0)});};
  if(b.age==60)effect(10);
  else if(b.age==100){effect(14);for(unsigned j=0;j<30;++j){for(unsigned slow=0;slow<2;++slow){const auto angle=m.store(m.mul(random.real_number(fp::bits(6283.0),precision),m.constant(0.001)));const auto v=m.mul(random.real_number(fp::bits(100.0),precision),m.constant(0.01));const auto speed=m.store(m.add(v,slow?m.constant(1.0):m.constant(2.0)));const auto blue=255u-stage.integers[4],green=255u-stage.integers[3],red=255u-stage.integers[2];emit_projectiles(pool,{{11,1,{{red,green,blue}},2,255,0,41},fp::bits(192.0),fp::bits(224.0),1,0,speed,angle,1,LaunchPattern::Straight},player,stage,random,precision);}}}
  else if(b.age==101)pool.bullets[index].clear(BulletClear::All);return;
 }
 if(behavior == ProjectileBehavior::PandoraOrbit){auto angle=m.store(m.add(m.load(stage.reals[2]),m.load(b.values[0])));auto v=trig::cosine(angle);b.position.x = m.store(m.add(m.mul(v,m.load(b.values[1])),m.load(stage.reals[0])));angle=m.store(m.add(m.load(stage.reals[2]),m.load(b.values[0])));v=trig::sine(angle);b.position.y = m.store(m.add(m.mul(v,m.load(b.values[1])),m.load(stage.reals[1])));return;}
 if(behavior == ProjectileBehavior::PandoraChild) {
     ProjectileLinks links(pool);
     for(auto axis : {&Position::x, &Position::y}) {
         const auto& start = links[stage.integers[b.counters[0]]];
         const auto& end = links[stage.integers[b.counters[1]]];
         b.position.*axis = m.store(m.add(m.mul(m.div(m.sub(m.load(end.position.*axis),m.load(start.position.*axis)),m.constant(5.0)),m.integer(b.counters[2])),m.load(start.position.*axis)));
     }
     return;
 }
 if(behavior == ProjectileBehavior::PandoraDrift){b.position.x = m.store(m.add(m.load(b.position.x),m.load(b.values[0])));b.position.y = m.store(m.add(m.load(b.position.y),m.load(b.values[1])));if(signedWord(b.counters[0])>=0){if(fp::real(b.position.x)<c(8.0)||fp::real(b.position.x)>c(376.0)){b.values[0] = m.store(m.mul(m.load(b.values[0]),m.constant(-1.0)));b.counters[0] = b.counters[0]-1;}if(fp::real(b.position.y)<c(8.0)||fp::real(b.position.y)>c(440.0)){b.values[1] = m.store(m.mul(m.load(b.values[1]),m.constant(-1.0)));b.counters[0] = b.counters[0]-1;}}else if(fp::real(b.position.y)>c(468.0)||fp::real(b.position.x)<c(-20.0)||fp::real(b.position.x)>c(404.0)||fp::real(b.position.y)<c(-20.0))b.state = 0;return;}
 if(behavior == ProjectileBehavior::PandoraTurn){b.values[0] = m.store(m.sub(m.load(b.values[0]),m.constant(0.07)));b.values[1] = m.store(m.add(m.load(b.values[1]),m.constant(0.03)));b.values[2] = m.store(m.add(m.load(b.values[2]),m.constant(0.013)));auto v=trig::sine(b.values[1]);const auto first=m.store(m.mul(v,m.constant(40.0)));v=trig::sine(b.values[2]);const auto radius=m.store(m.add(m.mul(v,m.constant(20.0)),m.load(first)));v=trig::cosine(b.values[0]);b.position.x = m.store(m.add(m.mul(v,m.load(radius)),m.load(stage.reals[0])));v=trig::sine(b.values[0]);b.position.y = m.store(m.add(m.mul(v,m.load(radius)),m.load(stage.reals[1])));return;}
 if(behavior == ProjectileBehavior::Projection){b.position.x = m.store(m.add(m.load(b.position.x),m.load(b.velocity.x)));b.position.y = m.store(m.add(m.load(b.position.y),m.load(b.velocity.y)));b.velocity.x = m.store(m.mul(m.load(b.velocity.x),m.constant(0.96)));b.velocity.y = m.store(m.mul(m.load(b.velocity.y),m.constant(0.96)));if(b.age==90){if(!b.counters[2]){pool.bullets[index].clear(BulletClear::All);return;}b.behavior = fp::real(b.values[0])>=0.?(fp::real(b.values[1])>=0.?ProjectileBehavior::ProjectionDownRight:ProjectileBehavior::ProjectionUpRight):(fp::real(b.values[1])>=0.?ProjectileBehavior::ProjectionDownLeft:ProjectileBehavior::ProjectionUpLeft);b.color[0] = 255;b.color[1] = 255;b.color[2] = 0;b.angle = m.store(m.add(m.load(b.angle),m.constant(angle::pi)));}return;}
 if(behavior == ProjectileBehavior::HigherSelf||(behavior >= ProjectileBehavior::ProjectionUpLeft&&behavior <= ProjectileBehavior::ProjectionDownRight)){if(signedRemainder(b.age,b.counters[0])!=signedWord(b.counters[1]))return;b.position.x = m.store(m.add(m.load(b.position.x),m.load(behavior == ProjectileBehavior::HigherSelf?b.velocity.x:b.values[0])));b.position.y = m.store(m.add(m.load(b.position.y),m.load(behavior == ProjectileBehavior::HigherSelf?b.velocity.y:b.values[1])));bool outside=false;
  if(behavior == ProjectileBehavior::HigherSelf)outside=fp::real(b.position.x)<c(-32.0)||fp::real(b.position.y)<c(-32.0)||fp::real(b.position.x)>c(416.0)||fp::real(b.position.y)>c(480.0);
  else if(behavior == ProjectileBehavior::ProjectionUpLeft)outside=fp::real(b.position.x)<c(-32.0)||fp::real(b.position.y)<c(-32.0);
  else if(behavior == ProjectileBehavior::ProjectionDownLeft)outside=fp::real(b.position.x)<c(-32.0)||fp::real(b.position.y)>c(480.0);
  else if(behavior == ProjectileBehavior::ProjectionUpRight)outside=fp::real(b.position.x)>c(416.0)||fp::real(b.position.y)<c(-32.0);
  else outside=fp::real(b.position.x)>c(416.0)||fp::real(b.position.y)>c(480.0);
  if(outside)b.state = 0;return;
 }
 THKKD_THROW((std::out_of_range("EX middle projectile outside128..139")));
}
}
