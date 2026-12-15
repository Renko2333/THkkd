#pragma once
#include "core/stages/ExBossEarlyTimelineEngine.hpp"
namespace kaikeidou { namespace ex_boss_early_timeline_detail {
inline void Engine::normals(unsigned variant){
    const std::array<std::uint32_t,3> color=variant==1?std::array<std::uint32_t,3>{{0,0,255}}:variant==3?std::array<std::uint32_t,3>{{0,255,255}}:std::array<std::uint32_t,3>{{0,255,0}};
    if(variant==1&&stage.frame==1){enemy().behavior = 14;enemy().parameters.values[0] = constant(0x6d1a60);enemy().parameters.values[1] = constant(0x6d1a90);services.begin_boss_effect();}
    else if(stage.frame==(variant==1?81u:40u)){
        target();services.configure_phase(0,40,extra.boss_hp_multiplier*(variant==1?17000u:variant==3?16000u:15000u),0xfffffff6u);
        effect(12,color);integer(0)=random.integer_bits(1,precision,true)*2u-1u;if(variant==3)integer(1)=random.integer_bits(3,precision,true);costume(3);
    }
    const auto start=variant==1?120u:80u;if(frame()<start)return;
    if(variant==1){random.real_number(0x3ff0000000000000ull,precision);consume({{5,4,1,2,3}});}
    if(remainder(stage.frame,170)==start){
        const auto angle=m.store(m.mul(random.real_number(constant(0x6d1c60),precision),m.c(0x6d1950)));
        std::array<std::uint32_t,2> parents{};
        for(unsigned side=0;side<2;++side){
            const auto kind=variant==5?18u+8u*(side?integer(0)==1:integer(0)!=1):18u;
            parents[side]=static_cast<std::uint32_t>(allocate_projectile(pool,{kind,1,color,2,255,1,41}));if(parents[side]==0xffffffffu)continue;
            auto& b=bullet(parents[side]);b.position.x = enemy().position.x;b.position.y = enemy().position.y;b.behavior = 117;
            b.angle = variant==3&&side?m.store(m.add(m.mul(m.i(integer(0)),m.c(0x6d1b60)),m.q(angle))):angle;b.velocity.y = constant(0x6d1ad0);
            b.values[0] = variant==5?m.store(m.i((side?344u:20u)+(integer(0)!=1?20u:0u))):constant(side?0x6d2160:0x6d1a40);
            if(variant==3){b.values[1] = constant(0x6d2fb0);if(signed_word(integer(1))<=1)b.values[1] = m.store(m.mul(m.q(b.values[1]),m.c(0x6aca58)));}
            else b.values[1] = m.store(m.mul(m.i(integer(0)),m.c(0x6d2fb0)));
            b.values[9] = constant(variant==5?0x6d2f68:0x6d1bf0);b.clearProtected = 1;
        }
        for(unsigned i=0;i<8;++i){
            const auto first=orbit_child(parents[0],i,color,variant,false);const auto second=orbit_child(parents[1],i,color,variant,true);
            if(i==0||i==4)for(unsigned j=1;j<(variant==1?10u:variant==3?8u:9u);++j)link(first,second,j,variant==1?0x6d1898:variant==3?0x6d18e8:0x6d2658,color);
        }
        integer(0)=0u-integer(0);if(variant==3){++integer(1);if(integer(1)==4)integer(1)=0;}
    }
    if(remainder(stage.frame,300)==(variant==1?119:79))move_target();
}
}}
