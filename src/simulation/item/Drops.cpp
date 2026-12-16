#include "simulation/stages/omniverse/LifeAndDeath.hpp"
#include "simulation/BattleActions.hpp"
#include "simulation/BattleWorld.hpp"
#include "simulation/Rules.hpp"
#include "simulation/Color.hpp"
#include "simulation/math/PreciseMath.hpp"
#include "simulation/math/FloatBits.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/math/Angles.hpp"
#include "simulation/math/Trigonometry.hpp"

namespace kaikeidou {
namespace {
inline std::uint64_t sum(std::uint64_t left, std::uint64_t right, unsigned precision) {
    return binary_float::to_binary64(
        binary_float::add(binary_float::binary64(left), binary_float::binary64(right), precision));
}
inline std::uint64_t offsetCoordinate(std::uint64_t value, std::uint64_t offset, unsigned precision) {
    if ((value & fp::magnitudeMask) >= fp::infinity) return fp::stored(value);
    return sum(value, offset, precision);
}
inline std::uint64_t degreesToRadians(binary_float::Number value, unsigned precision) {
    using namespace binary_float;
    return to_binary64(divide(multiply(binary64(to_binary64(value)), binary64(fp::bits(angle::pi)), precision),
                              integer(180), precision));
}
inline void dropTrio(ItemPool& items, std::uint64_t x, std::uint64_t y, ItemReward reward, unsigned precision) {
    using namespace binary_float;
    x = fp::stored(x);
    y = fp::stored(y);
    for (std::uint32_t index = 0; index < 3; ++index) {
        auto* item = items.spawn(index ? ItemKind::LargeHydrogen : ItemKind::LargeOxygen, reward);
        if (!item) break;
        if (!index) {
            item->position.x = x;
            item->position.y = offsetCoordinate(y, fp::bits(-4.0), precision);
        } else {
            if ((x & fp::magnitudeMask) >= fp::infinity)
                item->position.x = x;
            else {
                const auto shifted = add(integer(index * 48u), binary64(x), precision);
                item->position.x = to_binary64(add(shifted, integer(0u - 72u), precision));
            }
            item->position.y = offsetCoordinate(y, fp::bits(20.0), precision);
        }
        item->drift.x = 0;
        item->drift.y = 0;
        item->fallSpeed = fp::bits(-3.0);
    }
}
inline void scatter(ItemPool& items, std::uint32_t count, ItemKind kind, ItemReward reward, std::uint64_t x,
                    std::uint64_t y, bool boss, Random& random, RandomPrecision precision) {
    using namespace binary_float;
    const auto working = static_cast<unsigned>(precision);
    for (std::uint32_t element = 0; signedWord(element) < signedWord(count); ++element) {
        auto* item = items.spawn(kind, reward);
        if (!item) break;
        item->position.x = fp::stored(x);
        if (fp::real(item->position.x) < 0.)
            item->position.x = 0;
        else if (fp::real(item->position.x) > 384.)
            item->position.x = fp::bits(384.0);
        item->position.y = fp::stored(y);
        std::uint64_t angle = 0, speed = 0;
        if (boss || count != 1) {
            angle = degreesToRadians(random.real_number(fp::bits(359.0), precision), working);
            auto velocity = random.real_number(boss ? fp::bits(32.0) : fp::bits(60.0), precision);
            if (boss) velocity = add(velocity, integer(48), working);
            speed = to_binary64(divide(velocity, integer(20), working));
        }
        item->launch(angle, speed);
    }
}
}
void BattleActions::dropEnemyItems(U index) {
    const auto& enemies = world.enemies;
    auto& items = world.items;
    const auto& player = world.player;
    const auto& stage = world.stage;
    auto& random = world.random;
    constexpr auto precision = battlePrecision;
    const auto& enemy = enemies.enemies[index];
    const auto kind = enemy.kind;
    const auto working = static_cast<unsigned>(precision);
    if (signedWord(unsigned(kind)) >= unsigned(EnemyKind::FirstBoss)) {
        auto x = enemy.position.x, y = enemy.position.y;
        if (stage.index == 6 && stage.part == 3 &&
            (stage.phase<ExtraAttack>() == ExtraAttack::Light ||
             stage.phase<ExtraAttack>() == ExtraAttack::Split)) {
            x = fp::bits(192.0);
            y = fp::bits(100.0);
        } else if (stage.challenge(Challenge::Light)) {
            if (stage.loadout.character == 1) {
                const auto& position = stages::omniverse::lifeAndDeath::dropPosition(world);
                x = position.x;
                y = position.y;
            } else {
                x = fp::bits(192.0);
                y = stage.loadout.character == 0 ? fp::bits(80.0) : fp::bits(224.0);
            }
        }
        dropTrio(items, x, y, ItemReward::Normal, working);
        scatter(items, 20, ItemKind::Point, ItemReward::Normal, x, y, true, random, precision);
        scatter(items, 10, ItemKind::Power, ItemReward::Normal, x, y, true, random, precision);
    }
    if (kind == EnemyKind::Large) {
        if (signedWord(enemy.drops) > 0)
            dropTrio(items, enemy.position.x, enemy.position.y,
                     stage.marineBenefit() ? ItemReward::Bubble : ItemReward::Normal, working);
        return;
    }
    ItemKind itemKind;
    switch (kind) {
    case EnemyKind::Red:
        itemKind = stage.marineBenefit() || signedWord(player.power) < 400 ? ItemKind::Power : ItemKind::Hydrogen;
        break;
    case EnemyKind::Blue: itemKind = ItemKind::Point; break;
    case EnemyKind::Green: itemKind = ItemKind::Hydrogen; break;
    case EnemyKind::Cyan: itemKind = ItemKind::LargeHydrogen; break;
    case EnemyKind::Orange: itemKind = ItemKind::LargeOxygen; break;
    default: return;
    }
    scatter(items, enemy.drops, itemKind, stage.marineBenefit() ? ItemReward::Bubble : ItemReward::Normal,
            enemy.position.x, enemy.position.y, false, random, precision);
}

void Item::launch(std::uint64_t angle, std::uint64_t speed) {
    const PreciseMath math{battleBits};
    drift.x = math.store(math.mul(trig::cosine(angle), math.load(speed)));
    drift.y = math.store(math.mul(trig::sine(angle), math.load(speed)));
    fallSpeed = fp::bits(-3.0);
}

void BattleActions::dropItems() {
    constexpr auto precision = battlePrecision;
    const auto& player = world.player;
    const auto power = signedWord(player.power);
    const auto character = world.stage.loadout.character;
    using namespace binary_float;
    const auto working = static_cast<unsigned>(precision);
    auto player_x = binary64(player.position.x);
    player_x.negative = !player_x.negative;
    const auto dx = to_binary64(add(binary64(fp::bits(192.0)), player_x, working));
    const auto radians = to_binary64(trig::atan2(fp::bits(-128.0), dx));
    const auto pi = binary64(fp::bits(angle::pi));
    const auto degrees_180 = binary64(fp::bits(180.0));
    const auto base_degrees = to_binary64(divide(multiply(binary64(radians), degrees_180, working), pi, working));
    using I = ItemKind;
    constexpr std::array<I, 7> patterns[]{
        {I::Power, I::Power, I::Power, I::Power, I::Power, I::Power, I::Power},
        {I::Power, I::Power, I::Power, I::LargePower, I::Power, I::Power, I::Power},
        {I::Power, I::Power, I::LargePower, I::Power, I::LargePower, I::Power, I::Power},
        {I::Power, I::LargePower, I::Power, I::LargePower, I::Power, I::LargePower, I::Power},
        {I::Power, I::LargePower, I::Power, I::FullPower, I::Power, I::LargePower, I::Power}};
    const auto tier = character == 2 ? (power >= 130) + (power >= 225) + (power >= 320) + (power >= 400)
                                     : (power >= 200) + (power >= 300) + (power >= 400);
    const auto& spread = patterns[tier];
    for (std::uint32_t element = 0; element < spread.size(); ++element) {
        auto* item = world.items.spawn(spread[element]);
        if (!item) break;
        item->position = player.position;
        const auto degree_offset = integer((element - 3u) * 12u);
        const auto degrees = to_binary64(add(degree_offset, binary64(base_degrees), working));
        const auto angle = to_binary64(divide(multiply(binary64(degrees), pi, working), degrees_180, working));

        item->launch(angle, fp::bits(8.0));
    }
}

void BattleActions::dropRings(Position origin, U count, ItemKind outer, ItemKind center, ItemReward reward) {
    constexpr PreciseMath math{battleBits};
    if (binary_float::compare(math.integer(0), math.load(origin.x)) > 0)
        origin.x = 0;
    else if (binary_float::compare(math.load(origin.x), math.constant(384.0)) > 0)
        origin.x = fp::bits(384.0);
    for (U ring = 0; ring < count; ++ring) {
        const auto random = world.random.real_number(fp::bits(6283.0), battlePrecision);
        const auto base = math.store(math.mul(random, math.constant(0.001)));
        for (U element = 0; element < 20; ++element) {
            auto* item = world.items.spawn(outer, reward);
            if (!item) break;
            item->position = origin;
            const auto part = math.mul(math.integer(element), math.constant(angle::pi));
            const auto direction =
                math.store(math.add(math.div(math.add(part, part), math.constant(20.0)), math.load(base)));
            const auto speed = math.store(math.div(math.integer(ring * 12u + 48u), math.constant(20.0)));
            item->launch(direction, speed);
        }
    }
    if (auto* item = world.items.spawn(center, reward)) {
        item->position = origin;
        item->launch(0, 0);
    }
}
}
