// 原敌77/78：先缓动两个坐标，达到signed余数末帧时依序消耗随机并更新目标。
#pragma once
#include "simulation/math/FloatBits.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/math/PreciseMath.hpp"
#include "simulation/ThrowGuard.hpp"
#include "simulation/enemy/EnemyPool.hpp"
namespace kaikeidou {
inline void update_stage4_boss_enemy_final(EnemyBehavior behavior,Enemy& e,ProjectilePools&,std::uint64_t px,std::uint64_t,
    StageState&,Random& random,RandomPrecision precision){
    const PreciseMath m{static_cast<unsigned>(precision)};
    if(behavior != EnemyBehavior::Mirage&&behavior != EnemyBehavior::Perspective)THKKD_THROW((std::out_of_range("Stage4 final enemy outside77/78")));
    e.position.x = easeToward(e.position.x,e.parameters.values[0],fp::bits(behavior == EnemyBehavior::Mirage?40.0:60.0),m.precision);
    e.position.y = easeToward(e.position.y,e.parameters.values[1],fp::bits(20.0),m.precision);
    if(behavior == EnemyBehavior::Mirage){
        if(signedRemainder(e.age,200)==199){
            const auto x=random.real_number(fp::bits(60.0),precision);
            e.parameters.values[0] = m.store(fp::real(px)>=192.?m.add(x,m.constant(212.0)):m.sub(m.constant(172.0),x));
            e.parameters.values[1] = m.store(m.add(random.real_number(fp::bits(30.0),precision),m.constant(60.0)));
        }
    }else if(signedRemainder(e.age,282)==281){
        e.parameters.values[0] = m.store(m.add(random.real_number(fp::bits(160.0),precision),m.constant(112.0)));
        e.parameters.values[1] = m.store(m.add(random.real_number(fp::bits(40.0),precision),m.constant(40.0)));
    }
}
}
