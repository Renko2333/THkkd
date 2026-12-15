// 原敌69..72；按原顺序保留signed除法、移动前缀、环上双点发射及原配置53。
#pragma once
#include "core/shared/ThrowGuard.hpp"
#include "core/stages/Stage4ThirdArithmetic.hpp"
#include "core/entities/EnemyPool.hpp"
#include "core/entities/ProjectileEmitter.hpp"
namespace kaikeidou {
inline void update_stage4_third_enemy(std::uint32_t behavior,Enemy& e,ProjectilePools& pool,std::uint64_t px,std::uint64_t py,
    PatternParameters& p,Random& random,RandomPrecision precision,GameMath& math){
    using namespace stage4_third_detail;const Arithmetic m{{static_cast<unsigned>(precision)}};
    const auto q=[&](std::uint64_t offset){return m.q(offset);};
    const auto put=[&](std::uint64_t& offset,binary_float::Number value){offset = m.store(value);};
    const auto age=[&](){return signed_word(e.age);};
    const auto emit=[&](std::uint32_t kind,std::array<std::uint32_t,3> color,std::uint32_t blend,std::uint64_t x,std::uint64_t y,
        std::uint32_t count,std::uint64_t spacing,std::uint64_t speed,std::uint64_t angle,std::uint32_t absolute,std::uint32_t config){
        emit_projectiles(pool,{{kind,0,color,blend,255,1,41},x,y,count,spacing,speed,angle,absolute,config},px,py,p,random,precision,math);
    };
    if(behavior==69){
        if(!remainder(e.age,e.parameters.counters[0])){
            const auto angle=e.parameters.values[0];
            const auto spacing=stage4_third_pick_real(p.difficulty,{{0,constant(0x6d1b60),constant(0x6d22d8),constant(0x6d22d8),0,0}});
            const auto count=stage4_third_pick_integer(p.difficulty,{{1,3,5,5,0,0}});
            emit(2,{{210,16,230}},2,e.position.x,e.position.y,count,spacing,constant(0x6d1a00),angle,1,0);
        }
        if(signed_word(p.game_frame)>=3300){
            if(crt_sse2::real(e.position.x)<192.){put(e.position.x,m.sub(q(e.position.x),m.c(0x6d19c0)));if(crt_sse2::real(e.position.x)< -30.)e.active = 0;}
            else{put(e.position.x,m.add(q(e.position.x),m.c(0x6d19c0)));if(crt_sse2::real(e.position.x)>414.)e.active = 0;}
        }else e.position.y = stage4_third_approach(e.position.y,py,constant(0x6b25b8),m.precision);
        return;
    }
    if(behavior==70){
        const auto cycle=remainder(e.age,e.parameters.counters[0]);
        if(cycle<=30){if(cycle%10==0&&e.parameters.counters[1]==1)emit(10,{{255,255,0}},0,e.position.x,e.position.y,1,0,e.parameters.values[2],0,0,0);}
        else{put(e.position.x,m.add(q(e.position.x),q(e.parameters.values[0])));put(e.position.y,m.add(q(e.position.y),q(e.parameters.values[1])));}
        if(crt_sse2::real(e.position.x)< -30.||crt_sse2::real(e.position.x)>414.)e.active = 0;
        return;
    }
    if(behavior==71){
        put(e.position.y,m.add(m.add(m.q(crt_sse2::bits(1.)),q(e.parameters.values[0])),q(e.position.y)));put(e.parameters.values[0],m.mul(q(e.parameters.values[0]),m.c(0x6d1b08)));
        if(!remainder(e.age,e.parameters.counters[0])&&age()<418){
            const auto count=stage4_third_pick_integer(p.difficulty,{{1,2,3,3,0,0}});
            emit(0,{{255,0,0}},0,e.position.x,e.position.y,count,constant(0x6d2688),constant(0x6d1948),constant(0x6d1860),0,51);
        }
        if(crt_sse2::real(e.position.y)>478.)e.active = 0;
        return;
    }
    if(behavior==72){
        if(age()<=100){put(e.position.x,m.add(m.mul(q(e.parameters.values[1]),m.c(0x6d1a88)),q(e.position.x)));put(e.position.y,m.add(q(e.position.y),m.c(0x6d1b28)));}
        else if(age()>=160&&age()<=1200){
            if(!remainder(e.age,e.parameters.counters[0])){
                for(unsigned side=0;side<2;++side){
                    const auto angle=[&](){return side?m.store(m.add(q(e.parameters.values[0]),m.c(0x6d1860))):e.parameters.values[0];};
                    const auto sine=math.sine(angle());const auto y=m.store(m.add(m.mul(sine,m.c(0x6d1878)),q(e.position.y)));
                    const auto cosine=math.cosine(angle());const auto x=m.store(m.add(m.mul(cosine,m.c(0x6d1878)),q(e.position.x)));
                    const auto blue=e.parameters.counters[1]==0xffffffffu?255u:0u;const auto red=e.parameters.counters[1]==0xffffffffu?0u:255u;
                    emit(1,{{red,255,blue}},0,x,y,1,0,constant(0x6d1a00),0,0,53);
                }
            }
            put(e.parameters.values[0],m.add(q(e.parameters.values[0]),q(e.parameters.values[1])));
        }else if(age()>=1300){put(e.position.x,m.add(m.mul(q(e.parameters.values[1]),m.c(0x6d1b90)),q(e.position.x)));put(e.position.y,m.sub(q(e.position.y),m.c(0x6d1a00)));if(crt_sse2::real(e.position.y)< -30.)e.active = 0;}
        return;
    }
    THKKD_THROW((std::out_of_range("Stage4 third enemy outside69..72")));
}
}
