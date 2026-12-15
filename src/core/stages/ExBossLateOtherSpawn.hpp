#pragma once
#include "core/stages/ExBossLateOtherEngine.hpp"
namespace kaikeidou { namespace ex_boss_late_other_detail {
inline void Engine::normal185(){
 if(b().counters[0]==0){auto value=math.cosine(b().values[0]);b().position.x = m.store(m.add(m.mul(value,m.c(0x6d1c90)),m.q(b().position.x)));value=math.sine(b().values[0]);b().position.y = m.store(m.add(m.mul(value,m.c(0x6d1c90)),m.q(b().position.y)));b().values[0] = m.store(m.add(m.q(b().values[0]),m.q(b().values[1])));if(compare(m.i(0),m.q(b().position.y))>0||compare(m.c(0x6d19a0),m.q(b().position.y))<0||compare(m.i(0),m.q(b().position.x))>0||compare(m.c(0x6d1cb0),m.q(b().position.x))<0){b().counters[0] = 1;b().age = 0xffffffffu;}return;}
 if(b().counters[0]!=1||remainder(b().age,2)!=0)return;
 const auto slot=allocate_projectile(pool,{9,0,{{0,0,255}},2,255,1,41});if(slot!=-1){auto& c=at(static_cast<std::uint32_t>(slot));c.position.x = b().position.x;c.position.y = b().position.y;c.values[0] = m.store(m.add(m.q(b().values[0]),m.c(0x6d1860)));auto v=m.q(b().values[1]);v.negative=!v.negative;c.values[1] = m.store(v);c.behavior = 186;}
 if(b().age!=38)return;
 const auto emit=[&](std::uint32_t count,std::uint32_t spacing,std::uint32_t speed,std::uint64_t angle,std::uint32_t absolute){ex_boss_late_other_emit(pool,{{16,0,{{0,0,255}},0,255,1,41},b().position.x,b().position.y,count,constant(spacing),constant(speed),angle,absolute,0},player,p,random,precision,math);};
 if(b().counters[1]==2)emit(19,0x6d2d60,0x6d1ff8,0,0);
 else if(b().counters[1]==1){emit(11,0x6d27b0,0x6d1c80,constant(0x6d2140),0);const auto angle=m.store(m.mul(random.real_number(constant(0x6d1c60),precision),m.c(0x6d1950)));emit(9,0x6d2290,0x6d2488,angle,1);}
 else{emit(11,0x6d27b0,0x6d1b18,0,0);auto angle=m.store(m.mul(random.real_number(constant(0x6d1c60),precision),m.c(0x6d1950)));emit(8,0x6d22d8,0x6d1948,angle,1);angle=m.store(m.mul(random.real_number(constant(0x6d1c60),precision),m.c(0x6d1950)));emit(7,0x6d2970,0x6d1ad0,angle,1);}b().state = 0;
}
inline void Engine::normal187(){const auto angle=m.store(m.add(m.c(0x6d1de0),m.q(b().values[0])));auto value=math.cosine(angle);b().position.x = m.store(m.add(m.mul(value,m.q(b().values[2])),m.c(0x6d1a60)));value=math.sine(angle);b().position.y = m.store(m.add(m.mul(value,m.q(b().values[2])),m.c(0x6d1f08)));
 if(age()<=19){b().values[2] = ease_option_value(b().values[2],b().values[3],constant(0x6d18e8),m.precision);return;}
 if(age()>=200){b().values[2] = ease_option_value(b().values[2],0,constant(0x6d1898),m.precision);if(compare(m.c(0x6d1e20),m.q(b().values[2]))>0)remove_projectile(pool,index,100);return;}
 if(b().counters[0]==1&&remainder(b().age,8)==0){const auto slot=allocate_projectile(pool,{9,0,{{0,255,0}},2,255,1,41});if(slot!=-1){auto& c=at(static_cast<std::uint32_t>(slot));c.values[0] = angle;c.values[1] = 0;c.values[2] = constant(compare(m.i(0),m.q(b().values[1]))<=0?0x6d1a08:0x6d2350);c.values[3] = b().values[2];value=math.cosine(c.values[0]);c.position.x = m.store(m.add(m.mul(value,m.q(c.values[3])),m.c(0x6d1a60)));value=math.sine(c.values[0]);c.position.y = m.store(m.add(m.mul(value,m.q(c.values[3])),m.c(0x6d1f08)));c.behavior = 188;c.age = b().age-200u;}}
 b().values[0] = ease_option_value(b().values[0],b().values[1],b().values[4],m.precision);
}
inline void Engine::normal188(){if(age()<0)return;auto value=math.cosine(b().values[0]);b().position.x = m.store(m.add(m.mul(value,m.q(b().values[3])),m.c(0x6d1a60)));value=math.sine(b().values[0]);b().position.y = m.store(m.add(m.mul(value,m.q(b().values[3])),m.c(0x6d1f08)));b().values[0] = m.store(m.add(m.q(b().values[0]),m.q(b().values[1])));b().values[1] = ease_option_value(b().values[1],b().values[2],constant(0x6d1aa8),m.precision);if(compare(m.c(0x6d1f00),m.q(b().values[0]))>0||compare(m.c(0x6d1ea8),m.q(b().values[0]))<0)remove_projectile(pool,index,0);}
}}
