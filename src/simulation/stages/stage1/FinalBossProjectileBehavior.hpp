// 完整恢复关底弹17/18/19/20/21/25/160/161/162，保留帧阈值、关联槽别名和原数值落点。
#pragma once
#include "simulation/math/FloatBits.hpp"
#include "simulation/stages/StageState.hpp"
#include "simulation/boss/BossState.hpp"
#include "simulation/math/PreciseMath.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/player/PlayerState.hpp"
#include "simulation/ThrowGuard.hpp"
#include "simulation/projectile/ProjectilePattern.hpp"
#include "simulation/enemy/EnemyPool.hpp"
#include "simulation/math/Trigonometry.hpp"
#include "simulation/math/FiniteDivide.hpp"
#include "simulation/projectile/PatternTools.hpp"
namespace kaikeidou {
inline void update_final_boss_projectile(ProjectilePools& pools,std::uint32_t index,ProjectileBehavior behavior,
    const PlayerState& player,const EnemyPool& enemies,const BossAttack& phase,const StageState& parameters,Random& random,RandomPrecision precision){
    using namespace binary_float;auto& p=pools.bullets[index];const auto bits=static_cast<unsigned>(precision);
    const auto c=[](double a){return fp::bits(a);};const auto n=[&](double a){return binary64(c(a));};
    const auto sub=[&](Number a,Number b){b.negative=!b.negative;return add(a,b,bits);};
    const auto move=[&](std::uint64_t& field,std::uint64_t by){field = to_binary64(add(binary64(field),binary64(by),bits));};
    const auto degrees=[&](std::uint64_t a){return final_projectile_degrees(a,bits);};
    const auto pick=[&](std::array<std::uint64_t,6> a){return final_projectile_pick(parameters.difficulty,a);};
    const auto age=[&](){return signedWord(p.age);};
    switch(behavior){
    case ProjectileBehavior::TanukiWave:
        if(p.age==40){
            if(p.counters[0]==2){
                final_projectile_recolor(pools,index,0,136,102);
                const auto angle=degrees(p.values[2]);
                const auto speed=to_binary64(multiply(binary64(pick({{c(1.2),c(1.4),c(1.8),c(1.8),0,0}})),n(0.8),bits));
                auto cosine=trig::cosine(angle);cosine.negative=!cosine.negative;p.velocity.x = to_binary64(multiply(cosine,binary64(speed),bits));
                auto sine=trig::sine(angle);sine.negative=!sine.negative;p.velocity.y = to_binary64(multiply(sine,binary64(speed),bits));
            }else if(p.counters[0]==1){
                final_projectile_recolor(pools,index,238,119,0);
                const bool easier=signedWord(parameters.difficulty)<=1;
                const auto angle=degrees(to_binary64(add(random.real_number(c(easier?120.0:60.0),precision),n(easier?30.0:60.0),bits)));
                const auto speed=pick({{c(1.2),c(1.4),c(1.8),c(1.8),0,0}});
                p.velocity.x = to_binary64(multiply(trig::cosine(angle),binary64(speed),bits));p.velocity.y = to_binary64(multiply(trig::sine(angle),binary64(speed),bits));p.angle = angle;
            }else{
                final_projectile_recolor(pools,index,221,204,0);
                const auto dx=to_binary64(sub(binary64(player.position.x),binary64(p.position.x)));const auto dy=to_binary64(sub(binary64(player.position.y),binary64(p.position.y)));
                const auto angle=to_binary64(trig::atan2(dy,dx));const auto speed=to_binary64(multiply(binary64(pick({{c(0.9),c(1.1),c(1.8),c(1.8),0,0}})),n(1.6),bits));
                p.velocity.x = to_binary64(multiply(trig::cosine(angle),binary64(speed),bits));p.velocity.y = to_binary64(multiply(trig::sine(angle),binary64(speed),bits));p.angle = angle;
            }
        }else{move(p.position.x,p.velocity.x);move(p.position.y,p.velocity.y);if(age()>=110&&(fp::real(p.position.y)>472.||fp::real(p.position.x)<-24.||fp::real(p.position.x)>408.||fp::real(p.position.y)<=-100.))p.state = 0;}
        break;
    case ProjectileBehavior::MudDrop:case ProjectileBehavior::FallingFragment:
        if(behavior == ProjectileBehavior::FallingFragment)move(p.position.x,p.velocity.x);move(p.position.y,p.velocity.y);if(fp::real(p.position.y)>=463.)p.state = 0;break;
    case ProjectileBehavior::MudBoat:
        if(age()>=signedWord(p.counters[1])){
            move(p.position.x,p.velocity.x);
            if(age()%signedWord(parameters.integers[2])==signedWord(p.counters[3])){
                const auto slot=allocate_projectile(pools,{0,2,{{128,32,0}},0,255,1,41});
                if(slot!=-1){
                    auto& child=pools.bullets[slot];
                    child.position.x = to_binary64(sub(add(multiply(random.real_number(c(10.0),precision),n(0.1),bits),binary64(p.position.x),bits),n(0.5)));child.position.y = p.position.y;
                    const auto difficulty=parameters.difficulty;const auto vx=p.velocity.x^fp::signMask;
                    const auto xmax=c(difficulty==3?120.0:difficulty==2?110.0:difficulty==1?90.0:70.0);
                    const auto xfactor=add(multiply(random.real_number(xmax,precision),n(0.01),bits),n(0.1),bits);
                    child.velocity.x = to_binary64(multiply(multiply(xfactor,binary64(vx),bits),n(0.5),bits));
                    const auto ymax=c(difficulty==3?300.0:difficulty==2?250.0:difficulty==1?180.0:120.0);
                    const auto ybase=difficulty==3?n(0.7):difficulty==2?n(0.8):difficulty==1?n(0.9):integer(1);
                    child.velocity.y = to_binary64(add(multiply(random.real_number(ymax,precision),n(0.01),bits),ybase,bits));child.behavior = ProjectileBehavior::FallingFragment;
                }
            }
        }else if(age()>=signedWord(p.counters[0])){
            const auto fraction=to_binary64(divide(integer(p.age-p.counters[0]),integer(p.counters[1]-p.counters[0]),bits));
            p.position.x = to_binary64(add(multiply(binary64(p.velocity.x),binary64(fraction),bits),binary64(p.position.x),bits));
        }
        if(fp::real(p.position.x)<-64.||fp::real(p.position.x)>448.)p.state = 0;break;
    case ProjectileBehavior::TanukiLink:{
        const auto linked=p.counters[0];ProjectileLinks links(pools);auto& other=links[linked];
        if(p.counters[1]==0){
            move(p.position.x,p.velocity.x);other.position.x = to_binary64(add(binary64(other.position.x),binary64(p.values[0]),bits));
            const auto distance=magnitudeBits(to_binary64(sub(binary64(p.position.x),binary64(other.position.x))));
            if(fp::real(distance)<=48.){p.counters[1] = 1;p.values[4] = p.position.x;p.values[5] = other.position.x;}
        }else{
            p.values[6] = degrees(p.values[1]);move(p.values[1],p.values[7]);
            p.position.x = to_binary64(add(multiply(trig::sine(p.values[6]),binary64(p.values[2]),bits),binary64(p.values[4]),bits));
            other.position.x = to_binary64(add(multiply(trig::sine(p.values[6]),binary64(p.values[2]),bits),binary64(p.values[5]),bits));
        }break;
    }
    case ProjectileBehavior::Stationary:break;
    case ProjectileBehavior::TanukiBurst:
        p.position.x = to_binary64(add(multiply(trig::cosine(p.values[0]),n(76.0),bits),binary64(p.values[1]),bits));move(p.values[0],p.values[2]);break;
    case ProjectileBehavior::TanukiAimed:case ProjectileBehavior::TanukiReverse:
        p.position.x = to_binary64(add(multiply(binary64(p.velocity.x),binary64(p.values[1]),bits),binary64(p.position.x),bits));
        p.position.y = to_binary64(add(multiply(binary64(p.velocity.y),binary64(p.values[1]),bits),binary64(p.position.y),bits));
        if(age()>=180){
            if(p.age==180){
                const auto& boss=enemies.slot(phase.enemyIndex);
                const auto dx=to_binary64(behavior == ProjectileBehavior::TanukiAimed?sub(binary64(player.position.x),binary64(boss.position.x)):sub(binary64(boss.position.x),binary64(player.position.x)));
                const auto dy=to_binary64(behavior == ProjectileBehavior::TanukiAimed?sub(binary64(player.position.y),binary64(boss.position.y)):sub(binary64(boss.position.y),binary64(player.position.y)));
                p.angle = to_binary64(trig::atan2(dy,dx));auto cos=trig::cosine(p.angle);p.velocity.x = to_binary64(behavior == ProjectileBehavior::TanukiAimed?multiply(cos,n(2.5),bits):add(cos,cos,bits));
                auto sin=trig::sine(p.angle);p.velocity.y = to_binary64(behavior == ProjectileBehavior::TanukiAimed?multiply(sin,n(2.5),bits):add(sin,sin,bits));p.kind = 11;p.values[1] = 0;
            }
            if(fp::real(p.values[1])<1.)move(p.values[1],c(0.01));
            if(fp::real(p.velocity.y)>=0.?fp::real(p.position.y)>468.:fp::real(p.position.y)<-20.)p.state = 0;
            if(fp::real(p.velocity.x)>=0.?fp::real(p.position.x)>404.:fp::real(p.position.x)<-20.)p.state = 0;
        }else if(age()>=120)p.values[1] = to_binary64(multiply(binary64(p.values[1]),n(0.96),bits));
        break;
    default:THKKD_THROW((std::out_of_range("Final boss projectile behavior outside recovered set")));
    }
}
}
