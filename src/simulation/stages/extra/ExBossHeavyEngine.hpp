#pragma once
#include "simulation/math/FloatBits.hpp"
#include "simulation/BattleActions.hpp"
#include "simulation/Color.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/math/PreciseMath.hpp"
#include "simulation/player/PlayerState.hpp"
#include "simulation/projectile/ProjectilePattern.hpp"
#include "simulation/effects/EffectPool.hpp"
#include "simulation/math/Trigonometry.hpp"
namespace kaikeidou { namespace ex_boss_heavy_detail {
using Number=binary_float::Number;
inline void recolor(ProjectilePools& pool,std::uint32_t slot,std::uint32_t red,std::uint32_t green,std::uint32_t blue){ProjectileLinks links(pool);auto& b=links[slot];b.color[0] = red;b.color[1] = green;b.color[2] = blue;}
struct Engine{
    ProjectilePools& pool;std::uint32_t index;const PlayerState& player;const StageState& p;EffectPool& effects;
    Random& random;RandomPrecision precision;BattleActions& actions;PreciseMath m;
    ProjectileLinks links{pool};
    Projectile& at(std::uint32_t slot){return links[slot];}
    Projectile& b(){return pool.bullets[index];}


    std::int64_t age(){return signedWord(b().age);}
    void effect(){const auto y=b().position.y,x=b().position.x;const auto color=packedColor(b().color[0],b().color[1],b().color[2]);allocate_effect(effects,pool.sounds,{10,color,x,y});}
    void initialize(std::uint32_t slot,std::uint32_t kind,std::uint32_t delayed_age=0){auto& c=at(slot);c.state = 1;c.age = delayed_age;c.transitionTicks = 0;c.grazeCooldown = 0;c.kind = kind;c.blend = kind==9?2u:0u;c.opacity = 255;c.clearProtected = 1;if(kind!=9)c.contactDisabled = kind==0?0u:1u;c.scale = fp::bits(1.0);c.slot = slot;recolor(pool,slot,b().color[0],b().color[1],b().color[2]);pool.sounds.raise(41);}
    void vertical_line(){const auto color=packedColor(b().color[0],b().color[1],b().color[2]);const auto y2=b().beamLength()+16u,x2=b().beamOrigin()+32u,x1=b().beamOrigin()+32u;actions.output.drawLine(x1,16,x2,y2,color,1);if(signedWord(b().beamLength())<448)b().beamLength() = b().beamLength()+12u;}
    void horizontal_line(){const bool positive=signedWord(b().counters[3])>0;const auto color=packedColor(b().color[0],b().color[1],b().color[2]);const auto y2=b().beamOrigin()+16u,x2=positive?b().beamLength()+32u:416u-b().beamLength(),y1=b().beamOrigin()+16u;actions.output.drawLine(positive?32u:416u,y1,x2,y2,color,1);if(signedWord(b().beamLength())<384)b().beamLength() = b().beamLength()+12u;}
    void normal170();void normal171();void mode1();void mode2();void mode3();void mode4();void mode5();
    void normal172();void normal173();void normal174();void normal175();void normal176();
};
}}
