// 原675C70..676B6C；背景先更新，随后处理首段敌人和转段。
#pragma once
#include "simulation/BattleActions.hpp"
#include "simulation/stages/Selection.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/math/PreciseMath.hpp"
#include "core/math/CrtSse2Trig.hpp"
#include "simulation/math/Angles.hpp"
#include "simulation/player/PlayerState.hpp"
#include "core/shared/ThrowGuard.hpp"
#include "core/stages/Stage1Timeline.hpp"
#include "core/entities/ProjectilePattern.hpp"
#include "core/entities/BossStageContext.hpp"
#include "core/stages/StageResourceContext.hpp"
#include "simulation/math/Trigonometry.hpp"
namespace kaikeidou {
inline void stage5_first_segment(StageState& stage,EnemyPool& enemies,ProjectilePools& projectiles,
 BossStageContext& context,StageResourceContext& background,const PlayerState& player,Random& random,RandomPrecision precision,BattleActions& actions){
 (void)random;const PreciseMath m{static_cast<unsigned>(precision)};const auto c=[](double a){return crt_sse2::bits(a);};
 const auto frame=[&](){return signedWord(stage.frame);};const auto pick=[&](std::array<std::uint32_t,6> v){return selectRank<std::uint32_t>(stage.difficulty,v);};
 auto& bg=background.reals;auto sine=trig::sine(bg[1]);bg[0]=m.store(m.add(m.add(m.mul(sine,m.constant(0.003)),m.constant(0.004)),m.load(bg[0])));sine=trig::sine(bg[3]);bg[2]=m.store(m.add(m.add(m.mul(sine,m.constant(0.003)),m.constant(0.006)),m.load(bg[2])));sine=trig::sine(bg[2]);bg[4]=m.store(m.mul(sine,m.constant(60.0)));auto cosine=trig::cosine(bg[0]);bg[5]=m.store(m.add(m.mul(cosine,m.load(bg[4])),m.constant(192.0)));sine=trig::sine(bg[0]);bg[6]=m.store(m.add(m.mul(sine,m.load(bg[4])),m.constant(224.0)));
 const auto spawn=[&]()->Enemy*{const auto slot=allocate_enemy(enemies);return slot==-1?nullptr:&enemies.enemies[static_cast<std::size_t>(slot)];};
 const auto header=[](Enemy& e,std::uint32_t kind,std::uint32_t hp,std::uint32_t behavior){e.kind = kind;e.maxHp = hp;e.hp = hp;e.drops = 1;e.behavior = behavior;};
 const auto position=[&](Enemy& e){e.position.x = bg[5];e.position.y = bg[6];};
 const auto tracked_active = [&](std::uint32_t index) {
    return index == 0xffffffffu ? context.enemy_prefix.active : enemies.enemies[index].active;
 };
 if(stage.frame==1)actions.output.playMusic(9,1);
 else if(stage.frame==30){for(unsigned i=0;i<3;++i)if(auto* e=spawn()){header(*e,5,5100,79);position(*e);e->parameters.values[0] = c(i==0?40.0:i==1?344.0:192.0);e->parameters.values[1] = c(i==2?70.0:150.0);e->parameters.counters[0] = i==0?255u:0u;e->parameters.counters[1] = i==2?255u:0u;e->parameters.counters[2] = i==1?255u:0u;stage.integers[i]=static_cast<std::uint32_t>(e-enemies.enemies.data());}stage.integers[3]=pick({{90,80,70,60,0,0}});stage.integers[4]=pick({{180,160,140,120,0,0}});stage.reals[0]=c(2.0);stage.reals[1]=c(0.94);}
 else if(frame()>=31&&frame()<=1999){if(!tracked_active(stage.integers[0])&&!tracked_active(stage.integers[1])&&!tracked_active(stage.integers[2])){stage.frame=2000;}}
 else if(stage.frame==2100)actions.output.startTitle();
 else if(stage.frame==2400){for(unsigned side=0;side<2;++side)if(auto* e=spawn()){header(*e,3,1600,80);position(*e);e->parameters.values[0] = 0;e->parameters.counters[0] = pick({{34,32,30,28,0,0}});e->parameters.counters[1] = side?0xffffffffu:1u;}}
 else if((frame()>=2700&&frame()<=3100)||(frame()>=3800&&frame()<=4100)){const auto kind=frame()<=3100?1u:0u;if(signedRemainder(stage.frame,41)==0)for(unsigned side=0;side<2;++side)if(auto* e=spawn()){header(*e,kind,100,81);e->position.x = m.store(side?m.sub(m.load(bg[5]),m.constant(30.0)):m.add(m.load(bg[5]),m.constant(30.0)));e->position.y = bg[6];e->parameters.values[0] = c(side?-1.2:1.2);}}
 else if(stage.frame==3500){for(std::uint32_t i=0;i<10;++i)if(auto* e=spawn()){header(*e,4,stage.difficulty*50u+360u,82);position(*e);auto angle=m.store(m.add(m.mul(m.integer(i),m.constant(0.6283185307179601)),m.constant(-angle::halfPi)));cosine=trig::cosine(angle);e->parameters.values[0] = m.store(m.mul(cosine,m.constant(0.4)));angle=m.store(m.add(m.mul(m.integer(i),m.constant(0.6283185307179601)),m.constant(-angle::halfPi)));sine=trig::sine(angle);e->parameters.values[1] = m.store(m.mul(sine,m.constant(0.4)));e->parameters.counters[0] = pick({{35,33,31,29,0,0}});}}
 else if(frame()>=4500&&frame()<=4800){if(signedRemainder(stage.frame,50)==0){if(stage.frame==4500)stage.integers[0]=0;const auto dx=m.store(m.sub(m.load(player.position.x),m.load(bg[5]))),dy=m.store(m.sub(m.load(player.position.y),m.load(bg[6])));const auto base=m.store(trig::atan2(dy,dx));for(std::uint32_t i=0;i<5;++i)if(auto* e=spawn()){header(*e,1,stage.difficulty*50u+360u,83);position(*e);auto angle=m.store(m.add(m.mul(m.integer(i),m.constant(1.2566370614359201)),m.load(base)));cosine=trig::cosine(angle);e->parameters.values[0] = m.store(m.mul(cosine,m.constant(1.1)));angle=m.store(m.add(m.mul(m.integer(i),m.constant(1.2566370614359201)),m.load(base)));sine=trig::sine(angle);e->parameters.values[1] = m.store(m.mul(sine,m.constant(1.1)));e->parameters.counters[0] = pick({{66,62,58,54,0,0}});e->parameters.counters[1] = static_cast<std::uint32_t>(signedRemainder(stage.integers[0],e->parameters.counters[0]));stage.integers[0]+=11;}}}
 else if(stage.frame==5000){if(auto* e=spawn()){header(*e,5,4000,84);position(*e);const auto dx=m.store(m.sub(m.load(player.position.x),m.load(e->position.x))),dy=m.store(m.sub(m.load(player.position.y),m.load(e->position.y)));const auto angle=trig::atan2(dy,dx);e->parameters.values[0] = m.store(m.add(angle,m.constant(angle::pi)));stage.integers[0]=static_cast<std::uint32_t>(e-enemies.enemies.data());}}
 else if(frame()>=5001&&frame()<=8999){if(!tracked_active(stage.integers[0])){stage.frame=9000;}}
 else if(stage.frame==9400)clear_projectiles(projectiles,100);
 else if(stage.frame==9500){++stage.part;stage.subphase=0;stage.frame=0;}
}
}
