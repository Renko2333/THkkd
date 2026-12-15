#pragma once
#include "presentation/render/NativeDisplayRuntime.hpp"
#include "GameState.hpp"
#include "core/shared/MusicPresentation.hpp"
#include "presentation/dialogue/Dialogue.hpp"
#include <array>
#include <cmath>
#include <cstring>

namespace kaikeidou {

struct EntityPrevCoord {
    double x = 0.0, y = 0.0;
    std::uint32_t id = 0;
    std::uint32_t kind = 0;
    std::uint8_t valid = 0;
};

struct MotionTracker {
    bool has_prev_frame = false;
    std::uint32_t prev_scene = 0;
    std::uint32_t prev_stage = 0;
    EntityPrevCoord player{};
    std::array<EntityPrevCoord, 3000> bullets{};
    std::array<EntityPrevCoord, 80> enemies{};
    std::array<EntityPrevCoord, 100> items{};


    static std::pair<float, float> step_coord(EntityPrevCoord& prev, double x, double y,
                                              std::uint32_t id, std::uint32_t kind,
                                              bool continuous) noexcept {
        float dx = 0.0f, dy = 0.0f;
        if (continuous && prev.valid && prev.id == id && prev.kind == kind) {
            const double diff_x = x - prev.x;
            const double diff_y = y - prev.y;
            if (std::isfinite(diff_x) && std::isfinite(diff_y) &&
                std::abs(diff_x) < 48.0 && std::abs(diff_y) < 48.0) {
                dx = static_cast<float>(diff_x);
                dy = static_cast<float>(diff_y);
            }
        }
        prev.x = x;
        prev.y = y;
        prev.id = id;
        prev.kind = kind;
        prev.valid = 1;
        return {dx, dy};
    }

    void reset() noexcept {
        has_prev_frame = false;
        player = {};
        bullets.fill({});
        enemies.fill({});
        items.fill({});
    }
};

inline void native_draw_items(NativeDisplayCtx& ctx, GameState& world, RenderQueue& q,
                              MotionTracker& motion, bool continuous) {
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
        const std::uint32_t gr = static_cast<std::uint32_t>(ctx.load<4>(0xa77394u + type * 4u));
        q.draw_rota_graph_f(static_cast<float>(ix + 32.0 + shake_x),
                            static_cast<float>(iy + 16.0 + shake_y),
                            1.0, 0.0, gr, 1, 0);
    }
    q.clear_motion();
}

struct HotBulletMotionSlot {
    std::uint16_t index;
    float dx, dy;
};

inline void invoke_bullet_draw(NativeDisplayCtx& ctx, void (*fn)(NativeDisplayCtx&), std::uint32_t idx) {
    ctx.push(idx);
    ctx.push(0u);
    fn(ctx);
    ctx.pop();
}

inline void native_draw_bullets(NativeDisplayCtx& ctx, GameState& world, RenderQueue& q,
                                MotionTracker& motion, bool continuous) {
    HotBulletMotionSlot pass2[1000];
    HotBulletMotionSlot pass3[1000];
    for (std::uint32_t group = 0; group < 3u; ++group) {
        const std::uint32_t base = group * 1000u;
        const std::uint32_t end = base + 1000u;
        std::uint32_t p2_count = 0, p3_count = 0;

        q.set_blend(0, 255);
        for (std::uint32_t i = base; i < end; ++i) {
            const auto& b = world.projectiles.bullets[i];
            const std::uint32_t state = b.state;
            if (state == 0u || state > 3u) {
                motion.bullets[i].valid = 0;
                continue;
            }
            const std::uint32_t kind = b.kind;
            const std::uint32_t id = b.slot;
            const double bx = crt_sse2::real(b.position.x);
            const double by = crt_sse2::real(b.position.y);
            const auto [dx, dy] = MotionTracker::step_coord(motion.bullets[i], bx, by, id, (state << 16) | kind, continuous);
            if (state == 1u) {
                const std::uint32_t blend = b.blend;
                const std::uint32_t alpha = b.opacity;
                if (blend == 0u) {
                    q.set_motion(dx, dy);
                    invoke_bullet_draw(ctx, &native_display_6168a0, i);
                } else if (blend == 2u && alpha == 255u) {
                    pass2[p2_count++] = {static_cast<std::uint16_t>(i), dx, dy};
                } else {
                    pass3[p3_count++] = {static_cast<std::uint16_t>(i), dx, dy};
                }
            } else {
                pass3[p3_count++] = {static_cast<std::uint16_t>(i), dx, dy};
            }
        }

        if (p2_count > 0u) {
            q.set_blend(2, 255);
            for (std::uint32_t k = 0; k < p2_count; ++k) {
                const auto& slot = pass2[k];
                q.set_motion(slot.dx, slot.dy);
                invoke_bullet_draw(ctx, &native_display_6168a0, slot.index);
            }
        }

        if (p3_count > 0u) {
            for (std::uint32_t k = 0; k < p3_count; ++k) {
                const auto& slot = pass3[k];
                const auto& b = world.projectiles.bullets[slot.index];
                const std::uint32_t state = b.state;
                q.set_motion(slot.dx, slot.dy);
                if (state == 1u) {
                    q.set_blend(static_cast<int>(b.blend), static_cast<int>(b.opacity));
                    invoke_bullet_draw(ctx, &native_display_6168a0, slot.index);
                } else if (state == 2u) {
                    invoke_bullet_draw(ctx, &native_display_6157a0, slot.index);
                } else if (state == 3u) {
                    invoke_bullet_draw(ctx, &native_display_614280, slot.index);
                }
            }
        }
    }
    q.clear_motion();
    q.set_blend(0, 255);
}

inline void native_draw_bullets_smooth(NativeDisplayCtx& ctx, GameState& world, RenderQueue& q,
                                       MotionTracker& motion, bool continuous) {
    native_draw_bullets(ctx, world, q, motion, continuous);
}

struct EnemyMotionBridge {
    GameState* world;
    RenderQueue* q;
    MotionTracker* motion;
    bool continuous;
    static void on_enemy(void* user, std::uint32_t idx) {
        auto* self = static_cast<EnemyMotionBridge*>(user);
        if (idx >= 80u) { self->q->clear_motion(); return; }
        const auto& e = self->world->enemies.enemies[idx];
        const double ex = crt_sse2::real(e.position.x);
        const double ey = crt_sse2::real(e.position.y);
        const auto [dx, dy] = MotionTracker::step_coord(
            self->motion->enemies[idx], ex, ey, e.id, e.kind, self->continuous);
        self->q->set_motion(dx, dy);
    }
};

inline void drawMusicBanner(NativeDisplayCtx& ctx,const GameState& world,RenderQueue& q,const dialogue::Line& line) {
    const auto draw=[&](const MusicBanner& banner){
        const auto font = world.assets.fonts[11];
        const std::string_view label(banner.text.data());
        const auto width = ctx.host_platform->invoke({MenuSceneApi::text_width_font,{font},{label},{}}).eax;
        const auto x = static_cast<int>(crt_sse2::real(banner.x))+32-static_cast<int>(width);
        q.draw_string(x+1,447,label.data(),label.size(),0,font,0,0);
        q.draw_string(x,446,label.data(),label.size(),0xf0f0f0,font,0,0);
    };
    if(line.music&&!world.dialogue.fields.elapsed&&!world.lifecycle.scene&&line.music!=world.music.current_track){
        MusicBanner banner;
        announce_music(banner,line.music);
        draw(banner);
    }else if(world.music.banner.ticks) draw(world.music.banner);
}

inline void drawBoard(NativeDisplayCtx& ctx,const GameState& world,RenderQueue& q,dialogue::Event event) {
    const auto& frame=world.assets.boardFrame;
    q.draw_graph(0,0,frame[0],0);
    q.draw_graph(32,0,frame[1],0);
    q.draw_graph(32,464,frame[2],0);
    q.draw_graph(416,0,frame[3],0);
    native_display_612b80(ctx);
    auto x=dialogue::entrance(event).x;
    if(!x){
        if(!world.boss_allocation.field_a7ea48||!world.boss_allocation.field_a7ea58)return;
        const auto slot=world.boss_phase.boss_index;
        const auto& enemy=slot==0xffffffffu?world.boss_stage.enemy_prefix:world.enemies.enemies[slot];
        x=crt_sse2::real(enemy.position.x);
    }
    if(x>0.0&&x<384.0)q.draw_rota_graph(static_cast<int>(x)+32,472,1.0,0.0,world.assets.enemyMarker,1,0);
}

inline void native_present_gameplay(NativeDisplayCtx& ctx, GameState& world, RenderQueue& q,
                                    MotionTracker& motion, bool high_refresh) {
    ctx.begin_frame();
    const bool continuous = high_refresh && motion.has_prev_frame &&
                            world.lifecycle.scene == 0u &&
                            motion.prev_scene == 0u &&
                            motion.prev_stage == world.lifecycle.stage;

    const std::uint8_t tint = static_cast<std::uint8_t>(world.gameplay.tint);
    if (tint != 255u) q.set_bright(tint, tint, tint);

    native_display_611db0(ctx);

    if (!(world.lifecycle.scene == 1u && world.lifecycle.practice == 0u)) {
        if (tint != 255u) q.set_bright(tint, tint, tint);
        native_display_6128f0(ctx);
        native_display_618c30(ctx);
        native_draw_items(ctx, world, q, motion, continuous);

        EnemyMotionBridge eb{&world, &q, &motion, continuous};
        ctx.enemy_motion_cb = &EnemyMotionBridge::on_enemy;
        ctx.enemy_motion_user = &eb;
        native_display_619b80(ctx);
        ctx.enemy_motion_cb = nullptr;
        q.clear_motion();

        // Mark inactive enemy prev slots cleanly.
        for (std::uint32_t i = 0; i < 80u; ++i) {
            if (world.enemies.enemies[i].active != 1u) motion.enemies[i].valid = 0;
        }

        if (tint != 255u) q.set_bright(254, 254, 254);
        native_display_65cd00(ctx);

        const double px = crt_sse2::real(world.player.position.x);
        const double py = crt_sse2::real(world.player.position.y);
        const auto [pdx, pdy] = MotionTracker::step_coord(
            motion.player, px, py, world.lifecycle.character, world.options_context.weapon, continuous);
        q.set_motion(pdx, pdy);
        native_display_619a80(ctx);
        q.clear_motion();

        if (tint != 255u) q.set_bright(tint, tint, tint);
        native_draw_bullets_smooth(ctx, world, q, motion, continuous);
        native_display_612480(ctx);
        if (tint != 255u) q.set_bright(254, 254, 254);

        if (ctx.host_platform) {
            const auto slow = ctx.host_platform->invoke({static_cast<MenuSceneApi>(0x656c70), {world.gameplay.slow_binding}, {}, {}}).eax;
            if (static_cast<std::int32_t>(slow) > 0) {
                const double sx = crt_sse2::real(world.shake.x);
                const double sy = crt_sse2::real(world.shake.y);
                q.set_motion(pdx, pdy);
                q.draw_rota_graph_f(static_cast<float>(px + 32.0 + sx),
                                    static_cast<float>(py + 16.0 + sy),
                                    1.0, 0.0, world.gameplay.slow_graph, 1, 0);
                q.clear_motion();
            }
        }
    }

    if (tint != 255u) q.set_bright(254, 254, 254);
    const auto& line = world.dialogue.fields.line ? drawDialogue(world,q,ctx.precision) : dialogue::empty;
    drawMusicBanner(ctx,world,q,line);
    native_display_613560(ctx);
    native_display_65cc50(ctx);
    native_display_613250(ctx);
    drawBoard(ctx,world,q,line.event);
    native_display_611ff0(ctx);

    const std::uint64_t avg = world.scene.timing.data.quad(8);
    if ((avg & 0x7fffffffffffffffull) != 0ull) q.header.fps_shown = 1;

    const std::int32_t flash = static_cast<std::int32_t>(world.runtime.ending.fade);
    if (flash >= 1) {
        q.set_blend(3, flash);
        q.draw_box(0, 0, 640, 480, 0xffffffu, 1);
        q.set_blend(0, 255);
    }

    motion.has_prev_frame = true;
    motion.prev_scene = world.lifecycle.scene;
    motion.prev_stage = world.lifecycle.stage;
}

} // namespace kaikeidou
