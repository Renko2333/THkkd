// 原二面中Boss弹行为22、23、24；Boss槽-1使用既有敌池前置记录。
#pragma once
#include "simulation/math/FloatBits.hpp"
#include "simulation/stages/StageState.hpp"
#include "simulation/boss/BossState.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/ThrowGuard.hpp"
#include "simulation/projectile/PatternTools.hpp"
#include "simulation/enemy/EnemyPool.hpp"
#include "simulation/projectile/ProjectilePattern.hpp"
#include "simulation/math/Trigonometry.hpp"
#include "simulation/math/FiniteSqrt.hpp"
namespace kaikeidou {
inline void update_stage2_midboss_projectile(ProjectilePools& pool,std::uint32_t index,ProjectileBehavior behavior,const EnemyPool& enemies,
    const BossAttack& phase,const StageState& parameters,RandomPrecision precision){
    using namespace binary_float;const auto bits=static_cast<unsigned>(precision);auto& bullet=pool.bullets[index];
    const auto c=[](double a){return binary64(fp::bits(a));};
    if(behavior == ProjectileBehavior::WhirlpoolVertical||behavior == ProjectileBehavior::WhirlpoolHorizontal){
        const auto& boss=enemies.slot(phase.enemyIndex);
        const auto dx=to_binary64(subtract(binary64(boss.position.x),binary64(bullet.position.x),bits));
        const auto dy=to_binary64(subtract(binary64(boss.position.y),binary64(bullet.position.y),bits));
        const auto angle=to_binary64(trig::atan2(dy,dx));
        const auto square=to_binary64(add(multiply(binary64(dx),binary64(dx),bits),multiply(binary64(dy),binary64(dy),bits),bits));
        const auto distance=to_binary64(finite_square_root(square,bits));
        auto& forward=behavior == ProjectileBehavior::WhirlpoolVertical?bullet.position.x:bullet.position.y;auto& transverse=behavior == ProjectileBehavior::WhirlpoolVertical?bullet.position.y:bullet.position.x;
        forward = to_binary64(add(binary64(forward),binary64(parameters.reals[1]),bits));
        const auto direction=behavior == ProjectileBehavior::WhirlpoolVertical?trig::sine(angle):trig::cosine(angle);
        const auto shift=multiply(multiply(direction,binary64(distance),bits),binary64(bullet.values[0]),bits);
        transverse = to_binary64(fp::real(behavior == ProjectileBehavior::WhirlpoolVertical?dx:dy)>=0.?add(shift,binary64(transverse),bits):subtract(binary64(transverse),shift,bits));
        if(fp::real(forward)>=(behavior == ProjectileBehavior::WhirlpoolVertical?393.0:457.0))bullet.state = 0;
        return;
    }
    if(behavior != ProjectileBehavior::MagneticWhirlpool)THKKD_THROW((std::out_of_range("Stage2 midboss projectile outside 22..24")));
    const auto age=signedWord(bullet.age);
    if(age>=0){
        bullet.angle = to_binary64(add(divide(multiply(binary64(bullet.values[1]),binary64(bullet.speed),bits),c(3.5),bits),binary64(bullet.values[0]),bits));
        if(age<=55){
            bullet.values[1] = to_binary64(add(binary64(bullet.values[1]),binary64(bullet.values[2]),bits));
            bullet.values[2] = to_binary64(multiply(binary64(bullet.values[2]),c(0.97),bits));
        }else if(age<=70){
            bullet.values[1] = to_binary64(subtract(binary64(bullet.values[1]),binary64(bullet.values[2]),bits));
            bullet.values[2] = to_binary64(multiply(binary64(bullet.values[2]),binary64(bullet.values[3]),bits));
        }else{
            bullet.values[1] = to_binary64(subtract(binary64(bullet.values[1]),binary64(bullet.values[2]),bits));
            bullet.values[2] = to_binary64(add(binary64(bullet.values[2]),c(0.0001),bits));
        }
        const auto cosine=trig::cosine(bullet.angle);bullet.position.x = to_binary64(add(multiply(cosine,binary64(bullet.speed),bits),binary64(bullet.position.x),bits));
        const auto sine=trig::sine(bullet.angle);bullet.position.y = to_binary64(add(multiply(sine,binary64(bullet.speed),bits),binary64(bullet.position.y),bits));
    }
    const auto x=fp::real(bullet.position.x),y=fp::real(bullet.position.y);if(x< -32.||y< -32.||x>416.||y>480.)bullet.state = 0;
}
}
