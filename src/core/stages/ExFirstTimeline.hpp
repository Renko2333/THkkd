// 原68B8C0..68D972；EX首道中的生成、三敌联动及输入随机消耗。
#pragma once
#include "simulation/math/PreciseMath.hpp"
#include "core/math/CrtSse2Trig.hpp"
#include "simulation/math/Angles.hpp"
#include "core/entities/BossStageContext.hpp"
#include "core/entities/ProjectilePool.hpp"
#include "core/stages/ExFirstServices.hpp"
#include "core/stages/ExFirstArithmetic.hpp"
#include "core/entities/ProjectilePattern.hpp"
namespace kaikeidou {
inline void ex_first_segment(StageState& stage,EnemyPool& enemies,ProjectilePools& pool,BossStageContext& context,
 Random& random,RandomPrecision precision,GameMath& math,ExFirstServices& services,PlayerShotFireInput& input,const std::array<std::uint32_t,5>& bindings,const PlayerShotFireContext& fire){
 using namespace ex_first_detail;const PreciseMath m{static_cast<unsigned>(precision)};const auto frame=[&](){return signed_word(stage.frame);};
 const auto spawn=[&]()->Enemy*{const auto slot=allocate_enemy(enemies);return slot==-1?nullptr:&enemies.enemies[static_cast<std::size_t>(slot)];};
 const auto header=[](Enemy& e,std::uint32_t kind,std::uint32_t hp,std::uint32_t items,std::uint32_t behavior){e.kind = kind;e.maxHp = hp;e.hp = e.maxHp;e.drops = items;e.behavior = behavior;};
 const auto set_frame=[&](std::uint32_t f){stage.frame=f;};
 const auto consume=[&](const std::array<unsigned,5>& counts){for(unsigned key=0;key<5;++key)if(signed_word(ex_first_read_input(bindings[key],fire,input))>0)for(unsigned j=0;j<counts[key];++j)random.real_number(0x3ff0000000000000ull,precision);};
 const auto curve=[&](Enemy& e,bool right,std::uint32_t items,std::uint32_t hp,std::uint32_t period){header(e,right?1u:0u,hp,items,right?121u:120u);e.position.x = crt_sse2::bits(right?-30.0:414.0);e.position.y = crt_sse2::bits(10.0);e.parameters.values[0] = crt_sse2::bits(1.9);e.parameters.values[1] = crt_sse2::bits(-2.2);e.parameters.values[2] = crt_sse2::bits(-0.07);if(right){e.parameters.values[3] = 0;e.parameters.values[4] = crt_sse2::bits(0.05);e.parameters.values[5] = crt_sse2::bits(4.084070449666741);}e.parameters.counters[0] = period;};
 const auto orbit=[&](bool second,unsigned group){if(auto* e=spawn()){header(*e,second?2u:0u,stage.bossHpMultiplier*150u,2,122);e->parameters.values[0] = group==0?crt_sse2::bits(angle::pi):group==1?crt_sse2::bits(4.7123889803847):group==2?0:crt_sse2::bits(angle::halfPi);e->parameters.values[1] = crt_sse2::bits(-0.015);e->parameters.values[2] = crt_sse2::bits(group%2==0?(second?250.0:290.0):(second?220.0:260.0));e->parameters.values[3] = crt_sse2::bits(group==1?414.0:group==3?-30.0:192.0);e->parameters.values[4] = crt_sse2::bits(group==0?-30.0:group==2?478.0:224.0);e->parameters.counters[0] = ex_first_absolute_integer(m.store(m.div(m.constant(angle::pi),m.load(e->parameters.values[1]))));auto v=math.cosine(e->parameters.values[0]);e->position.x = m.store(m.add(m.mul(v,m.load(e->parameters.values[2])),m.load(e->parameters.values[3])));v=math.sine(e->parameters.values[0]);e->position.y = m.store(m.add(m.mul(v,m.load(e->parameters.values[2])),m.load(e->parameters.values[4])));}};
 if(stage.frame==1)services.music(13,1);
 else if(stage.frame==30){for(unsigned j=0;j<3;++j)if(auto* e=spawn()){header(*e,j?3u:4u,8500,1,118);e->position.x = crt_sse2::bits(j==0?192.0:j==1?404.0:-20.0);e->position.y = crt_sse2::bits(j?60.0:-20.0);e->velocity.x = crt_sse2::bits(j==0?192.0:j==1?252.0:132.0);e->velocity.y = crt_sse2::bits(j?140.0:100.0);stage.integers[2+j]=static_cast<std::uint32_t>(e-enemies.enemies.data());}}
 else if(frame()>=31&&frame()<=1999){if(!stageEnemy(enemies,context,stage.integers[2]).active||!stageEnemy(enemies,context,stage.integers[3]).active||!stageEnemy(enemies,context,stage.integers[4]).active){set_frame(2000);for(unsigned j=2;j<5;++j)stageEnemy(enemies,context,stage.integers[j]).hp = 0;services.kill_enemy(stage.integers[2]);services.kill_enemy(stage.integers[3]);services.kill_enemy(stage.integers[4]);}random.real_number(0x3ff0000000000000ull,precision);consume({{1,2,3,4,5}});}
 else if(stage.frame==2070){services.title();stage.reals[0]=crt_sse2::bits(angle::halfPi);}
 else if(frame()>=2300&&frame()<=2700){if(remainder(stage.frame,40)==0){for(unsigned j=0;j<2;++j)if(auto* e=spawn()){header(*e,j?4u:3u,stage.bossHpMultiplier*300u,2,119);const auto c=math.cosine(stage.reals[0]);e->position.x = m.store(m.add(m.mul(c,m.constant(80.0)),m.constant(j?112.0:272.0)));e->position.y = crt_sse2::bits(-20.0);e->parameters.values[0] = crt_sse2::bits(40.0);e->parameters.values[1] = m.store(m.mul(random.real_number(crt_sse2::bits(6283.0),precision),m.constant(0.001)));e->parameters.values[2] = crt_sse2::bits(0.4);if(random.integer_bits(1,precision,true))e->parameters.values[2] = m.store(m.mul(m.load(e->parameters.values[2]),m.constant(-1.0)));}stage.reals[0]=m.store(m.add(m.load(stage.reals[0]),m.constant(0.98)));}consume({{2,5,4,3,1}});if(stage.frame==2700)set_frame(3000);}
 else if(stage.frame==3300||stage.frame==3660){const bool right=stage.frame==3660;stage.reals[0]=crt_sse2::bits(3.0);stage.reals[1]=crt_sse2::bits(0.92);if(auto* e=spawn())curve(*e,right,8,stage.bossHpMultiplier*2400u,right?4u:24u);}
 else if(frame()>=4100&&frame()<=4400){const auto rem=remainder(stage.frame,120);if(rem==0||rem==60)if(auto* e=spawn())curve(*e,rem==60,4,stage.bossHpMultiplier*400u,rem==60?10u:90u);if(stage.frame==4400)set_frame(4600);}
 else if((frame()>=5000&&frame()<=5200)||(frame()>=5500&&frame()<=5700)||(frame()>=6000&&frame()<=6200)||(frame()>=6500&&frame()<=6700)){unsigned group=frame()>=6500?3u:frame()>=6000?2u:frame()>=5500?1u:0u;const auto rem=remainder(stage.frame,50);if(rem==0||rem==25)orbit(rem==25,group);if(stage.frame==5200||stage.frame==5700||stage.frame==6200||stage.frame==6700)set_frame(stage.frame+100u); }
 else if(stage.frame==7050){if(auto* e=spawn()){header(*e,5,stage.bossHpMultiplier*5000u,1,123);e->position.x = crt_sse2::bits(224.0);e->position.y = crt_sse2::bits(-40.0);e->parameters.values[0] = 0;e->parameters.values[1] = 0;}}
 else if(frame()>=7200&&frame()<=7800){const auto rem=remainder(stage.frame,40);if(rem==0||rem==20)if(auto* e=spawn()){header(*e,rem==20?1u:0u,stage.bossHpMultiplier*100u,1,124);e->position.x = crt_sse2::bits(rem==20?-20.0:404.0);e->position.y = 0;e->parameters.values[0] = rem==20?0x3ff0000000000000ull:crt_sse2::bits(-1.0);e->parameters.values[1] = crt_sse2::bits(rem==20?0.06:-0.06);}}
 else if(stage.frame==8000)clear_projectiles(pool,100);
 else if(stage.frame==8100){++stage.part;stage.subphase=0;set_frame(0);}
}
}
