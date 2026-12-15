// 原660CD0..669CD3完整关底时间轴，结局跨场景显示由外层原顺序调用。
#pragma once
#include "core/math/CrtSse2Trig.hpp"
#include "simulation/math/Angles.hpp"
#include "simulation/player/PlayerState.hpp"
#include "core/stages/Stage1Timeline.hpp"
#include "core/stages/Stage6BossTimelineServices.hpp"
#include "core/stages/Stage6BossTimelineArithmetic.hpp"
#include "core/stages/Stage6BossTimelineColoredEffect.hpp"
#include "core/stages/Stage6BossTimelineEmitter.hpp"
#include "core/stages/Stage6RuntimeContext.hpp"
#include "core/stages/Stage3BossTimelineContext.hpp"
#include "core/stages/StagePatternContext.hpp"
#include "core/stages/StageResourceContext.hpp"
#include "core/entities/BossPhaseContext.hpp"
#include "core/entities/BossAllocationContext.hpp"
#include "core/entities/EnemyDamage.hpp"
#include "core/entities/EnemyDeathContext.hpp"
#include "core/player/ItemPool.hpp"
#include "core/player/PlayerShotHit.hpp"
#include "core/math/BinaryFloat32.hpp"
#include "core/stages/Stage5BossTimelineSecondaryContact.hpp"
#include "core/stages/Stage6Float3Rotation.hpp"
namespace kaikeidou {
inline void stage6_boss_segment(StageState& stage,EnemyPool& enemies,ProjectilePools& projectiles,EffectPool& effects,ItemPool& items,
 const PlayerState& player,BossPhaseContext& phase,BossAllocationContext& allocation,EnemyDamageContext& protection,
 BossStageContext& context,StagePatternContext& extra,Stage3BossTimelineContext& extended,Stage6RuntimeContext& runtime,
 StageResourceContext& background,const std::uint32_t& character,Random& random,RandomPrecision precision,GameMath& math,Stage6BossTimelineServices& services){
 using namespace stage6_boss_timeline_detail;using Number=binary_float::Number;const auto bits=static_cast<unsigned>(precision);const Arithmetic m{bits};auto boss=phase.boss_index;
 const auto enemy_at=[&](std::uint32_t slot)->Enemy&{return slot==0xffffffffu?context.enemy_prefix:enemies.enemies.at(slot);};const auto enemy=[&]()->Enemy&{return enemy_at(boss);};
 const auto c=[](double value){return crt_sse2::bits(value);};const auto frame=[&](){return signed_word(stage.frame);};
 const auto integer=[&](unsigned i)->std::uint32_t&{if(i<5)return stage.integers[i];if(i==5)return stage.pattern_integer_5;return extra.integers_6_to_19.at(i-6);};
 const auto real_slot=[&](unsigned i)->std::uint64_t&{if(i<2)return stage.reals[i];if(i<4)return context.extra_reals[i-2];if(i==4)return extra.real_4;if(i<10)return extended.reals_5_to_9[i-5];if(i<20)return extra.reals_10_to_19[i-10];return extended.reals_20_to_29.at(i-20);};
 const auto pick=[&](std::array<std::uint32_t,6> values){return stage6_boss_timeline_pick_integer(stage.difficulty,values);};const auto real=[&](std::array<std::uint64_t,6> values){return stage6_boss_timeline_pick_real(stage.difficulty,values);};const auto who=[&](std::array<std::uint32_t,3> values){return stage6_boss_timeline_pick_character(character,values);};
 const auto q=[&](std::uint64_t offset){return m.q(offset);};const auto put=[&](std::uint64_t& offset,Number value){offset = m.store(value);};
 const auto rnd=[&](double maximum){return random.real_number(c(maximum),precision);};const auto rndi=[&](std::uint32_t maximum){return random.integer_bits(maximum,precision,true);};
 const auto convert=[&](Number value){if(value.exponent>31)return 0x80000000u;const auto stored=m.q(m.store(value));return stored.exponent>=31?0x80000000u:binary_float::truncate(stored);};
 ProjectileLinks links(projectiles);
    const auto bullet=[&](std::uint32_t index) -> Projectile& {return links[index];};
 const auto effect_at=[&](std::uint32_t index)->Effect&{return index==0xffffffffu?runtime.effect_prefix:effects.effects.at(index);};
 const auto mark=[&](){enemy().animation = 3;enemy().animationTicks = 0;enemy().animationFrame = 0;};
 const auto move=[&](double y){enemy().behavior = 14;enemy().parameters.values[0] = c(192.0);enemy().parameters.values[1] = c(y);};
 const auto effect=[&](std::array<std::uint32_t,3> color){const auto y=enemy().position.y,x=enemy().position.x;const auto packed=services.color(color[0],color[1],color[2]);return allocate_effect(effects,projectiles.sound_triggers,{12,packed,x,y});};
 const auto colored=[&](std::uint32_t color,std::uint32_t hp,std::uint32_t behavior,std::uint64_t x,std::uint64_t y){return stage6_boss_colored_effect(effects,runtime.effect_prefix,projectiles.sound_triggers,14,color,hp,behavior,x,y,services);};
 const auto from_effect=[&](std::uint32_t index,std::uint32_t effect_index){auto& target=enemy_at(index);auto& source=effect_at(effect_index);target.kind = source.enemyKind;target.maxHp = source.enemyHp;target.hp = target.maxHp;target.behavior = source.enemyBehavior;target.position.x = source.position.x;target.position.y = source.position.y;};
 const auto emit=[&](ProjectileAllocation request,std::uint64_t x,std::uint64_t y,std::uint32_t count,std::uint64_t spacing,std::uint64_t speed,std::uint64_t angle,std::uint32_t absolute,std::uint32_t configuration){stage6_boss_timeline_emit(projectiles,{request,x,y,count,spacing,speed,angle,absolute,configuration},player,stage,random,precision,math);};
 switch(stage.subphase){
 case 0:stage6_boss_timeline_ease_real(background.reals[4],c(150.0),c(60.0),bits);if(stage.frame==300)services.dialog(12);(void)random.real_number(0,precision);break;
 case 1:if(stage.frame==1){move(80.0);services.begin_boss_effect();}else if(stage.frame==81){enemy().position.x = c(192.0);enemy().position.y = c(80.0);integer(0)=0;integer(1)=120;integer(2)=pick({{11,7,9,7,0,0}});integer(4)=pick({{13,11,11,11,0,0}});integer(3)=pick({{220,210,200,190,0,0}});real_slot(0)=real({{c(2.0),c(2.3),c(2.5),c(2.6),0,0}});services.configure_phase(0,40,extra.boss_hp_multiplier*15000u,0xfffffff6u);enemy().behavior = 109u+(signed_word(stage.difficulty)>1?1u:0u);enemy().parameters.counters[0] = 1;}break;

 case 3:{
  const auto ribbon=[&](std::uint32_t direction,double divisor,double factor,double angle,bool red){const auto index=allocate_projectile(projectiles,{18,0,red?std::array<std::uint32_t,3>{{255,0,0}}:std::array<std::uint32_t,3>{{0,0,255}},2,255,0,41});if(index==-1)return;auto& b=bullet(static_cast<std::uint32_t>(index));b.counters[0] = direction;b.values[0] = m.store(m.sub(m.c(224.0),q(enemy().position.y)));b.values[1] = c(divisor);b.values[2] = 0;const auto value=real({{c(0.7),c(0.8),0x3ff0000000000000ull,0x3ff0000000000000ull,0,0}});b.values[3] = m.store(m.mul(m.q(value),m.c(factor)));b.values[4] = c(angle);b.position.x = enemy().position.x;b.position.y = enemy().position.y;b.behavior = 94;b.clearProtected = 1;};
  if(stage.frame==1){enemy().behavior = 14;enemy().parameters.values[0] = c(192.0);enemy().parameters.values[1] = m.store(m.i(pick({{100,100,100,224,0,0}})));}
  else if(stage.frame==81){enemy().position.x = c(192.0);enemy().position.y = m.store(m.i(pick({{100,100,100,224,0,0}})));integer(0)=0;integer(1)=120;integer(2)=pick({{15,13,7,7,0,0}});integer(3)=pick({{19,15,13,13,0,0}});real_slot(0)=real({{c(2.0),c(2.3),c(2.7),c(2.7),0,0}});services.configure_phase(0,45,extra.boss_hp_multiplier*15000u,0xfffffff6u);}
  else if(stage.frame==100){effect({{0,0,255}});mark();}
  else if(stage.frame==140){if(stage.difficulty==3){ribbon(1,190.0,0.021,0.0,false);ribbon(1,190.0,0.021,angle::pi,false);}else ribbon(1,190.0,0.021,-angle::halfPi,false);enemy().animation = 0;}
  else if(stage.frame==200)enemy().parameters.values[1] = c(100.0);
  else if(stage.frame==360){effect({{255,0,0}});mark();}
  else if(stage.frame==400){ribbon(0xffffffffu,90.0,-0.033,-angle::halfPi,true);enemy().animation = 0;}break;}
 case 5:{
  if(stage.frame==1)move(224.0);
  else if(stage.frame==81){enemy().position.x = c(192.0);enemy().position.y = c(224.0);integer(2)=pick({{7,5,3,3,0,0}});integer(3)=pick({{8,7,5,4,0,0}});integer(4)=1;integer(5)=pick({{23,25,27,29,0,0}});real_slot(0)=c(2.8);real_slot(1)=real({{c(0.942),c(0.942),c(0.942),c(0.942),0,0}});services.configure_phase(0,60,extra.boss_hp_multiplier*18000u,0xfffffff6u);}
  if(frame()>=90){if(remainder(stage.frame,300)==90){integer(0)=340;integer(1)=integer(0)+60u;integer(4)=1u-integer(4);effect(integer(4)==0?std::array<std::uint32_t,3>{{0,0,255}}:std::array<std::uint32_t,3>{{255,0,0}});mark();}
   else if(remainder(stage.frame,300)==130){const bool vertical=integer(4)!=0;for(unsigned side=0;side<2;++side){const auto index=allocate_projectile(projectiles,{18,0,vertical?std::array<std::uint32_t,3>{{255,0,0}}:std::array<std::uint32_t,3>{{0,0,255}},2,255,0,41});if(index==-1)continue;auto& b=bullet(static_cast<std::uint32_t>(index));b.counters[0] = vertical?1u:0u;b.values[0] = c(vertical?192.0:side==0?292.0:92.0);b.values[1] = c(vertical?(side==0?324.0:124.0):224.0);b.values[2] = m.store(m.mul(rnd(6283.0),m.c(0.001)));const auto sign=rndi(1);const auto value=m.mul(rnd(100.0),m.c(0.0005));const auto turn=m.store(sign?m.add(value,m.c(0.111)):m.sub(m.c(-0.111),value));b.values[3] = turn;if(vertical)b.values[4] = m.store(m.mul(m.q(real_slot(0)),m.c(side==0?1.18:0.83)));else b.values[4] = real_slot(0);b.position.x = enemy().position.x;b.position.y = enemy().position.y;b.behavior = 95;b.clearProtected = 1;}enemy().animation = 0;}
   --integer(0);--integer(1);
  }break;}
 case 7:{
  if(stage.frame==1)move(130.0);
  else if(stage.frame==81){enemy().position.x = c(192.0);enemy().position.y = c(130.0);integer(0)=0;integer(1)=140;integer(2)=pick({{15,15,9,7,0,0}});integer(3)=pick({{19,19,13,11,0,0}});real_slot(0)=real({{c(2.3),c(2.6),c(3.4),c(3.6),0,0}});real_slot(1)=c(4.7123889803847);real_slot(2)=0;real_slot(3)=0;services.configure_phase(0,60,extra.boss_hp_multiplier*13000u,0xfffffff6u);}
  else if(stage.frame==90){effect({{0,0,255}});mark();}
  else if(stage.frame==120)effect({{255,0,0}});
  else if(stage.frame==160){for(unsigned side=0;side<2;++side){const auto index=allocate_projectile(projectiles,{18,0,side==0?std::array<std::uint32_t,3>{{0,0,255}}:std::array<std::uint32_t,3>{{255,0,0}},2,255,0,41});if(index==-1)continue;auto& b=bullet(static_cast<std::uint32_t>(index));b.counters[0] = side==0?1u:0xffffffffu;b.values[0] = c(-angle::halfPi);b.values[1] = side==0?0:c(angle::pi);b.position.x = enemy().position.x;b.position.y = enemy().position.y;b.behavior = 97;b.clearProtected = 1;}enemy().animation = 0;}
  else if(stage.frame==350){effect({{0,255,0}});mark();}
  else if(stage.frame==390){const auto index=allocate_projectile(projectiles,{18,0,{{0,255,0}},2,255,0,41});if(index!=-1){auto& b=bullet(static_cast<std::uint32_t>(index));b.position.x = enemy().position.x;b.position.y = enemy().position.y;b.behavior = 98;b.values[0] = c(-angle::halfPi);b.clearProtected = 1;}enemy().animation = 0;}
  if(frame()>=170){auto cosine=math.cosine(real_slot(2));const auto base=m.store(m.sub(m.c(0.015),m.mul(cosine,m.c(0.002))));cosine=math.cosine(real_slot(3));real_slot(1)=m.store(m.add(m.sub(m.q(base),m.mul(cosine,m.c(0.0015))),m.q(real_slot(1))));real_slot(2)=m.store(m.add(m.q(real_slot(2)),m.c(0.025)));real_slot(3)=m.store(m.add(m.q(real_slot(3)),m.c(0.009)));}break;}

 case 2:{
  if(stage.frame==1){enemy().behavior = 17;enemy().parameters.values[0] = c(192.0);enemy().parameters.values[1] = c(120.0);enemy().parameters.values[2] = c(40.0);enemy().parameters.values[3] = c(40.0);}
  else if(stage.frame==100){switch(stage.difficulty){case 0:copy_name(context.spell_name,name_6c5fc8);break;case 1:copy_name(context.spell_name,name_6c5fe4);break;case 2:copy_name(context.spell_name,name_6c6000);break;case 3:copy_name(context.spell_name,name_b410be,2);break;}services.configure_phase(1,60,extra.boss_hp_multiplier*13000u,94);integer(0)=pick({{16,14,12,10,0,0}});integer(1)=pick({{6,8,10,12,0,0}});real_slot(0)=m.store(m.i(pick({{260,280,300,320,0,0}})));real_slot(1)=real({{c(2.7),c(3.0),c(3.3),c(3.4),0,0}});}
  else if(stage.frame==160){effect({{255,255,255}});mark();}
  if(frame()>=200){if(stage.frame==200)enemy().animation = 0;
   if(remainder(stage.frame,integer(0))==0){std::uint64_t x,y;for(;;){x=m.store(rnd(384.0));y=m.store(random.real_number(real_slot(0),precision));const auto dx=m.store(m.sub(m.q(player.position.x),m.q(x))),dy=m.store(m.sub(m.q(player.position.y),m.q(y)));const auto squared=m.store(m.add(m.mul(m.q(dx),m.q(dx)),m.mul(m.q(dy),m.q(dy))));if(greater(finite_square_root(squared,bits),m.c(140.0)))break;}
    const auto color=rndi(4u+(signed_word(stage.difficulty)>2?1u:0u));const auto effect_index=static_cast<std::uint32_t>(colored(color,color==5?200u:30u,111,x,y));const auto index=static_cast<std::uint32_t>(allocate_enemy(enemies));if(index!=0xffffffffu)from_effect(index,effect_index);
    const auto selected=enemy_at(index).kind-100u;if(selected<=5){constexpr std::array<std::array<std::uint32_t,3>,6> colors{{{{255,0,0}},{{0,0,255}},{{0,255,0}},{{0,255,255}},{{255,255,0}},{{255,0,255}}}};const auto spacing=m.divide_integer_bits(m.c(angle::twoPi),integer(1));const auto count=integer(1);const auto origin_y=enemy_at(index).position.y,origin_x=enemy_at(index).position.x;emit({15,1,colors[selected],0,255,0,41},origin_x,origin_y,count,spacing,c(3.5),0,0,2);}
    if(signed_word(stage.difficulty)>=2){const auto angle=m.store(m.add(m.mul(rnd(120.0),m.c(0.001)),m.c(1.5107963267949)));const auto speed=m.store(m.add(m.mul(rnd(200.0),m.c(0.001)),m.c(1.8)));const auto origin_y=m.store(m.sub(m.c(-16.0),m.mul(rnd(400.0),m.c(0.01))));const auto origin_x=m.store(m.add(m.mul(rnd(4240.0),m.c(0.1)),m.c(-20.0)));emit({4,2,{{255,255,255}},0,255,0,41},origin_x,origin_y,1,0,speed,angle,1,0);}
   }
   if(remainder(stage.frame,480)==190){enemy().parameters.values[0] = player.position.x;const auto value=rnd(600.0);put(enemy().parameters.values[1],m.add(m.mul(value,m.c(0.1)),m.c(90.0)));if(greater(m.c(120.0),q(enemy().parameters.values[0])))enemy().parameters.values[0] = c(120.0);else if(greater(q(enemy().parameters.values[0]),m.c(264.0)))enemy().parameters.values[0] = c(264.0);const auto offset=rnd(20.0);put(enemy().parameters.values[0],m.add(m.add(offset,m.c(-10.0)),q(enemy().parameters.values[0])));}
  }break;}

 case 4:{
  if(stage.frame==1){move(100.0);integer(9)=stage.frame;}
  else if(stage.frame==100){switch(stage.difficulty){case 0:copy_name(context.spell_name,name_6c602c);break;case 1:copy_name(context.spell_name,name_6c6044);break;case 2:copy_name(context.spell_name,name_6c605c);break;case 3:copy_name(context.spell_name,name_6c6074);break;}services.configure_phase(1,60,extra.boss_hp_multiplier*14000u,98);integer(0)=0;integer(1)=pick({{15,20,20,25,0,0}});integer(2)=pick({{9,15,10,12,0,0}});}
  if(frame()>=200){const bool high=signed_word(stage.difficulty)>1;const auto cycle=remainder(integer(9),high?600u:400u);
   if(integer(0)==0){if(cycle==200||(player_shot_hit_detail::count_visible(enemies)==1&&player.bombTicks==0)){integer(0)=1;effect({{255,255,255}});integer(9)=200;mark();}}
   else{const auto old_counter=integer(0)++;if(old_counter==40){integer(0)=0;const auto y=enemy().position.y,x=enemy().position.x;const auto effect_index=static_cast<std::uint32_t>(colored(1,high?100u:120u,112,x,y));
     for(std::uint32_t i=0;signed_word(i)<=signed_word(integer(1));++i){const auto angle=m.store(m.mul(rnd(6283.0),m.c(0.001)));const auto speed=m.store(m.add(m.mul(rnd(100.0),m.c(0.01)),m.c(1.2)));const auto index=static_cast<std::uint32_t>(allocate_enemy(enemies));if(index==0xffffffffu)continue;auto& child=enemy_at(index);
      if(high)from_effect(index,effect_index);else{child.kind = i==0?105u:static_cast<std::uint32_t>(remainder(i,5))+100u;child.maxHp = i==0?(1000u+(stage.difficulty!=0?200u:0u)):(80u+(stage.difficulty!=0?10u:0u));child.hp = child.maxHp;child.behavior = 112;child.age = 1000;child.position.x = effect_at(effect_index).position.x;child.position.y = effect_at(effect_index).position.y;}
      const auto cosine=math.cosine(angle);child.velocity.x = m.store(m.mul(cosine,m.q(speed)));const auto sine=math.sine(angle);child.velocity.y = m.store(m.mul(sine,m.q(speed)));child.parameters.counters[0] = high?90u:60u;
     }
     const auto shoot=[&](std::array<std::uint32_t,3> color,double spacingStep,double initialSpeed){const auto spacing=m.divide_integer_bits(m.c(spacingStep),integer(2));const auto count=integer(2);const auto origin_y=enemy_at(phase.boss_index).position.y,origin_x=enemy_at(phase.boss_index).position.x;emit({11,0,color,0,255,0,41},origin_x,origin_y,count,spacing,c(initialSpeed),0,0,0);};
     if(high)shoot({{0,0,255}},-2.5,0.15);shoot({{32,32,255}},2.5,0.3);if(high)shoot({{64,64,255}},-2.5,0.45);enemy().animation = 0;
   }}
  }++integer(9);break;}

 case 6:{
  if(stage.frame==1)move(60.0);
  else if(stage.frame==100){switch(stage.difficulty){case 0:copy_name(context.spell_name,name_6c608c);break;case 1:copy_name(context.spell_name,name_6c60ac);break;case 2:copy_name(context.spell_name,name_6c60cc);break;case 3:copy_name(context.spell_name,name_6c60f0);break;}services.configure_phase(1,60,extra.boss_hp_multiplier*16000u,102);real_slot(0)=0x3ff0000000000000ull;real_slot(1)=0;}
  else if(stage.frame==160){effect({{0,0,255}});mark();}
  if(frame()>=200){const auto mode=stage.difficulty;real_slot(0)=m.store(m.add(m.q(real_slot(0)),m.c(mode<=1?0.006:0.01)));if(mode>2)real_slot(1)=m.store(m.add(m.q(real_slot(1)),m.c(0.007)));
   auto angle=m.store(m.sub(m.q(real_slot(0)),m.c(1.0)));auto sine=math.sine(angle);put(enemy().position.x,m.add(m.mul(sine,m.c(mode<=1?120.0:80.0)),m.c(192.0)));angle=m.store(m.mul(m.sub(m.q(real_slot(0)),m.c(1.0)),m.c(2.3)));sine=math.sine(angle);put(enemy().position.y,m.add(m.mul(sine,m.c(20.0)),m.c(60.0)));
   if(mode<=1){if(remainder(stage.frame,100)==0){if(mode==0){const auto y=enemy().position.y,x=enemy().position.x;emit({11,2,{{220,0,255}},0,255,1,41},x,y,7,c(0.2),c(2.0),0,0,0);}else{const auto dx=m.store(m.sub(m.q(player.position.x),q(enemy().position.x))),dy=m.store(m.sub(m.q(player.position.y),q(enemy().position.y)));const auto aim=m.store(math.atan2(dy,dx));const auto y=enemy().position.y,x=enemy().position.x;emit({11,2,{{220,0,255}},0,255,1,41},x,y,1,0,c(2.2),aim,1,0);
     constexpr std::array<std::array<double,2>,3> radii{{{{28.0,32.0}},{{56.0,64.0}},{{84.0,96.0}}}};
     for(auto radii_pair:radii)for(unsigned side=0;side<2;++side){auto offset=m.store(side==0?m.add(m.q(aim),m.c(angle::halfPi)):m.sub(m.q(aim),m.c(angle::halfPi)));const auto si=math.sine(offset);const auto origin_y=m.store(m.add(m.mul(si,m.c(radii_pair[0])),q(enemy().position.y)));offset=m.store(side==0?m.add(m.q(aim),m.c(angle::halfPi)):m.sub(m.q(aim),m.c(angle::halfPi)));const auto co=math.cosine(offset);const auto origin_x=m.store(m.add(m.mul(co,m.c(radii_pair[1])),q(enemy().position.x)));emit({11,2,{{220,0,255}},0,255,1,41},origin_x,origin_y,1,0,c(2.2),aim,1,0);}
    }}}
   else if(remainder(stage.frame,mode==2?16u:8u)==0){const auto y=m.store(m.sub(q(enemy().position.y),m.c(8.0))),x=m.store(m.sub(q(enemy().position.x),m.c(6.0)));emit({10,2,{{0,220,0}},0,255,1,41},x,y,1,0,c(1.4),0,0,0);}
   if(remainder(stage.frame,60)==0){
    const auto spawn_child=[&](std::uint32_t behavior,std::uint32_t hp,double originX,double originY,unsigned phase_real,double amplitude,double center,double displacement,bool minus,double target_y,double divisor,std::uint32_t grid){boss=static_cast<std::uint32_t>(allocate_enemy(enemies));if(boss==0xffffffffu)return;enemy().kind = rndi(4)+100u;enemy().maxHp = hp;enemy().hp = hp;enemy().behavior = behavior;enemy().position.x = c(originX);enemy().position.y = c(originY);const auto wave=math.sine(real_slot(phase_real));auto target=m.add(m.mul(wave,m.c(amplitude)),m.c(center));if(displacement)target=minus?m.sub(target,m.c(displacement)):m.add(target,m.c(displacement));put(enemy().parameters.values[0],target);enemy().parameters.values[1] = c(target_y);enemy().parameters.values[2] = c(divisor);enemy().parameters.counters[0] = grid;enemy().age = rndi(grid-1u);};
    if(mode<=1){const auto amplitude=mode==0?90.0:100.0,displacement=mode==0?45.0:40.0,divisor=mode==0?65.0:80.0;const auto grid=mode==0?8u:7u;spawn_child(113,500,12.0,-30.0,0,amplitude,192.0,displacement,true,20.0,divisor,grid);spawn_child(113,500,372.0,-30.0,0,amplitude,192.0,displacement,false,20.0,divisor,grid);}
    else{const auto target=mode==2?60.0:70.0,divisor=mode==2?190.0:250.0;const auto grid=mode==2?12u:25u;spawn_child(113,500,6.0,-30.0,0,60.0,192.0,0.0,false,target,divisor,grid);spawn_child(113,500,378.0,-30.0,0,60.0,192.0,0.0,false,target,divisor,grid);if(mode!=2){spawn_child(114,100,414.0,10.0,1,60.0,224.0,0.0,false,70.0,250.0,25);spawn_child(114,100,414.0,440.0,1,60.0,224.0,0.0,false,70.0,250.0,25);}}
   }enemy().animation = 0;
  }break;}

 case 9:{

  if(character==0){
   if(stage.frame==70){switch(stage.difficulty){case 0:copy_name(context.spell_name,name_6c6108);break;case 1:copy_name(context.spell_name,name_6c6120);break;case 2:copy_name(context.spell_name,name_6c6138);break;case 3:copy_name(context.spell_name,name_6c6154);break;}services.configure_phase(1,60,16000,106);}
   else if(stage.frame==160){enemy().behavior = 0;enemy().position.x = c(192.0);enemy().position.y = c(224.0);effect({{255,0,0}});mark();}
   else if(stage.frame==200){integer(0)=60;integer(1)=120;integer(19)=pick({{5,9,13,15,0,0}});real_slot(0)=c(2.3);real_slot(1)=c(0.91);real_slot(3)=0;real_slot(4)=real({{c(2.1),c(2.1),c(2.1),c(2.2),0,0}});std::uint64_t angle=0;
    for(unsigned i=0;i<12;++i){const auto index=static_cast<std::uint32_t>(allocate_projectile(projectiles,{1,0,{{255,0,0}},2,255,1,41}));if(index!=0xffffffffu){auto& b=bullet(index);b.behavior = 102;b.clearProtected = 1;b.counters[0] = pick({{64,50,44,38,0,0}});b.values[0] = real({{c(2.2),c(2.3),c(2.4),c(2.5),0,0}});b.values[1] = angle;integer(i+3)=index;}const auto cosine=math.cosine(angle);runtime.vectors[i].x = binary_float::to_binary32(cosine);const auto sine=math.sine(angle);runtime.vectors[i].y = binary_float::to_binary32(sine);runtime.vectors[i].z = 0;angle=m.store(m.add(m.q(angle),m.c(0.5235987755983)));}enemy().animation = 0;
   }
   if(frame()>=200){stage6_boss_timeline_ease_real(real_slot(3),c(160.0),c(90.0),bits);for(unsigned i=0;i<12;++i){auto& point=runtime.vectors[i];stage6_rotate_float3(1,point,c(0.008),bits);stage6_rotate_float3(2,point,c(0.013),bits);auto& b=bullet(integer(i+3));b.position.x = m.store(m.add(m.mul(binary_float::finite_binary32(point.x),m.q(real_slot(3))),m.c(192.0)));b.position.y = m.store(m.add(m.mul(binary_float::finite_binary32(point.y),m.q(real_slot(3))),q(enemy().position.y)));b.opacity = convert(m.div(m.mul(binary_float::finite_binary32(point.z),m.c(120.0)),m.c(1.732)))+200u;}
    if(remainder(stage.frame,70)==60){std::uint64_t angle=0;if(stage.difficulty==3)angle=m.store(m.mul(rnd(6283.0),m.c(0.001)));const auto speed=real_slot(4);const auto spacing=m.divide_integer_bits(m.c(angle::twoPi),integer(19));const auto count=integer(19);const auto y=enemy().position.y,x=enemy().position.x;emit({2,0,{{255,0,0}},2,255,1,43},x,y,count,spacing,speed,angle,0,1);}
   }
  }else if(character==1){
   if(stage.frame==70){switch(stage.difficulty){case 0:copy_name(context.spell_name,name_6c6170);break;case 1:copy_name(context.spell_name,name_6c6190);break;case 2:copy_name(context.spell_name,name_6c61b0);break;case 3:copy_name(context.spell_name,name_6c61cc);break;}services.configure_phase(1,60,23000,110);}
   else if(stage.frame==160){enemy().behavior = 0;enemy().position.x = c(192.0);enemy().position.y = c(224.0);effect({{0,0,255}});mark();}
   else if(stage.frame==200){real_slot(0)=m.store(m.mul(rnd(6283.0),m.c(0.001)));real_slot(1)=m.store(m.mul(rnd(6283.0),m.c(0.001)));real_slot(2)=m.store(m.mul(rnd(6283.0),m.c(0.001)));real_slot(3)=c(angle::pi);real_slot(5)=0;real_slot(7)=0;real_slot(6)=m.store(m.i(pick({{4,5,7,8,0,0}})));real_slot(10)=real({{c(0.0035),c(0.0048),c(-0.0061),c(-0.0074),0,0}});real_slot(11)=real({{c(0.004),c(0.0053),c(-0.0066),c(-0.0079),0,0}});real_slot(12)=real({{c(0.0045),c(0.0059),c(-0.007),c(-0.0081),0,0}});
    for(unsigned i=0;i<8;++i){const auto index=static_cast<std::uint32_t>(allocate_projectile(projectiles,{2,0,{{0,0,255}},2,255,1,41}));if(index!=0xffffffffu){auto& b=bullet(index);b.position.x = c(192.0);b.position.x = c(224.0);b.behavior = 25;b.clearProtected = 1;integer(i)=index;}}
    for(unsigned i=0;i<8;++i){runtime.vectors[i].x = i&4?0xbf800000u:0x3f800000u;runtime.vectors[i].y = i&2?0xbf800000u:0x3f800000u;runtime.vectors[i].z = i&1?0xbf800000u:0x3f800000u;}enemy().animation = 0;
   }else if(stage.frame==201){constexpr std::array<std::array<unsigned,2>,12> edges{{{{0,1}},{{0,2}},{{0,4}},{{1,3}},{{1,5}},{{2,3}},{{2,6}},{{3,7}},{{4,5}},{{4,6}},{{5,7}},{{6,7}}}};
    for(auto edge:edges)for(std::uint32_t j=1;signed_word(j)<signed_word(convert(m.q(real_slot(6))));++j){const auto index=static_cast<std::uint32_t>(allocate_projectile(projectiles,{9,0,{{0,0,255}},2,255,1,41}));if(index==0xffffffffu)continue;auto& b=bullet(index);b.behavior = 103;b.clearProtected = 1;b.counters[0] = integer(edge[0]);b.counters[1] = integer(edge[1]);b.values[0] = m.store(m.div(m.i(j),m.q(real_slot(6))));b.position.x = c(192.0);b.position.y = c(224.0);}
   }
   if(frame()>=200){real_slot(0)=m.store(m.add(m.q(real_slot(0)),m.c(0.0105)));real_slot(1)=m.store(m.add(m.q(real_slot(1)),m.c(0.0138)));real_slot(2)=m.store(m.add(m.q(real_slot(2)),m.c(0.0171)));real_slot(3)=m.store(m.add(m.q(real_slot(3)),m.c(0.0152)));stage6_boss_timeline_ease_real(real_slot(5),real_slot(6),c(150.0),bits);stage6_boss_timeline_ease_real(real_slot(6),c(170.0),c(150.0),bits);const auto wave=math.sine(real_slot(3));const auto radius=m.store(m.add(m.mul(wave,m.c(30.0)),m.q(real_slot(5))));
    for(unsigned i=0;i<8;++i){auto& point=runtime.vectors[i];for(unsigned axis=0;axis<3;++axis){const auto sine=math.sine(real_slot(axis));const auto angle=m.store(m.add(m.mul(sine,m.c(0.0025)),m.q(real_slot(axis+10))));stage6_rotate_float3(axis,point,angle,bits);}auto& b=bullet(integer(i));b.position.x = m.store(m.add(m.mul(binary_float::finite_binary32(point.x),m.q(radius)),m.c(192.0)));b.position.y = m.store(m.add(m.mul(binary_float::finite_binary32(point.y),m.q(radius)),m.c(224.0)));b.opacity = convert(m.div(m.mul(binary_float::finite_binary32(point.z),m.c(86.5)),m.c(1.732)))+168u;}
   }
  }else{
   if(stage.frame==70){switch(stage.difficulty){case 0:copy_name(context.spell_name,name_6c61e8);break;case 1:copy_name(context.spell_name,name_6c6208);break;case 2:copy_name(context.spell_name,name_6c6228);break;case 3:copy_name(context.spell_name,name_6c6244);break;}services.configure_phase(1,60,14000,114);}
   else if(stage.frame==160){enemy().behavior = 0;enemy().position.x = c(192.0);enemy().position.y = c(80.0);effect({{0,255,0}});integer(0)=pick({{15,11,16,13,0,0}});integer(1)=pick({{28,22,17,14,0,0}});integer(2)=128;real_slot(0)=real({{c(1.8),c(2.1),c(2.3),c(2.5),0,0}});real_slot(1)=m.store(m.i(pick({{348,378,388,398,0,0}})));mark();}
   if(frame()>=200){if(stage.frame==200)enemy().animation = 0;
    if(remainder(stage.frame,integer(0))==0){if(greater(m.q(real_slot(1)),m.i(integer(2))))integer(2)+=12;const auto leaf=[&](bool right){const auto index=static_cast<std::uint32_t>(allocate_projectile(projectiles,{11,1,{{0,255,0}},0,255,0,41}));if(index==0xffffffffu)return;auto& b=bullet(index);b.behavior = 104;const auto x=m.mul(rnd(200.0),m.c(0.01));b.position.x = m.store(right?m.sub(m.c(412.0),x):m.add(x,m.c(-28.0)));const auto y=random.real_number(m.store(m.i(integer(2)*10u)),precision);b.position.y = m.store(m.add(m.mul(y,m.c(0.1)),m.c(32.0)));const auto speed=m.mul(rnd(140.0),m.c(0.01));b.velocity.x = m.store(right?m.sub(m.c(-2.0),speed):m.add(speed,m.c(2.0)));b.angle = right?c(angle::pi):0;};leaf(false);if(signed_word(stage.difficulty)>=2)leaf(true);}
    if(frame()>=300&&remainder(stage.frame,integer(1))==0){const auto blue=rndi(127)+128u;const auto red=rndi(127)+128u;const auto index=static_cast<std::uint32_t>(allocate_projectile(projectiles,{2,2,{{red,0,blue}},2,255,1,41}));if(index!=0xffffffffu){auto& b=bullet(index);b.behavior = 105;b.position.x = m.store(m.add(m.mul(rnd(4160.0),m.c(0.1)),m.c(-16.0)));b.position.y = m.store(m.add(rnd(40.0),m.c(-16.0)));b.velocity.x = m.store(m.add(m.mul(rnd(400.0),m.c(0.001)),m.c(-0.2)));const auto speed=rnd(150.0);b.velocity.y = m.store(m.add(m.mul(speed,m.c(0.01)),m.q(real_slot(0))));}}
   }
  }break;}

 case 11:{
  auto& circle=projectiles.secondary[0];const auto shrink=[&](double amount){circle.targetRadius = m.store(m.sub(m.q(circle.targetRadius),m.c(amount)));if(greater({},m.q(circle.targetRadius)))circle.targetRadius = 0;};
  if(player.bombTicks==0)circle.targetRadius = m.store(m.sub(m.q(circle.targetRadius),m.c(0.02)));real_slot(1)=real({{c(70.0),c(55.0),c(40.0),c(30.0),0,0}});if(greater({},m.q(circle.targetRadius)))circle.targetRadius = 0;
  if(stage.frame==1){switch(stage.difficulty){case 0:copy_name(context.spell_name,name_6c6260);break;case 1:copy_name(context.spell_name,name_6c6278);break;case 2:copy_name(context.spell_name,name_6c6290);break;case 3:copy_name(context.spell_name,name_6c62a0);break;}services.configure_phase(1,180,26000,118);enemy().parameters.values[0] = c(192.0);enemy().parameters.values[1] = c(160.0);enemy().parameters.values[2] = c(60.0);integer(0)=0;integer(1)=0;integer(2)=pick({{1,1,3,3,0,0}});integer(3)=pick({{1,2,3,5,0,0}});integer(4)=pick({{1,2,2,3,0,0}});integer(5)=pick({{1,1,3,3,0,0}});real_slot(0)=real({{c(2.35),c(2.45),c(2.55),c(2.65),0,0}});}
  else if(stage.frame==61)effect({{255,0,0}});
  else if(stage.frame==101){enemy().position.x = c(192.0);enemy().position.y = c(160.0);
   const auto item_begin=[&](std::uint32_t index,bool special)->Item&{auto& item=items.items.at(index);item.active = 1;item.reward = 2;item.kind = special?1u:0u;item.age = 0;item.homing = 0;item.position.x = enemy().position.x;if(greater({},m.q(item.position.x)))item.position.x = 0;else if(greater(m.q(item.position.x),m.c(384.0)))item.position.x = c(384.0);item.position.y = enemy().position.y;return item;};
   for(std::uint32_t ring=0;ring<=2;++ring){const auto base=m.store(m.mul(rnd(6283.0),m.c(0.001)));for(std::uint32_t j=0;j<=19;++j){const auto index=static_cast<std::uint32_t>(find_free_item(items));if(index==0xffffffffu)continue;auto& item=item_begin(index,false);const auto part=m.mul(m.i(j),m.c(angle::pi));const auto angle=m.store(m.add(m.div(m.add(part,part),m.c(20.0)),m.q(base)));const auto speed=m.store(m.div(m.i(ring*12u+48u),m.c(20.0)));const auto cosine=math.cosine(angle);item.drift.x = m.store(m.mul(cosine,m.q(speed)));const auto sine=math.sine(angle);item.drift.y = m.store(m.mul(sine,m.q(speed)));item.fallSpeed = c(-3.0);}}
   const auto index=static_cast<std::uint32_t>(find_free_item(items));if(index!=0xffffffffu){auto& item=item_begin(index,true);const auto cosine=math.cosine(0);item.drift.x = m.store(m.mul(cosine,{}));const auto sine=math.sine(0);item.drift.y = m.store(m.mul(sine,{}));item.fallSpeed = c(-3.0);}
  }else if(stage.frame==240)effect({{255,255,255}});
  if(frame()<280){shrink(0.12);break;}
  if(player.bombTicks!=0){protection.immunity=1;allocation.showMarker=0;}else{protection.immunity=0;allocation.showMarker=1;}
  const auto create_enemy=[&](std::uint32_t color,std::uint32_t hp,std::uint32_t behavior,double originX,double originY)->std::uint32_t{const auto source_index=static_cast<std::uint32_t>(colored(color,hp,behavior,c(originX),c(originY)));const auto index=static_cast<std::uint32_t>(allocate_enemy(enemies));if(index==0xffffffffu)return index;auto& target=enemy_at(index);auto& source=effect_at(source_index);target.kind = source.enemyKind-100u;target.maxHp = source.enemyHp;target.hp = target.maxHp;target.behavior = source.enemyBehavior;target.position.x = source.position.x;target.position.y = source.position.y;return index;};
  if(signed_word(stage.difficulty)>=1){const auto dx=m.store(m.sub(m.q(enemy_at(phase.boss_index).position.x),m.q(player.position.x))),dy=m.store(m.sub(m.q(enemy_at(phase.boss_index).position.y),m.q(player.position.y)));const auto squared=m.store(m.add(m.mul(m.q(dx),m.q(dx)),m.mul(m.q(dy),m.q(dy))));const auto distance=finite_square_root(squared,bits);if(!greater(distance,m.c(70.0))){if(remainder(stage.frame,50)==0){const auto index=create_enemy(5,1,138,40.0,20.0);if(index!=0xffffffffu)enemy_at(index).parameters.values[0] = c(2.0);}else if(remainder(stage.frame,50)==25){const auto index=create_enemy(5,1,138,344.0,20.0);if(index!=0xffffffffu)enemy_at(index).parameters.values[0] = c(2.0);}}}
  const auto clear_enemies=[&](){for(std::uint32_t i=0;i<80;++i){auto& child=enemy_at(i);if(child.active!=1)continue;const auto kind=signed_word(child.kind);if(kind>9&&kind<100)continue;child.hp = 0;child.drops = 0;services.resolve_enemy_death(i);}};
  const auto global_effect=[&](std::array<std::uint32_t,3> color){const auto y=enemy_at(phase.boss_index).position.y,x=enemy_at(phase.boss_index).position.x;const auto packed=services.color(color[0],color[1],color[2]);allocate_effect(effects,projectiles.sound_triggers,{12,packed,x,y});};
  const auto state=integer(0);
  if(state<=4){constexpr std::array<double,5> decrements{{0.006,0.032,0.11,0.18,0.2}};shrink(decrements[state]);
   bool spawn=true;if(state==4&&integer(1)!=0){--integer(1);spawn=false;}
   if(spawn){
    if(state==4){const auto cycle=remainder(stage.frame,360);if(cycle==0||cycle==120||cycle==240){const auto color=cycle==0?std::array<std::uint32_t,3>{{0,0,255}}:cycle==120?std::array<std::uint32_t,3>{{0,255,0}}:std::array<std::uint32_t,3>{{255,0,0}};const auto y=enemy().position.y,x=enemy().position.x;emit({11,0,color,0,255,1,41},x,y,9,c(0.08),c(5.0),0,0,0);}}
    const auto cycle=remainder(stage.frame,42);
    const auto spawn_lane=[&](unsigned lane,std::uint32_t hp){constexpr std::array<std::uint32_t,6> behavior{{116,117,116,117,116,117}};constexpr std::array<double,6> y{{120.0,100.0,80.0,60.0,40.0,20.0}};constexpr std::array<double,6> distance{{40.0,60.0,80.0,100.0,120.0,140.0}};constexpr std::array<std::uint32_t,6> period{{336,336,336,420,462,504}};const auto index=create_enemy(lane,hp,behavior[lane],192.0,y[lane]);if(index!=0xffffffffu){auto& child=enemy_at(index);child.parameters.values[0] = c(-angle::halfPi);child.parameters.values[1] = c(distance[lane]);child.parameters.counters[0] = period[lane];}};
    constexpr std::array<std::uint32_t,5> common_hp{{160,120,80,20,40}};
    if(cycle==0){spawn_lane(0,common_hp[state]);if(state>=1){constexpr std::array<std::uint32_t,5> hp{{0,320,160,40,100}};spawn_lane(3,hp[state]);}}
    else if(cycle==14){spawn_lane(1,common_hp[state]);if(state>=2){constexpr std::array<std::uint32_t,5> hp{{0,0,320,60,200}};spawn_lane(4,hp[state]);}}
    else if(cycle==28){spawn_lane(2,common_hp[state]);if(state>=3)spawn_lane(5,state==3?330u:500u);}
   }
   if(state<=2){if(integer(1)!=0){--integer(1);if(integer(1)==0)++integer(0);}else{constexpr std::array<std::uint32_t,3> threshold{{18000,12000,6000}};if(signed_word(enemy_at(phase.boss_index).hp)<=threshold[state]){clear_enemies();integer(1)=40;global_effect(state==0?std::array<std::uint32_t,3>{{0,255,255}}:std::array<std::uint32_t,3>{{255,0,255}});}}}
  }
  if(signed_word(integer(0))<=2&&signed_word(protection.secondsRemaining)<=29){integer(0)=4;clear_enemies();integer(1)=40;global_effect({{255,0,255}});}break;}






 case 8:if(stage.frame==1){enemy().behavior = 14;enemy().parameters.values[0] = c(192.0);enemy().parameters.values[1] = m.store(m.i(who({{224,224,80}})));stage.subphase=9;stage.frame=0;}break;
 case 10:{(void)random.real_number(0,precision);auto& circle=projectiles.secondary[0];if(stage.frame==0)protection.immunity=2;else if(stage.frame==60){enemy().behavior = 90;enemy().parameters.values[0] = c(192.0);enemy().parameters.values[1] = c(160.0);enemy().parameters.values[2] = c(210.0);}else if(stage.frame==160){circle.active = 1;projectiles.sound_triggers[18]=1;circle.position.x = c(192.0);circle.position.y = c(330.0);circle.radius = c(800.0);circle.targetRadius = c(120.0);circle.color[0] = 0x3ff0000000000000ull;circle.color[1] = 0x3ff0000000000000ull;circle.color[2] = 0x3ff0000000000000ull;circle.behavior = 106;circle.touching = 0;circle.phase = 0;mark();}
  if(greater(m.add(m.q(circle.targetRadius),m.c(1.0)),m.q(circle.radius))&&stage5_boss_secondary_contact(projectiles,player,bits)){++stage.subphase;stage.frame=0;circle.phase = 1;circle.radius = circle.targetRadius;}break;}
 case 12:if(stage.frame==32)services.retire_boss(0);else if(stage.frame==196){++stage.subphase;stage.frame=0;}break;
 case 13:if(stage.frame==1)services.award_stage_clear();else if(stage.frame==256)runtime.ending.fade=1;else if(stage.frame==511){services.pause_background();services.music(15,1);services.beginEnding(character,player.continues!=0);}break;
 default:break;
 }
}
}
