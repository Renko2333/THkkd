#pragma once
#include "runtime/menu/Settings.hpp"
#include <SDL3/SDL.h>

namespace desktop {
kaikeidou::DisplayOptions display_options(SDL_DisplayID id);
bool startup(kaikeidou::RuntimeSettings& config, const std::string& root);
bool leave_fullscreen(SDL_Window* window);
bool apply_display(SDL_Window* window, const kaikeidou::RuntimeSettings& config);
}
