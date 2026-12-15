// 原敌77/78：先缓动两个坐标，达到signed余数末帧时依序消耗随机并更新目标。
#pragma once
#include "simulation/math/PreciseMath.hpp"
#include "core/math/CrtSse2Trig.hpp"
#include "core/shared/ThrowGuard.hpp"
#include "core/stages/Stage4BossFinalArithmetic.hpp"
#include "core/entities/EnemyPool.hpp"
namespace kaikeidou {
inline void update_stage4_boss_enemy_final(std::uint32_t behavior,Enemy& e,ProjectilePools&,std::uint64_t px,std::uint64_t,
    StageState&,Random& random,RandomPrecision precision,GameMath&){
    using namespace stage4_boss_final_detail;const PreciseMath m{static_cast<unsigned>(precision)};
    if(behavior!=77&&behavior!=78)THKKD_THROW((std::out_of_range("Stage4 final enemy outside77/78")));
    e.position.x = stage4_boss_final_approach(e.position.x,e.parameters.values[0],crt_sse2::bits(behavior==77?40.0:60.0),m.precision);
    e.position.y = stage4_boss_final_approach(e.position.y,e.parameters.values[1],crt_sse2::bits(20.0),m.precision);
    if(behavior==77){
        if(remainder(e.age,200)==199){
            const auto x=random.real_number(crt_sse2::bits(60.0),precision);
            e.parameters.values[0] = m.store(crt_sse2::real(px)>=192.?m.add(x,m.constant(212.0)):m.sub(m.constant(172.0),x));
            e.parameters.values[1] = m.store(m.add(random.real_number(crt_sse2::bits(30.0),precision),m.constant(60.0)));
        }
    }else if(remainder(e.age,282)==281){
        e.parameters.values[0] = m.store(m.add(random.real_number(crt_sse2::bits(160.0),precision),m.constant(112.0)));
        e.parameters.values[1] = m.store(m.add(random.real_number(crt_sse2::bits(40.0),precision),m.constant(40.0)));
    }
}
}
