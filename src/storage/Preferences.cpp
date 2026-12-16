#include "storage/Preferences.hpp"
#include "storage/AtomicWrite.hpp"
#include "game/menu/Settings.hpp"
#include "game/training/Training.hpp"
#include <algorithm>

namespace kaikeidou::preferences {
namespace fs = std::filesystem;
namespace {
constexpr const char* fields[]{"smooth",        "hitbox", "music",   "touch",      "mode", "holdFire", "slowToggle",
                               "doubleTapBomb", "gain",   "display", "resolution", "ask",  "exclusive"};
static_assert(std::size(fields) == unsigned(Setting::Count));

template <class Spec> auto settings(Spec& s) {
    return std::array{&s.difficulty,     &s.loadout.character,
                      &s.loadout.weapon, &s.stage,
                      &s.challenge,      &s.section,
                      &s.attack,         &s.lives,
                      &s.bombs,          &s.power,
                      &s.oxygen,         &s.hydrogen};
}
}
void loadControls(const std::string& root, RuntimeSettings& settings) {
#if !defined(__EMSCRIPTEN__) && !defined(__ANDROID__)
    settings[Setting::Touch] = 0;
#endif
    std::ifstream in(fs::u8path(root) / controlsFile);
    std::string key;
    int value;
    auto binds = [](auto& target, std::istream& input, auto valid) {
        KeyBindings temp{};
        for (auto it = temp.begin(); it != temp.end(); ++it) {
            if (!(input >> *it) || !valid(*it) || std::find(temp.begin(), it, *it) != it) return;
        }
        target = temp;
    };
    while (in >> key) {
        if (key == "keyboard")
            binds(settings.keyboard, in, [](unsigned n) { return !RuntimeSettings::key_name(n).empty(); });
        else if (key == "gamepad")
            binds(settings.pad, in, [](unsigned n) { return !RuntimeSettings::button_name(n).empty(); });
        else if (in >> value) {
            for (unsigned i = 0; i < settings.values.size(); ++i) {
                if (key != fields[i]) continue;
                auto option = Setting(i);
                if (option == Setting::Gain ? value >= 100 && value <= 300
                    : (option == Setting::Resolution || option == Setting::ExclusiveSize)
                        ? (value >> 16) >= 640 && (value & 65535) >= 480
                        : value >= 0 && value <= ((option == Setting::Mode || option == Setting::Display) ? 2 : 1))
                    settings.values[i] = value;
                break;
            }
        }
    }
}

bool saveControls(const std::string& root, const RuntimeSettings& settings) {
    return storage::replaceFile(fs::u8path(root) / controlsFile, [&](std::ostream& out) {
               for (unsigned i = 0; i < settings.values.size(); ++i)
                   out << fields[i] << ' ' << settings.values[i] << '\n';
               out << "keyboard";
               for (auto key : settings.keyboard)
                   out << ' ' << key;
               out << "\ngamepad";
               for (auto key : settings.pad)
                   out << ' ' << key;
               out << '\n';
           }) == storage::WriteResult::Saved;
}

bool loadTraining(const std::string& root, RunSpec& spec) {
    RunSpec s;
    std::ifstream input(fs::u8path(root) / trainingFile);
    for (auto* field : settings(s))
        if (!(input >> *field)) return false;
    if (!valid_training(s)) return false;
    spec = s;
    return true;
}

bool saveTraining(const std::string& root, const RunSpec& spec) {
    return storage::replaceFile(fs::u8path(root) / trainingFile, [&](std::ostream& out) {
               for (auto* field : settings(spec))
                   out << *field << '\n';
           }) == storage::WriteResult::Saved;
}

bool loadLayout(const std::string& path, thkkd::TouchLayout::Positions& positions) {
    std::ifstream in(std::filesystem::u8path(path));
    std::string format;
    if (!(in >> format) || format != "keys") return false;
    thkkd::TouchLayout::Positions saved;
    for (auto& anchor : saved) {
        if (!(in >> anchor.across >> anchor.along) ||
            !(anchor.across >= 0 && anchor.across <= 1 && anchor.along >= 0 && anchor.along <= 1))
            return false;
    }
    positions = saved;
    return true;
}

bool saveLayout(const std::string& path, const thkkd::TouchLayout::Positions& positions) {
    return storage::replaceFile(fs::u8path(path), [&](std::ostream& out) {
               out << "keys\n";
               for (const auto& p : positions)
                   out << p.across << ' ' << p.along << '\n';
           }) == storage::WriteResult::Saved;
}
}
