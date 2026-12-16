#pragma once
#include "game/input/Bindings.hpp"
#include <array>
#include <cstdint>
#include <string>
#include <vector>

namespace kaikeidou {
enum class HostAction : unsigned {
    None,
    Assets,
    ImportReplay,
    ImportSaves,
    ExportSaves,
    ExportReplay,
    EditLayout,
    ApplyDisplay
};
enum class Setting : unsigned {
    Smooth,
    Hitbox,
    Music,
    Touch,
    Mode,
    Hold,
    Toggle,
    DoubleTap,
    Gain,
    Display,
    Resolution,
    Ask,
    ExclusiveSize,
    Count
};
struct RuntimeSettings {
    KeyBindings keyboard = defaultKeys, pad = defaultButtons;
    using Values = std::array<int, unsigned(Setting::Count)>;
    Values values{1, 0, 1, 1, 1, 0, 1, 0, 100, 0, (960 << 16) | 720, 1, 0};
    int operator[](Setting key) const { return values[unsigned(key)]; }
    int& operator[](Setting key) { return values[unsigned(key)]; }
    Setting size_key() const {
        return (*this)[Setting::Display] == 2 ? Setting::ExclusiveSize : Setting::Resolution;
    }
    int resolution() const { return (*this)[size_key()]; }
    int& resolution() { return (*this)[size_key()]; }
    void load(const std::string& root);
    bool save(const std::string& root) const;
    static std::string key_name(unsigned code);
    static std::string button_name(unsigned code);
};
class InputMap {
public:
    void configure(const RuntimeSettings&);
    void apply(std::array<std::uint8_t, 256>& raw, unsigned& gamepad) const {
        if (count_) {
            std::uint8_t values[defaultKeys.size()];
            for (unsigned i = 0; i < count_; ++i)
                values[i] = raw[source_[i]];
            for (unsigned i = 0; i < count_; ++i)
                raw[dest_[i]] = values[i];
        }
        if (gamepad && customPad_) {
            unsigned mapped = 0;
            for (unsigned i = 0; gamepad; ++i, gamepad >>= 1)
                if (gamepad & 1u) mapped |= pad_[i];
            gamepad = mapped;
        }
    }

private:
    std::array<std::uint8_t, defaultKeys.size()> source_{}, dest_{};
    std::array<unsigned, 32> pad_{};
    unsigned count_ = 0;
    bool customPad_ = false;
};

struct DisplaySize {
    int width, height;
    int key() const { return (width << 16) | height; }
};
struct DisplayOptions {
    std::vector<DisplaySize> windowed, exclusive;
    bool windows = false, desktop = false;
    void select(RuntimeSettings& settings) const;
};
}
