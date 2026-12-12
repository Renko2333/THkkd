#include "runtime/host/GameRunner.hpp"
#include <emscripten.h>
#include <cstdlib>
#include "runtime/input/TouchLayout.hpp"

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
};

thkkd::TouchLayout layout;
WebBackend backend;
GameRunner runner;
char replay_path[512]{};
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
EMSCRIPTEN_KEEPALIVE void thkkd_reset_motion() { runner.motion().reset_recording(); }
EMSCRIPTEN_KEEPALIVE void thkkd_set_high_refresh(int enabled) { runner.set_high_refresh(enabled); }
EMSCRIPTEN_KEEPALIVE void thkkd_stop() { runner.stop(); }
EMSCRIPTEN_KEEPALIVE int thkkd_start() { return runner.start("/savesthkkd", &backend); }
EMSCRIPTEN_KEEPALIVE int thkkd_step() { return runner.step(); }
EMSCRIPTEN_KEEPALIVE unsigned thkkd_word(unsigned address) { return runner.read_word(address); }
EMSCRIPTEN_KEEPALIVE char* thkkd_replay_path() { return replay_path; }
EMSCRIPTEN_KEEPALIVE int thkkd_replay_open() { return runner.open_replay(replay_path); }
EMSCRIPTEN_KEEPALIVE int thkkd_restart() { return runner.restart_stage(); }
}
