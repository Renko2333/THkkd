// 原66EC10..66F635；六面首段出敌、参数推进和转段。
#pragma once
#include "simulation/math/FloatBits.hpp"
#include "simulation/stages/StageState.hpp"
#include "simulation/enemy/EnemyPool.hpp"
#include "simulation/BattleActions.hpp"
#include "simulation/stages/Selection.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/math/PreciseMath.hpp"
#include "simulation/projectile/ProjectilePool.hpp"
#include "simulation/projectile/ProjectilePattern.hpp"
namespace kaikeidou {
inline void stage6_first_segment(StageState& stage,EnemyPool& enemies,ProjectilePools& pool,
 Random& random,BattleActions& actions,RandomPrecision precision){
 const PreciseMath m{static_cast<unsigned>(precision)};const auto frame=[&](){return signedWord(stage.frame);};
 const auto spawn=[&]()->Enemy*{const auto index=allocate_enemy(enemies);return index==-1?nullptr:&enemies.enemies[static_cast<std::size_t>(index)];};
 const auto header=[](Enemy& e,std::uint32_t kind,std::uint32_t hp,std::uint32_t items,std::uint32_t behavior){e.kind = kind;e.maxHp = hp;e.hp = e.maxHp;e.drops = items;e.behavior = behavior;};
 if(stage.frame==1)actions.output.playMusic(11);
 else if(stage.frame==30){if(auto* e=spawn()){header(*e,1,stage.bossHpMultiplier*9000u,16,99);e->position.x = fp::bits(112.0);e->position.y = fp::bits(-20.0);e->parameters.values[1] = fp::bits(0.02);e->parameters.counters[0] = selectRank<std::uint32_t>(stage.difficulty,{{10,12,14,16,0,0}});stage.integers[0]=static_cast<std::uint32_t>(e-enemies.enemies.data());}}
 else if(frame()>=31&&frame()<=1999){if(enemies.slot(stage.integers[0]).active==0){stage.frame=2000;}}
 else if(stage.frame==2100){actions.output.startTitle();stage.reals[0]=fp::bits(20.0);stage.reals[1]=selectRank<std::uint64_t>(stage.difficulty,{{fp::bits(1.2),fp::bits(1.3),fp::bits(1.45),fp::bits(1.6),0,0}});stage.reals[2]=selectRank<std::uint64_t>(stage.difficulty,{{fp::bits(0.55),fp::bits(0.45),fp::bits(0.35),fp::bits(0.25),0,0}});stage.integers[0]=0;stage.integers[1]=50;stage.integers[2]=selectRank<std::uint32_t>(stage.difficulty,{{2,3,6,8,0,0}});stage.integers[3]=selectRank<std::uint32_t>(stage.difficulty,{{3,4,5,7,0,0}});stage.integers[4]=1;}
 else if(frame()>=2300&&frame()<=3500){if(signedRemainder(stage.frame,30)==0){if(auto* e=spawn()){header(*e,1,70,1,100);e->position.x = m.store(m.integer(stage.integers[4]*215u+192u));e->position.y = stage.reals[0];e->parameters.values[0] = m.store(m.mul(m.integer(stage.integers[4]),m.constant(-5.5)));}stage.reals[0]=m.store(m.add(m.load(stage.reals[0]),m.constant(20.0)));if(fp::real(stage.reals[0])>428.){stage.reals[0]=m.store(m.sub(m.load(stage.reals[0]),m.constant(408.0)));stage.reals[1]=m.store(m.add(m.load(stage.reals[1]),m.constant(1.0)));}stage.integers[4]=0u-stage.integers[4];}}
 else if((frame()>=3700&&frame()<=4000)||(frame()>=4300&&frame()<=4600)){const bool second=frame()>=4300;if(signedRemainder(stage.frame,4)==0)if(auto* e=spawn()){header(*e,1,1,2,101);e->position.x = m.store(m.div(random.real_number(fp::bits(38400.0),precision),m.constant(100.0)));e->position.y = fp::bits(-20.0);e->parameters.counters[0] = 0;e->parameters.counters[1] = second?1u:0u;e->parameters.values[0] = fp::bits(3.0);e->parameters.values[1] = m.store(m.sub(m.constant(0.1),m.mul(m.integer(stage.frame-(second?4300u:3700u)),m.constant(0.00028))));}}
 else if((frame()>=4900&&frame()<=5300)||(frame()>=5500&&frame()<=5900)){const bool second=frame()>=5500;
  if(!second&&stage.frame==4900)stage.reals[0]=selectRank<std::uint64_t>(stage.difficulty,{{fp::bits(2.5),fp::bits(2.8),fp::bits(3.1),fp::bits(3.4),0,0}});
  if(signedRemainder(stage.frame,2)==0)if(auto* e=spawn()){header(*e,second?0u:1u,30,1,second?103u:102u);const auto random_x=random.real_number(fp::bits(2000.0),precision);e->position.x = m.store(second?m.sub(m.constant(-20.0),m.div(random_x,m.constant(100.0))):m.add(m.div(random_x,m.constant(100.0)),m.constant(404.0)));e->position.y = m.store(m.add(m.div(random.real_number(fp::bits(18000.0),precision),m.constant(100.0)),m.constant(15.0)));e->parameters.counters[0] = selectRank<std::uint32_t>(stage.difficulty,{{22,20,18,16,0,0}});e->parameters.values[0] = m.store(m.add(m.div(random.real_number(fp::bits(500.0),precision),m.constant(100.0)),m.constant(5.0)));e->age = random.integer_bits(e->parameters.counters[0]-1u,precision,true);}
 }
 else if(stage.frame==6200)clear_projectiles(pool,100);
 else if(stage.frame==6250){++stage.part;stage.subphase=0;stage.frame=0;}
}
}
