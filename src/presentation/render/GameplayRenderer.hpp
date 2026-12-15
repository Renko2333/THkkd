#pragma once

namespace kaikeidou {
class GameHost;
struct GameState;
class RenderQueue;
struct MotionTracker;

void paintGameplay(GameHost& host, const GameState& world, RenderQueue& queue, MotionTracker& motion,
                   bool highRefresh);
}
