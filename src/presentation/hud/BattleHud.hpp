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
        return difficulty == 5 ? records.extra_scores[omniRecordIndex(loadout, world.boss_phase.spell_index)]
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

    void right(int x, int y, std::string_view value, unsigned font, unsigned color) const {
        const auto width = static_cast<int>(host.text_width(assets.fonts[font], value));
        text(x + 32 - width, y + 16, value, font, color);
    }
    void spellResult() const {
        const auto& phase = world.boss_phase;
        const auto remaining = phase.result_timer;
        if (!remaining) return;
        const auto height = remaining <= 24 ? static_cast<float>(remaining / 3.0) : 8.0f;
        const StageSprites sprites(queue, world.shake);
        const float x1 = static_cast<float>(32.0 + sprites.horizontal);
        const float x2 = static_cast<float>(416.0 + sprites.horizontal);
        const float y1 = static_cast<float>(128.0f - height + 16.0f + sprites.vertical);
        const float y2 = static_cast<float>(128.0f + height + 16.0f + sprites.vertical);
        if (remaining >= 135) queue.set_blend(1, (160 - remaining) * 10);
        queue.draw_modi_graph_f(x1, y1, x2, y1, x2, y2, x1, y2, assets.spellResult[phase.result], 1);
        if (phase.result) {
            if (remaining <= 24) queue.set_blend(1, remaining * 10);
            char value[12];
            const auto end = std::to_chars(value, value + sizeof value, phase.bonus).ptr;
            center(224, 166, {value, static_cast<std::size_t>(end - value)}, 6, 0xffc480);
        }
        if (remaining >= 135 || (remaining <= 24 && phase.result)) queue.set_blend(0, 255);
    }
    void fadeNearPlayer() const {
        const auto y = crt_sse2::real(world.player.position.y);
        if (y < 96.0)
            queue.set_blend(1, pixel(static_cast<float>(static_cast<float>(y * 255.0) / 96.0)));
        else
            queue.set_blend(0, 255);
    }
    void spell() const {
        const auto& phase = world.boss_phase;
        const auto& display = world.boss_presentation;
        const auto& panel = display.spell_panel_reals;
        const auto x = crt_sse2::real(panel[0]), y = crt_sse2::real(panel[1]);
        if (display.portraitVisible) {
            const auto& boss = world.boss_allocation;
            auto left = crt_sse2::real(panel[2]);
            auto top = 224.0;
            switch (boss.kind) {
            case 4: left -= 70; break;
            case 5: left -= 100; break;
            case 7:
                left -= 35;
                top = 174;
                break;
            }
            queue.set_blend(1, pixel(crt_sse2::real(panel[3])));
            StageSprites(queue, world.shake).draw(left, top, 1, 0, assets.bossPortraits[boss.kind][0]);
        }
        fadeNearPlayer();
        const std::string_view name(reinterpret_cast<const char*>(world.boss_stage.spell_name.data()));
        right(pixel(static_cast<float>(x + 1)), pixel(static_cast<float>(y + 1)), name, 11, 0);
        right(pixel(x), pixel(y), name, 11, white);
        const int baseline = pixel(static_cast<float>(y + 20));
        constexpr unsigned gold = 0xffdca0;
        right(pixel(static_cast<float>(x - 42)), baseline, "History", 12, gold);
        const auto& stats =
            spellRecord(world.savedata, world.lifecycle.character * 3 + world.options_context.weapon,
                        phase.spell_index, world.lifecycle.difficulty == 5);
        char history[12];
        auto end = std::to_chars(history, history + sizeof history, std::min(999u, stats.captures)).ptr;
        *end++ = '/';
        end = std::to_chars(end, history + sizeof history, std::min(999u, stats.attempts)).ptr;
        right(pixel(static_cast<float>(x - 5)), baseline, {history, static_cast<std::size_t>(end - history)}, 12,
              white);
        right(pixel(static_cast<float>(x - 126)), baseline, "Bonus", 12, gold);
        const auto bonusX = pixel(static_cast<float>(x - 84));
        if (phase.hit_flag || phase.bomb_flag)
            right(bonusX, baseline, "Failed ", 12, white);
        else {
            char value[12];
            end = std::to_chars(value, value + sizeof value, phase.bonus).ptr;
            right(bonusX, baseline, {value, static_cast<std::size_t>(end - value)}, 12, white);
        }
    }

    void countdown() const {
        const int seconds = static_cast<int>(world.protection.secondsRemaining);
        const int ticks = static_cast<int>(world.boss_presentation.frameInSecond);
        const int whole = std::clamp(seconds, 0, 99);
        const int fraction = seconds < 0 ? 0 : seconds >= 100 ? 99 : (59 - ticks) * 166 / 100;
        const unsigned ink = seconds >= 10 ? 0xffffff : 0xf00000;
        const char integer[]{static_cast<char>('0' + whole / 10), static_cast<char>('0' + whole % 10), '.'};
        const char decimal[]{static_cast<char>('0' + fraction / 10), static_cast<char>('0' + fraction % 10)};
        right(370, 0, {integer, 3}, 9, ink);
        right(384, 4, {decimal, 2}, 10, ink);
    }

public:
    void boss() const {
        spellResult();
        if (!world.lifecycle.boss_state) return;
        if (world.lifecycle.boss_state == 2) spell();
        fadeNearPlayer();
        const auto slot = world.boss_phase.boss_index;
        const auto& enemy = slot == UINT32_MAX ? world.boss_stage.enemy_prefix : world.enemies.enemies[slot];
        const auto width = enemy.maxHp ? pixel(static_cast<float>(static_cast<double>(static_cast<int>(enemy.hp)) /
                                                                  static_cast<int>(enemy.maxHp)) *
                                               320.0f)
                                       : 2;
        queue.draw_box(40, 23, 40u + width, 25, 0xfff0f0, 1);
        queue.draw_box(40, 25, 40u + width, 26, 0, 1);
        const std::string_view name(reinterpret_cast<const char*>(world.boss_presentation.boss_name.data()));
        text(41, 27, name, 12, 0);
        text(40, 26, name, 12, 0xffff20);
        for (int i = 1; i <= static_cast<int>(world.boss_phase.spell_remaining); ++i)
            queue.draw_rota_graph(32 + 10 * (i > 5 ? i - 5 : i), i > 5 ? 49 : 41, 0.7, 0, assets.bombStar, 1, 0);
        countdown();
        queue.set_blend(0, 255);
    }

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
            if (!world.boss_allocation.active || !world.boss_allocation.showMarker) return;
            const auto slot = world.boss_phase.boss_index;
            const auto& enemy = slot == UINT32_MAX ? world.boss_stage.enemy_prefix : world.enemies.enemies[slot];
            x = crt_sse2::real(enemy.position.x);
        }
        if (x > 0.0 && x < 384.0)
            queue.draw_rota_graph(static_cast<int>(x) + 32, 472, 1.0, 0.0, assets.enemyMarker, 1, 0);
    }
};
}
