#pragma once
#include "core/math/CrtSse2Trig.hpp"
#include "simulation/math/Angles.hpp"
#include "simulation/player/PlayerState.hpp"
#include "core/stages/ExBossLateTimelineServices.hpp"
#include "core/stages/ExBossLateTimelineArithmetic.hpp"
#include "core/stages/ExBossLateTimelineEmission.hpp"
#include "core/stages/Stage1Timeline.hpp"
#include "core/entities/ProjectilePattern.hpp"
#include "core/shared/EffectPool.hpp"
#include "core/entities/BossPhaseContext.hpp"
#include "core/entities/BossAllocationContext.hpp"
#include "core/entities/EnemyDamage.hpp"
#include "core/entities/EnemyDeathContext.hpp"
#include "core/stages/StagePatternContext.hpp"
#include "core/stages/Stage3BossTimelineContext.hpp"
#include "core/stages/Stage5BossTimelineSecondaryContact.hpp"
#include "core/entities/BossPresentationContext.hpp"
#include "core/stages/StageResourceContext.hpp"
#include "core/stages/Stage6RuntimeContext.hpp"
#include "core/shared/EffectUpdate.hpp"
#include "core/player/ItemPool.hpp"
#include "core/stages/ExBossLateTimelineColor.hpp"
namespace kaikeidou { namespace ex_boss_late_timeline_detail {
struct Engine{
    StageState& stage;EnemyPool& enemies;ProjectilePools& pool;EffectPool& effects;PlayerState& player;
    BossAllocationContext& allocation;EnemyDamageContext& protection;BossStageContext& context;
    StagePatternContext& extra;Stage3BossTimelineContext& extended;const std::uint32_t& character;
    Random& random;RandomPrecision precision;GameMath& math;ExBossLateTimelineServices& services;
    ItemPool& items;BossPresentationContext& presentation;StageResourceContext& background;EffectShake& shake;Stage6RuntimeContext& runtime;
    PlayerShotFireInput& input;const std::array<std::uint32_t,5>& bindings;const PlayerShotFireContext& fire;
    std::uint32_t boss;Arithmetic m;
    Enemy& enemy_at(std::uint32_t slot){ return stageEnemy(enemies,context,slot); }
    Enemy& enemy(){ return enemy_at(boss); }
    ProjectileLinks links{pool};
    Projectile& bullet(std::uint32_t slot){return links[slot];}
    std::uint32_t& integer(unsigned i){if(i<5)return stage.integers[i];if(i==5)return stage.pattern_integer_5;return extra.integers_6_to_19.at(i-6);}
    std::uint64_t& real(unsigned i){if(i<2)return stage.reals[i];if(i<4)return context.extra_reals[i-2];if(i==4)return extra.real_4;if(i<10)return extended.reals_5_to_9[i-5];if(i<20)return extra.reals_10_to_19[i-10];return extended.reals_20_to_29.at(i-20);}
    std::int64_t frame(){return signed_word(stage.frame);}
    void reset(){stage.frame=0;}
    void costume(std::uint32_t kind){enemy().animation = kind;enemy().animationTicks = 0;enemy().animationFrame = 0;}
    void target(double y=80.0,double rate=40.0){enemy().behavior = 17;enemy().parameters.values[0] = crt_sse2::bits(192.0);enemy().parameters.values[1] = crt_sse2::bits(y);enemy().parameters.values[2] = crt_sse2::bits(rate);enemy().parameters.values[3] = crt_sse2::bits(rate);}
    void effect(std::uint32_t kind,std::array<std::uint32_t,3> color){const auto y=enemy().position.y,x=enemy().position.x;const auto packed=services.color(color[0],color[1],color[2]);allocate_effect(effects,pool.sound_triggers,{kind,packed,x,y});}
    void effect_at(std::uint32_t kind,std::array<std::uint32_t,3> color,std::uint64_t x,std::uint64_t y){const auto packed=services.color(color[0],color[1],color[2]);allocate_effect(effects,pool.sound_triggers,{kind,packed,x,y});}
    void move_target(double y_base=70.0,double y_random=500.0){enemy().parameters.values[0] = player.position.x;const auto y=random.real_number(crt_sse2::bits(y_random),precision);enemy().parameters.values[1] = m.store(m.add(m.mul(y,m.c(0.1)),m.c(y_base)));if(compare(m.c(130.0),m.q(enemy().parameters.values[0]))>0)enemy().parameters.values[0] = crt_sse2::bits(130.0);else if(compare(m.c(254.0),m.q(enemy().parameters.values[0]))<0)enemy().parameters.values[0] = crt_sse2::bits(254.0);const auto x=random.real_number(crt_sse2::bits(60.0),precision);enemy().parameters.values[0] = m.store(m.add(m.add(x,m.c(-30.0)),m.q(enemy().parameters.values[0])));}
    std::uint32_t orbit_child(std::uint32_t parent,unsigned i,std::array<std::uint32_t,3> color,unsigned variant,bool second,unsigned delayed=1,unsigned kind=1,double initialRadius=0.0){
        const auto slot=static_cast<std::uint32_t>(allocate_projectile(pool,{kind,2,color,0,255,delayed,41}));if(slot==0xffffffffu)return slot;
        auto& b=bullet(slot);b.counters[0] = parent;b.counters[1] = i;b.values[0] = m.store(m.mul(m.i(b.counters[1]),m.c(variant==10?0.392699081698725:angle::quarterPi)));
        const auto radius=initialRadius?crt_sse2::bits(initialRadius):variant==5?crt_sse2::bits((integer(0)==1)!=second?50.0:90.0):crt_sse2::bits(50.0);b.values[1] = radius;
        b.angle = m.store(m.add(m.q(bullet(b.counters[0]).angle),m.q(b.values[0])));
        const auto& xparent=bullet(b.counters[0]);const auto cosine=math.cosine(b.angle);b.position.x = m.store(m.add(m.mul(cosine,m.q(b.values[1])),m.q(xparent.position.x)));
        const auto& yparent=bullet(b.counters[0]);const auto sine=math.sine(b.angle);b.position.y = m.store(m.add(m.mul(sine,m.q(b.values[1])),m.q(yparent.position.y)));
        b.behavior = 118;b.clearProtected = 1;return slot;
    }
    void link(std::uint32_t first,std::uint32_t second,unsigned numerator,double divisor,std::array<std::uint32_t,3> color,unsigned delayed=1){
        const auto slot=allocate_projectile(pool,{0,3,color,0,255,delayed,41});if(slot==-1)return;auto& b=bullet(static_cast<std::uint32_t>(slot));
        b.counters[0] = first;b.counters[1] = second;b.values[0] = m.store(m.div(m.i(numerator),m.c(divisor)));b.position.x = crt_sse2::bits(-500.0);b.position.y = crt_sse2::bits(-500.0);b.behavior = 119;
    }
    void phase16();void phase16_reimu();void phase16_marisa();void phase16_sanae();
    void phase16_sanae_moves();void phase16_sanae_final();
    void phase17();void phase17_reimu();void phase17_marisa();void phase17_sanae();void phase18();
    void phase19();void phase20();void phase20_reimu();void phase20_marisa();void phase20_sanae();
    void phase21();void phase22();void phase23();void phase24();void phase25();
};
}}
