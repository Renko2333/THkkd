#pragma once
#include "core/stages/OmniverseTimelineEngine.hpp"
namespace kaikeidou::omniverse_timeline_detail {
inline void Engine::part6_sanae(){
 if(frame()==0){name(0x6c5c00);services.configure_phase(1,60,0,163);}
 else if(frame()==60)effect(12,{{0,0,255}});
 else if(frame()==100){real(0)=constant(0x6d1a60);real(1)=constant(0x6d1918);real(2)=0;const auto slot=allocate(18,0,{{0,0,255}},2,1);if(slot!=-1){auto& b=bullet(static_cast<std::uint32_t>(slot));b.position.x = enemy().position.x;b.position.y = enemy().position.y;b.behavior = 214;b.clearProtected = 1;b.speed = 0;const auto value=random_integer(1);b.counters[0] = value;b.values[0] = b.counters[0]!=0?constant(0x6d1860):0;b.values[1] = 0;}enemy().animation = 0;}
 else if(frame()==110)enemy().parameters.values[1] = constant(0x6d20d8);
 else if(frame()==200){enemy().position.x = constant(0x6d2090);enemy().parameters.values[0] = enemy().position.x;}
 else if(frame()==1500){real(1)=constant(0x6d2ad8);real(2)=0;}
 else if(frame()==1600){enemy().position.x = constant(0x6d1a60);enemy().position.y = constant(0x6d2090);enemy().parameters.values[0] = enemy().position.x;enemy().parameters.values[1] = constant(0x6d1a90);s.presentation.spell_ring_reals[0]=enemy().position.x;s.presentation.spell_ring_reals[1]=enemy().position.y;}
 else if(frame()==1660)effect(12,{{255,0,0}});
 else if(frame()==1700){const auto slot=allocate(18,0,{{255,0,0}},2,1);if(slot!=-1){auto& b=bullet(static_cast<std::uint32_t>(slot));b.position.x = enemy().position.x;b.position.y = enemy().position.y;b.behavior = 216;b.clearProtected = 1;b.values[0] = constant(0x6d1ba8);b.values[1] = b.position.x;b.values[2] = b.position.y;b.values[3] = constant(0x6d18e0);b.counters[0] = 90;}enemy().animation = 0;}
 else if(frame()==1710)enemy().parameters.values[1] = constant(0x6d2090);
 else if(frame()==2900){enemy().position.x = m.store(m.i(le(m.c(0x6d1a60),m.q(s.player.position.x))?0u-200u:584u));enemy().position.y = constant(0x6d1a60);enemy().parameters.values[0] = m.store(m.i(ge(m.c(0x6d1a60),m.q(enemy().position.x))?30u:354u));enemy().parameters.values[1] = enemy().position.y;s.presentation.spell_ring_reals[0]=enemy().position.x;s.presentation.spell_ring_reals[1]=enemy().position.y;}
 else if(frame()==2960)effect(12,{{0,255,0}});
 else if(frame()==3000){const auto slot=allocate(18,0,{{0,255,0}},2,1);if(slot!=-1){auto& b=bullet(static_cast<std::uint32_t>(slot));b.position.x = enemy().position.x;b.position.y = enemy().position.y;b.behavior = 218;b.clearProtected = 1;}enemy().animation = 0;}
 if(signed_frame()>=100){real(1)=m.store(m.mul(m.q(real(1)),m.c(0x6d2c40)));if(signed_frame()<1500)real(2)=m.store(m.add(m.q(real(2)),m.c(0x6d1f10)));}
}
}
