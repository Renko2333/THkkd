#include "native/application/GameSession.hpp"
#include <cmath>

namespace thkkd {
namespace {
using Color = std::uint32_t;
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

void GameSession::present_import(const std::string& message, int progress, bool cancellable) {
    constexpr Color paper = 0xfff2f4f2, ink = 0xff241608, sea = 0xffe0dbab;
    constexpr Color rim = 0xff483829, panel = 0xff211509;
    const float scale = std::min(width_ / 800.f, height_ / 500.f);
    Overlay overlay;
    Canvas ui{text_, overlay, scale, (width_ - 800 * scale) / 2, (height_ - 500 * scale) / 2};
    if (running_) ui.box({-ui.left / scale,-ui.top / scale,width_ / scale,height_ / scale},0xb8180d05,0);
    ui.box({83,65,634,370},rim,17);
    ui.box({84,66,632,368},panel,16);
    ui.title("東方海恵堂",{120,110,560,56},42,paper,.5f);
    ui.title("Marine Benefit",{120,165,560,28},19,sea,.5f);
    if (progress < 0) {
        ui.title("同时选择 dat.dxa 和 bgm.dxa，或导入包含两者的 ZIP",{104,223,592,32},20,paper,.5f);
        ui.box({276,285,248,52},paper);
        ui.title("选择游戏资源",{276,285,248,52},19,ink,.5f);
        ui.title(message,{105,362,590,34},17,sea,.5f);
    } else {
        ui.title(message,{108,225,584,58},20,paper,.5f);
        ui.box({152,300,496,5},rim,3);
        if (progress > 0) ui.box({152,300,4.96f * progress,5},sea,3);
        if (cancellable) {
            ui.box({325,347,150,44},paper);
            ui.title("取消",{325,347,150,44},19,ink,.5f);
        }
    }
    present_still(&overlay);
}

bool GameSession::import_pressed(const SDL_Event& event, bool cancel) const {
    if (event.type == SDL_EVENT_GAMEPAD_BUTTON_DOWN)
        return event.gbutton.button == SDL_GAMEPAD_BUTTON_SOUTH ||
               (cancel && event.gbutton.button == SDL_GAMEPAD_BUTTON_EAST);
    if (event.type == SDL_EVENT_KEY_DOWN && !event.key.repeat) {
        const auto key = event.key.scancode;
        return key == SDL_SCANCODE_RETURN || key == SDL_SCANCODE_Z ||
            (cancel && (key == SDL_SCANCODE_ESCAPE || key == SDL_SCANCODE_X || key == SDL_SCANCODE_AC_BACK));
    }
    const float scale = std::min(width_ / 800.f, height_ / 500.f);
    const Rect target = cancel ? Rect{325,347,150,44} : Rect{276,285,248,52};
    float x, y;
    if (event.type == SDL_EVENT_FINGER_DOWN) {
        x = event.tfinger.x * width_;
        y = event.tfinger.y * height_;
    } else if (event.type == SDL_EVENT_MOUSE_BUTTON_DOWN && event.button.button == SDL_BUTTON_LEFT) {
        int w, h;
        SDL_GetWindowSize(window_,&w,&h);
        x = event.button.x * width_ / w;
        y = event.button.y * height_ / h;
    } else return false;
    return target.contains((x - width_ * .5f) / scale + 400, (y - height_ * .5f) / scale + 250);
}
}
