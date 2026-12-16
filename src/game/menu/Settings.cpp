#include "game/menu/Settings.hpp"
#include <algorithm>

namespace kaikeidou {
void DisplayOptions::select(RuntimeSettings& settings) const {
    auto& mode = settings[Setting::Display];
    if (mode == 2 && exclusive.empty()) mode = 1;
    if (!windows || mode == 1) return;
    auto& key = settings.resolution();
    const auto& sizes = mode == 2 ? exclusive : windowed;
    if (std::none_of(sizes.begin(), sizes.end(), [key](auto item) { return item.key() == key; }))
        key = sizes.back().key();
}

std::string RuntimeSettings::key_name(unsigned c) {
    if (c >= 2 && c <= 11) return {"1234567890"[c - 2]};
    if (c >= 16 && c <= 25) return {"QWERTYUIOP"[c - 16]};
    if (c >= 30 && c <= 38) return {"ASDFGHJKL"[c - 30]};
    if (c >= 44 && c <= 50) return {"ZXCVBNM"[c - 44]};
    switch (c) {
    case 1: return "Esc";
    case 12: return "-";
    case 13: return "=";
    case 14: return "Backspace";
    case 15: return "Tab";
    case 28: return "Enter";
    case 29: return "Ctrl";
    case 42: return "Shift";
    case 57: return "Space";
    case 200: return "↑";
    case 203: return "←";
    case 205: return "→";
    case 208: return "↓";
    default: return {};
    }
}
std::string RuntimeSettings::button_name(unsigned c) {
    constexpr const char* names[]{"A",  "B", "LB / LT", "Start", "↑",    "↓",  "←", "→",
                                  "RB", "Y", "X",       "RT",    "Back", "L3", "R3"};
    return c < std::size(names) ? names[c] : "";
}
}
