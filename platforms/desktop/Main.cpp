#include "DataPaths.hpp"
#include "Display.hpp"
#include "storage/ProgressStore.hpp"
#include <SDL3/SDL_main.h>
#include <filesystem>
namespace desktop {
int run(SDL_Window* window, const DataPaths& paths, kaikeidou::RuntimeSettings& config, int argc, char* argv[]);

namespace fs = std::filesystem;

static fs::path user_root() {
    if (const char* dir = SDL_getenv("THKKD_DATA_HOME"); dir && *dir) return fs::u8path(dir);
#ifdef _WIN32
    const char* base = SDL_GetBasePath();
    if (!base) return {};
    return fs::u8path(base);
#else
    char* path = SDL_GetPrefPath(nullptr, "THkkd");
    if (!path) return {};
    auto result = fs::u8path(path);
    SDL_free(path);
    return result;
#endif
}
}

int main(int argc, char* argv[]) {
    constexpr const char* title = "東方海恵堂　～ Marine Benefit";
    SDL_SetAppMetadata(title, THKKD_VERSION, "com.thkkd.desktop");
    SDL_SetHint(SDL_HINT_MOUSE_TOUCH_EVENTS, "0");
    SDL_SetHint(SDL_HINT_TOUCH_MOUSE_EVENTS, "0");
    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMEPAD)) {
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, title, SDL_GetError(), nullptr);
        return 1;
    }
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
    const auto root = desktop::user_root();
    const desktop::DataPaths paths(root);
    std::error_code error;
    if (!root.empty()) std::filesystem::create_directories(paths.saves, error);
    int result = 1;
    kaikeidou::RuntimeSettings config;
    if (root.empty() || error) {
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, title, "无法创建游戏目录，请检查目录写入权限和可用空间", nullptr);
#ifdef _WIN32
    } else if (!kaikeidou::ensureProgressFile(paths.saves)) {
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, title, "无法创建存档，请检查游戏目录写入权限和可用空间", nullptr);
#endif
    } else if (!desktop::startup(config, paths.saves.u8string())) {
        result = 0;
    } else {
        SDL_InitSubSystem(SDL_INIT_AUDIO);
        const auto size = config[kaikeidou::Setting::Resolution];
        auto* window = SDL_CreateWindow(title, size >> 16, size & 65535, SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE |
                                                SDL_WINDOW_HIGH_PIXEL_DENSITY | SDL_WINDOW_HIDDEN);
        if (!window) {
            SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, title, SDL_GetError(), nullptr);
            SDL_Quit();
            return 1;
        }
        SDL_SetWindowMinimumSize(window, 640, 480);
        if (auto* icon = SDL_LoadPNG((std::string(SDL_GetBasePath()) + "resources/icon.png").c_str())) {
            SDL_SetWindowIcon(window, icon);
            SDL_DestroySurface(icon);
        }
        result = desktop::run(window, paths, config, argc, argv);
        desktop::leave_fullscreen(window);
        SDL_DestroyWindow(window);
    }
    SDL_Quit();
    return result;
}
