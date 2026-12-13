#pragma once
#include "runtime/input/TouchControls.hpp"

namespace thkkd {
struct GameOptions {
    bool high_refresh, hitbox, music;
    TouchOptions touch;
    bool always_show_settings = false;
};
}
