// 原189及191，圆形绘图、邻弹变种和延迟发射分别保留原先后次序。
#pragma once
#include "simulation/math/FloatBits.hpp"
#include "simulation/BattleActions.hpp"
#include "simulation/math/FiniteSqrt.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/math/PreciseMath.hpp"
#include "simulation/projectile/ProjectilePool.hpp"
#include "simulation/player/PlayerState.hpp"
#include "simulation/ThrowGuard.hpp"
#include "simulation/math/Trigonometry.hpp"
#include "simulation/math/Random.hpp"
namespace kaikeidou {
inline void update_ex_boss_control_projectile(ProjectilePools& pool,std::uint32_t index,ProjectileBehavior behavior,
    const PlayerState& player,Random& random,RandomPrecision precision,BattleActions& actions){
    const PreciseMath m{static_cast<unsigned>(precision)};auto& b=pool.bullets[index];
    if(behavior == ProjectileBehavior::DialogueMarker){
        if(b.counters[1]==0){
            b.position.x = easeToward(b.position.x,b.values[0],fp::bits(20.0),m.precision);
            b.position.y = easeToward(b.position.y,b.values[1],fp::bits(20.0),m.precision);return;
        }
        if(static_cast<std::uint32_t>(signedRemainder(b.age,300))==b.counters[0]*100u+90u){
            b.values[0] = player.position.x;b.values[1] = player.position.y;
        }
        b.position.x = easeToward(b.position.x,b.values[0],fp::bits(80.0),m.precision);
        b.position.y = easeToward(b.position.y,b.values[1],fp::bits(80.0),m.precision);
        const auto y=colorInteger(m.load(b.position.y),true)+16u;
        const auto x=colorInteger(m.load(b.position.x),true)+32u;
        actions.output.drawCircle(x,y,50,0xeeeeee,0);
        for(std::uint32_t i=0;i<3000;++i){
            auto& other=pool.bullets[i];if(other.state!=1||other.kind!=1)continue;
            const auto dx=m.store(m.sub(m.load(other.position.x),m.load(b.position.x)));
            const auto dy=m.store(m.sub(m.load(other.position.y),m.load(b.position.y)));
            const auto square=m.store(m.add(m.mul(m.load(dx),m.load(dx)),m.mul(m.load(dy),m.load(dy))));
            const auto distance=finite_square_root(square,m.precision);
            if(compare(distance,m.constant(50.0))<=0){other.kind = 4;other.blend = 0;}
        }
        return;
    }
    if(behavior == ProjectileBehavior::SpaceTimeFragment){
        const auto prior=b.counters[0],limit=b.counters[1];b.counters[0] = prior+1u;
        if(prior==limit){
            b.counters[0] = 0;const auto next=random.integer_bits(60,precision,true);b.counters[1] = next+180u;
            b.values[4] = fp::bits(100.0);
            const auto angle=m.store(m.mul(random.real_number(fp::bits(6283.0),precision),m.constant(0.001)));
            const auto radius=m.store(m.mul(random.real_number(fp::bits(500.0),precision),m.constant(0.1)));
            auto value=trig::cosine(angle);b.values[5] = m.store(m.add(m.mul(value,m.load(radius)),m.load(player.position.x)));
            value=trig::sine(angle);b.values[6] = m.store(m.add(m.mul(value,m.load(radius)),m.load(player.position.y)));
        }
        b.position.x = easeToward(b.position.x,b.values[5],b.values[4],m.precision);
        b.position.y = easeToward(b.position.y,b.values[6],b.values[4],m.precision);
        b.values[4] = easeToward(b.values[4],fp::bits(40.0),fp::bits(200.0),m.precision);
        if(signedRemainder(b.age,180)!=0)return;
        auto angle=m.store(m.mul(random.real_number(fp::bits(6283.0),precision),m.constant(0.001)));
        for(unsigned i=0;i<16;++i){
            const auto slot=allocate_projectile(pool,{20,3,{{0,0,0}},0,255,0,41});
            if(slot!=-1){
                auto& child=pool.bullets[static_cast<std::uint32_t>(slot)];
                child.position.x = b.position.x;child.position.y = b.position.y;child.values[0] = angle;
                child.values[1] = fp::bits(1.3);child.values[2] = m.store(m.mul(m.integer(b.counters[2]),m.constant(0.024)));child.behavior = ProjectileBehavior::SpaceTimeLink;
            }
            angle=m.store(m.add(m.load(angle),m.constant(0.392699081698725)));b.counters[2] = 0u-b.counters[2];
        }
        return;
    }
    THKKD_THROW((std::out_of_range("EX boss control projectile outside189/191")));
}
}
