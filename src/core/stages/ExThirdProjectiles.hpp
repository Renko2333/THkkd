// 原普通弹113..116；116保留原生成敌135和同帧普通发射顺序。
#pragma once
#include "core/entities/BossStageContext.hpp"
#include "core/entities/ProjectilePool.hpp"
#include "simulation/player/PlayerState.hpp"
#include "core/shared/ThrowGuard.hpp"
#include "core/stages/ExThirdArithmetic.hpp"
#include "core/stages/ExThirdEmitter.hpp"
#include "core/stages/StagePatternContext.hpp"
namespace kaikeidou {
inline void update_ex_third_projectile(ProjectilePools& pool,std::uint32_t index,std::uint32_t behavior,EnemyPool& enemies,BossStageContext& context,const PlayerState& player,PatternParameters& p,const StagePatternContext& extra,Random& random,RandomPrecision precision,GameMath& math){
 using namespace ex_third_detail;const Arithmetic m{static_cast<unsigned>(precision)};auto& b=pool.bullets[index];const auto c=[](std::uint32_t a){return crt_sse2::real(constant(a));};
 const auto outside=[&](){return crt_sse2::real(b.position.x)<c(0x6d19f0)||crt_sse2::real(b.position.x)>c(0x6d19e8)||crt_sse2::real(b.position.y)>c(0x6d19f8)||crt_sse2::real(b.position.y)<c(0x6d19f0);};
 if(behavior==113){if(signed_word(b.age)<=60){b.position.x = m.store(m.add(m.q(b.position.x),m.q(b.values[0])));b.position.y = m.store(m.add(m.q(b.position.y),m.q(b.values[1])));b.values[0] = m.store(m.mul(m.q(b.values[0]),m.c(0x6d1a20)));b.values[1] = m.store(m.mul(m.q(b.values[1]),m.c(0x6d1a20)));}else{b.position.y = m.store(m.add(m.q(b.position.y),m.c(0x6d1b18)));if(crt_sse2::real(b.position.y)>c(0x6d1a48))b.state = 0;}return;}
 if(behavior==114){if(signed_word(b.age)>=120){b.position.x = m.store(m.add(m.q(b.position.x),m.q(b.values[0])));b.position.y = m.store(m.add(m.q(b.position.y),m.q(b.values[1])));if(outside())b.state = 0;}return;}
 if(behavior==115){b.position.x = m.store(m.add(m.mul(m.sub(m.q(0x3ff0000000000000ull),m.q(b.values[0])),m.q(b.velocity.x)),m.q(b.position.x)));b.position.y = m.store(m.add(m.mul(m.sub(m.q(0x3ff0000000000000ull),m.q(b.values[0])),m.q(b.velocity.y)),m.q(b.position.y)));b.values[0] = m.store(m.mul(m.q(b.values[0]),m.c(0x6d1a20)));if(b.age==50){const auto dx=m.store(m.sub(m.q(player.position.x),m.q(stageEnemy(enemies,context,p.integers[0]).position.x)));const auto dy=m.store(m.sub(m.q(player.position.y),m.q(stageEnemy(enemies,context,p.integers[0]).position.y)));const auto angle=m.store(math.atan2(dy,dx));auto v=math.cosine(angle);b.velocity.x = m.store(m.mul(v,m.c(0x6d1910)));v=math.sine(angle);b.velocity.y = m.store(m.mul(v,m.c(0x6d1910)));b.angle = angle;b.values[0] = 0x3ff0000000000000ull;b.color = {255,0,0};}if(outside())b.state = 0;return;}
 if(behavior!=116)THKKD_THROW((std::out_of_range("EX third projectile outside113..116")));
 if(!stageEnemy(enemies,context,p.integers[0]).active){remove_projectile(pool,index,100);return;}
 if(signed_word(b.age)<=59){auto v=math.cosine(b.values[4]);b.position.x = m.store(m.add(m.mul(m.sub(m.c(0x6d1ab0),m.q(b.values[2])),v),m.c(0x6d1a60)));v=math.sine(b.values[4]);b.position.y = m.store(m.add(m.mul(m.sub(m.c(0x6d1ab0),m.q(b.values[2])),v),m.q(b.values[3])));b.values[2] = m.store(m.mul(m.q(b.values[2]),m.c(0x6d1980)));return;}
 auto v=math.cosine(b.values[4]);b.position.x = m.store(m.add(m.mul(v,m.c(0x6d1ab0)),m.c(0x6d1a60)));v=math.sine(b.values[4]);b.position.y = m.store(m.add(m.mul(v,m.c(0x6d1ab0)),m.q(b.values[3])));b.values[4] = m.store(m.add(m.q(b.values[4]),m.q(b.values[5])));b.values[5] = m.store(m.sub(m.q(b.values[5]),m.q(b.values[6])));b.values[6] = m.store(m.mul(m.q(b.values[6]),m.c(0x6d18f0)));
 if(signed_word(b.age)>=180&&remainder(b.age,20)==0){const auto dx=m.store(m.sub(m.q(player.position.x),m.q(b.position.x))),dy=m.store(m.sub(m.q(player.position.y),m.q(b.position.y)));const auto angle=m.store(math.atan2(dy,dx));const auto slot=allocate_enemy(enemies);if(slot!=-1){auto& e=enemies.enemies[slot];e.kind = b.counters[0];e.maxHp = extra.boss_hp_multiplier*100u;e.hp = e.maxHp;e.drops = 1;e.behavior = 135;e.position.x = b.position.x;e.position.y = b.position.y;v=math.cosine(angle);e.parameters.values[0] = m.store(m.mul(v,m.c(0x6d1c90)));v=math.sine(angle);e.parameters.values[1] = m.store(m.mul(v,m.c(0x6d1c90)));e.parameters.values[2] = 0x3ff0000000000000ull;}
  const auto y=b.position.y,x=b.position.x;const auto blue=b.counters[3],green=b.counters[2],red=b.counters[1];ex_third_emit(pool,{{12,0,{{red,green,blue}},0,255,1,41},x,y,2,constant(0x6d1860),constant(0x6d1ce0),0,1,0},player,p,random,precision,math);
 }
}
}
