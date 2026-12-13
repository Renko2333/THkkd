#include "Settings.hpp"
#include <algorithm>
#include <fstream>

namespace desktop {
Settings::Settings(std::filesystem::path file) : file_(std::move(file)) {
    for (std::size_t i = 0; i < values_.size(); ++i) values_[i] = options[i].initial;
    values_[static_cast<unsigned>(Option::touch)] = 0;
    std::ifstream in(file_);
    std::string key;
    int value;
    while (in >> key >> value) {
        for (std::size_t i = 0; i < values_.size(); ++i) {
            const auto& spec = options[i];
            if (key == spec.id && spec.stored && value >= spec.minimum && value <= spec.maximum) values_[i] = value;
        }
    }
}

void Settings::adjust(Option id, int direction) {
    const auto i = static_cast<unsigned>(id);
    const auto& spec = options[i];
    int& value = values_[i];
    if (id == Option::gain) value = std::clamp(value + 5 * direction, spec.minimum, spec.maximum);
    else {
        value += direction;
        if (value > spec.maximum) value = spec.minimum;
        if (value < spec.minimum) value = spec.maximum;
    }
    dirty_ = true;
}

thkkd::GameOptions Settings::game() const {
    auto flag = [this](Option id) { return (*this)[id] != 0; };
    return {flag(Option::smooth), flag(Option::hitbox), flag(Option::music),
            {flag(Option::touch), (*this)[Option::mode], flag(Option::holdFire), flag(Option::slowToggle),
             flag(Option::doubleTapBomb), (*this)[Option::gain]}};
}

bool Settings::save() {
    if (!dirty_) return true;
    auto temp = file_;
    temp += ".tmp";
    std::ofstream out(temp);
    for (std::size_t i = 0; i < values_.size(); ++i)
        if (options[i].stored) out << options[i].id << ' ' << values_[i] << '\n';
    out.close();
    if (!out) return false;
    std::error_code ec;
    std::filesystem::rename(temp, file_, ec);
    dirty_ = bool(ec);
    return !ec;
}
}
