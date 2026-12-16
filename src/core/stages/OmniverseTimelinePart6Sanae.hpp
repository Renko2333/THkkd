#pragma once
#include "core/math/CrtSse2Trig.hpp"
#include "simulation/math/Angles.hpp"
#include "core/stages/OmniverseTimelineEngine.hpp"
namespace kaikeidou::omniverse_timeline_detail {
inline void Engine::part6_sanae(){
 if(frame()==0){actions.beginAttack(60,0,spells::SaltAndLight);}
 else if(frame()==60)effect(12,{{0,0,255}});
 else if(frame()==100){real(0)=crt_sse2::bits(192.0);real(1)=crt_sse2::bits(0.05);real(2)=0;const auto slot=allocate(18,0,{{0,0,255}},2,1);if(slot!=-1){auto& b=bullet(static_cast<std::uint32_t>(slot));b.position.x = enemy().position.x;b.position.y = enemy().position.y;b.behavior = 214;b.clearProtected = 1;b.speed = 0;const auto value=random_integer(1);b.counters[0] = value;b.values[0] = b.counters[0]!=0?crt_sse2::bits(angle::pi):0;b.values[1] = 0;}enemy().animation = 0;}
 else if(frame()==110)enemy().parameters.values[1] = crt_sse2::bits(648.0);
 else if(frame()==200){enemy().position.x = crt_sse2::bits(-200.0);enemy().parameters.values[0] = enemy().position.x;}
 else if(frame()==1500){real(1)=crt_sse2::bits(0.045);real(2)=0;}
 else if(frame()==1600){enemy().position.x = crt_sse2::bits(192.0);enemy().position.y = crt_sse2::bits(-200.0);enemy().parameters.values[0] = enemy().position.x;enemy().parameters.values[1] = crt_sse2::bits(80.0);s.boss_presentation.spell_ring_reals[0]=enemy().position.x;s.boss_presentation.spell_ring_reals[1]=enemy().position.y;}
 else if(frame()==1660)effect(12,{{255,0,0}});
 else if(frame()==1700){const auto slot=allocate(18,0,{{255,0,0}},2,1);if(slot!=-1){auto& b=bullet(static_cast<std::uint32_t>(slot));b.position.x = enemy().position.x;b.position.y = enemy().position.y;b.behavior = 216;b.clearProtected = 1;b.values[0] = crt_sse2::bits(15.0);b.values[1] = b.position.x;b.values[2] = b.position.y;b.values[3] = crt_sse2::bits(0.4);b.counters[0] = 90;}enemy().animation = 0;}
 else if(frame()==1710)enemy().parameters.values[1] = crt_sse2::bits(-200.0);
 else if(frame()==2900){enemy().position.x = m.store(m.integer(le(m.constant(192.0),m.load(s.player.position.x))?0u-200u:584u));enemy().position.y = crt_sse2::bits(192.0);enemy().parameters.values[0] = m.store(m.integer(ge(m.constant(192.0),m.load(enemy().position.x))?30u:354u));enemy().parameters.values[1] = enemy().position.y;s.boss_presentation.spell_ring_reals[0]=enemy().position.x;s.boss_presentation.spell_ring_reals[1]=enemy().position.y;}
 else if(frame()==2960)effect(12,{{0,255,0}});
 else if(frame()==3000){const auto slot=allocate(18,0,{{0,255,0}},2,1);if(slot!=-1){auto& b=bullet(static_cast<std::uint32_t>(slot));b.position.x = enemy().position.x;b.position.y = enemy().position.y;b.behavior = 218;b.clearProtected = 1;}enemy().animation = 0;}
 if(signed_frame()>=100){real(1)=m.store(m.mul(m.load(real(1)),m.constant(0.998)));if(signed_frame()<1500)real(2)=m.store(m.add(m.load(real(2)),m.constant(0.0085)));}
}
}
