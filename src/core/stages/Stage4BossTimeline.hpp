// 原68D980..692121完整十一阶段，保留Boss入口槽缓存及角色选择。
#pragma once
#include "simulation/player/PlayerState.hpp"
#include "core/stages/Stage1Timeline.hpp"
#include "core/stages/StageBossServices.hpp"
#include "core/stages/StagePatternContext.hpp"
#include "core/stages/StageResourceContext.hpp"
#include "core/entities/BossPhaseContext.hpp"
#include "core/entities/BossAllocationContext.hpp"
#include "core/entities/EnemyDeathContext.hpp"
#include "core/shared/EffectPool.hpp"
#include "core/entities/ProjectileEmitter.hpp"
#include "core/player/OptionsMotion.hpp"
#include "core/stages/Stage3BossTimelineContext.hpp"
#include "core/stages/Stage4PatternContext.hpp"
#include "core/stages/Stage4BossTimelineArithmetic.hpp"
namespace kaikeidou {
inline void stage4_boss_segment(StageTimeline& timeline,EnemyPool& enemies,ProjectilePools& projectiles,
 EffectPool& effects,PlayerState& player,PatternParameters& p,BossPhaseContext& phase,BossAllocationContext& allocation,BossStageContext& context,
 StagePatternContext& extra,Stage3BossTimelineContext& extended,Stage4PatternContext& stage4,EnemyDeathContext& death,StageResourceContext& resources,
 const std::uint32_t& character,Random& random,RandomPrecision precision,GameMath& math,StageBossServices& services,StageResourceServices& platform){
 (void)resources;(void)platform;using namespace stage4_boss_timeline_detail;using Number=binary_float::Number;
 const auto bits=static_cast<unsigned>(precision);const Arithmetic m{bits};const auto boss=phase.boss_index;
 const auto enemy=[&]()->Enemy&{return boss==0xffffffffu?context.enemy_prefix:enemies.enemies.at(boss);};
 const auto c=[](std::uint32_t a){return constant(a);};
 const auto integer=[&](unsigned i)->std::uint32_t&{if(i<5)return p.integers[i];if(i==5)return death.pattern_integer_5;if(i<20)return extra.integers_6_to_19[i-6];return stage4.integers_20_to_39.at(i-20);};
 const auto real_slot=[&](unsigned i)->std::uint64_t&{if(i<2)return p.reals[i];if(i<4)return context.extra_reals[i-2];if(i==4)return extra.real_4;if(i<10)return extended.reals_5_to_9[i-5];if(i<20)return extra.reals_10_to_19[i-10];return extended.reals_20_to_29.at(i-20);};
 const auto pick=[&](std::array<std::uint32_t,6> v){return stage4_boss_timeline_pick_integer(p.difficulty,v);};
 const auto real=[&](std::array<std::uint64_t,6> v){return stage4_boss_timeline_pick_real(p.difficulty,v);};
 const auto who=[&](std::array<std::uint32_t,3> v){return stage4_boss_timeline_pick_character(character,v);};
 const auto colors=[&](unsigned start){return std::array<std::uint32_t,3>{{integer(start),integer(start+1),integer(start+2)}};};
 const auto effect_at=[&](std::uint32_t kind,std::uint64_t x,std::uint64_t y,unsigned rgb){auto color=colors(rgb);auto packed=services.color(color[0],color[1],color[2]);allocate_effect(effects,projectiles.sound_triggers,{kind,packed,x,y});};
 const auto effect=[&](unsigned rgb){const auto y=enemy().position.y,x=enemy().position.x;effect_at(12,x,y,rgb);};
 const auto mark=[&](){enemy().animation = 3;enemy().animationTicks = 0;enemy().animationFrame = 0;};
 const auto move=[&](std::uint32_t y){enemy().behavior = 14;enemy().parameters.values[0] = c(0x6d1a60);enemy().parameters.values[1] = c(y);};
 const auto spawn=[&](unsigned rgb,std::uint32_t kind=22,std::uint32_t sound=41,std::uint32_t delayed=1,std::int32_t group=1,std::uint32_t blend=0){return allocate_projectile(projectiles,{kind,group,colors(rgb),blend,255,delayed,sound});};
 ProjectileLinks links(projectiles);
    const auto bullet=[&](std::uint32_t slot) -> Projectile& {return links[slot];};
 const auto r=[&](std::uint64_t offset){return m.q(offset);};const auto w=[&](std::uint64_t& offset,Number v){offset = m.store(v);};
 const auto emit=[&](ProjectileAllocation request,std::uint64_t x,std::uint64_t y,std::uint32_t count,std::uint64_t spacing,std::uint64_t speed,std::uint64_t angle,std::uint32_t absolute,std::uint32_t configuration){emit_projectiles(projectiles,{request,x,y,count,spacing,speed,angle,absolute,configuration},player.position.x,player.position.y,p,random,precision,math);};
 switch(timeline.subphase){
 case 0:
  if(timeline.frame==1){integer(0)=who({{255,64,64}});integer(1)=who({{64,64,255}});integer(2)=who({{64,255,64}});
   integer(10)=who({{64,64,255}});integer(11)=who({{64,255,64}});integer(12)=who({{255,64,64}});
   integer(20)=who({{64,255,64}});integer(21)=who({{255,64,64}});integer(22)=who({{64,64,255}});services.dialog(7);}
  break;
 case 1:
  if(timeline.frame==1)services.begin_boss_effect();else if(timeline.frame==41)effect(10);
  else if(timeline.frame==61){effect(20);mark();}
  else if(timeline.frame==101){allocation.field_a7ea5c=255;services.configure_phase(0,40,extra.boss_hp_multiplier*12000u,0xfffffff6u);enemy().behavior = 74;enemy().parameters.values[0] = 0;enemy().parameters.values[1] = 0;
   enemy().parameters.counters[0] = pick({{90,80,70,60,0,0}});enemy().parameters.values[2] = m.store(m.i(pick({{16,12,15,13,0,0}})));integer(3)=0;}
  break;
 case 2:
  if(timeline.frame==1)move(0x6d1d50);
  else if(timeline.frame==21){enemy().behavior = 77;mark();const bool easy=signed_word(p.difficulty)<=1;
   auto slot=spawn(10);if(slot!=-1){auto& b=bullet(static_cast<std::uint32_t>(slot));b.counters[0] = who({{1,2,0}});b.counters[1] = 0;b.counters[2] = 0xffffffffu;b.values[0] = easy?0:c(0x6d1860);b.values[1] = 0;b.values[2] = c(0x6d2588);b.values[3] = c(0x6d2668);b.position.x = c(easy?0x6d3120:0x6d1df0);b.position.y = b.values[2];b.behavior = 55;b.clearProtected = 1;if(!easy){b.animationTicks = 0;b.animationFrame = 0;}}
   slot=spawn(20);if(slot!=-1){auto& b=bullet(static_cast<std::uint32_t>(slot));b.counters[0] = who({{2,0,1}});b.counters[1] = 1;b.counters[2] = easy?0xfffffffeu:0xffffffffu;b.values[0] = easy?c(0x6d1860):0;b.values[1] = 0;b.values[2] = c(easy?0x6d19e8:0x6d2588);b.values[3] = c(easy?0x6d1b70:0x6d2668);b.position.x = c(easy?0x6d3118:0x6d1df8);b.position.y = b.values[2];b.behavior = 55;b.clearProtected = 1;if(!easy){b.animationTicks = 0;b.animationFrame = 0;}}
   integer(3)=pick({{9,6,4,3,0,0}});real_slot(0)=c(0x6d1de0);real_slot(1)=0;real_slot(2)=real({{c(0x6d1e40),c(0x6d1948),c(0x6d1b18),c(0x6d1ce0),0,0}});real_slot(3)=real({{c(0x6d1cf0),c(0x6d1cf0),c(0x6d3110),c(0x6d3110),0,0}});
  }else if(timeline.frame==61){switch(p.difficulty){case 0:copy_name(context.spell_name,name_6c653c);break;case 1:copy_name(context.spell_name,name_6c6558);break;case 2:copy_name(context.spell_name,name_6c6574);break;case 3:copy_name(context.spell_name,name_6c6588);break;}services.configure_phase(1,50,extra.boss_hp_multiplier*12000u,43);}
  else if(timeline.frame==130){const bool easy=signed_word(p.difficulty)<=1;effect_at(10,c(easy?0x6d3120:0x6d1df0),c(0x6d2588),10);effect_at(10,c(easy?0x6d3118:0x6d1df8),c(easy?0x6d19e8:0x6d2588),20);}
  break;
 case 3:
  if(timeline.frame==1)move(0x6b25b8);
  else if(timeline.frame==61){effect(20);mark();}
  else if(timeline.frame==101){services.configure_phase(0,40,extra.boss_hp_multiplier*9000u,0xfffffff6u);enemy().position.x = c(0x6d1a60);enemy().position.y = c(0x6b25b8);enemy().behavior = 75;enemy().parameters.values[0] = 0;enemy().parameters.values[1] = 0;
   enemy().parameters.values[2] = real({{c(0x6d1c80),c(0x6d25f0),c(0x6d1a98),c(0x6d2150),0,0}});enemy().parameters.values[3] = real({{c(0x6d1a00),c(0x6d1e40),c(0x6d1c80),c(0x6d1ff8),0,0}});enemy().parameters.counters[0] = pick({{5,4,3,3,0,0}});enemy().parameters.counters[1] = pick({{9,7,5,4,0,0}});enemy().parameters.counters[2] = pick({{7,4,3,3,0,0}});integer(3)=0;
  }else if(timeline.frame==161){effect(10);mark();}break;
 case 4:
  if(timeline.frame==1)move(0x6d1af0);else if(timeline.frame==61)effect(10);
  else if(timeline.frame==81){effect(20);mark();enemy().behavior = 0;enemy().position.x = c(0x6d1a60);enemy().position.y = c(0x6d1af0);
   for(unsigned side=0;side<2;++side){auto slot=spawn(side?20:10);if(slot!=-1){auto& b=bullet(static_cast<std::uint32_t>(slot));b.counters[0] = who(side?std::array<std::uint32_t,3>{{2,0,1}}:std::array<std::uint32_t,3>{{1,2,0}});b.counters[1] = side;b.position.x = c(side?0x6d3120:0x6d3118);b.position.y = c(0x6d1af0);b.behavior = 57;b.clearProtected = 1;b.animationTicks = 0;b.animationFrame = 0;
    if(b.counters[0]==0){b.velocity.x = c(0x6d3108);b.velocity.y = c(0x6d3100);}else if(b.counters[0]==1){b.velocity.x = c(0x6d1c90);b.velocity.y = c(0x6d25a8);}else{b.velocity.x = c(0x6d30f8);b.velocity.y = 0;}
   }}
   integer(3)=pick({{18,15,10,9,0,0}});real_slot(2)=0;real_slot(3)=c(0x6d1860);
   real_slot(4)=real({{c(0x6d30e8),c(0x6d30f0),c(0x6d19e0),c(0x6d2238),0,0}});real_slot(5)=real({{c(0x6d30e8),c(0x6d30f0),c(0x6d30d8),c(0x6d30e0),0,0}});real_slot(6)=real({{c(0x6d1a00),c(0x6d1b28),c(0x6d1ce8),c(0x6d1b18),0,0}});
   auto sine=math.sine(real_slot(2));real_slot(0)=m.store(m.add(m.mul(sine,m.q(real_slot(4))),m.q(real_slot(4))));sine=math.sine(real_slot(3));real_slot(1)=m.store(m.add(m.mul(sine,m.q(real_slot(5))),m.q(real_slot(5))));
  }else if(timeline.frame==121){switch(p.difficulty){case 0:copy_name(context.spell_name,name_6c659c);break;case 1:copy_name(context.spell_name,name_6c65bc);break;case 2:copy_name(context.spell_name,name_6c65dc);break;case 3:copy_name(context.spell_name,name_6c65f4);break;}services.configure_phase(1,50,extra.boss_hp_multiplier*24000u,47);
   for(std::uint32_t i=0;i<=7;++i){auto slot=spawn(10+10*(i%2),2,41,1,2,2);if(slot!=-1){auto& b=bullet(static_cast<std::uint32_t>(slot));auto a=m.store(m.mul(m.i(i),m.c(0x6d22d8)));auto cosine=math.cosine(a);b.position.x = m.store(m.add(m.mul(cosine,m.c(0x6d1d18)),m.c(0x6d1a60)));a=m.store(m.mul(m.i(i),m.c(0x6d22d8)));auto sine=math.sine(a);b.position.y = m.store(m.add(m.mul(sine,m.c(0x6d1d18)),m.c(0x6d1af0)));b.behavior = 58;
    auto dx=m.store(m.sub(m.q(b.position.x),m.c(0x6d1a60))),dy=m.store(m.sub(m.q(b.position.y),m.c(0x6d1af0)));b.values[0] = m.store(math.atan2(dy,dx));auto sq=m.store(m.add(m.mul(m.q(dx),m.q(dx)),m.mul(m.q(dy),m.q(dy))));b.values[1] = m.store(finite_square_root(sq,bits));b.values[2] = c(0x6d1860);b.counters[1] = 0u-(i%2)-1u;b.clearProtected = 1;b.age = 0xfffe7961u;
   }}
  }else if(timeline.frame==130){effect_at(10,c(0x6d3118),c(0x6d1af0),10);effect_at(10,c(0x6d3120),c(0x6d1af0),20);}
  if(signed_word(timeline.frame)>=81){auto saved=m.store(m.mul(m.q(real_slot(4)),m.q(real_slot(6))));auto sine=math.sine(real_slot(2));real_slot(0)=m.store(m.add(m.mul(sine,m.q(real_slot(4))),m.q(saved)));saved=m.store(m.mul(m.q(real_slot(5)),m.q(real_slot(6))));sine=math.sine(real_slot(3));real_slot(1)=m.store(m.add(m.mul(sine,m.q(real_slot(5))),m.q(saved)));real_slot(2)=m.store(m.add(m.q(real_slot(2)),m.c(0x6d2a58)));real_slot(3)=m.store(m.add(m.q(real_slot(3)),m.c(0x6d2a58)));}
  break;
 case 5:
  if(timeline.frame==1)move(0x6d1af0);else if(timeline.frame==41)effect(10);else if(timeline.frame==61){effect(20);mark();}
  else if(timeline.frame==101){services.configure_phase(0,40,extra.boss_hp_multiplier*8000u,0xfffffff6u);enemy().position.x = c(0x6d1a60);enemy().position.y = c(0x6d1af0);enemy().behavior = 76;enemy().parameters.values[0] = 0;enemy().parameters.values[1] = c(0x6d1860);enemy().parameters.counters[0] = pick({{15,14,13,12,0,0}});enemy().parameters.counters[1] = pick({{2,4,5,6,0,0}});w(enemy().parameters.values[2],m.div(m.c(0x6d2208),m.i(enemy().parameters.counters[1]+1u)));enemy().parameters.values[3] = c(0x6d19c8);enemy().parameters.values[4] = c(0x6d30d0);integer(3)=0;
   auto rate=real({{c(0x6d18b0),c(0x6d19d8),c(0x6d1880),c(0x6d2bb0),0,0}});real_slot(0)=m.store(m.mul(m.q(rate),m.c(0x6d2828)));rate=real({{c(0x6d18b0),c(0x6d19d8),c(0x6d1880),c(0x6d2bb0),0,0}});real_slot(1)=m.store(m.mul(m.q(rate),m.c(0x6d30c8)));rate=real({{c(0x6d19d8),c(0x6d1880),c(0x6d18f0),0x3ff0000000000000ull,0,0}});real_slot(2)=m.store(m.mul(m.q(rate),m.c(0x6d1880)));
  }break;
 case 6:
  if(timeline.frame==1){move(0x6d1aa8);integer(3)=pick({{7,6,5,4,0,0}});integer(4)=0;real_slot(0)=0x3ff0000000000000ull;real_slot(1)=real({{0x3ff0000000000000ull,c(0x6d1f50),c(0x6d1a00),c(0x6d2488),0,0}});real_slot(2)=0;}
  else if(timeline.frame==61)effect(10);
  else if(timeline.frame==81){effect(20);mark();enemy().behavior = 78;enemy().position.x = c(0x6d1a60);enemy().position.y = c(0x6d1aa8);
   for(unsigned side=0;side<2;++side){auto slot=spawn(side?20:10,22,41,1,3);if(slot!=-1){auto& b=bullet(static_cast<std::uint32_t>(slot));b.counters[0] = who(side?std::array<std::uint32_t,3>{{2,0,1}}:std::array<std::uint32_t,3>{{1,2,0}});b.counters[1] = side;b.values[0] = c(side?0x6d2998:0x6d2748);b.values[1] = c(0x6b25b8);b.values[2] = b.values[0];b.position.x = b.values[0];b.position.y = b.values[1];b.behavior = signed_word(p.difficulty)>1?61u:59u;b.clearProtected = 1;b.age = side?static_cast<std::uint32_t>(signed_word(integer(3))/2)+186u:94u;b.animationTicks = 0;b.animationFrame = 0;}}
  }else if(timeline.frame==121){switch(p.difficulty){case 0:copy_name(context.spell_name,name_6c660c);break;case 1:copy_name(context.spell_name,name_6c6634);break;case 2:copy_name(context.spell_name,name_6c665c);break;case 3:copy_name(context.spell_name,name_6c6684);break;}services.configure_phase(1,50,extra.boss_hp_multiplier*16000u,51);}
  else if(timeline.frame==130){effect_at(10,c(0x6d2748),c(0x6b25b8),10);effect_at(10,c(0x6d2998),c(0x6b25b8),20);}
  if(signed_word(timeline.frame)>=170)stage4_boss_timeline_ease_real(real_slot(0),c(signed_word(p.difficulty)<=1?0x6d1920:0x6d1ad8),c(0x6d1aa8),bits);
  break;
 case 7:if(timeline.frame==180){timeline.subphase=8;timeline.frame=0;p.game_frame=0;}break;
 case 8:
  if(character==0){
   if(timeline.frame==1)move(0x6d1a88);
   else if(timeline.frame==81){switch(p.difficulty){case 0:copy_name(context.spell_name,name_6c66ac);break;case 1:copy_name(context.spell_name,name_6c66c0);break;case 2:copy_name(context.spell_name,name_6c66d4);break;case 3:copy_name(context.spell_name,name_6c66e8);break;}services.configure_phase(1,60,20000,55);enemy().behavior = 0;enemy().position.x = c(0x6d1a60);enemy().position.y = c(0x6d1a88);effect(0);mark();}
   else if(timeline.frame==121){integer(3)=60;integer(4)=120;integer(5)=pick({{1,2,2,7,0,0}});integer(8)=pick({{1,1,2,7,0,0}});integer(6)=pick({{16,12,12,33,0,0}});integer(7)=pick({{17,17,21,41,0,0}});
    for(unsigned ring=0;ring<2;++ring){if(ring&&signed_word(p.difficulty)<2)break;const auto count_slot=ring?8u:5u;
     for(std::uint32_t i=0;signed_word(i)<=signed_word(integer(count_slot));++i){auto slot=spawn(0);if(slot!=-1){integer((ring?30u:20u)+i)=static_cast<std::uint32_t>(slot);auto& b=bullet(static_cast<std::uint32_t>(slot));b.counters[0] = 0;b.counters[1] = 0;b.values[0] = m.store(m.add(m.mul(m.div(m.c(0x6d2208),m.i(integer(count_slot)+1u)),m.i(i)),m.c(0x6d1de0)));b.values[1] = c(ring?0x6d1a60:0x6d1d78);b.values[2] = c(ring?0x6d1b60:0x6d1de0);
      auto cosine=math.cosine(b.values[0]);b.position.x = m.store(m.add(m.mul(cosine,m.q(b.values[1])),m.q(player.position.x)));auto sine=math.sine(b.values[0]);b.position.y = m.store(m.add(m.mul(sine,m.q(b.values[1])),m.q(player.position.y)));b.behavior = 25;b.clearProtected = 1;b.age = quotient(integer(ring?7:6),integer(count_slot)+1u)*i;b.animationTicks = 0;b.animationFrame = 0;
     }}
    }
   }
   if(signed_word(timeline.frame)>=121){for(unsigned ring=0;ring<2;++ring){if(ring&&signed_word(p.difficulty)<2)break;
    // 原外环更新也读取integer5，保留创建时使用integer8的差异。
    for(std::uint32_t i=0;signed_word(i)<=signed_word(integer(5));++i){auto& b=bullet(integer((ring?30u:20u)+i));auto cosine=math.cosine(b.values[0]);b.position.x = m.store(m.add(m.mul(cosine,m.q(b.values[1])),m.q(player.position.x)));auto sine=math.sine(b.values[0]);b.position.y = m.store(m.add(m.mul(sine,m.q(b.values[1])),m.q(player.position.y)));sine=math.sine(b.values[2]);auto turn=m.add(m.mul(sine,m.c(0x6d1fa0)),m.c(0x6d1810));b.values[0] = m.store(ring?m.sub(m.q(b.values[0]),turn):m.add(turn,m.q(b.values[0])));b.values[2] = m.store(m.add(m.q(b.values[2]),m.c(ring?0x6d30c0:0x6d1ab8)));
     if(signed_word(timeline.frame)>=300&&remainder(b.age,integer(ring?7:6))==0){const bool alternate=b.counters[1]!=0;const auto rgb=ring?(alternate?std::array<std::uint32_t,3>{{0,128,255}}:std::array<std::uint32_t,3>{{255,128,0}}):(alternate?std::array<std::uint32_t,3>{{220,0,220}}:std::array<std::uint32_t,3>{{255,0,0}});const auto y=b.position.y,x=b.position.x;emit({16,2,rgb,0,255,1,41},x,y,1,0,c(alternate?0x6d2130:0x6d1b28),alternate?c(ring?0x6d1de0:0x6d1b60):0,0,53);b.counters[1] = 1u-b.counters[1];}
    }
   }}
  }else if(character==1){
   if(timeline.frame==1)move(0x6d2240);
   else if(timeline.frame==81){switch(p.difficulty){case 0:copy_name(context.spell_name,name_6c66fc);break;case 1:copy_name(context.spell_name,name_6c6720);break;case 2:copy_name(context.spell_name,name_6c6744);break;case 3:copy_name(context.spell_name,name_6c6760);break;}services.configure_phase(1,60,17000,59);enemy().behavior = 0;enemy().position.x = c(0x6d1a60);enemy().position.y = c(0x6d2240);effect(0);mark();}
   else if(timeline.frame==121){auto slot=spawn(0);if(slot!=-1){integer(3)=static_cast<std::uint32_t>(slot);auto& b=bullet(static_cast<std::uint32_t>(slot));b.counters[0] = 1;b.counters[1] = 0;b.values[0] = c(0x6d1a60);b.values[1] = c(0x6d1d00);b.values[2] = 0;b.values[3] = 0;b.values[4] = c(0x6d1960);b.position.x = b.values[0];b.position.y = b.values[1];b.behavior = 25;b.clearProtected = 1;b.contactDisabled = 1;b.animationTicks = 0;b.animationFrame = 0;}
    const std::array<std::array<std::uint32_t,3>,6> palette{{{{255,0,255}},{{255,0,0}},{{255,255,0}},{{0,255,0}},{{0,255,255}},{{0,0,255}}}};
    for(unsigned i=0;i<6;++i){slot=allocate_projectile(projectiles,{25,2,palette[i],0,255,1,41});if(slot!=-1){integer(5+i)=static_cast<std::uint32_t>(slot);auto& b=bullet(static_cast<std::uint32_t>(slot));b.values[0] = c(0x6d1a60);b.values[1] = c(0x6d1d00);b.behavior = 25;b.clearProtected = 1;b.contactDisabled = 1;}}
    integer(4)=pick({{52,40,30,22,0,0}});
   }
   if(signed_word(timeline.frame)>=121){auto& center=bullet(integer(3));const bool easy=signed_word(p.difficulty)<=1;const auto mode=center.counters[1];const auto state=mode<3?mode:3u;
    const std::array<std::uint32_t,4> target_x=easy?std::array<std::uint32_t,4>{{0x6d22b0,0x6d1e48,0x6d29a8,0x6d22c8}}:std::array<std::uint32_t,4>{{0x6d23e0,0x6d1ae8,0x6d23e0,0x6d1ae8}};
    const std::array<std::uint32_t,4> target_y=easy?std::array<std::uint32_t,4>{{0x6d1aa8,0x6d1d00,0x6d1aa8,0x6d1d00}}:std::array<std::uint32_t,4>{{0x6d1ae8,0x6d1ae8,0x6d1a50,0x6d1a50}};
    center.values[0] = ease_option_value(center.values[0],c(target_x[state]),c(easy?0x6d1ae8:0x6d1aa8),bits);center.values[1] = ease_option_value(center.values[1],c(target_y[state]),c(easy?0x6d1aa8:state%2?0x6d1aa8:0x6d1a88),bits);
    auto sine=math.sine(center.values[4]);auto turn=m.add(m.mul(sine,m.c(0x6d2370)),m.c(0x6d1b70));center.values[2] = m.store(m.sub(m.q(center.values[2]),turn));center.values[4] = m.store(m.add(m.q(center.values[4]),m.c(0x6d2878)));center.values[3] = m.store(m.add(m.q(center.values[3]),m.c(0x6d30b8)));center.position.x = ease_option_value(center.position.x,center.values[0],c(0x6d1aa8),bits);center.position.y = ease_option_value(center.position.y,center.values[1],c(easy?0x6d1ae8:0x6d1aa8),bits);
    sine=math.sine(center.values[3]);const auto radius=m.store(m.mul(sine,m.c(0x6d1d78)));
    for(unsigned i=0;i<6;++i){auto& b=bullet(integer(5+i));const auto angle=m.store(m.add(m.mul(m.i(i),m.c(0x6d2750)),m.q(center.values[2])));auto cosine=math.cosine(angle);b.position.x = m.store(m.add(m.mul(cosine,m.q(radius)),m.q(center.position.x)));sine=math.sine(angle);b.position.y = m.store(m.add(m.mul(sine,m.q(radius)),m.q(center.position.y)));}
    if(signed_word(timeline.frame)>=(easy?180:260)&&remainder(timeline.frame,integer(4))==0){const auto dx=m.store(m.sub(m.q(player.position.x),m.q(center.position.x))),dy=m.store(m.sub(m.q(player.position.y),m.q(center.position.y)));const auto angle=m.store(math.atan2(dy,dx));const std::array<std::array<std::uint32_t,3>,6> palette{{{{255,0,255}},{{255,0,0}},{{255,255,0}},{{0,255,0}},{{0,255,255}},{{0,0,255}}}};
     for(unsigned i=0;i<6;++i){auto slot=allocate_projectile(projectiles,{25,2,palette[i],1,128,1,41});if(slot!=-1){auto& b=bullet(static_cast<std::uint32_t>(slot));b.position.x = bullet(integer(5+i)).position.x;b.position.y = bullet(integer(5+i)).position.y;auto cosine=math.cosine(angle);b.velocity.x = m.store(m.mul(cosine,m.c(0x6d1b28)));sine=math.sine(angle);b.velocity.y = m.store(m.mul(sine,m.c(0x6d1b28)));b.behavior = 63;}}
    }
    if(remainder(timeline.frame,200)==0){center.counters[1] = center.counters[1]+1u;if(center.counters[1]==4)center.counters[1] = 0;}
   }
  }else{
   if(timeline.frame==1)move(0x6b25b8);else if(timeline.frame==60)mark();
   else if(timeline.frame==81){switch(p.difficulty){case 0:copy_name(context.spell_name,name_6c677c);break;case 1:copy_name(context.spell_name,name_6c67a0);break;case 2:copy_name(context.spell_name,name_6c67c4);break;case 3:copy_name(context.spell_name,name_6c67dc);break;}services.configure_phase(1,60,22000,63);enemy().behavior = 0;enemy().position.x = c(0x6d1a60);enemy().position.y = c(0x6b25b8);integer(3)=40;integer(4)=integer(3)+150u;integer(5)=pick({{16,24,15,17,0,0}});integer(6)=0u-pick({{120,120,200,200,0,0}});real_slot(0)=real({{c(0x6d1ad0),c(0x6d1ff8),c(0x6d1ff8),c(0x6d1ff8),0,0}});}
   if(signed_word(p.difficulty)<=1){if(timeline.frame==100){auto slot=spawn(0,22,41,0);auto& b=bullet(static_cast<std::uint32_t>(slot));if(slot!=-1){b.counters[0] = 2;b.values[0] = c(0x6d1af0);b.values[2] = c(0x6d25a8);b.position.x = c(0x6d1a60);b.position.y = c(0x6d1ae0);b.behavior = 64;b.clearProtected = 1;b.animationTicks = 0;b.animationFrame = 0;}const auto y=b.values[0],x=b.position.x;effect_at(10,x,y,0);}}
   else if(timeline.frame==100){
    if(p.difficulty==3){auto slot=spawn(0,22,41,0);auto& b=bullet(static_cast<std::uint32_t>(slot));if(slot!=-1){b.counters[0] = 2;b.values[0] = c(0x6d1af0);b.values[2] = c(0x6d30b0);b.position.x = c(0x6d1a60);b.position.y = c(0x6d1ae0);b.behavior = 64;b.clearProtected = 1;b.animationTicks = 0;b.animationFrame = 0;}const auto y=b.values[0],x=b.position.x;effect_at(10,x,y,0);}
    for(unsigned side=0;side<2;++side){auto slot=spawn(0,22,41,0);auto& b=bullet(static_cast<std::uint32_t>(slot));if(slot!=-1){b.counters[0] = 2;b.values[0] = m.store(m.i(p.difficulty==2?200u:90u));b.values[2] = c(0x6d25a8);b.position.x = m.store(m.i(side?(p.difficulty==2?302u:332u):(p.difficulty==2?82u:52u)));b.position.y = c(0x6d1ae0);b.behavior = 64;b.clearProtected = 1;b.animationTicks = 0;b.animationFrame = 0;}const auto y=b.values[0],x=b.position.x;effect_at(10,x,y,0);}
   }
  }
  break;
 case 9:if(timeline.frame==32)services.retire_boss(0);else if(timeline.frame==196)services.dialog(8);break;
 case 10:if(timeline.frame==1)services.award_stage_clear();else if(timeline.frame==200){++death.stage;timeline.part=0;timeline.subphase=0;timeline.frame=0;p.game_frame=0;services.change_stage_resources(death.stage);}break;
 default:break;
 }
}
}
