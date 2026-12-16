// 原敌114/116/117/138；116/117依次清HP、掉落计数，再调用完整死亡服务。
#pragma once
#include "simulation/math/FloatBits.hpp"
#include "simulation/BattleActions.hpp"
#include "simulation/math/Trigonometry.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/math/PreciseMath.hpp"
#include "simulation/math/Angles.hpp"
#include "simulation/player/PlayerState.hpp"
#include "simulation/ThrowGuard.hpp"
#include "simulation/projectile/ProjectileEmitter.hpp"
#include "simulation/enemy/EnemyDamage.hpp"
namespace kaikeidou {
inline void update_stage6_boss_final_enemy(EnemyBehavior behavior,Enemy& e,std::uint32_t index,ProjectilePools& pool,const PlayerState& player,StageState& p,Random& random,RandomPrecision precision,BattleActions& actions){
 const PreciseMath m{static_cast<unsigned>(precision)};const auto q=[&](std::uint64_t o){return m.load(o);};const auto put=[&](std::uint64_t& o,binary_float::Number v){o = m.store(v);};const auto real=[](std::uint64_t v){return fp::real(v);};
 if(behavior == EnemyBehavior::TrenchHorizontal){put(e.position.x,m.sub(q(e.position.x),m.constant(2.0)));if(!signedRemainder(e.age,e.parameters.counters[0])){const auto slot=allocate_projectile(pool,{0,1,{{0,64,255}},0,255,1,41});if(slot!=-1){auto& b=pool.bullets[slot];const auto x=m.store(m.add(q(e.position.x),m.constant(16.0)));const auto rx=random.real_number(fp::bits(32.0),precision);b.position.x = m.store(m.sub(m.load(x),rx));const auto y=m.store(m.add(q(e.position.y),m.constant(16.0)));const auto ry=random.real_number(fp::bits(32.0),precision);b.position.y = m.store(m.sub(m.load(y),ry));b.values[0] = e.parameters.values[0];b.values[1] = e.parameters.values[1];b.values[2] = e.parameters.values[2];b.behavior = ProjectileBehavior::TrenchStream;}}if(real(e.position.x)<real(fp::bits(-30.0)))e.active = 0;return;}
 if(behavior == EnemyBehavior::MarineBenefitForward||behavior == EnemyBehavior::MarineBenefitReverse){const auto cosine=trig::cosine(e.parameters.values[0]);put(e.position.x,m.add(m.mul(cosine,q(e.parameters.values[1])),m.constant(192.0)));const auto sine=trig::sine(e.parameters.values[0]);put(e.position.y,m.add(m.mul(sine,q(e.parameters.values[1])),m.constant(160.0)));const auto denominator=e.parameters.counters[0];if(!denominator)e.parameters.values[0] = behavior == EnemyBehavior::MarineBenefitForward?fp::infinity:fp::negativeInfinity;else{const auto rate=m.div(m.constant(angle::twoPi),m.integer(denominator));put(e.parameters.values[0],behavior == EnemyBehavior::MarineBenefitForward?m.add(rate,q(e.parameters.values[0])):m.sub(q(e.parameters.values[0]),rate));}if(e.age==e.parameters.counters[0]){e.hp = 0;e.drops = 0;actions.defeatEnemy(index);}return;}
 if(behavior == EnemyBehavior::MarineBenefitEdge){put(e.position.y,m.add(q(e.position.y),q(e.parameters.values[0])));if(signedRemainder(e.age,80)==10)emit_projectiles(pool,{{2,0,{{255,0,255}},2,255,1,41},e.position.x,e.position.y,1,0,fp::bits(2.6),0,0,LaunchPattern::Straight},player,p,random,precision);if(real(e.position.y)>real(fp::bits(488.0)))e.active = 0;return;}
 THKKD_THROW((std::out_of_range("Stage6 final enemy behavior")));
}
}
