#include "simulation/math/FloatBits.hpp"
#include "presentation/dialogue/Dialogue.hpp"
#include "game/session/GameState.hpp"
#include "simulation/dialogue/Scenes.hpp"
#include "simulation/dialogue/Animation.hpp"
#include "presentation/render/RenderQueue.hpp"

namespace kaikeidou {
const dialogue::Line& drawDialogue(const GameState& world, RenderQueue& q, unsigned precision) {
    using fp::real;
    using namespace dialogue;
    const auto& state = world.dialogue;
    const auto& f = state.fields;
    const auto& assets = world.assets;
    const auto character = world.stage.loadout.character;
    const bool playing = world.stage.running();
    const auto speaker = f.speaker;
    const auto sprite = [&](double x, double y, double scale, std::uint32_t handle) {
        const auto shift = [precision](double x, double offset, double shake) {
            const auto v = static_cast<float>(x);
            if (precision == 24) return static_cast<float>(static_cast<float>(v + offset) + shake);
            return static_cast<float>(v + offset + shake);
        };
        q.draw_rota_graph_f(shift(x, 32.0, real(world.shake.y)), shift(y, 16.0, real(world.shake.x)), scale, 0,
                            handle, 1, 0);
    };
    const auto playerScale = [precision](unsigned kind) {
        if (kind != 2) return 1.0;
        using namespace binary_float;
        return real(to_binary64(multiply(integer(1), binary64(fp::bits(1.15)), precision)));
    };
    const auto drawPlayer = [&] {
        if (f.players[0] == keep) return;
        if (speaker != 1) q.set_bright(128, 128, 128);
        if (f.playerGroup()) {
            for (unsigned i : {2u, 1u}) {
                if (f.players[i] == keep) continue;
                sprite(real(f.left[i].x), real(f.left[i].y) - (i == 2 ? 200.0 : 80.0), playerScale(f.players[i]),
                       assets.playerPortraits[f.players[i]][f.playerFaces[i]]);
            }
        }
        const auto kind = f.playerGroup() ? character : f.players[0];
        const auto offset = (f.playerGroup() || speaker == 4) ? real(f.leftOffset) : 0.0;
        sprite(real(f.left[0].x), real(f.left[0].y) + offset, playerScale(character),
               assets.playerPortraits[kind][f.playerFaces[0]]);
        if (speaker != 1) q.set_bright(254, 254, 254);
    };
    const auto drawBoss = [&] {
        const auto kind = f.opponents[0];
        if (kind == keep) return;
        if (speaker != 2) q.set_bright(128, 128, 128);
        auto x = real(f.right[0].x), y = real(f.right[0].y);
        if (f.opponentGroup()) {
            for (unsigned i : {2u, 1u}) {
                if (f.opponents[i] == keep) continue;
                sprite(real(f.right[i].x), real(f.right[i].y) - (i == 2 ? 280.0 : 90.0), real(f.rightScale),
                       assets.bossPortraits[7][f.opponentFaces[i]]);
            }
            sprite(x, y + real(f.rightOffset), real(f.rightScale), assets.bossPortraits[7][f.opponentFaces[0]]);
        } else {
            if (kind == 4)
                x -= 70.0;
            else if (kind == 5)
                x -= 100.0;
            else if (kind == 6)
                y -= 50.0;
            else if (kind == 7)
                y -= 100.0;
            sprite(x, y, 1.0, assets.bossPortraits[kind][f.opponentFaces[0]]);
        }
        if (speaker != 2) q.set_bright(254, 254, 254);
    };
    std::uint32_t ink = 0;
    if (speaker == 1) {
        constexpr std::array<std::uint32_t, 3> colors{0xaa0000, 0x0000aa, 0x00aa00};
        ink = colors[f.playerGroup() ? f.activePlayer : character];
        drawBoss();
        drawPlayer();
    } else if (speaker) {
        if (speaker == 2) ink = 0x808000;
        drawPlayer();
        drawBoss();
        if (speaker == 3) return dialogue::empty;
    }
    if (state.titleTicks) {
        q.set_blend(1, state.titleOpacity);
        sprite(320, 352, 1.0, assets.bossNames[world.stage.index]);
    }
    q.set_blend(1, 128);
    sprite(192, 376, 1.0, assets.dialoguePanel);
    q.set_blend(2, 255);
    sprite(192, 376, 1.0, assets.dialoguePanel);
    sprite(192, 376, 1.0, assets.dialoguePanel);
    q.set_blend(0, 255);
    if (playing && f.wait > 1) return dialogue::empty;
    const auto& row = dialogue::line(f.mode, character, f.line + (playing && f.wait == 1), playing);
    const auto print = [&](std::string_view text, int y) {
        if (text.empty()) return;
        const auto paint = [&](int x, int py, std::uint32_t color) {
            q.draw_string(x, py, text.data(), text.size(), color, assets.fonts[13], 0, 0);
        };
        paint(56, y, ink);
        paint(58, y + 2, ink);
        paint(56, y + 2, ink);
        paint(58, y, ink);
        paint(57, y + 1, 0xffffff);
    };
    print(row.first, 373);
    print(row.second, 393);
    return row;
}
}
