#pragma once
#include "simulation/stages/StageScript.hpp"
#include "simulation/Color.hpp"

namespace kaikeidou::stages {
class BossScript : public StageScript {
public:
    using StageScript::StageScript;

protected:
    std::uint32_t boss = world.boss.attack.enemyIndex;

    Enemy& enemy() { return world.enemies.slot(boss); }
    void castPose() {
        auto& actor = enemy();
        actor.animation = 3;
        actor.animationTicks = 0;
        actor.animationFrame = 0;
    }
    auto effectAt(std::uint32_t kind, Color color, std::uint64_t x, std::uint64_t y) {
        return allocate_effect(world.effects, projectiles.sounds,
                               {kind, packedColor(color[0], color[1], color[2]), x, y});
    }
    auto effect(std::uint32_t kind, Color color) {
        const auto position = enemy().position;
        return effectAt(kind, color, position.x, position.y);
    }
    auto flash(Color color) { return effect(12, color); }
    void moveToCenter(double y) {
        auto& actor = enemy();
        actor.behavior = EnemyBehavior::ApproachCenter;
        actor.parameters.values[0] = fp::bits(192.0);
        actor.parameters.values[1] = fp::bits(y);
    }
    void defeat(unsigned dialogue) {
        if (stage.frame == 32)
            actions.retireBoss(0);
        else if (stage.frame == 196)
            actions.startDialogue(dialogue);
    }
    void clearStage(bool startMovies = false) {
        if (stage.frame == 1)
            actions.awardStageClear();
        else if (stage.frame == 200) {
            stage.advanceStage();
            actions.output.changeStage();
            if (startMovies) actions.output.controlMovies(true);
        }
    }
};
}
