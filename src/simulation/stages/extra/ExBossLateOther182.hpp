#pragma once
#include "simulation/math/Trigonometry.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/stages/extra/ExBossLateOtherEngine.hpp"
namespace kaikeidou { namespace ex_boss_late_other_detail {
inline void Engine::normal182(){auto value=trig::cosine(b().values[0]);b().position.x = m.store(m.add(m.mul(value,m.load(b().values[1])),m.load(real(0))));value=trig::sine(b().values[0]);b().position.y = m.store(m.add(m.mul(value,m.load(b().values[1])),m.load(real(1))));
 if(signedWord(bossHp())>18000){b().values[0] = m.store(m.add(m.load(b().values[0]),m.constant(0.009)));if(signedRemainder(p.integers[2]+b().counters[2],120)>39||signedRemainder(p.integers[2],2)!=0)return;}
 else if(signedWord(bossHp())>9000){b().values[0] = m.store(m.add(m.load(b().values[0]),m.constant(0.012)));if(signedRemainder(p.integers[2]+b().counters[2],45)>9||signedRemainder(p.integers[2],2)!=0)return;}
 else{b().values[0] = m.store(m.add(m.load(b().values[0]),m.constant(0.015)));if(signedRemainder(p.integers[2],80)>44||signedRemainder(p.integers[2],2)!=0)return;}
 const auto slot=allocate_projectile(pool,{9,0,{{255,0,0}},2,255,1,41});if(slot==-1)return;auto& c=at(static_cast<std::uint32_t>(slot));c.counters[0] = index;c.counters[1] = b().counters[0];interpolate(pool,c,p.integers[0],m);c.behavior = ProjectileBehavior::FutureShard;
}
}}
