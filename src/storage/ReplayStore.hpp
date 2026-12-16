#pragma once
#include "game/replay/Replay.hpp"

namespace kaikeidou::replay {
ReplayInfo describe(const std::string& path);
bool load(const std::string& path, ReplayData& data, int requested = -1);
std::string save(const std::string& path, const ReplayData& data);
std::vector<std::uint8_t> readValidated(const std::string& path);
}
