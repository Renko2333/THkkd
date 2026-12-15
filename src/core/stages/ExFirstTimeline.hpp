// 原68B8C0..68D972；EX首道中的生成、三敌联动及输入随机消耗。
#pragma once
#include "core/entities/BossStageContext.hpp"
#include "core/entities/ProjectilePool.hpp"
#include "core/stages/ExFirstServices.hpp"
#include "core/stages/ExFirstArithmetic.hpp"
#include "core/stages/StagePatternContext.hpp"
#include "core/entities/ProjectilePattern.hpp"
namespace kaikeidou {
inline void ex_first_segment(StageState& stage,EnemyPool& enemies,ProjectilePools& pool,BossStageContext& context,
 const StagePatternContext& extra,Random& random,RandomPrecision precision,GameMath& math,ExFirstServices& services,PlayerShotFireInput& input,const std::array<std::uint32_t,5>& bindings,const PlayerShotFireContext& fire){
 using namespace ex_first_detail;const Arithmetic m{static_cast<unsigned>(precision)};const auto frame=[&](){return signed_word(stage.frame);};
 const auto spawn=[&]()->Enemy*{const auto slot=allocate_enemy(enemies);return slot==-1?nullptr:&enemies.enemies[static_cast<std::size_t>(slot)];};
 const auto header=[](Enemy& e,std::uint32_t kind,std::uint32_t hp,std::uint32_t items,std::uint32_t behavior){e.kind = kind;e.maxHp = hp;e.hp = e.maxHp;e.drops = items;e.behavior = behavior;};
 const auto set_frame=[&](std::uint32_t f){stage.frame=f;};
 const auto consume=[&](const std::array<unsigned,5>& counts){for(unsigned key=0;key<5;++key)if(signed_word(ex_first_read_input(bindings[key],fire,input))>0)for(unsigned j=0;j<counts[key];++j)random.real_number(0x3ff0000000000000ull,precision);};
 const auto curve=[&](Enemy& e,bool right,std::uint32_t items,std::uint32_t hp,std::uint32_t period){header(e,right?1u:0u,hp,items,right?121u:120u);e.position.x = constant(right?0x6d1b58:0x6d1bb8);e.position.y = constant(0x6d1898);e.parameters.values[0] = constant(0x6d2180);e.parameters.values[1] = constant(0x6d2fe0);e.parameters.values[2] = constant(0x6d2668);if(right){e.parameters.values[3] = 0;e.parameters.values[4] = constant(0x6d1918);e.parameters.values[5] = constant(0x6d2fd8);}e.parameters.counters[0] = period;};
 const auto orbit=[&](bool second,unsigned group){if(auto* e=spawn()){header(*e,second?2u:0u,extra.boss_hp_multiplier*150u,2,122);e->parameters.values[0] = group==0?constant(0x6d1860):group==1?constant(0x6d1ea8):group==2?0:constant(0x6d1b60);e->parameters.values[1] = constant(0x6d2fd0);e->parameters.values[2] = constant(group%2==0?(second?0x6d1ec8:0x6d2fc8):(second?0x6d2a48:0x6d1888));e->parameters.values[3] = constant(group==1?0x6d1bb8:group==3?0x6d1b58:0x6d1a60);e->parameters.values[4] = constant(group==0?0x6d1b58:group==2?0x6d1d68:0x6d1af0);e->parameters.counters[0] = ex_first_absolute_integer(m.store(m.div(m.c(0x6d1860),m.q(e->parameters.values[1]))));auto v=math.cosine(e->parameters.values[0]);e->position.x = m.store(m.add(m.mul(v,m.q(e->parameters.values[2])),m.q(e->parameters.values[3])));v=math.sine(e->parameters.values[0]);e->position.y = m.store(m.add(m.mul(v,m.q(e->parameters.values[2])),m.q(e->parameters.values[4])));}};
 if(stage.frame==1)services.music(13,1);
 else if(stage.frame==30){for(unsigned j=0;j<3;++j)if(auto* e=spawn()){header(*e,j?3u:4u,8500,1,118);e->position.x = constant(j==0?0x6d1a60:j==1?0x6d19e8:0x6d19f0);e->position.y = constant(j?0x6d1aa8:0x6d19f0);e->velocity.x = constant(j==0?0x6d1a60:j==1?0x6d29a8:0x6d22b0);e->velocity.y = constant(j?0x6d1f08:0x6b25b8);stage.integers[2+j]=static_cast<std::uint32_t>(e-enemies.enemies.data());}}
 else if(frame()>=31&&frame()<=1999){if(!stageEnemy(enemies,context,stage.integers[2]).active||!stageEnemy(enemies,context,stage.integers[3]).active||!stageEnemy(enemies,context,stage.integers[4]).active){set_frame(2000);for(unsigned j=2;j<5;++j)stageEnemy(enemies,context,stage.integers[j]).hp = 0;services.kill_enemy(stage.integers[2]);services.kill_enemy(stage.integers[3]);services.kill_enemy(stage.integers[4]);}random.real_number(0x3ff0000000000000ull,precision);consume({{1,2,3,4,5}});}
 else if(stage.frame==2070){services.title();stage.reals[0]=constant(0x6d1b60);}
 else if(frame()>=2300&&frame()<=2700){if(remainder(stage.frame,40)==0){for(unsigned j=0;j<2;++j)if(auto* e=spawn()){header(*e,j?4u:3u,extra.boss_hp_multiplier*300u,2,119);const auto c=math.cosine(stage.reals[0]);e->position.x = m.store(m.add(m.mul(c,m.c(0x6d1a90)),m.c(j?0x6d1de8:0x6d23c0)));e->position.y = constant(0x6d19f0);e->parameters.values[0] = constant(0x6d1ae8);e->parameters.values[1] = m.store(m.mul(random.real_number(constant(0x6d1c60),precision),m.c(0x6d1950)));e->parameters.values[2] = constant(0x6d18e0);if(random.integer_bits(1,precision,true))e->parameters.values[2] = m.store(m.mul(m.q(e->parameters.values[2]),m.c(0x6aca58)));}stage.reals[0]=m.store(m.add(m.q(stage.reals[0]),m.c(0x6d1940)));}consume({{2,5,4,3,1}});if(stage.frame==2700)set_frame(3000);}
 else if(stage.frame==3300||stage.frame==3660){const bool right=stage.frame==3660;stage.reals[0]=constant(0x6d1ad8);stage.reals[1]=constant(0x6d18f8);if(auto* e=spawn())curve(*e,right,8,extra.boss_hp_multiplier*2400u,right?4u:24u);}
 else if(frame()>=4100&&frame()<=4400){const auto rem=remainder(stage.frame,120);if(rem==0||rem==60)if(auto* e=spawn())curve(*e,rem==60,4,extra.boss_hp_multiplier*400u,rem==60?10u:90u);if(stage.frame==4400)set_frame(4600);}
 else if((frame()>=5000&&frame()<=5200)||(frame()>=5500&&frame()<=5700)||(frame()>=6000&&frame()<=6200)||(frame()>=6500&&frame()<=6700)){unsigned group=frame()>=6500?3u:frame()>=6000?2u:frame()>=5500?1u:0u;const auto rem=remainder(stage.frame,50);if(rem==0||rem==25)orbit(rem==25,group);if(stage.frame==5200||stage.frame==5700||stage.frame==6200||stage.frame==6700)set_frame(stage.frame+100u); }
 else if(stage.frame==7050){if(auto* e=spawn()){header(*e,5,extra.boss_hp_multiplier*5000u,1,123);e->position.x = constant(0x6d1af0);e->position.y = constant(0x6d1848);e->parameters.values[0] = 0;e->parameters.values[1] = 0;}}
 else if(frame()>=7200&&frame()<=7800){const auto rem=remainder(stage.frame,40);if(rem==0||rem==20)if(auto* e=spawn()){header(*e,rem==20?1u:0u,extra.boss_hp_multiplier*100u,1,124);e->position.x = constant(rem==20?0x6d19f0:0x6d19e8);e->position.y = 0;e->parameters.values[0] = rem==20?0x3ff0000000000000ull:constant(0x6aca58);e->parameters.values[1] = constant(rem==20?0x6d1e00:0x6d2fc0);}}
 else if(stage.frame==8000)clear_projectiles(pool,100);
 else if(stage.frame==8100){++stage.part;stage.subphase=0;set_frame(0);}
}
}
