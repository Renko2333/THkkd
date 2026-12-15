// 原弹71/72；先更新轨道，半径耗尽后的发射与移除在下一次调用发生。
#pragma once
#include "simulation/player/PlayerState.hpp"
#include "core/shared/ThrowGuard.hpp"
#include "core/stages/Stage5MidbossDependenciesArithmetic.hpp"
#include "core/stages/StageResourceContext.hpp"
#include "core/entities/ProjectileEmitter.hpp"
namespace kaikeidou {
inline void update_stage5_midboss_projectile(ProjectilePools& pool,std::uint32_t index,std::uint32_t behavior,const PlayerState& player,
 PatternParameters& p,const StageResourceContext& background,Random& random,RandomPrecision precision,GameMath& math){
 using namespace stage5_midboss_dependencies_detail;const Arithmetic m{{static_cast<unsigned>(precision)}};auto& b=pool.bullets[index];
 if(behavior==71){b.position.x = m.store(m.add(m.add(m.mul(m.signed_integer(b.age),m.q(b.values[0])),m.q(background.reals[5])),m.mul(m.sub(m.c(0x6d1a60),m.q(background.reals[5])),m.c(0x6a7708))));b.position.y = m.store(m.add(m.add(m.mul(m.signed_integer(b.age),m.q(b.values[1])),m.q(background.reals[6])),m.mul(m.sub(m.c(0x6d1af0),m.q(background.reals[6])),m.c(0x6a7708))));const auto x=crt_sse2::real(b.position.x),y=crt_sse2::real(b.position.y);if(x<crt_sse2::real(constant(0x6d1bf8))||y<crt_sse2::real(constant(0x6d1bf8))||x>crt_sse2::real(constant(0x6d1a68))||y>crt_sse2::real(constant(0x6d1bf0)))b.state = 0;return;}
 if(behavior!=72)THKKD_THROW((std::out_of_range("Stage5 midboss projectile outside71..72")));
 if(crt_sse2::real(b.values[3])>0.){const auto cosine=math.cosine(b.values[2]);b.position.x = m.store(m.add(m.mul(cosine,m.q(b.values[3])),m.q(b.values[0])));const auto sine=math.sine(b.values[2]);b.position.y = m.store(m.add(m.mul(sine,m.q(b.values[3])),m.q(b.values[1])));b.values[2] = m.store(m.add(m.q(b.values[2]),m.q(b.values[4])));b.values[3] = m.store(m.sub(m.q(b.values[3]),m.q(p.reals[0])));if(crt_sse2::real(b.values[3])<0.)b.values[3] = 0;return;}
 if(signed_word(p.difficulty)>=2){if(remainder(b.age,900)==signed_word(b.counters[0]))emit_projectiles(pool,{{12,2,{{b.counters[1],b.counters[2],b.counters[3]}},0,255,1,41},b.values[0],b.values[1],p.integers[0],p.reals[1],constant(0x6d1b28),b.values[5],1,0},player.position.x,player.position.y,p,random,precision,math);}
 else if(p.difficulty==0&&b.age==800)remove_projectile(pool,index,100);
}
}
