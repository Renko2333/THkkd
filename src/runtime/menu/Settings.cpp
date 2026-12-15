#include "runtime/menu/Settings.hpp"
#include <algorithm>
#include <filesystem>
#include <fstream>

namespace kaikeidou {
namespace {
namespace fs = std::filesystem;
constexpr const char* fields[]{"smooth","hitbox","music","touch","mode","holdFire","slowToggle","doubleTapBomb","gain","display","resolution","ask","exclusive"};
static_assert(std::size(fields) == unsigned(Setting::Count));
}
void RuntimeSettings::load(const std::string& root) {
#if !defined(__EMSCRIPTEN__) && !defined(__ANDROID__)
    (*this)[Setting::Touch] = 0;
#endif
    std::ifstream in(fs::u8path(root) / "controls.ini");
    std::string key;
    int value;
    auto binds = [](auto& target, std::istream& input, auto valid) {
        Keys temp{};
        for (auto it = temp.begin(); it != temp.end(); ++it) {
            if (!(input >> *it) || !valid(*it) || std::find(temp.begin(),it,*it) != it) return;
        }
        target = temp;
    };
    while (in >> key) {
        if (key == "keyboard") binds(keyboard, in, [](unsigned n){ return !key_name(n).empty(); });
        else if (key == "gamepad") binds(pad, in, [](unsigned n){ return !button_name(n).empty(); });
        else if (in >> value) {
            for (unsigned i = 0; i < values.size(); ++i) {
                if (key != fields[i]) continue;
                auto option = Setting(i);
                if (option == Setting::Gain ? value >= 100 && value <= 300 :
                    (option == Setting::Resolution || option == Setting::ExclusiveSize) ? (value >> 16) >= 640 && (value & 65535) >= 480 :
                    value >= 0 && value <= ((option == Setting::Mode || option == Setting::Display) ? 2 : 1))
                    values[i] = value;
            }
        }
    }
}
void DisplayOptions::select(RuntimeSettings& settings) const {
    auto& mode = settings[Setting::Display];
    if (mode == 2 && exclusive.empty()) mode = 1;
    if (!windows || mode == 1) return;
    auto& key = settings.resolution();
    const auto& sizes = mode == 2 ? exclusive : windowed;
    if (std::none_of(sizes.begin(), sizes.end(), [key](auto item) {return item.key() == key;}))
        key = sizes.back().key();
}

bool RuntimeSettings::save(const std::string& root) const {
    const auto dest = fs::u8path(root) / "controls.ini";
    auto tmp = dest;
    tmp += ".writing";
    std::ofstream out(tmp, std::ios::trunc);
    for (unsigned i = 0; i < values.size(); ++i) out << fields[i] << ' ' << values[i] << '\n';
    out << "keyboard";
    for (auto key : keyboard) out << ' ' << key;
    out << "\ngamepad";
    for (auto key : pad) out << ' ' << key;
    out << '\n';
    out.close();
    if (!out) return false;
    std::error_code ec;
    fs::rename(tmp, dest, ec);
    return !ec;
}
void InputMap::configure(const RuntimeSettings& options) {
    count_ = 0;
    customPad_ = options.pad != RuntimeSettings::buttons;
    pad_.fill(0);
    for (unsigned i=0; i<options.keyboard.size(); ++i) {
        if (options.keyboard[i] != RuntimeSettings::keys[i]) {
            source_[count_] = std::uint8_t(options.keyboard[i]);
            dest_[count_++] = std::uint8_t(RuntimeSettings::keys[i]);
        }
        pad_[options.pad[i]] = 1u << RuntimeSettings::buttons[i];
    }
}

std::string RuntimeSettings::key_name(unsigned c) {
    if (c >= 2 && c <= 11) return {"1234567890"[c - 2]};
    if (c >= 16 && c <= 25) return {"QWERTYUIOP"[c - 16]};
    if (c >= 30 && c <= 38) return {"ASDFGHJKL"[c - 30]};
    if (c >= 44 && c <= 50) return {"ZXCVBNM"[c - 44]};
    switch (c) {
        case 1:return "Esc"; case 12:return "-"; case 13:return "=";
        case 14:return "Backspace"; case 15:return "Tab"; case 28:return "Enter";
        case 29:return "Ctrl"; case 42:return "Shift"; case 57:return "Space";
        case 200:return "↑"; case 203:return "←"; case 205:return "→"; case 208:return "↓";
        default:return {};
    }
}
std::string RuntimeSettings::button_name(unsigned c) {
    constexpr const char* names[]{"A","B","LB / LT","Start","↑","↓","←","→","RB","Y","X","RT","Back","L3","R3"};
    return c < std::size(names) ? names[c] : "";
}
}
