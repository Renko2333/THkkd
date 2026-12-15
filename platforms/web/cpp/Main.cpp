#include "runtime/host/GameRunner.hpp"
#include "runtime/storage/UserData.hpp"
#include <emscripten.h>
#include <cstdlib>
#ifdef THKKD_VERIFY
#include "runtime/memory/RuntimeMemory.hpp"
#include "Snapshot.hpp"
#endif
#include "runtime/input/TouchControls.hpp"

EM_JS(int, thkkd_platform, (unsigned api, const unsigned* args, unsigned count, const char* const* texts, const unsigned* lengths, unsigned text_count, const unsigned char* bytes, unsigned byte_count), {
    const a = Array.from(HEAPU32.subarray(args >>> 2, (args >>> 2) + count));
    const decoder = Module.thkkdDecoder || (Module.thkkdDecoder = new TextDecoder('gbk'));
    const t = Array.from(HEAPU32.subarray(texts >>> 2, (texts >>> 2) + text_count), (p, i) => decoder.decode(HEAPU8.subarray(p, p + HEAPU32[(lengths >>> 2) + i])));
    const b = HEAPU8.subarray(bytes, bytes + byte_count);
    return Module.thkkdPlatform.call(api, a, t, b) | 0;
});
EM_JS(void, thkkd_div_handles, (unsigned* output, unsigned count), {
    HEAPU32.set(Module.thkkdPlatform.divHandles.slice(0, count), output >>> 2);
});
EM_JS(void, thkkd_file_saved, (const char* path), {
    Module.thkkdPlatform.onFileSaved?.(UTF8ToString(path));
});
EM_JS(void, thkkd_transport, (int fast, unsigned handle, unsigned music), {
    Module.thkkdPlatform.transport?.(fast, handle, music);
});
EM_JS(int, touch_device, (), {
    return globalThis.matchMedia?.('(any-pointer: coarse)').matches ? 1 : 0;
});

namespace {
using namespace kaikeidou;

class WebBackend final : public IPlatformBackend {
public:
    std::int32_t platform_call(unsigned api, const unsigned* args, unsigned count,
                               const std::string_view* text, unsigned n,
                               const std::uint8_t* bytes, unsigned size) override {
        std::vector<const char*> ptr(n);
        std::vector<unsigned> len(n);
        for (unsigned i = 0; i < n; ++i) {
            ptr[i] = text[i].data();
            len[i] = text[i].size();
        }
        return thkkd_platform(api, args, count, ptr.data(), len.data(), n, bytes, size);
    }
    void read_div_handles(unsigned* out, unsigned n) override { thkkd_div_handles(out, n); }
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
std::vector<std::string> restored_paths;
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
    const int result = runner.start(save_root, &backend);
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
    transfer_result = thkkd::UserData(save_root).import_saves(files,restored_paths);
    return transfer_result.c_str();
}
EMSCRIPTEN_KEEPALIVE const char* thkkd_restore_list() {
    transfer_result.clear();
    for (const auto& name : restored_paths) transfer_result += name + '\n';
    restored_paths.clear();
    return transfer_result.c_str();
}
EMSCRIPTEN_KEEPALIVE void thkkd_restore_entry(const char* path) {
    if (!*path) runner.restored(std::move(restored_paths));
    else if (thkkd::UserData::is_replay(path)) restored_paths.emplace_back(path);
}
EMSCRIPTEN_KEEPALIVE unsigned thkkd_skipped_replays() { return skipped_replays; }
EMSCRIPTEN_KEEPALIVE const char* thkkd_export_saves() {
    transfer_result = thkkd::UserData(save_root).export_zip("/transfer/THkkd-saves.zip", skipped_replays);
    return transfer_result.c_str();
}
}
