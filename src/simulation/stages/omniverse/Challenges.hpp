#pragma once
#include "simulation/stages/BossScript.hpp"
#include "simulation/math/ExtendedMath.hpp"

namespace kaikeidou::stages {
class Challenges final : public BossScript {
public:
    using BossScript::BossScript;
    void step();

private:
    static constexpr extended::ExtendedMath arithmetic{battleBits};
    ProjectileLinks links{projectiles};
    extended::Number randomExtended(double range) { return randomReal(range); }
    void begin(std::uint32_t kind, std::uint32_t track, double target_y) {
        if (stage.frame == 1) {
            if (world.player.continues == 0) actions.output.playMusic(track);
            boss = static_cast<std::uint32_t>(actions.spawnBoss(kind));
            enemy().behavior = EnemyBehavior::ApproachCenter;
            enemy().position.x = fp::bits(192.0);
            enemy().position.y = fp::bits(-30.0);
            enemy().parameters.values[0] = fp::bits(192.0);
            enemy().parameters.values[1] = fp::bits(target_y);
        } else if (stage.frame == 10)
            actions.beginBossEffect();
        else if (stage.frame == 60) {
            stage.enter(ChallengePhase::Attack, UINT32_MAX);
        }
    }
    std::int32_t allocate(std::uint32_t kind, std::int32_t group, Color color, std::uint32_t blend = 0,
                          std::uint32_t delayed = 0) {
        return allocate_projectile(projectiles, {kind, group, color, blend, 255, delayed, 41});
    }

    void tanukiSlumber();
    void motherAndDaughter();
    void flood();
    void creation();
    void samsara();
    void origin();
    void stars();
    void light();
    void updateStarOpacity();
    void lateGeometry();
    void moveGeometry();
    void intersectGeometry();
    void openingGeometry();
    void finish();
    void birthdayEve();
    void treeOfKnowledge();
    void lilith();
    void defyingFate();
    void whiteStar();
    void saltAndLight();
    void blackStar();
    void lifeAndDeath();
    void moreLight();
};
}
