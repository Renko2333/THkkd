#pragma once
#include "simulation/effects/Sound.hpp"
#include "simulation/Color.hpp"
#include "simulation/math/Trigonometry.hpp"
#include "simulation/math/PreciseMath.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/math/CrtSse2Trig.hpp"
#include "simulation/stages/extra/ExBossLateTimelineEngine.hpp"
namespace kaikeidou { namespace ex_boss_late_timeline_detail {
inline void Engine::phase16_sanae_final(){
    if(frame()>=4588&&frame()<=4800)for(unsigned i=0;i<3000;++i){auto& b=bullet(i);if(b.state==1&&b.kind==21&&b.color[2]==255&&compare(m.integer((4800u-stage.frame)*2u),m.add(m.load(b.position.x),m.constant(20.0)))<=0)remove_projectile(pool,i,100);}
    if(stage.frame==4800){clear_projectiles(pool,100);random.real_number(crt_sse2::bits(6283.0),precision);random.real_number(crt_sse2::bits(6283.0),precision);integer(0)=0;integer(1)=0;real(8)=crt_sse2::bits(64.0);real(9)=crt_sse2::bits(320.0);real(2)=crt_sse2::bits(192.0);const auto value=random.real_number(crt_sse2::bits(6283.0),precision);real(3)=m.store(m.mul(value,m.constant(0.001)));real(4)=real(3);real(5)=crt_sse2::bits(0.0165);real(6)=crt_sse2::bits(0.0244);real(7)=crt_sse2::bits(80.0);real(10)=crt_sse2::bits(1.9);}
    else if(stage.frame==4860){effect_at(10,{{255,0,0}},real(8),0);effect_at(10,{{0,0,255}},real(9),0);}
    if(frame()<4900)return;
    if(signedRemainder(stage.frame,180)>=140){integer(1)=1;if(signedRemainder(stage.frame,180)==140)pool.sounds.raise(SoundCue::Switch);}
    else{integer(1)=0;if(signedRemainder(stage.frame,180)==100)effect_at(10,{{255,0,255}},real(2),0);else if(signedRemainder(stage.frame,180)==0)pool.sounds.raise(SoundCue::Switch);}
    const auto line=[&](unsigned source,std::array<std::uint32_t,3> color){const auto packed=packedColor(color[0],color[1],color[2]);const auto y2=integer(0)+16u;const auto x2=colorInteger(m.add(m.constant(32.0),m.load(real(source))));const auto x1=colorInteger(m.add(m.constant(32.0),m.load(real(source))));actions.output.drawLine(x1,16,x2,y2,packed,1);};
    line(8,{{255,0,0}});line(9,{{0,0,255}});line(2,{{255,0,255}});if(signedWord(integer(0))<448)integer(0)+=8;
    if(signedRemainder(stage.frame,2)==0){
        const auto first=static_cast<std::uint32_t>(allocate_projectile(pool,{0,0,{{255,0,0}},0,255,0,41}));if(first!=0xffffffffu){auto& b=bullet(first);b.counters[0] = 0;b.position.y = crt_sse2::bits(-20.0);b.behavior = 192;b.clearProtected = 1;}
        const auto second=static_cast<std::uint32_t>(allocate_projectile(pool,{0,0,{{0,0,255}},0,255,0,41}));if(second!=0xffffffffu){auto& b=bullet(second);b.counters[0] = 0;b.position.y = crt_sse2::bits(-20.0);b.behavior = 192;b.clearProtected = 1;}
        const auto slot=allocate_projectile(pool,{9,0,{{255,0,255}},2,255,0,41});if(slot!=-1){auto& b=bullet(static_cast<std::uint32_t>(slot));b.position.x = crt_sse2::bits(-999999.0);b.position.y = crt_sse2::bits(-20.0);b.behavior = 193;b.clearProtected = 1;b.counters[0] = first;b.counters[1] = second;}
        auto value=trig::sine(real(3));bullet(first).position.x = m.store(m.add(m.mul(value,m.load(real(7))),m.load(real(8))));value=trig::sine(real(4));bullet(second).position.x = m.store(m.add(m.mul(value,m.load(real(7))),m.load(real(9))));
    }
    real(8)=m.store(m.add(m.load(real(8)),m.constant(0.02)));real(9)=m.store(m.sub(m.load(real(9)),m.constant(0.02)));real(3)=m.store(m.add(m.load(real(3)),m.load(real(5))));real(4)=m.store(m.add(m.load(real(4)),m.load(real(6))));real(5)=m.store(m.add(m.load(real(5)),m.constant(5e-06)));real(7)=m.store(m.add(m.load(real(7)),m.constant(0.005)));real(10)=m.store(m.add(m.load(real(10)),m.constant(0.0011)));
    if(frame()>=5200){real(5)=m.store(m.add(m.load(real(5)),m.constant(3.4e-05)));if(frame()>=5500)real(6)=m.store(m.add(m.load(real(6)),m.constant(3.5e-05)));}
}
}}
