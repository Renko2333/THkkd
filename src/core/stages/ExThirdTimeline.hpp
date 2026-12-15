// 原66CD30..66DA90；EX后道中、两次追踪敌退场等待与转入关底。
#pragma once
#include "core/entities/BossStageContext.hpp"
#include "core/entities/ProjectilePool.hpp"
#include "core/stages/Stage1Timeline.hpp"
#include "core/stages/StagePatternContext.hpp"
#include "core/stages/ExThirdArithmetic.hpp"
#include "core/entities/ProjectilePattern.hpp"
#include "core/math/GameMath.hpp"
namespace kaikeidou {
inline std::uint32_t ex_third_convert(binary_float::Number n){return binary_float::truncate(binary_float::rounded(n,0,53));}
inline void ex_third_segment(StageState& stage,EnemyPool& enemies,ProjectilePools& pool,BossStageContext& context,const StagePatternContext& extra,Random& random,RandomPrecision precision,GameMath& math){
 using namespace ex_third_detail;const Arithmetic m{static_cast<unsigned>(precision)};const auto f=[&](){return signed_word(stage.frame);};
 const auto spawn=[&]()->Enemy*{const auto slot=allocate_enemy(enemies);return slot==-1?nullptr:&enemies.enemies[static_cast<std::size_t>(slot)];};
 const auto header=[](Enemy& e,std::uint32_t kind,std::uint32_t hp,std::uint32_t items,std::uint32_t behavior){e.kind = kind;e.maxHp = hp;e.hp = e.maxHp;e.drops = items;e.behavior = behavior;};const auto frame=[&](std::uint32_t n){stage.frame=n;};
 if(stage.frame==100){if(auto* e=spawn()){header(*e,5,extra.boss_hp_multiplier*3000u,8,125);e->position.x = constant(0x6d1b58);e->position.y = constant(0x6b25b8);e->parameters.counters[0] = 0;e->parameters.values[0] = 0x3ff0000000000000ull;}stage.reals[0]=0;}
 else if(f()>=660&&f()<=1200){if(remainder(stage.frame,20)==0){if(auto* e=spawn()){header(*e,0,extra.boss_hp_multiplier*10u,1,126);auto v=math.cosine(stage.reals[0]);e->position.x = m.store(m.add(m.mul(v,m.c(0x6b25f8)),m.c(0x6d1c30)));e->position.y = constant(0x6d1830);v=math.sine(stage.reals[0]);e->parameters.counters[0] = ex_third_convert(m.add(m.mul(v,m.c(0x6d2490)),m.c(0x6d2490)));}stage.reals[0]=m.store(m.add(m.q(stage.reals[0]),m.c(0x6d19c0)));}if(stage.frame==790)if(auto* e=spawn()){header(*e,4,extra.boss_hp_multiplier*2300u,2,127);e->position.x = constant(0x6d1b58);e->position.y = constant(0x6d1a40);}}
 else if(stage.frame==1400||stage.frame==1520||stage.frame==1640||stage.frame==1760){if(auto* e=spawn()){header(*e,5,extra.boss_hp_multiplier*4000u,1,128);e->position.x = constant(0x6d1bb8);e->position.y = constant(0x6d1898);e->parameters.counters[3] = 0;if(stage.frame==1400){e->parameters.counters[0] = 0;e->parameters.counters[1] = 0;e->parameters.counters[2] = 255;}else if(stage.frame==1520){e->parameters.counters[0] = 0;e->parameters.counters[1] = 255;e->parameters.counters[2] = 0;}else if(stage.frame==1640){e->parameters.counters[0] = 255;e->parameters.counters[1] = 255;e->parameters.counters[2] = 0;}else{e->parameters.counters[0] = 255;e->parameters.counters[1] = 0;e->parameters.counters[2] = 0;}}}
 else if((f()>=1900&&f()<=2300)||(f()>=2400&&f()<=2800)){const bool right=f()>=2400;if(remainder(stage.frame,8)==0)if(auto* e=spawn()){header(*e,right?1u:0u,extra.boss_hp_multiplier*80u,1,right?130u:129u);auto v=m.mul(random.real_number(constant(0x6b25b8),precision),m.c(0x6d1960));e->position.x = m.store(right?m.sub(m.c(0x6d1bb8),v):m.add(v,m.c(0x6d1b58)));v=m.mul(random.real_number(constant(0x6d1af8),precision),m.c(0x6d1960));e->position.y = m.store(m.add(v,m.c(right?0x6d1d50:0x6d19f0)));e->parameters.values[0] = constant(right?0x6d21f8:0x6d2488);}}
 else if(f()>=2900&&f()<=3300){if(remainder(stage.frame,8)==0)if(auto* e=spawn()){header(*e,remainder(stage.frame,16)!=0?1u:0u,extra.boss_hp_multiplier*100u,1,131);auto v=m.mul(random.real_number(constant(0x6d2028),precision),m.c(0x6d1960));e->position.x = m.store(m.sub(m.add(v,m.c(0x6d1a60)),m.c(0x6d1b90)));e->position.y = constant(0x6d19f0);v=m.mul(random.real_number(constant(0x6b25f8),precision),m.c(0x6a7708));e->parameters.values[0] = m.store(m.add(v,m.c(0x6d1920)));if(random.integer_bits(1,precision,true))e->parameters.values[0] = m.store(m.mul(m.q(e->parameters.values[0]),m.c(0x6aca58)));}}
 else if(f()>=3500&&f()<=3900){const auto rem=remainder(stage.frame,36);if(rem==0||rem==18)if(auto* e=spawn()){header(*e,1,extra.boss_hp_multiplier*100u,2,132);e->position.x = constant(0x6d1a60);e->position.y = constant(0x6d19f0);e->parameters.values[0] = constant(rem==0?0x6d2480:0x6d2478);e->parameters.values[1] = constant(rem==0?0x6d2178:0x6d1968);}}
 else if(stage.frame==4000||stage.frame==5000){const bool final=stage.frame==5000;if(auto* e=spawn()){header(*e,5,extra.boss_hp_multiplier*(final?10000u:5000u),1,final?134u:133u);e->position.x = constant(0x6d1a60);e->position.y = constant(0x6d1b58);e->parameters.values[0] = constant(0x6d1910);stage.integers[0]=static_cast<std::uint32_t>(e-enemies.enemies.data());}}
 else if(f()>=4001&&f()<=4998){if(!stageEnemy(enemies,context,stage.integers[0]).active)frame(4999);}
 else if(f()>=5001&&f()<=6999){if(!stageEnemy(enemies,context,stage.integers[0]).active)frame(7000);}
 else if(stage.frame==7050)clear_projectiles(pool,100);
 else if(stage.frame==7300){++stage.part;stage.subphase=0;frame(0);}
}
}
