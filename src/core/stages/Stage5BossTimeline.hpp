// 原66F640..674F14十四阶段；保留入口Boss槽、区域接触与原副弹落点。
#pragma once
#include "core/math/CrtSse2Trig.hpp"
#include "simulation/math/Angles.hpp"
#include "simulation/player/PlayerState.hpp"
#include "core/stages/Stage1Timeline.hpp"
#include "core/stages/StageBossServices.hpp"
#include "core/stages/StagePatternContext.hpp"
#include "core/stages/StageResourceContext.hpp"
#include "core/entities/BossPhaseContext.hpp"
#include "core/entities/BossAllocationContext.hpp"
#include "core/entities/BossPresentationContext.hpp"
#include "core/entities/EnemyDamage.hpp"
#include "core/entities/EnemyDeathContext.hpp"
#include "core/shared/EffectPool.hpp"
#include "core/math/GameMath.hpp"
#include "core/stages/Stage3BossTimelineContext.hpp"
#include "core/stages/Stage5BossTimelineArithmetic.hpp"
#include "core/stages/Stage5BossTimelineSecondaryContact.hpp"
namespace kaikeidou {
inline void stage5_boss_segment(StageState& stage,EnemyPool& enemies,ProjectilePools& projectiles,EffectPool& effects,
 const PlayerState& player,BossPhaseContext& phase,BossAllocationContext& allocation,
 BossPresentationContext& presentation,EnemyDamageContext& protection,BossStageContext& context,StagePatternContext& extra,
 Stage3BossTimelineContext& extended,StageResourceContext& background,Random& random,
 RandomPrecision precision,GameMath& math,StageBossServices& services,StageResourceServices& platform){
 (void)platform;using namespace stage5_boss_timeline_detail;using Number=binary_float::Number;const auto bits=static_cast<unsigned>(precision);const Arithmetic m{bits};auto boss=phase.boss_index;const auto route=stage.subphase;
 const auto enemy=[&]()->Enemy&{return boss==0xffffffffu?context.enemy_prefix:enemies.enemies.at(boss);};
 const auto c=[](double a){return crt_sse2::bits(a);};const auto q=[&](std::uint64_t off){return m.q(off);};const auto put=[&](std::uint64_t& off,Number n){off = m.store(n);};
 const auto real_slot=[&](unsigned i)->std::uint64_t&{if(i<2)return stage.reals[i];if(i<4)return context.extra_reals[i-2];if(i==4)return extra.real_4;if(i<10)return extended.reals_5_to_9[i-5];if(i<20)return extra.reals_10_to_19[i-10];return extended.reals_20_to_29.at(i-20);};
 const auto pick=[&](std::array<std::uint32_t,6> v){return stage5_boss_timeline_pick_integer(stage.difficulty,v);};const auto real=[&](std::array<std::uint64_t,6> v){return stage5_boss_timeline_pick_real(stage.difficulty,v);};
 auto& bg=background.reals;const auto frame=[&](){return signed_word(stage.frame);};const auto rnd=[&](double a){return random.real_number(c(a),precision);};
 const auto effect=[&](std::array<std::uint32_t,3> color){const auto y=enemy().position.y,x=enemy().position.x;const auto value=services.color(color[0],color[1],color[2]);allocate_effect(effects,projectiles.sound_triggers,{12,value,x,y});};
 const auto mark=[&](){enemy().animation = 3;enemy().animationTicks = 0;enemy().animationFrame = 0;};
 const auto copy_background=[&](){bg[5]=enemy().position.x;bg[6]=enemy().position.y;};
 const auto move=[&](double x,double y,double divisor){enemy().behavior = 90;enemy().parameters.values[0] = c(x);enemy().parameters.values[1] = c(y);enemy().parameters.values[2] = c(divisor);};
 const auto aim=[&](){const auto dx=m.store(m.sub(m.q(player.position.x),q(enemy().position.x))),dy=m.store(m.sub(m.q(player.position.y),q(enemy().position.y)));return math.atan2(dy,dx);};
 ProjectileLinks links(projectiles);
    const auto bullet=[&](std::uint32_t index) -> Projectile& {return links[index];};
 const auto spawn=[&](std::uint32_t kind,std::int32_t group,std::array<std::uint32_t,3> color,std::uint32_t delayed){return allocate_projectile(projectiles,{kind,group,color,0,255,delayed,41});};
 const auto pattern73=[&](std::array<std::uint32_t,3> color){
  const std::array<std::array<double,2>,6> constants{{{{49.4,0.8}},{{49.4,-0.8}},{{54.6,0.45}},{{54.6,-0.45}},{{65.0,0.2}},{{65.0,-0.2}}}};
  const auto initialize=[&](Projectile& b){auto angle=m.store(m.add(m.q(real_slot(0)),m.q(b.values[1])));auto cosine=math.cosine(angle);b.position.x = m.store(m.add(m.mul(cosine,m.q(b.values[0])),q(enemy().position.x)));angle=m.store(m.add(m.q(real_slot(0)),m.q(b.values[1])));auto sine=math.sine(angle);b.position.y = m.store(m.add(m.mul(sine,m.q(b.values[0])),q(enemy().position.y)));b.behavior = 73;b.clearProtected = 1;};
  for(auto pair:constants){auto index=spawn(11,1,color,0);if(index!=-1){auto& b=bullet(static_cast<std::uint32_t>(index));b.values[0] = c(pair[0]);b.values[1] = c(pair[1]);initialize(b);}}
  for(std::int32_t i=-2;i<=3;++i){auto index=spawn(11,1,color,0);if(index!=-1){auto& b=bullet(static_cast<std::uint32_t>(index));b.values[0] = m.store(m.i(static_cast<std::uint32_t>(i)*26u));b.values[1] = 0;initialize(b);}}
 };
 const auto pattern74=[&](std::array<std::uint32_t,3> color){
  const auto angle=m.store(m.mul(rnd(6283.0),m.c(0.001)));
  for(std::uint32_t i=0;signed_word(i)<signed_word(enemy().parameters.counters[1]);++i){auto index=spawn(0,3,{{(color[0]+1)/2,(color[1]+1)/2,(color[2]+1)/2}},1);if(index!=-1){auto& b=bullet(static_cast<std::uint32_t>(index));auto a=m.store(m.add(m.mul(m.div(m.c(angle::twoPi),m.i(enemy().parameters.counters[1])),m.i(i)),m.q(angle)));auto cosine=math.cosine(a);b.position.x = m.store(m.add(m.mul(cosine,m.c(96.0)),q(enemy().position.x)));a=m.store(m.add(m.mul(m.div(m.c(angle::twoPi),m.i(enemy().parameters.counters[1])),m.i(i)),m.q(angle)));auto sine=math.sine(a);b.position.y = m.store(m.add(m.mul(sine,m.c(96.0)),q(enemy().position.y)));b.behavior = 74;}}
  if(stage.difficulty!=0){auto index=spawn(1,2,color,1);if(index!=-1){auto& b=bullet(static_cast<std::uint32_t>(index));b.position.x = enemy().position.x;b.position.y = enemy().position.y;b.behavior = 74;}}
 };
 switch(route){
 case 0:{auto sine=math.sine(bg[1]);bg[0]=m.store(m.add(m.add(m.mul(sine,m.c(0.003)),m.c(0.004)),m.q(bg[0])));sine=math.sine(bg[3]);bg[2]=m.store(m.add(m.add(m.mul(sine,m.c(0.003)),m.c(0.006)),m.q(bg[2])));sine=math.sine(bg[2]);bg[4]=m.store(m.mul(sine,m.c(60.0)));auto cosine=math.cosine(bg[0]);bg[5]=m.store(m.add(m.mul(cosine,m.q(bg[4])),m.c(192.0)));sine=math.sine(bg[0]);bg[6]=m.store(m.add(m.mul(sine,m.q(bg[4])),m.c(224.0)));
  if(stage.frame==1){boss=static_cast<std::uint32_t>(services.allocate_boss(5));enemy().behavior = 85;enemy().position.x = bg[5];enemy().position.y = bg[6];enemy().parameters.counters[0] = 0;allocation.opacity=0;}else if(stage.frame==200)services.dialog(10);if(signed_word(allocation.opacity)<=254)++allocation.opacity;
  break;}
 case 1:case 4:case 7:{copy_background();const auto color=route==1?std::array<std::uint32_t,3>{{255,0,0}}:route==4?std::array<std::uint32_t,3>{{0,255,0}}:std::array<std::uint32_t,3>{{0,0,255}};const auto start=route==1?120u:140u;
  if(stage.frame==1){if(route==1){move(192.0,80.0,210.0);services.begin_boss_effect();}else{enemy().behavior = 90;auto cosine=math.cosine(c(route==4?-0.07079632679490011:-angle::halfPi));put(enemy().parameters.values[0],m.add(m.mul(cosine,m.c(160.0)),m.c(192.0)));auto sine=math.sine(c(route==4?-0.07079632679490011:-angle::halfPi));put(enemy().parameters.values[1],m.add(m.mul(sine,m.c(160.0)),m.c(route==4?180.0:224.0)));enemy().parameters.values[2] = c(60.0);}}
  else if(stage.frame==(route==1?81u:101u)){services.configure_phase(0,route==7?50u:40u,extra.boss_hp_multiplier*(route==1?13000u:route==4?8000u:6500u),0xfffffff6u);effect(color);if(route==1)allocation.opacity=255;mark();}
  else if(stage.frame==start){if(route==4){enemy().behavior = 91;enemy().parameters.values[0] = 0;}else if(route==7){enemy().behavior = 92;enemy().age = 1;enemy().parameters.values[0] = c(-angle::halfPi);enemy().parameters.values[1] = c(-angle::halfPi);}real_slot(2)=c(route==4?angle::pi:-angle::pi);auto angle=aim();real_slot(0)=m.store(m.add(angle,m.q(real_slot(2))));real_slot(1)=c(route==4?1.5:1.6);enemy().parameters.counters[0] = route==1?pick({{48,40,32,32,0,0}}):route==4?pick({{32,28,24,24,0,0}}):pick({{70,50,40,30,0,0}});enemy().parameters.counters[1] = route==1?pick({{6,7,9,11,0,0}}):route==4?pick({{6,8,10,12,0,0}}):pick({{6,8,9,10,0,0}});pattern73(color);}
  if(frame()>=signed_word(start)){auto angle=aim();real_slot(0)=m.store(m.add(angle,m.q(real_slot(2))));stage5_boss_timeline_ease_real(real_slot(2),0,c(40.0),bits);if(remainder(stage.frame,enemy().parameters.counters[0])==0)pattern74(color);
   if(route==1&&remainder(stage.frame,300)==0){auto x=rnd(280.0);put(enemy().parameters.values[0],m.add(x,m.c(52.0)));auto y=rnd(60.0);put(enemy().parameters.values[1],m.add(y,m.c(60.0)));enemy().parameters.values[2] = c(210.0);}}
  break;}

 case 2:case 5:case 8:case 10:{
  copy_background();(void)random.real_number(0,precision);auto& circle=projectiles.secondary[0];
  if(route==2){
   if(stage.frame==1){move(192.0,90.0,210.0);protection.immunity=2;}
   else if(stage.frame==60){circle.active = 1;projectiles.sound_triggers[18]=1;circle.position.x = c(192.0);circle.position.y = c(284.0);circle.radius = c(800.0);circle.targetRadius = m.store(m.i(pick({{128,128,96,96,0,0}})));circle.color[0] = c(0.5);circle.color[1] = 0x3ff0000000000000ull;circle.color[2] = 0x3ff0000000000000ull;circle.behavior = 75;circle.touching = 0;circle.phase = 0;mark();}
  }else if(route==5){
   if(stage.frame==1){enemy().behavior = 90;auto cosine=math.cosine(c(-angle::halfPi));const auto x=m.store(m.add(m.mul(cosine,m.c(56.0)),m.c(192.0)));cosine=math.cosine(c(-3.6651914291881007));const auto x2=m.store(m.sub(m.q(x),m.mul(cosine,m.c(-32.0))));enemy().parameters.values[0] = real({{c(192.0),c(192.0),x2,c(192.0),0,0}});auto sine=math.sine(c(-angle::halfPi));const auto y=m.store(m.add(m.mul(sine,m.c(56.0)),m.c(112.0)));sine=math.sine(c(-3.6651914291881007));const auto y2=m.store(m.sub(m.q(y),m.mul(sine,m.c(-32.0))));enemy().parameters.values[1] = real({{c(100.0),c(44.0),y2,c(100.0),0,0}});enemy().parameters.values[2] = c(210.0);protection.immunity=2;}
   else if(stage.frame==60){
    if(stage.difficulty==0){circle.active = 1;projectiles.sound_triggers[18]=1;circle.position.x = c(192.0);circle.position.y = c(284.0);circle.radius = c(800.0);circle.targetRadius = c(128.0);circle.color[0] = c(0.6);circle.color[1] = 0x3ff0000000000000ull;circle.color[2] = c(0.6);circle.behavior = 75;circle.touching = 0;circle.phase = 0;}
    else if(stage.difficulty==1){circle.active = 1;projectiles.sound_triggers[18]=1;circle.position.x = c(192.0);circle.position.y = c(224.0);circle.radius = c(800.0);circle.targetRadius = c(176.0);circle.color[0] = 0x3ff0000000000000ull;circle.color[1] = 0x3ff0000000000000ull;circle.color[2] = c(0.3);circle.behavior = 80;circle.touching = 0;circle.phase = 0;}
    else if(stage.difficulty==2){circle.active = 1;projectiles.sound_triggers[18]=1;circle.position.x = enemy().parameters.values[0];circle.position.y = m.store(m.add(q(enemy().parameters.values[1]),m.c(208.0)));circle.radius = c(800.0);circle.targetRadius = c(64.0);circle.color[0] = 0x3ff0000000000000ull;circle.color[1] = c(0.6);circle.color[2] = c(0.6);circle.behavior = 82;circle.touching = 0;circle.phase = 0;}
    else{circle.active = 1;projectiles.sound_triggers[18]=1;circle.position.x = c(192.0);circle.position.y = c(284.0);circle.radius = c(800.0);circle.targetRadius = c(48.0);circle.color[0] = c(0.6);circle.color[1] = c(0.6);circle.color[2] = 0x3ff0000000000000ull;circle.behavior = 75;circle.touching = 0;circle.phase = 0;}mark();
   }
  }else if(route==8){
   if(stage.frame==1){move(192.0,408.0,210.0);protection.immunity=2;}
   else if(stage.frame==60){for(std::uint32_t row=0;row<=3;++row){const auto limit=2u+(row%2!=0);for(std::uint32_t col=0;col<=limit;++col){auto& item=projectiles.secondary[row*4+col];item.active = 1;item.position.x = m.store(m.i(col*96u+(row%2?48u:96u)));item.position.y = m.store(m.i(row*82u+64u));item.radius = c(800.0);item.targetRadius = m.store(m.i(signed_word(stage.difficulty)<=1?60u:52u));item.behavior = 83;item.touching = 0;item.phase = 0;item.values[0] = m.store(m.i(row*82u+64u));item.color[0] = row%2?real({{c(0.7),0x3ff0000000000000ull,0x3ff0000000000000ull,c(0.8),0,0}}):0x3ff0000000000000ull;item.color[1] = row%2?real({{0x3ff0000000000000ull,c(0.7),c(0.7),c(0.6),0,0}}):0x3ff0000000000000ull;item.color[2] = row%2?real({{c(0.5),c(0.5),c(0.5),0x3ff0000000000000ull,0,0}}):c(0.5);}}projectiles.sound_triggers[18]=1;mark();}
  }else{
   if(stage.frame==0)protection.immunity=2;
   else if(stage.frame==60)move(192.0,224.0,280.0);
   else if(stage.frame==180){for(std::uint32_t i=0;i<=7;++i){auto& item=projectiles.secondary[i];item.active = 1;item.values[0] = m.store(m.add(m.mul(m.i(i),m.c(angle::quarterPi)),m.c(-angle::halfPi)));auto cosine=math.cosine(item.values[0]);item.position.x = m.store(m.add(m.mul(cosine,m.c(150.0)),m.c(192.0)));auto sine=math.sine(item.values[0]);item.position.y = m.store(m.add(m.mul(sine,m.c(150.0)),m.c(224.0)));item.radius = c(800.0);item.targetRadius = c(48.0);item.behavior = 80;item.touching = 0;item.phase = 0;item.color[0] = 0x3ff0000000000000ull;item.color[1] = 0x3ff0000000000000ull;item.color[2] = 0x3ff0000000000000ull;}projectiles.sound_triggers[18]=1;mark();}
  }
  const auto difference=m.sub(m.add(m.q(circle.targetRadius),m.c(1.0)),m.q(circle.radius));
  if((route!=10||frame()>=180)&&!difference.negative&&difference.mantissa){
   if(stage5_boss_secondary_contact(projectiles,player,bits)){
    ++stage.subphase;stage.frame=0;
    if(route==2){bg[10]=0x3ff0000000000000ull;bg[11]=c(0.4);bg[12]=c(0.2);}
    else if(route==5){if(stage.difficulty==0){bg[10]=c(0.2);bg[11]=c(0.8);bg[12]=c(0.2);}else if(stage.difficulty==1){bg[10]=c(0.3);bg[11]=c(0.3);bg[12]=0;}else if(stage.difficulty==2){bg[10]=0x3ff0000000000000ull;bg[11]=c(0.5);bg[12]=c(0.5);}else{bg[10]=c(0.4);bg[11]=c(0.4);bg[12]=c(0.8);}}
    else if(route==8){if(stage.difficulty==0){bg[10]=c(0.5);bg[11]=c(0.7);bg[12]=0;}else if(stage.difficulty==1||stage.difficulty==2){bg[10]=c(0.7);bg[11]=c(0.5);bg[12]=0;}else{bg[10]=c(0.4);bg[11]=c(0.4);bg[12]=c(0.4);}}
    else{bg[10]=0;bg[11]=0;bg[12]=0x3ff0000000000000ull;}
    const auto count=route==8?16u:route==10?8u:1u;for(unsigned i=0;i<count;++i){projectiles.secondary[i].phase = 1;projectiles.secondary[i].radius = circle.targetRadius;}
   }else if(stage.frame==(route==10?500u:400u))services.dialog(route==2?20u:route==5?21u:route==8?22u:23u);
  }
  break;}
 case 3:{
  if(stage.frame==1){switch(stage.difficulty){case 0:copy_name(context.spell_name,name_6c633c);break;case 1:copy_name(context.spell_name,name_6c634c);break;case 2:copy_name(context.spell_name,name_6c635c);break;case 3:copy_name(context.spell_name,name_6c6374);break;}const auto hp=pick({{11000,11000,9000,7500,0,0}})*extra.boss_hp_multiplier;services.configure_phase(1,50,hp,71);}
  else if(stage.frame==61){effect({{0,255,255}});mark();}
  else if(stage.frame==101)move(30.0,30.0,10.0);
  else if(stage.frame==151){enemy().behavior = 93;enemy().age = 0;enemy().parameters.counters[0] = 0;enemy().parameters.values[2] = c(40.0);enemy().parameters.values[3] = c(40.0);real_slot(0)=real({{c(2.7),c(2.7),c(2.0),c(1.6),0,0}});real_slot(1)=c(0.96);real_slot(2)=m.store(m.mul(rnd(6283.0),m.c(0.001)));real_slot(3)=m.store(m.mul(rnd(6283.0),m.c(0.001)));}break;}
 case 6:{
  if(stage.frame==1){switch(stage.difficulty){case 0:copy_name(context.spell_name,name_6c6390);break;case 1:copy_name(context.spell_name,name_6c63ac);break;case 2:copy_name(context.spell_name,name_6c63c8);break;case 3:copy_name(context.spell_name,name_6c63e4);break;}const auto hp=pick({{10000,7000,24000,12000,0,0}})*extra.boss_hp_multiplier;const auto seconds=pick({{50,50,50,53,0,0}});services.configure_phase(1,seconds,hp,75);}
  if(stage.difficulty==0){if(stage.frame==61){effect({{0,255,0}});mark();}else if(stage.frame==101){enemy().behavior = 94;enemy().parameters.values[0] = 0;enemy().parameters.values[2] = 0;enemy().parameters.values[1] = 0;}}
  else if(stage.difficulty==1){if(stage.frame==61){effect({{255,255,0}});mark();}else if(stage.frame==101){enemy().behavior = 95;enemy().parameters.values[0] = c(-angle::halfPi);auto sine=math.sine(enemy().parameters.values[0]);auto product=m.mul(sine,m.c(angle::pi));const auto angle=m.store(m.add(product,product));sine=math.sine(angle);put(enemy().position.x,m.add(m.mul(sine,m.c(180.0)),m.c(192.0)));auto cosine=math.cosine(angle);put(enemy().position.y,m.sub(m.c(224.0),m.mul(cosine,m.c(180.0))));}}
  else if(stage.difficulty==2){if(stage.frame==61){effect({{255,128,128}});mark();}else if(stage.frame==101){enemy().behavior = 96;enemy().parameters.values[0] = c(-angle::halfPi);enemy().parameters.values[1] = c(-angle::halfPi);enemy().parameters.values[2] = 0;real_slot(0)=c(32.0);real_slot(1)=c(24.0);real_slot(2)=c(-32.0);real_slot(3)=c(-angle::halfPi);const auto index=allocate_projectile(projectiles,{2,0,{{255,255,0}},2,255,1,41});if(index!=-1){auto& b=bullet(static_cast<std::uint32_t>(index));b.behavior = 25;b.position.x = c(192.0);b.position.y = c(112.0);b.clearProtected = 1;}}}
  else{if(stage.frame==61){effect({{0,0,255}});mark();}else if(stage.frame==101){enemy().behavior = 97;enemy().parameters.counters[0] = 0;enemy().parameters.values[0] = 0;enemy().parameters.values[1] = 0;}}break;}
 case 9:{if(stage.frame==1){switch(stage.difficulty){case 0:copy_name(context.spell_name,name_6c6400);break;case 1:copy_name(context.spell_name,name_6c641c);break;case 2:copy_name(context.spell_name,name_6c6438);break;case 3:copy_name(context.spell_name,name_6c6458);break;}services.configure_phase(1,49,extra.boss_hp_multiplier*8000u,79);}else if(stage.frame==61){effect({{255,255,255}});mark();}else if(stage.frame==101){enemy().behavior = 98;enemy().parameters.counters[0] = 0;enemy().parameters.counters[1] = 0;}break;}

 case 11:{
  const auto gt=[&](Number a,Number b){const auto d=m.sub(a,b);return !d.negative&&d.mantissa!=0;};
  const auto lt=[&](Number a,Number b){return gt(b,a);};
  auto& central=projectiles.secondary[10];
  const auto central_init=[&](bool reversed_flags){central.active = 1;central.position.x = enemy().position.x;central.position.y = enemy().position.y;central.radius = 0;central.targetRadius = c(64.0);central.behavior = 80;if(reversed_flags){central.phase = 0;central.touching = 0;}else{central.touching = 0;central.phase = 0;}central.color[0] = 0x3ff0000000000000ull;central.color[1] = 0x3ff0000000000000ull;central.color[2] = 0x3ff0000000000000ull;};
  const auto center_radius=[&](){const auto dx=m.store(m.sub(m.c(192.0),m.q(player.position.x))),dy=m.store(m.sub(m.c(224.0),m.q(player.position.y)));const auto sum=m.store(m.add(m.mul(m.q(dx),m.q(dx)),m.mul(m.q(dy),m.q(dy))));const auto root=finite_square_root(sum,bits);central.targetRadius = m.store(m.mul(m.div(root,m.c(150.0)),m.c(64.0)));};
  const auto rain=[&](){if(frame()>=181&&remainder(stage.frame,12)==0){const auto index=allocate_projectile(projectiles,{21,0,{{255,255,255}},1,128,0,40});if(index!=-1){auto& b=bullet(static_cast<std::uint32_t>(index));const auto x=rnd(4440.0);b.position.x = m.store(m.add(m.div(x,m.c(10.0)),m.c(-30.0)));b.position.y = c(456.0);const auto angle=m.store(m.mul(rnd(6283.0),m.c(0.001)));const auto cosine=math.cosine(angle);b.velocity.x = m.store(m.add(cosine,cosine));const auto speed=rnd(300.0);b.velocity.y = m.store(m.sub(m.c(-0.4),m.div(speed,m.c(200.0))));b.behavior = 86;b.contactDisabled = 1;}}};
  const auto limit_angle=[&](bool next){const auto value=real(next?std::array<std::uint64_t,6>{{c(2.0),c(4.0),c(8.0),c(8.0),0,0}}:std::array<std::uint64_t,6>{{0x3ff0000000000000ull,c(2.0),c(4.0),c(4.0),0,0}});real_slot(2)=m.store(m.mul(m.q(value),m.c(angle::pi)));};
  const auto slow=[&](){real_slot(1)=m.store(m.mul(m.q(real_slot(1)),m.q(real_slot(10))));real_slot(10)=m.store(m.sub(m.q(real_slot(10)),m.c(0.0008)));};
  if(stage.frame==1){switch(stage.difficulty){case 0:copy_name(context.spell_name,name_6c6474);break;case 1:copy_name(context.spell_name,name_6c6488);break;case 2:copy_name(context.spell_name,name_6c64a4);break;case 3:copy_name(context.spell_name,name_6c64c0);break;}const auto hp=pick({{20000,0,0,0,0,0}});const auto seconds=pick({{60,44,57,60,0,0}});services.configure_phase(1,seconds,hp,83);enemy().behavior = 0;}
  if(stage.difficulty==0){
   if(stage.frame==61){enemy().position.x = c(192.0);enemy().position.y = c(224.0);central.active = 1;projectiles.sound_triggers[18]=1;central.position.x = enemy().position.x;central.position.y = enemy().position.y;central.radius = 0;central.targetRadius = c(64.0);central.behavior = 80;central.phase = 0;central.touching = 0;central.color[0] = 0x3ff0000000000000ull;central.color[1] = 0x3ff0000000000000ull;central.color[2] = 0x3ff0000000000000ull;stage.integers[0]=0;real_slot(0)=0;real_slot(1)=0;real_slot(2)=0;real_slot(3)=0;enemy().animation = 4;enemy().animationTicks = 0;enemy().animationFrame = 0;}
   else if(frame()>=181){rain();const auto state=stage.integers[0];if(state<=2){real_slot(0)=m.store(m.add(m.q(real_slot(0)),m.q(real_slot(1))));
     if(state==0){if(gt(m.c(0.019),m.q(real_slot(1))))real_slot(1)=m.store(m.add(m.q(real_slot(1)),m.c(0.0001)));}
     else if(state==1){if(lt(m.c(-0.021),m.q(real_slot(1))))real_slot(1)=m.store(m.sub(m.q(real_slot(1)),m.c(0.0003)));}
     else if(gt(m.c(0.023),m.q(real_slot(1))))real_slot(1)=m.store(m.add(m.q(real_slot(1)),m.c(0.0004)));
     real_slot(2)=m.store(m.add(m.q(real_slot(2)),m.q(real_slot(3))));
     if(gt(m.c(state==0?0.004:state==1?0.005:0.006),m.q(real_slot(3))))real_slot(3)=m.store(m.add(m.q(real_slot(3)),m.c(state==0?4e-05:state==1?5e-05:6e-05)));
     const auto cosine=math.cosine(real_slot(2));const auto radius=m.store(m.mul(cosine,m.c(150.0)));
     for(unsigned i=0;i<8;++i){auto& item=projectiles.secondary[i];auto a=m.store(m.add(m.q(item.values[0]),m.q(real_slot(0))));auto co=math.cosine(a);item.position.x = m.store(m.add(m.mul(co,m.q(radius)),m.c(192.0)));a=m.store(m.add(m.q(item.values[0]),m.q(real_slot(0))));auto si=math.sine(a);item.position.y = m.store(m.add(m.mul(si,m.q(radius)),m.c(224.0)));auto absolute=stage5_boss_timeline_absolute(radius);item.radius = m.store(m.add(m.mul(m.sub(m.c(150.0),m.q(absolute)),m.c(0.07)),m.c(48.0)));}
     center_radius();if(state<2&&signed_word(enemy().hp)<=(state==0?14000:7000)){stage.integers[0]=state+1;real_slot(3)=0;bg[10]=state==0?0:0x3ff0000000000000ull;bg[11]=state==0?0x3ff0000000000000ull:0;bg[12]=0;projectiles.sound_triggers[18]=1;}
    }}
  }else{
   rain();
   if(stage.frame==61){enemy().position.x = c(192.0);enemy().position.y = c(224.0);enemy().parameters.values[0] = 0;enemy().parameters.values[1] = c(30.0);central.active = 1;projectiles.sound_triggers[18]=1;central.position.x = enemy().position.x;central.position.y = enemy().position.y;central.radius = 0;central.targetRadius = c(64.0);central.behavior = 80;central.touching = 0;central.phase = 0;central.color[0] = 0x3ff0000000000000ull;central.color[1] = 0x3ff0000000000000ull;central.color[2] = 0x3ff0000000000000ull;}
   else if(frame()>=101&&frame()<=360){const auto sine=math.sine(enemy().parameters.values[0]);put(enemy().position.x,m.add(m.mul(sine,q(enemy().parameters.values[1])),m.c(192.0)));put(enemy().position.y,m.sub(q(enemy().position.y),m.c(2.4)));put(enemy().parameters.values[0],m.add(q(enemy().parameters.values[0]),m.c(0.05)));put(enemy().parameters.values[1],m.add(q(enemy().parameters.values[1]),m.c(0.05)));central.position.x = enemy().position.x;central.position.y = enemy().position.y;if(stage.frame==360){enemy().position.x = c(90000.0);central.active = 0;stage.integers[0]=0;real_slot(0)=0;real_slot(1)=0;limit_angle(false);real_slot(3)=real({{c(0.025),c(0.031),c(0.034),c(0.037),0,0}});real_slot(10)=c(0.99);}}
   else if(frame()>=361){const auto state=stage.integers[0];
    if(state==0||state==1){real_slot(0)=m.store(m.add(m.q(real_slot(0)),m.q(real_slot(1))));if(gt(m.q(real_slot(3)),m.q(real_slot(1))))real_slot(1)=m.store(m.add(m.q(real_slot(1)),m.c(0.0003)));
     if(!gt(m.q(real_slot(2)),m.q(real_slot(0)))){stage.integers[0]=state+1;real_slot(0)=0;real_slot(1)=0;limit_angle(state==1);real_slot(3)=real(state==0?std::array<std::uint64_t,6>{{c(0.025),c(0.031),c(0.034),c(0.041),0,0}}:std::array<std::uint64_t,6>{{c(0.025),c(0.029),c(0.032),c(0.036),0,0}});
      if(state==1){real_slot(4)=c(150.0);real_slot(5)=c(48.0);real_slot(6)=real({{c(0.021),c(0.021),c(0.015),c(0.024),0,0}});real_slot(7)=real({{c(0.14),c(0.14),c(0.08),c(0.11),0,0}});}real_slot(10)=c(0.99);if(state==1){bg[10]=0;bg[11]=0x3ff0000000000000ull;bg[12]=0;projectiles.sound_triggers[18]=1;}}
     else if(!gt(m.sub(m.q(real_slot(2)),m.c(angle::halfPi)),m.q(real_slot(0))))slow();
     for(unsigned i=0;i<8;++i){auto& item=projectiles.secondary[i];const auto angle=m.store(m.add(m.q(item.values[0]),m.q(real_slot(0))));if(state==0){auto sine=math.sine(angle);item.position.y = m.store(m.add(m.mul(sine,m.c(150.0)),m.c(224.0)));}else{auto cosine=math.cosine(angle);item.position.x = m.store(m.add(m.mul(cosine,m.c(150.0)),m.c(192.0)));}}
    }else if(state==2){real_slot(0)=m.store(m.sub(m.q(real_slot(0)),m.q(real_slot(1))));if(gt(m.q(real_slot(3)),m.q(real_slot(1))))real_slot(1)=m.store(m.add(m.q(real_slot(1)),m.c(0.0003)));real_slot(4)=m.store(m.sub(m.q(real_slot(4)),m.q(real_slot(7))));real_slot(5)=m.store(m.sub(m.q(real_slot(5)),m.q(real_slot(6))));auto negative=m.q(real_slot(2));negative.negative=!negative.negative;
     if(!lt(negative,m.q(real_slot(0)))){stage.integers[0]=3;real_slot(0)=0;real_slot(1)=0;real_slot(3)=real({{c(0.025),c(0.025),c(0.027),c(0.031),0,0}});bg[10]=0x3ff0000000000000ull;bg[11]=0;bg[12]=0;projectiles.sound_triggers[18]=1;enemy().position.x = c(192.0);enemy().position.y = c(224.0);enemy().animation = 4;enemy().animationTicks = 0;enemy().animationFrame = 0;presentation.spell_ring_reals[0]=c(192.0);presentation.spell_ring_reals[1]=c(-70.0);allocation.opacity=0;central_init(false);}
     else if(!lt(m.add(negative,m.c(angle::halfPi)),m.q(real_slot(0))))slow();
     for(unsigned i=0;i<8;++i){auto& item=projectiles.secondary[i];auto angle=m.store(m.add(m.div(m.q(real_slot(0)),m.c(2.0)),m.q(item.values[0])));auto cosine=math.cosine(angle);item.position.x = m.store(m.add(m.mul(cosine,m.q(real_slot(4))),m.c(192.0)));angle=m.store(m.add(m.q(item.values[0]),m.q(real_slot(0))));auto sine=math.sine(angle);item.position.y = m.store(m.add(m.mul(sine,m.q(real_slot(4))),m.c(224.0)));item.radius = real_slot(5);}
    }else if(state==3){real_slot(0)=m.store(m.add(m.q(real_slot(0)),m.q(real_slot(1))));if(gt(m.q(real_slot(3)),m.q(real_slot(1))))real_slot(1)=m.store(m.add(m.q(real_slot(1)),m.c(0.0003)));else{if(gt(m.c(150.0),m.q(real_slot(4))))real_slot(4)=m.store(m.add(m.q(real_slot(4)),m.c(0.11)));if(gt(m.c(48.0),m.q(real_slot(5))))real_slot(5)=m.store(m.add(m.q(real_slot(5)),m.c(0.025)));}
     for(unsigned i=0;i<8;++i){auto& item=projectiles.secondary[i];auto angle=m.store(m.add(m.q(item.values[0]),m.q(real_slot(0))));auto cosine=math.cosine(angle);item.position.x = m.store(m.add(m.mul(cosine,m.q(real_slot(4))),m.c(192.0)));angle=m.store(m.add(m.q(item.values[0]),m.q(real_slot(0))));auto sine=math.sine(angle);item.position.y = m.store(m.add(m.mul(sine,m.q(real_slot(4))),m.c(224.0)));item.radius = real_slot(5);}center_radius();if(signed_word(allocation.opacity)<=254)++allocation.opacity;
    }
   }
  }break;}


 case 12:if(stage.frame==32)services.retire_boss(0);else if(stage.frame==196)services.dialog(11);break;
 case 13:if(stage.frame==1)services.award_stage_clear();else if(stage.frame==200){++stage.index;stage.part=0;stage.subphase=0;stage.frame=0;services.change_stage_resources(stage.index);}break;
 default:break;
 }
}
}
