#pragma once
#include "simulation/math/Trigonometry.hpp"
#include "simulation/math/PreciseMath.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/math/CrtSse2Trig.hpp"
#include "simulation/math/Angles.hpp"
#include "simulation/stages/extra/ExBossLateTimelineEngine.hpp"
namespace kaikeidou { namespace ex_boss_late_timeline_detail {
inline void Engine::phase16(){
    if(player.bombTicks){protection.immunity=1;allocation.showMarker=0;}else{protection.immunity=0;allocation.showMarker=1;}
    if(character==0)phase16_reimu();else if(character==1)phase16_marisa();else phase16_sanae();
}
inline void Engine::phase16_reimu(){
    const auto pulse=[&](unsigned mode,double radius,bool initial=false){const auto slot=allocate_projectile(pool,{29,3,{{255,255,255}},0,255,1,41});if(slot==-1)return;auto& b=bullet(static_cast<std::uint32_t>(slot));b.counters[0] = 0;b.counters[1] = mode;b.values[0] = crt_sse2::bits(radius);b.position.x = initial?crt_sse2::bits(192.0):real(0);b.position.y = initial?crt_sse2::bits(150.0):real(1);b.behavior = 168;b.contactDisabled = 1;b.clearProtected = 1;};
    const auto follow=[&](bool player_y,double rate){easeInPlace(real(0),player.position.x,real(2),m.precision);easeInPlace(real(1),player_y?player.position.y:crt_sse2::bits(100.0),real(2),m.precision);easeInPlace(real(2),0x3ff0000000000000ull,crt_sse2::bits(rate),m.precision);};
    const auto corners=[&](std::array<std::uint32_t,3> color){effect_at(10,color,0,0);effect_at(10,color,0,crt_sse2::bits(448.0));effect_at(10,color,crt_sse2::bits(384.0),0);effect_at(10,color,crt_sse2::bits(384.0),crt_sse2::bits(448.0));};
    const auto radial=[&](std::uint64_t angle,double speed,Number radius,std::array<std::uint32_t,3> color){const auto slot=allocate_projectile(pool,{12,0,color,0,255,0,41});if(slot==-1)return;auto& b=bullet(static_cast<std::uint32_t>(slot));b.counters[0] = 0;
        auto value=trig::cosine(angle);b.velocity.x = m.store(m.mul(value,m.constant(speed)));value=trig::sine(angle);b.velocity.y = m.store(m.mul(value,m.constant(speed)));value=trig::cosine(m.store(m.add(m.load(angle),m.constant(angle::pi))));b.position.x = m.store(m.add(m.mul(value,radius),m.constant(192.0)));value=trig::sine(m.store(m.add(m.load(angle),m.constant(angle::pi))));b.position.y = m.store(m.add(m.mul(value,radius),m.constant(224.0)));b.behavior = 169;b.angle = angle;
    };
    if(stage.frame==1){target(150.0,20.0);return;}
    if(stage.frame==150){pulse(0,80.0,true);costume(3);return;}
    if(stage.frame==210){presentation.entryState=4;real(0)=enemy().position.x;real(1)=enemy().position.y;real(2)=crt_sse2::bits(200.0);enemy().behavior = 0;enemy().position.x = crt_sse2::bits(90000.0);enemy().position.y = crt_sse2::bits(90000.0);return;}
    if(stage.frame==300){actions.beginAttack(100,0,spells::Skylark);return;}
    if(stage.frame==380){for(auto x:{60.0,324.0,192.0})effect_at(10,{{255,127,0}},crt_sse2::bits(x),0);return;}
    if(frame()>=420&&frame()<=1999){
        if(signedRemainder(stage.frame,2)!=0){const auto slot=allocate_projectile(pool,{0,0,{{255,127,0}},0,255,0,41});if(slot!=-1){auto& b=bullet(static_cast<std::uint32_t>(slot));b.counters[0] = 0;auto value=random.real_number(crt_sse2::bits(200.0),precision);b.velocity.x = m.store(m.add(m.mul(value,m.constant(0.001)),m.constant(-0.1)));value=random.real_number(crt_sse2::bits(500.0),precision);b.velocity.y = m.store(m.add(m.mul(value,m.constant(0.001)),m.constant(2.0)));value=random.real_number(crt_sse2::bits(4240.0),precision);b.position.x = m.store(m.add(m.mul(value,m.constant(0.1)),m.constant(-20.0)));b.position.y = crt_sse2::bits(-8.0);b.behavior = 167;}}
        constexpr std::array<double,6> radii{{80.0,100.0,120.0,140.0,160.0,250.0}};for(unsigned i=0;i<6;++i)if(stage.frame==600u+i*200u){pulse(1,radii[i]);break;}
        if(stage.frame==1999){clear_projectiles(pool,100);real(10)=crt_sse2::bits(-60.0);real(11)=crt_sse2::bits(444.0);}if(frame()>=210)follow(false,50.0);return;
    }
    if(frame()>=2000&&frame()<=3999){
        if(stage.frame==2000){effect_at(10,{{0,200,40}},crt_sse2::bits(10.0),0);effect_at(10,{{230,0,0}},crt_sse2::bits(374.0),0);}
        if(signedRemainder(stage.frame,3)==0&&frame()<=3860)for(unsigned side=0;side<2;++side){const auto color=side?std::array<std::uint32_t,3>{{230,0,0}}:std::array<std::uint32_t,3>{{0,200,40}};const auto slot=allocate_projectile(pool,{16,0,color,0,255,0,41});if(slot==-1)continue;auto& b=bullet(static_cast<std::uint32_t>(slot));b.counters[0] = 0;b.velocity.x = 0;b.velocity.y = crt_sse2::bits(side?1.9:1.4);b.position.x = real(10u+side);b.position.y = crt_sse2::bits(-8.0);b.behavior = 167;b.angle = crt_sse2::bits(angle::halfPi);}
        real(10)=m.store(m.add(m.load(real(10)),m.constant(1.95)));if(compare(m.constant(444.0),m.load(real(10)))<0)real(10)=m.store(m.sub(m.load(real(10)),m.constant(504.0)));
        real(11)=m.store(m.sub(m.load(real(11)),m.constant(2.37)));if(compare(m.constant(-60.0),m.load(real(11)))>0)real(11)=m.store(m.add(m.load(real(11)),m.constant(504.0)));
        if(signedRemainder(stage.frame,200)==100&&frame()<=3860)pulse(1,140.0);if(stage.frame==3999){clear_projectiles(pool,100);integer(0)=0;}follow(false,50.0);return;
    }
    if(frame()<4000)return;
    if(frame()<5500){
        if(signedRemainder(stage.frame,250)==90)corners(integer(0)==0?std::array<std::uint32_t,3>{{0,0,255}}:std::array<std::uint32_t,3>{{255,255,0}});
        else if(signedRemainder(stage.frame,250)==130){auto angle=m.store(m.mul(random.real_number(crt_sse2::bits(6283.0),precision),m.constant(0.001)));const auto color=integer(0)==0?std::array<std::uint32_t,3>{{0,0,255}}:std::array<std::uint32_t,3>{{255,255,0}};
            for(unsigned i=0;i<80;++i){radial(angle,1.1,m.constant(310.0),color);angle=m.store(m.add(m.load(angle),m.constant(0.07853981633974501)));}integer(0)=1u-integer(0);
        }
    }else if(stage.frame==5720)corners({{255,0,255}});
    else if(stage.frame==5760){for(unsigned i=0;i<80;++i){if(i<=3){auto angle=m.store(m.mul(random.real_number(crt_sse2::bits(6283.0),precision),m.constant(0.001)));for(unsigned j=0;j<110;++j){radial(angle,1.415,m.integer(i*10u+310u),{{255,0,255}});angle=m.store(m.add(m.load(angle),m.constant(0.05711986642890546)));}}
            else for(unsigned j=0;j<6;++j)radial(m.store(m.mul(m.integer(j),m.constant(1.0471975511966))),1.415,m.integer(i*10u+310u),{{255,0,255}});
        }
    }
    if(signedRemainder(stage.frame,200)==100)pulse(2,100.0);if(stage.frame==4000)real(2)=crt_sse2::bits(120.0);follow(true,20.0);
}
}}
