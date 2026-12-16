// 原二面第三段弹行为26..28；离场检查只在各自年龄阈值之后执行。
#pragma once
#include "simulation/math/FloatBits.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/ThrowGuard.hpp"
#include "simulation/projectile/PatternTools.hpp"
#include "simulation/math/Trigonometry.hpp"
namespace kaikeidou {
inline void update_stage2_third_projectile(ProjectilePools& pool,std::uint32_t index,ProjectileBehavior behavior,RandomPrecision precision){
    using namespace binary_float;const auto bits=static_cast<unsigned>(precision);auto& bullet=pool.bullets[index];const auto c=[](double a){return binary64(fp::bits(a));};const auto age=signedWord(bullet.age);
    if(behavior < ProjectileBehavior::AimedTurn||behavior > ProjectileBehavior::WideTurn)THKKD_THROW((std::out_of_range("Stage2 third projectile outside 26..28")));
    const bool first=behavior == ProjectileBehavior::AimedTurn&&age<=30;const auto angle=bullet.values[behavior == ProjectileBehavior::AimedTurn&&!first?2:0],speed=bullet.values[behavior == ProjectileBehavior::AimedTurn&&!first?3:1];
    const bool scaled=(behavior == ProjectileBehavior::AimedTurn&&!first&&age<=150)||(behavior == ProjectileBehavior::SpiralTurn&&age<=120);
    for(unsigned axis=0;axis<2;++axis){
        auto shift=multiply(axis?trig::sine(angle):trig::cosine(angle),binary64(speed),bits);
        if(scaled)shift=divide(multiply(shift,integer(behavior == ProjectileBehavior::AimedTurn?bullet.age-30u:bullet.age),bits),c(120.0),bits);
        auto& coordinate=axis?bullet.position.y:bullet.position.x;coordinate = to_binary64(add(shift,binary64(coordinate),bits));
    }
    if(first){bullet.values[1] = to_binary64(multiply(binary64(bullet.values[1]),c(0.92),bits));return;}
    if(scaled||(behavior == ProjectileBehavior::WideTurn&&age<=40))return;
    if(behavior == ProjectileBehavior::AimedTurn)bullet.values[2] = to_binary64(add(binary64(bullet.values[2]),c(0.003),bits));
    else if(behavior == ProjectileBehavior::SpiralTurn)bullet.values[0] = to_binary64(subtract(binary64(bullet.values[0]),c(0.003),bits));
    else bullet.values[0] = to_binary64(add(binary64(bullet.values[0]),binary64(bullet.values[2]),bits));
    const auto x=fp::real(bullet.position.x),y=fp::real(bullet.position.y);const auto lower=behavior == ProjectileBehavior::WideTurn?-64.:-32.,right=behavior == ProjectileBehavior::WideTurn?448.:416.,bottom=behavior == ProjectileBehavior::WideTurn?512.:480.;if(x<lower||y<lower||x>right||y>bottom)bullet.state = 0;
}
}
