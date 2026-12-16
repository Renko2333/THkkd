#pragma once
#include <array>
#include <string_view>

namespace kaikeidou::nameEntry {
enum class Action { Character, Backspace, Accept };

struct Key {
    std::string_view text;
    Action action;
    int x, y;
};

inline constexpr std::string_view letters =
    "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz!\"#$_&'()*+,-./0123456789:;<=>?@";
constexpr int columns = 13, left = 53, top = 240, pitch = 28;
constexpr int backspace = int(letters.size()), accept = backspace + 1;
constexpr int lastRow = backspace / columns;

inline constexpr auto keys = [] {
    std::array<Key, accept + 1> grid{};
    for (int i = 0; i < backspace; ++i)
        grid[i] = {letters.substr(i, 1), Action::Character, left + i % columns * pitch, top + i / columns * pitch};
    grid[backspace] = {"BS", Action::Backspace, 288, top + lastRow * pitch};
    grid[accept] = {"OK", Action::Accept, 357, top + lastRow * pitch};
    return grid;
}();

constexpr int move(int current, int delta, bool vertical) {
    constexpr int count = int(keys.size());
    if (!vertical) return (current + count + delta) % count;
    const auto& key = keys[current];
    constexpr int rows = lastRow + 1;
    const int row = ((key.y - top) / pitch + rows + delta) % rows;
    const int column = (key.x - left + pitch / 2) / pitch;
    const int next = row * columns + column;
    if (next < backspace) return next;
    return key.x - keys[backspace].x < keys[accept].x - key.x ? backspace : accept;
}
}
