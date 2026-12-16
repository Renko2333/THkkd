#pragma once
#include "simulation/BattleActions.hpp"
#include "game/session/GameHost.hpp"

namespace kaikeidou {
class SessionEvents final : public BattleEvents {
    GameState& game;
    GameHost& host;
    const std::vector<std::uint8_t>& samples;

public:
    SessionEvents(GameState& game, GameHost& host, const std::vector<std::uint8_t>& samples)
        : game(game), host(host), samples(samples) {}

    void movePlayer() override;
    void present() override { host.present_gameplay(); }
    void advanceMusic() override;
    void startTitle() override;
    void updateTitle() override;
    StageBackgroundServices& background() override;
    void playMusic(U track, U mode) override { host.play_track(track, mode); }
    void stopMusic() override { host.stop_sound(game.music.audio_handle); }
    void pauseBackground() override;
    void controlMovies(U mode) override;
    void changeStage(U stage) override;
    void announceSpell(SpellCard) override { pauseBackground(); }
    void recordSpell(bool timeout, bool captured) override;
    void stageCleared() override;
    void beginEnding(U character, bool continued) override;
    void returnToTitle() override;
    void drawPixel(U x, U y, U color) override { host.draw_pixel(x, y, color); }
    void drawLine(U x1, U y1, U x2, U y2, U color, U width) override {
        host.draw_line(x1, y1, x2, y2, color, width);
    }
    void drawCircle(U x, U y, U radius, U color, U fill) override { host.draw_circle(x, y, radius, color, fill); }
};
}
