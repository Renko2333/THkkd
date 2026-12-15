#include "Files.hpp"
#include "Display.hpp"
#include "native/application/GameSession.hpp"
#include <utility>

namespace desktop {
namespace fs = std::filesystem;
using kaikeidou::Setting;

namespace {
class Application {
public:
    Application(SDL_Window* window, const fs::path& root)
        : window_(window), game_(window, (root / "assets").u8string(), (root / "saves").u8string()), files_(root) {}
    int launch(kaikeidou::RuntimeSettings& config, int argc, char* argv[]);

private:
    void pick(Action action, std::string replay = {});
    void begin(Request request);
    void finish(Result result);
    void drop(std::vector<std::string> paths);
    void dispatch(const SDL_Event& event);
    void mouse_touch(const SDL_Event& event);
    void refresh_display();
    bool start();
    bool paused() const { return !focused_ || busy_ || picking_ || !game_.running() || game_.editing(); }

    SDL_Window* window_;
    thkkd::GameSession game_;
    Files files_;
    bool quit_ = false, focused_ = true, dirty_ = true, picking_ = false;
    bool busy_ = false, cancellable_ = false;
    int progress_ = -1;
    std::string message_;
    std::vector<std::string> dropped_;
};

void Application::refresh_display() {
    if (!game_.running()) return;
    game_.display() = display_options(SDL_GetDisplayForWindow(window_));
    game_.display().select(game_.settings());
}

bool Application::start() {
    if (!game_.start()) return false;
    refresh_display();
    return true;
}

void Application::pick(Action action, std::string replay) {
    picking_ = true;
    choose_files(window_, {action, std::move(replay)});
}

void Application::begin(Request request) {
    if (request.files.empty()) {
        if (game_.running()) game_.complete(std::move(request.error));
        else message_ = std::move(request.error);
        return;
    }
    busy_ = dirty_ = true;
    progress_ = 0;
    cancellable_ = request.action == Action::Assets;
    switch (request.action) {
    case Action::Assets: message_ = "正在导入资源"; break;
    case Action::ExportSaves:
    case Action::ExportReplay: message_ = "正在导出"; break;
    default: message_ = "正在读取文件"; break;
    }
    files_.start(std::move(request));
}

void Application::finish(Result result) {
    busy_ = false;
    dirty_ = true;
    progress_ = -1;
    message_.clear();
    if (result.error.empty()) {
        if (result.install) {
            game_.unload();
            result.error = result.install->activate();
            if (!start() && result.error.empty()) result.error = "无法载入游戏资源";
        } else if (result.action == Action::ImportSaves) {
            if (!start()) result.error = "无法载入游戏资源";
            else { game_.restored(std::move(result.legacy)); return; }
        } else if (result.action == Action::ExportReplay || result.action == Action::ExportSaves) {
            message_ = result.skipped ? "已导出，跳过 " + std::to_string(result.skipped) + " 份无效录像" : "导出完成";
        }
    }
    if (!result.error.empty() && result.error != "已取消") message_ = std::move(result.error);
    if (game_.running()) game_.complete(std::move(message_),std::move(result.replay));
}

void Application::drop(std::vector<std::string> paths) {
    if (paths.empty() || game_.editing() || busy_ || picking_) return;
    if (!game_.running()) begin({Action::Assets,{},std::move(paths)});
    else if (game_.can_import() && paths.size() == 1 &&
             !SDL_strcasecmp(fs::u8path(paths.front()).extension().u8string().c_str(),".rpy"))
        begin({Action::ImportReplay,{},std::move(paths)});
}

void Application::mouse_touch(const SDL_Event& e) {
    const bool motion = e.type == SDL_EVENT_MOUSE_MOTION;
    if (motion ? !(e.motion.state & SDL_BUTTON_LMASK) : e.button.button != SDL_BUTTON_LEFT) return;
    int w, h;
    SDL_GetWindowSize(window_, &w, &h);
    SDL_Event touch{};
    touch.type = motion ? SDL_EVENT_FINGER_MOTION :
        e.type == SDL_EVENT_MOUSE_BUTTON_DOWN ? SDL_EVENT_FINGER_DOWN : SDL_EVENT_FINGER_UP;
    touch.tfinger.fingerID = SDL_MOUSE_TOUCHID;
    touch.tfinger.x = (motion ? e.motion.x : e.button.x) / w;
    touch.tfinger.y = (motion ? e.motion.y : e.button.y) / h;
    game_.event(touch);
}

void Application::dispatch(const SDL_Event& e) {
    switch (e.type) {
    case SDL_EVENT_QUIT:
    case SDL_EVENT_WINDOW_CLOSE_REQUESTED:
        quit_ = true;
        return;
    case SDL_EVENT_USER: {
        std::unique_ptr<Request> selection(static_cast<Request*>(e.user.data1));
        picking_ = false;
        dirty_ = true;
        begin(std::move(*selection));
        return;
    }
    case SDL_EVENT_WINDOW_FOCUS_LOST:
    case SDL_EVENT_WINDOW_MINIMIZED: focused_ = false; break;
    case SDL_EVENT_WINDOW_FOCUS_GAINED: focused_ = true; break;
    case SDL_EVENT_WINDOW_DISPLAY_CHANGED: refresh_display(); break;
    case SDL_EVENT_DROP_BEGIN: dropped_.clear(); return;
    case SDL_EVENT_DROP_FILE: dropped_.emplace_back(e.drop.data); return;
    case SDL_EVENT_DROP_COMPLETE: drop(std::exchange(dropped_, {})); return;
    }
    if ((e.type >= SDL_EVENT_WINDOW_FIRST && e.type <= SDL_EVENT_WINDOW_LAST) ||
        e.type == SDL_EVENT_GAMEPAD_ADDED || e.type == SDL_EVENT_GAMEPAD_REMOVED || e.type == SDL_EVENT_RENDER_DEVICE_RESET) {
        if (!game_.event(e)) quit_ = true;
        dirty_ = true;
        return;
    }
    if (picking_ || !focused_) return;
    if (e.type == SDL_EVENT_KEY_DOWN && !e.key.repeat &&
        (e.key.scancode == SDL_SCANCODE_F11 || (e.key.scancode == SDL_SCANCODE_RETURN && (e.key.mod & SDL_KMOD_ALT)))) {
        const bool enter = !(SDL_GetWindowFlags(window_) & SDL_WINDOW_FULLSCREEN);
        const bool done = enter ? SDL_SetWindowFullscreenMode(window_,nullptr) &&
            SDL_SetWindowFullscreen(window_,true) && SDL_SyncWindow(window_) : leave_fullscreen(window_);
        if (done && game_.running()) {
            game_.settings()[Setting::Display] = enter ? 1 : 0;
            game_.display().select(game_.settings());
        }
        dirty_ = true;
        return;
    }
    if (busy_) {
        if (cancellable_ && game_.import_pressed(e,true)) {
            files_.cancel();
            message_ = "正在取消";
            cancellable_ = false;
            dirty_ = true;
        }
        return;
    }
    if (!game_.running()) {
        if (game_.import_pressed(e)) pick(Action::Assets);
        else if ((e.type == SDL_EVENT_KEY_DOWN && (e.key.scancode == SDL_SCANCODE_ESCAPE || e.key.scancode == SDL_SCANCODE_X)) ||
                 (e.type == SDL_EVENT_GAMEPAD_BUTTON_DOWN && e.gbutton.button == SDL_GAMEPAD_BUTTON_EAST))
            quit_ = true;
        return;
    }
    if (e.type == SDL_EVENT_MOUSE_MOTION || e.type == SDL_EVENT_MOUSE_BUTTON_DOWN || e.type == SDL_EVENT_MOUSE_BUTTON_UP) {
        if (game_.editing() || game_.settings()[Setting::Touch]) mouse_touch(e);
    } else game_.event(e);
    dirty_ = true;
}

int Application::launch(kaikeidou::RuntimeSettings& config, int argc, char* argv[]) {
    auto fallback = thkkd::TextAtlas::read_font(std::string(SDL_GetBasePath()) + "resources/unifont.otf");
#ifdef _WIN32
    const std::vector<const char*> fonts{"C:/Windows/Fonts/msyh.ttc", "C:/Windows/Fonts/simsun.ttc"};
#else
    const std::vector<const char*> fonts{"/usr/share/fonts/opentype/noto/NotoSansCJK-Regular.ttc",
        "/usr/share/fonts/noto-cjk/NotoSansCJK-Regular.ttc", "/usr/share/fonts/truetype/wqy/wqy-microhei.ttc"};
#endif
    if (!game_.initialize(fonts, std::move(fallback))) {
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "東方海恵堂", "无法初始化显示，请检查 OpenGL 3.3 支持及字体文件。", window_);
        return 1;
    }
    start();
    SDL_ShowWindow(window_);
    if (config[Setting::Display] && !apply_display(window_, config)) {
        message_ = "无法切换显示模式";
        if (game_.running()) {
            game_.settings()[Setting::Display] = 0;
            game_.complete(message_);
        }
    }
    if (argc > 1) drop(std::vector<std::string>(argv + 1, argv + argc));
    std::string path;
    while (!quit_) {
        SDL_Event e;
        if (paused() && !dirty_ && SDL_WaitEventTimeout(&e, busy_ ? 33 : 500)) dispatch(e);
        while (!quit_ && SDL_PollEvent(&e)) dispatch(e);
        if (quit_) break;
        if (busy_) {
            if (files_.ready()) finish(files_.finish());
            else {
                const int progress = files_.progress();
                dirty_ |= progress != progress_;
                progress_ = progress;
            }
        }
        if (!game_.suspend(paused())) return 1;
        if (paused()) {
            if (dirty_) {
                if (busy_ || !game_.running()) game_.present_import(message_,progress_,cancellable_);
                else game_.present_still();
                dirty_ = false;
            }
            continue;
        }
        const int result = game_.frame();
        if (result > 0) break;
        if (result < 0) {
            message_ = "运行中断，请重新选择资源";
            dirty_ = true;
            continue;
        }
        const auto action = game_.take_action(path);
        if (action == Action::ApplyDisplay) {
            if (!apply_display(window_,game_.settings())) {
                game_.settings()[Setting::Display] = 0;
                game_.complete("无法切换显示模式");
            }
        } else if (action != Action::None) pick(action,std::move(path));
    }
    return 0;
}
}

int run(SDL_Window* window, const fs::path& root, kaikeidou::RuntimeSettings& config, int argc, char* argv[]) {
    return Application(window, root).launch(config, argc, argv);
}
}
