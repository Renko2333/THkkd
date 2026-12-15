#pragma once
#include "simulation/dialogue/Script.hpp"

namespace kaikeidou {
struct GameState;
class RenderQueue;
const dialogue::Line& drawDialogue(const GameState& world, RenderQueue& queue, unsigned precision);
}
