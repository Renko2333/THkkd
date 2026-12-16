// 原普通弹113..116；116保留原生成敌135和同帧普通发射顺序。
#pragma once
#include "simulation/math/FloatBits.hpp"
#include "simulation/enemy/EnemyPool.hpp"
#include "simulation/math/Trigonometry.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/math/PreciseMath.hpp"
#include "simulation/math/Angles.hpp"
#include "simulation/projectile/ProjectilePool.hpp"
#include "simulation/player/PlayerState.hpp"
#include "simulation/ThrowGuard.hpp"
#include "simulation/projectile/ProjectileEmitter.hpp"
namespace kaikeidou {
inline void update_ex_third_projectile(ProjectilePools& pool,std::uint32_t index,ProjectileBehavior behavior,EnemyPool& enemies,const PlayerState& player,StageState& p,Random& random,RandomPrecision precision){
 const PreciseMath m{static_cast<unsigned>(precision)};auto& b=pool.bullets[index];const auto c=[](double a){return a;};
 const auto outside=[&](){return fp::real(b.position.x)<c(-20.0)||fp::real(b.position.x)>c(404.0)||fp::real(b.position.y)>c(468.0)||fp::real(b.position.y)<c(-20.0);};
 if(behavior == ProjectileBehavior::ExtraStream){if(signedWord(b.age)<=60){b.position.x = m.store(m.add(m.load(b.position.x),m.load(b.values[0])));b.position.y = m.store(m.add(m.load(b.position.y),m.load(b.values[1])));b.values[0] = m.store(m.mul(m.load(b.values[0]),m.constant(0.95)));b.values[1] = m.store(m.mul(m.load(b.values[1]),m.constant(0.95)));}else{b.position.y = m.store(m.add(m.load(b.position.y),m.constant(2.5)));if(fp::real(b.position.y)>c(456.0))b.state = 0;}return;}
 if(behavior == ProjectileBehavior::ExtraArc){if(signedWord(b.age)>=120){b.position.x = m.store(m.add(m.load(b.position.x),m.load(b.values[0])));b.position.y = m.store(m.add(m.load(b.position.y),m.load(b.values[1])));if(outside())b.state = 0;}return;}
 if(behavior == ProjectileBehavior::ExtraSpiral){b.position.x = m.store(m.add(m.mul(m.sub(m.constant(1.0),m.load(b.values[0])),m.load(b.velocity.x)),m.load(b.position.x)));b.position.y = m.store(m.add(m.mul(m.sub(m.constant(1.0),m.load(b.values[0])),m.load(b.velocity.y)),m.load(b.position.y)));b.values[0] = m.store(m.mul(m.load(b.values[0]),m.constant(0.95)));if(b.age==50){const auto dx=m.store(m.sub(m.load(player.position.x),m.load(enemies.slot(p.integers[0]).position.x)));const auto dy=m.store(m.sub(m.load(player.position.y),m.load(enemies.slot(p.integers[0]).position.y)));const auto angle=m.store(trig::atan2(dy,dx));auto v=trig::cosine(angle);b.velocity.x = m.store(m.mul(v,m.constant(5.0)));v=trig::sine(angle);b.velocity.y = m.store(m.mul(v,m.constant(5.0)));b.angle = angle;b.values[0] = fp::bits(1.0);b.color = {255,0,0};}if(outside())b.state = 0;return;}
 if(behavior != ProjectileBehavior::ExtraSpawner)THKKD_THROW((std::out_of_range("EX third projectile outside113..116")));
 if(!enemies.slot(p.integers[0]).active){pool.bullets[index].clear(BulletClear::All);return;}
 if(signedWord(b.age)<=59){auto v=trig::cosine(b.values[4]);b.position.x = m.store(m.add(m.mul(m.sub(m.constant(200.0),m.load(b.values[2])),v),m.constant(192.0)));v=trig::sine(b.values[4]);b.position.y = m.store(m.add(m.mul(m.sub(m.constant(200.0),m.load(b.values[2])),v),m.load(b.values[3])));b.values[2] = m.store(m.mul(m.load(b.values[2]),m.constant(0.93)));return;}
 auto v=trig::cosine(b.values[4]);b.position.x = m.store(m.add(m.mul(v,m.constant(200.0)),m.constant(192.0)));v=trig::sine(b.values[4]);b.position.y = m.store(m.add(m.mul(v,m.constant(200.0)),m.load(b.values[3])));b.values[4] = m.store(m.add(m.load(b.values[4]),m.load(b.values[5])));b.values[5] = m.store(m.sub(m.load(b.values[5]),m.load(b.values[6])));b.values[6] = m.store(m.mul(m.load(b.values[6]),m.constant(0.9)));
 if(signedWord(b.age)>=180&&signedRemainder(b.age,20)==0){const auto dx=m.store(m.sub(m.load(player.position.x),m.load(b.position.x))),dy=m.store(m.sub(m.load(player.position.y),m.load(b.position.y)));const auto angle=m.store(trig::atan2(dy,dx));const auto slot=allocate_enemy(enemies);if(slot!=-1){auto& e=enemies.enemies[slot];e.kind = b.counters[0];e.maxHp = p.bossHpMultiplier*100u;e.hp = e.maxHp;e.drops = 1;e.behavior = EnemyBehavior::ExtraTrajectory;e.position.x = b.position.x;e.position.y = b.position.y;v=trig::cosine(angle);e.parameters.values[0] = m.store(m.mul(v,m.constant(3.5)));v=trig::sine(angle);e.parameters.values[1] = m.store(m.mul(v,m.constant(3.5)));e.parameters.values[2] = fp::bits(1.0);}
  const auto y=b.position.y,x=b.position.x;const auto blue=b.counters[3],green=b.counters[2],red=b.counters[1];emit_projectiles(pool,{{12,0,{{red,green,blue}},0,255,1,41},x,y,2,fp::bits(angle::pi),fp::bits(2.8),0,1,LaunchPattern::Straight},player,p,random,precision);
 }
}
}
