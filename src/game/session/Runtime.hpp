#pragma once
#include "game/session/SessionEvents.hpp"
#include "game/session/GameHost.hpp"
#include "game/session/Session.hpp"

namespace kaikeidou {
struct GameSession::Runtime {
    GameState world;
    GameHost host;
    SessionEvents events;

    Runtime(const std::string&, IPlatformBackend&, RenderQueue&, DirectMotionState&, const ReplayData&);
};
}
