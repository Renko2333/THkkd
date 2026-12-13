#include "Files.hpp"
#include <algorithm>
#include <utility>

namespace desktop {
namespace fs = std::filesystem;

namespace {
class Application {
public:
    Application(SDL_Window* window, const fs::path& root)
        : window_(window), config_(root / "settings.ini"),
          game_(window, (root / "assets").u8string(), (root / "saves").u8string()), files_(root) {}

    int launch(int argc, char* argv[]);

private:
    void show(Page page, std::string message = {});
    void close();
    void back();
    void toggle_fullscreen();
    void perform(Command command);
    void choose(Request request);
    void start(Request request);
    void finish(Result result);
    void play(const std::string& replay);
    void drop(std::vector<std::string> paths);
    void dispatch(const SDL_Event& event);
    void mouse_touch(const SDL_Event& event);
    bool paused() const { return !focused_ || menu_.page() != Page::Closed || game_.editing(); }

    SDL_Window* window_;
    Settings config_;
    thkkd::GameSession game_;
    Files files_;
    Menu menu_;
    bool quit_ = false, focused_ = true, dirty_ = true, picking_ = false;
    Page back_to_ = Page::Start;
    Request pending_;
    std::vector<std::string> dropped_;
};

void Application::show(Page page, std::string message) {
    if (page == Page::Library) menu_.replays = files_.replays();
    menu_.show(page, std::move(message));
    dirty_ = true;
}

void Application::close() {
    game_.configure(config_.game());
    if (!config_.save()) SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "游戏设置", "无法保存设置", window_);
    show(Page::Closed);
}

void Application::back() {
    switch (menu_.page()) {
    case Page::Closed:
        if (game_.editing()) game_.stop_editing();
        else show(Page::Settings);
        break;
    case Page::Start: quit_ = true; break;
    case Page::Settings: close(); break;
    case Page::Library: show(Page::Settings); break;
    case Page::Confirm:
        pending_ = {};
        show(back_to_);
        break;
    case Page::Busy:
        if (menu_.cancellable) {
            files_.cancel();
            menu_.message = "正在取消";
            menu_.cancellable = false;
        }
        break;
    }
}

void Application::toggle_fullscreen() {
    SDL_SetWindowFullscreen(window_, !(SDL_GetWindowFlags(window_) & SDL_WINDOW_FULLSCREEN));
    dirty_ = true;
}

void Application::perform(Command cmd) {
    switch (cmd.action) {
    case Action::Back:
    case Action::Cancel: back(); break;
    case Action::Library: show(Page::Library); break;
    case Action::Toggle: config_.adjust(static_cast<Option>(cmd.index), cmd.direction); break;
    case Action::Fullscreen: toggle_fullscreen(); break;
    case Action::Restart:
        if (game_.restart()) close();
        else menu_.message = "请先在关卡中暂停。";
        break;
    case Action::Edit:
        close();
        game_.edit_layout();
        break;
    case Action::Play: play(menu_.replays[cmd.index]); break;
    case Action::Erase: choose({Action::Erase, menu_.replays[cmd.index]}); break;
    case Action::Accept: start(std::exchange(pending_, {})); break;
    case Action::Download:
    case Action::Export:
    case Action::Assets:
    case Action::Replay:
    case Action::Restore:
        picking_ = true;
        choose_files(window_, {cmd.action, cmd.action == Action::Download ? menu_.replays[cmd.index] : ""});
        break;
    default: break;
    }
}

void Application::choose(Request request) {
    if (!request.error.empty()) {
        menu_.message = std::move(request.error);
        return;
    }
    if (request.files.empty() && request.action != Action::Erase) return;
    back_to_ = menu_.page();
    if (back_to_ == Page::Closed) back_to_ = Page::Settings;
    if (request.action == Action::Restore || request.action == Action::Erase) {
        pending_ = std::move(request);
        show(Page::Confirm, pending_.action == Action::Restore ? "导入将覆盖同名存档和录像，并重新启动游戏。继续吗？" :
             "删除录像「" + fs::u8path(pending_.replay).filename().u8string() + "」？");
    } else start(std::move(request));
}

void Application::start(Request request) {
    menu_.progress = 0;
    menu_.cancellable = request.action == Action::Assets;
    switch (request.action) {
    case Action::Assets: show(Page::Busy, "正在导入资源"); break;
    case Action::Export:
    case Action::Download: show(Page::Busy, "正在导出"); break;
    case Action::Erase: show(Page::Busy, "正在删除录像"); break;
    default: show(Page::Busy, "正在读取文件"); break;
    }
    files_.start(std::move(request));
}

void Application::play(const std::string& replay) {
    if (game_.open_replay(replay)) close();
    else show(menu_.page() == Page::Library ? Page::Library : Page::Settings, "无法播放该录像，请检查文件。");
}

void Application::finish(Result result) {
    if (result.error.empty() && result.install) {
        game_.unload();
        result.error = result.install->activate();
        if (!game_.start()) {
            show(Page::Start, result.error.empty() ? "无法载入游戏资源" : result.error);
            return;
        }
    }
    if (!result.error.empty()) {
        show(back_to_, result.error == "已取消" ? "" : result.error);
        return;
    }
    switch (result.action) {
    case Action::Assets: close(); break;
    case Action::Replay: play(result.replay); break;
    case Action::Restore:
        if (game_.start()) close();
        else show(Page::Start, "无法载入游戏资源");
        break;
    case Action::Export:
    case Action::Download:
        show(Page::Library, result.skipped ? "已导出，跳过 " + std::to_string(result.skipped) + " 份无效录像。" : "导出完成");
        break;
    default: show(back_to_); break;
    }
}

void Application::drop(std::vector<std::string> paths) {
    if (paths.empty() || game_.editing() || menu_.page() == Page::Busy || menu_.page() == Page::Confirm) return;
    auto ext = fs::u8path(paths.front()).extension().u8string();
    std::transform(ext.begin(), ext.end(), ext.begin(), [](unsigned char c) { return char(SDL_tolower(c)); });
    Action action = Action::Assets;
    if (game_.running()) {
        if (ext == ".rpy") action = Action::Replay;
        if (ext == ".dat" || ext == ".txt" || (ext == ".zip" && menu_.page() == Page::Library))
            action = Action::Restore;
    }
    choose({action, {}, std::move(paths)});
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
        choose(std::move(*selection));
        return;
    }
    case SDL_EVENT_WINDOW_FOCUS_LOST:
    case SDL_EVENT_WINDOW_MINIMIZED: focused_ = false; break;
    case SDL_EVENT_WINDOW_FOCUS_GAINED: focused_ = true; break;
    case SDL_EVENT_DROP_BEGIN: dropped_.clear(); return;
    case SDL_EVENT_DROP_FILE: dropped_.emplace_back(e.drop.data); return;
    case SDL_EVENT_DROP_COMPLETE:
        if (!picking_) drop(std::exchange(dropped_, {}));
        return;
    }
    if ((e.type >= SDL_EVENT_WINDOW_FIRST && e.type <= SDL_EVENT_WINDOW_LAST) ||
        e.type == SDL_EVENT_GAMEPAD_ADDED || e.type == SDL_EVENT_GAMEPAD_REMOVED || e.type == SDL_EVENT_RENDER_DEVICE_RESET) {
        if (!game_.event(e)) quit_ = true;
        dirty_ = true;
        return;
    }
    if (picking_) return;
    if (e.type == SDL_EVENT_KEY_DOWN && !e.key.repeat) {
        if (e.key.scancode == SDL_SCANCODE_F11 || (e.key.scancode == SDL_SCANCODE_RETURN && (e.key.mod & SDL_KMOD_ALT))) {
            toggle_fullscreen();
            return;
        }
        if (e.key.scancode == SDL_SCANCODE_F1 && game_.running() && menu_.page() != Page::Busy) {
            back();
            dirty_ = true;
            return;
        }
    }
    if (menu_.page() != Page::Closed) {
        if (e.type == SDL_EVENT_KEY_DOWN || e.type == SDL_EVENT_GAMEPAD_BUTTON_DOWN ||
            e.type == SDL_EVENT_MOUSE_BUTTON_DOWN || e.type == SDL_EVENT_MOUSE_BUTTON_UP ||
            e.type == SDL_EVENT_MOUSE_MOTION || e.type == SDL_EVENT_FINGER_DOWN || e.type == SDL_EVENT_FINGER_UP) {
            perform(menu_.event(e, window_));
            dirty_ = true;
        }
        return;
    }
    if (!focused_) return;
    if ((e.type == SDL_EVENT_MOUSE_BUTTON_DOWN && e.button.button == SDL_BUTTON_RIGHT) ||
        (e.type == SDL_EVENT_GAMEPAD_BUTTON_DOWN && e.gbutton.button == SDL_GAMEPAD_BUTTON_BACK) ||
        (game_.editing() && e.type == SDL_EVENT_KEY_DOWN && e.key.scancode == SDL_SCANCODE_ESCAPE)) {
        back();
        return;
    }
    if (e.type == SDL_EVENT_MOUSE_MOTION || e.type == SDL_EVENT_MOUSE_BUTTON_DOWN || e.type == SDL_EVENT_MOUSE_BUTTON_UP) {
        if (config_[Option::touch]) mouse_touch(e);
    } else game_.event(e);
    if (game_.wants_settings()) show(Page::Settings);
    dirty_ = true;
}

int Application::launch(int argc, char* argv[]) {
    auto fallback = thkkd::TextAtlas::read_font(std::string(SDL_GetBasePath()) + "resources/unifont.otf");
#ifdef _WIN32
    const std::vector<const char*> fonts{"C:/Windows/Fonts/msyh.ttc", "C:/Windows/Fonts/simsun.ttc"};
#else
    const std::vector<const char*> fonts{"/usr/share/fonts/opentype/noto/NotoSansCJK-Regular.ttc",
        "/usr/share/fonts/noto-cjk/NotoSansCJK-Regular.ttc", "/usr/share/fonts/truetype/wqy/wqy-microhei.ttc"};
#endif
    if (!game_.initialize(config_.game(), fonts, std::move(fallback))) {
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "東方海恵堂", "无法初始化显示，请检查 OpenGL 3.3 支持及字体文件。", window_);
        return 1;
    }
    if (!game_.start()) show(Page::Start);
    SDL_ShowWindow(window_);
    if (argc > 1) drop(std::vector<std::string>(argv + 1, argv + argc));

    while (!quit_) {
        SDL_Event e;
        if (paused() && !dirty_ && SDL_WaitEventTimeout(&e, menu_.page() == Page::Busy ? 33 : 500)) dispatch(e);
        while (!quit_ && SDL_PollEvent(&e)) dispatch(e);
        if (quit_) break;
        if (menu_.page() == Page::Busy) {
            if (files_.ready()) finish(files_.finish());
            else {
                const float progress = files_.progress() * .01f;
                dirty_ |= progress != menu_.progress;
                menu_.progress = progress;
            }
        }
        if (!game_.suspend(paused())) return 1;
        if (paused()) {
            if (dirty_) {
                if (menu_.page() == Page::Closed) game_.present_still();
                else menu_.render(game_, window_, config_);
                dirty_ = false;
            }
            continue;
        }
        const int result = game_.frame();
        if (result > 0) break;
        if (result < 0) show(Page::Start, "运行中断，请重新选择资源。");
    }
    config_.save();
    return 0;
}
}

int run(SDL_Window* window, const fs::path& root, int argc, char* argv[]) {
    return Application(window, root).launch(argc, argv);
}
}
