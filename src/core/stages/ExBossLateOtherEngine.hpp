#pragma once
#include "simulation/math/Integer.hpp"
#include "simulation/math/PreciseMath.hpp"
#include "simulation/player/PlayerState.hpp"
#include "core/shared/ThrowGuard.hpp"
#include "core/stages/ExBossLateOtherInterpolation.hpp"
#include "core/stages/ExBossLateOtherEmission.hpp"
#include "core/entities/BossPhaseContext.hpp"
#include "core/entities/BossStageContext.hpp"
#include "core/entities/EnemyPool.hpp"
namespace kaikeidou { namespace ex_boss_late_other_detail {
using Number=binary_float::Number;
struct Engine{
    ProjectilePools& pool;std::uint32_t index;const PlayerState& player;const StageState& p;const EnemyPool& enemies;
    const BossPhaseContext& phase;const BossStageContext& context;Random& random;RandomPrecision precision;GameMath& math;PreciseMath m;
    ProjectileLinks links{pool};
    Projectile& at(std::uint32_t slot){return links[slot];}
    Projectile& b(){return pool.bullets[index];}
    std::int64_t age(){return signedWord(b().age);}
    std::uint64_t real(unsigned i)const{return p.reals[i];}
    std::uint32_t bossHp() const {
        const auto index = phase.boss_index;
        if (index == 0xffffffffu) return context.enemy_prefix.hp;
        return index == enemies.enemies.size() ? player.lives : enemies.enemies[index].hp;
    }
    void transport();
    void directed_outside(double low,double xhigh,double yhigh){if(compare(m.integer(0),m.load(b().velocity.y))<=0){if(compare(m.constant(yhigh),m.load(b().position.y))<0)b().state = 0;}else if(compare(m.constant(low),m.load(b().position.y))>0)b().state = 0;if(compare(m.integer(0),m.load(b().velocity.x))<=0){if(compare(m.constant(xhigh),m.load(b().position.x))<0)b().state = 0;}else if(compare(m.constant(low),m.load(b().position.x))>0)b().state = 0;}

    void outside(double low,double xhigh,double yhigh){if(compare(m.constant(low),m.load(b().position.x))>0||compare(m.constant(xhigh),m.load(b().position.x))<0||compare(m.constant(low),m.load(b().position.y))>0||compare(m.constant(yhigh),m.load(b().position.y))<0)b().state = 0;}
    void normal123();void normal124();void normal125();void normal126();void normal127();void normal167();void normal168();void normal169();
    void normal177();void normal178();void normal179();void normal180();void normal181();void normal182();void normal183();void normal184();void normal185();void normal186();void normal187();void normal188();void normal192();void normal193();
};
}}
