// 完整恢复61F360与63F4E0，保留32位门槛回绕、颜色回调前坐标缓存和原发射参数。
#pragma once
#include "simulation/math/PreciseMath.hpp"
#include "core/entities/BossStageContext.hpp"
#include "core/shared/EffectPool.hpp"
#include "core/entities/EnemyPool.hpp"
#include "core/entities/ProjectileEmitter.hpp"
#include "core/player/OptionsMotion.hpp"
#include "core/player/PlayerOptions.hpp"
namespace kaikeidou {
inline void update_twenty_second_enemy(Enemy& enemy,RandomPrecision precision){
    using namespace binary_float;const auto working=static_cast<unsigned>(precision);
    if(enemy.parameters.counters[0]==0){
        enemy.position.x = easeToward(enemy.position.x,enemy.parameters.values[0],crt_sse2::bits(20.),working);
        enemy.position.y = easeToward(enemy.position.y,enemy.parameters.values[1],crt_sse2::bits(20.),working);
    }else enemy.position.x = to_binary64(add(binary64(enemy.position.x),binary64(enemy.parameters.values[2]),working));
}
inline void update_twenty_third_enemy(Enemy& enemy,ProjectilePools& projectiles,EffectPool& effects,
    std::uint64_t player_x,std::uint64_t player_y,const StageState& parameters,Random& random,
    RandomPrecision precision,GameMath& math,BossStageServices& services){
    using namespace binary_float;const auto working=static_cast<unsigned>(precision);
    const auto signed_word=[](std::uint32_t value){return value>>31?std::int64_t(value)-0x100000000ll:std::int64_t(value);};
    const auto age=enemy.age,threshold=parameters.integers[1]+40u;
    if(signed_word(age)<signed_word(threshold)){
        if(age==parameters.integers[1]){
            const auto y=options_detail::stored_bits(enemy.position.y),x=options_detail::stored_bits(enemy.position.x);
            const auto color=services.color(0,0,255);
            allocate_effect(effects,projectiles.sound_triggers,{12,color,x,y});
            enemy.animation = 3;enemy.animationTicks = 0;enemy.animationFrame = 0;
        }else{
            enemy.position.x = easeToward(enemy.position.x,enemy.parameters.values[0],crt_sse2::bits(20.),working);
            enemy.position.y = easeToward(enemy.position.y,enemy.parameters.values[1],crt_sse2::bits(20.),working);
        }
        return;
    }
    if(age==threshold)enemy.animation = 0;
    const auto remainder=signed_word(age)%140;
    if(remainder!=0&&remainder!=12&&remainder!=24&&!(signed_word(parameters.difficulty)>=2&&(remainder==36||remainder==48)))return;
    if(remainder==0){
        const auto sub=[&](Number a,Number b){b.negative=!b.negative;return to_binary64(add(a,b,working));};
        const auto dx=sub(binary64(player_x),binary64(enemy.position.x)),dy=sub(binary64(player_y),binary64(enemy.position.y));
        enemy.parameters.values[2] = to_binary64(math.atan2(dy,dx));
    }
    const auto difficulty=parameters.difficulty<6?parameters.difficulty:3u;
    constexpr std::array<std::uint32_t,6> counts{{3,3,13,13,0,0}};
    constexpr std::array<std::uint64_t,6> spacing{{0x3fe0a3d70a3d70a4ull,0x3fe0a3d70a3d70a4ull,0x3fc999999999999aull,0x3fc999999999999aull,0,0}};
    ProjectileEmission emission;emission.allocation={1,2,{{0,0,255}},0,255,1,41};
    emission.x=options_detail::stored_bits(enemy.position.x);emission.y=options_detail::stored_bits(enemy.position.y);
    emission.count=counts[difficulty];emission.spacing=spacing[difficulty];emission.speed=crt_sse2::bits(2.);
    emission.angle=options_detail::stored_bits(enemy.parameters.values[2]);emission.absolute=1;emission.configuration=0;
    emit_projectiles(projectiles,emission,player_x,player_y,parameters,random,precision,math);
}
}
