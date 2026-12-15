// 原敌68；按成功分配逐次随机，第二次除法故障保留已生成的弹。
#pragma once
#include "core/math/CrtSse2Trig.hpp"
#include "core/stages/Stage4MidbossArithmetic.hpp"
#include "core/entities/EnemyPool.hpp"
#include "core/stages/StagePatternContext.hpp"
#include "core/stages/Stage4PatternContext.hpp"
#include "core/entities/ProjectilePool.hpp"
namespace kaikeidou {
inline void update_stage4_midboss_enemy(Enemy& e,ProjectilePools& pool,std::uint64_t,std::uint64_t py,StageState& p,
 const StagePatternContext& extra,const Stage4PatternContext& fourth,Random& random,RandomPrecision precision,GameMath& math){
 using namespace stage4_midboss_detail;const Arithmetic m{{static_cast<unsigned>(precision)}};const auto q=[&](std::uint64_t o){return m.q(o);};
 const auto sx=math.sine(e.parameters.values[0]);const auto first_x=m.store(m.add(m.mul(sx,m.c(60.0)),m.c(192.0)));const auto tx=math.sine(m.store(m.mul(q(e.parameters.values[1]),m.c(0.3))));const auto x=m.store(m.add(m.mul(tx,m.c(30.0)),m.q(first_x)));e.position.x = stage4_midboss_approach(e.position.x,x,crt_sse2::bits(50.0),m.precision);
 const auto sy=math.sine(m.store(m.mul(q(e.parameters.values[0]),m.c(0.2))));const auto first_y=m.store(m.add(m.mul(sy,m.c(20.0)),m.c(80.0)));const auto ty=math.sine(e.parameters.values[1]);const auto y=m.store(m.add(m.mul(ty,m.c(20.0)),m.q(first_y)));e.position.y = stage4_midboss_approach(e.position.y,y,crt_sse2::bits(20.0),m.precision);
 e.parameters.values[0] = m.store(m.add(q(e.parameters.values[0]),m.c(0.01)));e.parameters.values[1] = m.store(m.add(q(e.parameters.values[1]),m.c(0.006)));
 const auto emit=[&](const std::uint32_t* color,std::uint32_t group){const auto index=allocate_projectile(pool,{21,0,{{color[0],color[1],color[2]}},0,255,1,41});if(index<0)return;auto& b=pool.bullets[static_cast<std::size_t>(index)];const auto r=random.real_number(crt_sse2::bits(3840.0),precision);b.position.x = m.store(m.mul(r,m.c(0.1)));b.position.y = e.position.y;b.velocity.x = 0;b.velocity.y = crt_sse2::real(e.position.y)<=crt_sse2::real(py)?crt_sse2::bits(1.2):crt_sse2::bits(-1.2);b.behavior = 52;b.counters[0] = group;};
 if(remainder(e.age,120)<=signed_word(e.parameters.counters[0])){if(!remainder(e.age,e.parameters.counters[1])){emit(extra.integers_6_to_19.data()+4,0);emit(fourth.integers_20_to_39.data(),1);}if(remainder(e.age,e.parameters.counters[2])==1){emit(extra.integers_6_to_19.data()+4,0);emit(fourth.integers_20_to_39.data(),1);}}
 if(!remainder(p.frame,100)){p.integers[3]=1-p.integers[3];pool.sound_triggers[44]=1;}
}
}
