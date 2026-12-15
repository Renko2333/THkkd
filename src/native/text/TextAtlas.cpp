#include "native/text/TextAtlas.hpp"

#define STB_TRUETYPE_IMPLEMENTATION
#include "stb_truetype.h"

#include <algorithm>
#include <cmath>
#include <cstring>
#include <filesystem>
#include <fstream>

namespace {
inline void decode_text(const char* data, std::size_t len, std::vector<std::uint32_t>& out) {
    out.clear();
    std::size_t i = 0;
    while (i < len) {
        const auto b = static_cast<std::uint8_t>(data[i]);
        if (b < 0x80u) {
            out.push_back(b);
            ++i;
        } else if ((b & 0xE0u) == 0xC0u && i + 1 < len) {
            out.push_back(((b & 0x1Fu) << 6) | (static_cast<std::uint8_t>(data[i + 1]) & 0x3Fu));
            i += 2;
        } else if ((b & 0xF0u) == 0xE0u && i + 2 < len) {
            out.push_back(((b & 0x0Fu) << 12) | ((static_cast<std::uint8_t>(data[i + 1]) & 0x3Fu) << 6) |
                          (static_cast<std::uint8_t>(data[i + 2]) & 0x3Fu));
            i += 3;
        } else if ((b & 0xF8u) == 0xF0u && i + 3 < len) {
            out.push_back(((b & 0x07u) << 18) | ((static_cast<std::uint8_t>(data[i + 1]) & 0x3Fu) << 12) |
                          ((static_cast<std::uint8_t>(data[i + 2]) & 0x3Fu) << 6) |
                          (static_cast<std::uint8_t>(data[i + 3]) & 0x3Fu));
            i += 4;
        } else {
            out.push_back(0xFFFDu);
            ++i;
        }
    }
}
}
namespace thkkd {

namespace {
constexpr int kAtlasSize = 2048;
constexpr int kAtlasPad = 1;
}

std::vector<std::uint8_t> TextAtlas::read_font(const std::string& path) {
    std::ifstream in(std::filesystem::u8path(path), std::ios::binary | std::ios::ate);
    const auto sz = in.tellg();
    if (sz <= 0 || sz > 64 * 1024 * 1024) return {};
    std::vector<std::uint8_t> out(static_cast<std::size_t>(sz));
    in.seekg(0, std::ios::beg);
    if (!in.read(reinterpret_cast<char*>(out.data()), sz)) return {};
    return out;
}

struct TextAtlas::Impl {
    std::vector<std::uint8_t> primary_data;
    stbtt_fontinfo primary_font{};
    bool has_primary = false;

    std::vector<std::uint8_t> fallback_data;
    stbtt_fontinfo fallback_font{};
    bool has_fallback = false;

    std::vector<std::uint8_t> scratch_alpha;
    std::vector<std::uint8_t> scratch_rgba;
    std::vector<std::uint32_t> decode_buf;

    bool init_font_data(const std::vector<std::uint8_t>& data, stbtt_fontinfo& info) {
        if (data.empty()) return false;
        int offset = stbtt_GetFontOffsetForIndex(data.data(), 0);
        if (offset < 0) offset = 0;
        return stbtt_InitFont(&info, data.data(), offset) != 0;
    }

    const stbtt_fontinfo* pick_font(std::uint32_t cp, int& out_glyph) const {
        if (has_primary) {
            int g = stbtt_FindGlyphIndex(&primary_font, static_cast<int>(cp));
            if (g != 0) {
                out_glyph = g;
                return &primary_font;
            }
        }
        if (has_fallback) {
            int g = stbtt_FindGlyphIndex(&fallback_font, static_cast<int>(cp));
            if (g != 0) {
                out_glyph = g;
                return &fallback_font;
            }
        }
        if (has_primary) {
            out_glyph = 0;
            return &primary_font;
        }
        if (has_fallback) {
            out_glyph = 0;
            return &fallback_font;
        }
        out_glyph = 0;
        return nullptr;
    }
};

TextAtlas::TextAtlas() : impl_(std::make_unique<Impl>()) {
}
TextAtlas::~TextAtlas() {
    detach_gl();
}

bool TextAtlas::load_fonts(const std::vector<const char*>& system_fonts, std::vector<std::uint8_t> fallback) {
    for (const char* p : system_fonts) {
        auto bytes = read_font(p);
        if (impl_->init_font_data(bytes, impl_->primary_font)) {
            impl_->primary_data = std::move(bytes);
            impl_->has_primary = true;
            break;
        }
    }

    if (impl_->has_primary) {
        impl_->fallback_data = std::move(fallback);
        impl_->has_fallback = impl_->init_font_data(impl_->fallback_data, impl_->fallback_font);
    } else {
        impl_->primary_data = std::move(fallback);
        impl_->has_primary = impl_->init_font_data(impl_->primary_data, impl_->primary_font);
    }
    return impl_->has_primary;
}

void TextAtlas::attach_gl() {
    if (atlas_tex_ == 0) reset_atlas();
}

void TextAtlas::detach_gl() {
    if (atlas_tex_ != 0) {
        glDeleteTextures(1, &atlas_tex_);
        atlas_tex_ = 0;
    }
    buckets_.clear();
}

void TextAtlas::reset_atlas() {
    if (atlas_tex_ != 0) {
        glDeleteTextures(1, &atlas_tex_);
        atlas_tex_ = 0;
    }
    glGenTextures(1, &atlas_tex_);
    glBindTexture(GL_TEXTURE_2D, atlas_tex_);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

    std::vector<std::uint8_t> empty(static_cast<std::size_t>(kAtlasSize) * kAtlasSize * 4u, 0);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, kAtlasSize, kAtlasSize, 0, GL_RGBA, GL_UNSIGNED_BYTE, empty.data());

    atlas_x_ = kAtlasPad;
    atlas_y_ = kAtlasPad;
    atlas_row_h_ = 0;
    for (auto& [k, b] : buckets_) {
        (void)k;
        for (auto& [cp, g] : b.glyphs) {
            (void)cp;
            g.packed = false;
            g.fill = {};
            g.stroke = {};
        }
    }
}

TextAtlas::Bucket& TextAtlas::get_bucket(const FontStyle& style) {
    const int size = std::max(6, style.size);
    const int edge = std::max(0, style.edge);
    const std::uint64_t key = (static_cast<std::uint64_t>(size) & 0xFFFFull) |
                              ((static_cast<std::uint64_t>(edge) & 0xFFFFull) << 16) |
                              ((style.antialias ? 1ull : 0ull) << 32) | ((style.italic ? 1ull : 0ull) << 33);
    auto it = buckets_.find(key);
    if (it != buckets_.end()) return it->second;
    Bucket b;
    b.size = size;
    b.edge = edge;
    b.descent = std::max(2, static_cast<int>(std::ceil(size * 0.25)));
    b.antialias = style.antialias;
    return buckets_.emplace(key, std::move(b)).first->second;
}

const TextAtlas::GlyphEntry& TextAtlas::measure_glyph(Bucket& b, std::uint32_t cp) {
    auto it = b.glyphs.find(cp);
    if (it != b.glyphs.end()) return it->second;
    GlyphEntry e;
    e.pad = b.edge + 4;
    if (cp == ' ') {
        e.advance = std::max(3, b.size / 2);
    } else if (cp == '\t') {
        e.advance = std::max(8, b.size * 2);
    } else {
        int glyph = 0;
        const stbtt_fontinfo* font = impl_->pick_font(cp, glyph);
        if (font && glyph != 0) {
            const float scale = stbtt_ScaleForPixelHeight(font, static_cast<float>(b.size));
            int adv = 0, lsb = 0;
            stbtt_GetGlyphHMetrics(font, glyph, &adv, &lsb);
            e.advance = std::max(1, static_cast<int>(std::lround(adv * scale)));
        } else {
            e.advance = (cp >= 0x80u) ? b.size : std::max(4, b.size / 2);
        }
    }
    return b.glyphs.emplace(cp, e).first->second;
}

TextAtlas::GlyphRect TextAtlas::alloc_rect(int w, int h) {
    if (atlas_x_ + w + kAtlasPad > kAtlasSize) {
        atlas_x_ = kAtlasPad;
        atlas_y_ += atlas_row_h_ + kAtlasPad;
        atlas_row_h_ = 0;
    }
    if (atlas_y_ + h + kAtlasPad > kAtlasSize) {
        reset_atlas();
    }
    const int x = atlas_x_;
    const int y = atlas_y_;
    atlas_x_ += w + kAtlasPad;
    if (h > atlas_row_h_) atlas_row_h_ = h;
    GlyphRect r;
    r.u0 = static_cast<float>(x) / kAtlasSize;
    r.v0 = static_cast<float>(y) / kAtlasSize;
    r.du = static_cast<float>(w) / kAtlasSize;
    r.dv = static_cast<float>(h) / kAtlasSize;
    r.w = w;
    r.h = h;
    r.valid = true;

    // Remember pixel destination via reuse in ensure_packed
    return r;
}

const TextAtlas::GlyphEntry& TextAtlas::ensure_packed(Bucket& b, std::uint32_t cp) {
    measure_glyph(b, cp);
    auto& entry = b.glyphs[cp];
    if (entry.packed || atlas_tex_ == 0) return entry;
    if (cp == ' ' || cp == '\t' || cp == '\n' || cp == '\r') {
        entry.packed = true;
        return entry;
    }

    const int pad = b.edge + 4;
    const int gw = std::max(1, std::min(120, entry.advance + pad * 2));
    const int gh = std::max(1, std::min(120, b.size + pad * 2 + b.descent));
    const std::size_t npix = static_cast<std::size_t>(gw) * static_cast<std::size_t>(gh);
    impl_->scratch_alpha.assign(npix, 0);

    int glyph = 0;
    const stbtt_fontinfo* font = impl_->pick_font(cp, glyph);
    if (font && glyph != 0) {
        const float scale = stbtt_ScaleForPixelHeight(font, static_cast<float>(b.size));
        int ascent = 0, descent = 0, line_gap = 0;
        stbtt_GetFontVMetrics(font, &ascent, &descent, &line_gap);
        const int baseline_y = pad + std::max(1, static_cast<int>(std::lround(ascent * scale)));
        int ix0 = 0, iy0 = 0, ix1 = 0, iy1 = 0;
        stbtt_GetGlyphBitmapBox(font, glyph, scale, scale, &ix0, &iy0, &ix1, &iy1);
        const int bw = ix1 - ix0;
        const int bh = iy1 - iy0;
        if (bw > 0 && bh > 0) {
            std::vector<std::uint8_t> gbmp(static_cast<std::size_t>(bw) * static_cast<std::size_t>(bh), 0);
            stbtt_MakeGlyphBitmap(font, gbmp.data(), bw, bh, bw, scale, scale, glyph);
            const int dst_x0 = pad + ix0;
            const int dst_y0 = baseline_y + iy0;
            for (int row = 0; row < bh; ++row) {
                const int dy = dst_y0 + row;
                if (dy < 0 || dy >= gh) continue;
                for (int col = 0; col < bw; ++col) {
                    const int dx = dst_x0 + col;
                    if (dx < 0 || dx >= gw) continue;
                    impl_->scratch_alpha[dy * gw + dx] = gbmp[row * bw + col];
                }
            }
        }
    }

    glBindTexture(GL_TEXTURE_2D, atlas_tex_);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 4);

    if (b.edge > 0) {
        const int e = b.edge;
        impl_->scratch_rgba.resize(npix * 4u);
        for (int y = 0; y < gh; ++y) {
            for (int x = 0; x < gw; ++x) {
                std::uint8_t max_a = 0;
                for (int dy = -e; dy <= e; ++dy) {
                    const int yy = y + dy;
                    if (yy < 0 || yy >= gh) continue;
                    for (int dx = -e; dx <= e; ++dx) {
                        const int xx = x + dx;
                        if (xx < 0 || xx >= gw) continue;
                        if (!b.antialias) {
                            if (impl_->scratch_alpha[yy * gw + xx] >= 64) {
                                max_a = 255;
                                break;
                            }
                        } else if (dx * dx + dy * dy <= e * e + 1) {
                            max_a = std::max(max_a, impl_->scratch_alpha[yy * gw + xx]);
                        }
                    }
                    if (max_a == 255 && !b.antialias) break;
                }
                const std::size_t o = (static_cast<std::size_t>(y) * gw + x) * 4u;
                impl_->scratch_rgba[o + 0] = 255;
                impl_->scratch_rgba[o + 1] = 255;
                impl_->scratch_rgba[o + 2] = 255;
                impl_->scratch_rgba[o + 3] = b.antialias ? max_a : (max_a >= 64 ? 255 : 0);
            }
        }
        GlyphRect srect = alloc_rect(gw, gh);
        const int sx = static_cast<int>(std::lround(srect.u0 * kAtlasSize));
        const int sy = static_cast<int>(std::lround(srect.v0 * kAtlasSize));
        glTexSubImage2D(GL_TEXTURE_2D, 0, sx, sy, gw, gh, GL_RGBA, GL_UNSIGNED_BYTE, impl_->scratch_rgba.data());
        entry.stroke = srect;
    }

    impl_->scratch_rgba.resize(npix * 4u);
    for (std::size_t i = 0; i < npix; ++i) {
        std::uint8_t a = impl_->scratch_alpha[i];
        if (!b.antialias) {
            a = (a >= 112)
                    ? 255
                    : (a > 16 ? static_cast<std::uint8_t>(std::min(255, static_cast<int>(std::lround(a * 2.1))))
                              : 0);
        }
        const std::size_t o = i * 4u;
        impl_->scratch_rgba[o + 0] = 255;
        impl_->scratch_rgba[o + 1] = 255;
        impl_->scratch_rgba[o + 2] = 255;
        impl_->scratch_rgba[o + 3] = a;
    }
    GlyphRect frect = alloc_rect(gw, gh);
    const int fx = static_cast<int>(std::lround(frect.u0 * kAtlasSize));
    const int fy = static_cast<int>(std::lround(frect.v0 * kAtlasSize));
    glTexSubImage2D(GL_TEXTURE_2D, 0, fx, fy, gw, gh, GL_RGBA, GL_UNSIGNED_BYTE, impl_->scratch_rgba.data());
    entry.fill = frect;
    entry.pad = pad;
    entry.packed = true;
    return entry;
}

int TextAtlas::measure_width(const char* bytes, std::size_t len, const FontStyle& style) {
    Bucket& b = get_bucket(style);
    decode_text(bytes, len, impl_->decode_buf);
    int max_w = 1;
    int cur_w = 0;
    for (std::uint32_t cp : impl_->decode_buf) {
        if (cp == '\n') {
            max_w = std::max(max_w, cur_w);
            cur_w = 0;
            continue;
        }
        if (cp == '\r') continue;
        cur_w += measure_glyph(b, cp).advance;
    }
    return std::max(max_w, cur_w);
}

void TextAtlas::emit_text(const char* bytes, std::size_t len, const FontStyle& style, int x, int y,
                          std::uint32_t rgba, std::uint32_t edge_rgba, bool vertical, float dx, float dy,
                          std::vector<kaikeidou::RenderInstance>& out_instances) {
    if (!bytes || len == 0) return;
    Bucket& b = get_bucket(style);
    decode_text(bytes, len, impl_->decode_buf);
    const int pad = b.edge + 4;
    const int ox = x - pad + b.edge;
    const int oy = y - pad;

    auto push_glyph_rect = [&](const GlyphRect& rect, float px, float py, std::uint32_t col) {
        if (!rect.valid) return;
        kaikeidou::RenderInstance inst{};
        inst.x = px + rect.w * 0.5f;
        inst.y = py + rect.h * 0.5f;
        inst.w = static_cast<float>(rect.w);
        inst.h = static_cast<float>(rect.h);
        inst.angle = 0.0f;
        inst.u0 = rect.u0;
        inst.v0 = rect.v0;
        inst.du = rect.du;
        inst.dv = rect.dv;
        inst.rgba = col;
        inst.meta = 0u; // textured glyph (opaque=0, kind=0)
        inst.dx = dx;
        inst.dy = dy;
        out_instances.push_back(inst);
    };

    if (vertical) {
        int cy = oy;
        for (std::uint32_t cp : impl_->decode_buf) {
            if (cp == '\n' || cp == '\r') continue;
            const auto& g = ensure_packed(b, cp);
            if (b.edge > 0) push_glyph_rect(g.stroke, static_cast<float>(ox), static_cast<float>(cy), edge_rgba);
            push_glyph_rect(g.fill, static_cast<float>(ox), static_cast<float>(cy), rgba);
            cy += b.size;
        }
        return;
    }

    int line = 0;
    int pen_x = ox;
    for (std::uint32_t cp : impl_->decode_buf) {
        if (cp == '\n') {
            ++line;
            pen_x = ox;
            continue;
        }
        if (cp == '\r') continue;
        const auto& g = ensure_packed(b, cp);
        const float gy = static_cast<float>(oy + line * b.size);
        if (b.edge > 0) push_glyph_rect(g.stroke, static_cast<float>(pen_x), gy, edge_rgba);
        push_glyph_rect(g.fill, static_cast<float>(pen_x), gy, rgba);
        pen_x += g.advance;
    }
}

void TextAtlas::emit_utf8_label(const char* utf8, int size, int x, int y, std::uint32_t rgba,
                                std::uint32_t edge_rgba, std::vector<kaikeidou::RenderInstance>& out_instances) {
    if (!utf8 || !*utf8) return;
    FontStyle style;
    style.size = size;
    style.edge = edge_rgba != 0 ? 1 : 0;
    style.antialias = true;
    emit_text(utf8, std::strlen(utf8), style, x, y, rgba, edge_rgba, false, 0.0f, 0.0f, out_instances);
}

} // namespace thkkd
