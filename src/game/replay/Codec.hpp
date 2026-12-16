#pragma once
#include "game/replay/Replay.hpp"
#include <iosfwd>

namespace kaikeidou::replay {
inline constexpr unsigned tailSize = 62;

ReplayInfo inspect(std::istream& input, std::uint32_t length);
bool decode(const std::vector<std::uint8_t>& bytes, ReplayData& data, int requested);
bool encode(const ReplayData& data, std::vector<std::uint8_t>& out);
}
