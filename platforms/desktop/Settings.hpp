#pragma once
#include "native/application/Options.hpp"
#include <array>
#include <filesystem>

namespace desktop {
struct OptionSpec {
    const char* id;
    const char* label;
    int initial, minimum, maximum;
    bool stored;
};

#include "Options.inc"

class Settings {
public:
    explicit Settings(std::filesystem::path file);
    int operator[](Option id) const { return values_[static_cast<unsigned>(id)]; }
    void adjust(Option id, int direction);
    thkkd::GameOptions game() const;
    bool save();

private:
    std::filesystem::path file_;
    std::array<int, std::size(options)> values_{};
    bool dirty_ = false;
};
}
