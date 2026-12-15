// 原敌85/86，背景坐标使用StageResourceContext的槽5/6，52次固定分配逐次重读原字段。
#pragma once
#include "simulation/player/PlayerState.hpp"
#include "core/shared/ThrowGuard.hpp"
#include "core/stages/Stage5MidbossDependenciesArithmetic.hpp"
#include "core/entities/EnemyPool.hpp"
#include "core/shared/EffectPool.hpp"
#include "core/stages/StageResourceContext.hpp"
#include "core/entities/BossStageContext.hpp"
#include "core/entities/ProjectileEmitter.hpp"
namespace kaikeidou {
inline void update_stage5_midboss_enemy(std::uint32_t behavior,Enemy& e,ProjectilePools& pool,EffectPool& effects,const PlayerState& player,
 PatternParameters& p,const StageResourceContext& background,Random& random,RandomPrecision precision,GameMath& math,BossStageServices& services){
 using namespace stage5_midboss_dependencies_detail;const Arithmetic m{{static_cast<unsigned>(precision)}};const auto q=[&](std::uint64_t o){return m.q(o);};const auto put=[&](std::uint64_t& o,binary_float::Number v){o = m.store(v);};
 if(behavior==85){e.position.x = background.reals[5];e.position.y = background.reals[6];if(e.parameters.counters[0]!=1)return;
  if(!remainder(e.age,120))for(const auto& point:points){const auto index=allocate_projectile(pool,{1,1,point.color,0,255,1,41});if(index>=0){auto& b=pool.bullets[static_cast<std::size_t>(index)];b.position.x = e.position.x;b.position.y = e.position.y;b.behavior = 71;b.values[0] = point.x;b.values[1] = point.y;}}
  if(signed_word(p.difficulty)>=1){
   if(!remainder(e.age,e.parameters.counters[1]))emit_projectiles(pool,{{0,2,{{0,0,0}},0,255,1,41},e.position.x,e.position.y,5,constant(0x6d2618),constant(0x6d1a00),e.parameters.values[0],1,0},player.position.x,player.position.y,p,random,precision,math);
   if(!remainder(e.age,e.parameters.counters[2]))emit_projectiles(pool,{{0,2,{{200,200,200}},0,255,1,41},e.position.x,e.position.y,5,constant(0x6d2618),constant(0x6d1e40),e.parameters.values[1],1,0},player.position.x,player.position.y,p,random,precision,math);
  }
  put(e.parameters.values[0],m.sub(q(e.parameters.values[0]),m.c(0x6d1b48)));put(e.parameters.values[1],m.add(q(e.parameters.values[1]),m.c(0x6d2878)));return;
 }
 if(behavior!=86)THKKD_THROW((std::out_of_range("Stage5 midboss enemy outside85..86")));
 e.position.x = stage5_midboss_dependencies_approach(e.position.x,e.parameters.values[0],constant(0x6d1a40),m.precision);e.position.y = stage5_midboss_dependencies_approach(e.position.y,e.parameters.values[1],constant(0x6d1a40),m.precision);
 if(e.age==40){const auto y=player.position.y,x=player.position.x;const auto color=services.color(255,255,255);allocate_effect(effects,pool.sound_triggers,{13,color,x,y});e.animation = 3;e.animationTicks = 0;e.animationFrame = 0;return;}
 if(e.age==80){const auto angle=m.store(m.mul(random.real_number(constant(0x6d1c60),precision),m.c(0x6d1950)));
  for(std::uint32_t i=0;i<=8;++i){std::array<std::uint32_t,3> color{};color[i%3]=255;const auto direction=m.store(m.add(m.mul(m.i(i),m.c(0x6d2290)),m.q(angle)));const auto index=allocate_projectile(pool,{2,1,color,2,255,1,41});if(index<0)continue;auto& b=pool.bullets[static_cast<std::size_t>(index)];
   b.values[0] = player.position.x;b.values[1] = player.position.y;b.values[2] = direction;b.values[3] = constant(0x6d1af0);b.values[4] = e.parameters.values[2];b.values[5] = direction;b.counters[0] = i*100;b.counters[1] = color[0];b.counters[2] = color[1];b.counters[3] = color[2];
   const auto cosine=math.cosine(b.values[2]);b.position.x = m.store(m.add(m.mul(cosine,m.q(b.values[3])),m.q(b.values[0])));const auto sine=math.sine(b.values[2]);b.position.y = m.store(m.add(m.mul(sine,m.q(b.values[3])),m.q(b.values[1])));b.behavior = 72;b.clearProtected = 1;
  }return;
 }
 if(e.age==e.parameters.counters[0]){e.age = 0;e.parameters.values[0] = player.position.x;const auto height=random.real_number(constant(0x6d1a78),precision);put(e.parameters.values[1],m.add(m.mul(height,m.c(0x6d1960)),m.c(0x6d1a90)));put(e.parameters.values[2],m.mul(q(e.parameters.values[2]),m.c(0x6aca58)));}
}
}
