// 原普通弹113..116；116保留原生成敌135和同帧普通发射顺序。
#pragma once
#include "simulation/math/PreciseMath.hpp"
#include "core/math/CrtSse2Trig.hpp"
#include "simulation/math/Angles.hpp"
#include "core/entities/BossStageContext.hpp"
#include "core/entities/ProjectilePool.hpp"
#include "simulation/player/PlayerState.hpp"
#include "core/shared/ThrowGuard.hpp"
#include "core/stages/ExThirdArithmetic.hpp"
#include "core/stages/ExThirdEmitter.hpp"
namespace kaikeidou {
inline void update_ex_third_projectile(ProjectilePools& pool,std::uint32_t index,std::uint32_t behavior,EnemyPool& enemies,BossStageContext& context,const PlayerState& player,StageState& p,Random& random,RandomPrecision precision,GameMath& math){
 using namespace ex_third_detail;const PreciseMath m{static_cast<unsigned>(precision)};auto& b=pool.bullets[index];const auto c=[](double a){return a;};
 const auto outside=[&](){return crt_sse2::real(b.position.x)<c(-20.0)||crt_sse2::real(b.position.x)>c(404.0)||crt_sse2::real(b.position.y)>c(468.0)||crt_sse2::real(b.position.y)<c(-20.0);};
 if(behavior==113){if(signed_word(b.age)<=60){b.position.x = m.store(m.add(m.load(b.position.x),m.load(b.values[0])));b.position.y = m.store(m.add(m.load(b.position.y),m.load(b.values[1])));b.values[0] = m.store(m.mul(m.load(b.values[0]),m.constant(0.95)));b.values[1] = m.store(m.mul(m.load(b.values[1]),m.constant(0.95)));}else{b.position.y = m.store(m.add(m.load(b.position.y),m.constant(2.5)));if(crt_sse2::real(b.position.y)>c(456.0))b.state = 0;}return;}
 if(behavior==114){if(signed_word(b.age)>=120){b.position.x = m.store(m.add(m.load(b.position.x),m.load(b.values[0])));b.position.y = m.store(m.add(m.load(b.position.y),m.load(b.values[1])));if(outside())b.state = 0;}return;}
 if(behavior==115){b.position.x = m.store(m.add(m.mul(m.sub(m.load(0x3ff0000000000000ull),m.load(b.values[0])),m.load(b.velocity.x)),m.load(b.position.x)));b.position.y = m.store(m.add(m.mul(m.sub(m.load(0x3ff0000000000000ull),m.load(b.values[0])),m.load(b.velocity.y)),m.load(b.position.y)));b.values[0] = m.store(m.mul(m.load(b.values[0]),m.constant(0.95)));if(b.age==50){const auto dx=m.store(m.sub(m.load(player.position.x),m.load(stageEnemy(enemies,context,p.integers[0]).position.x)));const auto dy=m.store(m.sub(m.load(player.position.y),m.load(stageEnemy(enemies,context,p.integers[0]).position.y)));const auto angle=m.store(math.atan2(dy,dx));auto v=math.cosine(angle);b.velocity.x = m.store(m.mul(v,m.constant(5.0)));v=math.sine(angle);b.velocity.y = m.store(m.mul(v,m.constant(5.0)));b.angle = angle;b.values[0] = 0x3ff0000000000000ull;b.color = {255,0,0};}if(outside())b.state = 0;return;}
 if(behavior!=116)THKKD_THROW((std::out_of_range("EX third projectile outside113..116")));
 if(!stageEnemy(enemies,context,p.integers[0]).active){remove_projectile(pool,index,100);return;}
 if(signed_word(b.age)<=59){auto v=math.cosine(b.values[4]);b.position.x = m.store(m.add(m.mul(m.sub(m.constant(200.0),m.load(b.values[2])),v),m.constant(192.0)));v=math.sine(b.values[4]);b.position.y = m.store(m.add(m.mul(m.sub(m.constant(200.0),m.load(b.values[2])),v),m.load(b.values[3])));b.values[2] = m.store(m.mul(m.load(b.values[2]),m.constant(0.93)));return;}
 auto v=math.cosine(b.values[4]);b.position.x = m.store(m.add(m.mul(v,m.constant(200.0)),m.constant(192.0)));v=math.sine(b.values[4]);b.position.y = m.store(m.add(m.mul(v,m.constant(200.0)),m.load(b.values[3])));b.values[4] = m.store(m.add(m.load(b.values[4]),m.load(b.values[5])));b.values[5] = m.store(m.sub(m.load(b.values[5]),m.load(b.values[6])));b.values[6] = m.store(m.mul(m.load(b.values[6]),m.constant(0.9)));
 if(signed_word(b.age)>=180&&remainder(b.age,20)==0){const auto dx=m.store(m.sub(m.load(player.position.x),m.load(b.position.x))),dy=m.store(m.sub(m.load(player.position.y),m.load(b.position.y)));const auto angle=m.store(math.atan2(dy,dx));const auto slot=allocate_enemy(enemies);if(slot!=-1){auto& e=enemies.enemies[slot];e.kind = b.counters[0];e.maxHp = p.bossHpMultiplier*100u;e.hp = e.maxHp;e.drops = 1;e.behavior = 135;e.position.x = b.position.x;e.position.y = b.position.y;v=math.cosine(angle);e.parameters.values[0] = m.store(m.mul(v,m.constant(3.5)));v=math.sine(angle);e.parameters.values[1] = m.store(m.mul(v,m.constant(3.5)));e.parameters.values[2] = 0x3ff0000000000000ull;}
  const auto y=b.position.y,x=b.position.x;const auto blue=b.counters[3],green=b.counters[2],red=b.counters[1];ex_third_emit(pool,{{12,0,{{red,green,blue}},0,255,1,41},x,y,2,crt_sse2::bits(angle::pi),crt_sse2::bits(2.8),0,1,0},player,p,random,precision,math);
 }
}
}
