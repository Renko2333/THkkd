#pragma once
#include "game/replay/Replay.hpp"
#include <string_view>

namespace kaikeidou::replay {
inline constexpr unsigned slotCount = 13;
std::string slotPath(unsigned slot);
int localSlot(std::string_view relative);
std::string resolve(const std::string& root, const std::string& relative);
void prepareDirectory(const std::string& root);
ReplayInfo describe(const std::string& path);
bool load(const std::string& path, ReplayData& data, int requested = -1);
std::string save(const std::string& path, const ReplayData& data);
std::vector<std::uint8_t> readValidated(const std::string& path);
}
