#pragma once
#include "game/input/TouchLayout.hpp"
#include <string>

namespace kaikeidou {
struct RuntimeSettings;
struct RunSpec;

namespace preferences {
inline constexpr char controlsFile[] = "controls.ini";
inline constexpr char trainingFile[] = "training.ini";
inline constexpr char layoutFile[] = "touch_layout.cfg";

void loadControls(const std::string& root, RuntimeSettings& settings);
bool saveControls(const std::string& root, const RuntimeSettings& settings);
bool loadTraining(const std::string& root, RunSpec& spec);
bool saveTraining(const std::string& root, const RunSpec& spec);
bool loadLayout(const std::string& path, thkkd::TouchLayout::Positions& positions);
bool saveLayout(const std::string& path, const thkkd::TouchLayout::Positions& positions);
}
}
