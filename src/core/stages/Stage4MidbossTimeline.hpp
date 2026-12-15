// 原6772F0..677863，入口缓存Boss槽，服务后按原地址重新读取阶段字段。
#pragma once
#include "core/math/CrtSse2Trig.hpp"
#include "core/stages/Stage4MidbossArithmetic.hpp"
#include "core/stages/Stage1Timeline.hpp"
#include "core/stages/StageBossServices.hpp"
#include "core/entities/BossPhaseContext.hpp"
#include "core/entities/BossAllocationContext.hpp"
#include "core/stages/StagePatternContext.hpp"
#include "core/stages/Stage4PatternContext.hpp"
#include "core/shared/EffectPool.hpp"
namespace kaikeidou {
inline void stage4_midboss_segment(StageState& stage,EnemyPool& enemies,ProjectilePools& pool,EffectPool& effects,BossPhaseContext& phase,BossStageContext& context,BossAllocationContext& allocation,
 StagePatternContext& extra,Stage4PatternContext& fourth,const std::uint32_t& character,StageBossServices& services,unsigned precision){
 using namespace stage4_midboss_detail;const Arithmetic m{{precision}};auto boss=phase.boss_index;
 const auto enemy=[&]()->Enemy&{return boss==0xffffffffu?context.enemy_prefix:enemies.enemies.at(boss);};
 const auto put=[&](std::uint64_t& o,binary_float::Number value){o = m.store(value);};
 const auto change=[&](std::uint64_t& o,double c,bool subtract){const auto a=m.q(o);put(o,subtract?m.sub(a,m.c(c)):m.add(a,m.c(c)));};
 const auto effect=[&](const std::uint32_t* color){const auto y=enemy().position.y,x=enemy().position.x;const auto packed=services.color(color[0],color[1],color[2]);allocate_effect(effects,pool.sound_triggers,{12,packed,x,y});};
 switch(stage.subphase){
 case 0:
  if(stage.frame==1){
   stage.integers[0]=stage4_midboss_pick_character(character,{{255,64,64}});stage.integers[1]=stage4_midboss_pick_character(character,{{64,64,255}});stage.integers[2]=stage4_midboss_pick_character(character,{{64,255,64}});
   extra.integers_6_to_19[4]=stage4_midboss_pick_character(character,{{64,64,255}});extra.integers_6_to_19[5]=stage4_midboss_pick_character(character,{{64,255,64}});extra.integers_6_to_19[6]=stage4_midboss_pick_character(character,{{255,64,64}});
   fourth.integers_20_to_39[0]=stage4_midboss_pick_character(character,{{64,255,64}});fourth.integers_20_to_39[1]=stage4_midboss_pick_character(character,{{255,64,64}});fourth.integers_20_to_39[2]=stage4_midboss_pick_character(character,{{64,64,255}});
   boss=static_cast<std::uint32_t>(services.allocate_boss(4));enemy().behavior = 17;enemy().position.x = crt_sse2::bits(192.0);enemy().position.y = crt_sse2::bits(488.0);enemy().parameters.values[0] = crt_sse2::bits(192.0);enemy().parameters.values[1] = crt_sse2::bits(80.0);enemy().parameters.values[2] = crt_sse2::bits(100.0);enemy().parameters.values[3] = crt_sse2::bits(100.0);allocation.opacity=0;
  }else if(stage.frame==190)services.begin_boss_effect();else if(stage.frame==230){stage.subphase=1;stage.frame=0;}
  if(signed_word(stage.frame)>=2){change(enemy().parameters.values[2],0.4,true);change(enemy().parameters.values[3],0.4,true);++allocation.opacity;}break;
 case 1:
  if(stage.frame==1)effect(extra.integers_6_to_19.data()+4);
  else if(stage.frame==21){effect(fourth.integers_20_to_39.data());enemy().animation = 3;enemy().animationTicks = 0;enemy().animationFrame = 0;}
  else if(stage.frame==61){services.configure_phase(0,40,12000,0xfffffff6u);enemy().behavior = 68;enemy().parameters.values[0] = 0;enemy().parameters.values[1] = 0;enemy().parameters.counters[0] = stage4_midboss_pick_integer(stage.difficulty,{{59,69,74,79,0,0}});enemy().parameters.counters[1] = stage4_midboss_pick_integer(stage.difficulty,{{5,5,4,3,0,0}});enemy().parameters.counters[2] = stage4_midboss_pick_integer(stage.difficulty,{{3,2,2,2,0,0}});stage.integers[3]=0;}
  if(signed_word(allocation.opacity)<=254)++allocation.opacity;break;
 case 2:
  if(stage.frame==1){enemy().behavior = 17;enemy().parameters.values[0] = crt_sse2::bits(192.0);enemy().parameters.values[1] = 0;enemy().parameters.values[2] = crt_sse2::bits(100.0);enemy().parameters.values[3] = crt_sse2::bits(100.0);allocation.opacity=255;}
  else if(stage.frame==160)services.retire_boss(2);else if(stage.frame==220){++stage.part;stage.subphase=0;stage.frame=0;}
  if(signed_word(stage.frame)>=2){change(enemy().parameters.values[1],6.5,false);change(enemy().parameters.values[2],0.4,true);change(enemy().parameters.values[3],0.4,true);--allocation.opacity;}break;
 default:break;
 }
}
}
