#include "simulation/math/FloatBits.hpp"
#include "game/input/Bindings.hpp"
#include "simulation/math/PreciseMath.hpp"
#include "game/progression/Endings.hpp"
#include "game/session/Session.hpp"
#include "simulation/player/OptionsMotion.hpp"
#include <cstring>

namespace kaikeidou {
namespace {
constexpr std::array<unsigned, 10> starts{100, 600, 1100, 1500, 2000, 2400, 2800, 3200, 3600, 4200};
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
    const auto& state = world.ending;
    const auto image = world.assets.endings[world.stage.loadout.character][state.picture];
    const auto font = world.assets.fonts[14];
    q.draw_rota_graph_f(320, 240, 1.0, 0, image, 1, 0);
    for (unsigned i = 0; i < state.captions.size(); ++i) {
        const auto& row = state.captions[i];
        if (!row[0]) continue;
        const auto n = std::strlen(row.data());
        q.draw_string(58, 375 + i * 20, row.data(), n, 0xffffff, font, 0, 0);
        q.draw_string(57, 374 + i * 20, row.data(), n, state.ink[i], font, 0, 0);
    }
}
}

void GameSession::run_ending() {
    auto& state = world_.ending;
    auto& q = host_.render_queue;
    if (world_.screen == Screen::Ending) {
        if (playing() ? world_.input.down(BattleKey::Shoot) : world_.controls.pressed(Control::Confirm)) {
            state.frame = 0;
            ++state.page;
        }
        if (state.frame++ == 0) changePage(state);
        if (!host_.skip_pixels) storyFrame(world_, q);
        if (state.fade >= 1 && state.fade <= 260) {
            if (!host_.skip_pixels) whiteScreen(q, state.fade);
            state.fade += 2;
            if (state.fade >= 255) {
                world_.screen = Screen::Credits;
                state.frame = 0;
                host_.music.menu(16);
            }
        }
    } else {
        if (!host_.skip_pixels) {
            const PreciseMath m{24};
            const auto y = m.store(
                m.add(m.mul(m.integer(state.frame), m.load(0x3fb999999999999aull)), m.load(0x405f000000000000ull)));
            q.draw_rota_graph_f(320, static_cast<float>(fp::real(y)) + 16.0f, 1.0, 0,
                                world_.assets.backdrop(Scenery::Credits), 1, 0);
            whiteScreen(q, 64);
            for (unsigned i = 0; i < starts.size(); ++i) {
                const auto elapsed = state.frame - starts[i];
                if (elapsed < 672)
                    q.draw_rota_graph_f(320, 592.0f - static_cast<float>(elapsed), 1.0, 0, world_.assets.staff[i],
                                        1, 0);
            }
        }
        if (playing() ? world_.input.down(BattleKey::Advance) : world_.controls.down(Control::Advance))
            state.frame += 9;
        if (state.frame++ >= 5000) {
            host_.stopMusic();
            host_.returnToTitle();
        }
    }
}
}
