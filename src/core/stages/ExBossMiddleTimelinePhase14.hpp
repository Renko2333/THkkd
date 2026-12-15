#pragma once
#include "core/stages/ExBossMiddleTimelineEngine.hpp"
namespace kaikeidou { namespace ex_boss_middle_timeline_detail {
inline void Engine::phase14(){
    if(player.bombTicks){protection.immunity=1;allocation.showMarker=0;}else{protection.immunity=0;allocation.showMarker=1;}
    if(character==0)phase14_reimu();else if(character==1)phase14_marisa();else phase14_sanae();
}
inline void Engine::phase14_reimu(){
    if(stage.frame==1){ex_boss_middle_timeline_name(context.spell_name,0x6c5e0c);services.configure_phase(1,70,20000,140);real(0)=m.store(m.mul(random.real_number(constant(0x6d1c60),precision),m.c(0x6d1950)));}
    else if(stage.frame==120){
        const auto initialize=[&](unsigned i,bool outer){auto& s=pool.secondary[i];s.active = 1;s.values[0] = m.store(m.mul(m.i(i),m.c(0x6d2618)));s.values[1] = constant(outer?0x6d2ef8:0x6d1f60);s.values[2] = constant(outer?0x6d2eb8:0x6d2ec0);s.values[3] = 0;
            auto value=math.cosine(s.values[0]);s.position.x = m.store(m.add(m.mul(value,m.q(s.values[1])),m.c(0x6d1a60)));value=math.sine(s.values[0]);s.position.y = m.store(m.add(m.mul(value,m.q(s.values[1])),m.c(0x6d1b38)));
            s.radius = 0;s.targetRadius = constant(0x6d1a90);s.color[0] = constant(0x6d18f0);s.color[1] = constant(0x6d1900);s.color[2] = constant(0x6d19d8);s.behavior = 158;s.touching = 0;s.phase = 0;
        };
        for(unsigned i=0;i<=4;++i)if(i!=1)initialize(i,false);for(unsigned i=10;i<=14;++i)initialize(i,true);pool.sound_triggers[18]=1;costume(3);
    }else if(stage.frame==240){effect(12,{{240,0,200}});costume(3);}
    else if(stage.frame==280){for(unsigned i=0;i<5;++i){auto& a=pool.secondary[i];a.phase = 1;a.radius = a.targetRadius;auto& b=pool.secondary[i+10u];b.phase = 1;b.radius = b.targetRadius;}}
    else if(stage.frame==540){effect(12,{{200,0,240}});costume(3);}
    if(frame()>=580&&remainder(stage.frame,20)==0){
        for(unsigned i=0;i<12;++i){const auto slot=allocate_projectile(pool,{0,0,{{200,0,240}},0,255,1,41});if(slot==-1)continue;auto& b=bullet(static_cast<std::uint32_t>(slot));b.values[0] = m.store(m.add(m.mul(m.i(i),m.c(0x6d2140)),m.q(real(0))));b.values[1] = constant(0x6d1ae8);
            auto value=math.cosine(b.values[0]);b.position.x = m.store(m.add(m.mul(value,m.q(b.values[1])),q(enemy().position.x)));value=math.sine(b.values[0]);b.position.y = m.store(m.add(m.mul(value,m.q(b.values[1])),q(enemy().position.y)));b.behavior = 159;
        }
        const auto value=random.real_number(constant(0x6d1858),precision);real(0)=m.store(m.sub(m.q(real(0)),m.add(m.mul(value,m.c(0x6d1950)),m.c(0x6d24f8))));
    }
}
inline void Engine::phase14_marisa(){
    if(stage.frame==1){ex_boss_middle_timeline_name(context.spell_name,0x6c5e28);services.configure_phase(1,70,6000,141);protection.graceSeconds=9;integer(1)=0;real(0)=constant(0x6d2eb0);integer(2)=0;real(1)=0;integer(3)=0;}
    else if(stage.frame==120){effect_at(12,{{255,255,255}},constant(0x6d1a60),constant(0x6d1af0));costume(3);}
    else if(stage.frame==500){effect_at(12,{{0,0,255}},constant(0x6d1a60),constant(0x6d1af0));costume(3);}
    if(frame()>=160&&remainder(stage.frame,20)==0){for(unsigned i=0;i<16;++i)if(static_cast<std::int64_t>(i)==remainder(integer(0),16)){auto& s=pool.secondary[i];s.counters[0] = 100;s.color[0] = 0x3ff0000000000000ull;s.color[1] = 0x3ff0000000000000ull;s.color[2] = 0x3ff0000000000000ull;pool.sound_triggers[18]=1;}++integer(0);}
    if(frame()<540||remainder(stage.frame,10)!=0)return;
    if(integer(3))--integer(3);++integer(2);
    if(remainder(integer(2),8)<=5&&integer(3)==0){const auto slot=allocate_projectile(pool,{2,1,{{0,0,255}},2,255,1,41});if(slot!=-1){auto& b=bullet(static_cast<std::uint32_t>(slot));auto value=math.cosine(real(0));b.velocity.x = m.store(m.mul(value,m.c(0x6d2150)));value=math.sine(real(0));b.velocity.y = m.store(m.mul(value,m.c(0x6d2150)));b.position.x = enemy().position.x;b.position.y = enemy().position.y;b.behavior = 164;}}
    if(integer(1)==0){real(0)=m.store(m.sub(m.q(real(0)),m.c(0x6d2638)));if(compare(m.c(0x6d1b60),m.q(real(0)))>0){integer(1)=1;integer(3)=6;}}
    else{real(0)=m.store(m.add(m.q(real(0)),m.c(0x6d2638)));if(compare(m.c(0x6d2eb0),m.q(real(0)))<0){integer(1)=0;integer(3)=6;}}
    if(remainder(stage.frame,20)==0)for(unsigned i=0;i<3;++i){const auto slot=allocate_projectile(pool,{3,2,{{255,127,255}},0,255,1,41});if(slot==-1)continue;auto& b=bullet(static_cast<std::uint32_t>(slot));
        const auto dx=m.store(m.sub(m.q(player.position.x),q(enemy().position.x))),dy=m.store(m.sub(m.q(player.position.y),q(enemy().position.y)));auto value=math.atan2(dy,dx);b.values[0] = m.store(m.add(m.add(value,m.c(0x6d2210)),m.mul(m.i(i),m.c(0x6d2008))));b.values[1] = constant(0x6d1ae8);
        value=math.cosine(b.values[0]);b.position.x = m.store(m.add(m.mul(value,m.q(b.values[1])),q(enemy().position.x)));value=math.sine(b.values[0]);b.position.y = m.store(m.add(m.mul(value,m.q(b.values[1])),q(enemy().position.y)));b.behavior = 165;
    }
}
inline void Engine::phase14_sanae(){
    if(stage.frame==1){ex_boss_middle_timeline_name(context.spell_name,0x6c5e48);services.configure_phase(1,77,20000,142);}if(frame()<120)return;
    auto step=remainder(stage.frame,1800)-120;if(step<0)step+=1800;
    const auto radial=[&](unsigned first,unsigned last,std::uint32_t radius){pool.sound_triggers[18]=1;for(unsigned i=0;i<6;++i){for(unsigned j=first;j<=last;++j)pool.secondary[i*4u+j].values[3] = constant(radius);for(unsigned j=first;j<=last;++j)pool.secondary[i*4u+j].values[5] = constant(0x6b25b8);}};
    const auto turn_one=[&](unsigned j,bool subtract,std::uint32_t angle,std::uint32_t rate){pool.sound_triggers[18]=1;for(unsigned i=0;i<6;++i){auto& s=pool.secondary[i*4u+j];s.values[2] = m.store(subtract?m.sub(m.q(s.values[2]),m.c(angle)):m.add(m.q(s.values[2]),m.c(angle)));s.values[4] = constant(rate);}};
    const auto turn_pair=[&](unsigned j,bool subtract,std::uint32_t angle){pool.sound_triggers[18]=1;for(unsigned i=0;i<6;++i){for(unsigned k=0;k<2;++k){auto& s=pool.secondary[i*4u+j+k*2u];s.values[2] = m.store(subtract?m.sub(m.q(s.values[2]),m.c(angle)):m.add(m.q(s.values[2]),m.c(angle)));}pool.secondary[i*4u+j].values[4] = constant(0x6d2e98);pool.secondary[i*4u+j+2u].values[4] = constant(0x6d2e98);}};
    const auto emit=[&](unsigned i,std::uint32_t speed){auto& s=pool.secondary[i];const auto angle=s.values[0],y=enemy().position.y,x=enemy().position.x;
        const auto blue=ex_boss_middle_timeline_convert(m.mul(m.q(s.color[2]),m.c(0x6d2fa0)));const auto green=ex_boss_middle_timeline_convert(m.mul(m.q(s.color[1]),m.c(0x6d2fa0)));const auto red=ex_boss_middle_timeline_convert(m.mul(m.q(s.color[0]),m.c(0x6d2fa0)));
        ex_boss_middle_timeline_emit(pool,{{10,0,{{red,green,blue}},0,255,1,41},x,y,1,0,constant(speed),angle,1,0},player,stage,random,precision,math);
    };
    if(step==0||step==900){effect_at(12,{{255,255,255}},constant(0x6d1a60),constant(0x6d1af0));costume(3);}
    else if(step==40||step==940){radial(step==40?1u:0u,step==40?3u:2u,0x6d2490);for(unsigned i=0;i<24;++i){if((i&1u)==(step==40?0u:1u))emit(i,0x6d1818);emit(i,0x6d1f90);emit(i,0x6d2b78);}}
    else if(step==120)radial(2,2,0x6d1fe8);
    else if(step==180)turn_one(0,true,0x6d2ea8,0x6d2ea0);
    else if(step==220)turn_pair(1,false,0x6d2138);
    else if(step==260)turn_one(2,true,0x6d1b60,0x6d18c8);
    else if(step==550||step==1450){for(unsigned i=0;i<24;++i)emit(i,0x6d2c50);}
    else if(step==650)radial(2,2,0x6d2490);
    else if(step==720||step==1620){radial(step==720?1u:0u,step==720?3u:2u,0x6d25c0);for(unsigned i=0;i<24;++i)emit(i,0x6d1f80);}
    else if(step==1020)radial(1,1,0x6d1fe8);
    else if(step==1080)turn_one(3,false,0x6d2948,0x6d2ea0);
    else if(step==1120)turn_pair(0,true,0x6d2e90);
    else if(step==1160)turn_one(1,false,0x6d2750,0x6d18c8);
    else if(step==1550)radial(1,1,0x6d2490);
}
}}
