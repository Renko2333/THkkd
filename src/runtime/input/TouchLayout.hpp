#pragma once
#include <algorithm>
#include <array>
#include <cmath>

namespace thkkd {
struct Rect {
    float x, y, w, h;
    bool contains(float px, float py) const {
        return px >= x && py >= y && px < x + w && py < y + h;
    }
};

struct Anchor {
    float across, along;
};

class TouchLayout {
public:
    enum class Button { FireToggle, Bomb, Pause, SlowHold, Settings, EditDone, EditReset };
    using Positions = std::array<Anchor, 5>;
    static constexpr Positions defaults{{
        {.45f, .51f}, {.45f, .14f}, {.38f, .08f}, {.45f, .88f}, {.62f, .08f}
    }};
    Positions positions = defaults;
    Rect game{};
    std::array<Rect, 7> keys{};

    void resize(float w, float h) {
        horizontal_ = w < h * 1.12f;
        const float unit = std::min(w, h);
        const float pad = unit * .022f;
        const float size = unit * .163f;
        const float utility = unit * .129f;
        const float gap = unit * .021f;
        if (horizontal_) {
            const float toolbar = utility + 2 * pad;
            const float deck = 2 * utility + gap + 2 * pad;
            const float scale = std::floor(std::min(w / 4, (h - toolbar - deck) / 3));
            const float top = std::floor(std::max(toolbar, (h - scale * 3) * .28f));
            game = {std::floor((w - scale * 4) / 2), top, scale * 4, scale * 3};
            const float bottom = game.y + game.h + pad;
            battle_ = {pad, bottom, w * .68f, h - pad - bottom};
            escape_ = {pad, pad, w * .25f, top - 2 * pad};
            settings_ = {w - pad - escape_.w, pad, escape_.w, escape_.h};
        } else {
            const float scale = std::floor(std::min((w - 2 * (size + 2 * pad)) / 4, h / 3));
            game = {std::floor((w - scale * 4) / 2), std::floor((h - scale * 3) / 2), scale * 4, scale * 3};
            const float rail = std::max(size, std::min(game.x - 2 * pad, unit * .37f));
            escape_ = {pad, pad, rail, h * .23f};
            settings_ = {w - pad - rail, pad, rail, escape_.h};
            const float start = escape_.y + escape_.h + gap;
            battle_ = {pad, start, rail, h - pad - start};
        }
        setCorner(Button::Pause, escape_, utility);
        setCorner(Button::Settings, settings_, utility);
        auto& done = keys[int(Button::EditDone)];
        done = {settings_.x + (settings_.w - utility) / 2, h - pad - utility, utility, utility};
        keys[int(Button::EditReset)] = {done.x, done.y - utility - gap, utility, utility};
        placeBattle(size, gap);
    }

    void move(int i, float cx, float cy) {
        const auto id = static_cast<Button>(i);
        const auto& area = id == Button::Pause ? escape_ : id == Button::Settings ? settings_ : battle_;
        const float x = fraction(cx - area.x - keys[i].w * .5f, area.w - keys[i].w);
        const float y = fraction(cy - area.y - keys[i].h * .5f, area.h - keys[i].h);
        positions[i] = horizontal_ && id != Button::Pause && id != Button::Settings ? Anchor{y, x} : Anchor{x, y};
    }

private:
    Rect battle_{}, escape_{}, settings_{};
    bool horizontal_ = false;

    void setCorner(Button id, Rect area, float size) {
        const auto pos = positions[int(id)];
        keys[int(id)] = {area.x + pos.across * (area.w - size), area.y + pos.along * (area.h - size), size, size};
    }

    static float fraction(float d, float span) {
        return span < 1.f ? .5f : std::clamp(d / span, 0.f, 1.f);
    }

    void placeBattle(float size, float gap) {
        const auto& area = battle_;
        std::array<int, 3> order{int(Button::Bomb), int(Button::FireToggle), int(Button::SlowHold)};
        std::sort(order.begin(), order.end(), [this](int a, int b) {
            return positions[a].along < positions[b].along;
        });
        const float span = (horizontal_ ? area.w : area.h) - size;
        const float width = (horizontal_ ? area.h : area.w) - size;
        float next = 0;
        for (std::size_t i = 0; i < order.size(); ++i) {
            const int id = order[i];
            const float across = positions[id].across * width;
            const float end = span - (order.size() - i - 1) * (size + gap);
            const float along = std::min(end, std::max(next, positions[id].along * span));
            keys[id] = {area.x + (horizontal_ ? along : across),
                        area.y + (horizontal_ ? across : along), size, size};
            next = along + size + gap;
        }
    }
};
}
