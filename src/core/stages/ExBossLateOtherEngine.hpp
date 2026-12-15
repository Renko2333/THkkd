#pragma once
#include "simulation/player/PlayerState.hpp"
#include "core/shared/ThrowGuard.hpp"
#include "core/stages/ExBossLateOtherArithmetic.hpp"
#include "core/stages/ExBossLateOtherInterpolation.hpp"
#include "core/stages/ExBossLateOtherEmission.hpp"
#include "core/entities/BossPhaseContext.hpp"
#include "core/entities/BossStageContext.hpp"
#include "core/stages/StagePatternContext.hpp"
#include "core/stages/Stage3BossTimelineContext.hpp"
#include "core/entities/EnemyPool.hpp"
namespace kaikeidou { namespace ex_boss_late_other_detail {
struct Engine{
    ProjectilePools& pool;std::uint32_t index;const PlayerState& player;const PatternParameters& p;const EnemyPool& enemies;
    const BossPhaseContext& phase;const BossStageContext& context;const StagePatternContext& extra;const Stage3BossTimelineContext& extended;Random& random;RandomPrecision precision;GameMath& math;Arithmetic m;
    ProjectileLinks links{pool};
    Projectile& at(std::uint32_t slot){return links[slot];}
    Projectile& b(){return pool.bullets[index];}
    std::int64_t age(){return signed_word(b().age);}
    std::uint64_t real(unsigned i)const{if(i<2)return p.reals[i];if(i<4)return context.extra_reals[i-2];if(i==4)return extra.real_4;if(i<10)return extended.reals_5_to_9[i-5];return extra.reals_10_to_19.at(i-10);}
    std::uint32_t bossHp() const {
        const auto index = phase.boss_index;
        if (index == 0xffffffffu) return context.enemy_prefix.hp;
        return index == enemies.enemies.size() ? player.lives : enemies.enemies[index].hp;
    }
    void transport();
    void directed_outside(std::uint32_t low,std::uint32_t xhigh,std::uint32_t yhigh){if(compare(m.i(0),m.q(b().velocity.y))<=0){if(compare(m.c(yhigh),m.q(b().position.y))<0)b().state = 0;}else if(compare(m.c(low),m.q(b().position.y))>0)b().state = 0;if(compare(m.i(0),m.q(b().velocity.x))<=0){if(compare(m.c(xhigh),m.q(b().position.x))<0)b().state = 0;}else if(compare(m.c(low),m.q(b().position.x))>0)b().state = 0;}

    void outside(std::uint32_t low,std::uint32_t xhigh,std::uint32_t yhigh){if(compare(m.c(low),m.q(b().position.x))>0||compare(m.c(xhigh),m.q(b().position.x))<0||compare(m.c(low),m.q(b().position.y))>0||compare(m.c(yhigh),m.q(b().position.y))<0)b().state = 0;}
    void normal123();void normal124();void normal125();void normal126();void normal127();void normal167();void normal168();void normal169();
    void normal177();void normal178();void normal179();void normal180();void normal181();void normal182();void normal183();void normal184();void normal185();void normal186();void normal187();void normal188();void normal192();void normal193();
};
}}
