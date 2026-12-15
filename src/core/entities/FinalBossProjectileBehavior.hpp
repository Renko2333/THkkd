// 完整恢复关底弹17/18/19/20/21/25/160/161/162，保留帧阈值、关联槽别名和原数值落点。
#pragma once
#include "simulation/player/PlayerState.hpp"
#include "core/shared/ThrowGuard.hpp"
#include "core/entities/ProjectilePattern.hpp"
#include "core/entities/EnemyPool.hpp"
#include "core/entities/BossPhaseContext.hpp"
#include "core/math/GameMath.hpp"
#include "core/math/FiniteDivide.hpp"
#include "core/shared/FinalProjectileConstants.hpp"
#include "core/shared/FinalProjectileRecord.hpp"
namespace kaikeidou {
inline void update_final_boss_projectile(ProjectilePools& pools,std::uint32_t index,std::uint32_t behavior,
    const PlayerState& player,const EnemyPool& enemies,const BossPhaseContext& phase,const Enemy& enemy_prefix,
    const PatternParameters& parameters,Random& random,GameMath& math,RandomPrecision precision){
    using namespace binary_float;using namespace final_projectile_detail;
    auto& p=pools.bullets[index];const auto bits=static_cast<unsigned>(precision);
    const auto c=[](std::uint32_t a){return constant(a);};const auto n=[&](std::uint32_t a){return binary64(c(a));};
    const auto sub=[&](Number a,Number b){b.negative=!b.negative;return add(a,b,bits);};
    const auto move=[&](std::uint64_t& field,std::uint64_t by){field = to_binary64(add(binary64(field),binary64(by),bits));};
    const auto degrees=[&](std::uint64_t a){return final_projectile_degrees(a,bits);};
    const auto pick=[&](std::array<std::uint64_t,6> a){return final_projectile_pick(parameters.difficulty,a);};
    const auto age=[&](){return signed_word(p.age);};
    switch(behavior){
    case 17:
        if(p.age==40){
            if(p.counters[0]==2){
                final_projectile_recolor(pools,index,0,136,102);
                const auto angle=degrees(p.values[2]);
                const auto speed=to_binary64(multiply(binary64(pick({{c(0x6d1a00),c(0x6d1b28),c(0x6d1ff8),c(0x6d1ff8),0,0}})),n(0x6d1880),bits));
                auto cosine=math.cosine(angle);cosine.negative=!cosine.negative;p.velocity.x = to_binary64(multiply(cosine,binary64(speed),bits));
                auto sine=math.sine(angle);sine.negative=!sine.negative;p.velocity.y = to_binary64(multiply(sine,binary64(speed),bits));
            }else if(p.counters[0]==1){
                final_projectile_recolor(pools,index,238,119,0);
                const bool easier=signed_word(parameters.difficulty)<=1;
                const auto angle=degrees(to_binary64(add(random.real_number(c(easier?0x6d1d00:0x6d1aa8),precision),n(easier?0x6b25f8:0x6d1aa8),bits)));
                const auto speed=pick({{c(0x6d1a00),c(0x6d1b28),c(0x6d1ff8),c(0x6d1ff8),0,0}});
                p.velocity.x = to_binary64(multiply(math.cosine(angle),binary64(speed),bits));p.velocity.y = to_binary64(multiply(math.sine(angle),binary64(speed),bits));p.angle = angle;
            }else{
                final_projectile_recolor(pools,index,221,204,0);
                const auto dx=to_binary64(sub(binary64(player.position.x),binary64(p.position.x)));const auto dy=to_binary64(sub(binary64(player.position.y),binary64(p.position.y)));
                const auto angle=to_binary64(math.atan2(dy,dx));const auto speed=to_binary64(multiply(binary64(pick({{c(0x6d18f0),c(0x6d1f50),c(0x6d1ff8),c(0x6d1ff8),0,0}})),n(0x6d1e40),bits));
                p.velocity.x = to_binary64(multiply(math.cosine(angle),binary64(speed),bits));p.velocity.y = to_binary64(multiply(math.sine(angle),binary64(speed),bits));p.angle = angle;
            }
        }else{move(p.position.x,p.velocity.x);move(p.position.y,p.velocity.y);if(age()>=110&&(crt_sse2::real(p.position.y)>472.||crt_sse2::real(p.position.x)<-24.||crt_sse2::real(p.position.x)>408.||crt_sse2::real(p.position.y)<=-100.))p.state = 0;}
        break;
    case 18:case 20:
        if(behavior==20)move(p.position.x,p.velocity.x);move(p.position.y,p.velocity.y);if(crt_sse2::real(p.position.y)>=463.)p.state = 0;break;
    case 19:
        if(age()>=signed_word(p.counters[1])){
            move(p.position.x,p.velocity.x);
            if(age()%signed_word(parameters.integers[2])==signed_word(p.counters[3])){
                const auto slot=allocate_projectile(pools,{0,2,{{128,32,0}},0,255,1,41});
                if(slot!=-1){
                    auto& child=pools.bullets[slot];
                    child.position.x = to_binary64(sub(add(multiply(random.real_number(c(0x6d1898),precision),n(0x6d1960),bits),binary64(p.position.x),bits),n(0x6d19c0)));child.position.y = p.position.y;
                    const auto difficulty=parameters.difficulty;const auto vx=p.velocity.x^0x8000000000000000ull;
                    const auto xmax=c(difficulty==3?0x6d1d00:difficulty==2?0x6d2780:difficulty==1?0x6d1b38:0x6d1d50);
                    const auto xfactor=add(multiply(random.real_number(xmax,precision),n(0x6a7708),bits),n(0x6d1960),bits);
                    child.velocity.x = to_binary64(multiply(multiply(xfactor,binary64(vx),bits),n(0x6d19c0),bits));
                    const auto ymax=c(difficulty==3?0x6d1af8:difficulty==2?0x6d1ec8:difficulty==1?0x6d1858:0x6d1d00);
                    const auto ybase=difficulty==3?n(0x6d19d8):difficulty==2?n(0x6d1880):difficulty==1?n(0x6d18f0):integer(1);
                    child.velocity.y = to_binary64(add(multiply(random.real_number(ymax,precision),n(0x6a7708),bits),ybase,bits));child.behavior = 20;
                }
            }
        }else if(age()>=signed_word(p.counters[0])){
            const auto fraction=to_binary64(divide(integer(p.age-p.counters[0]),integer(p.counters[1]-p.counters[0]),bits));
            p.position.x = to_binary64(add(multiply(binary64(p.velocity.x),binary64(fraction),bits),binary64(p.position.x),bits));
        }
        if(crt_sse2::real(p.position.x)<-64.||crt_sse2::real(p.position.x)>448.)p.state = 0;break;
    case 21:{
        const auto linked=p.counters[0];ProjectileLinks links(pools);auto& other=links[linked];
        if(p.counters[1]==0){
            move(p.position.x,p.velocity.x);other.position.x = to_binary64(add(binary64(other.position.x),binary64(p.values[0]),bits));
            const auto distance=final_projectile_absolute(to_binary64(sub(binary64(p.position.x),binary64(other.position.x))));
            if(crt_sse2::real(distance)<=48.){p.counters[1] = 1;p.values[4] = p.position.x;p.values[5] = other.position.x;}
        }else{
            p.values[6] = degrees(p.values[1]);move(p.values[1],p.values[7]);
            p.position.x = to_binary64(add(multiply(math.sine(p.values[6]),binary64(p.values[2]),bits),binary64(p.values[4]),bits));
            other.position.x = to_binary64(add(multiply(math.sine(p.values[6]),binary64(p.values[2]),bits),binary64(p.values[5]),bits));
        }break;
    }
    case 25:break;
    case 160:
        p.position.x = to_binary64(add(multiply(math.cosine(p.values[0]),n(0x6d1b20),bits),binary64(p.values[1]),bits));move(p.values[0],p.values[2]);break;
    case 161:case 162:
        p.position.x = to_binary64(add(multiply(binary64(p.velocity.x),binary64(p.values[1]),bits),binary64(p.position.x),bits));
        p.position.y = to_binary64(add(multiply(binary64(p.velocity.y),binary64(p.values[1]),bits),binary64(p.position.y),bits));
        if(age()>=180){
            if(p.age==180){
                const auto& boss=phase.boss_index==0xffffffffu?enemy_prefix:enemies.enemies[phase.boss_index];
                const auto dx=to_binary64(behavior==161?sub(binary64(player.position.x),binary64(boss.position.x)):sub(binary64(boss.position.x),binary64(player.position.x)));
                const auto dy=to_binary64(behavior==161?sub(binary64(player.position.y),binary64(boss.position.y)):sub(binary64(boss.position.y),binary64(player.position.y)));
                p.angle = to_binary64(math.atan2(dy,dx));auto cos=math.cosine(p.angle);p.velocity.x = to_binary64(behavior==161?multiply(cos,n(0x6d1b18),bits):add(cos,cos,bits));
                auto sin=math.sine(p.angle);p.velocity.y = to_binary64(behavior==161?multiply(sin,n(0x6d1b18),bits):add(sin,sin,bits));p.kind = 11;p.values[1] = 0;
            }
            if(crt_sse2::real(p.values[1])<1.)move(p.values[1],c(0x6a7708));
            if(crt_sse2::real(p.velocity.y)>=0.?crt_sse2::real(p.position.y)>468.:crt_sse2::real(p.position.y)<-20.)p.state = 0;
            if(crt_sse2::real(p.velocity.x)>=0.?crt_sse2::real(p.position.x)>404.:crt_sse2::real(p.position.x)<-20.)p.state = 0;
        }else if(age()>=120)p.values[1] = to_binary64(multiply(binary64(p.values[1]),n(0x6d1b10),bits));
        break;
    default:THKKD_THROW((std::out_of_range("Final boss projectile behavior outside recovered set")));
    }
}
}
