// 四面首段677870..678BFB；各次分配、数值存回和参数读取保持原顺序。
#pragma once
#include "simulation/BattleActions.hpp"
#include "simulation/math/PreciseMath.hpp"
#include "core/math/CrtSse2Trig.hpp"
#include "core/shared/ThrowGuard.hpp"
#include "core/stages/Stage1Timeline.hpp"
#include "core/entities/ProjectilePattern.hpp"
#include "core/entities/BossStageContext.hpp"
#include "simulation/math/Trigonometry.hpp"
namespace kaikeidou {
inline void stage4_first_segment(StageState& stage,EnemyPool& enemies,ProjectilePools& projectiles,BossStageContext& context,Random& random,RandomPrecision precision,BattleActions& actions){
 using namespace binary_float;const PreciseMath m{static_cast<unsigned>(precision)};
 const auto c=[](double a){return crt_sse2::bits(a);};const auto n=[&](double a){return binary64(c(a));};
 const auto frame=[&](){std::int32_t v;std::memcpy(&v,&stage.frame,4);return v;};
 const auto pick=[&](std::array<std::uint32_t,6> a){return a[stage.difficulty<6?stage.difficulty:3];};
 const auto real=[&](std::array<std::uint64_t,6> a){return a[stage.difficulty<6?stage.difficulty:3];};
 const auto spawn=[&]()->Enemy*{auto slot=allocate_enemy(enemies);return slot==-1?nullptr:&enemies.enemies[static_cast<std::size_t>(slot)];};
 const auto header=[](Enemy& e,std::uint32_t kind,std::uint32_t hp,std::uint32_t items,std::uint32_t behavior){e.kind = kind;e.maxHp = hp;e.hp = hp;e.drops = items;e.behavior = behavior;};
 const auto tracked_active = [&]() {
    const auto index = stage.integers[0];
    return index == 0xffffffffu ? context.enemy_prefix.active : enemies.enemies[index].active;
 };
 if(stage.frame==1)actions.output.playMusic(7,1);
 else if(stage.frame==30||stage.frame==200){
  const bool right=stage.frame==200;
  for(std::uint32_t i=0;i<12;++i)if(auto* e=spawn()){
   header(*e,i%3,80,1,60);e->position.x = c(right?414.0:-30.0);e->position.y = c(right?150.0:80.0);
   auto angle=m.mul(m.integer(i),n(0.13));e->parameters.values[0] = m.store(right?m.sub(n(-1.3),angle):m.add(angle,n(1.3)));
   e->parameters.values[1] = m.store(m.add(m.mul(m.integer(i),n(0.04)),n(-0.07)));
   auto turn=m.integer(i);if(right)turn.negative=!turn.negative;e->parameters.values[2] = m.store(m.mul(turn,n(0.2)));
  }
  if(!right){stage.integers[0]=pick({{38,30,25,20,0,0}});stage.reals[0]=c(5.0);stage.reals[1]=c(0.9);stage.reals[2]=real({{c(1.4),c(2.0),c(2.2),c(2.4),0,0}});}
 }else if(stage.frame==420)actions.output.startTitle();
 else if(stage.frame==550){
  for(std::uint32_t i=0;i<3;++i)if(auto* e=spawn()){
   header(*e,5,10000,1,61);e->parameters.values[0] = c(192.0);e->parameters.values[1] = c(-160.0);e->parameters.values[2] = m.store(m.mul(m.integer(i),n(2.0943951023932)));e->parameters.values[3] = 0;
   auto cosine=trig::cosine(e->parameters.values[2]);auto a=e->parameters.values[3];auto saved=m.store(cosine);auto sine=trig::sine(a);
   e->position.x = m.store(m.add(m.mul(m.mul(sine,binary64(saved)),n(128.0)),binary64(e->parameters.values[0])));
   auto sine0=trig::sine(e->parameters.values[2]);a=e->parameters.values[3];saved=m.store(sine0);sine=trig::sine(a);
   e->position.y = m.store(m.add(m.mul(m.mul(sine,binary64(saved)),n(128.0)),binary64(e->parameters.values[1])));e->parameters.counters[0] = pick({{120,100,80,60,0,0}});e->age = 0;
  }
 }else if(frame()>=800&&frame()<=1100){
  if(frame()%15==0){if(auto* e=spawn()){
   header(*e,0,80,2,62);e->parameters.values[0] = c(-30.0);e->parameters.values[1] = m.store(m.mul(m.integer(stage.frame),n(0.3)));e->parameters.values[2] = m.store(m.mul(m.integer(stage.frame),n(0.1)));
   auto sine=trig::sine(e->parameters.values[1]);e->position.x = m.store(m.add(m.mul(sine,n(9.0)),binary64(e->parameters.values[0])));e->position.y = m.store(m.integer(stage.integers[1]));
  }stage.integers[1]+=9;}
  if(stage.frame==800){stage.integers[0]=pick({{35,25,20,16,0,0}});stage.integers[1]=30;stage.reals[2]=real({{c(1.4),c(2.0),c(2.2),c(2.4),0,0}});}
 }else if(frame()>=1400&&frame()<=1600){
  if(frame()%35==0)for(unsigned i=0;i<2;++i)if(auto* e=spawn()){header(*e,1,130,2,63);e->position.x = c(i?222.0:40.0);e->position.y = c(-30.0);}
  if(stage.frame==1400){stage.integers[0]=pick({{120,90,40,25,0,0}});stage.reals[0]=real({{c(1.3),c(1.8),c(2.2),c(2.4),0,0}});}
 }else if(frame()>=1900&&frame()<=2100){
  if(frame()%35==0)for(unsigned i=0;i<2;++i)if(auto* e=spawn()){header(*e,1,130,2,63);e->position.x = c(i?162.0:344.0);e->position.y = c(-30.0);}
 }else if(frame()>=2300&&frame()<=2500){
  if(frame()%30==0)for(unsigned i=0;i<2;++i)if(auto* e=spawn()){header(*e,2,80,2,64);e->position.x = c(i?414.0:-30.0);e->position.y = c(30.0);e->parameters.values[0] = c(i?-1.5:1.5);e->parameters.values[1] = 0;e->parameters.values[2] = c(0.01);e->age = static_cast<std::uint32_t>(frame()%19);}
  if(stage.frame==2300){stage.integers[0]=4;stage.integers[1]=26;stage.integers[2]=pick({{60,50,40,30,0,0}});stage.reals[0]=real({{c(1.8),c(2.1),c(2.4),c(2.7),0,0}});}
 }else if(frame()>=2800&&frame()<=3400){
  const auto r=frame()%78;
  if(r==0||r==26||r==52)if(auto* e=spawn()){
   const auto kind=static_cast<std::uint32_t>(r/26);header(*e,kind,99999999,2,65);
   const auto rv=random.real_number(c(100.0),precision);e->position.x = m.store(kind==1?m.sub(n(354.0),rv):m.add(rv,n(kind==0?30.0:142.0)));e->position.y = c(-30.0);
   e->parameters.values[0] = kind==2?0:c(kind==0?-0.5:0.5);e->parameters.values[1] = kind==2?c(-0.5):0;
   e->parameters.values[2] = c(kind==0?255.0:32.0);e->parameters.values[3] = c(kind==2?255.0:32.0);e->parameters.values[4] = c(kind==1?255.0:32.0);
  }
 }else if(stage.frame==3700){
  if(auto* e=spawn()){header(*e,5,9000,1,66);e->position.x = c(192.0);e->position.y = c(-30.0);e->parameters.values[0] = 0;e->parameters.counters[0] = pick({{24,18,12,8,0,0}});e->parameters.counters[1] = pick({{60,40,15,10,0,0}});stage.integers[0]=static_cast<std::uint32_t>(e-enemies.enemies.data());}
 }else if(frame()>=3701&&frame()<=5500){if(!tracked_active()){stage.frame=5900;}}
 else if(stage.frame==6000){
  if(auto* e=spawn()){header(*e,5,9000,1,67);e->position.x = c(-30.0);e->position.y = c(50.0);e->parameters.counters[0] = pick({{35,25,15,10,0,0}});e->parameters.values[0] = 0;stage.reals[0]=real({{c(0.19),c(0.21),c(0.22),c(0.23),0,0}});stage.integers[0]=static_cast<std::uint32_t>(e-enemies.enemies.data());}
 }else if(frame()>=6001&&frame()<=8500){if(!tracked_active()){stage.frame=8800;}}
 else if(stage.frame==9000)clear_projectiles(projectiles,100);
 else if(stage.frame==9040){++stage.part;stage.subphase=0;stage.frame=0;}
}
}
