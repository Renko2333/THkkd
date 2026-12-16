#pragma once
#include "simulation/stages/BossScript.hpp"
#include "simulation/math/Trigonometry.hpp"
namespace kaikeidou::stages {
class ExtraBoss final : public BossScript {
public:
    using BossScript::BossScript;
    void step();

private:
    ProjectileLinks links{projectiles};
    void applyBombImmunity() {
        const bool active = world.player.bombTicks != 0;
        world.boss.clock.immunity = active;
        world.boss.actor.showMarker = !active;
    }
    void costume(std::uint32_t kind) {
        enemy().animation = kind;
        enemy().animationTicks = 0;
        enemy().animationFrame = 0;
    }
    void target(double y = 80.0, double rate = 40.0) {
        enemy().behavior = 17;
        enemy().parameters.values[0] = fp::bits(192.0);
        enemy().parameters.values[1] = fp::bits(y);
        enemy().parameters.values[2] = fp::bits(rate);
        enemy().parameters.values[3] = fp::bits(rate);
    }
    void effect(std::uint32_t kind, Color color) {
        const auto y = enemy().position.y, x = enemy().position.x;
        const auto packed = packedColor(color[0], color[1], color[2]);
        allocate_effect(world.effects, projectiles.sounds, {kind, packed, x, y});
    }
    void effectAt(std::uint32_t kind, Color color, std::uint64_t x, std::uint64_t y) {
        const auto packed = packedColor(color[0], color[1], color[2]);
        allocate_effect(world.effects, projectiles.sounds, {kind, packed, x, y});
    }
    void trackPlayer(double y_base = 70.0, double y_random = 500.0) {
        enemy().parameters.values[0] = world.player.position.x;
        const auto y = randomReal(y_random);
        enemy().parameters.values[1] = math.store(math.add(math.mul(y, math.constant(0.1)), math.constant(y_base)));
        if (compare(math.constant(130.0), math.load(enemy().parameters.values[0])) > 0)
            enemy().parameters.values[0] = fp::bits(130.0);
        else if (compare(math.constant(254.0), math.load(enemy().parameters.values[0])) < 0)
            enemy().parameters.values[0] = fp::bits(254.0);
        const auto x = randomReal(60.0);
        enemy().parameters.values[0] =
            math.store(math.add(math.add(x, math.constant(-30.0)), math.load(enemy().parameters.values[0])));
    }
    void consumeInputRandom(const std::array<unsigned, 5>& counts) {
        for (unsigned key = 0; key < 5; ++key)
            if (world.input.down(patternKeys[key]))
                for (unsigned i = 0; i < counts[key]; ++i)
                    randomReal(1.0);
    }
    template <class Angle, class Rotation, class RadiusX, class RadiusY, class Center>
    Number ellipse(bool vertical, Angle angle, Rotation rotation, RadiusX radius_x, RadiusY radius_y,
                   Center center) {
        auto value = trig::cosine(angle());
        const auto a = math.store(math.mul(value, radius_x()));
        value = vertical ? trig::sine(rotation()) : trig::cosine(rotation());
        const auto first = math.store(math.mul(value, math.load(a)));
        value = trig::sine(angle());
        const auto b = math.store(math.mul(value, radius_y()));
        value = vertical ? trig::cosine(rotation()) : trig::sine(rotation());
        value = math.mul(value, math.load(b));
        return math.add(vertical ? math.add(value, math.load(first)) : math.sub(math.load(first), value), center());
    }

    std::uint32_t orbitChild(std::uint32_t parent, unsigned i, Color color, ExtraAttack variant, bool second,
                             unsigned delayed = 1, unsigned kind = 1, double initialRadius = 0.0);
    void link(std::uint32_t first, std::uint32_t second, unsigned numerator, double divisor, Color color,
              unsigned delayed = 1);
    void openingNonspell(ExtraAttack variant);
    void gift();
    void pandoraTurtle();
    void surpriseGarden();
    void forbiddenPresent();
    void ascension();
    void projection();
    void higherSelf();
    void ascendedMaster();
    void memory();
    void broomStar();
    void akashicRecord();
    void rewind();
    void fourthNonspell();
    void physicsBubble();
    void physics();
    void chickenAndEgg();
    void brane();
    void coldEquations();
    void fifthNonspell();
    void universe();
    void reversibleUniverse();
    void parallelMaze();
    void layeredGravity();
    void sixthNonspell();
    void danceBubbles();
    void dance();
    void danseMacabre();
    void cosmicDance();
    void rebirthDance();
    void seventhNonspell();
    void sky();
    void maelstrom();
    void skylark();
    void spaceTimeWeapon();
    void spaceTimeFinale();
    void spaceTimeMovement();
    void light();
    void black();
    void white();
    void rainbow();
    void split();
    void eighthNonspell();
    void time();
    void past();
    void future();
    void present();
    void defeat();
    void spaceTime();
    void collapse();
    void closingDialogue();
    void clear();
};
}
