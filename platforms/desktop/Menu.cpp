#include "Menu.hpp"
#include <algorithm>
#include <cmath>
#include <utility>

namespace desktop {
namespace {
using thkkd::Rect;
using Color = std::uint32_t;
constexpr Color paper = 0xfff2f4f2, ink = 0xff241608, muted = 0xffcbb5a0, sea = 0xffe0dbab;
constexpr Color inactive = 0xff8e7e6e;
constexpr Color rim = 0xff483829, panel = 0xff211509, section = 0xff2c1e10, button = 0xff392a1b;
constexpr int per_page = 6;
constexpr auto key(Option option) { return static_cast<int>(option); }
constexpr const char* label(Option option) { return options[key(option)].label; }

struct Canvas {
    thkkd::TextAtlas& text;
    thkkd::Overlay& overlay;
    float scale, left, top;

    void box(Rect r, Color color, float radius = 8) {
        const float w = r.w * scale, h = r.h * scale;
        overlay.shapes.push_back({left + (r.x + r.w * .5f) * scale, top + (r.y + r.h * .5f) * scale,
                                  w + 2, h + 2, radius * scale, w * .5f, h * .5f, 0, 0, color, 8, 0, 0});
    }

    void title(std::string_view value, Rect r, int size, Color color, float align = 0) {
        if (value.empty()) return;
        thkkd::FontStyle style{};
        style.antialias = true;
        style.size = std::max(11, int(std::round(size * scale)));
        auto measure = [&](std::string_view s) { return text.measure_width(s.data(), s.size(), true, style); };
        int width = measure(value);
        std::string shortened;
        if (width > r.w * scale) {
            const int limit = int(r.w * scale) - measure("…");
            while (!value.empty() && width > limit) {
                auto end = value.size() - 1;
                while (end && (static_cast<unsigned char>(value[end]) & 0xc0) == 0x80) --end;
                value = value.substr(0, end);
                width = measure(value);
            }
            shortened.assign(value);
            shortened += "…";
            value = shortened;
            width = measure(value);
        }
        const int x = int(std::round(left + r.x * scale + (r.w * scale - width) * align));
        const int y = int(std::round(top + (r.y + r.h * .5f) * scale - style.size * .54f));
        text.emit_text(value.data(), value.size(), true, style, x, y, color, 0, false, 0, 0, overlay.labels);
    }
};
}

void Menu::show(Page page, std::string text) {
    page_ = page;
    message = std::move(text);
    if (page != Page::Confirm) first_ = 0;
    focus_ = 0;
    pressed_ = -1;
    targets_.clear();
}

bool Menu::select(Rect rect, Command command) {
    targets_.push_back({rect, command});
    return int(targets_.size()) - 1 == focus_;
}

int Menu::hit(float x, float y) const {
    for (int i = 0; i < int(targets_.size()); ++i)
        if (targets_[i].bounds.contains(x, y)) return i;
    return -1;
}

Command Menu::activate(int direction) {
    if (focus_ < 0 || focus_ >= int(targets_.size())) return {};
    auto cmd = targets_[focus_].command;
    if (cmd.action == Action::Previous || cmd.action == Action::Next) {
        first_ += cmd.action == Action::Next ? per_page : -per_page;
        focus_ = 0;
        return {};
    }
    cmd.direction = direction;
    return cmd;
}

Command Menu::event(const SDL_Event& e, SDL_Window* window) {
    SDL_Scancode keycode = SDL_SCANCODE_UNKNOWN;
    if (e.type == SDL_EVENT_KEY_DOWN) {
        keycode = e.key.scancode;
        if (e.key.repeat && keycode != SDL_SCANCODE_UP && keycode != SDL_SCANCODE_DOWN &&
            keycode != SDL_SCANCODE_LEFT && keycode != SDL_SCANCODE_RIGHT) return {};
    } else if (e.type == SDL_EVENT_GAMEPAD_BUTTON_DOWN) {
        switch (e.gbutton.button) {
        case SDL_GAMEPAD_BUTTON_SOUTH: keycode = SDL_SCANCODE_RETURN; break;
        case SDL_GAMEPAD_BUTTON_EAST: keycode = SDL_SCANCODE_ESCAPE; break;
        case SDL_GAMEPAD_BUTTON_DPAD_UP: keycode = SDL_SCANCODE_UP; break;
        case SDL_GAMEPAD_BUTTON_DPAD_DOWN: keycode = SDL_SCANCODE_DOWN; break;
        case SDL_GAMEPAD_BUTTON_DPAD_LEFT: keycode = SDL_SCANCODE_LEFT; break;
        case SDL_GAMEPAD_BUTTON_DPAD_RIGHT: keycode = SDL_SCANCODE_RIGHT; break;
        }
    }
    if (keycode == SDL_SCANCODE_ESCAPE || keycode == SDL_SCANCODE_X) return {Action::Back};
    if (targets_.empty()) return {};
    if (keycode == SDL_SCANCODE_RETURN || keycode == SDL_SCANCODE_KP_ENTER || keycode == SDL_SCANCODE_Z)
        return activate(1);
    const bool left = keycode == SDL_SCANCODE_LEFT, right = keycode == SDL_SCANCODE_RIGHT;
    if ((left || right) && targets_[focus_].command.action == Action::Toggle) return activate(left ? -1 : 1);
    if (left || right || keycode == SDL_SCANCODE_UP || keycode == SDL_SCANCODE_DOWN || keycode == SDL_SCANCODE_TAB) {
        const int n = int(targets_.size());
        focus_ = (focus_ + n + ((left || keycode == SDL_SCANCODE_UP) ? -1 : 1)) % n;
        return {};
    }

    const bool mouse = e.type == SDL_EVENT_MOUSE_BUTTON_DOWN || e.type == SDL_EVENT_MOUSE_BUTTON_UP;
    const bool hover = e.type == SDL_EVENT_MOUSE_MOTION;
    const bool touch = e.type == SDL_EVENT_FINGER_DOWN || e.type == SDL_EVENT_FINGER_UP;
    if (!mouse && !hover && !touch) return {};
    if (mouse && e.button.button != SDL_BUTTON_LEFT) return {};
    int w, h;
    SDL_GetWindowSizeInPixels(window, &w, &h);
    const float density = SDL_GetWindowPixelDensity(window);
    const float px = touch ? e.tfinger.x * w : (hover ? e.motion.x : e.button.x) * density;
    const float py = touch ? e.tfinger.y * h : (hover ? e.motion.y : e.button.y) * density;
    const float x = (px - left_) / scale_;
    int index = hit(x, (py - top_) / scale_);
    if (index >= 0) focus_ = index;
    if (e.type == SDL_EVENT_MOUSE_BUTTON_DOWN || e.type == SDL_EVENT_FINGER_DOWN) pressed_ = index;
    else if (!hover && std::exchange(pressed_, -1) == index && index >= 0) {
        const auto& r = targets_[index].bounds;
        return activate(x < r.x + r.w - 96 ? -1 : 1);
    }
    return {};
}

void Menu::render(thkkd::GameSession& game, SDL_Window* window, const Settings& config) {
    int w, h;
    SDL_GetWindowSizeInPixels(window, &w, &h);
    if (!w || !h) return;
    scale_ = std::min(w / 960.f, h / 640.f);
    left_ = (w - 960 * scale_) * .5f;
    top_ = (h - 640 * scale_) * .5f;
    overlay_.shapes.clear();
    overlay_.labels.clear();
    targets_.clear();
    Canvas ui{game.text(), overlay_, scale_, left_, top_};
    if (game.running()) ui.box({-left_ / scale_, -top_ / scale_, w / scale_, h / scale_}, 0xb8180d05, 0);
    auto card = [&](Rect r) {
        ui.box({r.x - 1, r.y - 1, r.w + 2, r.h + 2}, rim, 17);
        ui.box(r, panel, 16);
    };
    auto action = [&](Rect r, std::string_view text, Command cmd, bool primary = false) {
        const bool active = select(r, cmd);
        if (active) ui.box({r.x - 2, r.y - 2, r.w + 4, r.h + 4}, sea, 10);
        ui.box(r, primary ? (active ? paper : sea) : (active ? 0xff58412a : button));
        ui.title(text, r, 19, primary ? ink : paper, .5f);
    };
    if (page_ == Page::Start) {
        card({164, 136, 632, 368});
        ui.title("東方海恵堂", {200, 169, 560, 56}, 42, paper, .5f);
        ui.title("Marine Benefit", {200, 224, 560, 28}, 19, sea, .5f);
        ui.title("同时选择 dat.dxa 和 bgm.dxa，或导入包含两者的 ZIP", {184, 280, 592, 32}, 20, paper, .5f);
        ui.title("也可以将文件拖到窗口中", {184, 316, 592, 28}, 17, muted, .5f);
        action({356, 369, 248, 52}, "选择游戏资源", {Action::Assets}, true);
        ui.title(message.empty() ? "F1  设置      F11  全屏" : message, {185, 443, 590, 34}, 17, message.empty() ? muted : sea, .5f);
    } else if (page_ == Page::Busy || page_ == Page::Confirm) {
        card({164, 202, 632, 236});
        ui.title(message, {188, 237, 584, 58}, 20, paper, .5f);
        if (page_ == Page::Busy) {
            ui.box({232, 310, 496, 5}, rim, 3);
            if (progress > 0) ui.box({232, 310, 496 * progress, 5}, sea, 3);
            if (cancellable) action({405, 353, 150, 44}, "取消", {Action::Cancel});
        } else {
            action({302, 337, 160, 46}, "取消", {Action::Back});
            action({498, 337, 160, 46}, "确定", {Action::Accept}, true);
        }
    } else {
        card({30, 34, 900, 572});
        const bool settings = page_ == Page::Settings;
        ui.title(settings ? "游戏设置" : "存档与录像", {62, 57, 444, 45}, 30, paper);
        action({769, 56, 127, 44}, settings ? "返回游戏" : "返回设置", {Action::Back});
        if (settings) {
            auto group = [&](float x, const char* name) {
                ui.box({x, 122, 408, 408}, section, 12);
                ui.title(name, {x + 19, 132, 360, 34}, 19, sea);
            };
            group(60, groups[0]);
            group(492, groups[1]);
            const bool touch = config[Option::touch];
            auto row = [&](Option id, float x, int line, bool enabled = true) {
                Rect r{x, 174.f + line * 39, 380, 36};
                if (enabled && select(r, {Action::Toggle, key(id)})) ui.box(r, button);
                ui.title(label(id), {x + 8, r.y, 220, r.h}, 19, enabled ? paper : inactive);
                int v = config[id];
                if (id == Option::mode || id == Option::gain) {
                    std::string text = id == Option::mode ? std::string(mode_labels[v]) : std::to_string(v) + "%";
                    ui.title("‹   " + text + "   ›", {x + 198, r.y, 174, r.h}, 18, enabled ? sea : inactive, 1);
                } else {
                    ui.box({x + 320, r.y + 6, 48, 23}, enabled && v ? 0xff88774a : rim, 12);
                    ui.box({x + (v ? 348.f : 323.f), r.y + 9, 17, 17}, enabled && v ? paper : enabled ? muted : inactive, 9);
                }
            };
            row(Option::smooth, 74, 0);
            row(Option::hitbox, 74, 1);
            row(Option::music, 74, 2);
            action({76, 309, 376, 45}, label(Option::play), {Action::Replay});
            action({76, 361, 376, 45}, label(Option::data), {Action::Library});
            action({76, 413, 376, 45}, label(Option::restart), {Action::Restart});
            action({76, 465, 376, 45}, label(Option::reimport), {Action::Assets});
            row(Option::touch, 506, 0);
            row(Option::mode, 506, 1, touch);
            row(Option::holdFire, 506, 2, touch);
            row(Option::slowToggle, 506, 3, touch);
            row(Option::doubleTapBomb, 506, 4, touch);
            row(Option::gain, 506, 5, touch);
            Rect edit{508, 413, 376, 45};
            if (touch) action(edit, label(Option::edit), {Action::Edit});
            else {
                ui.box(edit, 0xff312416);
                ui.title(label(Option::edit), edit, 19, inactive, .5f);
            }
            const bool full = (SDL_GetWindowFlags(window) & SDL_WINDOW_FULLSCREEN) != 0;
            action({508, 465, 376, 45}, full ? "退出全屏" : "全屏显示", {Action::Fullscreen});
        } else {
            action({62, 124, 198, 46}, "导入存档", {Action::Restore});
            action({274, 124, 198, 46}, "导出存档", {Action::Export});
            const int n = int(replays.size());
            ui.title("录像  " + std::to_string(n), {62, 191, 480, 38}, 21, sea);
            if (first_ > 0) action({676, 190, 104, 38}, "上一页", {Action::Previous});
            if (first_ + per_page < n) action({792, 190, 104, 38}, "下一页", {Action::Next});
            if (n == 0) ui.title("暂无录像", {62, 322, 834, 50}, 21, muted, .5f);
            for (int i = first_; i < std::min(first_ + per_page, n); ++i) {
                const auto& path = replays[i];
                const float y = 242.f + (i - first_) * 49;
                ui.title(path.substr(path.find_last_of('/') + 1), {62, y, 524, 40}, 18, paper);
                action({605, y, 89, 40}, "播放", {Action::Play, i});
                action({706, y, 89, 40}, "导出", {Action::Download, i});
                action({807, y, 89, 40}, "删除", {Action::Erase, i});
            }
        }
        ui.title(message.empty() ? "F1  设置      F11  全屏" : message, {62, 546, 834, 39}, 17, message.empty() ? muted : sea);
    }
    game.present_still(&overlay_);
}
}
