#include "presentation/audio/TrackNames.hpp"
#include "presentation/render/GameplayRenderer.hpp"
#include "presentation/render/Background.hpp"
#include "game/session/GameHost.hpp"
#include "presentation/render/StageSprites.hpp"
#include "presentation/render/Projectiles.hpp"
#include "presentation/render/StageEffects.hpp"
#include "presentation/render/Player.hpp"
#include "presentation/render/PlayerShots.hpp"
#include "presentation/render/Bombs.hpp"
#include "presentation/hud/BattleHud.hpp"
#include "core/shared/MusicPresentation.hpp"
#include "presentation/dialogue/Dialogue.hpp"
#include <array>
#include <cmath>
#include <cstring>

namespace kaikeidou {

inline void drawItems(const GameState& world, RenderQueue& q, MotionTracker& motion, bool continuous) {
    const double shake_x = crt_sse2::real(world.shake.x);
    const double shake_y = crt_sse2::real(world.shake.y);
    for (std::uint32_t i = 0; i < 100u; ++i) {
        const auto& item = world.items.items[i];
        if (item.active != 1u) {
            motion.items[i].valid = 0;
            continue;
        }
        const std::uint32_t type = item.kind;
        const double ix = crt_sse2::real(item.position.x);
        const double iy = crt_sse2::real(item.position.y);
        const auto [dx, dy] = MotionTracker::step_coord(motion.items[i], ix, iy, i, type, continuous);
        q.set_motion(dx, dy);
        const std::uint32_t gr = world.assets.items[type];
        q.draw_rota_graph_f(static_cast<float>(ix + 32.0 + shake_x), static_cast<float>(iy + 16.0 + shake_y), 1.0,
                            0.0, gr, 1, 0);
    }
    q.clear_motion();
}

inline void drawEnemies(const GameState& world, RenderQueue& queue, MotionTracker& motion, bool continuous) {
    const StageSprites sprites(queue, world.shake);
    for (unsigned i = 0; i < world.enemies.enemies.size(); ++i) {
        const auto& enemy = world.enemies.enemies[i];
        auto& previous = motion.enemies[i];
        if (enemy.active != 1) {
            previous.valid = 0;
            continue;
        }
        const auto [dx, dy] =
            MotionTracker::step_coord(previous, crt_sse2::real(enemy.position.x), crt_sse2::real(enemy.position.y),
                                      enemy.id, enemy.kind, continuous);
        queue.set_motion(dx, dy);
        if (enemy.kind >= 100 || enemy.kind < 10)
            drawEnemy(sprites, world.assets, enemy, enemy.kind >= 100 ? enemy.kind - 100 : enemy.kind);
        else
            drawBoss(sprites, world, enemy, enemy.kind - 10);
    }
    queue.clear_motion();
}

inline void drawMusicBanner(GameHost& host, const GameState& world, RenderQueue& q, const dialogue::Line& line) {
    const auto draw = [&](const MusicBanner& banner) {
        const auto font = world.assets.fonts[11];
        const auto label = musicBanners[banner.track];
        const auto width = host.text_width(font, label);
        const auto x = static_cast<int>(crt_sse2::real(banner.x)) + 32 - static_cast<int>(width);
        q.draw_string(x + 1, 447, label.data(), label.size(), 0, font, 0, 0);
        q.draw_string(x, 446, label.data(), label.size(), 0xf0f0f0, font, 0, 0);
    };
    if (line.music && !world.dialogue.fields.elapsed && !world.stage.scene &&
        line.music != world.music.current_track) {
        MusicBanner banner;
        announce_music(banner, line.music);
        draw(banner);
    } else if (world.music.banner.ticks)
        draw(world.music.banner);
}

void paintGameplay(GameHost& host, const GameState& world, RenderQueue& q, MotionTracker& motion,
                   bool high_refresh) {
    const bool continuous = high_refresh && motion.has_prev_frame && world.stage.scene == 0u &&
                            motion.prev_scene == 0u && motion.prev_stage == world.stage.index;

    const std::uint8_t tint = static_cast<std::uint8_t>(world.stage.flash);
    if (tint != 255u) q.set_bright(tint, tint, tint);

    StageBackground(world, q).paint();

    if (!(world.stage.scene == 1u && world.stage.practice == 0u)) {
        if (tint != 255u) q.set_bright(tint, tint, tint);
        drawRearEffects(world, q);
        ShotPainter(world, q).paint(host);
        drawItems(world, q, motion, continuous);

        drawEnemies(world, q, motion, continuous);
        if (tint != 255u) q.set_bright(254, 254, 254);
        drawBombs(world, q);

        const double px = crt_sse2::real(world.player.position.x);
        const double py = crt_sse2::real(world.player.position.y);
        const auto [pdx, pdy] = MotionTracker::step_coord(motion.player, px, py, world.stage.character,
                                                          world.options_context.weapon, continuous);
        q.set_motion(pdx, pdy);
        drawPlayer(world, q);
        q.clear_motion();

        if (tint != 255u) q.set_bright(tint, tint, tint);
        drawProjectiles(world, q, motion, continuous);
        drawFrontEffects(world, q);
        if (tint != 255u) q.set_bright(254, 254, 254);

        if (host.input_count(world.savedata.bindings[6]) > 0 ||
            (host.always_hitbox && !world.stage.scene && world.player.state != 1)) {
            const double sx = crt_sse2::real(world.shake.x);
            const double sy = crt_sse2::real(world.shake.y);
            q.set_motion(pdx, pdy);
            q.draw_rota_graph_f(static_cast<float>(px + 32.0 + sx), static_cast<float>(py + 16.0 + sy), 1.0, 0.0,
                                world.assets.focusRing, 1, 0);
            q.clear_motion();
        }
    }

    if (tint != 255u) q.set_bright(254, 254, 254);
    const auto& line = world.dialogue.fields.line ? drawDialogue(world, q, 24) : dialogue::empty;
    drawMusicBanner(host, world, q, line);
    const BattleHud hud(world, host, q);
    hud.boss();
    drawBombName(world, q);
    hud.stage();
    hud.board(dialogue::entrance(line.event).x);

    q.header.fps_shown = 1;

    const std::int32_t flash = static_cast<std::int32_t>(world.runtime.ending.fade);
    if (flash >= 1) {
        q.set_blend(3, flash);
        q.draw_box(0, 0, 640, 480, 0xffffffu, 1);
        q.set_blend(0, 255);
    }

    motion.has_prev_frame = true;
    motion.prev_scene = world.stage.scene;
    motion.prev_stage = world.stage.index;
}

}
