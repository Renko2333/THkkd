#pragma once
#include "game/session/GameHost.hpp"
#include "presentation/render/StageSprites.hpp"
#include <charconv>
#include <string_view>

namespace kaikeidou {
class BattleHud {
    const GameState& world;
    const GameAssets& assets;
    GameHost& host;
    RenderQueue& queue;
    static constexpr unsigned white = 0xf0f0f0;

    void text(int x, int y, std::string_view value, unsigned size, unsigned color = white,
              unsigned edge = 0) const {
        queue.draw_string(x, y, value.data(), value.size(), color, assets.fonts[size], edge, 0);
    }
    void center(int x, int y, std::string_view value, unsigned font, unsigned color) const {
        const auto width = static_cast<int>(host.text_width(assets.fonts[font], value));
        text(x - width / 2, y, value, font, color);
    }
    void score(int y, unsigned points) const {
        char digits[9];
        for (int i = 8; i >= 0; --i) {
            digits[i] = static_cast<char>('0' + points % 10);
            points /= 10;
        }
        text(506, y, {digits, sizeof digits}, 6);
    }
    unsigned highScore() const {
        const auto difficulty = world.lifecycle.difficulty;
        const auto loadout = world.lifecycle.character * 3 + world.options_context.weapon;
        const auto& records = world.savedata;
        return difficulty == 5 ? records.extra_scores[loadout * 40 + world.boss_phase.spell_index - 153]
                               : records.scores[difficulty * 9 + loadout];
    }

    void rank() const {
        struct Label {
            std::string_view name;
            int x;
            unsigned fill, edge;
        };
        static constexpr Label labels[]{{"EASY", 505, white, 0x20c420},  {"NORMAL", 490, white, 0x208080},
                                        {"HARD", 505, white, 0x2020c4},  {"LUNATIC", 485, white, 0x8c208c},
                                        {"EXTRA", 500, 0x101010, white}, {"OMNIVERSE", 470, white, 0x202020}};
        const auto& label = labels[world.lifecycle.difficulty];
        text(label.x, 13, label.name, 8, label.fill, label.edge);
    }

    void sidePanel() const {
        const auto& player = world.player;
        score(59, player.score);
        score(38, std::max(player.score, highScore()));
        for (int i = 0; i < static_cast<int>(player.lives); ++i)
            queue.draw_graph(508 + i * 12, 98, assets.lifeStar, 1);
        for (int i = 0; i < static_cast<int>(player.bombs); ++i)
            queue.draw_graph(508 + i * 12, 130, assets.bombStar, 1);
        const char whole[]{static_cast<char>('0' + player.power / 100), '.'};
        const char fraction[]{static_cast<char>('0' + player.power / 10 % 10),
                              static_cast<char>('0' + player.power % 10)};
        text(508, 157, {whole, 2}, 6);
        text(530, 160, {fraction, 2}, 7);
        char graze[12];
        const auto end = std::to_chars(graze, graze + sizeof graze, player.graze).ptr;
        text(508, 190, {graze, static_cast<std::size_t>(end - graze)}, 6);
        rank();
        queue.draw_graph(1, 10 + player.oxygen, assets.oxygenBar[0], 1);
        queue.draw_graph(1, 10 + player.oxygen + player.hydrogen, assets.hydrogenBar[0], 1);
        queue.draw_graph(1, 74, assets.oxygenBar[1], 1);
        queue.draw_graph(1, 394 + player.oxygen, assets.hydrogenBar[1], 1);
    }

public:
    BattleHud(const GameState& state, GameHost& platform, RenderQueue& output)
        : world(state), assets(world.assets), host(platform), queue(output) {}

    void stage() const {
        const auto& title = world.title;
        if (title.active) {
            queue.set_blend(1, title.age <= 128 ? 192 : pixel(static_cast<float>(title.opacity * 0.75)));
            const auto width = pixel(static_cast<float>(title.age * title.age * 0.08));
            queue.draw_box(32, 64, 32 + width, 192, 0x101010, 1);
            queue.set_blend(1, title.opacity);
            StageSprites(queue, world.shake).draw(192, 160, 1, 0, title.graph_handle);
            queue.set_blend(0, 255);
        }
        if (world.player.clearTicks) {
            const auto ticks = world.player.clearTicks - 1;
            if (ticks >= 155)
                queue.set_blend(1, (180 - ticks) * 10);
            else if (ticks <= 25)
                queue.set_blend(1, ticks * 10);
            center(225, 113, "Stage Clear", 1, 0x300000);
            center(224, 112, "Stage Clear", 1, 0xcf0000);
            center(224, 166, "CLEAR BONUS", 6, 0xafafaf);
            char bonus[12];
            const auto end = std::to_chars(bonus, bonus + sizeof bonus, world.player.clearBonus).ptr;
            center(224, 191, {bonus, static_cast<std::size_t>(end - bonus)}, 6, 0xafafaf);
            queue.set_blend(0, 255);
        }
    }

    void board(double entranceX) const {
        const auto& frame = assets.boardFrame;
        queue.draw_graph(0, 0, frame[0], 0);
        queue.draw_graph(32, 0, frame[1], 0);
        queue.draw_graph(32, 464, frame[2], 0);
        queue.draw_graph(416, 0, frame[3], 0);
        sidePanel();
        auto x = entranceX;
        if (!x) {
            if (!world.boss_allocation.field_a7ea48 || !world.boss_allocation.field_a7ea58) return;
            const auto slot = world.boss_phase.boss_index;
            const auto& enemy = slot == UINT32_MAX ? world.boss_stage.enemy_prefix : world.enemies.enemies[slot];
            x = crt_sse2::real(enemy.position.x);
        }
        if (x > 0.0 && x < 384.0)
            queue.draw_rota_graph(static_cast<int>(x) + 32, 472, 1.0, 0.0, assets.enemyMarker, 1, 0);
    }
};
}
