// 二面part0完整67C8F0..67D0D1，保留失败分配后的参数推进和字段写入次序。
#pragma once
#include "simulation/stages/StageState.hpp"
#include "simulation/BattleActions.hpp"
#include "simulation/math/PreciseMath.hpp"
#include "simulation/math/CrtSse2Trig.hpp"
#include "simulation/projectile/ProjectilePattern.hpp"
#include "simulation/background/State.hpp"
#include "simulation/math/Trigonometry.hpp"
namespace kaikeidou {
inline void stage2_first_segment(StageState& stage,EnemyPool& pool,
    BackgroundState& resources,BattleActions& actions,unsigned precision){
    using namespace binary_float;const auto c=[](double a){return crt_sse2::bits(a);};
    const auto n=[&](double a){return binary64(c(a));};
    const auto add=[&](Number a,Number b){return binary_float::add(a,b,precision);};
    const auto sub=[&](Number a,Number b){b.negative=!b.negative;return add(a,b);};
    const auto mul=[&](Number a,Number b){return multiply(a,b,precision);};
    const auto spawn=[&]()->Enemy*{const auto slot=allocate_enemy(pool);return slot==-1?nullptr:&pool.enemies[static_cast<std::size_t>(slot)];};
    const auto initialize=[](Enemy& e,std::uint32_t kind,std::uint32_t hp,std::uint32_t items,std::uint32_t behavior){
        e.kind = kind;e.maxHp = hp;e.hp = hp;e.drops = items;e.behavior = behavior;
    };
    const auto frame=stage.frame;
    const auto signed_frame=frame>>31?std::int64_t(frame)-0x100000000ll:std::int64_t(frame);
    if(frame==1){actions.output.playMusic(3);actions.output.startTitle();resources.integers[0]=0;stage.integers[0]=0;}
    else if(signed_frame>=180&&signed_frame<=189){
        if(auto* e=spawn()){
            initialize(*e,(stage.frame&1u)?0u:2u,40,1,24);
            e->position.x = to_binary64(add(mul(integer(stage.frame-180u),n(38.4)),n(19.2)));
            e->position.y = c(-10.0);e->velocity.y = c(3.0);e->parameters.counters[0] = 0;e->parameters.counters[1] = stage.integers[0];
        }
        ++stage.integers[0];
    }else if(signed_frame>=320&&signed_frame<=329){
        if(auto* e=spawn()){
            initialize(*e,(stage.frame&1u)?0u:1u,40,1,24);
            e->position.x = to_binary64(add(mul(integer(329u-stage.frame),n(38.4)),n(19.2)));
            e->position.y = c(-10.0);e->velocity.y = c(3.0);e->parameters.counters[0] = 1;e->parameters.counters[1] = stage.integers[0];
        }
        stage.reals[0]=0;++stage.integers[0];
    }else if(signed_frame>=420&&signed_frame<=490){
        if(signed_frame%10==0)if(auto* e=spawn()){
            initialize(*e,0,40,3,25);e->position.x = c(192.0);e->position.y = c(-20.0);e->parameters.values[0] = stage.reals[0];
            stage.reals[0]=to_binary64(sub(binary64(stage.reals[0]),n(0.62)));
        }
    }else if(frame==620||frame==650||frame==680||frame==710){
        const bool earlier=frame==620||frame==650;
        for(std::uint32_t side=0;side<2;++side)if(auto* e=spawn()){
            initialize(*e,1,40,2,earlier?26u:27u);
            e->parameters.values[0] = to_binary64(integer(earlier?120u-side*60u:side*240u-30u));
            e->parameters.values[1] = to_binary64(earlier?add(mul(integer(side),n(2.5)),n(-1.25)):sub(integer(1),add(integer(side),integer(side))));
            e->parameters.values[2] = to_binary64(integer(earlier?side*300u+42u:side*240u+72u));
            const auto angle=radians(e->parameters.values[0],precision);
            const auto cosine=trig::cosine(angle);
            e->position.x = to_binary64(add(mul(cosine,n(128.0)),binary64(e->parameters.values[2])));
            e->position.y = to_binary64(add(mul(trig::sine(angle),n(128.0)),n(-10.0)));
        }
    }else if(frame==780){
        if(auto* e=spawn()){
            initialize(*e,5,150000,1,28);e->parameters.values[0] = c(3.0);e->parameters.counters[0] = 0;e->position.x = c(192.0);e->position.y = c(-15.0);
        }
    }else if(frame==1300){
        actions.clearProjectiles(100);++stage.part;stage.subphase=0;stage.frame=0;
    }
}
}
