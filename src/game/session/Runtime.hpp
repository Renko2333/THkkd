#pragma once
#include "game/session/GameHost.hpp"
#include "game/session/Session.hpp"
#include "core/runtime/GameplayHostContext.hpp"

namespace kaikeidou {
struct GameSession::Runtime {
    GameState world;
    GameHost host;
    GameStartEntryMemory memory;
    bool playback = false;
    GameplayFrameWorldView view;
    GameplayHostContext gameplay;

    Runtime(const std::string&, IPlatformBackend&, RenderQueue&, DirectMotionState&, const ReplayData&);
};
}
