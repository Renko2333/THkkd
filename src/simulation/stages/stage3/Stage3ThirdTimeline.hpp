// 三面后半段678C00..67935D；保留随机中间落点、池满翻转和环形敌参数缓存。
#pragma once
#include "simulation/stages/StageState.hpp"
#include "simulation/math/PreciseMath.hpp"
#include "simulation/math/CrtSse2Trig.hpp"
#include "simulation/math/Angles.hpp"
#include "simulation/projectile/ProjectilePattern.hpp"
#include "simulation/math/Trigonometry.hpp"
#include "simulation/math/FiniteDivide.hpp"
namespace kaikeidou {
inline void stage3_third_segment(StageState& stage,EnemyPool& enemies,ProjectilePools& projectiles,Random& random,RandomPrecision precision){
    using namespace binary_float;const auto bits=static_cast<unsigned>(precision);const PreciseMath m{bits};
    const auto n=[](double a){return binary64(crt_sse2::bits(a));};
    const auto frame=[&](){return stage.frame>>31?std::int64_t(stage.frame)-0x100000000ll:std::int64_t(stage.frame);};
    const auto pick=[&](std::array<std::uint32_t,6> values){return values[stage.difficulty<6?stage.difficulty:3];};
    const auto spawn=[&]()->Enemy*{const auto i=allocate_enemy(enemies);return i==-1?nullptr:&enemies.enemies[static_cast<std::size_t>(i)];};
    const auto header=[](Enemy& e,std::uint32_t kind,std::uint32_t hp,std::uint32_t items){e.kind = kind;e.maxHp = hp;e.hp = hp;e.drops = items;};
    if(frame()>=60&&frame()<=250){
        if(frame()%30==0)if(auto* e=spawn()){
            header(*e,1,80,2);e->behavior = 53;
            const auto cosine=trig::cosine(m.store(m.mul(m.integer(stage.frame),n(1.2))));
            e->position.x = m.store(m.add(m.mul(cosine,n(170.0)),n(192.0)));e->position.y = crt_sse2::bits(-20.0);
            e->parameters.values[0] = crt_sse2::bits(!(crt_sse2::real(e->position.x)<=192.)?1.3:-1.3);
            e->parameters.values[1] = crt_sse2::bits(!(crt_sse2::real(e->position.x)<=192.)?-0.08:0.08);
        }
    }else if(frame()>=400&&frame()<=700){
        if(stage.frame==400)stage.integers[2]=1;
        if(frame()%12==0){
            if(auto* e=spawn()){
                header(*e,stage.integers[2],120,1);e->behavior = 54;
                const auto angle=[&](){return m.store(m.mul(random.real_number(crt_sse2::bits(6283.0),precision),n(0.001)));};
                const auto x=m.store(m.add(m.mul(trig::sine(angle()),n(100.0)),n(192.0)));
                const auto xcos=trig::cosine(angle());e->position.x = m.store(m.add(m.mul(xcos,n(60.0)),binary64(x)));e->position.y = crt_sse2::bits(-20.0);
                const auto speed=m.store(m.add(m.mul(trig::sine(angle()),n(1.1)),n(3.0)));
                const auto speed_sine=trig::sine(angle());e->parameters.values[0] = m.store(m.add(m.mul(speed_sine,n(1.0)),binary64(speed)));
                e->parameters.values[1] = crt_sse2::bits(stage.integers[2]?2.8:-2.8);
            }
            stage.integers[2]=1u-stage.integers[2];
        }
    }else if(stage.frame==900||stage.frame==1650||stage.frame==1840){
        const bool first=stage.frame==900;const std::uint32_t count=first?16u:18u;
        const auto period=first?pick({{52,39,30,25,0,0}}):pick({{64,47,36,25,0,0}});
        for(std::uint32_t i=0;i<count;++i)if(auto* e=spawn()){
            header(*e,first?(i%4?3u:4u):(i%3?1u:0u),first?500u:130u,first?1u:2u);
            e->parameters.values[0] = crt_sse2::bits(-256.0);e->parameters.values[1] = crt_sse2::bits(128.0);
            e->parameters.values[2] = m.store(divide(m.mul(m.integer(i),n(angle::twoPi)),m.integer(count),bits));e->parameters.values[3] = crt_sse2::bits(1.8);
            const auto cosine=trig::cosine(e->parameters.values[2]);e->position.x = m.store(m.add(m.mul(cosine,n(100.0)),binary64(e->parameters.values[0])));
            const auto sine=trig::sine(e->parameters.values[2]);e->position.y = m.store(m.add(m.mul(sine,n(100.0)),binary64(e->parameters.values[1])));
            e->parameters.counters[0] = period;e->behavior = 45;
        }
    }else if(stage.frame==2400)clear_projectiles(projectiles,100);
    else if(stage.frame==2440){++stage.part;stage.subphase=0;stage.frame=0;}
}
}
