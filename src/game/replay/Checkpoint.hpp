#pragma once
#include "game/replay/Replay.hpp"

namespace kaikeidou {
struct GameState;
namespace checkpoint {
std::size_t size();
void capture(const GameState&, GameCheckpoint&);
void restore(GameState&, const GameCheckpoint&);
bool valid(const GameCheckpoint&, const RunSpec&);
}
}
