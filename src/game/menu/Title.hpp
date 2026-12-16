#pragma once
#include "core/stages/StageResourceContext.hpp"
#include "game/progression/Progress.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/math/PreciseMath.hpp"
#include "game/menu/TitleState.hpp"
#include "core/shared/MusicPresentation.hpp"
#include "core/math/CrtSse2Trig.hpp"

namespace kaikeidou {
namespace menu_title_return_detail {
inline std::uint64_t integer_bits(std::uint32_t value) {
    return binary_float::to_binary64(binary_float::integer(value));
}
template<class Platform> inline void title_resources(StageResourceContext& context, Platform& api) {
    for (unsigned i = 0; i < 8; ++i)
        api.delete_graph(context.handles[i], 0);
    const auto first = api.load_graph("dat/img/back/back000.jpg", 0);
    context.handles[0] = first;
    const auto second = api.load_graph("dat/img/back/back001.png", 0);
    context.handles[1] = second;
    const auto third = api.load_graph("dat/img/back/back002.png", 0);
    context.handles[2] = third;
}
}
template<class Platform> inline void return_menu_title(MenuStartContext& menu, MenuTitleReturnContext& title,
                              StageResourceContext& resources, Platform& api,
                              bool offerSave = false) {
    menu.phase = 0;
    menu.timer = 0;
    const bool offer = offerSave && !title.replay_mode && !title.save_disabled;
    menu.outer_scene = offer ? 16 : 10;
    if (!offer) title.replay_mode = 0;
    menu_title_return_detail::title_resources(resources, api);
}
template<class Platform> inline void initialize_menu_title(MenuTitleReturnContext& title, MenuStartContext& menu,
                                  MusicPresentationContext& music, const std::uint32_t& game_scene,
                                  const Progress& save, unsigned precision, Platform& api) {
    using namespace menu_title_return_detail;
    const PreciseMath m{precision};
    auto value = api.platform_random(400);
    title.strips[0].x = integer_bits(value - 100u);
    value = api.platform_random(400);
    title.strips[0].y = integer_bits(0xffffff9cu - value);
    value = api.platform_random(400);
    title.strips[1].x = integer_bits(value - 100u);
    value = api.platform_random(400);
    title.strips[1].y = integer_bits(580u - value);
    value = api.platform_random(400);
    title.strips[2].x = integer_bits(value + 740u);
    value = api.platform_random(400);
    title.strips[2].y = integer_bits(0xffffff9cu - value);
    value = api.platform_random(400);
    title.strips[3].x = integer_bits(value + 740u);
    value = api.platform_random(400);
    title.strips[3].y = integer_bits(580u - value);
    title.strips[4].x = crt_sse2::bits(320.0);
    title.strips[4].y = crt_sse2::bits(240.0);
    for (unsigned i = 0; i < 4; ++i) {
        value = api.platform_random(64);
        title.strips[i].red = value;
        value = api.platform_random(16);
        title.strips[i].green = value;
        value = api.platform_random(96);
        title.strips[i].blue = value + 32u;
    }
    title.strips[4].red = 0;
    title.strips[4].green = 0;
    title.strips[4].blue = 96;
    for (unsigned i = 0; i < 50; ++i) {
        auto& r = title.particles[i];
        value = api.platform_random(20);
        r.scale =
            m.store(m.add(m.mul(m.integer(value), m.load(crt_sse2::bits(0.025))), m.load(crt_sse2::bits(0.3))));
        value = api.platform_random(740);
        r.position.x = integer_bits(value - 50u);
        value = api.platform_random(580);
        r.position.y = integer_bits(value - 50u);
        value = api.platform_random(20);
        r.velocity.x =
            m.store(m.sub(m.mul(m.integer(value), m.load(crt_sse2::bits(0.05))), m.load(crt_sse2::bits(0.5))));
        auto negative = m.load(r.scale);
        negative.negative = !negative.negative;
        r.velocity.y = m.store(m.sub(m.mul(m.mul(negative, m.load(r.scale)), m.load(crt_sse2::bits(6.0))),
                                     m.load(crt_sse2::bits(0.2))));
    }
    for (std::uint32_t i = 0; i < 5; ++i) {
        auto& r = title.objects[i];
        r.position.x = integer_bits(i * 100u + 120u);
        r.position.y = crt_sse2::bits(-70.0);
        value = api.platform_random(30);
        r.speed =
            m.store(m.add(m.mul(m.integer(value), m.load(crt_sse2::bits(0.1))), m.load(crt_sse2::bits(20.0))));
        r.acceleration = crt_sse2::bits(-0.8);
        value = api.platform_random(314);
        r.angle = integer_bits(static_cast<std::uint32_t>(signedWord(value) / 100));
        value = api.platform_random(120);
        const auto quotient = static_cast<std::uint32_t>(signedWord(value) / 2000);
        r.rotation = m.store(m.add(m.integer(quotient), m.load(crt_sse2::bits(0.03))));
        r.settled = 0;
    }
    switch_music(0, 1, music, menu.outer_scene, game_scene, save.options.musicVolume, precision, api);
}
template<class Platform> inline void return_and_initialize_menu_title(MenuStartContext& menu, MenuTitleReturnContext& title,
                                             StageResourceContext& resources, MusicPresentationContext& music,
                                             const std::uint32_t& game_scene, const Progress& save,
                                             unsigned precision, Platform& api,
                                             bool offerSave = false) {
    return_menu_title(menu, title, resources, api, offerSave);
    initialize_menu_title(title, menu, music, game_scene, save, precision, api);
}
}
