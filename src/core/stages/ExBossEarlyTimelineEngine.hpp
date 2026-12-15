#pragma once
#include "simulation/math/Integer.hpp"
#include "simulation/math/PreciseMath.hpp"
#include "core/math/CrtSse2Trig.hpp"
#include "simulation/math/Angles.hpp"
#include "simulation/player/PlayerState.hpp"
#include "core/stages/ExBossEarlyTimelineServices.hpp"
#include "core/stages/ExBossEarlyTimelineEmission.hpp"
#include "core/stages/Stage1Timeline.hpp"
#include "core/entities/ProjectilePattern.hpp"
#include "core/shared/EffectPool.hpp"
#include "core/entities/BossPhaseContext.hpp"
#include "core/entities/BossAllocationContext.hpp"
#include "core/entities/EnemyDamage.hpp"
#include "core/entities/EnemyDeathContext.hpp"
#include "core/stages/Stage5BossTimelineSecondaryContact.hpp"
namespace kaikeidou { namespace ex_boss_early_timeline_detail {
using Number=binary_float::Number;
struct Engine{
    StageState& stage;EnemyPool& enemies;ProjectilePools& pool;EffectPool& effects;const PlayerState& player;
    BossAllocationContext& allocation;EnemyDamageContext& protection;BossStageContext& context;
    const std::uint32_t& character;
    Random& random;RandomPrecision precision;GameMath& math;ExBossEarlyTimelineServices& services;
    PlayerShotFireInput& input;const std::array<std::uint32_t,5>& bindings;const PlayerShotFireContext& fire;
    std::uint32_t boss;PreciseMath m;
    Enemy& enemy(){return boss==0xffffffffu?context.enemy_prefix:enemies.enemies.at(boss);}
    ProjectileLinks links{pool};
    Projectile& bullet(std::uint32_t slot){return links[slot];}
    Number q(std::uint64_t value){return m.load(value);}
    void put(std::uint64_t& field,Number value){field=m.store(value);}
    std::uint32_t& integer(unsigned i){return stage.integers[i];}
    std::uint64_t& real(unsigned i){return stage.reals[i];}
    std::int64_t frame(){return signedWord(stage.frame);}
    void reset(){stage.frame=0;}
    void costume(std::uint32_t kind){enemy().animation = kind;enemy().animationTicks = 0;enemy().animationFrame = 0;}
    void target(double y=80.0,double rate=40.0){enemy().behavior = 17;enemy().parameters.values[0] = crt_sse2::bits(192.0);enemy().parameters.values[1] = crt_sse2::bits(y);enemy().parameters.values[2] = crt_sse2::bits(rate);enemy().parameters.values[3] = crt_sse2::bits(rate);}
    void effect(std::uint32_t kind,std::array<std::uint32_t,3> color){const auto y=enemy().position.y,x=enemy().position.x;const auto packed=services.color(color[0],color[1],color[2]);allocate_effect(effects,pool.sound_triggers,{kind,packed,x,y});}
    void effect_at(std::uint32_t kind,std::array<std::uint32_t,3> color,std::uint64_t x,std::uint64_t y){const auto packed=services.color(color[0],color[1],color[2]);allocate_effect(effects,pool.sound_triggers,{kind,packed,x,y});}
    void consume(const std::array<unsigned,5>& counts){for(unsigned key=0;key<5;++key)if(signedWord(ex_boss_early_timeline_input(bindings[key],fire,input))>0)for(unsigned i=0;i<counts[key];++i)random.real_number(0x3ff0000000000000ull,precision);}
    void move_target(double y_base=70.0){enemy().parameters.values[0] = player.position.x;const auto y=random.real_number(crt_sse2::bits(500.0),precision);put(enemy().parameters.values[1],m.add(m.mul(y,m.constant(0.1)),m.constant(y_base)));if(compare(m.constant(130.0),q(enemy().parameters.values[0]))>0)enemy().parameters.values[0] = crt_sse2::bits(130.0);else if(compare(m.constant(254.0),q(enemy().parameters.values[0]))<0)enemy().parameters.values[0] = crt_sse2::bits(254.0);const auto x=random.real_number(crt_sse2::bits(60.0),precision);put(enemy().parameters.values[0],m.add(m.add(x,m.constant(-30.0)),q(enemy().parameters.values[0])));}
    std::uint32_t orbit_child(std::uint32_t parent,unsigned i,std::array<std::uint32_t,3> color,unsigned variant,bool second,unsigned delayed=1){
        const auto slot=static_cast<std::uint32_t>(allocate_projectile(pool,{1,2,color,0,255,delayed,41}));if(slot==0xffffffffu)return slot;
        auto& b=bullet(slot);b.counters[0] = parent;b.counters[1] = i;b.values[0] = m.store(m.mul(m.integer(b.counters[1]),m.constant(angle::quarterPi)));
        const auto radius=variant==5?crt_sse2::bits((integer(0)==1)!=second?50.0:90.0):crt_sse2::bits(50.0);b.values[1] = radius;
        b.angle = m.store(m.add(m.load(bullet(b.counters[0]).angle),m.load(b.values[0])));
        const auto& xparent=bullet(b.counters[0]);const auto cosine=math.cosine(b.angle);b.position.x = m.store(m.add(m.mul(cosine,m.load(b.values[1])),m.load(xparent.position.x)));
        const auto& yparent=bullet(b.counters[0]);const auto sine=math.sine(b.angle);b.position.y = m.store(m.add(m.mul(sine,m.load(b.values[1])),m.load(yparent.position.y)));
        b.behavior = 118;b.clearProtected = 1;return slot;
    }
    void link(std::uint32_t first,std::uint32_t second,unsigned numerator,double divisor,std::array<std::uint32_t,3> color,unsigned delayed=1){
        const auto slot=allocate_projectile(pool,{0,3,color,0,255,delayed,41});if(slot==-1)return;auto& b=bullet(static_cast<std::uint32_t>(slot));
        b.counters[0] = first;b.counters[1] = second;b.values[0] = m.store(m.div(m.integer(numerator),m.constant(divisor)));b.position.x = crt_sse2::bits(-500.0);b.position.y = crt_sse2::bits(-500.0);b.behavior = 119;
    }
    void phase0(){if(stage.frame==1)services.dialog(13);consume({{1,2,3,4,5}});}
    void normals(unsigned variant);
    void phase2();void phase2_reimu();void phase2_marisa();void phase2_sanae();
    template<class Angle,class Rotation,class RadiusX,class RadiusY,class Center>
    Number ellipse(bool vertical,Angle angle,Rotation rotation,RadiusX radius_x,RadiusY radius_y,Center center){
        auto value=math.cosine(angle());const auto a=m.store(m.mul(value,radius_x()));
        value=vertical?math.sine(rotation()):math.cosine(rotation());const auto first=m.store(m.mul(value,m.load(a)));
        value=math.sine(angle());const auto b=m.store(m.mul(value,radius_y()));
        value=vertical?math.cosine(rotation()):math.sine(rotation());value=m.mul(value,m.load(b));
        return m.add(vertical?m.add(value,m.load(first)):m.sub(m.load(first),value),center());
    }
    void phase4();void phase4_reimu();void phase4_marisa();void phase4_sanae();
    void phase6();void phase6_reimu();void phase6_marisa();void phase6_sanae();void phase7();void phase8();
};
}}
