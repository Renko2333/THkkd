#include "game/session/GameRunner.hpp"
#include "storage/UserData.hpp"
#include <emscripten.h>
#include <cstdlib>
#ifdef THKKD_VERIFY
#include "Snapshot.hpp"
#endif
#include "game/input/TouchControls.hpp"

EM_JS(unsigned, web_loadGraph, (const char* path, unsigned length), {
    return Module.thkkdPlatform.loadGraph(UTF8ToString(path, length));
});
EM_JS(void, web_loadSheet, (const char* path, unsigned length, unsigned count, unsigned columns, unsigned width, unsigned height, unsigned* frames), {
    Module.thkkdPlatform.loadSheet(UTF8ToString(path, length), count, columns, width, height, HEAPU32.subarray(frames >>> 2, (frames >>> 2) + count));
});
EM_JS(void, web_releaseGraph, (unsigned graph), {
    Module.thkkdPlatform.releaseGraph(graph);
});
EM_JS(unsigned, web_createFont, (unsigned size, unsigned thickness, unsigned style), {
    return Module.thkkdPlatform.createFont(size, thickness, style);
});
EM_JS(unsigned, web_textWidth, (unsigned font, const char* text, unsigned length), {
    const decoder = Module.thkkdDecoder || (Module.thkkdDecoder = new TextDecoder('gbk'));
    return Module.thkkdPlatform.textWidth(font, decoder.decode(HEAPU8.subarray(text, text + length)));
});
EM_JS(unsigned, web_loadSound, (const char* path, unsigned length), {
    return Module.thkkdPlatform.loadSound(UTF8ToString(path, length));
});
EM_JS(void, web_releaseSound, (unsigned sound), {
    Module.thkkdPlatform.releaseSound(sound);
});
EM_JS(void, web_setVolume, (unsigned sound, unsigned volume), {
    Module.thkkdPlatform.setVolume(sound, volume);
});
EM_JS(void, web_stopSound, (unsigned sound), {
    Module.thkkdPlatform.stopAudio(sound);
});
EM_JS(unsigned, web_soundPlaying, (unsigned sound), {
    return Module.thkkdPlatform.soundPlaying(sound);
});
EM_JS(void, web_playSound, (unsigned sound, unsigned type, unsigned restart), {
    Module.thkkdPlatform.playAudio(sound, type, restart);
});
EM_JS(void, web_seekMovie, (unsigned movie, unsigned milliseconds), {
    Module.thkkdPlatform.seekMovie(movie, milliseconds);
});
EM_JS(void, web_playMovie, (unsigned movie, unsigned mode), {
    Module.thkkdPlatform.playMovie(movie, mode);
});
EM_JS(void, web_pauseMovie, (unsigned movie), {
    Module.thkkdPlatform.pauseMovie(movie);
});
EM_JS(unsigned, web_moviePlaying, (unsigned movie), {
    return Module.thkkdPlatform.moviePlaying(movie);
});
EM_JS(void, thkkd_file_saved, (const char* path), {
    Module.thkkdPlatform.onFileSaved?.(UTF8ToString(path));
});
EM_JS(void, thkkd_transport, (int fast, unsigned handle, unsigned music), {
    Module.thkkdPlatform.transport?.(fast, handle, music);
});
EM_JS(unsigned, web_training, (unsigned char* dst), {
    const table = Module.trainingData;
    if (!table) return 0;
    if (dst) HEAPU8.set(table, dst);
    return table.length;
});
EM_JS(int, touch_device, (), {
    return globalThis.matchMedia?.('(any-pointer: coarse)').matches ? 1 : 0;
});

namespace {
using namespace kaikeidou;

class WebBackend final : public IPlatformBackend {
public:
    std::vector<std::uint8_t> trainingData() override {
        std::vector<std::uint8_t> bytes(web_training(nullptr));
        if (!bytes.empty()) web_training(bytes.data());
        return bytes;
    }
    Handle loadGraph(std::string_view path) override { return web_loadGraph(path.data(), path.size()); }
    void loadSheet(std::string_view path, const SheetLayout& layout, Handle* frames) override { web_loadSheet(path.data(), path.size(), layout.count, layout.columns, layout.width, layout.height, frames); }
    void releaseGraph(Handle graph) override { web_releaseGraph(graph); }
    Handle createFont(unsigned size, unsigned thickness, unsigned style) override { return web_createFont(size, thickness, style); }
    unsigned textWidth(Handle font, std::string_view text) override { return web_textWidth(font, text.data(), text.size()); }
    Handle loadSound(std::string_view path) override { return web_loadSound(path.data(), path.size()); }
    void releaseSound(Handle sound) override { web_releaseSound(sound); }
    void setVolume(Handle sound, unsigned volume) override { web_setVolume(sound, volume); }
    void stopSound(Handle sound) override { web_stopSound(sound); }
    bool soundPlaying(Handle sound) override { return web_soundPlaying(sound); }
    void playSound(Handle sound, unsigned type, bool restart) override { web_playSound(sound, type, restart); }
    void seekMovie(Handle movie, unsigned milliseconds) override { web_seekMovie(movie, milliseconds); }
    void playMovie(Handle movie, unsigned mode) override { web_playMovie(movie, mode); }
    void pauseMovie(Handle movie) override { web_pauseMovie(movie); }
    bool moviePlaying(Handle movie) override { return web_moviePlaying(movie); }
    void on_file_saved(const char* path) override { thkkd_file_saved(path); }
    void transport(bool fast, unsigned handle, unsigned music) override {
        thkkd_transport(fast,handle,music);
    }
};

thkkd::TouchLayout layout;
thkkd::TouchControls controls;
WebBackend backend;
GameRunner runner;
constexpr const char* save_root = "/savesthkkd";
char replay_path[512]{};
std::string transfer_result;
std::string action_path;
unsigned skipped_replays;
}

extern "C" {
EMSCRIPTEN_KEEPALIVE const thkkd::Rect* thkkd_layout(float width, float height) {
    static std::array<thkkd::Rect, 8> rects;
    layout.resize(width, height);
    rects[0] = layout.game;
    std::copy(layout.keys.begin(), layout.keys.end(), rects.begin() + 1);
    return rects.data();
}
EMSCRIPTEN_KEEPALIVE thkkd::Anchor* thkkd_positions() { return layout.positions.data(); }
EMSCRIPTEN_KEEPALIVE void thkkd_layout_move(int i, float cx, float cy) { layout.move(i, cx, cy); }
EMSCRIPTEN_KEEPALIVE void thkkd_layout_reset() { layout.positions = thkkd::TouchLayout::defaults; }

EMSCRIPTEN_KEEPALIVE const char* thkkd_error() { return runner.last_error().c_str(); }
EMSCRIPTEN_KEEPALIVE void* thkkd_alloc(unsigned size) { return std::malloc(size); }
EMSCRIPTEN_KEEPALIVE void thkkd_free(void* p) { std::free(p); }
EMSCRIPTEN_KEEPALIVE const RenderFrameHeader* thkkd_render_header() { return &runner.render_header(); }
EMSCRIPTEN_KEEPALIVE DirectInputBuffer* thkkd_input_ptr() { return &runner.direct_input(); }
EMSCRIPTEN_KEEPALIVE void thkkd_set_graph_meta(unsigned h, unsigned id, float w, float height, float u, float v, float du, float dv, int alpha, int video) {
    runner.set_graph_meta(h, id, w, height, u, v, du, dv, alpha, video);
}
EMSCRIPTEN_KEEPALIVE void thkkd_remove_graph_meta(unsigned handle) { runner.remove_graph_meta(handle); }
EMSCRIPTEN_KEEPALIVE void thkkd_clear_graphs() { runner.clear_graphs(); }
EMSCRIPTEN_KEEPALIVE void thkkd_set_always_hitbox(int enabled) { runner.set_always_hitbox(enabled); }
EMSCRIPTEN_KEEPALIVE unsigned thkkd_input_scene() {
    const unsigned scene = runner.input_scene();
    controls.set_scene(scene);
    return scene;
}
EMSCRIPTEN_KEEPALIVE void thkkd_input_reset() {
    controls.clear();
    runner.reset_input();
}
EMSCRIPTEN_KEEPALIVE void thkkd_configure_touch(int enabled, int mode, int hold, int toggle, int bomb, int sensitivity) {
    controls.configure({enabled != 0, mode, hold != 0, toggle != 0, bomb != 0, sensitivity});
}
EMSCRIPTEN_KEEPALIVE void thkkd_touch_press(int id, int key) {
    controls.press(id, static_cast<thkkd::TouchLayout::Button>(key));
}
EMSCRIPTEN_KEEPALIVE void thkkd_touch_down(int id, double x, double y, double ms) {
    controls.down(id, x, y, ms, runner.direct_input());
}
EMSCRIPTEN_KEEPALIVE void thkkd_touch_move(int id, double x, double y, double ms, int shift) {
    controls.move(id, x, y, ms, runner.direct_input(), shift != 0);
}
EMSCRIPTEN_KEEPALIVE void thkkd_touch_release(int id, double x, double y, double ms, int cancel) {
    controls.release(id, x, y, ms, cancel != 0);
}
EMSCRIPTEN_KEEPALIVE unsigned thkkd_sample_input(unsigned pad, double ms) {
    return controls.sample(runner, pad, ms);
}
EMSCRIPTEN_KEEPALIVE void thkkd_set_high_refresh(int enabled) { runner.set_high_refresh(enabled); }
EMSCRIPTEN_KEEPALIVE void thkkd_stop() { runner.stop(); }
EMSCRIPTEN_KEEPALIVE int thkkd_start() {
    const int result = runner.start(save_root, backend);
    if (!result && !std::filesystem::exists("/savesthkkd/controls.ini"))
        runner.settings()[Setting::Touch] = touch_device();
    return result;
}
EMSCRIPTEN_KEEPALIVE const int* thkkd_settings() { return runner.settings().values.data(); }
EMSCRIPTEN_KEEPALIVE const unsigned* thkkd_bindings(bool pad) {
    if (runner.is_running()) {
        const auto& settings = runner.settings();
        return (pad ? settings.pad : settings.keyboard).data();
    }
    static const auto saved = [] {
        RuntimeSettings config;
        config.load(save_root);
        return config;
    }();
    return (pad ? saved.pad : saved.keyboard).data();
}
EMSCRIPTEN_KEEPALIVE const char* thkkd_key_label(unsigned scan) {
    static std::string label;
    label = RuntimeSettings::key_name(scan);
    return label.c_str();
}
EMSCRIPTEN_KEEPALIVE unsigned thkkd_revision() { return runner.settings_revision(); }
EMSCRIPTEN_KEEPALIVE unsigned thkkd_action() { return unsigned(runner.take_action(action_path)); }
EMSCRIPTEN_KEEPALIVE const char* thkkd_action_path() { return action_path.c_str(); }
EMSCRIPTEN_KEEPALIVE void thkkd_complete(const char* message, const char* replay) {
    runner.complete_action(message, replay);
}
EMSCRIPTEN_KEEPALIVE int thkkd_step() { return runner.step(); }
EMSCRIPTEN_KEEPALIVE int thkkd_advance(unsigned micros) { return runner.advance(micros); }
EMSCRIPTEN_KEEPALIVE int thkkd_busy() { return runner.advancing(); }
EMSCRIPTEN_KEEPALIVE int thkkd_can_import() { return runner.can_import(); }
EMSCRIPTEN_KEEPALIVE int thkkd_fast() { return runner.fast_forward(); }
EMSCRIPTEN_KEEPALIVE int thkkd_play_stage(unsigned index) { return runner.open_replay(replay_path, index); }
#ifdef THKKD_VERIFY
EMSCRIPTEN_KEEPALIVE unsigned thkkd_word(unsigned address) { return verification::word(runner.world(),address); }
#endif
EMSCRIPTEN_KEEPALIVE char* thkkd_replay_path() { return replay_path; }
EMSCRIPTEN_KEEPALIVE int thkkd_replay_open() { return runner.open_replay(replay_path); }
EMSCRIPTEN_KEEPALIVE const char* thkkd_import_replay(const char* source) {
    std::string name;
    transfer_result = thkkd::UserData(save_root).import_replay(source, name);
    if (transfer_result.empty()) std::copy_n(name.c_str(), name.size() + 1, replay_path);
    return transfer_result.c_str();
}
EMSCRIPTEN_KEEPALIVE const char* thkkd_import_saves() {
    std::vector<std::string> files;
    std::error_code ec;
    for (const auto& entry : std::filesystem::directory_iterator("/transfer", ec)) files.push_back(entry.path().string());
    transfer_result = thkkd::UserData(save_root).import_saves(files);
    return transfer_result.c_str();
}
EMSCRIPTEN_KEEPALIVE unsigned thkkd_skipped_replays() { return skipped_replays; }
EMSCRIPTEN_KEEPALIVE const char* thkkd_export_saves() {
    transfer_result = thkkd::UserData(save_root).export_zip("/transfer/THkkd-saves.zip", skipped_replays);
    return transfer_result.c_str();
}
}
