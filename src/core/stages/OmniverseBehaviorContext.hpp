#pragma once
#include "simulation/player/PlayerState.hpp"
#include "core/entities/ProjectilePattern.hpp"
#include "core/entities/EnemyPool.hpp"
#include "core/shared/EffectUpdate.hpp"
#include "core/stages/StageResourceContext.hpp"
#include "core/stages/StageBossServices.hpp"
#include "simulation/math/Trigonometry.hpp"
namespace kaikeidou {
struct OmniverseBehaviorContext {
 EffectPool& effects;Effect& effect_prefix;EffectShake& shake;PlayerState& player;
 StageState& parameters;BossStageContext& boss;StageResourceContext& background;
};
struct OmniverseBehaviorServices:StageBossServices {virtual void kill_enemy(std::uint32_t index)=0;};
}
