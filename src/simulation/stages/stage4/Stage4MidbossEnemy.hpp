// 原敌68；按成功分配逐次随机，第二次除法故障保留已生成的弹。
#pragma once
#include "simulation/effects/Sound.hpp"
#include "simulation/math/Trigonometry.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/math/PreciseMath.hpp"
#include "simulation/math/CrtSse2Trig.hpp"
#include "simulation/enemy/EnemyPool.hpp"
#include "simulation/projectile/ProjectilePool.hpp"
namespace kaikeidou {
inline void update_stage4_midboss_enemy(Enemy& e,ProjectilePools& pool,std::uint64_t,std::uint64_t py,StageState& p,
 Random& random,RandomPrecision precision){
 const PreciseMath m{static_cast<unsigned>(precision)};const auto q=[&](std::uint64_t o){return m.load(o);};
 const auto sx=trig::sine(e.parameters.values[0]);const auto first_x=m.store(m.add(m.mul(sx,m.constant(60.0)),m.constant(192.0)));const auto tx=trig::sine(m.store(m.mul(q(e.parameters.values[1]),m.constant(0.3))));const auto x=m.store(m.add(m.mul(tx,m.constant(30.0)),m.load(first_x)));e.position.x = easeToward(e.position.x,x,crt_sse2::bits(50.0),m.precision);
 const auto sy=trig::sine(m.store(m.mul(q(e.parameters.values[0]),m.constant(0.2))));const auto first_y=m.store(m.add(m.mul(sy,m.constant(20.0)),m.constant(80.0)));const auto ty=trig::sine(e.parameters.values[1]);const auto y=m.store(m.add(m.mul(ty,m.constant(20.0)),m.load(first_y)));e.position.y = easeToward(e.position.y,y,crt_sse2::bits(20.0),m.precision);
 e.parameters.values[0] = m.store(m.add(q(e.parameters.values[0]),m.constant(0.01)));e.parameters.values[1] = m.store(m.add(q(e.parameters.values[1]),m.constant(0.006)));
 const auto emit=[&](const std::uint32_t* color,std::uint32_t group){const auto index=allocate_projectile(pool,{21,0,{{color[0],color[1],color[2]}},0,255,1,41});if(index<0)return;auto& b=pool.bullets[static_cast<std::size_t>(index)];const auto r=random.real_number(crt_sse2::bits(3840.0),precision);b.position.x = m.store(m.mul(r,m.constant(0.1)));b.position.y = e.position.y;b.velocity.x = 0;b.velocity.y = crt_sse2::real(e.position.y)<=crt_sse2::real(py)?crt_sse2::bits(1.2):crt_sse2::bits(-1.2);b.behavior = 52;b.counters[0] = group;};
 if(signedRemainder(e.age,120)<=signedWord(e.parameters.counters[0])){if(!signedRemainder(e.age,e.parameters.counters[1])){emit(p.integers.data()+10,0);emit(p.integers.data()+20,1);}if(signedRemainder(e.age,e.parameters.counters[2])==1){emit(p.integers.data()+10,0);emit(p.integers.data()+20,1);}}
 if(!signedRemainder(p.frame,100)){p.integers[3]=1-p.integers[3];pool.sounds.raise(SoundCue::Switch);}
}
}
