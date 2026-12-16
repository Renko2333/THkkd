#pragma once
#include "simulation/projectile/BubbleContact.hpp"
#include "simulation/BattleActions.hpp"
#include "simulation/BattleWorld.hpp"
#include "simulation/Rules.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/math/PreciseMath.hpp"
#include "simulation/projectile/ProjectileEmitter.hpp"
#include "simulation/stages/Selection.hpp"

namespace kaikeidou::stages {
class StageScript {
public:
    explicit StageScript(BattleActions& actions)
        : actions(actions), world(actions.world), stage(world.stage), projectiles(world.projectiles) {}

protected:
    using Number = binary_float::Number;
    using Color = std::array<std::uint32_t, 3>;
    static constexpr PreciseMath math{battleBits};
    BattleActions& actions;
    BattleWorld& world;
    StageState& stage;
    ProjectilePools& projectiles;

    auto signedFrame() const { return signedWord(stage.frame); }
    std::uint32_t pick(std::array<std::uint32_t, 6> values) const { return selectRank(stage.difficulty, values); }
    std::uint64_t rankedBits(std::array<std::uint64_t, 6> values) const {
        return selectRank(stage.difficulty, values);
    }
    std::uint32_t byPilot(std::array<std::uint32_t, 3> values) const {
        return selectPilot(stage.loadout.character, values);
    }
    Number randomReal(double limit) { return world.random.real_number(fp::bits(limit), battlePrecision); }
    std::uint32_t randomInteger(std::uint32_t limit) {
        return world.random.integer_bits(limit, battlePrecision, true);
    }
    template <std::size_t N> void consumeInputRandom(const unsigned (&counts)[N]) {
        for (std::size_t key = 0; key < N; ++key)
            if (world.input.down(patternKeys[key]))
                for (unsigned n = 0; n < counts[key]; ++n)
                    randomReal(1.0);
    }
    bool enteredBubble(const Bubble& gate) {
        const auto threshold = math.add(math.load(gate.targetRadius), math.constant(1.0));
        return binary_float::greater(threshold, math.load(gate.radius)) &&
               markBubbleContacts(projectiles, world.player, battleBits);
    }
    template <class Phase> void waitForBubble(Phase attack) {
        auto& gate = projectiles.bubbles.front();
        if (!enteredBubble(gate)) return;
        stage.enter(attack);
        gate.activate();
    }

    void emit(const ProjectileEmission& pattern) {
        emit_projectiles(projectiles, pattern, world.player, stage, world.random, battlePrecision);
    }
};
}
