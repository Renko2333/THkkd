#pragma once
#include "presentation/render/RenderQueue.hpp"
#include "native/graphics/GlApi.hpp"
#include <cstdint>
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>


namespace thkkd {

struct FontStyle {
    int size = 16;
    int weight = 400;
    int edge = 0;
    bool antialias = false;
    bool italic = false;
};

class TextAtlas {
public:
    TextAtlas();
    ~TextAtlas();

    static std::vector<std::uint8_t> read_font(const std::string& path);
    bool load_fonts(const std::vector<const char*>& system_fonts, std::vector<std::uint8_t> fallback);
    void attach_gl();
    void detach_gl();
    void reset_atlas();

    GLuint atlas_texture() const noexcept { return atlas_tex_; }

    int measure_width(const char* bytes, std::size_t len, bool is_utf8, const FontStyle& style);
    void emit_text(const char* bytes, std::size_t len, bool is_utf8,
                   const FontStyle& style,
                   int x, int y,
                   std::uint32_t rgba, std::uint32_t edge_rgba,
                   bool vertical, float dx, float dy,
                   std::vector<kaikeidou::RenderInstance>& out_instances);

    // Helper for drawing UTF-8 overlay labels (e.g. virtual buttons / FPS)
    void emit_utf8_label(const char* utf8, int size, int x, int y,
                         std::uint32_t rgba, std::uint32_t edge_rgba,
                         std::vector<kaikeidou::RenderInstance>& out_instances);

private:
    struct Impl;
    std::unique_ptr<Impl> impl_;
    GLuint atlas_tex_ = 0;
    int atlas_x_ = 1;
    int atlas_y_ = 1;
    int atlas_row_h_ = 0;

    struct GlyphRect {
        float u0 = 0, v0 = 0, du = 0, dv = 0;
        int w = 0, h = 0;
        bool valid = false;
    };
    struct GlyphEntry {
        int advance = 8;
        int pad = 4;
        bool packed = false;
        GlyphRect fill;
        GlyphRect stroke;
    };

    struct Bucket {
        int size = 16;
        int edge = 0;
        int descent = 2;
        bool antialias = false;
        std::unordered_map<std::uint32_t, GlyphEntry> glyphs;
    };
    std::unordered_map<std::uint64_t, Bucket> buckets_;

    Bucket& get_bucket(const FontStyle& style);
    const GlyphEntry& measure_glyph(Bucket& b, std::uint32_t cp);
    const GlyphEntry& ensure_packed(Bucket& b, std::uint32_t cp);
    GlyphRect alloc_rect(int w, int h);
};

} // namespace thkkd
