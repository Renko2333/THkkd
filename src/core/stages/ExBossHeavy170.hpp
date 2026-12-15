#pragma once
#include "core/stages/ExBossHeavyEngine.hpp"
namespace kaikeidou { namespace ex_boss_heavy_detail {
inline void Engine::normal170(){
    const auto circle=[&](Number radius,std::uint32_t color){const auto r=ex_boss_heavy_integer(radius);const auto y=ex_boss_heavy_integer(m.load(at(0).position.y))+16u;const auto x=ex_boss_heavy_integer(m.load(at(0).position.x))+32u;services.draw_circle(x,y,r,color,0);};
    const auto line=[&](std::uint64_t angle,Number inner,Number outer){auto value=math.sine(angle);const auto y2=ex_boss_heavy_integer(m.add(m.mul(value,outer),m.load(at(0).position.y)))+16u;value=math.cosine(angle);const auto x2=ex_boss_heavy_integer(m.add(m.mul(value,outer),m.load(at(0).position.x)))+32u;value=math.sine(angle);const auto y1=ex_boss_heavy_integer(m.add(m.mul(value,inner),m.load(at(0).position.y)))+16u;value=math.cosine(angle);const auto x1=ex_boss_heavy_integer(m.add(m.mul(value,inner),m.load(at(0).position.x)))+32u;services.draw_line(x1,y1,x2,y2,0xffff,1);};
    for(std::uint32_t i=0;i<6;++i){

        if(at(0).counters[i]==1){
            const bool growing=compare(m.integer(i*40u+80u),m.load(at(0).values[i]))>0;
            if(growing)at(0).values[i] = m.store(m.add(m.load(at(0).values[i]),m.constant(1.0)));
            circle(m.load(at(0).values[i]),growing?0xff00ffu:0xffffu);circle(m.add(m.load(at(0).values[i]),m.constant(1.0)),growing?0xff00ffu:0xffffu);
        }else if(at(0).counters[i]==2){circle(m.load(at(0).values[i]),0xff00ff);circle(m.add(m.load(at(0).values[i]),m.constant(1.0)),0xff00ff);circle(m.sub(m.load(at(0).values[i]),m.constant(1.0)),0xff00ff);}
        if(at(1).counters[i]!=1)continue;
        const auto inner=m.integer(i*40u+40u),outer=m.integer(i*40u+80u);auto angle=m.store(ex_boss_heavy_radians(at(1).values[i],m.precision));line(angle,inner,outer);
        constexpr std::array<double,6> rates{{0.0,0.5,0.46,0.42,0.38,0.55}};
        at(1).values[i] = m.store(i&1u?m.sub(m.load(at(1).values[i]),m.constant(rates[i])):m.add(m.load(at(1).values[i]),m.constant(rates[i])));
        if(compare(m.constant(360.0),m.load(at(1).values[i]))<=0)at(1).values[i] = m.store(m.sub(m.load(at(1).values[i]),m.constant(360.0)));
        else if(compare(m.integer(0),m.load(at(1).values[i]))>0)at(1).values[i] = m.store(m.add(m.load(at(1).values[i]),m.constant(360.0)));
        angle=m.store(ex_boss_heavy_radians(at(1).values[i],m.precision));line(angle,inner,outer);
    }
    for(std::uint32_t i=100;signed_word(i)<=signed_word(p.integers[0]);++i){auto& c=at(i);
        if(c.kind==1&&c.counters[0]==0xffffffffu){
            c.position.x = m.store(m.add(m.load(c.position.x),m.load(c.velocity.x)));c.position.y = m.store(m.add(m.load(c.position.y),m.load(c.velocity.y)));
            const auto dx=m.sub(m.load(p.reals[0]),m.load(c.position.x)),dy=m.sub(m.load(p.reals[1]),m.load(c.position.y));const auto square=m.store(m.add(m.mul(dx,dx),m.mul(dy,dy)));const auto distance=ex_boss_heavy_sqrt(square,m.precision);
            if(compare(m.integer(c.counters[1]*40u+80u),distance)<=0){c.counters[0] = c.counters[1];ex_boss_heavy_recolor(pool,i,255,0,255);for(unsigned j=0;j<6;++j)at(0).counters[j] = 1;}continue;
        }
        if(signed_word(c.counters[2])>=1){
            Number radius;
            if(signed_word(c.counters[1])>signed_word(c.counters[0])){c.values[0] = at(1).values[c.counters[1]];radius=m.add(m.integer(c.counters[0]*40u+80u),m.mul(m.integer(c.counters[2]),m.constant(1.5)));}
            else{c.values[0] = at(1).values[c.counters[0]];radius=m.sub(m.integer(c.counters[0]*40u+80u),m.mul(m.integer(c.counters[2]),m.constant(1.5)));}
            radius=m.load(m.store(radius));const auto angle=m.store(ex_boss_heavy_radians(c.values[0],m.precision));auto value=math.cosine(angle);c.position.x = m.store(m.add(m.mul(value,radius),m.load(p.reals[0])));value=math.sine(angle);c.position.y = m.store(m.add(m.mul(value,radius),m.load(p.reals[1])));
            c.counters[2] = c.counters[2]+1u;if(c.counters[2]==30){c.counters[3] = c.counters[1]-c.counters[0];c.counters[0] = c.counters[1];c.counters[2] = 0;c.counters[4] = 30;}continue;
        }
        c.values[0] = m.store(m.add(m.div(m.load(c.values[1]),m.constant(100.0)),m.load(c.values[0])));
        if(compare(m.constant(360.0),m.load(c.values[0]))<=0)c.values[0] = m.store(m.sub(m.load(c.values[0]),m.constant(360.0)));else if(compare(m.integer(0),m.load(c.values[0]))>0)c.values[0] = m.store(m.add(m.load(c.values[0]),m.constant(360.0)));
        const auto angle=m.store(ex_boss_heavy_radians(c.values[0],m.precision)),radius=m.store(m.integer(c.counters[0]*40u+80u));auto value=math.cosine(angle);c.position.x = m.store(m.add(m.mul(value,m.load(radius)),m.load(p.reals[0])));value=math.sine(angle);c.position.y = m.store(m.add(m.mul(value,m.load(radius)),m.load(p.reals[1])));
        if(signed_word(c.counters[0])<=4&&(c.counters[3]==1||c.counters[4]==0)){const auto delta=m.store(m.sub(m.load(c.values[0]),m.load(at(1).values[c.counters[0]+1])));if(compare(m.load(ex_boss_heavy_absolute(delta)),m.constant(2.0))<=0){c.counters[2] = 1;c.counters[1] = c.counters[0]+1u;}}
        if(signed_word(c.counters[0])>=1&&(c.counters[3]==0xffffffffu||c.counters[4]==0)){const auto delta=m.store(m.sub(m.load(c.values[0]),m.load(at(1).values[c.counters[0]])));if(compare(m.load(ex_boss_heavy_absolute(delta)),m.constant(2.0))<=0){c.counters[2] = 1;c.counters[1] = c.counters[0]-1u;}}
        if(signed_word(c.counters[4])>0)c.counters[4] = c.counters[4]-1u;
    }
}
}}
