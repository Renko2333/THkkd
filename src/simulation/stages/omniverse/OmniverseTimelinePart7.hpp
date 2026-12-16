#pragma once
#include "simulation/boss/BossState.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/math/CrtSse2Trig.hpp"
#include "simulation/stages/omniverse/OmniverseTimelineEngine.hpp"
namespace kaikeidou::omniverse_timeline_detail {
inline void Engine::part7(){
 if(t().subphase==0){if(frame()==1){if(s.player.continues==0)actions.output.playMusic(14);boss=static_cast<std::uint32_t>(actions.spawnBoss(7));const auto x=extended::byPilot(s.stage.character,{{192,999999,192}});enemy().position.x = m.store(m.integer(x));const auto y=extended::byPilot(s.stage.character,{{0u-30u,0u-999999u,0u-30u}});enemy().position.y = m.store(m.integer(y));if(character()==1)enemy().behavior = 0;else{enemy().behavior = 14;enemy().parameters.values[0] = crt_sse2::bits(192.0);const auto target=extended::byPilot(s.stage.character,{{80,80,224}});enemy().parameters.values[1] = m.store(m.integer(target));}}
  else if(frame()==10){if(character()!=1)actions.beginBossEffect();}else if(frame()==60){t().subphase=1;reset(0xffffffffu);}return;}
 if(t().subphase!=1)return;if(character()==0)part7_reimu();else if(character()==1)part7_marisa();else part7_sanae();
}
inline void Engine::part7_reimu(){
 if(frame()==0){actions.beginAttack(90,0,spells::BlackStar);return;}if(frame()==100){effect(12,{{255,255,255}});return;}if(frame()!=140)return;
 effect(14,{{255,255,255}});const auto slot=allocate(18,0,{{255,255,255}},0,1);if(slot!=-1){auto& b=bullet(static_cast<std::uint32_t>(slot));b.position.x = enemy().position.x;b.position.y = enemy().position.y;const auto value=rnd(6283.0);b.values[0] = m.store(m.mul(value,m.constant(0.001)));b.counters[0] = 0;b.behavior = 219;b.clearProtected = 1;}
 for(unsigned i=0;i<12;++i)for(unsigned arm=0;arm<5;++arm){const auto speed=m.store(m.add(m.mul(m.integer(i),m.constant(0.5)),m.constant(3.5)));const auto y=arm==0?enemy().position.y:m.store(m.add(m.load(enemy().position.y),m.constant(arm<3?8.0:20.0)));const auto x=arm==0?enemy().position.x:m.store(arm%2?m.add(m.load(enemy().position.x),m.constant(arm<3?35.0:80.0)):m.sub(m.load(enemy().position.x),m.constant(arm<3?35.0:80.0)));emit({{11,0,{{240,240,240}},0,255,1,41},x,y,1,0,speed,0,0,0});}
 enemy().behavior = 0;enemy().position.x = crt_sse2::bits(999999.0);enemy().position.y = crt_sse2::bits(-999999.0);
}
inline void Engine::part7_marisa(){
 if(frame()==0){actions.beginAttack(60,0,spells::LifeAndDeath);s.boss.attack.ringPhase=0;integer(1)=0;integer(2)=41;integer(3)=1;}
 else if(frame()==100)effect_at(10,{{255,255,255}},crt_sse2::bits(192.0),crt_sse2::bits(140.0));
 else if(frame()==140){effect_at(14,{{255,255,255}},crt_sse2::bits(192.0),crt_sse2::bits(140.0));const auto slot=allocate(30,0,{{255,255,255}},0,1);if(slot!=-1){auto& b=bullet(static_cast<std::uint32_t>(slot));b.position.x = crt_sse2::bits(192.0);b.position.y = crt_sse2::bits(140.0);b.behavior = 224;b.clearProtected = 1;b.angle = 0x3ff0000000000000ull;}}
 else if(frame()==300)effect_at(10,{{255,255,255}},crt_sse2::bits(192.0),crt_sse2::bits(140.0));
 if(signed_frame()<200||signedWord(integer(2))<1)return;--integer(2);if(integer(2)==40)effect_at(10,{{0,0,0}},crt_sse2::bits(192.0),crt_sse2::bits(140.0));else if(integer(2)==0){effect_at(14,{{0,0,0}},crt_sse2::bits(192.0),crt_sse2::bits(140.0));const auto slot=static_cast<std::uint32_t>(actions.spawnBoss(7));auto& e=enemy_at(slot);e.behavior = 144;e.position.x = crt_sse2::bits(192.0);e.position.y = crt_sse2::bits(140.0);e.maxHp = 50;e.hp = 50;e.parameters.counters[0] = 38;e.parameters.counters[1] = 0;integer(0)=slot;s.boss.attack.kind=AttackKind::Spell;s.boss.attack.enemyIndex=0;}
}
}
