// 原副弹80/82/83/84；word4为行为、word8由外部调度递增。
#pragma once
#include "core/entities/BossStageContext.hpp"
#include "core/entities/ProjectilePool.hpp"
#include "simulation/player/PlayerState.hpp"
#include "core/shared/ThrowGuard.hpp"
#include "core/stages/Stage5BossFinalArithmetic.hpp"
#include "core/stages/Stage5BossFinalEmitter.hpp"
#include "core/entities/BossPhaseContext.hpp"
namespace kaikeidou {
inline void update_stage5_boss_final_secondary(ProjectilePools& pool,std::uint32_t index,std::uint32_t behavior,EnemyPool& enemies,
 const BossPhaseContext& phase,BossStageContext& context,const PlayerState& player,PatternParameters& p,Random& random,RandomPrecision precision,GameMath& math,bool sse_conversion=true){
 using namespace stage5_boss_final_detail;const Arithmetic m{static_cast<unsigned>(precision)};auto& b = pool.secondary[index];

 const auto approach=[&](std::uint64_t target,std::uint32_t divisor){b.radius=ease_option_value(b.radius,target,constant(divisor),m.precision);};
 const auto retire=[&](){approach(0,0x6d1a40);if(crt_sse2::real(b.radius)<=1.)b.active = 0;};
 if(behavior==80||behavior==82){if(b.phase==0)approach(b.targetRadius,0x6d1a40);else if(b.phase==1){if(behavior==82){b.position.x = stageEnemy(enemies,context,phase.boss_index).position.x;b.position.y = m.store(m.add(m.q(stageEnemy(enemies,context,phase.boss_index).position.y),m.c(0x6d1be0)));}}else if(b.phase==0xffffffffu)retire();return;}
 if(behavior==83){
  if(b.phase==0)approach(b.targetRadius,0x6d1a40);
  else if(b.phase==1)b.position.y = ease_option_value(b.position.y, b.values[0], constant(0x6d1a90), m.precision);
  else if(b.phase==2){b.position.y = ease_option_value(b.position.y, b.values[0], constant(0x6d1a90), m.precision);b.radius = m.store(m.mul(m.q(b.radius),m.c(0x6d18f0)));if(crt_sse2::real(b.radius)<=.8){
   const auto count=stage5_boss_final_pick_integer(p.difficulty,{{2,3,3,4,0,0}});auto speed=constant(0x6d18b0);
   for(std::uint32_t i=0;signed_word(i)<=signed_word(count);++i){const auto difficulty=p.difficulty;const auto spacing=constant(difficulty==0?0x6d2290:difficulty==1?0x6d27b0:difficulty==2?0x6d2978:0x6d2d60);const auto bullets=difficulty==0?9u:difficulty==1?11u:difficulty==2?15u:19u;
    const auto y=b.position.y,x=b.position.x;const auto blue=stage5_boss_final_color_integer(m.mul(m.q(b.color[2]),m.c(0x6a7eb8)),sse_conversion);const auto green=stage5_boss_final_color_integer(m.mul(m.q(b.color[1]),m.c(0x6a7eb8)),sse_conversion);const auto red=stage5_boss_final_color_integer(m.mul(m.q(b.color[0]),m.c(0x6a7eb8)),sse_conversion);
    stage5_boss_final_emit(pool,{{0,0,{{red,green,blue}},0,255,0,41},x,y,bullets,spacing,speed,0,0,0},player,p,random,precision,math);speed=m.store(m.add(m.q(speed),m.c(0x6d1fb8)));
   }
   b.position.y = constant(0x6d31c0);b.phase = 1;b.values[0] = constant(0x6d1a28);b.radius = b.targetRadius;
  }}else if(b.phase==0xffffffffu)retire();return;
 }
 if(behavior==84){
  if(b.phase==0){approach(b.targetRadius,0x6d1a40);if(crt_sse2::real(b.radius)>47.){b.phase = 1;stageEnemy(enemies,context,phase.boss_index).animation = 3;stageEnemy(enemies,context,phase.boss_index).animationTicks = 0;stageEnemy(enemies,context,phase.boss_index).animationFrame = 0;}}
  else if(b.phase==1){b.radius = m.store(m.mul(m.q(b.radius),m.c(0x6d1970)));if(crt_sse2::real(b.radius)<=.8){auto speed=constant(0x6d18b0);for(unsigned i=0;i<3;++i){const auto y=b.position.y,x=b.position.x;stage5_boss_final_emit(pool,{{0,0,{{255,255,255}},0,255,0,41},x,y,21,constant(0x6d31b0),speed,0,0,0},player,p,random,precision,math);speed=m.store(m.add(m.q(speed),m.c(0x6d1fb8)));}b.active = 0;}}
  else if(b.phase==0xffffffffu)retire();return;
 }
 THKKD_THROW((std::out_of_range("Stage5 final secondary outside80/82/83/84")));
}
}
