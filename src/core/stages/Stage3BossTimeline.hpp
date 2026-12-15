// 原692200..69414A完整十阶段，保留入口Boss槽缓存及时间轴直接发弹。
#pragma once
#include "core/math/CrtSse2Trig.hpp"
#include "simulation/math/Angles.hpp"
#include "simulation/player/PlayerState.hpp"
#include "core/stages/Stage1Timeline.hpp"
#include "core/stages/StageBossServices.hpp"
#include "core/stages/StagePatternContext.hpp"
#include "core/stages/StageResourceContext.hpp"
#include "core/entities/BossPhaseContext.hpp"
#include "core/entities/EnemyDeathContext.hpp"
#include "core/shared/EffectPool.hpp"
#include "core/entities/ProjectileEmitter.hpp"
#include "core/stages/Stage3InitialMath.hpp"
#include "core/stages/Stage3BossTimelineContext.hpp"
#include "core/stages/Stage3BossTimelineArithmetic.hpp"
namespace kaikeidou {
inline void stage3_boss_segment(StageState& stage,EnemyPool& enemies,ProjectilePools& projectiles,
    EffectPool& effects,PlayerState& player,BossPhaseContext& phase,BossStageContext& context,
    StagePatternContext& extra,Stage3BossTimelineContext& extended,StageResourceContext& resources,
    Random& random,RandomPrecision precision,GameMath& math,StageBossServices& services,StageResourceServices& platform){
    (void)player;(void)resources;(void)platform;
    using namespace stage3_boss_timeline_detail;using Number=binary_float::Number;
    const auto bits=static_cast<unsigned>(precision);const Arithmetic m{bits};auto boss=phase.boss_index;
    const auto enemy=[&]() -> Enemy& {return boss==0xffffffffu?context.enemy_prefix:enemies.enemies.at(boss);};
    const auto c=[](double value){return crt_sse2::bits(value);};
    const auto r=[&](std::uint64_t offset){return m.q(offset);};
    const auto w=[&](std::uint64_t& offset,Number value){offset = m.store(value);};
    const auto pick=[&](std::array<std::uint32_t,6> values){return stage3_boss_timeline_pick_integer(stage.difficulty,values);};
    const auto real=[&](std::array<std::uint64_t,6> values){return stage3_boss_timeline_pick_real(stage.difficulty,values);};
    const auto effect_at=[&](std::uint32_t kind,std::uint64_t x,std::uint64_t y,std::uint32_t red,std::uint32_t green,std::uint32_t blue){
        const auto color=services.color(red,green,blue);allocate_effect(effects,projectiles.sound_triggers,{kind,color,x,y});
    };
    const auto effect=[&](std::uint32_t red,std::uint32_t green,std::uint32_t blue){const auto y=enemy().position.y,x=enemy().position.x;effect_at(12,x,y,red,green,blue);};
    const auto emit=[&](ProjectileAllocation allocation,std::uint64_t x,std::uint64_t y,std::uint32_t count,std::uint64_t spacing,std::uint64_t speed,std::uint64_t angle,std::uint32_t absolute,std::uint32_t configuration){
        emit_projectiles(projectiles,{allocation,x,y,count,spacing,speed,angle,absolute,configuration},player.position.x,player.position.y,stage,random,precision,math);
    };
    const auto move=[&](double target_y,double divisor){enemy().behavior = 55;w(enemy().parameters.values[0],m.div(m.sub(m.c(192.0),r(enemy().position.x)),m.c(divisor)));w(enemy().parameters.values[1],m.div(m.sub(m.c(target_y),r(enemy().position.y)),m.c(divisor)));};
    const auto rgb=[&](){return std::array<std::uint32_t,3>{{extra.integers_6_to_19[4],extra.integers_6_to_19[5],extra.integers_6_to_19[6]}};};
    auto& real20=extended.reals_20_to_29[0];
    switch(stage.subphase){
    case 0:
        if(stage.frame==1){boss=static_cast<std::uint32_t>(services.allocate_boss(3));enemy().behavior = 55;enemy().position.x = c(414.0);enemy().position.y = c(90.0);enemy().parameters.values[0] = c(-2.775);enemy().parameters.values[1] = 0;}
        else if(stage.frame==40)services.begin_boss_effect();
        else if(stage.frame==80)enemy().behavior = 0;
        else if(stage.frame==130){stage.subphase=1;stage.frame=0;}
        break;
    case 1:
        if(stage.frame==10){services.configure_phase(0,30,extra.boss_hp_multiplier*12000u,0xfffffff6u);enemy().behavior = 56;
            enemy().parameters.counters[0] = pick({{200,170,200,180,0,0}});enemy().parameters.values[0] = 0;enemy().parameters.values[1] = 0;
            enemy().parameters.values[2] = real({{c(0.009),c(0.009),c(0.018),c(0.018),0,0}});
            stage.integers[0]=10;stage.integers[1]=60;stage.integers[2]=pick({{20,16,12,10,0,0}});stage.reals[0]=real({{c(1.5),c(1.6),c(1.7),c(1.7),0,0}});
        }else if(stage.frame==26)effect(128,128,128);
        break;
    case 2:if(stage.frame==1)services.dialog(5);break;
    case 3:
        if(stage.frame==1)move(140.0,50.0);
        else if(stage.frame==51){effect(255,255,255);
            switch(stage.difficulty){case 0:copy_name(context.spell_name,name_6c67f4);break;case 1:copy_name(context.spell_name,name_6c6818);break;case 2:copy_name(context.spell_name,name_6c683c);break;case 3:copy_name(context.spell_name,name_6c6858);break;}
            services.configure_phase(1,40,extra.boss_hp_multiplier*12000u,31);enemy().behavior = 59;enemy().age = 70;
            enemy().parameters.counters[0] = pick({{300,280,250,250,0,0}});enemy().parameters.counters[1] = pick({{14,11,7,5,0,0}});stage.reals[0]=0;stage.reals[1]=c(384.0);
            context.extra_reals[0]=real({{c(1.1),c(1.4),c(1.5),c(1.6),0,0}});stage.integers[0]=0;
        }break;
    case 4:
        if(stage.frame==1)move(90.0,50.0);
        else if(stage.frame==51){services.configure_phase(0,30,extra.boss_hp_multiplier*12000u,0xfffffff6u);enemy().behavior = 57;enemy().age = 40;
            stage.integers[0]=10;stage.integers[1]=60;stage.integers[2]=pick({{60,38,14,10,0,0}});stage.reals[0]=real({{c(1.1),c(1.2),c(1.3),c(1.4),0,0}});
            effect_at(10,c(-16.0),c(150.0),128,128,128);
        }else if(stage.frame==20){effect_at(10,c(400.0),c(150.0),128,128,128);enemy().animation = 3;enemy().animationTicks = 0;enemy().animationFrame = 0;}
        break;
    case 5:
        if(stage.frame==1)move(50.0,50.0);
        else if(stage.frame==21){
            const bool normal=signed_word(stage.difficulty)<=2;extra.integers_6_to_19[4]=normal?20u:220u;extra.integers_6_to_19[5]=normal?80u:50u;extra.integers_6_to_19[6]=normal?200u:10u;
            for(unsigned i=0;i<4;++i){const auto color=rgb();effect_at(10,i>=2?c(448.0):0,i%2?c(448.0):0,color[0],color[1],color[2]);}
            enemy().animation = 3;enemy().animationTicks = 0;enemy().animationFrame = 0;
        }else if(stage.frame==51){
            switch(stage.difficulty){case 0:copy_name(context.spell_name,name_6c686c);break;case 1:copy_name(context.spell_name,name_6c6884);break;case 2:copy_name(context.spell_name,name_6c689c);break;case 3:copy_name(context.spell_name,name_6c68b4);break;}
            const auto hp=pick({{23000,23000,17000,17000,0,0}})*extra.boss_hp_multiplier;services.configure_phase(1,50,hp,35);enemy().behavior = 0;const auto color=rgb();effect(color[0],color[1],color[2]);
        }else if(stage.frame==60){stage.reals[0]=c(angle::halfPi);extra.real_4=0;stage.reals[1]=0;extended.reals_5_to_9[0]=0;context.extra_reals[0]=0;extended.reals_5_to_9[1]=0;context.extra_reals[1]=0;extended.reals_5_to_9[2]=0;
            extra.reals_10_to_19[0]=0;extra.reals_10_to_19[1]=0;extra.reals_10_to_19[2]=0;extra.reals_10_to_19[3]=0;extra.reals_10_to_19[4]=c(300.0);real20=c(angle::halfPi);
        }else if(signed_word(stage.frame)>=61){
            auto value=math.sine(extra.real_4);stage.reals[0]=m.store(m.add(m.add(m.mul(value,m.c(0.002)),m.c(0.01)),m.q(stage.reals[0])));
            value=math.sine(extended.reals_5_to_9[1]);context.extra_reals[0]=m.store(m.mul(value,m.c(200.0)));extended.reals_5_to_9[1]=m.store(m.add(m.q(extended.reals_5_to_9[1]),m.c(0.0069)));
            value=math.sine(extended.reals_5_to_9[2]);context.extra_reals[1]=m.store(m.mul(value,m.c(80.0)));extended.reals_5_to_9[2]=m.store(m.add(m.q(extended.reals_5_to_9[2]),m.c(0.0028)));
            extra.reals_10_to_19[4]=m.store(m.mul(m.q(extra.reals_10_to_19[4]),m.c(0.996)));
            if(stage.difficulty<=3){
                const auto difficulty=stage.difficulty;
                value=math.sine(extended.reals_5_to_9[0]);stage.reals[1]=m.store(m.mul(value,m.c(difficulty==0?200.0:difficulty==1?310.0:100.0)));
                extended.reals_5_to_9[0]=m.store(m.add(m.q(extended.reals_5_to_9[0]),m.c(0.001)));
                value=math.sine(extra.reals_10_to_19[1]);
                if(difficulty<=1)extra.reals_10_to_19[0]=m.store(m.mul(value,m.c(difficulty==0?0.13:0.31)));
                else extra.reals_10_to_19[0]=m.store(m.add(m.add(m.mul(value,m.c(difficulty==2?0.003:0.004)),m.c(difficulty==2?0.007:0.015)),m.q(extra.reals_10_to_19[0])));
                extra.reals_10_to_19[1]=m.store(m.add(m.q(extra.reals_10_to_19[1]),m.c(difficulty<=1?0.0088:0.0095)));
                value=math.sine(extra.reals_10_to_19[3]);extra.reals_10_to_19[2]=m.store(m.add(m.add(m.mul(value,m.c(difficulty%2?25.0:20.0)),m.c(difficulty==0?55.0:difficulty==1?45.0:difficulty==2?50.0:40.0)),m.q(extra.reals_10_to_19[4])));
                extra.reals_10_to_19[3]=m.store(m.add(m.q(extra.reals_10_to_19[3]),m.c(difficulty==0?0.0007:difficulty==1?0.011:0.013)));
                if(difficulty==3&&remainder(stage.frame,90)==0){emit({10,0,{{255,16,0}},2,255,1,41},enemy().position.x,enemy().position.y,7,c(0.8975979010256572),c(1.3),real20,1,0);real20=m.store(m.sub(m.q(real20),m.c(0.3)));}
            }
            if(stage.frame==61){
                for(std::uint32_t i=0;i<=4;++i)for(std::uint32_t j=0;j<=6;++j)for(std::uint32_t k=0;k<6;++k){
                    const auto base_x=m.store(m.mul(m.sub(m.c(3.0),m.i(j)),m.c(240.0)));const auto theta=m.store(m.mul(m.i(k),m.c(-0.5235987755983)));
                    auto v=math.cosine(theta);const auto x=m.store(m.add(m.mul(v,m.c(120.0)),m.q(base_x)));
                    const auto base_y=m.store(m.i(i*50u));v=math.sine(theta);const auto y=m.store(m.add(m.mul(v,m.c(150.0)),m.q(base_y)));
                    v=math.cosine(stage.reals[0]);const auto dx=m.store(m.sub(m.q(x),m.add(m.mul(v,m.q(stage.reals[1])),m.c(192.0))));
                    v=math.sine(stage.reals[0]);const auto dy=m.store(m.sub(m.q(y),m.add(m.mul(v,m.q(stage.reals[1])),m.c(224.0))));
                    auto angle=m.store(math.atan2(dy,dx));const auto square=m.store(m.add(m.mul(m.q(dx),m.q(dx)),m.mul(m.q(dy),m.q(dy))));const auto distance=m.store(finite_square_root(square,bits));
                    for(unsigned side=0;side<2;++side){
                        if(side)angle=m.store(m.add(m.q(angle),m.c(angle::pi)));
                        const auto index=allocate_projectile(projectiles,{18,0,rgb(),2,255,1,41});if(index==-1)continue;auto& bullet=projectiles.bullets[static_cast<std::size_t>(index)];
                        bullet.behavior = 48;bullet.counters[0] = side?0xffffffffu:1u;bullet.values[0] = angle;bullet.values[1] = distance;
                        auto origin=m.store(m.add(m.c(192.0),m.q(context.extra_reals[0])));v=math.cosine(stage.reals[0]);auto partial=m.store(m.add(m.mul(m.mul(m.i(bullet.counters[0]),m.q(stage.reals[1])),v),m.q(origin)));
                        auto argument=m.store(m.add(m.q(bullet.values[0]),m.q(extra.reals_10_to_19[0])));v=math.cosine(argument);bullet.position.x = m.store(m.add(m.mul(m.add(m.q(bullet.values[1]),m.q(extra.reals_10_to_19[2])),v),m.q(partial)));
                        origin=m.store(m.add(m.c(224.0),m.q(context.extra_reals[1])));v=math.sine(stage.reals[0]);partial=m.store(m.add(m.mul(m.mul(m.i(bullet.counters[0]),m.q(stage.reals[1])),v),m.q(origin)));
                        argument=m.store(m.add(m.q(bullet.values[0]),m.q(extra.reals_10_to_19[0])));v=math.sine(argument);bullet.position.y = m.store(m.add(m.mul(m.add(m.q(bullet.values[1]),m.q(extra.reals_10_to_19[2])),v),m.q(partial)));bullet.clearProtected = 1;
                    }
                }
            }
        }break;
    case 6:
        if(stage.frame==1)move(90.0,50.0);
        else if(stage.frame==51){services.configure_phase(0,30,extra.boss_hp_multiplier*12000u,0xfffffff6u);enemy().behavior = 58;stage.integers[0]=10;stage.integers[1]=60;stage.integers[2]=pick({{17,15,13,12,0,0}});stage.reals[0]=c(1.1);effect(128,128,128);}
        break;
    case 7:
        if(stage.frame==1)move(140.0,100.0);
        else if(stage.frame==90){stage.reals[1]=m.store(m.i(pick({{160,150,140,130,0,0}})));effect_at(10,m.store(m.sub(m.c(192.0),m.q(stage.reals[1]))),0,255,255,255);effect_at(10,m.store(m.add(m.c(192.0),m.q(stage.reals[1]))),0,255,255,255);enemy().animation = 3;enemy().animationTicks = 0;enemy().animationFrame = 0;}
        else if(stage.frame==101){
            switch(stage.difficulty){case 0:copy_name(context.spell_name,name_6c68d0);break;case 1:copy_name(context.spell_name,name_6c68e8);break;case 2:copy_name(context.spell_name,name_6c6900);break;case 3:copy_name(context.spell_name,name_6c6918);break;}
            services.configure_phase(1,50,26000,39);enemy().behavior = 0;enemy().position.x = c(192.0);enemy().position.y = c(140.0);stage.integers[0]=pick({{160,100,80,65,0,0}});stage.integers[1]=pick({{8,10,13,13,0,0}});stage.integers[3]=0;
        }else if(signed_word(stage.frame)>=130){
            if(remainder(stage.frame,5)==0)for(unsigned side=0;side<2;++side)for(unsigned position=0;position<3;++position){
                auto x=side?m.add(m.c(192.0),m.q(stage.reals[1])):m.sub(m.c(192.0),m.q(stage.reals[1]));if(position==0)x=m.sub(x,m.c(30.0));else if(position==2)x=m.add(x,m.c(30.0));
                emit({14,2,{{255,255,255}},0,255,0,41},m.store(x),c(-8.0),1,0,c(5.5),c(angle::halfPi),1,0);
            }
            if(remainder(stage.frame,20)==0)stage.integers[2]=random.integer_bits(255,precision,true);
            if(stage.frame==200){
                stage.reals[0]=c(-260.0);
                for(unsigned side=0;side<2;++side){
                    const auto index=allocate_projectile(projectiles,{19,1,{{255,100,0}},2,255,0,41});if(index==-1)continue;auto& bullet=projectiles.bullets[static_cast<std::size_t>(index)];
                    bullet.behavior = 49;bullet.values[0] = side?0:c(-angle::halfPi);bullet.values[1] = c(side?0.0143:0.01);bullet.values[2] = c(-angle::halfPi);bullet.values[3] = c(side?0.019:0.022);
                    bullet.values[4] = m.store(m.i(pick({{144,184,224,224,0,0}})));bullet.values[5] = m.store(m.i(pick({{80,90,100,100,0,0}})));bullet.position.x = m.store(side?m.add(m.c(192.0),m.q(stage.reals[1])):m.sub(m.c(192.0),m.q(stage.reals[1])));
                    auto value=math.sine(bullet.values[0]);const auto partial=m.store(m.add(m.mul(value,m.q(bullet.values[5])),m.q(bullet.values[4])));value=math.sine(bullet.values[2]);bullet.position.y = m.store(m.add(m.add(m.mul(value,m.q(bullet.values[5])),m.q(partial)),m.q(stage.reals[0])));bullet.clearProtected = 1;
                }
            }
            stage.reals[0]=m.store(m.mul(m.q(stage.reals[0]),m.c(0.995)));
            if(signed_word(stage.frame)>signed_word(stage.integers[0]+40u)){
                if(stage.integers[3]==0&&remainder(stage.frame,stage.integers[0])==0){stage.integers[3]=1;effect(255,255,255);}
                else if(remainder(stage.frame,stage.integers[0])==40){const auto spacing=stage3_initial_turn_rate(stage.integers[1],bits);emit({12,3,{{0,0,0}},0,255,1,41},enemy().position.x,enemy().position.y,stage.integers[1],spacing,c(1.5),0,0,50);}
            }
        }break;
    case 8:if(stage.frame==32)services.retire_boss(0);else if(stage.frame==196)services.dialog(6);break;
    case 9:if(stage.frame==1)services.award_stage_clear();else if(stage.frame==200){++stage.index;stage.part=0;stage.subphase=0;stage.frame=0;services.change_stage_resources(stage.index);}break;
    }
}
}
