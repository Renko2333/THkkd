// 原6772F0..677863，入口缓存Boss槽，服务后按原地址重新读取阶段字段。
#pragma once
#include "simulation/math/FloatBits.hpp"
#include "simulation/stages/StageState.hpp"
#include "simulation/boss/BossState.hpp"
#include "simulation/enemy/EnemyPool.hpp"
#include "simulation/BattleActions.hpp"
#include "simulation/Color.hpp"
#include "simulation/stages/Selection.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/math/PreciseMath.hpp"
#include "simulation/effects/EffectPool.hpp"
namespace kaikeidou {
inline void stage4_midboss_segment(StageState& stage,EnemyPool& enemies,ProjectilePools& pool,EffectPool& effects,BossAttack& phase,BossActor& allocation,
 const std::uint32_t& character,BattleActions& actions,unsigned precision){
 const PreciseMath m{precision};auto boss=phase.enemyIndex;
 const auto enemy=[&]()->Enemy&{return enemies.slot(boss);};
 const auto put=[&](std::uint64_t& o,binary_float::Number value){o = m.store(value);};
 const auto change=[&](std::uint64_t& o,double c,bool subtract){const auto a=m.load(o);put(o,subtract?m.sub(a,m.constant(c)):m.add(a,m.constant(c)));};
 const auto effect=[&](const std::uint32_t* color){const auto y=enemy().position.y,x=enemy().position.x;const auto packed=packedColor(color[0],color[1],color[2]);allocate_effect(effects,pool.sounds,{12,packed,x,y});};
 switch(stage.phase<Stage4Midboss>()){
 case Stage4Midboss::Entrance:
  if(stage.frame==1){
   stage.integers[0]=selectPilot<std::uint32_t>(character,{{255,64,64}});stage.integers[1]=selectPilot<std::uint32_t>(character,{{64,64,255}});stage.integers[2]=selectPilot<std::uint32_t>(character,{{64,255,64}});
   stage.integers[10]=selectPilot<std::uint32_t>(character,{{64,64,255}});stage.integers[11]=selectPilot<std::uint32_t>(character,{{64,255,64}});stage.integers[12]=selectPilot<std::uint32_t>(character,{{255,64,64}});
   stage.integers[20]=selectPilot<std::uint32_t>(character,{{64,255,64}});stage.integers[21]=selectPilot<std::uint32_t>(character,{{255,64,64}});stage.integers[22]=selectPilot<std::uint32_t>(character,{{64,64,255}});
   boss=static_cast<std::uint32_t>(actions.spawnBoss(4));enemy().behavior = 17;enemy().position.x = fp::bits(192.0);enemy().position.y = fp::bits(488.0);enemy().parameters.values[0] = fp::bits(192.0);enemy().parameters.values[1] = fp::bits(80.0);enemy().parameters.values[2] = fp::bits(100.0);enemy().parameters.values[3] = fp::bits(100.0);allocation.opacity=0;
  }else if(stage.frame==190)actions.beginBossEffect();else if(stage.frame==230){stage.enter(Stage4Midboss::Nonspell);}
  if(signedWord(stage.frame)>=2){change(enemy().parameters.values[2],0.4,true);change(enemy().parameters.values[3],0.4,true);++allocation.opacity;}break;
 case Stage4Midboss::Nonspell:
  if(stage.frame==1)effect(stage.integers.data()+10);
  else if(stage.frame==21){effect(stage.integers.data()+20);enemy().animation = 3;enemy().animationTicks = 0;enemy().animationFrame = 0;}
  else if(stage.frame==61){actions.beginAttack(40,12000);enemy().behavior = 68;enemy().parameters.values[0] = 0;enemy().parameters.values[1] = 0;enemy().parameters.counters[0] = selectRank<std::uint32_t>(stage.difficulty,{{59,69,74,79,0,0}});enemy().parameters.counters[1] = selectRank<std::uint32_t>(stage.difficulty,{{5,5,4,3,0,0}});enemy().parameters.counters[2] = selectRank<std::uint32_t>(stage.difficulty,{{3,2,2,2,0,0}});stage.integers[3]=0;}
  if(signedWord(allocation.opacity)<=254)++allocation.opacity;break;
 case Stage4Midboss::Retreat:
  if(stage.frame==1){enemy().behavior = 17;enemy().parameters.values[0] = fp::bits(192.0);enemy().parameters.values[1] = 0;enemy().parameters.values[2] = fp::bits(100.0);enemy().parameters.values[3] = fp::bits(100.0);allocation.opacity=255;}
  else if(stage.frame==160)actions.retireBoss(2);else if(stage.frame==220){stage.advancePart();}
  if(signedWord(stage.frame)>=2){change(enemy().parameters.values[1],6.5,false);change(enemy().parameters.values[2],0.4,true);change(enemy().parameters.values[3],0.4,true);--allocation.opacity;}break;
 default:break;
 }
}
}
