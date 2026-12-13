#include "native/graphics/GlesRenderer.hpp"
#include <algorithm>
#include <cmath>
#include <cstring>

namespace thkkd {

namespace {

GLuint compile_shader(GLenum type, const char* src) {
    GLuint s = glCreateShader(type);
    glShaderSource(s, 1, &src, nullptr);
    glCompileShader(s);
    GLint ok = 0;
    glGetShaderiv(s, GL_COMPILE_STATUS, &ok);
    if (!ok) {
        glDeleteShader(s);
        return 0;
    }
    return s;
}

GLuint link_program(const char* vs_src, const char* fs_src) {
    GLuint vs = compile_shader(GL_VERTEX_SHADER, vs_src);
    GLuint fs = compile_shader(GL_FRAGMENT_SHADER, fs_src);
    if (!vs || !fs) {
        if (vs) glDeleteShader(vs);
        if (fs) glDeleteShader(fs);
        return 0;
    }
    GLuint prog = glCreateProgram();
    glAttachShader(prog, vs);
    glAttachShader(prog, fs);
    glLinkProgram(prog);
    glDeleteShader(vs);
    glDeleteShader(fs);
    GLint ok = 0;
    glGetProgramiv(prog, GL_LINK_STATUS, &ok);
    if (!ok) {
        glDeleteProgram(prog);
        return 0;
    }
    return prog;
}

constexpr const char* kInstVs = R"(#version 300 es
layout(location=0) in vec2 aCorner;
layout(location=1) in vec2 aPos;
layout(location=2) in vec2 aSize;
layout(location=3) in float aAngle;
layout(location=4) in vec4 aUVRect;
layout(location=5) in vec4 aColor;
layout(location=6) in uint aMeta;
layout(location=7) in vec2 aDelta;
uniform float uExtra;
uniform vec2 uHalfSize;
out vec2 vTexCoord;
out vec4 vColor;
out vec2 vLocalPos;
flat out vec4 vBoxInfo;
flat out uint vMeta;
flat out float vRadius;
void main(){
  uint kind=(aMeta>>1u)&7u;
  vec2 scaled=aCorner*aSize;
  vec2 pos=aPos+aDelta*uExtra;
  if(kind<2u&&aAngle!=0.0){
    float c=cos(aAngle),s=sin(aAngle);
    pos+=vec2(scaled.x*c-scaled.y*s,scaled.x*s+scaled.y*c);
  }else{
    pos+=scaled;
  }
  gl_Position=vec4(pos.x/uHalfSize.x-1.0,1.0-pos.y/uHalfSize.y,0.0,1.0);
  vTexCoord=aUVRect.xy+(aCorner+0.5)*aUVRect.zw;
  vBoxInfo=aUVRect;
  vColor=aColor;
  vLocalPos=scaled;
  vMeta=aMeta;
  vRadius=aAngle;
}
)";

constexpr const char* kInstFs = R"(#version 300 es
precision mediump float;
uniform sampler2D uImage;
in vec2 vTexCoord;
in vec4 vColor;
in vec2 vLocalPos;
flat in vec4 vBoxInfo;
flat in uint vMeta;
flat in float vRadius;
out vec4 outputColor;
void main(){
  uint kind=(vMeta>>1u)&7u;
  if(kind==1u){
    outputColor=vColor;
    return;
  }
  if(kind==4u||kind==5u){
    vec2 halfExt=vBoxInfo.xy;
    float rad=min(vRadius,min(halfExt.x,halfExt.y));
    vec2 q=abs(vLocalPos)-(halfExt-vec2(rad));
    float d=length(max(q,0.0))+min(max(q.x,q.y),0.0)-rad;
    if(kind==4u){
      float a=clamp(0.75-d,0.0,1.0);
      if(a<=0.0)discard;
      outputColor=vec4(vColor.rgb,vColor.a*a);
    }else{
      float halfW=max(0.5,vBoxInfo.z*0.5);
      float a=clamp(1.0-abs(d+halfW)/max(halfW,0.75),0.0,1.0);
      if(a<=0.0)discard;
      outputColor=vec4(vColor.rgb,vColor.a*a);
    }
    return;
  }
  if(kind>=2u){
    float d=length(vLocalPos);
    float r=max(vRadius,0.5);
    if(kind==2u){
      float alpha=clamp(r+0.5-d,0.0,1.0);
      if(alpha<=0.0)discard;
      outputColor=vec4(vColor.rgb,vColor.a*alpha);
    }else{
      float alpha=clamp(1.0-abs(d-r),0.0,1.0);
      if(alpha<=0.0)discard;
      outputColor=vec4(vColor.rgb,vColor.a*alpha);
    }
    return;
  }
  vec4 t=texture(uImage,vTexCoord);
  float opaque=float(vMeta&1u);
  outputColor=vec4(t.rgb*vColor.rgb,mix(t.a,1.0,opaque)*vColor.a);
}
)";

constexpr const char* kFreeVs = R"(#version 300 es
layout(location=0) in vec2 aPos;
layout(location=1) in vec2 aDepth;
layout(location=2) in vec2 aUV;
layout(location=3) in vec4 aColor;
layout(location=4) in uint aMeta;
layout(location=5) in vec2 aDelta;
uniform float uExtra;
out vec2 vTexCoord;
out vec4 vColor;
flat out uint vMeta;
void main(){
  vec2 p=aPos+aDelta*uExtra;
  gl_Position=vec4((p.x/320.0-1.0)*aDepth.x,(1.0-p.y/240.0)*aDepth.x,(aDepth.y*2.0-1.0)*aDepth.x,aDepth.x);
  vTexCoord=aUV;
  vColor=aColor;
  vMeta=aMeta;
}
)";

constexpr const char* kFreeFs = R"(#version 300 es
precision mediump float;
uniform sampler2D uImage;
in vec2 vTexCoord;
in vec4 vColor;
flat in uint vMeta;
out vec4 outputColor;
void main(){
  vec4 t=texture(uImage,vTexCoord);
  float opaque=float(vMeta&1u);
  outputColor=vec4(t.rgb*vColor.rgb,mix(t.a,1.0,opaque)*vColor.a);
}
)";

void setup_inst_vao(GLuint vao, GLuint quad_vbo, GLuint inst_vbo) {
    constexpr GLsizei kStride = sizeof(kaikeidou::RenderInstance); // 52 bytes
    glBindVertexArray(vao);
    glBindBuffer(GL_ARRAY_BUFFER, quad_vbo);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 0, nullptr);
    glVertexAttribDivisor(0, 0);

    glBindBuffer(GL_ARRAY_BUFFER, inst_vbo);
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, kStride, reinterpret_cast<const void*>(0));
    glVertexAttribDivisor(1, 1);

    glEnableVertexAttribArray(2);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, kStride, reinterpret_cast<const void*>(8));
    glVertexAttribDivisor(2, 1);

    glEnableVertexAttribArray(3);
    glVertexAttribPointer(3, 1, GL_FLOAT, GL_FALSE, kStride, reinterpret_cast<const void*>(16));
    glVertexAttribDivisor(3, 1);

    glEnableVertexAttribArray(4);
    glVertexAttribPointer(4, 4, GL_FLOAT, GL_FALSE, kStride, reinterpret_cast<const void*>(20));
    glVertexAttribDivisor(4, 1);

    glEnableVertexAttribArray(5);
    glVertexAttribPointer(5, 4, GL_UNSIGNED_BYTE, GL_TRUE, kStride, reinterpret_cast<const void*>(36));
    glVertexAttribDivisor(5, 1);

    glEnableVertexAttribArray(6);
    glVertexAttribIPointer(6, 1, GL_UNSIGNED_INT, kStride, reinterpret_cast<const void*>(40));
    glVertexAttribDivisor(6, 1);

    glEnableVertexAttribArray(7);
    glVertexAttribPointer(7, 2, GL_FLOAT, GL_FALSE, kStride, reinterpret_cast<const void*>(44));
    glVertexAttribDivisor(7, 1);
}

} // namespace

GlesRenderer::GlesRenderer() = default;
GlesRenderer::~GlesRenderer() { shutdown(); }

bool GlesRenderer::init(TextAtlas* text_atlas) {
    shutdown();
    text_atlas_ = text_atlas;

    inst_prog_ = link_program(kInstVs, kInstFs);
    free_prog_ = link_program(kFreeVs, kFreeFs);
    if (!inst_prog_ || !free_prog_) {
        shutdown();
        return false;
    }
    inst_extra_loc_ = glGetUniformLocation(inst_prog_, "uExtra");
    inst_half_loc_ = glGetUniformLocation(inst_prog_, "uHalfSize");
    free_extra_loc_ = glGetUniformLocation(free_prog_, "uExtra");

    static const float kQuad[8] = { -0.5f, -0.5f, 0.5f, -0.5f, -0.5f, 0.5f, 0.5f, 0.5f };
    glGenBuffers(1, &quad_vbo_);
    glBindBuffer(GL_ARRAY_BUFFER, quad_vbo_);
    glBufferData(GL_ARRAY_BUFFER, sizeof(kQuad), kQuad, GL_STATIC_DRAW);

    glGenBuffers(1, &inst_vbo_);
    glGenVertexArrays(1, &inst_vao_);
    setup_inst_vao(inst_vao_, quad_vbo_, inst_vbo_);

    glGenBuffers(1, &text_vbo_);
    glGenVertexArrays(1, &text_vao_);
    setup_inst_vao(text_vao_, quad_vbo_, text_vbo_);

    glGenBuffers(1, &ui_vbo_);
    glGenVertexArrays(1, &ui_vao_);
    setup_inst_vao(ui_vao_, quad_vbo_, ui_vbo_);

    constexpr GLsizei kFreeStride = sizeof(kaikeidou::FreeVertex); // 40 bytes
    glGenBuffers(1, &free_vbo_);
    glGenVertexArrays(1, &free_vao_);
    glBindVertexArray(free_vao_);
    glBindBuffer(GL_ARRAY_BUFFER, free_vbo_);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, kFreeStride, reinterpret_cast<const void*>(0));
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, kFreeStride, reinterpret_cast<const void*>(8));
    glEnableVertexAttribArray(2);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, kFreeStride, reinterpret_cast<const void*>(16));
    glEnableVertexAttribArray(3);
    glVertexAttribPointer(3, 4, GL_UNSIGNED_BYTE, GL_TRUE, kFreeStride, reinterpret_cast<const void*>(24));
    glEnableVertexAttribArray(4);
    glVertexAttribIPointer(4, 1, GL_UNSIGNED_INT, kFreeStride, reinterpret_cast<const void*>(28));
    glEnableVertexAttribArray(5);
    glVertexAttribPointer(5, 2, GL_FLOAT, GL_FALSE, kFreeStride, reinterpret_cast<const void*>(32));

    glBindVertexArray(0);

    static const std::uint8_t kWhite[4] = { 255, 255, 255, 255 };
    white_tex_id_ = create_texture(1, 1, kWhite); // tex_id = 1 (matches kWhiteTexId)

    if (text_atlas_) text_atlas_->attach_gl();

    glEnable(GL_BLEND);
    glEnable(GL_SCISSOR_TEST);
    glDisable(GL_DEPTH_TEST);
    return true;
}

void GlesRenderer::shutdown() {
    for (std::size_t i = 1; i < textures_.size(); ++i) {
        if (textures_[i]) glDeleteTextures(1, &textures_[i]);
    }
    textures_.assign(1, 0);
    white_tex_id_ = 0;

    if (text_atlas_) text_atlas_->detach_gl();

    auto del_buf = [](GLuint& b) { if (b) { glDeleteBuffers(1, &b); b = 0; } };
    auto del_vao = [](GLuint& v) { if (v) { glDeleteVertexArrays(1, &v); v = 0; } };
    del_vao(inst_vao_); del_vao(text_vao_); del_vao(free_vao_); del_vao(ui_vao_);
    del_buf(quad_vbo_); del_buf(inst_vbo_); del_buf(text_vbo_); del_buf(free_vbo_); del_buf(ui_vbo_);
    if (inst_prog_) { glDeleteProgram(inst_prog_); inst_prog_ = 0; }
    if (free_prog_) { glDeleteProgram(free_prog_); free_prog_ = 0; }
    uploaded_serial_ = UINT32_MAX;
}

std::uint32_t GlesRenderer::create_texture(int w, int h, const std::uint8_t* rgba, std::uint32_t restore_id) {
    GLuint tex = 0;
    glGenTextures(1, &tex);
    glBindTexture(GL_TEXTURE_2D, tex);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 4);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, rgba);
    if (restore_id) {
        if (textures_.size() <= restore_id) textures_.resize(restore_id + 1);
        textures_[restore_id] = tex;
        return restore_id;
    }
    textures_.push_back(tex);
    return static_cast<std::uint32_t>(textures_.size() - 1);
}

void GlesRenderer::update_texture(std::uint32_t tex_id, int w, int h, const std::uint8_t* rgba) {
    if (tex_id == 0 || tex_id >= textures_.size() || textures_[tex_id] == 0) return;
    glBindTexture(GL_TEXTURE_2D, textures_[tex_id]);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 4);
    glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, w, h, GL_RGBA, GL_UNSIGNED_BYTE, rgba);
}

void GlesRenderer::delete_texture(std::uint32_t tex_id) {
    if (tex_id <= 1 || tex_id >= textures_.size()) return;
    if (textures_[tex_id]) {
        glDeleteTextures(1, &textures_[tex_id]);
        textures_[tex_id] = 0;
    }
}

void GlesRenderer::set_screen_size(int width, int height, Rect viewport) {
    screen_w_ = width;
    screen_h_ = height;
    vp_x_ = int(viewport.x);
    vp_y_ = height - int(viewport.y + viewport.h);
    vp_w_ = int(viewport.w);
    vp_h_ = int(viewport.h);
}

void GlesRenderer::present(const kaikeidou::RenderQueue& queue,
                           float extra_alpha,
                           const ResolveFontFn& resolve_font,
                           const std::vector<VirtualButtonVisual>& overlay_buttons,
                           const char* fps_text) {
    const std::uint32_t serial = queue.header.frame_serial;
    if (uploaded_serial_ != serial) {
        uploaded_serial_ = serial;
        if (!queue.instances.empty()) {
            glBindBuffer(GL_ARRAY_BUFFER, inst_vbo_);
            glBufferData(GL_ARRAY_BUFFER,
                         static_cast<GLsizeiptr>(queue.instances.size() * sizeof(kaikeidou::RenderInstance)),
                         queue.instances.data(), GL_STREAM_DRAW);
        }
        if (!queue.free_verts.empty()) {
            glBindBuffer(GL_ARRAY_BUFFER, free_vbo_);
            glBufferData(GL_ARRAY_BUFFER,
                         static_cast<GLsizeiptr>(queue.free_verts.size() * sizeof(kaikeidou::FreeVertex)),
                         queue.free_verts.data(), GL_STREAM_DRAW);
        }

        text_batches_.resize(queue.text_cmds.size());
        text_instances_.clear();
        if (!queue.text_cmds.empty() && text_atlas_) {
            for (std::size_t i = 0; i < queue.text_cmds.size(); ++i) {
                const auto& cmd = queue.text_cmds[i];
                const std::uint32_t start = static_cast<std::uint32_t>(text_instances_.size());
                const char* ptr = queue.text_arena.data() + cmd.text_off;
                const FontStyle style = resolve_font ? resolve_font(cmd.font, cmd.default_size) : FontStyle{};
                const bool is_utf8 = (cmd.flags & 256u) != 0;
                const bool vertical = (cmd.flags & 1u) != 0;
                text_atlas_->emit_text(ptr, cmd.text_len, is_utf8, style,
                                       cmd.x, cmd.y, cmd.rgba, cmd.edge_rgba,
                                       vertical, cmd.dx, cmd.dy, text_instances_);
                text_batches_[i] = { start, static_cast<std::uint32_t>(text_instances_.size()) - start };
            }
            if (!text_instances_.empty()) {
                glBindBuffer(GL_ARRAY_BUFFER, text_vbo_);
                glBufferData(GL_ARRAY_BUFFER,
                             static_cast<GLsizeiptr>(text_instances_.size() * sizeof(kaikeidou::RenderInstance)),
                             text_instances_.data(), GL_STREAM_DRAW);
            }
        }
    }

    glViewport(0, 0, screen_w_, screen_h_);
    glScissor(0, 0, screen_w_, screen_h_);
    glClearColor(0.018f, 0.044f, 0.085f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    glViewport(vp_x_, vp_y_, vp_w_, vp_h_);
    glScissor(vp_x_, vp_y_, vp_w_, vp_h_);
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    const float extra = queue.header.high_refresh ? std::clamp(extra_alpha, 0.0f, 1.0f) : 0.0f;

    int cur_prog = 0; // 1 = inst, 2 = free
    GLuint cur_vao = 0;
    GLuint cur_tex = 0;
    GLenum cur_eq = 0;
    GLenum cur_src = 0;
    GLenum cur_dst = 0;
    std::uint32_t cur_area_xy = UINT32_MAX;
    std::uint32_t cur_area_wh = UINT32_MAX;

    auto apply_blend_area = [&](std::uint32_t mode, std::uint32_t area_xy, std::uint32_t area_wh) {
        const GLenum next_eq = (mode == 3u) ? GL_FUNC_REVERSE_SUBTRACT : GL_FUNC_ADD;
        const GLenum next_src = (mode == 4u) ? GL_ZERO : GL_SRC_ALPHA;
        const GLenum next_dst = (mode == 4u) ? GL_SRC_COLOR
                              : ((mode == 2u || mode == 3u) ? GL_ONE : GL_ONE_MINUS_SRC_ALPHA);
        if (cur_eq != next_eq) { cur_eq = next_eq; glBlendEquation(next_eq); }
        if (cur_src != next_src || cur_dst != next_dst) {
            cur_src = next_src; cur_dst = next_dst;
            glBlendFunc(next_src, next_dst);
        }
        if (cur_area_xy != area_xy || cur_area_wh != area_wh) {
            cur_area_xy = area_xy; cur_area_wh = area_wh;
            const int sx640 = static_cast<int>(area_xy & 0xffffu);
            const int sy480 = static_cast<int>(area_xy >> 16);
            const int sw640 = static_cast<int>(area_wh & 0xffffu);
            const int sh480 = static_cast<int>(area_wh >> 16);
            const int px = vp_x_ + static_cast<int>(std::floor(sx640 * (vp_w_ / 640.0)));
            const int py = vp_y_ + static_cast<int>(std::floor(sy480 * (vp_h_ / 480.0)));
            const int pw = std::max(0, static_cast<int>(std::ceil(sw640 * (vp_w_ / 640.0))));
            const int ph = std::max(0, static_cast<int>(std::ceil(sh480 * (vp_h_ / 480.0))));
            glScissor(px, py, pw, ph);
        }
    };

    for (const auto& batch : queue.batches) {
        if (batch.count == 0) continue;
        apply_blend_area(batch.blend, batch.area_xy, batch.area_wh);

        if (batch.kind == kaikeidou::RenderQueue::BATCH_FREE_TRIS) {
            const GLuint tex = (batch.tex_id < textures_.size()) ? textures_[batch.tex_id] : 0;
            if (!tex) continue;
            if (cur_prog != 2) {
                cur_prog = 2;
                glUseProgram(free_prog_);
                glUniform1f(free_extra_loc_, extra);
            }
            if (cur_vao != free_vao_) { cur_vao = free_vao_; glBindVertexArray(free_vao_); }
            if (cur_tex != tex) { cur_tex = tex; glBindTexture(GL_TEXTURE_2D, tex); }
            glDrawArrays(GL_TRIANGLES, static_cast<GLint>(batch.first), static_cast<GLsizei>(batch.count));
        } else if (batch.kind == kaikeidou::RenderQueue::BATCH_TEXT) {
            if (batch.first >= text_batches_.size() || !text_atlas_ || !text_atlas_->atlas_texture()) continue;
            const auto& slice = text_batches_[batch.first];
            if (slice.count == 0) continue;
            if (cur_prog != 1) {
                cur_prog = 1;
                glUseProgram(inst_prog_);
                glUniform1f(inst_extra_loc_, extra);
                glUniform2f(inst_half_loc_, 320.0f, 240.0f);
            }
            if (cur_vao != text_vao_) { cur_vao = text_vao_; glBindVertexArray(text_vao_); }
            const GLuint atex = text_atlas_->atlas_texture();
            if (cur_tex != atex) { cur_tex = atex; glBindTexture(GL_TEXTURE_2D, atex); }
            {
                constexpr GLsizei kStride = sizeof(kaikeidou::RenderInstance);
                const std::uintptr_t base = static_cast<std::uintptr_t>(slice.first) * kStride;
                glBindBuffer(GL_ARRAY_BUFFER, text_vbo_);
                glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, kStride, reinterpret_cast<const void*>(base + 0));
                glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, kStride, reinterpret_cast<const void*>(base + 8));
                glVertexAttribPointer(3, 1, GL_FLOAT, GL_FALSE, kStride, reinterpret_cast<const void*>(base + 16));
                glVertexAttribPointer(4, 4, GL_FLOAT, GL_FALSE, kStride, reinterpret_cast<const void*>(base + 20));
                glVertexAttribPointer(5, 4, GL_UNSIGNED_BYTE, GL_TRUE, kStride, reinterpret_cast<const void*>(base + 36));
                glVertexAttribIPointer(6, 1, GL_UNSIGNED_INT, kStride, reinterpret_cast<const void*>(base + 40));
                glVertexAttribPointer(7, 2, GL_FLOAT, GL_FALSE, kStride, reinterpret_cast<const void*>(base + 44));
                glDrawArraysInstanced(GL_TRIANGLE_STRIP, 0, 4, static_cast<GLsizei>(slice.count));
            }
        } else {
            const GLuint tex = (batch.tex_id < textures_.size()) ? textures_[batch.tex_id] : 0;
            if (!tex) continue;
            if (cur_prog != 1) {
                cur_prog = 1;
                glUseProgram(inst_prog_);
                glUniform1f(inst_extra_loc_, extra);
                glUniform2f(inst_half_loc_, 320.0f, 240.0f);
            }
            if (cur_vao != inst_vao_) { cur_vao = inst_vao_; glBindVertexArray(inst_vao_); }
            if (cur_tex != tex) { cur_tex = tex; glBindTexture(GL_TEXTURE_2D, tex); }
            constexpr GLsizei kStride = sizeof(kaikeidou::RenderInstance);
            const std::uintptr_t base = static_cast<std::uintptr_t>(batch.first) * kStride;
            glBindBuffer(GL_ARRAY_BUFFER, inst_vbo_);
            glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, kStride, reinterpret_cast<const void*>(base + 0));
            glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, kStride, reinterpret_cast<const void*>(base + 8));
            glVertexAttribPointer(3, 1, GL_FLOAT, GL_FALSE, kStride, reinterpret_cast<const void*>(base + 16));
            glVertexAttribPointer(4, 4, GL_FLOAT, GL_FALSE, kStride, reinterpret_cast<const void*>(base + 20));
            glVertexAttribPointer(5, 4, GL_UNSIGNED_BYTE, GL_TRUE, kStride, reinterpret_cast<const void*>(base + 36));
            glVertexAttribIPointer(6, 1, GL_UNSIGNED_INT, kStride, reinterpret_cast<const void*>(base + 40));
            glVertexAttribPointer(7, 2, GL_FLOAT, GL_FALSE, kStride, reinterpret_cast<const void*>(base + 44));
            glDrawArraysInstanced(GL_TRIANGLE_STRIP, 0, 4, static_cast<GLsizei>(batch.count));
        }
    }

    // Draw FPS inside 4:3 viewport if game requested FPS
    if (fps_text && *fps_text && text_atlas_ && text_atlas_->atlas_texture()) {
        ui_instances_.clear();
        text_atlas_->emit_utf8_label(fps_text, 14, 568, 463, 0xffffffffu, 0xff000000u, ui_instances_);
        if (!ui_instances_.empty()) {
            glScissor(vp_x_, vp_y_, vp_w_, vp_h_);
            glBlendEquation(GL_FUNC_ADD);
            glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
            glUseProgram(inst_prog_);
            glUniform1f(inst_extra_loc_, 0.0f);
            glUniform2f(inst_half_loc_, 320.0f, 240.0f);
            glBindVertexArray(ui_vao_);
            glBindBuffer(GL_ARRAY_BUFFER, ui_vbo_);
            glBufferData(GL_ARRAY_BUFFER,
                         static_cast<GLsizeiptr>(ui_instances_.size() * sizeof(kaikeidou::RenderInstance)),
                         ui_instances_.data(), GL_STREAM_DRAW);
            setup_inst_vao(ui_vao_, quad_vbo_, ui_vbo_);
            glBindTexture(GL_TEXTURE_2D, text_atlas_->atlas_texture());
            glDrawArraysInstanced(GL_TRIANGLE_STRIP, 0, 4, static_cast<GLsizei>(ui_instances_.size()));
        }
    }

    if (!overlay_buttons.empty() && white_tex_id_ < textures_.size()) {
        glViewport(0, 0, screen_w_, screen_h_);
        glScissor(0, 0, screen_w_, screen_h_);
        glBlendEquation(GL_FUNC_ADD);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glUseProgram(inst_prog_);
        glUniform1f(inst_extra_loc_, 0.0f);
        glUniform2f(inst_half_loc_, screen_w_ * 0.5f, screen_h_ * 0.5f);

        const float sw = static_cast<float>(screen_w_);
        const float sh = static_cast<float>(screen_h_);
        ui_instances_.clear();
        for (const auto& btn : overlay_buttons) {
            const float cx = (btn.x + btn.w * .5f) * sw;
            const float cy = (btn.y + btn.h * .5f) * sh;
            const float width = btn.w * sw, height = btn.h * sh;
            const float radius = width * .17f;
            const float stroke = std::max(2.f, width * .02f);
            const auto fill = btn.active ? 0xff302922u : 0xff201610u;
            const auto rim = btn.active ? 0xffacd8ebu : btn.editable ? 0xffccbb8eu : 0xaa736255u;
            ui_instances_.push_back({cx, cy, width + 2, height + 2, radius, width / 2, height / 2,
                                     0, 0, fill, 4u << 1, 0, 0});
            ui_instances_.push_back({cx, cy, width + 2, height + 2, radius, width / 2, height / 2,
                                     stroke, 0, rim, 5u << 1, 0, 0});
        }
        if (!ui_instances_.empty()) {
            glBindVertexArray(ui_vao_);
            glBindBuffer(GL_ARRAY_BUFFER, ui_vbo_);
            glBufferData(GL_ARRAY_BUFFER,
                         static_cast<GLsizeiptr>(ui_instances_.size() * sizeof(kaikeidou::RenderInstance)),
                         ui_instances_.data(), GL_STREAM_DRAW);
            setup_inst_vao(ui_vao_, quad_vbo_, ui_vbo_);
            glBindTexture(GL_TEXTURE_2D, textures_[white_tex_id_]);
            glDrawArraysInstanced(GL_TRIANGLE_STRIP, 0, 4, static_cast<GLsizei>(ui_instances_.size()));
        }

        if (text_atlas_ && text_atlas_->atlas_texture()) {
            ui_instances_.clear();
            FontStyle label_style{};
            label_style.edge = 0;
            label_style.antialias = true;
            for (const auto& btn : overlay_buttons) {
                const float cx = (btn.x + btn.w * .5f) * sw;
                const float cy = (btn.y + btn.h * .5f) * sh;
                const float size = btn.h * sh;
                auto line = [&](const char* text, float scale, float offset, std::uint32_t color) {
                    label_style.size = std::clamp(int(std::round(size * scale)), 12, 42);
                    const int width = text_atlas_->measure_width(text, std::strlen(text), true, label_style);
                    const int x = int(std::round(cx - width * .5f));
                    const int y = int(std::round(cy + size * offset - label_style.size * .54f));
                    text_atlas_->emit_text(text, std::strlen(text), true, label_style, x, y, color, 0,
                                           false, 0, 0, ui_instances_);
                };
                line(btn.label, .237f, btn.key ? -.122f : 0, btn.active ? 0xffbde2f3u : 0xffe9eeefu);
                if (btn.key) line(btn.key, .172f, .163f, btn.active ? 0xffb2cdddu : 0xffbaa897u);
            }
            if (!ui_instances_.empty()) {
                glBindVertexArray(ui_vao_);
                glBindBuffer(GL_ARRAY_BUFFER, ui_vbo_);
                glBufferData(GL_ARRAY_BUFFER,
                             static_cast<GLsizeiptr>(ui_instances_.size() * sizeof(kaikeidou::RenderInstance)),
                             ui_instances_.data(), GL_STREAM_DRAW);
                setup_inst_vao(ui_vao_, quad_vbo_, ui_vbo_);
                glBindTexture(GL_TEXTURE_2D, text_atlas_->atlas_texture());
                glDrawArraysInstanced(GL_TRIANGLE_STRIP, 0, 4, static_cast<GLsizei>(ui_instances_.size()));
            }
        }
    }

    glBindVertexArray(0);
}

} // namespace thkkd
