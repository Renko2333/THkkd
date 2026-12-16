#include "simulation/BattleActions.hpp"
#include "simulation/BattleWorld.hpp"
#include "simulation/Rules.hpp"
#include "simulation/Color.hpp"
#include "simulation/effects/EffectUpdate.hpp"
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
inline void prepareItem(Item& item, std::uint32_t reward, std::uint32_t kind) {
    item.active = 1;
    item.reward = reward;
    item.kind = kind;
    item.age = 0;
    item.homing = 0;
}
inline void dropTrio(ItemPool& items, std::uint64_t x, std::uint64_t y, std::uint32_t reward, unsigned precision) {
    using namespace binary_float;
    x = fp::stored(x);
    y = fp::stored(y);
    for (std::uint32_t index = 0; index < 3; ++index) {
        const auto slot = find_free_item(items);
        if (slot == -1) continue;
        auto& item = items.items[static_cast<std::size_t>(slot)];
        item.active = 1;
        item.reward = reward;
        item.age = 0;
        item.homing = 0;
        if (!index) {
            item.kind = 7;
            item.position.x = x;
            item.position.y = offsetCoordinate(y, fp::bits(-4.0), precision);
        } else {
            item.kind = 5;
            if ((x & fp::magnitudeMask) >= fp::infinity)
                item.position.x = x;
            else {
                const auto shifted = add(integer(index * 48u), binary64(x), precision);
                item.position.x = to_binary64(add(shifted, integer(0xffffffb8u), precision));
            }
            item.position.y = offsetCoordinate(y, fp::bits(20.0), precision);
        }
        item.drift.x = 0;
        item.drift.y = 0;
        item.fallSpeed = fp::bits(-3.0);
    }
}
inline std::uint64_t clampX(std::uint64_t x) {
    if (fp::real(x) < 0.) return 0;
    return fp::real(x) > 384. ? fp::bits(384.0) : x;
}
inline void scatter(ItemPool& items, std::uint32_t count, std::uint32_t kind, std::uint32_t reward, std::uint64_t x,
                    std::uint64_t y, bool boss, Random& random, RandomPrecision precision) {
    using namespace binary_float;
    const auto working = static_cast<unsigned>(precision);
    for (std::uint32_t element = 0; signedWord(element) < signedWord(count); ++element) {
        const auto slot = find_free_item(items);
        if (slot == -1) continue;
        auto& item = items.items[static_cast<std::size_t>(slot)];
        prepareItem(item, reward, kind);
        item.position.x = fp::stored(x);
        if (fp::real(item.position.x) < 0.)
            item.position.x = 0;
        else if (fp::real(item.position.x) > 384.)
            item.position.x = fp::bits(384.0);
        item.position.y = fp::stored(y);
        std::uint64_t angle = 0, speed = 0;
        if (boss || count != 1) {
            angle = degreesToRadians(random.real_number(fp::bits(359.0), precision), working);
            auto velocity = random.real_number(boss ? fp::bits(32.0) : fp::bits(60.0), precision);
            if (boss) velocity = add(velocity, integer(48), working);
            speed = to_binary64(divide(velocity, integer(20), working));
        }
        item.drift.x = to_binary64(multiply(trig::cosine(angle), binary64(speed), working));
        item.drift.y = to_binary64(multiply(trig::sine(angle), binary64(speed), working));
        item.fallSpeed = fp::bits(-3.0);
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
    if (signedWord(kind) >= 10) {
        auto x = enemy.position.x, y = enemy.position.y;
        if (stage.index == 6 && stage.part == 3 &&
            (stage.phase<ExtraAttack>() == ExtraAttack::Light ||
             stage.phase<ExtraAttack>() == ExtraAttack::Split)) {
            x = fp::bits(192.0);
            y = fp::bits(100.0);
        } else if (stage.index == 7 && stage.part == 7) {
            if (stage.loadout.character == 1) {
                const auto& other = enemies.enemies[stage.integers[0]];
                x = other.position.x;
                y = other.position.y;
            } else {
                x = fp::bits(192.0);
                y = stage.loadout.character == 0 ? fp::bits(80.0) : fp::bits(224.0);
            }
        }
        dropTrio(items, x, y, 0, working);
        scatter(items, 20, 3, 0, x, y, true, random, precision);
        scatter(items, 10, 0, 0, x, y, true, random, precision);
    }
    if (kind == 5) {
        if (signedWord(enemy.drops) > 0)
            dropTrio(items, enemy.position.x, enemy.position.y, stage.marineBenefit() ? 1 : 0, working);
        return;
    }
    std::uint32_t item_kind;
    switch (kind) {
    case 0: item_kind = stage.marineBenefit() || signedWord(player.power) < 400 ? 0u : 4u; break;
    case 1: item_kind = 3; break;
    case 2: item_kind = 4; break;
    case 3: item_kind = 5; break;
    case 4: item_kind = 7; break;
    default: return;
    }
    scatter(items, enemy.drops, item_kind, stage.marineBenefit() ? 1 : 0, enemy.position.x, enemy.position.y, false,
            random, precision);
}
}
