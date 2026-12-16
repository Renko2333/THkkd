// 原63B750、63B490、63AE20、63ABC0；保留分支、写序与发射前随机调用。
#pragma once
#include "simulation/math/FloatBits.hpp"
#include "simulation/math/Trigonometry.hpp"
#include "simulation/stages/Selection.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/math/Angles.hpp"
#include "simulation/ThrowGuard.hpp"
#include "simulation/enemy/EnemyPool.hpp"
#include "simulation/projectile/ProjectileEmitter.hpp"
namespace kaikeidou {
inline void update_stage3_first_enemy_early(EnemyBehavior behavior,Enemy& enemy,ProjectilePools& pools,
 std::uint64_t player_x,std::uint64_t player_y,StageState& parameters,Random& random,RandomPrecision precision){
 using namespace binary_float;const auto bits=static_cast<unsigned>(precision);
 const auto c=[](double a){return binary64(fp::bits(a));};
 const auto q=[&](std::uint64_t a){return binary64(a);};
 const auto put=[&](std::uint64_t& a,Number value){a = to_binary64(value);};
 const auto pick=[&](std::array<std::uint64_t,6> v){return selectRank<std::uint64_t>(parameters.difficulty,v);};
 const auto count=[&](std::array<std::uint32_t,6> v){return selectRank<std::uint32_t>(parameters.difficulty,v);};
 const auto fire=[&](std::uint32_t kind,std::array<std::uint32_t,3> color,std::uint32_t n,std::uint64_t spacing,std::uint64_t speed,std::uint64_t angle){
  ProjectileEmission in{{kind,0,color,0,255,1,41},enemy.position.x,enemy.position.y,n,spacing,speed,angle,1,LaunchPattern::Straight};
  emit_projectiles(pools,in,player_x,player_y,parameters,random,precision);
 };
 const auto age=signedWord(enemy.age);
 if(behavior == EnemyBehavior::ThirdStageVolley||behavior == EnemyBehavior::ColorVolley){
  if(age<=17){put(enemy.position.y,add(q(enemy.position.y),c(4.5),bits));return;}
  if(age>=22&&age<=42){
   put(enemy.position.x,add(add(q(enemy.parameters.values[0]),q(enemy.parameters.values[0]),bits),q(enemy.position.x),bits));
   put(enemy.parameters.values[0],multiply(q(enemy.parameters.values[0]),c(0.9),bits));
   if(behavior == EnemyBehavior::ColorVolley&&signedRemainder(enemy.age,enemy.parameters.counters[0]))return;
   const auto base=fp::real(player_y)>=fp::real(enemy.position.y)?fp::bits(angle::halfPi):fp::bits(-angle::halfPi);
   if(behavior == EnemyBehavior::ColorVolley||age%4==0){
    const auto angle=to_binary64(subtract(binary64(base),multiply(q(enemy.parameters.values[0]),c(0.3),bits),bits));
    const auto speed=pick({fp::bits(1.2),fp::bits(1.4),fp::bits(1.4),fp::bits(1.4),0,0});
    const auto n=count(behavior == EnemyBehavior::ThirdStageVolley?std::array<std::uint32_t,6>{{1,2,2,2,0,0}}:std::array<std::uint32_t,6>{{1,1,3,3,0,0}});
    std::array<std::uint32_t,3> color{{96,96,96}};
    if(behavior == EnemyBehavior::ColorVolley){color[2]=random.integer_bits(255,precision,true);color[1]=random.integer_bits(255,precision,true);color[0]=random.integer_bits(255,precision,true);}
    fire(12,color,n,fp::bits(0.35),speed,angle);
   }else if(age%4==2&&(parameters.difficulty==2||parameters.difficulty==3)){
    const auto angle=to_binary64(subtract(binary64(base),multiply(q(enemy.parameters.values[0]),c(parameters.difficulty==3?0.3:0.25),bits),bits));
    fire(12,{{0,0,0}},parameters.difficulty==3?2u:1u,fp::bits(0.35),fp::bits(1.1),angle);
   }
  }else if(age>=(behavior == EnemyBehavior::ThirdStageVolley?320:160)){
   put(enemy.position.x,add(q(enemy.position.x),q(enemy.parameters.values[1]),bits));put(enemy.position.y,subtract(q(enemy.position.y),c(1.7),bits));
   if(fp::real(enemy.position.y)<-20.0)enemy.active = 0;
  }
  return;
 }
 if(behavior == EnemyBehavior::CircularFormation){
  put(enemy.position.x,add(multiply(trig::cosine(enemy.parameters.values[2]),c(100.0),bits),q(enemy.parameters.values[0]),bits));
  put(enemy.position.y,add(multiply(trig::sine(enemy.parameters.values[2]),c(100.0),bits),q(enemy.parameters.values[1]),bits));
  if(signedWord(enemy.kind)>=3){
   put(enemy.parameters.values[0],add(q(enemy.parameters.values[0]),q(enemy.parameters.values[3]),bits));put(enemy.parameters.values[2],add(q(enemy.parameters.values[2]),c(0.034),bits));
   if(age>=290&&age<=334)put(enemy.parameters.values[3],subtract(q(enemy.parameters.values[3]),c(0.08),bits));
   else if(age>=470&&age<=559)put(enemy.parameters.values[3],add(q(enemy.parameters.values[3]),c(0.046),bits));
  }else{put(enemy.parameters.values[0],add(q(enemy.parameters.values[0]),c(2.5),bits));put(enemy.parameters.values[2],add(q(enemy.parameters.values[2]),c(0.025),bits));}
  if(!signedRemainder(enemy.age,enemy.parameters.counters[0])){
   const auto angle=fp::real(player_y)>=fp::real(enemy.position.y)?fp::bits(1.3707963267949002):fp::bits(-1.3707963267949002);
   const auto type=enemy.kind;
   if(type<=4){
    const auto speed=(type==3||type==4)?pick({fp::bits(1.5),fp::bits(1.8),fp::bits(2.0),fp::bits(2.2),0,0}):pick({fp::bits(1.3),fp::bits(1.5),fp::bits(1.6),fp::bits(1.7),0,0});
    const std::array<std::array<std::uint32_t,3>,5> colors{{{{220,0,0}},{{40,40,255}},{{0,180,0}},{{0,240,240}},{{240,150,0}}}};
    const auto kind=type==3?3u:(type==1||type==4)?(parameters.difficulty?1u:0u):0u;
    fire(kind,colors[type],1,0,speed,angle);
   }
  }
  if(fp::real(enemy.parameters.values[0])>640.0)enemy.active = 0;
  return;
 }
 if(behavior == EnemyBehavior::ThirdStageGuard){
  if(age<=29){put(enemy.position.y,add(q(enemy.position.y),q(enemy.velocity.y),bits));put(enemy.velocity.y,multiply(q(enemy.velocity.y),c(0.95),bits));}
  else if(age>=300){
   put(enemy.position.x,subtract(q(enemy.position.x),c(1.0),bits));put(enemy.position.y,subtract(q(enemy.position.y),c(2.5),bits));
   if(fp::real(enemy.position.y)<-30.0)enemy.active = 0;
  }else if(age>=signedWord(enemy.parameters.counters[3])){
   if(!signedRemainder(enemy.age,enemy.parameters.counters[0])){
    fire(10,{{255,enemy.parameters.counters[1],0}},enemy.parameters.counters[2],enemy.parameters.values[1],enemy.parameters.values[2],enemy.parameters.values[0]);
    put(enemy.parameters.values[0],add(multiply(q(enemy.parameters.values[1]),c(1.5),bits),q(enemy.parameters.values[0]),bits));
   }
   if(signedWord(enemy.parameters.counters[1])<255)enemy.parameters.counters[1] = enemy.parameters.counters[1]+1u;
  }
  return;
 }
 THKKD_THROW((std::out_of_range("Stage3 early enemy behavior outside 43..46")));
}
}
