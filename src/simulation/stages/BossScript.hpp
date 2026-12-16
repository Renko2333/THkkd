#pragma once
#include "simulation/BattleActions.hpp"
#include "simulation/BattleWorld.hpp"
#include "simulation/Color.hpp"
#include "simulation/Rules.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/math/PreciseMath.hpp"
#include "simulation/projectile/ProjectileEmitter.hpp"
#include "simulation/stages/Selection.hpp"

namespace kaikeidou::stages {
class BossScript {
public:
    explicit BossScript(BattleActions& actions)
        : actions(actions), world(actions.world), stage(world.stage), projectiles(world.projectiles),
          boss(world.boss.attack.enemyIndex) {}

protected:
    using Number = binary_float::Number;
    using Color = std::array<std::uint32_t, 3>;
    static constexpr PreciseMath math{battleBits};
    BattleActions& actions;
    BattleWorld& world;
    StageState& stage;
    ProjectilePools& projectiles;
    std::uint32_t boss;

    Enemy& enemy() { return world.enemies.slot(boss); }
    auto signedFrame() const { return signedWord(stage.frame); }
    std::uint32_t pick(std::array<std::uint32_t, 6> values) const { return selectRank(stage.difficulty, values); }
    std::uint64_t rankedBits(std::array<std::uint64_t, 6> values) const {
        return selectRank(stage.difficulty, values);
    }
    std::uint32_t byPilot(std::array<std::uint32_t, 3> values) const {
        return selectPilot(stage.character, values);
    }
    Number randomReal(double limit) { return world.random.real_number(fp::bits(limit), battlePrecision); }
    std::uint32_t randomInteger(std::uint32_t limit) {
        return world.random.integer_bits(limit, battlePrecision, true);
    }
    void emit(const ProjectileEmission& pattern) {
        emit_projectiles(projectiles, pattern, world.player, stage, world.random, battlePrecision);
    }
    void castPose() {
        auto& actor = enemy();
        actor.animation = 3;
        actor.animationTicks = 0;
        actor.animationFrame = 0;
    }
    auto flash(Color color) {
        const auto position = enemy().position;
        return allocate_effect(world.effects, projectiles.sounds,
                               {12, packedColor(color[0], color[1], color[2]), position.x, position.y});
    }
    void moveToCenter(double y) {
        auto& actor = enemy();
        actor.behavior = 14;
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
