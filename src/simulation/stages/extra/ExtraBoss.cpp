#include "simulation/stages/extra/ExtraBoss.hpp"
#include "simulation/math/Angles.hpp"
#include "simulation/math/FiniteSqrt.hpp"
#include "simulation/math/Rotation.hpp"
#include "simulation/projectile/PatternTools.hpp"
#include "simulation/effects/ColoredEffect.hpp"
#include "simulation/effects/EffectUpdate.hpp"
#include "simulation/enemy/EnemyDamage.hpp"
#include "simulation/projectile/BubbleContact.hpp"

namespace kaikeidou::stages {
void ExtraBoss::gift() {
    applyBombImmunity();
    switch (stage.loadout.character) {
    case 0: surpriseGarden(); break;
    case 1: pandoraTurtle(); break;
    case 2: forbiddenPresent(); break;
    }
}

void ExtraBoss::ascension() {
    applyBombImmunity();
    switch (stage.loadout.character) {
    case 0: higherSelf(); break;
    case 1: projection(); break;
    case 2: ascendedMaster(); break;
    }
}

void ExtraBoss::memory() {
    applyBombImmunity();
    switch (stage.loadout.character) {
    case 0: akashicRecord(); break;
    case 1: broomStar(); break;
    case 2: rewind(); break;
    }
}

void ExtraBoss::physicsBubble() {
    world.random.real_number(0, battlePrecision);
    const auto who = stage.loadout.character;
    auto& s = projectiles.bubbles[0];
    if (stage.frame == 1) {
        enemy().behavior = EnemyBehavior::ApproachPoint;
        enemy().parameters.values[0] = fp::bits(who == 2 ? 40.0 : 192.0);
        enemy().parameters.values[1] = fp::bits(who == 1 ? 80.0 : 60.0);
        enemy().parameters.values[2] = fp::bits(30.0);
        enemy().parameters.values[3] = fp::bits(30.0);
        world.boss.clock.immunity = 2;
    } else if (stage.frame == 60) {
        if (who == 2) stage.reals[1] = 0;
        s.active = 1;
        projectiles.sounds.raise(SoundCue::Bubble);
        s.position.x = fp::bits(who == 2 ? 344.0 : 192.0);
        s.position.y = fp::bits(224.0);
        s.radius = fp::bits(800.0);
        s.targetRadius = fp::bits(32.0);
        s.color[0] = fp::bits(1.0);
        s.color[1] = who == 0 ? fp::bits(0.6) : fp::bits(1.0);
        s.color[2] = fp::bits(1.0);
        s.behavior = who == 0   ? BubbleBehavior::BraneEntry
                     : who == 1 ? BubbleBehavior::EggEntry
                                : BubbleBehavior::ColdEquations;
        s.touching = 0;
        s.phase = BubblePhase::Forming;
        costume(3);
    }
    if (compare(math.add(math.load(s.targetRadius), math.constant(1.0)), math.load(s.radius)) > 0 &&
        markBubbleContacts(projectiles, world.player, math.precision)) {
        stage.advancePhase();
        s.phase = BubblePhase::Active;
        s.radius = s.targetRadius;
    }
}

void ExtraBoss::physics() {
    applyBombImmunity();
    switch (stage.loadout.character) {
    case 0: brane(); break;
    case 1: chickenAndEgg(); break;
    case 2: coldEquations(); break;
    }
}

void ExtraBoss::universe() {
    applyBombImmunity();
    switch (stage.loadout.character) {
    case 0: parallelMaze(); break;
    case 1: reversibleUniverse(); break;
    case 2: layeredGravity(); break;
    }
}

void ExtraBoss::danceBubbles() {
    world.random.real_number(0, battlePrecision);
    const auto who = stage.loadout.character;
    if (stage.frame == 1) {
        target(who == 0 ? 76.0 : 224.0, 30.0);
        world.boss.clock.immunity = 2;
    } else if (who == 0 && stage.frame == 60) {
        auto& s = projectiles.bubbles[1];
        s.active = 1;
        projectiles.sounds.raise(SoundCue::Bubble);
        s.values[0] = fp::bits(1.2566370614359201);
        s.values[1] = fp::bits(280.0);
        s.values[2] = fp::bits(0.0062);
        s.values[3] = 0;
        auto value = trig::cosine(s.values[0]);
        s.position.x = math.store(math.add(math.mul(value, math.load(s.values[1])), math.constant(192.0)));
        value = trig::sine(s.values[0]);
        s.position.y = math.store(math.add(math.mul(value, math.load(s.values[1])), math.constant(90.0)));
        s.radius = fp::bits(800.0);
        s.targetRadius = fp::bits(80.0);
        s.color[0] = fp::bits(0.9);
        s.color[1] = fp::bits(0.2);
        s.color[2] = fp::bits(0.7);
        s.behavior = BubbleBehavior::CosmicDance;
        s.touching = 0;
        s.phase = BubblePhase::Forming;
        costume(3);
    } else if (who == 1 && signedFrame() >= 60 && signedFrame() <= 210 && signedRemainder(stage.frame, 10) == 0) {
        const auto index = stage.frame / 10u - 6u;
        const auto angle = math.store(math.add(math.mul(math.integer(index), math.constant(0.392699081698725)),
                                               math.constant(angle::halfPi)));
        auto& s = projectiles.bubbles[index];
        s.active = 1;
        projectiles.sounds.raise(SoundCue::Bubble);
        auto value = trig::cosine(angle);
        s.position.x = math.store(math.add(math.mul(value, math.constant(150.0)), math.constant(192.0)));
        value = trig::sine(angle);
        s.position.y = math.store(math.add(math.mul(value, math.constant(150.0)), math.constant(224.0)));
        s.radius = fp::bits(800.0);
        s.targetRadius = fp::bits(20.0);
        s.color[0] = fp::bits(0.5);
        s.color[1] = fp::bits(0.5);
        s.color[2] = fp::bits(0.5);
        s.behavior = BubbleBehavior::Danse;
        s.touching = 0;
        s.phase = BubblePhase::Forming;
        s.counters[0] = 0;
        if (stage.frame == 60) costume(3);
    } else if (who == 2 && signedFrame() >= 60 && signedFrame() <= 198 && signedRemainder(stage.frame, 6) == 0) {
        const auto index = stage.frame / 6u - 10u;
        const auto angle = math.store(math.sub(math.mul(math.integer(index), math.constant(0.26179938779915)),
                                               math.constant(0.5235987755983)));
        auto& s = projectiles.bubbles[index];
        s.active = 1;
        projectiles.sounds.raise(SoundCue::Bubble);
        s.values[0] = angle;
        s.values[1] = fp::bits(65.0);
        s.values[2] = s.values[0];
        s.values[3] = s.values[1];
        s.values[4] = fp::bits(100.0);
        s.values[5] = fp::bits(100.0);
        auto value = trig::cosine(s.values[0]);
        s.position.x = math.store(math.add(math.mul(value, math.load(s.values[1])), math.constant(192.0)));
        value = trig::sine(s.values[0]);
        s.position.y = math.store(math.add(math.mul(value, math.load(s.values[1])), math.constant(224.0)));
        s.radius = fp::bits(800.0);
        s.targetRadius = fp::bits(30.0);
        const auto one = math.integer(1);
        const auto part = [&](unsigned base) { return math.mul(math.integer(index - base), math.constant(0.25)); };
        if (index <= 3) {
            s.color[0] = math.store(one);
            s.color[1] = math.store(part(0));
            s.color[2] = 0;
        } else if (index <= 7) {
            s.color[0] = math.store(math.sub(one, part(4)));
            s.color[1] = math.store(one);
            s.color[2] = 0;
        } else if (index <= 11) {
            s.color[0] = 0;
            s.color[1] = math.store(one);
            s.color[2] = math.store(part(8));
        } else if (index <= 15) {
            s.color[0] = 0;
            s.color[1] = math.store(math.sub(one, part(12)));
            s.color[2] = math.store(one);
        } else if (index <= 19) {
            s.color[0] = math.store(part(16));
            s.color[1] = 0;
            s.color[2] = math.store(one);
        } else {
            s.color[0] = math.store(one);
            s.color[1] = 0;
            s.color[2] = math.store(math.sub(one, part(20)));
        }
        s.behavior = BubbleBehavior::Rebirth;
        s.touching = 0;
        s.phase = BubblePhase::Forming;
        if (stage.frame == 60) costume(3);
    }
    auto& last = projectiles.bubbles[who == 0 ? 1u : who == 1 ? 15u : 23u];
    if ((who == 0 || signedFrame() >= (who == 1 ? 210 : 198)) &&
        compare(math.add(math.load(last.targetRadius), math.constant(1.0)), math.load(last.radius)) > 0 &&
        markBubbleContacts(projectiles, world.player, math.precision)) {
        stage.advancePhase();
        if (who == 0)
            projectiles.bubbles[0].radius = projectiles.bubbles[0].targetRadius;
        else
            for (unsigned i = 0; i < (who == 1 ? 16u : 24u); ++i) {
                auto& s = projectiles.bubbles[i];
                s.phase = BubblePhase::Active;
                s.radius = s.targetRadius;
            }
    }
}

void ExtraBoss::dance() {
    applyBombImmunity();
    switch (stage.loadout.character) {
    case 0: cosmicDance(); break;
    case 1: danseMacabre(); break;
    case 2: rebirthDance(); break;
    }
}

void ExtraBoss::sky() {
    applyBombImmunity();
    switch (stage.loadout.character) {
    case 0: skylark(); break;
    case 1: maelstrom(); break;
    case 2: spaceTimeWeapon(); break;
    }
}

void ExtraBoss::light() {
    applyBombImmunity();
    if (stage.frame == 1) {
        enemy().position.x = fp::bits(90000.0);
        enemy().position.y = fp::bits(90000.0);
        enemy().behavior = EnemyBehavior::Idle;
        world.boss.animation.entryState = 2;
    }
    switch (stage.loadout.character) {
    case 0: white(); break;
    case 1: black(); break;
    case 2: rainbow(); break;
    }
}

void ExtraBoss::split() {
    if (stage.frame == 60 || stage.frame == 70) {
        const auto base = math.store(math.mul(randomReal(6283.0), math.constant(0.001)));
        Color color{};
        if (stage.loadout.character == 0)
            color = {{254, 254, 254}};
        else if (stage.loadout.character == 1)
            color = {{0, 0, 0}};
        else {
            for (unsigned i = 0; i < 3; ++i)
                color[i] = colorInteger(math.load(world.background.reals[7u + i])) * 255u;
        }
        for (unsigned i = 0; i < 32; ++i) {
            const auto slot = allocate_projectile(projectiles, {31, 3, color, 0, 255, 1, 41});
            if (slot == -1) continue;
            auto& b = links[static_cast<std::uint32_t>(slot)];
            const auto initial =
                math.store(math.add(math.mul(math.integer(i), math.constant(0.1963495408493625)), math.load(base)));
            auto value = randomReal(50.0);
            const auto angle = math.store(
                math.sub(math.add(math.mul(value, math.constant(0.001)), math.load(initial)), math.constant(0.1)));
            b.behavior = ProjectileBehavior::WhiteFragment;
            value = randomReal(6283.0);
            b.values[0] = math.store(math.mul(value, math.constant(0.001)));
            const auto positive = randomInteger(1) != 0;
            value = randomReal(200.0);
            if (!positive) value.negative = !value.negative;
            b.values[1] = math.store(math.sub(math.mul(value, math.constant(0.0001)), math.constant(0.01)));
            value = randomReal(100.0);
            const auto speed = math.store(math.add(math.mul(value, math.constant(0.003)), math.constant(0.6)));
            value = trig::cosine(angle);
            b.velocity.x = math.store(math.mul(value, math.load(speed)));
            value = trig::sine(angle);
            b.velocity.y = math.store(math.mul(value, math.load(speed)));
            b.position.x =
                math.store(math.add(math.mul(math.load(b.velocity.x), math.constant(4.0)), math.constant(192.0)));
            b.position.y =
                math.store(math.add(math.mul(math.load(b.velocity.y), math.constant(4.0)), math.constant(224.0)));
            value = randomReal(6283.0);
            b.angle = math.store(math.mul(value, math.constant(0.001)));
            b.contactDisabled = 1;
            b.clearProtected = 1;
        }
    } else if (stage.frame == 80) {
        enemy().position.x = fp::bits(192.0);
        enemy().position.y = fp::bits(224.0);
        world.boss.animation.entryState = 2;
    } else if (stage.frame == 180) {
        stage.advancePhase();
    }
}

void ExtraBoss::time() {
    applyBombImmunity();
    if (stage.frame == 100) {
        const auto initialize = [&](std::uint32_t slot, std::uint32_t kind) {
            auto& item = world.items.items[slot];
            item.active = 1;
            item.reward = 0;
            item.kind = kind;
            item.age = 0;
            item.homing = 0;
            item.position.x = enemy().position.x;
            if (compare(math.integer(0), math.load(item.position.x)) > 0)
                item.position.x = 0;
            else if (compare(math.constant(384.0), math.load(item.position.x)) < 0)
                item.position.x = fp::bits(384.0);
            item.position.y = enemy().position.y;
        };
        for (unsigned i = 0; i < 3; ++i) {
            const auto base = math.store(math.mul(randomReal(6283.0), math.constant(0.001)));
            for (unsigned j = 0; j < 20; ++j) {
                const auto slot = find_free_item(world.items);
                if (slot == -1) continue;
                initialize(static_cast<std::uint32_t>(slot), 0);
                auto& item = world.items.items[static_cast<std::uint32_t>(slot)];
                const auto half = math.mul(math.integer(j), math.constant(angle::pi));
                const auto angle = math.store(
                               math.add(math.div(math.add(half, half), math.constant(20.0)), math.load(base))),
                           speed = math.store(math.div(math.integer(i * 12u + 48u), math.constant(20.0)));
                auto value = trig::cosine(angle);
                item.drift.x = math.store(math.mul(value, math.load(speed)));
                value = trig::sine(angle);
                item.drift.y = math.store(math.mul(value, math.load(speed)));
                item.fallSpeed = fp::bits(-3.0);
            }
        }
        const auto slot = find_free_item(world.items);
        if (slot != -1) {
            initialize(static_cast<std::uint32_t>(slot), 1);
            auto& item = world.items.items[static_cast<std::uint32_t>(slot)];
            auto value = trig::cosine(0);
            item.drift.x = math.store(math.mul(value, math.integer(0)));
            value = trig::sine(0);
            item.drift.y = math.store(math.mul(value, math.integer(0)));
            item.fallSpeed = fp::bits(-3.0);
        }
    } else if (stage.frame == 130) {
        enemy().behavior = EnemyBehavior::ApproachPoint;
        const auto side = randomInteger(1) ? 20u : 364u;
        const auto x = selectPilot<std::uint32_t>(stage.loadout.character, {{192, side, 192}});
        enemy().parameters.values[0] = math.store(math.integer(x));
        const auto y = selectPilot<std::uint32_t>(stage.loadout.character, {{90, 120, 140}});
        enemy().parameters.values[1] = math.store(math.integer(y));
        enemy().parameters.values[2] = fp::bits(16.0);
        enemy().parameters.values[3] = fp::bits(16.0);
    }
    switch (stage.loadout.character) {
    case 0: future(); break;
    case 1: past(); break;
    case 2: present(); break;
    }
}

void ExtraBoss::defeat() {
    if (stage.frame == 32)
        actions.retireBoss(0);
    else if (stage.frame == 128)
        actions.startDialogue(14);
    for (unsigned key = 0; key < 5; ++key)
        if (world.input.down(patternKeys[key]))
            for (unsigned n = 0; n <= key; ++n)
                randomReal(1.0);
}

void ExtraBoss::spaceTime() {
    applyBombImmunity();
    if (stage.frame == 1) {
        actions.beginBossEffect();
        world.boss.animation.entryTimer = 1;
    } else if (stage.frame == 30) {
        world.enemies.slot(stage.integers[3]).parameters.values[0] = math.store(
            math.add(math.load(world.enemies.slot(stage.integers[3]).parameters.values[0]), math.constant(30.0)));
        world.enemies.slot(stage.integers[4]).parameters.values[0] = math.store(
            math.sub(math.load(world.enemies.slot(stage.integers[4]).parameters.values[0]), math.constant(30.0)));
        world.enemies.slot(stage.integers[2]).parameters.values[1] = math.store(
            math.add(math.load(world.enemies.slot(stage.integers[2]).parameters.values[1]), math.constant(40.0)));
        world.enemies.slot(stage.integers[3]).parameters.values[1] = math.store(
            math.add(math.load(world.enemies.slot(stage.integers[3]).parameters.values[1]), math.constant(50.0)));
        world.enemies.slot(stage.integers[4]).parameters.values[1] = math.store(
            math.add(math.load(world.enemies.slot(stage.integers[4]).parameters.values[1]), math.constant(50.0)));
    } else if (stage.frame == 100) {
        stage.integers[5] = 0;
        actions.beginAttack(150, stage.bossHpMultiplier * 16000u, spells::SpaceTime);
        world.enemies.slot(stage.integers[3]).maxHp = 13000;
        world.enemies.slot(stage.integers[3]).hp = 13000;
        world.enemies.slot(stage.integers[4]).maxHp = 13000;
        world.enemies.slot(stage.integers[4]).hp = 13000;
    } else if (stage.frame == 160) {
        for (unsigned i = 2; i <= 4; ++i) {
            world.enemies.slot(stage.integers[i]).behavior = EnemyBehavior::SpaceTime;
            world.enemies.slot(stage.integers[i]).parameters.counters[1] = 0;
            world.enemies.slot(stage.integers[i]).parameters.counters[2] = 1;
            auto value = randomReal(6283.0);
            world.enemies.slot(stage.integers[i]).parameters.values[0] =
                math.store(math.mul(value, math.constant(0.001)));
            value = randomReal(6283.0);
            world.enemies.slot(stage.integers[i]).parameters.values[1] =
                math.store(math.mul(value, math.constant(0.001)));
            world.enemies.slot(stage.integers[i]).parameters.values[2] = math.store(
                math.add(math.add(math.mul(math.integer(i), math.constant(0.0065)), math.constant(0.021)),
                         math.constant(angle::pi)));
            world.enemies.slot(stage.integers[i]).parameters.values[3] = math.store(
                math.add(math.add(math.mul(math.integer(i), math.constant(0.0042)), math.constant(0.021)),
                         math.constant(angle::pi)));
            world.enemies.slot(stage.integers[i]).age = i == 2 ? 0u : 60u;
        }
        links[stage.integers[0]].counters[1] = 1;
        links[stage.integers[1]].counters[1] = 1;
    }
}

void ExtraBoss::collapse() {
    if (stage.frame == 1) {
        for (unsigned i = 2; i <= 4; ++i)
            world.enemies.slot(stage.integers[i]).behavior = EnemyBehavior::Idle;
        projectiles.clearBullets(BulletClear::All);
    } else if (stage.frame == 32) {
        world.boss.actor.active = 0;
        world.boss.animation.entryState = 0;
        set_effect_screen_shake(world.shake, 10, 8);
        for (unsigned i = 0; i < 80; ++i)
            if (world.enemies.slot(i).active == 1) {
                const auto y = world.enemies.slot(i).position.y, x = world.enemies.slot(i).position.x;
                const auto color = packedColor(0, 0, 0);
                allocate_effect(world.effects, projectiles.sounds, {1, color, x, y});
                world.enemies.slot(i).active = 0;
            }
        projectiles.clearBullets(BulletClear::All);
    } else if (stage.frame == 33)
        projectiles.clearBullets(BulletClear::All);
    else if (stage.frame == 196) {
        stage.advancePhase();
    }
}

void ExtraBoss::closingDialogue() {
    if (stage.frame == 128) actions.startDialogue(15);
}

void ExtraBoss::clear() {
    if (stage.frame == 1)
        actions.awardStageClear();
    else if (stage.frame == 256)
        world.ending.fade = 1;
    else if (stage.frame == 511) {
        actions.output.pauseBackground();
        actions.output.stopMusic();
        actions.output.returnToTitle();
    }
}

void ExtraBoss::step() {
    const auto attack = stage.phase<ExtraAttack>();
    switch (attack) {
    case ExtraAttack::Dialogue:
        if (stage.frame == 1) actions.startDialogue(13);
        consumeInputRandom({1, 2, 3, 4, 5});
        break;
    case ExtraAttack::FirstNonspell:
    case ExtraAttack::SecondNonspell:
    case ExtraAttack::ThirdNonspell: openingNonspell(attack); break;
    case ExtraAttack::Gift: gift(); break;
    case ExtraAttack::Ascension: ascension(); break;
    case ExtraAttack::Memory: memory(); break;
    case ExtraAttack::FourthNonspell: fourthNonspell(); break;
    case ExtraAttack::PhysicsBubble: physicsBubble(); break;
    case ExtraAttack::Physics: physics(); break;
    case ExtraAttack::FifthNonspell: fifthNonspell(); break;
    case ExtraAttack::Universe: universe(); break;
    case ExtraAttack::SixthNonspell: sixthNonspell(); break;
    case ExtraAttack::DanceBubbles: danceBubbles(); break;
    case ExtraAttack::Dance: dance(); break;
    case ExtraAttack::SeventhNonspell: seventhNonspell(); break;
    case ExtraAttack::Sky: sky(); break;
    case ExtraAttack::Light: light(); break;
    case ExtraAttack::Split: split(); break;
    case ExtraAttack::EighthNonspell: eighthNonspell(); break;
    case ExtraAttack::Time: time(); break;
    case ExtraAttack::Defeat: defeat(); break;
    case ExtraAttack::SpaceTime: spaceTime(); break;
    case ExtraAttack::Collapse: collapse(); break;
    case ExtraAttack::ClosingDialogue: closingDialogue(); break;
    case ExtraAttack::Clear: clear(); break;
    }
}
}
