#pragma once
#include "core/math/CrtSse2Trig.hpp"
#include "simulation/math/Angles.hpp"
#include "core/stages/ExBossLateOtherEngine.hpp"
namespace kaikeidou { namespace ex_boss_late_other_detail {
inline void Engine::normal185(){
 if(b().counters[0]==0){auto value=math.cosine(b().values[0]);b().position.x = m.store(m.add(m.mul(value,m.c(3.5)),m.q(b().position.x)));value=math.sine(b().values[0]);b().position.y = m.store(m.add(m.mul(value,m.c(3.5)),m.q(b().position.y)));b().values[0] = m.store(m.add(m.q(b().values[0]),m.q(b().values[1])));if(compare(m.i(0),m.q(b().position.y))>0||compare(m.c(448.0),m.q(b().position.y))<0||compare(m.i(0),m.q(b().position.x))>0||compare(m.c(384.0),m.q(b().position.x))<0){b().counters[0] = 1;b().age = 0xffffffffu;}return;}
 if(b().counters[0]!=1||remainder(b().age,2)!=0)return;
 const auto slot=allocate_projectile(pool,{9,0,{{0,0,255}},2,255,1,41});if(slot!=-1){auto& c=at(static_cast<std::uint32_t>(slot));c.position.x = b().position.x;c.position.y = b().position.y;c.values[0] = m.store(m.add(m.q(b().values[0]),m.c(angle::pi)));auto v=m.q(b().values[1]);v.negative=!v.negative;c.values[1] = m.store(v);c.behavior = 186;}
 if(b().age!=38)return;
 const auto emit=[&](std::uint32_t count,double spacing,double speed,std::uint64_t angle,std::uint32_t absolute){ex_boss_late_other_emit(pool,{{16,0,{{0,0,255}},0,255,1,41},b().position.x,b().position.y,count,crt_sse2::bits(spacing),crt_sse2::bits(speed),angle,absolute,0},player,p,random,precision,math);};
 if(b().counters[1]==2)emit(19,0.33069396353576846,1.8,0,0);
 else if(b().counters[1]==1){emit(11,0.5711986642890546,1.7,crt_sse2::bits(0.5235987755983),0);const auto angle=m.store(m.mul(random.real_number(crt_sse2::bits(6283.0),precision),m.c(0.001)));emit(9,0.6981317007977333,1.3,angle,1);}
 else{emit(11,0.5711986642890546,2.5,0,0);auto angle=m.store(m.mul(random.real_number(crt_sse2::bits(6283.0),precision),m.c(0.001)));emit(8,angle::quarterPi,2.0,angle,1);angle=m.store(m.mul(random.real_number(crt_sse2::bits(6283.0),precision),m.c(0.001)));emit(7,0.8975979010256572,1.5,angle,1);}b().state = 0;
}
inline void Engine::normal187(){const auto angle=m.store(m.add(m.c(-angle::halfPi),m.q(b().values[0])));auto value=math.cosine(angle);b().position.x = m.store(m.add(m.mul(value,m.q(b().values[2])),m.c(192.0)));value=math.sine(angle);b().position.y = m.store(m.add(m.mul(value,m.q(b().values[2])),m.c(140.0)));
 if(age()<=19){b().values[2] = ease_option_value(b().values[2],b().values[3],crt_sse2::bits(8.0),m.precision);return;}
 if(age()>=200){b().values[2] = ease_option_value(b().values[2],0,crt_sse2::bits(10.0),m.precision);if(compare(m.c(16.0),m.q(b().values[2]))>0)remove_projectile(pool,index,100);return;}
 if(b().counters[0]==1&&remainder(b().age,8)==0){const auto slot=allocate_projectile(pool,{9,0,{{0,255,0}},2,255,1,41});if(slot!=-1){auto& c=at(static_cast<std::uint32_t>(slot));c.values[0] = angle;c.values[1] = 0;c.values[2] = crt_sse2::bits(compare(m.i(0),m.q(b().values[1]))<=0?0.02:-0.02);c.values[3] = b().values[2];value=math.cosine(c.values[0]);c.position.x = m.store(m.add(m.mul(value,m.q(c.values[3])),m.c(192.0)));value=math.sine(c.values[0]);c.position.y = m.store(m.add(m.mul(value,m.q(c.values[3])),m.c(140.0)));c.behavior = 188;c.age = b().age-200u;}}
 b().values[0] = ease_option_value(b().values[0],b().values[1],b().values[4],m.precision);
}
inline void Engine::normal188(){if(age()<0)return;auto value=math.cosine(b().values[0]);b().position.x = m.store(m.add(m.mul(value,m.q(b().values[3])),m.c(192.0)));value=math.sine(b().values[0]);b().position.y = m.store(m.add(m.mul(value,m.q(b().values[3])),m.c(140.0)));b().values[0] = m.store(m.add(m.q(b().values[0]),m.q(b().values[1])));b().values[1] = ease_option_value(b().values[1],b().values[2],crt_sse2::bits(60.0),m.precision);if(compare(m.c(-7.8539816339745006),m.q(b().values[0]))>0||compare(m.c(4.7123889803847),m.q(b().values[0]))<0)remove_projectile(pool,index,0);}
}}
