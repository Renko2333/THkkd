#include "native/NativeBackend.hpp"
#include <algorithm>
#include <cstring>
#include <fstream>

namespace thkkd {

namespace {
std::int32_t as_i32(std::uint32_t v) noexcept { return static_cast<std::int32_t>(v); }
} // namespace

NativeBackend::NativeBackend(kaikeidou::GameRunner& core,
                                 AssetStore& assets,
                                 GlesRenderer& renderer,
                                 TextAtlas& text,
                                 AudioEngine& audio)
    : core_(core), assets_(assets), renderer_(renderer), text_(text), audio_(audio) {
    fonts_[0] = FontStyle{16, 400, 0, false, false};
    fonts_[0xffffffffu] = FontStyle{12, 400, 1, true, false};
}

NativeBackend::~NativeBackend() {
    clear_runtime_resources();
}

void NativeBackend::clear_runtime_resources() {
    for (auto& [h, gh] : graphs_) {
        (void)h;
        if (gh.video) gh.video->close();
        if (gh.owns_texture && gh.tex_id > 1) renderer_.delete_texture(gh.tex_id);
    }
    graphs_.clear();
    for (auto& [path, tex_id] : cached_image_tex_) {
        (void)path;
        if (tex_id > 1) renderer_.delete_texture(tex_id);
    }
    cached_image_tex_.clear();
    for (auto& [dx_h, au_h] : sound_map_) {
        (void)dx_h;
        audio_.delete_sound(au_h);
    }
    sound_map_.clear();
    fonts_.clear();
    fonts_[0] = FontStyle{16, 400, 0, false, false};
    fonts_[0xffffffffu] = FontStyle{12, 400, 1, true, false};
    next_handle_ = 1;
    default_font_size_ = 16;
}

std::uint32_t NativeBackend::load_image_texture(const AssetEntry& entry, int& out_w, int& out_h) {
    std::ifstream in(entry.disk_path, std::ios::binary);
    if (!in.is_open()) return 0;
    std::uint8_t header[13]{};
    in.read(reinterpret_cast<char*>(header), 13);
    if (!in.good() || std::memcmp(header, "THIM", 4) != 0) return 0;
    std::uint32_t uw = 0, uh = 0;
    std::memcpy(&uw, header + 4, 4);
    std::memcpy(&uh, header + 8, 4);
    if (uw == 0 || uh == 0 || uw > 8192 || uh > 8192) return 0;
    std::vector<std::uint8_t> pixels(static_cast<std::size_t>(uw) * static_cast<std::size_t>(uh) * 4u);
    in.read(reinterpret_cast<char*>(pixels.data()), static_cast<std::streamsize>(pixels.size()));
    if (!in.good()) return 0;

    out_w = static_cast<int>(uw);
    out_h = static_cast<int>(uh);
    const std::uint32_t tex_id = renderer_.create_texture(out_w, out_h, pixels.data());
    cached_image_tex_[entry.rel_path] = tex_id;
    return tex_id;
}

void NativeBackend::sync_video_handle(std::uint32_t handle, GraphHandle& gh) {
    if (!gh.video) return;
    if (gh.video->consume_frame(video_upload_scratch_, *(int*)&gh.w, *(int*)&gh.h)) {
        // Note: VideoStream::consume_frame populates int w, h; convert cleanly
    }
}

void NativeBackend::sync_videos() {
    for (auto& [handle, gh] : graphs_) {
        if (!gh.video) continue;
        int vw = 0, vh = 0;
        if (gh.video->consume_frame(video_upload_scratch_, vw, vh) && vw > 0 && vh > 0) {
            if (!gh.video_dims_set || static_cast<int>(gh.w) != vw || static_cast<int>(gh.h) != vh) {
                if (gh.tex_id <= 1) {
                    gh.tex_id = renderer_.create_texture(vw, vh, video_upload_scratch_.data());
                    gh.owns_texture = true;
                } else {
                    renderer_.update_texture(gh.tex_id, vw, vh, video_upload_scratch_.data());
                }
                gh.w = static_cast<float>(vw);
                gh.h = static_cast<float>(vh);
                gh.video_dims_set = true;
                core_.set_graph_meta(handle, gh.tex_id, gh.w, gh.h, 0.0f, 0.0f, 1.0f, 1.0f, false, true);
            } else {
                renderer_.update_texture(gh.tex_id, vw, vh, video_upload_scratch_.data());
            }
        } else if (!gh.video_dims_set && gh.video->width() > 0 && gh.video->height() > 0) {
            gh.w = static_cast<float>(gh.video->width());
            gh.h = static_cast<float>(gh.video->height());
            core_.set_graph_meta(handle, gh.tex_id, gh.w, gh.h, 0.0f, 0.0f, 1.0f, 1.0f, false, true);
        }
    }
}

void NativeBackend::suspend_media() {
    audio_.suspend();
    for (auto& [h, gh] : graphs_) {
        (void)h;
        if (gh.video && gh.video->is_playing()) {
            gh.video->pause();
        }
    }
}

void NativeBackend::resume_media() {
    audio_.resume();
}

FontStyle NativeBackend::resolve_font(std::uint32_t handle, int default_size) const {
    auto it = fonts_.find(handle);
    if (it != fonts_.end()) return it->second;
    FontStyle fs = fonts_.at(0);
    fs.size = default_size > 0 ? default_size : default_font_size_;
    return fs;
}

void NativeBackend::read_div_handles(std::uint32_t* out, std::uint32_t count) {
    const std::uint32_t n = std::min<std::uint32_t>(count, static_cast<std::uint32_t>(div_handles_.size()));
    for (std::uint32_t i = 0; i < n; ++i) out[i] = div_handles_[i];
}

void NativeBackend::on_file_saved(const char* /*path*/) {}

std::int32_t NativeBackend::platform_call(
    std::uint32_t api,
    const std::uint32_t* args, std::uint32_t arg_count,
    const std::string_view* texts, std::uint32_t text_count,
    const std::uint8_t* /*bytes*/, std::uint32_t /*byte_count*/) {

    auto arg = [&](std::uint32_t i) -> std::uint32_t { return i < arg_count ? args[i] : 0u; };
    auto txt = [&](std::uint32_t i) -> std::string {
        return i < text_count ? std::string(texts[i]) : std::string();
    };

    switch (api) {
    case 0x43c090: { // LoadGraph / movie
        const std::string name = txt(0);
        const AssetEntry* entry = assets_.find(name);
        if (!entry) {
            error_ = "Missing asset: " + name;
            return -1;
        }
        const std::uint32_t handle = next_handle_++;
        if (entry->is_image) {
            auto cit = cached_image_tex_.find(entry->rel_path);
            std::uint32_t tex_id = 0;
            int iw = 0, ih = 0;
            if (cit != cached_image_tex_.end()) {
                tex_id = cit->second;
                // Read dims quickly from existing graph or .thimg header
                std::ifstream in(entry->disk_path, std::ios::binary);
                std::uint8_t h[13]{};
                if (in.read(reinterpret_cast<char*>(h), 13)) {
                    std::uint32_t uw = 0, uh = 0;
                    std::memcpy(&uw, h + 4, 4);
                    std::memcpy(&uh, h + 8, 4);
                    iw = static_cast<int>(uw);
                    ih = static_cast<int>(uh);
                }
            } else {
                tex_id = load_image_texture(*entry, iw, ih);
            }
            if (tex_id == 0) {
                error_ = "Failed loading image: " + name;
                return -1;
            }
            GraphHandle gh;
            gh.tex_id = tex_id;
            gh.w = static_cast<float>(iw);
            gh.h = static_cast<float>(ih);
            gh.has_alpha = entry->intrinsic_alpha;
            graphs_.emplace(handle, gh);
            core_.set_graph_meta(handle, tex_id, gh.w, gh.h, 0.0f, 0.0f, 1.0f, 1.0f, gh.has_alpha, false);
            return static_cast<std::int32_t>(handle);
        }
        if (entry->is_video) {
            auto vs = std::make_shared<VideoStream>();
            if (!vs->open(entry->disk_path)) {
                error_ = "Failed opening video: " + name;
                return -1;
            }
            static const std::uint8_t kBlack[4] = {0, 0, 0, 255};
            const std::uint32_t tex_id = renderer_.create_texture(1, 1, kBlack);
            GraphHandle gh;
            gh.tex_id = tex_id;
            gh.w = static_cast<float>(vs->width());
            gh.h = static_cast<float>(vs->height());
            gh.owns_texture = true;
            gh.video = vs;
            graphs_.emplace(handle, std::move(gh));
            core_.set_graph_meta(handle, tex_id,
                                 static_cast<float>(vs->width()), static_cast<float>(vs->height()),
                                 0.0f, 0.0f, 1.0f, 1.0f, false, true);
            return static_cast<std::int32_t>(handle);
        }
        return -1;
    }

    case 0x43c2c0: { // LoadDivGraph
        const std::string name = txt(0);
        const AssetEntry* entry = assets_.find(name);
        if (!entry || !entry->is_image) return -1;
        int iw = 0, ih = 0;
        std::uint32_t tex_id = 0;
        auto cit = cached_image_tex_.find(entry->rel_path);
        if (cit != cached_image_tex_.end()) {
            tex_id = cit->second;
            std::ifstream in(entry->disk_path, std::ios::binary);
            std::uint8_t h[13]{};
            if (in.read(reinterpret_cast<char*>(h), 13)) {
                std::uint32_t uw = 0, uh = 0;
                std::memcpy(&uw, h + 4, 4);
                std::memcpy(&uh, h + 8, 4);
                iw = static_cast<int>(uw);
                ih = static_cast<int>(uh);
            }
        } else {
            tex_id = load_image_texture(*entry, iw, ih);
        }
        if (tex_id == 0 || iw <= 0 || ih <= 0) return -1;

        const std::uint32_t all_num = arg(0);
        const std::uint32_t x_num = std::max(1u, arg(1));
        const std::uint32_t cell_w = arg(3);
        const std::uint32_t cell_h = arg(4);
        div_handles_.clear();
        div_handles_.reserve(all_num);
        for (std::uint32_t i = 0; i < all_num; ++i) {
            const std::uint32_t h = next_handle_++;
            const float x = static_cast<float>((i % x_num) * cell_w);
            const float y = static_cast<float>((i / x_num) * cell_h);
            const float w = static_cast<float>(cell_w);
            const float hpx = static_cast<float>(cell_h);
            GraphHandle gh;
            gh.tex_id = tex_id;
            gh.w = w;
            gh.h = hpx;
            gh.has_alpha = entry->intrinsic_alpha;
            graphs_.emplace(h, gh);
            div_handles_.push_back(h);
            core_.set_graph_meta(h, tex_id, w, hpx,
                                 x / static_cast<float>(iw), y / static_cast<float>(ih),
                                 w / static_cast<float>(iw), hpx / static_cast<float>(ih),
                                 entry->intrinsic_alpha, false);
        }
        return 0;
    }

    case 0x403e20: { // DeleteGraph
        const std::uint32_t h = arg(0);
        auto it = graphs_.find(h);
        if (it != graphs_.end()) {
            if (it->second.video) it->second.video->close();
            if (it->second.owns_texture && it->second.tex_id > 1) {
                renderer_.delete_texture(it->second.tex_id);
            }
            graphs_.erase(it);
        }
        core_.remove_graph_meta(h);
        return 0;
    }

    case 0x432800: { // CreateFontToHandle
        const std::uint32_t h = next_handle_++;
        const std::int32_t size = std::max(1, as_i32(arg(0)));
        const std::int32_t thick = as_i32(arg(1));
        const std::int32_t type = as_i32(arg(2));
        const std::int32_t edge = (type & 1) ? std::max(1, as_i32(arg(4))) : 0;
        FontStyle fs;
        fs.size = size;
        fs.weight = (thick <= 4) ? 400 : std::min(900, thick * 100);
        fs.edge = edge;
        fs.antialias = (type >= 2);
        fs.italic = (arg(5) != 0);
        fonts_[h] = fs;
        return static_cast<std::int32_t>(h);
    }

    case 0x432c20: return 0; // GetDefaultFontHandle
    case 0x4331b0:
        default_font_size_ = std::max(1, as_i32(arg(0)));
        return 0;

    case 0x437bd0:
    case 0x437c20: {
        const std::string s = txt(0);
        FontStyle fs = fonts_[0];
        if (api == 0x437c20 && arg(0) != 0) {
            auto it = fonts_.find(arg(0));
            if (it != fonts_.end()) fs = it->second;
        } else {
            fs.size = default_font_size_;
        }
        return text_.measure_width(s.data(), s.size(), false, fs);
    }

    case 0x4434d0: { // LoadSoundMem
        const std::string name = txt(0);
        const AssetEntry* entry = assets_.find(name);
        if (!entry || !entry->is_audio) return -1;
        const bool is_bgm = (entry->rel_path.rfind("bgm/", 0) == 0);
        const std::uint32_t au_h = audio_.load_sound(entry->disk_path, is_bgm);
        if (au_h == 0) return -1;
        const std::uint32_t dx_h = next_handle_++;
        sound_map_[dx_h] = au_h;
        return static_cast<std::int32_t>(dx_h);
    }

    case 0x43e0d0: return 0; // SetCreateSoundDataType
    case 0x43e010: { // DeleteSoundMem
        auto it = sound_map_.find(arg(0));
        if (it != sound_map_.end()) {
            audio_.delete_sound(it->second);
            sound_map_.erase(it);
        }
        return 0;
    }
    case 0x43fd40: { // ChangeVolumeSoundMem
        auto it = sound_map_.find(arg(1));
        if (it != sound_map_.end()) audio_.set_volume(it->second, arg(0));
        return 0;
    }
    case 0x440240: { // StopSoundMem
        auto it = sound_map_.find(arg(0));
        if (it != sound_map_.end()) audio_.stop_sound(it->second);
        return 0;
    }
    case 0x441b20: { // CheckSoundMem
        auto it = sound_map_.find(arg(0));
        return (it != sound_map_.end() && audio_.is_playing(it->second)) ? 1 : 0;
    }
    case 0x4425f0: { // PlaySoundMem
        auto it = sound_map_.find(arg(0));
        if (it == sound_map_.end()) return -1;
        audio_.play_sound(it->second, arg(1), arg(2));
        return 0;
    }

    case 0x406770: { // SeekMovieToGraph
        auto it = graphs_.find(arg(0));
        if (it != graphs_.end() && it->second.video) it->second.video->seek_ms(arg(1));
        return 0;
    }
    case 0x406690: { // PlayMovieToGraph
        auto it = graphs_.find(arg(0));
        if (it != graphs_.end() && it->second.video) it->second.video->play((arg(1) & 2u) != 0);
        return 0;
    }
    case 0x406700: { // PauseMovieToGraph
        auto it = graphs_.find(arg(0));
        if (it != graphs_.end() && it->second.video) it->second.video->pause();
        return 0;
    }
    case 0x4067e0: { // GetMovieStateToGraph
        auto it = graphs_.find(arg(0));
        return (it != graphs_.end() && it->second.video && it->second.video->is_playing()) ? 1 : 0;
    }

    case 0x466760: { // GetRand
        rng_seed_ ^= (rng_seed_ << 13);
        rng_seed_ ^= (rng_seed_ >> 17);
        rng_seed_ ^= (rng_seed_ << 5);
        const std::uint32_t mod = arg(0) + 1u;
        return mod ? static_cast<std::int32_t>(rng_seed_ % mod) : 0;
    }

    case 0x443d80:
    case 0x40db50:
    case 0x41f450:
    case 0x42e940:
    case 0x4463a0:
    case 0x446510:
    case 0x4494c0:
    case 0x444500:
    case 0x444530:
    case 0x444540:
        return 0;

    default:
        return 0;
    }
}

} // namespace thkkd
