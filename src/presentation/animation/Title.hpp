#pragma once
#include "simulation/math/Trigonometry.hpp"
#include "simulation/math/PreciseMath.hpp"
#include "game/session/GameHost.hpp"
#include "game/menu/TitleState.hpp"
#include "simulation/player/OptionsMotion.hpp"

namespace kaikeidou {
inline float titleCoordinate(std::uint64_t bits) {
    return static_cast<float>(crt_sse2::real(bits));
}
inline void drawTitleLetters(MenuTitleReturnContext& title, const GameAssets& assets, RenderQueue& q) {
    const PreciseMath m{24};
    q.set_blend(2, 255);
    for (unsigned i = 0; i < 5; ++i) {
        auto& r = title.objects[i];
        r.angle = m.store(m.add(m.load(r.angle), m.load(r.rotation)));
        if (r.settled == 0) {
            r.position.y = m.store(m.add(m.load(r.position.y), m.load(r.speed)));
            r.speed = m.store(m.add(m.load(r.speed), m.load(r.acceleration)));
            if (crt_sse2::real(r.speed) <= 0.) {
                r.acceleration = m.store(m.mul(m.load(r.acceleration), m.load(crt_sse2::bits(0.92))));
                r.speed = m.store(m.mul(m.load(r.speed), m.load(crt_sse2::bits(0.9))));
                if (crt_sse2::real(r.position.y) <= 100.) r.settled = 1;
            }
        }
        const auto graph = assets.menuObjects[i];
        const auto angle = m.store(m.div(trig::sine(r.angle), m.load(crt_sse2::bits(8.0))));
        const auto y = titleCoordinate(r.position.y);
        const auto x = titleCoordinate(r.position.x);
        q.draw_rota_graph_f(x, y, 1.0, crt_sse2::real(angle), graph, 0, 0);
    }
    q.set_blend(0, 255);
}
inline void drawBubbles(MenuTitleReturnContext& title, const GameAssets& assets, GameHost& host,
                        RenderQueue& q) {
    const PreciseMath m{24};
    q.set_blend(2, 160);
    for (auto& r : title.particles) {
        r.position.x = m.store(m.add(m.load(r.position.x), m.load(r.velocity.x)));
        r.position.y = m.store(m.add(m.load(r.position.y), m.load(r.velocity.y)));
        r.velocity.x = m.store(m.mul(m.load(r.velocity.x), m.load(crt_sse2::bits(0.98))));
        if (crt_sse2::real(r.position.y) < -50.) {
            r.position.y = m.store(m.add(m.load(r.position.y), m.load(crt_sse2::bits(580.0))));
            auto value = host.platform_random(20);
            r.scale = m.store(m.add(m.mul(m.integer(value), m.load(crt_sse2::bits(0.025))), m.load(crt_sse2::bits(0.3))));
            value = host.platform_random(740);
            r.position.x = m.store(m.integer(value - 50u));
            value = host.platform_random(200);
            r.velocity.x = m.store(m.sub(m.mul(m.integer(value), m.load(crt_sse2::bits(0.05))), m.load(crt_sse2::bits(5.0))));
            auto negative = m.load(r.scale);
            negative.negative = !negative.negative;
            r.velocity.y = m.store(
                m.sub(m.mul(m.mul(negative, m.load(r.scale)), m.load(crt_sse2::bits(6.0))), m.load(crt_sse2::bits(0.2))));
        }
        const auto graph = assets.backdrop(Scenery::Bubble);
        const auto scale = r.scale;
        const auto y = titleCoordinate(r.position.y);
        const auto x = titleCoordinate(r.position.x);
        q.draw_rota_graph_f(x, y, crt_sse2::real(scale), 0, graph, 0, 0);
    }
    q.set_blend(0, 255);
}
inline void drawTitleBackground(const MenuTitleReturnContext& title, const GameAssets& assets,
                                RenderQueue& q) {
    q.draw_graph(0, 0, assets.backdrop(Scenery::Title), 0);
    q.set_blend(2, 96);
    for (const auto& r : title.strips) {
        q.set_bright(r.red, r.green, r.blue);
        const auto graph = assets.backdrop(Scenery::Light);
        const auto y = titleCoordinate(r.y);
        const auto x = titleCoordinate(r.x);
        q.draw_rota_graph_f(x, y, 8.0, 0, graph, 0, 0);
    }
    q.set_bright(254, 254, 254);
    q.set_blend(0, 255);
}
}
