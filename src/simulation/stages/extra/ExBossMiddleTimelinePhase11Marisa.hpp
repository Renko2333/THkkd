#pragma once
#include "simulation/effects/Sound.hpp"
#include "simulation/math/PreciseMath.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/math/CrtSse2Trig.hpp"
#include "simulation/math/Angles.hpp"
#include "simulation/stages/extra/ExBossMiddleTimelineEngine.hpp"
#include "simulation/stages/extra/ExBossMiddleTimelineGrid.hpp"
namespace kaikeidou { namespace ex_boss_middle_timeline_detail {
inline void Engine::phase11_marisa(){
    if(stage.frame==1)target(120.0,30.0);
    else if(stage.frame==100){
        effect(12,{{255,255,255}});integer(0)=0;integer(1)=0;integer(2)=0;bullet(1000).values[9] = crt_sse2::bits(-48.0);
        for(unsigned x=0;x<8;++x)for(unsigned y=0;y<12;++y)for(unsigned side=0;side<2;++side){const auto slot=y*10u+x+(side?0u:200u);auto& b=bullet(slot);
            b.state = 1;b.age = 0;b.transitionTicks = 0;b.grazeCooldown = 0;b.kind = side?27u:28u;b.blend = 0;b.opacity = 255;b.clearProtected = 1;b.contactDisabled = side?0u:1u;b.scale = 0x3ff0000000000000ull;b.slot = slot;
            const auto shade=side?0u:254u;ex_boss_middle_timeline_color(pool,slot,shade,shade,shade);b.gridCell() = 0;b.counters[0] = x;b.counters[1] = y;
            b.position.x = m.store(m.integer(b.counters[0]*48u-2976u));b.position.y = m.store(m.add(m.add(m.load(bullet(1000).values[9]),m.constant(24.0)),m.integer(b.counters[1]*48u)));b.behavior = side?154u:155u;
        }
    }else if(stage.frame==240){actions.beginAttack(90,stage.bossHpMultiplier*24000u,spells::ReversibleUniverse);enemy().parameters.values[0] = crt_sse2::bits(614.0);enemy().parameters.values[1] = 0;enemy().parameters.values[2] = crt_sse2::bits(60.0);enemy().parameters.values[3] = crt_sse2::bits(30.0);}
    if(frame()<140)return;
    if(frame()>=320){
        if(stage.frame==700){enemy().parameters.values[0] = crt_sse2::bits(172.0);enemy().parameters.values[1] = crt_sse2::bits(72.0);enemy().parameters.values[2] = crt_sse2::bits(100.0);enemy().parameters.values[3] = crt_sse2::bits(30.0);}
        else if(stage.frame==960){effect(12,{{0,0,255}});enemy().parameters.values[0] = crt_sse2::bits(192.0);costume(3);}
        else if(frame()>=1000&&signedRemainder(stage.frame,60)==0)for(unsigned i=0;i<2;++i){
            emit_projectiles(pool,{{12,2,{{0,0,255}},0,255,1,41},enemy().position.x,m.store(m.add(q(enemy().position.y),m.constant(20.0))),9,crt_sse2::bits(0.6981317007977333),m.store(m.add(m.mul(m.integer(i),m.constant(0.4)),m.constant(1.2))),crt_sse2::bits(angle::pi),0,0},player,stage,random,precision);
            emit_projectiles(pool,{{12,2,{{0,0,255}},0,255,1,41},enemy().position.x,m.store(m.add(q(enemy().position.y),m.constant(20.0))),9,crt_sse2::bits(0.6981317007977333),m.store(m.add(m.mul(m.integer(i),m.constant(0.4)),m.constant(2.4))),0,0,0},player,stage,random,precision);
        }
        bullet(1000).values[9] = m.store(m.add(m.load(bullet(1000).values[9]),m.constant(0.8)));
        if(compare(m.integer(0),m.load(bullet(1000).values[9]))<=0){
            bullet(1000).values[9] = m.store(m.sub(m.load(bullet(1000).values[9]),m.constant(48.0)));
            for(unsigned x=0;x<8;++x){for(unsigned y=11;y>=1;--y)bullet(y*10u+x).gridCell() = bullet((y-1u)*10u+x).gridCell();bullet(x).gridCell() = 0;}++integer(2);
            const auto place=[&](std::uint32_t value){for(unsigned i=0;i<3;++i){std::uint32_t x;do{x=random.integer_bits(7,precision,true);}while(bullet(x).gridCell()!=0);bullet(x).gridCell() = value;}};
            const auto residue=signedRemainder(integer(2),6);if(residue<=2){if(residue<=1)place(1);place(0xffffffffu);}else if(residue==4){for(unsigned x=0;x<8;++x)bullet(x).gridCell() = 0xffffffffu;}else if(residue==5){place(1);place(0xffffffffu);}
        }
        if(signedRemainder(stage.frame,180)==0)effect_at(13,{{255,255,255}},player.position.x,player.position.y);
        if(signedRemainder(stage.frame,180)==40){
            auto x=colorInteger(m.div(m.load(player.position.x),m.constant(48.0)));if(signedWord(x)<0)x=0;if(signedWord(x)>7)x=7;
            auto y=colorInteger(m.div(m.sub(m.load(player.position.y),m.load(bullet(1000).values[9])),m.constant(48.0)));if(signedWord(y)<0)y=0;if(signedWord(y)>11)y=11;
            ex_boss_middle_timeline_grid(pool,x,y);pool.sounds.raise(SoundCue::Switch);
        }
    }
    for(unsigned i=1;i<=8;++i){const auto y2=integer(0)+16u;actions.output.drawLine(i*48u+32u,16,i*48u+32u,y2,0xffffff,1);}
    for(unsigned i=1;i<=10;++i){
        const auto y2=colorInteger(m.add(m.add(m.add(m.constant(16.0),m.load(bullet(1000).values[9])),m.constant(0.0)),m.integer(i*48u)));const auto x2=integer(1)+32u;
        const auto y1=colorInteger(m.add(m.add(m.add(m.constant(16.0),m.load(bullet(1000).values[9])),m.constant(0.0)),m.integer(i*48u)));actions.output.drawLine(32,y1,x2,y2,0xffffff,1);
    }
    if(signedWord(integer(0))<=448)integer(0)+=4;if(signedWord(integer(1))<=384)integer(1)+=4;
}
}}
