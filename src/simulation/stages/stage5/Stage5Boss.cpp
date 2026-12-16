#include "simulation/stages/stage5/Stage5Boss.hpp"
#include "simulation/stages/BossScript.hpp"
#include "simulation/math/Angles.hpp"
#include "simulation/math/Trigonometry.hpp"
#include "simulation/math/FiniteSqrt.hpp"
#include "simulation/projectile/BubbleContact.hpp"

namespace kaikeidou::stages {
namespace {
using Color = std::array<std::uint32_t, 3>;

struct Nonspell {
    Color color;
    unsigned start, duration, hp;
    std::array<unsigned, 4> period, count;
};
constexpr Nonspell first{{255, 0, 0}, 120, 40, 13000, {48, 40, 32, 32}, {6, 7, 9, 11}};
constexpr Nonspell second{{0, 255, 0}, 140, 40, 8000, {32, 28, 24, 24}, {6, 8, 10, 12}};
constexpr Nonspell third{{0, 0, 255}, 140, 50, 6500, {70, 50, 40, 30}, {6, 8, 9, 10}};

struct Boss final : BossScript {
    using BossScript::BossScript;
    decltype(BackgroundState::reals)& bg = world.background.reals;
    const Stage5Attack route = stage.phase<Stage5Attack>();

    void trackBoss() {
        bg[5] = enemy().position.x;
        bg[6] = enemy().position.y;
    }

    void move(double x, double y, double divisor) {
        enemy().behavior = EnemyBehavior::ApproachWithDamping;
        enemy().parameters.values[0] = fp::bits(x);
        enemy().parameters.values[1] = fp::bits(y);
        enemy().parameters.values[2] = fp::bits(divisor);
    }

    Number aim() {
        const auto dx = math.store(math.sub(math.load(world.player.position.x), math.load(enemy().position.x))),
                   dy = math.store(math.sub(math.load(world.player.position.y), math.load(enemy().position.y)));
        return trig::atan2(dy, dx);
    }

    int spawn(std::uint32_t kind, std::int32_t group, Color color, std::uint32_t delayed) {
        return allocate_projectile(projectiles, {kind, group, color, 0, 255, delayed, 41});
    }

    void spawnArrow(Color color, std::uint64_t heading) {
        static constexpr std::array<std::array<double, 2>, 6> constants{
            {{{49.4, 0.8}}, {{49.4, -0.8}}, {{54.6, 0.45}}, {{54.6, -0.45}}, {{65.0, 0.2}}, {{65.0, -0.2}}}};
        const auto initialize = [&](Projectile& b) {
            auto angle = math.store(math.add(math.load(heading), math.load(b.values[1])));
            auto cosine = trig::cosine(angle);
            b.position.x =
                math.store(math.add(math.mul(cosine, math.load(b.values[0])), math.load(enemy().position.x)));
            angle = math.store(math.add(math.load(heading), math.load(b.values[1])));
            auto sine = trig::sine(angle);
            b.position.y =
                math.store(math.add(math.mul(sine, math.load(b.values[0])), math.load(enemy().position.y)));
            b.behavior = ProjectileBehavior::AimArrow;
            b.clearProtected = 1;
        };
        for (const auto& pair : constants) {
            auto index = spawn(11, 1, color, 0);
            if (index != -1) {
                auto& b = projectiles.bullets[index];
                b.values[0] = fp::bits(pair[0]);
                b.values[1] = fp::bits(pair[1]);
                initialize(b);
            }
        }
        for (std::int32_t i = -2; i <= 3; ++i) {
            auto index = spawn(11, 1, color, 0);
            if (index != -1) {
                auto& b = projectiles.bullets[index];
                b.values[0] = math.store(math.integer(static_cast<std::uint32_t>(i) * 26u));
                b.values[1] = 0;
                initialize(b);
            }
        }
    }

    void fireRing(Color color) {
        const auto count = enemy().parameters.counters[1];
        const auto angle = math.store(math.mul(randomReal(6283.0), math.constant(0.001)));
        for (std::uint32_t i = 0; signedWord(i) < signedWord(count); ++i) {
            auto index = spawn(0, 3, {{(color[0] + 1) / 2, (color[1] + 1) / 2, (color[2] + 1) / 2}}, 1);
            if (index != -1) {
                auto& b = projectiles.bullets[index];
                auto a = math.store(
                    math.add(math.mul(math.div(math.constant(angle::twoPi), math.integer(count)), math.integer(i)),
                             math.load(angle)));
                auto cosine = trig::cosine(a);
                b.position.x =
                    math.store(math.add(math.mul(cosine, math.constant(96.0)), math.load(enemy().position.x)));
                a = math.store(
                    math.add(math.mul(math.div(math.constant(angle::twoPi), math.integer(count)), math.integer(i)),
                             math.load(angle)));
                auto sine = trig::sine(a);
                b.position.y =
                    math.store(math.add(math.mul(sine, math.constant(96.0)), math.load(enemy().position.y)));
                b.behavior = ProjectileBehavior::AimRing;
            }
        }
        if (stage.difficulty != 0) {
            auto index = spawn(1, 2, color, 1);
            if (index != -1) {
                auto& b = projectiles.bullets[index];
                b.position.x = enemy().position.x;
                b.position.y = enemy().position.y;
                b.behavior = ProjectileBehavior::AimRing;
            }
        }
    }

    void entrance() {
        if (stage.frame == 1) {
            boss = static_cast<std::uint32_t>(actions.spawnBoss(5));
            enemy().behavior = EnemyBehavior::FollowVortex;
            enemy().position.x = bg[5];
            enemy().position.y = bg[6];
            enemy().parameters.counters[0] = 0;
            world.boss.actor.opacity = 0;
        } else if (stage.frame == 200)
            actions.startDialogue(10);
        if (signedWord(world.boss.actor.opacity) <= 254) ++world.boss.actor.opacity;
    }

    void nonspell(const Nonspell& pattern) {
        trackBoss();
        const bool opening = route == Stage5Attack::FirstNonspell;
        const bool swing = route == Stage5Attack::SecondNonspell;
        const auto color = pattern.color;
        const auto start = pattern.start;
        auto& interval = enemy().parameters.counters[0];
        auto& count = enemy().parameters.counters[1];
        auto& heading = stage.reals[0];
        auto& speed = stage.reals[1];
        auto& offset = stage.reals[2];
        if (stage.frame == 1) {
            if (opening) {
                move(192.0, 80.0, 210.0);
                actions.beginBossEffect();
            } else {
                enemy().behavior = EnemyBehavior::ApproachWithDamping;
                auto cosine = trig::cosine(fp::bits(swing ? -0.07079632679490011 : -angle::halfPi));
                enemy().parameters.values[0] =
                    math.store(math.add(math.mul(cosine, math.constant(160.0)), math.constant(192.0)));
                auto sine = trig::sine(fp::bits(swing ? -0.07079632679490011 : -angle::halfPi));
                enemy().parameters.values[1] = math.store(
                    math.add(math.mul(sine, math.constant(160.0)), math.constant(swing ? 180.0 : 224.0)));
                enemy().parameters.values[2] = fp::bits(60.0);
            }
        } else if (stage.frame == pattern.start - 39u) {
            actions.beginAttack(pattern.duration, stage.bossHpMultiplier * pattern.hp);
            flash(color);
            if (opening) world.boss.actor.opacity = 255;
            castPose();
        } else if (stage.frame == start) {
            if (swing) {
                enemy().behavior = EnemyBehavior::SwingAroundCenter;
                enemy().parameters.values[0] = 0;
            } else if (route == Stage5Attack::ThirdNonspell) {
                enemy().behavior = EnemyBehavior::StepAroundCenter;
                enemy().age = 1;
                enemy().parameters.values[0] = fp::bits(-angle::halfPi);
                enemy().parameters.values[1] = fp::bits(-angle::halfPi);
            }
            offset = fp::bits(swing ? angle::pi : -angle::pi);
            auto angle = aim();
            heading = math.store(math.add(angle, math.load(offset)));
            speed = fp::bits(swing ? 1.5 : 1.6);
            interval = pattern.period[stage.difficulty];
            count = pattern.count[stage.difficulty];
            spawnArrow(color, heading);
        }
        if (signedFrame() >= signedWord(start)) {
            auto angle = aim();
            heading = math.store(math.add(angle, math.load(offset)));
            easeInPlace(offset, 0, fp::bits(40.0), battleBits);
            if (signedRemainder(stage.frame, interval) == 0) fireRing(color);
            if (opening && signedRemainder(stage.frame, 300) == 0) {
                auto x = randomReal(280.0);
                enemy().parameters.values[0] = math.store(math.add(x, math.constant(52.0)));
                auto y = randomReal(60.0);
                enemy().parameters.values[1] = math.store(math.add(y, math.constant(60.0)));
                enemy().parameters.values[2] = fp::bits(210.0);
            }
        }
    }

    void prepareBubble() {
        trackBoss();
        world.random.real_number(0, battlePrecision);
    }

    void showBubble(Position position, std::uint64_t target, BubbleBehavior behavior, double red, double green,
                    double blue) {
        auto& bubble = projectiles.bubbles[0];
        bubble.active = 1;
        projectiles.sounds.raise(SoundCue::Bubble);
        bubble.position = position;
        bubble.radius = fp::bits(800.0);
        bubble.targetRadius = target;
        bubble.color = {fp::bits(red), fp::bits(green), fp::bits(blue)};
        bubble.behavior = behavior;
        bubble.touching = 0;
        bubble.phase = BubblePhase::Forming;
    }

    void tint(double red, double green, double blue) {
        bg[10] = fp::bits(red);
        bg[11] = fp::bits(green);
        bg[12] = fp::bits(blue);
    }

    void waitForEntry(unsigned count, unsigned hint, unsigned hintFrame = 400) {
        auto& circle = projectiles.bubbles[0];
        const auto margin =
            math.sub(math.add(math.load(circle.targetRadius), math.constant(1.0)), math.load(circle.radius));
        if (margin.negative || !margin.mantissa) return;
        if (!markBubbleContacts(projectiles, world.player, battleBits)) {
            if (stage.frame == hintFrame) actions.startDialogue(hint);
            return;
        }
        stage.advancePhase();
        switch (route) {
        case Stage5Attack::WaterDanceBubble: tint(1.0, 0.4, 0.2); break;
        case Stage5Attack::SeasonalDanceBubble:
            switch (stage.difficulty) {
            case 0: tint(0.2, 0.8, 0.2); break;
            case 1: tint(0.3, 0.3, 0.0); break;
            case 2: tint(1.0, 0.5, 0.5); break;
            default: tint(0.4, 0.4, 0.8); break;
            }
            break;
        case Stage5Attack::CiderBubbles:
            if (stage.difficulty == 0)
                tint(0.5, 0.7, 0.0);
            else if (stage.difficulty <= 2)
                tint(0.7, 0.5, 0.0);
            else
                tint(0.4, 0.4, 0.4);
            break;
        default: tint(0.0, 0.0, 1.0); break;
        }
        for (unsigned i = 0; i < count; ++i) {
            auto& bubble = projectiles.bubbles[i];
            bubble.phase = BubblePhase::Active;
            bubble.radius = circle.targetRadius;
        }
    }
    void waterDanceBubble() {
        prepareBubble();
        if (stage.frame == 1) {
            move(192.0, 90.0, 210.0);
            world.boss.clock.immunity = 2;
        } else if (stage.frame == 60) {
            auto radius = math.store(math.integer(pick({128, 128, 96, 96, 0, 0})));
            showBubble({fp::bits(192.0), fp::bits(284.0)}, radius, BubbleBehavior::Tracking, 0.5, 1.0, 1.0);
            castPose();
        }
        waitForEntry(1, 20);
    }
    void seasonalDanceBubble() {
        prepareBubble();
        if (stage.frame == 1) {
            enemy().behavior = EnemyBehavior::ApproachWithDamping;
            auto cosine = trig::cosine(fp::bits(-angle::halfPi));
            const auto x = math.store(math.add(math.mul(cosine, math.constant(56.0)), math.constant(192.0)));
            cosine = trig::cosine(fp::bits(-3.6651914291881007));
            const auto x2 = math.store(math.sub(math.load(x), math.mul(cosine, math.constant(-32.0))));
            enemy().parameters.values[0] =
                rankedBits({{fp::bits(192.0), fp::bits(192.0), x2, fp::bits(192.0), 0, 0}});
            auto sine = trig::sine(fp::bits(-angle::halfPi));
            const auto y = math.store(math.add(math.mul(sine, math.constant(56.0)), math.constant(112.0)));
            sine = trig::sine(fp::bits(-3.6651914291881007));
            const auto y2 = math.store(math.sub(math.load(y), math.mul(sine, math.constant(-32.0))));
            enemy().parameters.values[1] =
                rankedBits({{fp::bits(100.0), fp::bits(44.0), y2, fp::bits(100.0), 0, 0}});
            enemy().parameters.values[2] = fp::bits(210.0);
            world.boss.clock.immunity = 2;
        }

        else if (stage.frame == 60) {
            switch (stage.difficulty) {
            case 0:
                showBubble({fp::bits(192.0), fp::bits(284.0)}, fp::bits(128.0), BubbleBehavior::Tracking, 0.6, 1.0,
                           0.6);
                break;
            case 1:
                showBubble({fp::bits(192.0), fp::bits(224.0)}, fp::bits(176.0), BubbleBehavior::Fixed, 1.0, 1.0,
                           0.3);
                break;
            case 2: {
                const auto& target = enemy().parameters.values;
                const auto y = math.store(math.add(math.load(target[1]), math.constant(208.0)));
                showBubble({target[0], y}, fp::bits(64.0), BubbleBehavior::Boss, 1.0, 0.6, 0.6);
                break;
            }
            default:
                showBubble({fp::bits(192.0), fp::bits(284.0)}, fp::bits(48.0), BubbleBehavior::Tracking, 0.6, 0.6,
                           1.0);
                break;
            }
            castPose();
        }
        waitForEntry(1, 21);
    }
    void ciderBubbles() {
        prepareBubble();
        if (stage.frame == 1) {
            move(192.0, 408.0, 210.0);
            world.boss.clock.immunity = 2;
        } else if (stage.frame == 60) {
            for (std::uint32_t row = 0; row <= 3; ++row) {
                const auto limit = 2u + (row % 2 != 0);
                for (std::uint32_t col = 0; col <= limit; ++col) {
                    auto& item = projectiles.bubbles[row * 4 + col];
                    item.active = 1;
                    item.position.x = math.store(math.integer(col * 96u + (row % 2 ? 48u : 96u)));
                    item.position.y = math.store(math.integer(row * 82u + 64u));
                    item.radius = fp::bits(800.0);
                    item.targetRadius = math.store(math.integer(signedWord(stage.difficulty) <= 1 ? 60u : 52u));
                    item.behavior = BubbleBehavior::Cider;
                    item.touching = 0;
                    item.phase = BubblePhase::Forming;
                    item.values[0] = math.store(math.integer(row * 82u + 64u));
                    item.color[0] =
                        row % 2 ? rankedBits({{fp::bits(0.7), fp::bits(1.0), fp::bits(1.0), fp::bits(0.8), 0, 0}})
                                : fp::bits(1.0);
                    item.color[1] =
                        row % 2 ? rankedBits({{fp::bits(1.0), fp::bits(0.7), fp::bits(0.7), fp::bits(0.6), 0, 0}})
                                : fp::bits(1.0);
                    item.color[2] =
                        row % 2 ? rankedBits({{fp::bits(0.5), fp::bits(0.5), fp::bits(0.5), fp::bits(1.0), 0, 0}})
                                : fp::bits(0.5);
                }
            }
            projectiles.sounds.raise(SoundCue::Bubble);
            castPose();
        }
        waitForEntry(16, 22);
    }
    void kaguraBubbles() {
        prepareBubble();
        if (stage.frame == 0)
            world.boss.clock.immunity = 2;
        else if (stage.frame == 60)
            move(192.0, 224.0, 280.0);
        else if (stage.frame == 180) {
            for (std::uint32_t i = 0; i <= 7; ++i) {
                auto& item = projectiles.bubbles[i];
                item.active = 1;
                item.values[0] = math.store(math.add(math.mul(math.integer(i), math.constant(angle::quarterPi)),
                                                     math.constant(-angle::halfPi)));
                auto cosine = trig::cosine(item.values[0]);
                item.position.x =
                    math.store(math.add(math.mul(cosine, math.constant(150.0)), math.constant(192.0)));
                auto sine = trig::sine(item.values[0]);
                item.position.y = math.store(math.add(math.mul(sine, math.constant(150.0)), math.constant(224.0)));
                item.radius = fp::bits(800.0);
                item.targetRadius = fp::bits(48.0);
                item.behavior = BubbleBehavior::Fixed;
                item.touching = 0;
                item.phase = BubblePhase::Forming;
                item.color[0] = fp::bits(1.0);
                item.color[1] = fp::bits(1.0);
                item.color[2] = fp::bits(1.0);
            }
            projectiles.sounds.raise(SoundCue::Bubble);
            castPose();
        }
        if (signedFrame() >= 180) waitForEntry(8, 23, 500);
    }
    void waterDance() {
        if (stage.frame == 1) {
            const auto hp = pick({{11000, 11000, 9000, 7500, 0, 0}}) * stage.bossHpMultiplier;
            actions.beginAttack(50, hp, spells::WaterDance(stage.difficulty));
        } else if (stage.frame == 61) {
            flash({{0, 255, 255}});
            castPose();
        } else if (stage.frame == 101)
            move(30.0, 30.0, 10.0);
        else if (stage.frame == 151) {
            enemy().behavior = EnemyBehavior::WaterDance;
            enemy().age = 0;
            enemy().parameters.counters[0] = 0;
            enemy().parameters.values[2] = fp::bits(40.0);
            enemy().parameters.values[3] = fp::bits(40.0);
            stage.reals[0] = rankedBits({{fp::bits(2.7), fp::bits(2.7), fp::bits(2.0), fp::bits(1.6), 0, 0}});
            stage.reals[1] = fp::bits(0.96);
            stage.reals[2] = math.store(math.mul(randomReal(6283.0), math.constant(0.001)));
            stage.reals[3] = math.store(math.mul(randomReal(6283.0), math.constant(0.001)));
        }
    }

    void seasonalDance() {
        if (stage.frame == 1) {
            const auto hp = pick({{10000, 7000, 24000, 12000, 0, 0}}) * stage.bossHpMultiplier;
            const auto seconds = pick({{50, 50, 50, 53, 0, 0}});
            actions.beginAttack(seconds, hp, spells::SeasonalDance(stage.difficulty));
        }
        if (stage.difficulty == 0) {
            if (stage.frame == 61) {
                flash({{0, 255, 0}});
                castPose();
            } else if (stage.frame == 101) {
                enemy().behavior = EnemyBehavior::SeasonalDanceEasy;
                enemy().parameters.values[0] = 0;
                enemy().parameters.values[2] = 0;
                enemy().parameters.values[1] = 0;
            }
        } else if (stage.difficulty == 1) {
            if (stage.frame == 61) {
                flash({{255, 255, 0}});
                castPose();
            } else if (stage.frame == 101) {
                enemy().behavior = EnemyBehavior::SeasonalDanceNormal;
                enemy().parameters.values[0] = fp::bits(-angle::halfPi);
                auto sine = trig::sine(enemy().parameters.values[0]);
                auto product = math.mul(sine, math.constant(angle::pi));
                const auto angle = math.store(math.add(product, product));
                sine = trig::sine(angle);
                enemy().position.x =
                    math.store(math.add(math.mul(sine, math.constant(180.0)), math.constant(192.0)));
                auto cosine = trig::cosine(angle);
                enemy().position.y =
                    math.store(math.sub(math.constant(224.0), math.mul(cosine, math.constant(180.0))));
            }
        } else if (stage.difficulty == 2) {
            if (stage.frame == 61) {
                flash({{255, 128, 128}});
                castPose();
            } else if (stage.frame == 101) {
                enemy().behavior = EnemyBehavior::SeasonalDanceHard;
                enemy().parameters.values[0] = fp::bits(-angle::halfPi);
                enemy().parameters.values[1] = fp::bits(-angle::halfPi);
                enemy().parameters.values[2] = 0;
                stage.reals[0] = fp::bits(32.0);
                stage.reals[1] = fp::bits(24.0);
                stage.reals[2] = fp::bits(-32.0);
                stage.reals[3] = fp::bits(-angle::halfPi);
                const auto index = allocate_projectile(projectiles, {2, 0, {{255, 255, 0}}, 2, 255, 1, 41});
                if (index != -1) {
                    auto& b = projectiles.bullets[index];
                    b.behavior = ProjectileBehavior::Stationary;
                    b.position.x = fp::bits(192.0);
                    b.position.y = fp::bits(112.0);
                    b.clearProtected = 1;
                }
            }
        } else {
            if (stage.frame == 61) {
                flash({{0, 0, 255}});
                castPose();
            } else if (stage.frame == 101) {
                enemy().behavior = EnemyBehavior::SeasonalDanceLunatic;
                enemy().parameters.counters[0] = 0;
                enemy().parameters.values[0] = 0;
                enemy().parameters.values[1] = 0;
            }
        }
    }

    void cider() {
        if (stage.frame == 1) {
            actions.beginAttack(49, stage.bossHpMultiplier * 8000u, spells::Cider(stage.difficulty));
        } else if (stage.frame == 61) {
            flash({{255, 255, 255}});
            castPose();
        } else if (stage.frame == 101) {
            enemy().behavior = EnemyBehavior::Cider;
            enemy().parameters.counters[0] = 0;
            enemy().parameters.counters[1] = 0;
        }
    }

    static bool greater(Number a, Number b) {
        const auto d = math.sub(a, b);
        return !d.negative && d.mantissa != 0;
    }

    static bool less(Number a, Number b) { return greater(b, a); }

    void updateCenterRadius() {
        auto& central = projectiles.bubbles[10];
        const auto dx = math.store(math.sub(math.constant(192.0), math.load(world.player.position.x))),
                   dy = math.store(math.sub(math.constant(224.0), math.load(world.player.position.y)));
        const auto sum =
            math.store(math.add(math.mul(math.load(dx), math.load(dx)), math.mul(math.load(dy), math.load(dy))));
        const auto root = finite_square_root(sum, battleBits);
        central.targetRadius = math.store(math.mul(math.div(root, math.constant(150.0)), math.constant(64.0)));
    }

    void rain() {
        if (signedFrame() >= 181 && signedRemainder(stage.frame, 12) == 0) {
            const auto index = allocate_projectile(projectiles, {21, 0, {{255, 255, 255}}, 1, 128, 0, 40});
            if (index != -1) {
                auto& b = projectiles.bullets[index];
                const auto x = randomReal(4440.0);
                b.position.x = math.store(math.add(math.div(x, math.constant(10.0)), math.constant(-30.0)));
                b.position.y = fp::bits(456.0);
                const auto angle = math.store(math.mul(randomReal(6283.0), math.constant(0.001)));
                const auto cosine = trig::cosine(angle);
                b.velocity.x = math.store(math.add(cosine, cosine));
                const auto speed = randomReal(300.0);
                b.velocity.y = math.store(math.sub(math.constant(-0.4), math.div(speed, math.constant(200.0))));
                b.behavior = ProjectileBehavior::RisingRain;
                b.contactDisabled = 1;
            }
        }
    }

    void setTurnLimit(bool next) {
        const auto value = rankedBits(
            next
                ? std::array<std::uint64_t, 6>{{fp::bits(2.0), fp::bits(4.0), fp::bits(8.0), fp::bits(8.0), 0, 0}}
                : std::array<std::uint64_t, 6>{{fp::bits(1.0), fp::bits(2.0), fp::bits(4.0), fp::bits(4.0), 0, 0}});
        stage.reals[2] = math.store(math.mul(math.load(value), math.constant(angle::pi)));
    }

    void decelerate() {
        auto& rotationSpeed = stage.reals[1];
        auto& braking = stage.reals[10];
        rotationSpeed = math.store(math.mul(math.load(rotationSpeed), math.load(braking)));
        braking = math.store(math.sub(math.load(braking), math.constant(0.0008)));
    }

    void centralBubble(bool playSound, bool easy) {
        auto& central = projectiles.bubbles[10];
        central.active = 1;
        if (playSound) projectiles.sounds.raise(SoundCue::Bubble);
        central.position = enemy().position;
        central.radius = 0;
        central.targetRadius = fp::bits(64.0);
        central.behavior = BubbleBehavior::Fixed;
        if (easy) {
            central.phase = BubblePhase::Forming;
            central.touching = 0;
        } else {
            central.touching = 0;
            central.phase = BubblePhase::Forming;
        }
        central.color = {fp::bits(1.0), fp::bits(1.0), fp::bits(1.0)};
    }
    void pulseBubbles() {
        auto& rotation = stage.reals[0];
        auto& rotationSpeed = stage.reals[1];
        auto& radiusPhase = stage.reals[2];
        auto& radiusSpeed = stage.reals[3];

        if (stage.frame == 61) {
            enemy().position.x = fp::bits(192.0);
            enemy().position.y = fp::bits(224.0);
            centralBubble(true, true);
            stage.integers[0] = 0;
            rotation = 0;
            rotationSpeed = 0;
            radiusPhase = 0;
            radiusSpeed = 0;
            enemy().animation = 4;
            enemy().animationTicks = 0;
            enemy().animationFrame = 0;
        } else if (signedFrame() >= 181) {
            rain();
            const auto state = stage.integers[0];
            if (state <= 2) {
                rotation = math.store(math.add(math.load(rotation), math.load(rotationSpeed)));
                if (state == 0) {
                    if (greater(math.constant(0.019), math.load(rotationSpeed)))
                        rotationSpeed = math.store(math.add(math.load(rotationSpeed), math.constant(0.0001)));
                } else if (state == 1) {
                    if (less(math.constant(-0.021), math.load(rotationSpeed)))
                        rotationSpeed = math.store(math.sub(math.load(rotationSpeed), math.constant(0.0003)));
                } else if (greater(math.constant(0.023), math.load(rotationSpeed)))
                    rotationSpeed = math.store(math.add(math.load(rotationSpeed), math.constant(0.0004)));
                radiusPhase = math.store(math.add(math.load(radiusPhase), math.load(radiusSpeed)));
                if (greater(math.constant(state == 0 ? 0.004 : state == 1 ? 0.005 : 0.006), math.load(radiusSpeed)))
                    radiusSpeed = math.store(math.add(math.load(radiusSpeed), math.constant(state == 0   ? 4e-05
                                                                                            : state == 1 ? 5e-05
                                                                                                         : 6e-05)));
                const auto cosine = trig::cosine(radiusPhase);
                const auto radius = math.store(math.mul(cosine, math.constant(150.0)));
                for (unsigned i = 0; i < 8; ++i) {
                    auto& item = projectiles.bubbles[i];
                    auto a = math.store(math.add(math.load(item.values[0]), math.load(rotation)));
                    auto co = trig::cosine(a);
                    item.position.x = math.store(math.add(math.mul(co, math.load(radius)), math.constant(192.0)));
                    a = math.store(math.add(math.load(item.values[0]), math.load(rotation)));
                    auto si = trig::sine(a);
                    item.position.y = math.store(math.add(math.mul(si, math.load(radius)), math.constant(224.0)));
                    auto absolute = magnitudeBits(radius);
                    item.radius = math.store(
                        math.add(math.mul(math.sub(math.constant(150.0), math.load(absolute)), math.constant(0.07)),
                                 math.constant(48.0)));
                }
                updateCenterRadius();
                if (state < 2 && signedWord(enemy().hp) <= (state == 0 ? 14000 : 7000)) {
                    stage.integers[0] = state + 1;
                    radiusSpeed = 0;
                    bg[10] = state == 0 ? 0 : fp::bits(1.0);
                    bg[11] = state == 0 ? fp::bits(1.0) : 0;
                    bg[12] = 0;
                    projectiles.sounds.raise(SoundCue::Bubble);
                }
            }
        }
    }
    void orbitBubbles() {
        auto& central = projectiles.bubbles[10];
        auto& rotation = stage.reals[0];
        auto& rotationSpeed = stage.reals[1];
        auto& speedLimit = stage.reals[3];
        auto& braking = stage.reals[10];

        rain();
        if (stage.frame == 61) {
            enemy().position.x = fp::bits(192.0);
            enemy().position.y = fp::bits(224.0);
            enemy().parameters.values[0] = 0;
            enemy().parameters.values[1] = fp::bits(30.0);
            centralBubble(true, false);
        } else if (signedFrame() >= 101 && signedFrame() <= 360) {
            const auto sine = trig::sine(enemy().parameters.values[0]);
            enemy().position.x =
                math.store(math.add(math.mul(sine, math.load(enemy().parameters.values[1])), math.constant(192.0)));
            enemy().position.y = math.store(math.sub(math.load(enemy().position.y), math.constant(2.4)));
            enemy().parameters.values[0] =
                math.store(math.add(math.load(enemy().parameters.values[0]), math.constant(0.05)));
            enemy().parameters.values[1] =
                math.store(math.add(math.load(enemy().parameters.values[1]), math.constant(0.05)));
            central.position.x = enemy().position.x;
            central.position.y = enemy().position.y;
            if (stage.frame == 360) {
                enemy().position.x = fp::bits(90000.0);
                central.active = 0;
                stage.integers[0] = 0;
                rotation = 0;
                rotationSpeed = 0;
                setTurnLimit(false);
                speedLimit =
                    rankedBits({{fp::bits(0.025), fp::bits(0.031), fp::bits(0.034), fp::bits(0.037), 0, 0}});
                braking = fp::bits(0.99);
            }
        } else if (signedFrame() >= 361) {
            switch (stage.integers[0]) {
            case 0:
            case 1: sweepBubbles(stage.integers[0]); break;
            case 2: contractBubbles(); break;
            case 3: expandBubbles(); break;
            }
        }
    }
    void sweepBubbles(unsigned state) {
        auto& rotation = stage.reals[0];
        auto& rotationSpeed = stage.reals[1];
        auto& turnLimit = stage.reals[2];
        auto& speedLimit = stage.reals[3];
        auto& orbitRadius = stage.reals[4];
        auto& bubbleRadius = stage.reals[5];
        auto& shrinkSpeed = stage.reals[6];
        auto& contraction = stage.reals[7];
        auto& braking = stage.reals[10];
        rotation = math.store(math.add(math.load(rotation), math.load(rotationSpeed)));
        if (greater(math.load(speedLimit), math.load(rotationSpeed)))
            rotationSpeed = math.store(math.add(math.load(rotationSpeed), math.constant(0.0003)));
        if (!greater(math.load(turnLimit), math.load(rotation))) {
            stage.integers[0] = state + 1;
            rotation = 0;
            rotationSpeed = 0;
            setTurnLimit(state == 1);
            speedLimit =
                rankedBits(state == 0 ? std::array<std::uint64_t, 6>{{fp::bits(0.025), fp::bits(0.031),
                                                                      fp::bits(0.034), fp::bits(0.041), 0, 0}}
                                      : std::array<std::uint64_t, 6>{{fp::bits(0.025), fp::bits(0.029),
                                                                      fp::bits(0.032), fp::bits(0.036), 0, 0}});
            if (state == 1) {
                orbitRadius = fp::bits(150.0);
                bubbleRadius = fp::bits(48.0);
                shrinkSpeed =
                    rankedBits({{fp::bits(0.021), fp::bits(0.021), fp::bits(0.015), fp::bits(0.024), 0, 0}});
                contraction = rankedBits({{fp::bits(0.14), fp::bits(0.14), fp::bits(0.08), fp::bits(0.11), 0, 0}});
            }
            braking = fp::bits(0.99);
            if (state == 1) {
                bg[10] = 0;
                bg[11] = fp::bits(1.0);
                bg[12] = 0;
                projectiles.sounds.raise(SoundCue::Bubble);
            }
        } else if (!greater(math.sub(math.load(turnLimit), math.constant(angle::halfPi)), math.load(rotation)))
            decelerate();
        for (unsigned i = 0; i < 8; ++i) {
            auto& item = projectiles.bubbles[i];
            const auto angle = math.store(math.add(math.load(item.values[0]), math.load(rotation)));
            if (state == 0) {
                auto sine = trig::sine(angle);
                item.position.y = math.store(math.add(math.mul(sine, math.constant(150.0)), math.constant(224.0)));
            } else {
                auto cosine = trig::cosine(angle);
                item.position.x =
                    math.store(math.add(math.mul(cosine, math.constant(150.0)), math.constant(192.0)));
            }
        }
    }
    void contractBubbles() {
        auto& rotation = stage.reals[0];
        auto& rotationSpeed = stage.reals[1];
        auto& turnLimit = stage.reals[2];
        auto& speedLimit = stage.reals[3];
        auto& orbitRadius = stage.reals[4];
        auto& bubbleRadius = stage.reals[5];
        auto& shrinkSpeed = stage.reals[6];
        auto& contraction = stage.reals[7];
        rotation = math.store(math.sub(math.load(rotation), math.load(rotationSpeed)));
        if (greater(math.load(speedLimit), math.load(rotationSpeed)))
            rotationSpeed = math.store(math.add(math.load(rotationSpeed), math.constant(0.0003)));
        orbitRadius = math.store(math.sub(math.load(orbitRadius), math.load(contraction)));
        bubbleRadius = math.store(math.sub(math.load(bubbleRadius), math.load(shrinkSpeed)));
        const auto limit = math.load(turnLimit);
        const auto remaining = math.add(math.load(rotation), limit);
        if (remaining.negative || !remaining.mantissa) {
            stage.integers[0] = 3;
            rotation = 0;
            rotationSpeed = 0;
            speedLimit = rankedBits({{fp::bits(0.025), fp::bits(0.025), fp::bits(0.027), fp::bits(0.031), 0, 0}});
            bg[10] = fp::bits(1.0);
            bg[11] = 0;
            bg[12] = 0;
            projectiles.sounds.raise(SoundCue::Bubble);
            enemy().position.x = fp::bits(192.0);
            enemy().position.y = fp::bits(224.0);
            enemy().animation = 4;
            enemy().animationTicks = 0;
            enemy().animationFrame = 0;
            world.boss.animation.ring.x = fp::bits(192.0);
            world.boss.animation.ring.y = fp::bits(-70.0);
            world.boss.actor.opacity = 0;
            centralBubble(false, false);
        } else {
            const Number reverseLimit{limit.mantissa, limit.exponent, !limit.negative};
            const auto brakeAt = math.add(reverseLimit, math.constant(angle::halfPi));
            if (!less(brakeAt, math.load(rotation))) decelerate();
        }
        for (unsigned i = 0; i < 8; ++i) {
            auto& item = projectiles.bubbles[i];
            auto angle =
                math.store(math.add(math.div(math.load(rotation), math.constant(2.0)), math.load(item.values[0])));
            auto cosine = trig::cosine(angle);
            item.position.x = math.store(math.add(math.mul(cosine, math.load(orbitRadius)), math.constant(192.0)));
            angle = math.store(math.add(math.load(item.values[0]), math.load(rotation)));
            auto sine = trig::sine(angle);
            item.position.y = math.store(math.add(math.mul(sine, math.load(orbitRadius)), math.constant(224.0)));
            item.radius = bubbleRadius;
        }
    }
    void expandBubbles() {
        auto& rotation = stage.reals[0];
        auto& rotationSpeed = stage.reals[1];
        auto& speedLimit = stage.reals[3];
        auto& orbitRadius = stage.reals[4];
        auto& bubbleRadius = stage.reals[5];
        rotation = math.store(math.add(math.load(rotation), math.load(rotationSpeed)));
        if (greater(math.load(speedLimit), math.load(rotationSpeed)))
            rotationSpeed = math.store(math.add(math.load(rotationSpeed), math.constant(0.0003)));
        else {
            if (greater(math.constant(150.0), math.load(orbitRadius)))
                orbitRadius = math.store(math.add(math.load(orbitRadius), math.constant(0.11)));
            if (greater(math.constant(48.0), math.load(bubbleRadius)))
                bubbleRadius = math.store(math.add(math.load(bubbleRadius), math.constant(0.025)));
        }
        for (unsigned i = 0; i < 8; ++i) {
            auto& item = projectiles.bubbles[i];
            auto angle = math.store(math.add(math.load(item.values[0]), math.load(rotation)));
            auto cosine = trig::cosine(angle);
            item.position.x = math.store(math.add(math.mul(cosine, math.load(orbitRadius)), math.constant(192.0)));
            angle = math.store(math.add(math.load(item.values[0]), math.load(rotation)));
            auto sine = trig::sine(angle);
            item.position.y = math.store(math.add(math.mul(sine, math.load(orbitRadius)), math.constant(224.0)));
            item.radius = bubbleRadius;
        }
        updateCenterRadius();
        if (signedWord(world.boss.actor.opacity) <= 254) ++world.boss.actor.opacity;
    }
    void kagura() {
        if (stage.frame == 1) {
            const auto hp = pick({{20000, 0, 0, 0, 0, 0}});
            const auto seconds = pick({{60, 44, 57, 60, 0, 0}});
            actions.beginAttack(seconds, hp, spells::Kagura(stage.difficulty));
            enemy().behavior = EnemyBehavior::Idle;
        }
        if (stage.difficulty == 0)
            pulseBubbles();
        else
            orbitBubbles();
    }

    void step() {
        switch (route) {
        case Stage5Attack::Entrance: entrance(); break;
        case Stage5Attack::FirstNonspell: nonspell(first); break;
        case Stage5Attack::SecondNonspell: nonspell(second); break;
        case Stage5Attack::ThirdNonspell: nonspell(third); break;
        case Stage5Attack::WaterDanceBubble: waterDanceBubble(); break;
        case Stage5Attack::WaterDance: waterDance(); break;
        case Stage5Attack::SeasonalDanceBubble: seasonalDanceBubble(); break;
        case Stage5Attack::SeasonalDance: seasonalDance(); break;
        case Stage5Attack::CiderBubbles: ciderBubbles(); break;
        case Stage5Attack::Cider: cider(); break;
        case Stage5Attack::KaguraBubbles: kaguraBubbles(); break;
        case Stage5Attack::Kagura: kagura(); break;
        case Stage5Attack::Defeat: defeat(11); break;
        case Stage5Attack::Clear: clearStage(); break;
        }
    }
};
}

void stepStage5Boss(BattleActions& actions) {
    Boss{actions}.step();
}
}
