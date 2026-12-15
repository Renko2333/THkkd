#pragma once
#include "core/math/CrtSse2Trig.hpp"
#include "simulation/math/Angles.hpp"
#include "core/stages/ExBossLateTimelineEngine.hpp"
namespace kaikeidou { namespace ex_boss_late_timeline_detail {
inline void Engine::phase19(){
    const auto satellites=[&](std::uint32_t parent,unsigned count_index,unsigned layers,double radial_step,double radial_base,std::uint32_t kind,std::int32_t group,std::array<std::uint32_t,3> color,bool track){
        for(std::uint32_t i=0;signed_word(i)<signed_word(integer(count_index));++i)for(unsigned j=0;j<layers;++j){const auto slot=allocate_projectile(pool,{kind,group,color,0,255,1,41});if(slot==-1)continue;auto& b=bullet(static_cast<std::uint32_t>(slot));b.counters[0] = parent;b.counters[1] = i;
            b.values[0] = m.store(m.mul(m.div(m.c(angle::twoPi),m.i(integer(count_index))),m.i(b.counters[1])));b.values[1] = m.store(m.add(m.mul(m.i(j),m.c(radial_step)),m.c(radial_base)));b.angle = m.store(m.add(m.q(bullet(b.counters[0]).angle),m.q(b.values[0])));
            const auto& px=bullet(b.counters[0]);auto value=math.cosine(b.angle);b.position.x = m.store(m.add(m.mul(value,m.q(b.values[1])),m.q(px.position.x)));const auto& py=bullet(b.counters[0]);value=math.sine(b.angle);b.position.y = m.store(m.add(m.mul(value,m.q(b.values[1])),m.q(py.position.y)));b.behavior = 118;b.clearProtected = 1;
            if(track){if(i==0&&j==0)integer(3)=static_cast<std::uint32_t>(slot);else if(i==3&&j==0)integer(4)=static_cast<std::uint32_t>(slot);}
        }
    };
    constexpr std::array<std::array<std::uint32_t,3>,3> colors{{{{0,255,0}},{{255,0,0}},{{0,0,255}}}};
    const auto outer_position=[&](bool vertical,bool extended_position){auto value=vertical?math.sine(crt_sse2::bits(4.1887902047864)):math.cosine(crt_sse2::bits(4.1887902047864));const auto first=m.store(m.add(m.mul(value,m.c(170.0)),m.c(vertical?224.0:192.0)));if(!extended_position)return first;
        value=vertical?math.sine(crt_sse2::bits(-0.5235987755983)):math.cosine(crt_sse2::bits(-0.5235987755983));return m.store(m.add(m.mul(value,m.c(140.0)),m.q(first)));
    };
    if(stage.frame==40){
        pool.cursors[0]=0;pool.cursors[1]=0;pool.cursors[2]=1000;pool.cursors[3]=2000;target(224.0,20.0);services.configure_phase(0,70,extra.boss_hp_multiplier*23000u,0xfffffff6u);
        real(0)=crt_sse2::bits(0.0045);real(3)=crt_sse2::bits(-0.009);real(10)=crt_sse2::bits(210.0);integer(0)=18;integer(1)=6;
        real(1)=m.store(m.sub(m.q(real(3)),m.div(m.mul(m.sub(m.q(real(0)),m.q(real(3))),m.i(integer(0))),m.i(integer(1)))));
        // 原masked FIDIV零除数正常存负无穷，见divide-r3双版三精度原片段结果。
        real(2)=integer(2)==0?0xfff0000000000000ull:m.store(m.sub(m.q(real(3)),m.div(m.mul(m.sub(m.q(real(0)),m.q(real(3))),m.i(integer(0))),m.i(integer(2)))));real(4)=0;effect_at(10,{{32,32,32}},crt_sse2::bits(192.0),crt_sse2::bits(224.0));costume(3);
    }else if(stage.frame==80){ex_boss_late_timeline_emit(pool,{{2,3,{{0,0,0}},0,255,1,41},crt_sse2::bits(192.0),crt_sse2::bits(224.0),16,crt_sse2::bits(0.392699081698725),crt_sse2::bits(1.1),0,0,0},player,stage,random,precision,math);}
    else if(stage.frame==170){effect_at(10,{{255,255,255}},crt_sse2::bits(192.0),crt_sse2::bits(224.0));costume(3);}
    else if(stage.frame==210){const auto parent=static_cast<std::uint32_t>(allocate_projectile(pool,{26,1,{{255,255,255}},2,255,1,41}));if(parent!=0xffffffffu){auto& b=bullet(parent);b.position.x = crt_sse2::bits(192.0);b.position.y = crt_sse2::bits(224.0);b.behavior = 123;b.angle = 0;b.clearProtected = 1;}satellites(parent,0,3,20.0,100.0,1,2,{{255,255,255}},false);}
    else if(stage.frame==260){
        for(unsigned i=0;i<3;++i){const auto angle=m.store(m.add(m.mul(m.i(i),m.c(2.0943951023932)),m.c(-angle::halfPi)));auto value=math.sine(angle);const auto y=m.store(m.add(m.mul(value,m.q(real(10))),m.c(224.0)));value=math.cosine(angle);const auto x=m.store(m.add(m.mul(value,m.q(real(10))),m.c(192.0)));effect_at(10,colors[i],x,y);}
        effect_at(10,{{0,0,0}},crt_sse2::bits(192.0),crt_sse2::bits(224.0));auto y=outer_position(true,false);auto x=outer_position(false,false);effect_at(10,{{0,255,255}},x,y);y=outer_position(true,true);x=outer_position(false,true);effect_at(10,{{255,255,0}},x,y);effect_at(10,{{255,0,255}},crt_sse2::bits(317.0),crt_sse2::bits(164.0));
    }else if(stage.frame==300){
        for(unsigned i=0;i<3;++i){const auto angle=m.store(m.add(m.mul(m.i(i),m.c(2.0943951023932)),m.c(-angle::halfPi)));const auto parent=static_cast<std::uint32_t>(allocate_projectile(pool,{18,1,colors[i],2,255,1,41}));if(parent!=0xffffffffu){auto& b=bullet(parent);auto value=math.cosine(angle);b.position.x = m.store(m.add(m.mul(value,m.q(real(10))),m.c(192.0)));value=math.sine(angle);b.position.y = m.store(m.add(m.mul(value,m.q(real(10))),m.c(224.0)));b.behavior = 124;b.angle = angle;b.values[0] = angle;b.clearProtected = 1;}satellites(parent,1,3,20.0,50.0,1,2,colors[i],false);}
        auto parent=static_cast<std::uint32_t>(allocate_projectile(pool,{18,1,{{0,0,0}},0,255,1,41}));if(parent!=0xffffffffu){auto& b=bullet(parent);b.position.x = crt_sse2::bits(192.0);b.position.y = crt_sse2::bits(224.0);b.behavior = 125;b.angle = 0;b.clearProtected = 1;}satellites(parent,1,4,20.0,50.0,1,2,{{0,0,0}},true);
        parent=static_cast<std::uint32_t>(allocate_projectile(pool,{18,2,{{0,255,255}},0,255,1,41}));if(parent!=0xffffffffu){auto& b=bullet(parent);b.position.x = outer_position(false,false);b.position.y = outer_position(true,false);b.behavior = 126;b.angle = crt_sse2::bits(0.5235987755983);b.clearProtected = 1;}satellites(parent,1,3,20.0,50.0,1,3,{{0,255,255}},false);
        parent=static_cast<std::uint32_t>(allocate_projectile(pool,{2,2,{{255,255,0}},0,255,1,41}));if(parent!=0xffffffffu){auto& b=bullet(parent);b.position.x = outer_position(false,true);b.position.y = outer_position(true,true);b.behavior = 125;b.angle = 0;b.clearProtected = 1;}satellites(parent,1,3,10.0,30.0,0,3,{{255,255,0}},false);
        for(unsigned side=0;side<2;++side)for(unsigned i=1;i<12;++i){const auto slot=allocate_projectile(pool,{0,3,{{255,0,255}},0,255,1,41});if(slot==-1)continue;auto& b=bullet(static_cast<std::uint32_t>(slot));b.counters[0] = integer(3u+side);b.position.x = crt_sse2::bits(-500.0);b.position.y = crt_sse2::bits(-500.0);b.values[0] = m.store(m.i(i));b.behavior = 127;b.clearProtected = 1;}
    }
    if(frame()>=331&&frame()<=1000){if(compare(m.i(1),m.q(real(4)))>0)real(4)=m.store(m.add(m.q(real(4)),m.c(0.004)));}
    else if(frame()>=1600&&compare(m.c(-1.1),m.q(real(4)))<0)real(4)=m.store(m.sub(m.q(real(4)),m.c(0.01)));
}
}}
