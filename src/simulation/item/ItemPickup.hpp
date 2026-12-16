// 恢复完整 0x0065a180..0x0065a928 道具拾取，按槽序奖励后清空，再统一结算资源。
#pragma once
#include "simulation/effects/Sound.hpp"
#include "simulation/stages/StageState.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/player/PlayerState.hpp"
#include "simulation/item/ItemPool.hpp"
#include "simulation/player/PlayerOptions.hpp"
#include "simulation/math/Random.hpp"

namespace kaikeidou {
namespace item_pickup_detail {

inline double real(std::uint64_t bits) {
    double result;
    std::memcpy(&result, &bits, 8);
    return result;
}
inline std::uint32_t power_level(std::uint32_t power, unsigned precision) {
    using namespace binary_float;
    const auto value = binary64(to_binary64(multiply(integer(power), binary64(0x3f847ae147ae147bull), precision)));
    auto result = truncate(value);
    if (value.negative && value.mantissa &&
        (value.exponent < 0 ||
         (value.exponent < 63 && (value.mantissa & ((std::uint64_t(1) << (63 - value.exponent)) - 1)))))
        --result;
    return result;
}
inline std::uint32_t select(std::uint32_t character, std::uint32_t first, std::uint32_t second,
                            std::uint32_t third) {
    return character == 1 ? second : (character == 2 ? third : first);
}
}
inline void update_item_pickup(ItemPool& pool, PlayerState& player, OptionsPool& options, StageState& stage,
                               std::uint32_t weapon, std::uint64_t& bubbleRadius,
                               SoundRequests& sounds, RandomPrecision precision) {
    using namespace binary_float;
    const auto working = static_cast<unsigned>(precision);

    const auto before = item_pickup_detail::power_level(player.power, working);
    const auto add_secondary = [&](std::uint64_t increment, bool clamp) {
        bubbleRadius = to_binary64(add(binary64(bubbleRadius), binary64(increment), working));
        if (clamp && item_pickup_detail::real(bubbleRadius) > 140.) bubbleRadius = 0x4061800000000000ull;
    };
    const auto score = [&](std::uint32_t increment) { player.score = player.score + increment; };
    const auto power = [&](std::uint32_t increment) { player.power = player.power + increment; };
    const auto small_secondary = [&]() {
        add_secondary(0x3ff2666666666666ull, false);
        ++stage.integers[1];
    };
    const auto large_secondary = [&]() {
        add_secondary(0x4018000000000000ull, false);
        stage.integers[3] += 3u;
    };
    for (auto& item : pool.items) {
        if (signedWord(item.active) < 1) continue;
        auto opposite_x = binary64(player.position.x);
        opposite_x.negative = !opposite_x.negative;
        const auto dx = binary64(to_binary64(add(binary64(item.position.x), opposite_x, working)));
        auto opposite_y = binary64(player.position.y);
        opposite_y.negative = !opposite_y.negative;
        const auto dy = binary64(to_binary64(add(binary64(item.position.y), opposite_y, working)));
        const auto distance_squared = add(multiply(dx, dx, working), multiply(dy, dy, working), working);
        if (distance_squared.mantissa && distance_squared.exponent >= 8) continue;
        const auto reward = item.reward;
        switch (item.kind) {
        case 0:
            if (reward == 0)
                power(5);
            else if (reward == 3) {
                score(10);
                small_secondary();
            } else if (reward == 2) {
                power(5);
                add_secondary(0x3ff0000000000000ull, true);
            } else {
                score(10);
                add_secondary(0x3ff0000000000000ull, true);
            }
            break;
        case 1:
            if (reward == 0)
                power(100);
            else if (reward == 3) {
                score(10);
                add_secondary(0x4008000000000000ull, false);
                stage.integers[1] += 3u;
            } else if (reward == 2) {
                power(100);
                add_secondary(0x4018000000000000ull, true);
            } else {
                score(10);
                add_secondary(0x4018000000000000ull, true);
            }
            break;
        case 2:
            if (reward == 0)
                power(400);
            else {
                score(10);
                add_secondary(0x4028000000000000ull, true);
            }
            break;
        case 3:
            if (reward == 0)
                score(100u + player.oxygen * 10u);
            else {
                if (reward == 3)
                    small_secondary();
                else
                    add_secondary(0x3ff0000000000000ull, true);
                score(10);
            }
            break;
        case 4:
            if (reward == 0)
                player.hydrogen = player.hydrogen + item_pickup_detail::select(stage.character, 1, 2, 1);
            else if (reward == 3)
                small_secondary();
            else
                add_secondary(0x3ff0000000000000ull, true);
            score(10);
            break;
        case 5:
            if (reward == 0) {
                player.hydrogen = player.hydrogen + item_pickup_detail::select(stage.character, 12, 24, 12);
                score(100);
            } else {
                if (reward == 3)
                    large_secondary();
                else
                    add_secondary(0x4010000000000000ull, true);
                score(10);
            }
            break;
        case 6:
            if (reward == 0) {
                player.oxygen = player.oxygen + item_pickup_detail::select(stage.character, 2, 1, 1);
                score(100);
            } else {
                score(10);
                add_secondary(0x4010000000000000ull, true);
            }
            break;
        case 7:
            if (reward == 0) {
                player.oxygen = player.oxygen + item_pickup_detail::select(stage.character, 4, 2, 2);
                score(1000);
            } else {
                if (reward == 3)
                    large_secondary();
                else
                    add_secondary(0x4028000000000000ull, true);
                score(10);
            }
            break;
        default: break;
        }
        item.active = 0;
    }
    if (signedWord(player.power) > 400) player.power = 400;
    const auto after = item_pickup_detail::power_level(player.power, working);
    if (signedWord(after - before) > 0) {
        reset_player_options(options, player, {stage.character, weapon}, before, after);
        sounds.raise(SoundCue::PowerUp);
    }
    if (signedWord(player.hydrogen) >= 384) {
        player.hydrogen = player.hydrogen - (384u - player.startingHydrogen);
        if (signedWord(player.bombs) < 8) {
            player.bombs = player.bombs + 1u;
            sounds.raise(SoundCue::Hydrogen);
        }
    }
    if (signedWord(player.oxygen) >= 64) {
        player.oxygen = player.oxygen - 64u;
        if (signedWord(player.lives) < 8) {
            player.lives = player.lives + 1u;
            sounds.raise(SoundCue::Oxygen);
        }
    }
    if (signedWord(player.score) > 999999999 || signedWord(player.score) < 0) player.score = 999999999;
}
}
