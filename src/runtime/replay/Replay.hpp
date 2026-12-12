#pragma once
#include "runtime/input/DirectInput.hpp"
#include <fstream>
#include <string>

namespace kaikeidou {
void append_replay_extension(const std::string&, const DirectMotionState&);
void load_replay_extension(std::fstream&, DirectMotionState&);
bool replay_mode(const std::string& path, unsigned& mode);
}
