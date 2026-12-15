#pragma once
#include "core/stages/ExBossHeavyEngine.hpp"
namespace kaikeidou { namespace ex_boss_heavy_detail {
inline void Engine::normal170(){
    const auto circle=[&](Number radius,std::uint32_t color){const auto r=ex_boss_heavy_integer(radius);const auto y=ex_boss_heavy_integer(m.q(at(0).position.y))+16u;const auto x=ex_boss_heavy_integer(m.q(at(0).position.x))+32u;services.draw_circle(x,y,r,color,0);};
    const auto line=[&](std::uint64_t angle,Number inner,Number outer){auto value=math.sine(angle);const auto y2=ex_boss_heavy_integer(m.add(m.mul(value,outer),m.q(at(0).position.y)))+16u;value=math.cosine(angle);const auto x2=ex_boss_heavy_integer(m.add(m.mul(value,outer),m.q(at(0).position.x)))+32u;value=math.sine(angle);const auto y1=ex_boss_heavy_integer(m.add(m.mul(value,inner),m.q(at(0).position.y)))+16u;value=math.cosine(angle);const auto x1=ex_boss_heavy_integer(m.add(m.mul(value,inner),m.q(at(0).position.x)))+32u;services.draw_line(x1,y1,x2,y2,0xffff,1);};
    for(std::uint32_t i=0;i<6;++i){

        if(at(0).counters[i]==1){
            const bool growing=compare(m.i(i*40u+80u),m.q(at(0).values[i]))>0;
            if(growing)at(0).values[i] = m.store(m.add(m.q(at(0).values[i]),m.c(0x6d1868)));
            circle(m.q(at(0).values[i]),growing?0xff00ffu:0xffffu);circle(m.add(m.q(at(0).values[i]),m.c(0x6d1868)),growing?0xff00ffu:0xffffu);
        }else if(at(0).counters[i]==2){circle(m.q(at(0).values[i]),0xff00ff);circle(m.add(m.q(at(0).values[i]),m.c(0x6d1868)),0xff00ff);circle(m.sub(m.q(at(0).values[i]),m.c(0x6d1868)),0xff00ff);}
        if(at(1).counters[i]!=1)continue;
        const auto inner=m.i(i*40u+40u),outer=m.i(i*40u+80u);auto angle=m.store(ex_boss_heavy_radians(at(1).values[i],m.precision));line(angle,inner,outer);
        constexpr std::array<std::uint32_t,6> rates{{0x6a6100,0x6d19c0,0x6d1f90,0x6d1f88,0x6d1f80,0x6d1f78}};
        at(1).values[i] = m.store(i&1u?m.sub(m.q(at(1).values[i]),m.c(rates[i])):m.add(m.q(at(1).values[i]),m.c(rates[i])));
        if(compare(m.c(0x6d1f70),m.q(at(1).values[i]))<=0)at(1).values[i] = m.store(m.sub(m.q(at(1).values[i]),m.c(0x6d1f70)));
        else if(compare(m.i(0),m.q(at(1).values[i]))>0)at(1).values[i] = m.store(m.add(m.q(at(1).values[i]),m.c(0x6d1f70)));
        angle=m.store(ex_boss_heavy_radians(at(1).values[i],m.precision));line(angle,inner,outer);
    }
    for(std::uint32_t i=100;signed_word(i)<=signed_word(p.integers[0]);++i){auto& c=at(i);
        if(c.kind==1&&c.counters[0]==0xffffffffu){
            c.position.x = m.store(m.add(m.q(c.position.x),m.q(c.velocity.x)));c.position.y = m.store(m.add(m.q(c.position.y),m.q(c.velocity.y)));
            const auto dx=m.sub(m.q(p.reals[0]),m.q(c.position.x)),dy=m.sub(m.q(p.reals[1]),m.q(c.position.y));const auto square=m.store(m.add(m.mul(dx,dx),m.mul(dy,dy)));const auto distance=ex_boss_heavy_sqrt(square,m.precision);
            if(compare(m.i(c.counters[1]*40u+80u),distance)<=0){c.counters[0] = c.counters[1];ex_boss_heavy_recolor(pool,i,255,0,255);for(unsigned j=0;j<6;++j)at(0).counters[j] = 1;}continue;
        }
        if(signed_word(c.counters[2])>=1){
            Number radius;
            if(signed_word(c.counters[1])>signed_word(c.counters[0])){c.values[0] = at(1).values[c.counters[1]];radius=m.add(m.i(c.counters[0]*40u+80u),m.mul(m.i(c.counters[2]),m.c(0x6d1ad0)));}
            else{c.values[0] = at(1).values[c.counters[0]];radius=m.sub(m.i(c.counters[0]*40u+80u),m.mul(m.i(c.counters[2]),m.c(0x6d1ad0)));}
            radius=m.q(m.store(radius));const auto angle=m.store(ex_boss_heavy_radians(c.values[0],m.precision));auto value=math.cosine(angle);c.position.x = m.store(m.add(m.mul(value,radius),m.q(p.reals[0])));value=math.sine(angle);c.position.y = m.store(m.add(m.mul(value,radius),m.q(p.reals[1])));
            c.counters[2] = c.counters[2]+1u;if(c.counters[2]==30){c.counters[3] = c.counters[1]-c.counters[0];c.counters[0] = c.counters[1];c.counters[2] = 0;c.counters[4] = 30;}continue;
        }
        c.values[0] = m.store(m.add(m.div(m.q(c.values[1]),m.c(0x6b25b8)),m.q(c.values[0])));
        if(compare(m.c(0x6d1f70),m.q(c.values[0]))<=0)c.values[0] = m.store(m.sub(m.q(c.values[0]),m.c(0x6d1f70)));else if(compare(m.i(0),m.q(c.values[0]))>0)c.values[0] = m.store(m.add(m.q(c.values[0]),m.c(0x6d1f70)));
        const auto angle=m.store(ex_boss_heavy_radians(c.values[0],m.precision)),radius=m.store(m.i(c.counters[0]*40u+80u));auto value=math.cosine(angle);c.position.x = m.store(m.add(m.mul(value,m.q(radius)),m.q(p.reals[0])));value=math.sine(angle);c.position.y = m.store(m.add(m.mul(value,m.q(radius)),m.q(p.reals[1])));
        if(signed_word(c.counters[0])<=4&&(c.counters[3]==1||c.counters[4]==0)){const auto delta=m.store(m.sub(m.q(c.values[0]),m.q(at(1).values[c.counters[0]+1])));if(compare(m.q(ex_boss_heavy_absolute(delta)),m.c(0x6d1948))<=0){c.counters[2] = 1;c.counters[1] = c.counters[0]+1u;}}
        if(signed_word(c.counters[0])>=1&&(c.counters[3]==0xffffffffu||c.counters[4]==0)){const auto delta=m.store(m.sub(m.q(c.values[0]),m.q(at(1).values[c.counters[0]])));if(compare(m.q(ex_boss_heavy_absolute(delta)),m.c(0x6d1948))<=0){c.counters[2] = 1;c.counters[1] = c.counters[0]-1u;}}
        if(signed_word(c.counters[4])>0)c.counters[4] = c.counters[4]-1u;
    }
}
}}
