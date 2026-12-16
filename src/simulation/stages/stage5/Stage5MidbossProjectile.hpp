// 原弹71/72；先更新轨道，半径耗尽后的发射与移除在下一次调用发生。
#pragma once
#include "simulation/math/FloatBits.hpp"
#include "simulation/math/Trigonometry.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/math/PreciseMath.hpp"
#include "simulation/player/PlayerState.hpp"
#include "simulation/ThrowGuard.hpp"
#include "simulation/background/State.hpp"
#include "simulation/projectile/ProjectileEmitter.hpp"
namespace kaikeidou {
inline void update_stage5_midboss_projectile(ProjectilePools& pool,std::uint32_t index,ProjectileBehavior behavior,const PlayerState& player,
 StageState& p,const BackgroundState& background,Random& random,RandomPrecision precision){
 const PreciseMath m{static_cast<unsigned>(precision)};auto& b=pool.bullets[index];
 if(behavior == ProjectileBehavior::ChorusSpray){b.position.x = m.store(m.add(m.add(m.mul(m.integer(b.age),m.load(b.values[0])),m.load(background.reals[5])),m.mul(m.sub(m.constant(192.0),m.load(background.reals[5])),m.constant(0.01))));b.position.y = m.store(m.add(m.add(m.mul(m.integer(b.age),m.load(b.values[1])),m.load(background.reals[6])),m.mul(m.sub(m.constant(224.0),m.load(background.reals[6])),m.constant(0.01))));const auto x=fp::real(b.position.x),y=fp::real(b.position.y);if(x<-80.0||y<-80.0||x>464.0||y>528.0)b.state = 0;return;}
 if(behavior != ProjectileBehavior::ChorusRing)THKKD_THROW((std::out_of_range("Stage5 midboss projectile outside71..72")));
 if(fp::real(b.values[3])>0.){const auto cosine=trig::cosine(b.values[2]);b.position.x = m.store(m.add(m.mul(cosine,m.load(b.values[3])),m.load(b.values[0])));const auto sine=trig::sine(b.values[2]);b.position.y = m.store(m.add(m.mul(sine,m.load(b.values[3])),m.load(b.values[1])));b.values[2] = m.store(m.add(m.load(b.values[2]),m.load(b.values[4])));b.values[3] = m.store(m.sub(m.load(b.values[3]),m.load(p.reals[0])));if(fp::real(b.values[3])<0.)b.values[3] = 0;return;}
 if(signedWord(p.difficulty)>=2){if(signedRemainder(b.age,900)==signedWord(b.counters[0]))emit_projectiles(pool,{{12,2,{{b.counters[1],b.counters[2],b.counters[3]}},0,255,1,41},b.values[0],b.values[1],p.integers[0],p.reals[1],fp::bits(1.4),b.values[5],1,LaunchPattern::Straight},player.position.x,player.position.y,p,random,precision);}
 else if(p.difficulty==0&&b.age==800)pool.bullets[index].clear(BulletClear::All);
}
}
