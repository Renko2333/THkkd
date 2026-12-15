// 原敌90..93；93的状态表保留四次趋近、切换字段及成功分配后随机的原顺序。
#pragma once
#include "simulation/player/PlayerState.hpp"
#include "core/shared/ThrowGuard.hpp"
#include "core/stages/Stage5BossEarlyArithmetic.hpp"
#include "core/stages/Stage5BossEarlyEnemyPhases.hpp"
#include "core/entities/EnemyPool.hpp"
namespace kaikeidou {
inline void update_stage5_boss_early_enemy(std::uint32_t behavior,Enemy& e,ProjectilePools& pool,const PlayerState&,
 PatternParameters& p,Random& random,RandomPrecision precision,GameMath& math){
 using namespace stage5_boss_early_detail;const Arithmetic m{{static_cast<unsigned>(precision)}};const auto q=[&](std::uint64_t o){return m.q(o);};const auto put=[&](std::uint64_t& o,binary_float::Number v){o = m.store(v);};
 const auto approach=[&](std::uint64_t& o,std::uint64_t target,std::uint64_t divisor){o = stage5_boss_early_approach(o,target,divisor,m.precision);};
 if(behavior==90){approach(e.position.x,e.parameters.values[0],e.parameters.values[2]);approach(e.position.y,e.parameters.values[1],e.parameters.values[2]);approach(e.parameters.values[2],constant(0x6d1a40),constant(0x6b25f8));return;}
 if(behavior==91){const auto first=math.cosine(e.parameters.values[0]);const auto x_angle=m.store(m.add(m.mul(first,m.c(0x6d1ad0)),m.c(0x6d1de0)));const auto x_cosine=math.cosine(x_angle);put(e.position.x,m.add(m.mul(x_cosine,m.c(0x6d18c0)),m.c(0x6d1a60)));const auto second=math.cosine(e.parameters.values[0]);const auto y_angle=m.store(m.add(m.mul(second,m.c(0x6d1ad0)),m.c(0x6d1de0)));const auto y_sine=math.sine(y_angle);put(e.position.y,m.add(m.mul(y_sine,m.c(0x6d18c0)),m.c(0x6d1858)));put(e.parameters.values[0],m.add(q(e.parameters.values[0]),m.c(0x6d1a08)));return;}
 if(behavior==92){const auto cosine=math.cosine(e.parameters.values[0]);put(e.position.x,m.add(m.mul(cosine,m.c(0x6d18c0)),m.c(0x6d1a60)));const auto sine=math.sine(e.parameters.values[0]);put(e.position.y,m.add(m.mul(sine,m.c(0x6d18c0)),m.c(0x6d1af0)));approach(e.parameters.values[0],e.parameters.values[1],constant(0x6d1ae8));if(!remainder(e.age,60))put(e.parameters.values[1],m.sub(q(e.parameters.values[1]),m.c(0x6d1dd8)));return;}
 if(behavior!=93)THKKD_THROW((std::out_of_range("Stage5 early enemy outside90..93")));
 const bool low=signed_word(p.difficulty)<=1;const auto state=e.parameters.counters[0];if(state>=(low?4u:8u))return;const auto index=low?state:p.difficulty==2?4u+state:12u+state;const auto& phase=enemy_phases[index];
 approach(e.position.x,phase.x,e.parameters.values[2]);approach(e.position.y,phase.y,e.parameters.values[3]);approach(e.parameters.values[2],phase.b8_target,phase.b8_divisor);approach(e.parameters.values[3],phase.c0_target,phase.c0_divisor);
 if(e.age!=phase.event_age)return;e.parameters.counters[0] = phase.next_state;e.parameters.values[2] = phase.reset_b8;e.parameters.values[3] = phase.reset_c0;e.age = 0;
 if(phase.spawn){const auto child=allocate_projectile(pool,{0,0,{{0,0,0}},0,255,0,41});if(child>=0)initialize_phase_spawn(index,pool.bullets[static_cast<std::size_t>(child)],random,precision,m);}
}
}
