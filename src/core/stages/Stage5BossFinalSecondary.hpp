// 原副弹80/82/83/84；word4为行为、word8由外部调度递增。
#pragma once
#include "simulation/math/PreciseMath.hpp"
#include "core/math/CrtSse2Trig.hpp"
#include "core/entities/BossStageContext.hpp"
#include "core/entities/ProjectilePool.hpp"
#include "simulation/player/PlayerState.hpp"
#include "core/shared/ThrowGuard.hpp"
#include "core/stages/Stage5BossFinalArithmetic.hpp"
#include "core/stages/Stage5BossFinalEmitter.hpp"
#include "core/entities/BossPhaseContext.hpp"
namespace kaikeidou {
inline void update_stage5_boss_final_secondary(ProjectilePools& pool,std::uint32_t index,std::uint32_t behavior,EnemyPool& enemies,
 const BossPhaseContext& phase,BossStageContext& context,const PlayerState& player,StageState& p,Random& random,RandomPrecision precision,GameMath& math,bool sse_conversion=true){
 using namespace stage5_boss_final_detail;const PreciseMath m{static_cast<unsigned>(precision)};auto& b = pool.secondary[index];

 const auto approach=[&](std::uint64_t target,double divisor){b.radius=easeToward(b.radius,target,crt_sse2::bits(divisor),m.precision);};
 const auto retire=[&](){approach(0,20.0);if(crt_sse2::real(b.radius)<=1.)b.active = 0;};
 if(behavior==80||behavior==82){if(b.phase==0)approach(b.targetRadius,20.0);else if(b.phase==1){if(behavior==82){b.position.x = stageEnemy(enemies,context,phase.boss_index).position.x;b.position.y = m.store(m.add(m.load(stageEnemy(enemies,context,phase.boss_index).position.y),m.constant(208.0)));}}else if(b.phase==0xffffffffu)retire();return;}
 if(behavior==83){
  if(b.phase==0)approach(b.targetRadius,20.0);
  else if(b.phase==1)b.position.y = easeToward(b.position.y, b.values[0], crt_sse2::bits(80.0), m.precision);
  else if(b.phase==2){b.position.y = easeToward(b.position.y, b.values[0], crt_sse2::bits(80.0), m.precision);b.radius = m.store(m.mul(m.load(b.radius),m.constant(0.9)));if(crt_sse2::real(b.radius)<=.8){
   const auto count=stage5_boss_final_pick_integer(p.difficulty,{{2,3,3,4,0,0}});auto speed=crt_sse2::bits(0.6);
   for(std::uint32_t i=0;signed_word(i)<=signed_word(count);++i){const auto difficulty=p.difficulty;const auto spacing=crt_sse2::bits(difficulty==0?0.6981317007977333:difficulty==1?0.5711986642890546:difficulty==2?0.41887902047864:0.33069396353576846);const auto bullets=difficulty==0?9u:difficulty==1?11u:difficulty==2?15u:19u;
    const auto y=b.position.y,x=b.position.x;const auto blue=stage5_boss_final_color_integer(m.mul(m.load(b.color[2]),m.constant(255.0)),sse_conversion);const auto green=stage5_boss_final_color_integer(m.mul(m.load(b.color[1]),m.constant(255.0)),sse_conversion);const auto red=stage5_boss_final_color_integer(m.mul(m.load(b.color[0]),m.constant(255.0)),sse_conversion);
    stage5_boss_final_emit(pool,{{0,0,{{red,green,blue}},0,255,0,41},x,y,bullets,spacing,speed,0,0,0},player,p,random,precision,math);speed=m.store(m.add(m.load(speed),m.constant(0.25)));
   }
   b.position.y = crt_sse2::bits(698.0);b.phase = 1;b.values[0] = crt_sse2::bits(392.0);b.radius = b.targetRadius;
  }}else if(b.phase==0xffffffffu)retire();return;
 }
 if(behavior==84){
  if(b.phase==0){approach(b.targetRadius,20.0);if(crt_sse2::real(b.radius)>47.){b.phase = 1;stageEnemy(enemies,context,phase.boss_index).animation = 3;stageEnemy(enemies,context,phase.boss_index).animationTicks = 0;stageEnemy(enemies,context,phase.boss_index).animationFrame = 0;}}
  else if(b.phase==1){b.radius = m.store(m.mul(m.load(b.radius),m.constant(0.91)));if(crt_sse2::real(b.radius)<=.8){auto speed=crt_sse2::bits(0.6);for(unsigned i=0;i<3;++i){const auto y=b.position.y,x=b.position.x;stage5_boss_final_emit(pool,{{0,0,{{255,255,255}},0,255,0,41},x,y,21,crt_sse2::bits(0.29919930034188574),speed,0,0,0},player,p,random,precision,math);speed=m.store(m.add(m.load(speed),m.constant(0.25)));}b.active = 0;}}
  else if(b.phase==0xffffffffu)retire();return;
 }
 THKKD_THROW((std::out_of_range("Stage5 final secondary outside80/82/83/84")));
}
}
