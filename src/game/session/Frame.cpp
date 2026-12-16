#include "resources/SoundEffects.hpp"
#include "simulation/BattleStep.hpp"
#include "game/input/Bindings.hpp"
#include "simulation/math/FloatBits.hpp"
#include "game/session/Session.hpp"
#include "presentation/render/Footer.hpp"

namespace kaikeidou {
void GameSession::play_effects() {
    const auto& requests = world_.projectiles.sounds;
    if (host_.silent || requests.pending.none()) return;
    for (const auto& effect : effectSounds)
        if (requests.contains(effect.cue)) host_.playEffect(effect.cue);
}

bool GameSession::simulate() {
    auto& w = world_;
    const auto& options = w.savedata.options;
    const auto cursor = w.replay.cursor;
    AnalogMotion* motion = nullptr;
    if (playing()) {
        const auto buttons = tape_.inputs[cursor];
        w.input = {buttons, buttons};
        if (nextMotion_ < tape_.motion.size() && tape_.motion[nextMotion_].cursor == cursor) {
            const auto& point = tape_.motion[nextMotion_++];
            motion = &input_.motion;
            motion->mode = AnalogMotion::Mode::Absolute;
            motion->targetX = point.x;
            motion->targetY = point.y;
        }
    } else {
        w.input = w.controls.battle();
        if (input_.touchEnabled) motion = &input_.motion;
    }
    stepBattle(w, host_, {options.matchless, options.backgrounds}, motion);
    if (!playing()) {
        tape_.inputs[cursor] = static_cast<std::uint8_t>(w.input.recorded);
        if (motion && motion->moved) {
            tape_.motion.push_back(
                {cursor, float(fp::real(motion->applied.x)), float(fp::real(motion->applied.y))});
        }
    }
    ++w.replay.cursor;
    ++w.stage.frame;
    if (!w.stage.running() && training() && w.stage.defeated()) showTrainingRetry();
    return after_frame();
}

bool GameSession::step() {
    if (!host_.skip_pixels) host_.render_queue.begin_frame();
    const bool replayFrame = playing() && world_.stage.running();
    world_.controls.sample(replayFrame ? (input_.down(Control::Pause) ? controlBit(Control::Pause) : 0)
                                       : input_.actions());
    world_.projectiles.sounds.pending.reset();
    if (world_.screen == Screen::Battle) {
        if (!world_.stage.running()) {
            if (!update_pause()) return false;
        } else {
            const bool pause = world_.controls.pressed(Control::Pause);
            if (pause || (playing() && complete()))
                enter_pause(!pause);
            else if (!simulate())
                return false;
        }
    } else
        run_ending();
    play_effects();
    if (!host_.skip_pixels) drawAttribution(host_.render_queue);
    host_.finish_frame();
    return true;
}
}
