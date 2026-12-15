#include "game/progression/Endings.hpp"
#include "game/session/Runtime.hpp"
#include "core/player/OptionsMotion.hpp"
#include <cstring>

namespace kaikeidou {
namespace {
constexpr std::array<unsigned, 10> starts{100, 600, 1100, 1500, 2000, 2400, 2800, 3200, 3600, 4200};
constexpr std::array<std::string_view, 10> staffPaths{"dat/img/ending/staff00.png", "dat/img/ending/staff01.png",
                                                      "dat/img/ending/staff02.png", "dat/img/ending/staff03.png",
                                                      "dat/img/ending/staff04.png", "dat/img/ending/staff05.png",
                                                      "dat/img/ending/staff06.png", "dat/img/ending/staff07.png",
                                                      "dat/img/ending/staff08.png", "dat/img/ending/staff09.png"};

void changePage(EndingState& state) {
    const auto& story = ending::routes[state.route];
    if (state.page >= story.count) return;
    const auto& page = story.pages[state.page];
    for (const auto& change : page.changes) {
        if (!change.row) break;
        const auto index = change.row - 1;
        auto& dest = state.captions[index];
        std::memcpy(dest.data(), change.text.data(), change.text.size());
        dest[change.text.size()] = 0;
        if (change.ink != 0xffffffffu) state.ink[index] = change.ink;
    }
    if (page.nextPicture) ++state.picture;
    if (page.fade) state.fade = 1;
}

void whiteScreen(RenderQueue& q, unsigned opacity) {
    q.set_blend(3, opacity);
    q.draw_box(0, 0, 640, 480, 0xffffff, 1);
    q.set_blend(0, 255);
}

void storyFrame(const GameState& world, RenderQueue& q) {
    const auto& state = world.runtime.ending;
    const auto image = world.assets.endings[world.lifecycle.character][state.picture];
    const auto font = world.assets.fonts[14];
    q.draw_rota_graph_f(320, 240, 1.0, 0, image, 1, 0);
    for (unsigned i = 0; i < state.captions.size(); ++i) {
        const auto& row = state.captions[i];
        if (!row[0]) continue;
        const auto n = std::strlen(row.data());
        q.draw_string(58, 375 + i * 20, row.data(), n, 0xffffff, font, 0, 0, true);
        q.draw_string(57, 374 + i * 20, row.data(), n, state.ink[i], font, 0, 0, true);
    }
}
}

void GameSession::run_ending() {
    auto& state = world_.runtime.ending;
    const auto& bindings = world_.savedata.bindings;
    auto& q = host_.render_queue;
    if (world_.menu.outer_scene == 101) {
        if (host_.input_count(bindings[4]) == 1) {
            state.frame = 0;
            ++state.page;
        }
        if (state.frame++ == 0) changePage(state);
        if (!host_.skip_pixels) storyFrame(world_, q);
        if (state.fade >= 1 && state.fade <= 260) {
            if (!host_.skip_pixels) whiteScreen(q, state.fade);
            state.fade += 2;
            if (state.fade >= 255) {
                world_.menu.outer_scene = 102;
                state.frame = 0;
                synchronize();
                host_.music.request(16, 1);
                for (unsigned i = 0; i < staffPaths.size(); ++i)
                    staff_[i] = host_.load_graph(staffPaths[i], 0);
            }
        }
    } else {
        if (!host_.skip_pixels) {
            const options_motion_detail::Arithmetic m{24};
            const auto y =
                m.store(m.add(m.mul(m.i(state.frame), m.q(0x3fb999999999999aull)), m.q(0x405f000000000000ull)));
            q.draw_rota_graph_f(320, static_cast<float>(crt_sse2::real(y)) + 16.0f, 1.0, 0,
                                world_.assets.creditsBackground, 1, 0);
            whiteScreen(q, 64);
            for (unsigned i = 0; i < starts.size(); ++i) {
                const auto elapsed = state.frame - starts[i];
                if (elapsed < 672)
                    q.draw_rota_graph_f(320, 592.0f - static_cast<float>(elapsed), 1.0, 0, staff_[i], 1, 0);
            }
        }
        if (host_.input_count(bindings[8]) >= 1) state.frame += 9;
        if (state.frame++ >= 5000) {
            host_.stop_sound(world_.music.audio_handle);
            for (auto handle : staff_)
                host_.delete_graph(handle, 0);
            open_title(true);
        }
    }
    synchronize();
}
}
