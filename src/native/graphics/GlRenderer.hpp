#pragma once
#include "native/text/TextAtlas.hpp"
#include "presentation/render/RenderQueue.hpp"
#include "game/input/TouchLayout.hpp"
#include "native/graphics/GlApi.hpp"
#include <cstdint>
#include <functional>
#include <unordered_map>
#include <vector>

namespace thkkd {

struct VirtualButtonVisual {
    float x = 0, y = 0, w = 0, h = 0; // Normalized 0..1 screen coords
    const char* label = "";
    const char* key = nullptr;
    bool active = false, editable = false;
};

struct Overlay {
    std::vector<kaikeidou::RenderInstance> shapes, labels;
};

class GlRenderer {
public:
    GlRenderer();
    ~GlRenderer();

    bool init(TextAtlas* text_atlas);
    void shutdown();

    std::uint32_t create_texture(int w, int h, const std::uint8_t* rgba, std::uint32_t restore_id = 0);
    void update_texture(std::uint32_t tex_id, int w, int h, const std::uint8_t* rgba);
    void delete_texture(std::uint32_t tex_id);
    std::uint32_t white_tex_id() const noexcept { return white_tex_id_; }

    // Screen/viewport layout
    void set_screen_size(int width, int height, Rect viewport);

    using ResolveFontFn = std::function<FontStyle(std::uint32_t font_handle, int default_size)>;
    void present(const kaikeidou::RenderQueue& queue,
                 float extra_alpha,
                 const ResolveFontFn& resolve_font,
                 const std::vector<VirtualButtonVisual>& overlay_buttons,
                 const char* fps_text);

    void present_overlay(const Overlay& overlay);
    void invalidate_serial() noexcept { uploaded_serial_ = UINT32_MAX; }

private:
    void begin_overlay();
    void draw_ui(const std::vector<kaikeidou::RenderInstance>& instances, GLuint texture);

    GLuint inst_prog_ = 0;
    GLuint free_prog_ = 0;
    GLint inst_extra_loc_ = -1;
    GLint inst_half_loc_ = -1;
    GLint free_extra_loc_ = -1;

    GLuint quad_vbo_ = 0;
    GLuint inst_vbo_ = 0;
    GLuint inst_vao_ = 0;
    GLuint text_vbo_ = 0;
    GLuint text_vao_ = 0;
    GLuint free_vbo_ = 0;
    GLuint free_vao_ = 0;
    GLuint ui_vbo_ = 0;
    GLuint ui_vao_ = 0;

    TextAtlas* text_atlas_ = nullptr;
    std::vector<GLuint> textures_{0};
    std::vector<std::uint32_t> freeTextureIds_;
    std::uint32_t white_tex_id_ = 0;

    int screen_w_ = 1280;
    int screen_h_ = 720;
    int vp_x_ = 0, vp_y_ = 0, vp_w_ = 640, vp_h_ = 480;

    std::uint32_t uploaded_serial_ = UINT32_MAX;
    struct TextBatchSlice {
        std::uint32_t first = 0;
        std::uint32_t count = 0;
    };
    std::vector<TextBatchSlice> text_batches_;
    std::vector<kaikeidou::RenderInstance> text_instances_;
    std::vector<kaikeidou::RenderInstance> ui_instances_;
};

} // namespace thkkd
