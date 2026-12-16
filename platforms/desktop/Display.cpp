#include "storage/Preferences.hpp"
#include "Display.hpp"
#include <algorithm>
#ifdef _WIN32
#include "DialogIds.h"
#include <windows.h>
#endif

namespace desktop {
using namespace kaikeidou;

DisplayOptions display_options(SDL_DisplayID id) {
    DisplayOptions out;
    out.desktop = true;
#ifdef _WIN32
    out.windows = true;
    SDL_Rect area{};
    SDL_GetDisplayUsableBounds(id, &area);
    out.windowed.push_back({640,480});
    for (int w = 960; w <= area.w && w * 3 / 4 <= area.h; w += 320)
        out.windowed.push_back({w, w * 3 / 4});
    int count = 0;
    auto modes = SDL_GetFullscreenDisplayModes(id, &count);
    for (int i = 0; i < count; ++i) {
        const auto& m = *modes[i];
        if (m.w < 640 || m.h < 480) continue;
        if (out.exclusive.empty() || out.exclusive.back().key() != DisplaySize{m.w,m.h}.key())
            out.exclusive.push_back({m.w,m.h});
    }
    SDL_free(modes);
    std::reverse(out.exclusive.begin(), out.exclusive.end());
#endif
    return out;
}

#ifdef _WIN32
namespace {
struct Startup {
    RuntimeSettings& options;
    DisplayOptions choices;
    void refresh(HWND dialog) {
        choices.select(options);
        const auto mode = options[Setting::Display];
        CheckRadioButton(dialog, ID_WINDOW, ID_EXCLUSIVE, ID_WINDOW + mode);
        HWND size = GetDlgItem(dialog, ID_SIZE);
        EnableWindow(size, mode != 1);
        SendMessageW(size, CB_RESETCONTENT, 0, 0);
        if (mode == 1) {
            SendMessageW(size, CB_ADDSTRING, 0, reinterpret_cast<LPARAM>(L"桌面分辨率"));
            SendMessageW(size, CB_SETCURSEL, 0, 0);
            return;
        }
        for (auto item : mode == 2 ? choices.exclusive : choices.windowed) {
            const auto text = std::to_wstring(item.width) + L" × " + std::to_wstring(item.height);
            const auto row = SendMessageW(size, CB_ADDSTRING, 0, reinterpret_cast<LPARAM>(text.c_str()));
            SendMessageW(size, CB_SETITEMDATA, row, item.key());
            if (item.key() == options.resolution()) SendMessageW(size, CB_SETCURSEL, row, 0);
        }
    }
};

INT_PTR CALLBACK dialog_proc(HWND dialog, UINT msg, WPARAM w, LPARAM l) {
    if (msg == WM_INITDIALOG) {
        auto& self = *reinterpret_cast<Startup*>(l);
        SetWindowLongPtrW(dialog, DWLP_USER, l);
        SendMessageW(dialog, WM_SETICON, ICON_SMALL, reinterpret_cast<LPARAM>(
            LoadIconW(GetModuleHandleW(nullptr), MAKEINTRESOURCEW(1))));
        EnableWindow(GetDlgItem(dialog, ID_EXCLUSIVE), !self.choices.exclusive.empty());
        CheckDlgButton(dialog, ID_ASK, self.options[Setting::Ask] ? BST_CHECKED : BST_UNCHECKED);
        self.refresh(dialog);
        return TRUE;
    }
    if (msg == WM_CLOSE) { EndDialog(dialog, IDCANCEL); return TRUE; }
    if (msg != WM_COMMAND) return FALSE;
    auto& self = *reinterpret_cast<Startup*>(GetWindowLongPtrW(dialog, DWLP_USER));
    const int id = LOWORD(w);
    if (id == IDOK || id == IDCANCEL) {
        self.options[Setting::Ask] = IsDlgButtonChecked(dialog, ID_ASK) == BST_CHECKED;
        EndDialog(dialog, id);
    } else if (id >= ID_WINDOW && id <= ID_EXCLUSIVE) {
        self.options[Setting::Display] = id - ID_WINDOW;
        self.refresh(dialog);
    } else if (id == ID_SIZE && HIWORD(w) == CBN_SELCHANGE) {
        const auto index = SendDlgItemMessageW(dialog, ID_SIZE, CB_GETCURSEL, 0, 0);
        self.options.resolution() = int(SendDlgItemMessageW(dialog, ID_SIZE, CB_GETITEMDATA, index, 0));
    } else return FALSE;
    return TRUE;
}
}
#endif

bool startup(RuntimeSettings& config, const std::string& root) {
    preferences::loadControls(root, config);
    auto options = display_options(SDL_GetPrimaryDisplay());
    options.select(config);
#ifdef _WIN32
    if (config[Setting::Ask]) {
        Startup state{config, std::move(options)};
        const auto result = DialogBoxParamW(GetModuleHandleW(nullptr), MAKEINTRESOURCEW(ID_STARTUP), nullptr,
                                            dialog_proc, reinterpret_cast<LPARAM>(&state));
        if (result == IDCANCEL) return false;
        if (result != IDOK || !preferences::saveControls(root, config))
            SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "東方海恵堂", "无法载入或保存启动设置", nullptr);
    }
#endif
    return true;
}

bool leave_fullscreen(SDL_Window* window) {
    if ((SDL_GetWindowFlags(window) & SDL_WINDOW_FULLSCREEN) &&
        (!SDL_SetWindowFullscreen(window,false) || !SDL_SyncWindow(window))) return false;
    return SDL_SetWindowFullscreenMode(window,nullptr);
}

bool apply_display(SDL_Window* window, const RuntimeSettings& config) {
    if (!leave_fullscreen(window)) return false;
    const auto mode = config[Setting::Display];
    const auto size = config.resolution();
    if (!mode) {
#ifdef _WIN32
        return SDL_SetWindowSize(window, size >> 16, size & 65535) && SDL_SyncWindow(window);
#else
        return true;
#endif
    }
    if (mode == 2) {
        int count = 0;
        auto modes = SDL_GetFullscreenDisplayModes(SDL_GetDisplayForWindow(window), &count);
        const SDL_DisplayMode* best = nullptr;
        for (int i = 0; i < count; ++i) {
            auto* m = modes[i];
            if (m->w == (size >> 16) && m->h == (size & 65535) && (!best || m->refresh_rate > best->refresh_rate))
                best = m;
        }
        const bool found = best && SDL_SetWindowFullscreenMode(window, best);
        SDL_free(modes);
        if (!found) return false;
    }
    if (SDL_SetWindowFullscreen(window,true) && SDL_SyncWindow(window) &&
        (SDL_GetWindowFlags(window) & SDL_WINDOW_FULLSCREEN)) return true;
    leave_fullscreen(window);
    return false;
}
}
