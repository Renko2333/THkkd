// 原二面第三段弹行为26..28；离场检查只在各自年龄阈值之后执行。
#pragma once
#include "core/shared/ThrowGuard.hpp"
#include "core/stages/Stage2ThirdDependenciesConstants.hpp"
#include "core/stages/Stage2EnemyArithmetic.hpp"
#include "core/shared/FinalProjectileRecord.hpp"
#include "core/math/GameMath.hpp"
namespace kaikeidou {
inline void update_stage2_third_projectile(ProjectilePools& pool,std::uint32_t index,std::uint32_t behavior,GameMath& math,RandomPrecision precision){
    using namespace binary_float;using stage2_enemy_detail::subtract;using stage2_enemy_detail::signed_word;using stage2_third_dependencies_detail::constant;
    const auto bits=static_cast<unsigned>(precision);auto& bullet=pool.bullets[index];const auto c=[](std::uint32_t a){return binary64(constant(a));};const auto age=signed_word(bullet.age);
    if(behavior<26||behavior>28)THKKD_THROW((std::out_of_range("Stage2 third projectile outside 26..28")));
    const bool first=behavior==26&&age<=30;const auto angle=bullet.values[behavior==26&&!first?2:0],speed=bullet.values[behavior==26&&!first?3:1];
    const bool scaled=(behavior==26&&!first&&age<=150)||(behavior==27&&age<=120);
    for(unsigned axis=0;axis<2;++axis){
        auto shift=multiply(axis?math.sine(angle):math.cosine(angle),binary64(speed),bits);
        if(scaled)shift=divide(multiply(shift,integer(behavior==26?bullet.age-30u:bullet.age),bits),c(0x6d1d00),bits);
        auto& coordinate=axis?bullet.position.y:bullet.position.x;coordinate = to_binary64(add(shift,binary64(coordinate),bits));
    }
    if(first){bullet.values[1] = to_binary64(multiply(binary64(bullet.values[1]),c(0x6d18f8),bits));return;}
    if(scaled||(behavior==28&&age<=40))return;
    if(behavior==26)bullet.values[2] = to_binary64(add(binary64(bullet.values[2]),c(0x6d1cf8),bits));
    else if(behavior==27)bullet.values[0] = to_binary64(subtract(binary64(bullet.values[0]),c(0x6d1cf8),bits));
    else bullet.values[0] = to_binary64(add(binary64(bullet.values[0]),binary64(bullet.values[2]),bits));
    const auto x=crt_sse2::real(bullet.position.x),y=crt_sse2::real(bullet.position.y);const auto lower=behavior==28?-64.:-32.,right=behavior==28?448.:416.,bottom=behavior==28?512.:480.;if(x<lower||y<lower||x>right||y>bottom)bullet.state = 0;
}
}
