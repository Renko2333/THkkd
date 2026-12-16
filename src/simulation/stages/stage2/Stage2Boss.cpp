#include "simulation/stages/stage2/Stage2Boss.hpp"
#include "simulation/stages/BossScript.hpp"
#include "simulation/math/Angles.hpp"
#include "simulation/stages/stage2/Stage2BossTarget.hpp"
#include "simulation/stages/stage2/Stage2BossOpeningMath.hpp"

namespace kaikeidou::stages {
namespace {
struct Boss final : BossScript {
    using BossScript::BossScript;
    void setLinkedTarget(std::uint64_t x, std::uint64_t y) {
        auto target = Stage2BossTarget::after(boss, world.enemies, world.player);
        target.setX(x);
        target.setY(y);
    }

    std::uint64_t integerBits(std::uint32_t value) {
        return binary_float::to_binary64(binary_float::integer(value));
    }

    void effect(std::uint32_t r, std::uint32_t g, std::uint32_t b) {
        const auto y = enemy().position.y, x = enemy().position.x;
        const auto color = packedColor(r, g, b);
        allocate_effect(world.effects, projectiles.sounds, {12, color, x, y});
    }

    void dialogue() {
        if (stage.frame == 1) {
            actions.startDialogue(2);
            world.background.integers[0] = 1;
            world.background.integers[1] = 255;
            actions.output.playMovie(MovieSlot::OceanA, true);
        }
    }

    void firstNonspell() {
        if (stage.frame == 1)
            actions.beginBossEffect();
        else if (stage.frame == 10)
            effect(0, 255, 255);
        else if (stage.frame == 50) {
            enemy().parameters.counters[0] = 1;
            actions.beginAttack(30, stage.bossHpMultiplier * 8500u);
            enemy().parameters.values[1] = fp::bits(-angle::halfPi);
            enemy().parameters.counters[1] = 0;
            enemy().parameters.counters[2] = 0;
            stage.integers[1] = pick({{100, 80, 48, 42, 0, 0}});
            stage.integers[2] = pick({{3, 4, 5, 5, 0, 0}});
            stage.reals[0] = fp::bits(3.0);
            stage.reals[1] = fp::bits(0.7);
            const auto selected = rankedBits({{fp::bits(3.4), fp::bits(3.0), fp::bits(2.6), fp::bits(2.2), 0, 0}});
            stage.reals[2] = openingTurnRate(selected, stage.integers[1], battleBits);
            stage.reals[3] = rankedBits({{fp::bits(3.6), fp::bits(4.1), fp::bits(4.6), fp::bits(5.1), 0, 0}});
        }
    }

    void ammonite() {
        if (stage.frame == 1) {
            enemy().behavior = EnemyBehavior::ApproachCenter;
            enemy().parameters.values[0] = fp::bits(192.0);
            enemy().parameters.values[1] = integerBits(signedWord(stage.difficulty) > 1 ? 100u : 160u);
        } else if (stage.frame == 60) {
            const auto hp = pick({{18000, 18000, 12000, 12000, 0, 0}}) * stage.bossHpMultiplier;
            actions.beginAttack(40, hp, spells::Ammonite(stage.difficulty));
            enemy().age = 0xffffffd8u;
            enemy().behavior = EnemyBehavior::Ammonite;
            enemy().parameters.counters[0] = 0;
            enemy().parameters.counters[1] = 0;
            enemy().parameters.values[0] = fp::bits(192.0);
            enemy().parameters.values[1] = integerBits(signedWord(stage.difficulty) > 1 ? 100u : 160u);
            stage.reals[0] = 0;
            stage.reals[1] = 0;
            stage.reals[2] = 0;
            if (signedWord(stage.difficulty) >= 2) stage.reals[3] = 0;
        } else if (stage.frame == 100) {
            if (signedWord(stage.difficulty) <= 1)
                effect(255, 96, 0);
            else
                effect(255, 0, 0);
        }
    }

    void secondNonspell() {
        if (stage.frame == 20) {
            enemy().behavior = EnemyBehavior::ApproachCenter;
            enemy().parameters.values[0] = fp::bits(142.0);
            enemy().parameters.values[1] = fp::bits(140.0);
        } else if (stage.frame == 120)
            effect(0, 255, 255);
        else if (stage.frame == 160) {
            actions.beginAttack(30, stage.bossHpMultiplier * 9000u);
            enemy().position.x = fp::bits(142.0);
            enemy().position.y = fp::bits(140.0);
            enemy().behavior = EnemyBehavior::WhirlpoolOrbit;
            enemy().parameters.values[0] = fp::bits(angle::pi);
            enemy().parameters.values[1] = fp::bits(-angle::halfPi);
            enemy().parameters.counters[1] = 0;
            enemy().parameters.counters[2] = 0;
            enemy().parameters.counters[3] = 0;
            enemy().parameters.counters[4] = pick({{294, 258, 186, 171, 0, 0}});
            enemy().parameters.counters[5] = 0;
            enemy().parameters.counters[6] = pick({{7, 9, 11, 12, 0, 0}});
            stage.integers[1] = pick({{98, 86, 62, 57, 0, 0}});
            stage.integers[2] = 1;
            stage.reals[0] = fp::bits(3.0);
            stage.reals[1] = fp::bits(0.7);
            stage.reals[2] =
                rankedBits({{fp::bits(0.165), fp::bits(0.172), fp::bits(0.179), fp::bits(0.186), 0, 0}});
            stage.reals[3] = rankedBits({{fp::bits(4.1), fp::bits(4.6), fp::bits(5.1), fp::bits(5.1), 0, 0}});
            stage.reals[4] = rankedBits({{0, fp::bits(0.008), fp::bits(0.013), fp::bits(0.015), 0, 0}});
        }
    }

    void bubbleRing() {
        if (stage.frame == 1) {
            enemy().behavior = EnemyBehavior::ApproachCenter;
            enemy().parameters.values[0] = integerBits(pick({{242, 242, 192, 192, 0, 0}}));
            enemy().parameters.values[1] = integerBits(pick({{140, 140, 35, 428, 0, 0}}));
        } else if (stage.frame == 60) {
            const auto hp = pick({{10000, 10000, 8500, 9000, 0, 0}}) * stage.bossHpMultiplier;
            const auto seconds = pick({{40, 40, 48, 48, 0, 0}});
            actions.beginAttack(seconds, hp, spells::BubbleRing(stage.difficulty));
            if (signedWord(stage.difficulty) <= 1) {
                enemy().behavior = EnemyBehavior::BubbleRing;
                enemy().parameters.counters[0] = 0;
                enemy().parameters.counters[1] = pick({{40, 90, 20, 20, 0, 0}});
                enemy().parameters.values[0] = fp::bits(-angle::halfPi);
                setLinkedTarget(fp::bits(242.0), fp::bits(140.0));
            } else if (stage.difficulty == 2) {
                enemy().behavior = EnemyBehavior::BubbleRingHard;
                enemy().parameters.counters[0] = 0;
                enemy().parameters.values[0] = 0;
                enemy().parameters.values[1] = 0;
            } else {
                enemy().behavior = EnemyBehavior::BubbleRingLunatic;
                enemy().parameters.counters[0] = 0;
                enemy().parameters.values[0] = 0;
            }
        }
    }

    void narutoWhirlpool() {
        if (stage.frame == 1) {
            enemy().behavior = EnemyBehavior::ApproachCenter;
            enemy().parameters.values[0] = fp::bits(192.0);
            enemy().parameters.values[1] = fp::bits(224.0);
        } else if (stage.frame == 200) {
            effect(0, 255, 255);

            actions.beginAttack(40, 24000, spells::NarutoWhirlpool(stage.difficulty));
            enemy().position.x = fp::bits(192.0);
            enemy().position.y = fp::bits(224.0);
            enemy().behavior = EnemyBehavior::NarutoWhirlpool;
            enemy().parameters.counters[0] = pick({{8, 8, 10, 15, 0, 0}});
            stage.reals[0] = fp::bits(-0.034);
            stage.reals[1] =
                rankedBits({{fp::bits(4e-05), fp::bits(7e-05), fp::bits(7e-05), fp::bits(9e-05), 0, 0}});
            stage.integers[0] = pick({{80, 65, 55, 50, 0, 0}});
        }
    }

    void step() {
        switch (stage.phase<Stage2Attack>()) {
        case Stage2Attack::Dialogue: dialogue(); break;
        case Stage2Attack::FirstNonspell: firstNonspell(); break;
        case Stage2Attack::Ammonite: ammonite(); break;
        case Stage2Attack::SecondNonspell: secondNonspell(); break;
        case Stage2Attack::BubbleRing: bubbleRing(); break;
        case Stage2Attack::NarutoWhirlpool: narutoWhirlpool(); break;
        case Stage2Attack::Defeat: defeat(3); break;
        case Stage2Attack::Clear: clearStage(); break;
        }
    }
};
}

void stepStage2Boss(BattleActions& actions) {
    Boss{actions}.step();
}
}
