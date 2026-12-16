#pragma once
#include "simulation/player/Power.hpp"
#include "simulation/math/FloatBits.hpp"
#include "simulation/effects/Sound.hpp"
#include "simulation/stages/StageState.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/player/PlayerState.hpp"
#include "simulation/item/ItemPool.hpp"
#include "simulation/player/PlayerOptions.hpp"
#include "simulation/math/Random.hpp"

namespace kaikeidou {
namespace item_pickup_detail {

inline std::uint32_t select(std::uint32_t character, std::uint32_t first, std::uint32_t second,
                            std::uint32_t third) {
    return character == 1 ? second : (character == 2 ? third : first);
}
}
inline void update_item_pickup(ItemPool& pool, PlayerState& player, OptionsPool& options, StageState& stage,
                               std::uint64_t& bubbleRadius, SoundRequests& sounds, RandomPrecision precision) {
    using namespace binary_float;
    const auto working = static_cast<unsigned>(precision);

    const auto initialPower = player.power;
    const auto growBubble = [&](std::uint64_t increment, bool clamp) {
        bubbleRadius = to_binary64(add(binary64(bubbleRadius), binary64(increment), working));
        if (clamp && fp::real(bubbleRadius) > 140.) bubbleRadius = fp::bits(140.0);
    };
    const auto score = [&](std::uint32_t increment) { player.score = player.score + increment; };
    const auto power = [&](std::uint32_t increment) { player.power = player.power + increment; };
    const auto smallChallengeItem = [&]() {
        growBubble(fp::bits(1.15), false);
        ++stage.integers[1];
    };
    const auto largeChallengeItem = [&]() {
        growBubble(fp::bits(6.0), false);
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
        case ItemKind::Power:
            if (reward == ItemReward::Normal)
                power(5);
            else if (reward == ItemReward::Challenge) {
                score(10);
                smallChallengeItem();
            } else if (reward == ItemReward::PowerAndBubble) {
                power(5);
                growBubble(fp::bits(1.0), true);
            } else {
                score(10);
                growBubble(fp::bits(1.0), true);
            }
            break;
        case ItemKind::LargePower:
            if (reward == ItemReward::Normal)
                power(100);
            else if (reward == ItemReward::Challenge) {
                score(10);
                growBubble(fp::bits(3.0), false);
                stage.integers[1] += 3u;
            } else if (reward == ItemReward::PowerAndBubble) {
                power(100);
                growBubble(fp::bits(6.0), true);
            } else {
                score(10);
                growBubble(fp::bits(6.0), true);
            }
            break;
        case ItemKind::FullPower:
            if (reward == ItemReward::Normal)
                power(400);
            else {
                score(10);
                growBubble(fp::bits(12.0), true);
            }
            break;
        case ItemKind::Point:
            if (reward == ItemReward::Normal)
                score(100u + player.oxygen * 10u);
            else {
                if (reward == ItemReward::Challenge)
                    smallChallengeItem();
                else
                    growBubble(fp::bits(1.0), true);
                score(10);
            }
            break;
        case ItemKind::Hydrogen:
            if (reward == ItemReward::Normal)
                player.hydrogen = player.hydrogen + item_pickup_detail::select(stage.loadout.character, 1, 2, 1);
            else if (reward == ItemReward::Challenge)
                smallChallengeItem();
            else
                growBubble(fp::bits(1.0), true);
            score(10);
            break;
        case ItemKind::LargeHydrogen:
            if (reward == ItemReward::Normal) {
                player.hydrogen = player.hydrogen + item_pickup_detail::select(stage.loadout.character, 12, 24, 12);
                score(100);
            } else {
                if (reward == ItemReward::Challenge)
                    largeChallengeItem();
                else
                    growBubble(fp::bits(4.0), true);
                score(10);
            }
            break;
        case ItemKind::Oxygen:
            if (reward == ItemReward::Normal) {
                player.oxygen = player.oxygen + item_pickup_detail::select(stage.loadout.character, 2, 1, 1);
                score(100);
            } else {
                score(10);
                growBubble(fp::bits(4.0), true);
            }
            break;
        case ItemKind::LargeOxygen:
            if (reward == ItemReward::Normal) {
                player.oxygen = player.oxygen + item_pickup_detail::select(stage.loadout.character, 4, 2, 2);
                score(1000);
            } else {
                if (reward == ItemReward::Challenge)
                    largeChallengeItem();
                else
                    growBubble(fp::bits(12.0), true);
                score(10);
            }
            break;
        default: break;
        }
        item.active = 0;
    }
    if (signedWord(player.power) > 400) player.power = 400;
    if (player.power != initialPower) {
        const auto before = powerLevel(initialPower, working);
        const auto after = powerLevel(player.power, working);
        if (signedWord(after - before) > 0) {
            reset_player_options(options, player, stage.loadout, before, after);
            sounds.raise(SoundCue::PowerUp);
        }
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
