#pragma once
#include "simulation/math/Trigonometry.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/math/CrtSse2Trig.hpp"
#include "simulation/stages/extra/ExBossMiddleTimelineEngine.hpp"
namespace kaikeidou { namespace ex_boss_middle_timeline_detail {
inline void Engine::phase11_sanae(){
    const auto aim=[&](){const auto dx=m.store(m.sub(m.load(player.position.x),q(enemy().position.x))),dy=m.store(m.sub(m.load(player.position.y),q(enemy().position.y)));real(0)=m.store(trig::atan2(dy,dx));};
    const auto shape=[&](unsigned layer){
        const std::array<std::uint32_t,3> color=layer==0?std::array<std::uint32_t,3>{{0,0,255}}:layer==1?std::array<std::uint32_t,3>{{0,255,0}}:std::array<std::uint32_t,3>{{255,0,0}};
        constexpr std::array<double,6> radii{{72.8,72.8,80.60000000000001,80.60000000000001,91.0,91.0}},angles{{0.54,-0.54,0.315,-0.315,0.14,-0.14}};
        for(unsigned i=0;i<10;++i){const auto slot=allocate_projectile(pool,{11,1,color,0,255,0,41});if(slot==-1)continue;auto& b=bullet(static_cast<std::uint32_t>(slot));
            b.values[0] = i<6?crt_sse2::bits(radii[i]):m.store(m.integer((i-5u)*26u));b.values[1] = i<6?crt_sse2::bits(angles[i]):0;b.values[2] = layer==0?crt_sse2::bits(-2.0943951023932):layer==1?0:crt_sse2::bits(2.0943951023932);
            auto value=trig::cosine(m.store(m.add(m.add(m.load(real(0)),m.load(b.values[2])),m.load(b.values[1]))));b.position.x = m.store(m.add(m.mul(value,m.load(b.values[0])),q(enemy().position.x)));
            value=trig::sine(m.store(m.add(m.add(m.load(real(0)),m.load(b.values[2])),m.load(b.values[1]))));b.position.y = m.store(m.add(m.mul(value,m.load(b.values[0])),q(enemy().position.y)));b.behavior = 156;b.clearProtected = 1;
        }
    };
    if(stage.frame==1)target(120.0,30.0);
    else if(stage.frame==80){actions.beginAttack(90,stage.bossHpMultiplier*20000u,spells::LayeredGravity);}
    else if(stage.frame==180){effect(12,{{0,0,255}});costume(3);}
    else if(stage.frame==220){aim();real(1)=crt_sse2::bits(1.6);real(2)=crt_sse2::bits(3.9415926535898);real(3)=crt_sse2::bits(296.0);integer(0)=0xffffffffu;shape(0);}
    else if(stage.frame==230)effect(12,{{0,255,0}});
    else if(stage.frame==270)shape(1);
    else if(stage.frame==280)effect(12,{{255,0,0}});
    else if(stage.frame==320)shape(2);
    else if(frame()>=340&&signedRemainder(stage.frame,2)==0){
        real(2)=m.store(m.add(m.load(real(2)),m.constant(0.08)));auto value=trig::cosine(real(2));auto x=m.store(m.add(m.mul(value,m.load(real(3))),m.constant(192.0)));
        value=trig::sine(real(2));auto y=m.store(m.add(m.mul(value,m.load(real(3))),m.constant(224.0)));
        if(compare(m.integer(0),m.load(x))>0)x=0;else if(compare(m.constant(384.0),m.load(x))<0)x=crt_sse2::bits(384.0);
        if(compare(m.integer(0),m.load(y))>0)y=0;else if(compare(m.constant(448.0),m.load(y))<0)y=crt_sse2::bits(448.0);
        ++integer(0);const auto layer=signedWord(integer(0))<=3?0u:signedWord(integer(0))>=4&&signedWord(integer(0))<=7?1u:2u;if(layer==2&&integer(0)==11)integer(0)=0xffffffffu;
        const std::array<std::uint32_t,3> color=layer==0?std::array<std::uint32_t,3>{{0,0,128}}:layer==1?std::array<std::uint32_t,3>{{0,128,0}}:std::array<std::uint32_t,3>{{128,0,0}};
        const auto slot=allocate_projectile(pool,{0,3,color,0,255,1,41});if(slot!=-1){auto& b=bullet(static_cast<std::uint32_t>(slot));b.position.x = x;b.position.y = y;b.values[0] = layer==0?crt_sse2::bits(-2.0943951023932):layer==1?0:crt_sse2::bits(2.0943951023932);b.behavior = 157;}
    }
    if(frame()>=220)aim();
    if(frame()>=600&&signedRemainder(stage.frame,400)==200){
        auto value=random.real_number(crt_sse2::bits(100.0),precision);put(enemy().parameters.values[0],m.add(value,m.constant(142.0)));
        const bool below=compare(m.constant(224.0),q(enemy().position.y))<0;value=random.real_number(crt_sse2::bits(40.0),precision);enemy().parameters.values[1] = m.store(below?m.add(value,m.constant(60.0)):m.sub(m.constant(388.0),value));enemy().parameters.values[2] = crt_sse2::bits(170.0);enemy().parameters.values[3] = crt_sse2::bits(170.0);
    }
}
}}
