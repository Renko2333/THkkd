// 原68D980..692121完整十一阶段，保留Boss入口槽缓存及角色选择。
#pragma once
#include "simulation/math/PreciseMath.hpp"
#include "core/math/CrtSse2Trig.hpp"
#include "simulation/math/Angles.hpp"
#include "simulation/player/PlayerState.hpp"
#include "core/stages/Stage1Timeline.hpp"
#include "core/stages/StageBossServices.hpp"
#include "core/stages/StageResourceContext.hpp"
#include "core/entities/BossPhaseContext.hpp"
#include "core/entities/BossAllocationContext.hpp"
#include "core/entities/EnemyDeathContext.hpp"
#include "core/shared/EffectPool.hpp"
#include "core/entities/ProjectileEmitter.hpp"
#include "core/player/OptionsMotion.hpp"
#include "core/stages/Stage4BossTimelineArithmetic.hpp"
namespace kaikeidou {
inline void stage4_boss_segment(StageState& stage,EnemyPool& enemies,ProjectilePools& projectiles,
 EffectPool& effects,PlayerState& player,BossPhaseContext& phase,BossAllocationContext& allocation,BossStageContext& context,
 StageResourceContext& resources,
 const std::uint32_t& character,Random& random,RandomPrecision precision,GameMath& math,StageBossServices& services,StageResourceServices& platform){
 (void)resources;(void)platform;using namespace stage4_boss_timeline_detail;using Number=binary_float::Number;
 const auto bits=static_cast<unsigned>(precision);const PreciseMath m{bits};const auto boss=phase.boss_index;
 const auto enemy=[&]()->Enemy&{return boss==0xffffffffu?context.enemy_prefix:enemies.enemies.at(boss);};
 const auto c=[](double a){return crt_sse2::bits(a);};
 const auto integer=[&](unsigned i)->std::uint32_t&{return stage.integers[i];};
 const auto real_slot=[&](unsigned i)->std::uint64_t&{return stage.reals[i];};
 const auto pick=[&](std::array<std::uint32_t,6> v){return stage4_boss_timeline_pick_integer(stage.difficulty,v);};
 const auto real=[&](std::array<std::uint64_t,6> v){return stage4_boss_timeline_pick_real(stage.difficulty,v);};
 const auto who=[&](std::array<std::uint32_t,3> v){return stage4_boss_timeline_pick_character(character,v);};
 const auto colors=[&](unsigned start){return std::array<std::uint32_t,3>{{integer(start),integer(start+1),integer(start+2)}};};
 const auto effect_at=[&](std::uint32_t kind,std::uint64_t x,std::uint64_t y,unsigned rgb){auto color=colors(rgb);auto packed=services.color(color[0],color[1],color[2]);allocate_effect(effects,projectiles.sound_triggers,{kind,packed,x,y});};
 const auto effect=[&](unsigned rgb){const auto y=enemy().position.y,x=enemy().position.x;effect_at(12,x,y,rgb);};
 const auto mark=[&](){enemy().animation = 3;enemy().animationTicks = 0;enemy().animationFrame = 0;};
 const auto move=[&](double y){enemy().behavior = 14;enemy().parameters.values[0] = c(192.0);enemy().parameters.values[1] = c(y);};
 const auto spawn=[&](unsigned rgb,std::uint32_t kind=22,std::uint32_t sound=41,std::uint32_t delayed=1,std::int32_t group=1,std::uint32_t blend=0){return allocate_projectile(projectiles,{kind,group,colors(rgb),blend,255,delayed,sound});};
 ProjectileLinks links(projectiles);
    const auto bullet=[&](std::uint32_t slot) -> Projectile& {return links[slot];};
 const auto r=[&](std::uint64_t offset){return m.load(offset);};const auto w=[&](std::uint64_t& offset,Number v){offset = m.store(v);};
 const auto emit=[&](ProjectileAllocation request,std::uint64_t x,std::uint64_t y,std::uint32_t count,std::uint64_t spacing,std::uint64_t speed,std::uint64_t angle,std::uint32_t absolute,std::uint32_t configuration){emit_projectiles(projectiles,{request,x,y,count,spacing,speed,angle,absolute,configuration},player.position.x,player.position.y,stage,random,precision,math);};
 switch(stage.subphase){
 case 0:
  if(stage.frame==1){integer(0)=who({{255,64,64}});integer(1)=who({{64,64,255}});integer(2)=who({{64,255,64}});
   integer(10)=who({{64,64,255}});integer(11)=who({{64,255,64}});integer(12)=who({{255,64,64}});
   integer(20)=who({{64,255,64}});integer(21)=who({{255,64,64}});integer(22)=who({{64,64,255}});services.dialog(7);}
  break;
 case 1:
  if(stage.frame==1)services.begin_boss_effect();else if(stage.frame==41)effect(10);
  else if(stage.frame==61){effect(20);mark();}
  else if(stage.frame==101){allocation.opacity=255;services.beginAttack(40,stage.bossHpMultiplier*12000u);enemy().behavior = 74;enemy().parameters.values[0] = 0;enemy().parameters.values[1] = 0;
   enemy().parameters.counters[0] = pick({{90,80,70,60,0,0}});enemy().parameters.values[2] = m.store(m.integer(pick({{16,12,15,13,0,0}})));integer(3)=0;}
  break;
 case 2:
  if(stage.frame==1)move(70.0);
  else if(stage.frame==21){enemy().behavior = 77;mark();const bool easy=signed_word(stage.difficulty)<=1;
   auto slot=spawn(10);if(slot!=-1){auto& b=bullet(static_cast<std::uint32_t>(slot));b.counters[0] = who({{1,2,0}});b.counters[1] = 0;b.counters[2] = 0xffffffffu;b.values[0] = easy?0:c(angle::pi);b.values[1] = 0;b.values[2] = c(44.0);b.values[3] = c(-0.07);b.position.x = c(easy?102.0:172.0);b.position.y = b.values[2];b.behavior = 55;b.clearProtected = 1;if(!easy){b.animationTicks = 0;b.animationFrame = 0;}}
   slot=spawn(20);if(slot!=-1){auto& b=bullet(static_cast<std::uint32_t>(slot));b.counters[0] = who({{2,0,1}});b.counters[1] = 1;b.counters[2] = easy?0xfffffffeu:0xffffffffu;b.values[0] = easy?c(angle::pi):0;b.values[1] = 0;b.values[2] = c(easy?404.0:44.0);b.values[3] = c(easy?0.07:-0.07);b.position.x = c(easy?282.0:212.0);b.position.y = b.values[2];b.behavior = 55;b.clearProtected = 1;if(!easy){b.animationTicks = 0;b.animationFrame = 0;}}
   integer(3)=pick({{9,6,4,3,0,0}});real_slot(0)=c(-angle::halfPi);real_slot(1)=0;real_slot(2)=real({{c(1.6),c(2.0),c(2.5),c(2.8),0,0}});real_slot(3)=real({{c(0.35),c(0.35),c(0.56),c(0.56),0,0}});
  }else if(stage.frame==61){services.beginAttack(50,stage.bossHpMultiplier*12000u,spells::Mirage(stage.difficulty));}
  else if(stage.frame==130){const bool easy=signed_word(stage.difficulty)<=1;effect_at(10,c(easy?102.0:172.0),c(44.0),10);effect_at(10,c(easy?282.0:212.0),c(easy?404.0:44.0),20);}
  break;
 case 3:
  if(stage.frame==1)move(100.0);
  else if(stage.frame==61){effect(20);mark();}
  else if(stage.frame==101){services.beginAttack(40,stage.bossHpMultiplier*9000u);enemy().position.x = c(192.0);enemy().position.y = c(100.0);enemy().behavior = 75;enemy().parameters.values[0] = 0;enemy().parameters.values[1] = 0;
   enemy().parameters.values[2] = real({{c(1.7),c(2.6),c(2.9),c(3.2),0,0}});enemy().parameters.values[3] = real({{c(1.2),c(1.6),c(1.7),c(1.8),0,0}});enemy().parameters.counters[0] = pick({{5,4,3,3,0,0}});enemy().parameters.counters[1] = pick({{9,7,5,4,0,0}});enemy().parameters.counters[2] = pick({{7,4,3,3,0,0}});integer(3)=0;
  }else if(stage.frame==161){effect(10);mark();}break;
 case 4:
  if(stage.frame==1)move(224.0);else if(stage.frame==61)effect(10);
  else if(stage.frame==81){effect(20);mark();enemy().behavior = 0;enemy().position.x = c(192.0);enemy().position.y = c(224.0);
   for(unsigned side=0;side<2;++side){auto slot=spawn(side?20:10);if(slot!=-1){auto& b=bullet(static_cast<std::uint32_t>(slot));b.counters[0] = who(side?std::array<std::uint32_t,3>{{2,0,1}}:std::array<std::uint32_t,3>{{1,2,0}});b.counters[1] = side;b.position.x = c(side?102.0:282.0);b.position.y = c(224.0);b.behavior = 57;b.clearProtected = 1;b.animationTicks = 0;b.animationFrame = 0;
    if(b.counters[0]==0){b.velocity.x = c(-4.05);b.velocity.y = c(-1.7);}else if(b.counters[0]==1){b.velocity.x = c(3.5);b.velocity.y = c(2.7);}else{b.velocity.x = c(5.51);b.velocity.y = 0;}
   }}
   integer(3)=pick({{18,15,10,9,0,0}});real_slot(2)=0;real_slot(3)=c(angle::pi);
   real_slot(4)=real({{c(-0.0038),c(-0.0055),c(0.004),c(0.0045),0,0}});real_slot(5)=real({{c(-0.0038),c(-0.0055),c(-0.004),c(-0.0045),0,0}});real_slot(6)=real({{c(1.2),c(1.4),c(2.3),c(2.5),0,0}});
   auto sine=math.sine(real_slot(2));real_slot(0)=m.store(m.add(m.mul(sine,m.load(real_slot(4))),m.load(real_slot(4))));sine=math.sine(real_slot(3));real_slot(1)=m.store(m.add(m.mul(sine,m.load(real_slot(5))),m.load(real_slot(5))));
  }else if(stage.frame==121){services.beginAttack(50,stage.bossHpMultiplier*24000u,spells::SensoryDeprivation(stage.difficulty));
   for(std::uint32_t i=0;i<=7;++i){auto slot=spawn(10+10*(i%2),2,41,1,2,2);if(slot!=-1){auto& b=bullet(static_cast<std::uint32_t>(slot));auto a=m.store(m.mul(m.integer(i),m.constant(angle::quarterPi)));auto cosine=math.cosine(a);b.position.x = m.store(m.add(m.mul(cosine,m.constant(48.0)),m.constant(192.0)));a=m.store(m.mul(m.integer(i),m.constant(angle::quarterPi)));auto sine=math.sine(a);b.position.y = m.store(m.add(m.mul(sine,m.constant(48.0)),m.constant(224.0)));b.behavior = 58;
    auto dx=m.store(m.sub(m.load(b.position.x),m.constant(192.0))),dy=m.store(m.sub(m.load(b.position.y),m.constant(224.0)));b.values[0] = m.store(math.atan2(dy,dx));auto sq=m.store(m.add(m.mul(m.load(dx),m.load(dx)),m.mul(m.load(dy),m.load(dy))));b.values[1] = m.store(finite_square_root(sq,bits));b.values[2] = c(angle::pi);b.counters[1] = 0u-(i%2)-1u;b.clearProtected = 1;b.age = 0xfffe7961u;
   }}
  }else if(stage.frame==130){effect_at(10,c(282.0),c(224.0),10);effect_at(10,c(102.0),c(224.0),20);}
  if(signed_word(stage.frame)>=81){auto saved=m.store(m.mul(m.load(real_slot(4)),m.load(real_slot(6))));auto sine=math.sine(real_slot(2));real_slot(0)=m.store(m.add(m.mul(sine,m.load(real_slot(4))),m.load(saved)));saved=m.store(m.mul(m.load(real_slot(5)),m.load(real_slot(6))));sine=math.sine(real_slot(3));real_slot(1)=m.store(m.add(m.mul(sine,m.load(real_slot(5))),m.load(saved)));real_slot(2)=m.store(m.add(m.load(real_slot(2)),m.constant(0.011)));real_slot(3)=m.store(m.add(m.load(real_slot(3)),m.constant(0.011)));}
  break;
 case 5:
  if(stage.frame==1)move(224.0);else if(stage.frame==41)effect(10);else if(stage.frame==61){effect(20);mark();}
  else if(stage.frame==101){services.beginAttack(40,stage.bossHpMultiplier*8000u);enemy().position.x = c(192.0);enemy().position.y = c(224.0);enemy().behavior = 76;enemy().parameters.values[0] = 0;enemy().parameters.values[1] = c(angle::pi);enemy().parameters.counters[0] = pick({{15,14,13,12,0,0}});enemy().parameters.counters[1] = pick({{2,4,5,6,0,0}});w(enemy().parameters.values[2],m.div(m.constant(angle::twoPi),m.integer(enemy().parameters.counters[1]+1u)));enemy().parameters.values[3] = c(0.23);enemy().parameters.values[4] = c(-0.21);integer(3)=0;
   auto rate=real({{c(0.6),c(0.7),c(0.8),c(0.85),0,0}});real_slot(0)=m.store(m.mul(m.load(rate),m.constant(0.012)));rate=real({{c(0.6),c(0.7),c(0.8),c(0.85),0,0}});real_slot(1)=m.store(m.mul(m.load(rate),m.constant(-0.0138)));rate=real({{c(0.7),c(0.8),c(0.9),0x3ff0000000000000ull,0,0}});real_slot(2)=m.store(m.mul(m.load(rate),m.constant(0.8)));
  }break;
 case 6:
  if(stage.frame==1){move(60.0);integer(3)=pick({{7,6,5,4,0,0}});integer(4)=0;real_slot(0)=0x3ff0000000000000ull;real_slot(1)=real({{0x3ff0000000000000ull,c(1.1),c(1.2),c(1.3),0,0}});real_slot(2)=0;}
  else if(stage.frame==61)effect(10);
  else if(stage.frame==81){effect(20);mark();enemy().behavior = 78;enemy().position.x = c(192.0);enemy().position.y = c(60.0);
   for(unsigned side=0;side<2;++side){auto slot=spawn(side?20:10,22,41,1,3);if(slot!=-1){auto& b=bullet(static_cast<std::uint32_t>(slot));b.counters[0] = who(side?std::array<std::uint32_t,3>{{2,0,1}}:std::array<std::uint32_t,3>{{1,2,0}});b.counters[1] = side;b.values[0] = c(side?292.0:92.0);b.values[1] = c(100.0);b.values[2] = b.values[0];b.position.x = b.values[0];b.position.y = b.values[1];b.behavior = signed_word(stage.difficulty)>1?61u:59u;b.clearProtected = 1;b.age = side?static_cast<std::uint32_t>(signed_word(integer(3))/2)+186u:94u;b.animationTicks = 0;b.animationFrame = 0;}}
  }else if(stage.frame==121){services.beginAttack(50,stage.bossHpMultiplier*16000u,spells::Perspective(stage.difficulty));}
  else if(stage.frame==130){effect_at(10,c(92.0),c(100.0),10);effect_at(10,c(292.0),c(100.0),20);}
  if(signed_word(stage.frame)>=170)stage4_boss_timeline_ease_real(real_slot(0),c(signed_word(stage.difficulty)<=1?0.3:3.0),c(60.0),bits);
  break;
 case 7:if(stage.frame==180){stage.subphase=8;stage.frame=0;}break;
 case 8:
  if(character==0){
   if(stage.frame==1)move(50.0);
   else if(stage.frame==81){services.beginAttack(60,20000,spells::DreamSeal(stage.difficulty));enemy().behavior = 0;enemy().position.x = c(192.0);enemy().position.y = c(50.0);effect(0);mark();}
   else if(stage.frame==121){integer(3)=60;integer(4)=120;integer(5)=pick({{1,2,2,7,0,0}});integer(8)=pick({{1,1,2,7,0,0}});integer(6)=pick({{16,12,12,33,0,0}});integer(7)=pick({{17,17,21,41,0,0}});
    for(unsigned ring=0;ring<2;++ring){if(ring&&signed_word(stage.difficulty)<2)break;const auto count_slot=ring?8u:5u;
     for(std::uint32_t i=0;signed_word(i)<=signed_word(integer(count_slot));++i){auto slot=spawn(0);if(slot!=-1){integer((ring?30u:20u)+i)=static_cast<std::uint32_t>(slot);auto& b=bullet(static_cast<std::uint32_t>(slot));b.counters[0] = 0;b.counters[1] = 0;b.values[0] = m.store(m.add(m.mul(m.div(m.constant(angle::twoPi),m.integer(integer(count_slot)+1u)),m.integer(i)),m.constant(-angle::halfPi)));b.values[1] = c(ring?192.0:128.0);b.values[2] = c(ring?angle::halfPi:-angle::halfPi);
      auto cosine=math.cosine(b.values[0]);b.position.x = m.store(m.add(m.mul(cosine,m.load(b.values[1])),m.load(player.position.x)));auto sine=math.sine(b.values[0]);b.position.y = m.store(m.add(m.mul(sine,m.load(b.values[1])),m.load(player.position.y)));b.behavior = 25;b.clearProtected = 1;b.age = quotient(integer(ring?7:6),integer(count_slot)+1u)*i;b.animationTicks = 0;b.animationFrame = 0;
     }}
    }
   }
   if(signed_word(stage.frame)>=121){for(unsigned ring=0;ring<2;++ring){if(ring&&signed_word(stage.difficulty)<2)break;
    // 原外环更新也读取integer5，保留创建时使用integer8的差异。
    for(std::uint32_t i=0;signed_word(i)<=signed_word(integer(5));++i){auto& b=bullet(integer((ring?30u:20u)+i));auto cosine=math.cosine(b.values[0]);b.position.x = m.store(m.add(m.mul(cosine,m.load(b.values[1])),m.load(player.position.x)));auto sine=math.sine(b.values[0]);b.position.y = m.store(m.add(m.mul(sine,m.load(b.values[1])),m.load(player.position.y)));sine=math.sine(b.values[2]);auto turn=m.add(m.mul(sine,m.constant(0.035)),m.constant(0.04));b.values[0] = m.store(ring?m.sub(m.load(b.values[0]),turn):m.add(turn,m.load(b.values[0])));b.values[2] = m.store(m.add(m.load(b.values[2]),m.constant(ring?0.0131:0.008)));
     if(signed_word(stage.frame)>=300&&remainder(b.age,integer(ring?7:6))==0){const bool alternate=b.counters[1]!=0;const auto rgb=ring?(alternate?std::array<std::uint32_t,3>{{0,128,255}}:std::array<std::uint32_t,3>{{255,128,0}}):(alternate?std::array<std::uint32_t,3>{{220,0,220}}:std::array<std::uint32_t,3>{{255,0,0}});const auto y=b.position.y,x=b.position.x;emit({16,2,rgb,0,255,1,41},x,y,1,0,c(alternate?2.1:1.4),alternate?c(ring?-angle::halfPi:angle::halfPi):0,0,53);b.counters[1] = 1u-b.counters[1];}
    }
   }}
  }else if(character==1){
   if(stage.frame==1)move(170.0);
   else if(stage.frame==81){services.beginAttack(60,17000,spells::AstralProjection(stage.difficulty));enemy().behavior = 0;enemy().position.x = c(192.0);enemy().position.y = c(170.0);effect(0);mark();}
   else if(stage.frame==121){auto slot=spawn(0);if(slot!=-1){integer(3)=static_cast<std::uint32_t>(slot);auto& b=bullet(static_cast<std::uint32_t>(slot));b.counters[0] = 1;b.counters[1] = 0;b.values[0] = c(192.0);b.values[1] = c(120.0);b.values[2] = 0;b.values[3] = 0;b.values[4] = c(0.1);b.position.x = b.values[0];b.position.y = b.values[1];b.behavior = 25;b.clearProtected = 1;b.contactDisabled = 1;b.animationTicks = 0;b.animationFrame = 0;}
    const std::array<std::array<std::uint32_t,3>,6> palette{{{{255,0,255}},{{255,0,0}},{{255,255,0}},{{0,255,0}},{{0,255,255}},{{0,0,255}}}};
    for(unsigned i=0;i<6;++i){slot=allocate_projectile(projectiles,{25,2,palette[i],0,255,1,41});if(slot!=-1){integer(5+i)=static_cast<std::uint32_t>(slot);auto& b=bullet(static_cast<std::uint32_t>(slot));b.values[0] = c(192.0);b.values[1] = c(120.0);b.behavior = 25;b.clearProtected = 1;b.contactDisabled = 1;}}
    integer(4)=pick({{52,40,30,22,0,0}});
   }
   if(signed_word(stage.frame)>=121){auto& center=bullet(integer(3));const bool easy=signed_word(stage.difficulty)<=1;const auto mode=center.counters[1];const auto state=mode<3?mode:3u;
    const std::array<double,4> target_x=easy?std::array<double,4>{{132.0,32.0,252.0,352.0}}:std::array<double,4>{{344.0,40.0,344.0,40.0}};
    const std::array<double,4> target_y=easy?std::array<double,4>{{60.0,120.0,60.0,120.0}}:std::array<double,4>{{40.0,40.0,408.0,408.0}};
    center.values[0] = easeToward(center.values[0],c(target_x[state]),c(easy?40.0:60.0),bits);center.values[1] = easeToward(center.values[1],c(target_y[state]),c(easy?60.0:state%2?60.0:50.0),bits);
    auto sine=math.sine(center.values[4]);auto turn=m.add(m.mul(sine,m.constant(0.028)),m.constant(0.07));center.values[2] = m.store(m.sub(m.load(center.values[2]),turn));center.values[4] = m.store(m.add(m.load(center.values[4]),m.constant(0.016)));center.values[3] = m.store(m.add(m.load(center.values[3]),m.constant(0.0125)));center.position.x = easeToward(center.position.x,center.values[0],c(60.0),bits);center.position.y = easeToward(center.position.y,center.values[1],c(easy?40.0:60.0),bits);
    sine=math.sine(center.values[3]);const auto radius=m.store(m.mul(sine,m.constant(128.0)));
    for(unsigned i=0;i<6;++i){auto& b=bullet(integer(5+i));const auto angle=m.store(m.add(m.mul(m.integer(i),m.constant(1.0471975511966)),m.load(center.values[2])));auto cosine=math.cosine(angle);b.position.x = m.store(m.add(m.mul(cosine,m.load(radius)),m.load(center.position.x)));sine=math.sine(angle);b.position.y = m.store(m.add(m.mul(sine,m.load(radius)),m.load(center.position.y)));}
    if(signed_word(stage.frame)>=(easy?180:260)&&remainder(stage.frame,integer(4))==0){const auto dx=m.store(m.sub(m.load(player.position.x),m.load(center.position.x))),dy=m.store(m.sub(m.load(player.position.y),m.load(center.position.y)));const auto angle=m.store(math.atan2(dy,dx));const std::array<std::array<std::uint32_t,3>,6> palette{{{{255,0,255}},{{255,0,0}},{{255,255,0}},{{0,255,0}},{{0,255,255}},{{0,0,255}}}};
     for(unsigned i=0;i<6;++i){auto slot=allocate_projectile(projectiles,{25,2,palette[i],1,128,1,41});if(slot!=-1){auto& b=bullet(static_cast<std::uint32_t>(slot));b.position.x = bullet(integer(5+i)).position.x;b.position.y = bullet(integer(5+i)).position.y;auto cosine=math.cosine(angle);b.velocity.x = m.store(m.mul(cosine,m.constant(1.4)));sine=math.sine(angle);b.velocity.y = m.store(m.mul(sine,m.constant(1.4)));b.behavior = 63;}}
    }
    if(remainder(stage.frame,200)==0){center.counters[1] = center.counters[1]+1u;if(center.counters[1]==4)center.counters[1] = 0;}
   }
  }else{
   if(stage.frame==1)move(100.0);else if(stage.frame==60)mark();
   else if(stage.frame==81){services.beginAttack(60,22000,spells::PhantomMirror(stage.difficulty));enemy().behavior = 0;enemy().position.x = c(192.0);enemy().position.y = c(100.0);integer(3)=40;integer(4)=integer(3)+150u;integer(5)=pick({{16,24,15,17,0,0}});integer(6)=0u-pick({{120,120,200,200,0,0}});real_slot(0)=real({{c(1.5),c(1.8),c(1.8),c(1.8),0,0}});}
   if(signed_word(stage.difficulty)<=1){if(stage.frame==100){auto slot=spawn(0,22,41,0);auto& b=bullet(static_cast<std::uint32_t>(slot));if(slot!=-1){b.counters[0] = 2;b.values[0] = c(224.0);b.values[2] = c(2.7);b.position.x = c(192.0);b.position.y = c(9000.0);b.behavior = 64;b.clearProtected = 1;b.animationTicks = 0;b.animationFrame = 0;}const auto y=b.values[0],x=b.position.x;effect_at(10,x,y,0);}}
   else if(stage.frame==100){
    if(stage.difficulty==3){auto slot=spawn(0,22,41,0);auto& b=bullet(static_cast<std::uint32_t>(slot));if(slot!=-1){b.counters[0] = 2;b.values[0] = c(224.0);b.values[2] = c(-2.7);b.position.x = c(192.0);b.position.y = c(9000.0);b.behavior = 64;b.clearProtected = 1;b.animationTicks = 0;b.animationFrame = 0;}const auto y=b.values[0],x=b.position.x;effect_at(10,x,y,0);}
    for(unsigned side=0;side<2;++side){auto slot=spawn(0,22,41,0);auto& b=bullet(static_cast<std::uint32_t>(slot));if(slot!=-1){b.counters[0] = 2;b.values[0] = m.store(m.integer(stage.difficulty==2?200u:90u));b.values[2] = c(2.7);b.position.x = m.store(m.integer(side?(stage.difficulty==2?302u:332u):(stage.difficulty==2?82u:52u)));b.position.y = c(9000.0);b.behavior = 64;b.clearProtected = 1;b.animationTicks = 0;b.animationFrame = 0;}const auto y=b.values[0],x=b.position.x;effect_at(10,x,y,0);}
   }
  }
  break;
 case 9:if(stage.frame==32)services.retire_boss(0);else if(stage.frame==196)services.dialog(8);break;
 case 10:if(stage.frame==1)services.award_stage_clear();else if(stage.frame==200){++stage.index;stage.part=0;stage.subphase=0;stage.frame=0;services.change_stage_resources(stage.index);}break;
 default:break;
 }
}
}
