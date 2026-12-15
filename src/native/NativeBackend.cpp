#include "native/NativeBackend.hpp"
#include <algorithm>
#include <cstring>
#include <fstream>
#include <filesystem>

namespace thkkd {

namespace {
std::int32_t as_i32(std::uint32_t v) noexcept { return static_cast<std::int32_t>(v); }
} // namespace

NativeBackend::NativeBackend(kaikeidou::GameRunner& core,
                                 AssetStore& assets,
                                 GlRenderer& renderer,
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
    for (auto& [id, movie] : movies_) renderer_.delete_texture(movie.texture);
    movies_.clear();
    if (seeking_) { seeking_ = false; update_media(); }
    for (const auto& [path, image] : images_) renderer_.delete_texture(image.texture);
    images_.clear();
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

NativeBackend::Image NativeBackend::image(const AssetEntry& entry, std::uint32_t restore_id) {
    if (!restore_id) {
        const auto it = images_.find(entry.rel_path);
        if (it != images_.end()) return it->second;
    }
    std::ifstream in(std::filesystem::u8path(entry.disk_path), std::ios::binary);
    std::uint8_t header[13];
    if (!in.read(reinterpret_cast<char*>(header), sizeof(header)) || std::memcmp(header, "THIM", 4)) return {};
    Image result;
    std::memcpy(&result.width, header + 4, 4);
    std::memcpy(&result.height, header + 8, 4);
    if (result.width <= 0 || result.width > 8192 || result.height <= 0 || result.height > 8192) return {};
    std::vector<std::uint8_t> pixels(std::size_t(result.width) * result.height * 4);
    if (!in.read(reinterpret_cast<char*>(pixels.data()), std::streamsize(pixels.size()))) return {};
    result.texture = renderer_.create_texture(result.width, result.height, pixels.data(), restore_id);
    if (!restore_id) images_.emplace(entry.rel_path, result);
    return result;
}

bool NativeBackend::restore_textures() {
    for (const auto& [path, cached] : images_) {
        const auto* entry = assets_.find(path);
        if (!entry || !image(*entry, cached.texture).texture) return false;
    }
    for (auto& [id, movie] : movies_) {
        auto& v = movie.stream;
        renderer_.create_texture(v.width(), v.height(), v.pixels(), movie.texture);
    }
    return true;
}

void NativeBackend::sync_videos() {
    for (auto& [id, movie] : movies_) {
        auto& v = movie.stream;
        if (v.consume()) renderer_.update_texture(movie.texture, v.width(), v.height(), v.pixels());
    }
}

void NativeBackend::suspend_media() {
    suspended_ = true;
    update_media();
}

void NativeBackend::resume_media() {
    suspended_ = false;
    update_media();
}

void NativeBackend::update_media() {
    const bool pause = suspended_ || seeking_;
    for (auto& [id, movie] : movies_) movie.stream.suspend(pause);
    if (pause) audio_.suspend();
    else audio_.resume();
}

void NativeBackend::transport(bool seeking, std::uint32_t handle, std::uint32_t music) {
    seeking_ = seeking;
    if (!seeking) {
        const auto it = sound_map_.find(handle);
        audio_.seek_music(it == sound_map_.end() ? 0 : it->second, music);
    }
    update_media();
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
            const auto img = image(*entry);
            if (!img.texture) {
                error_ = "Failed loading image: " + name;
                return -1;
            }
            core_.set_graph_meta(handle, img.texture, img.width, img.height, 0, 0, 1, 1, entry->intrinsic_alpha, false);
        } else if (entry->is_video) {
            auto& movie = movies_.try_emplace(handle).first->second;
            auto& stream = movie.stream;
            if (suspended_ || seeking_) stream.suspend(true);
            if (!stream.open(entry->disk_path)) {
                movies_.erase(handle);
                error_ = "Failed opening video: " + name;
                return -1;
            }
            movie.texture = renderer_.create_texture(stream.width(), stream.height(), stream.pixels());
            core_.set_graph_meta(handle, movie.texture, stream.width(), stream.height(), 0, 0, 1, 1, false, true);
        } else return -1;
        return static_cast<std::int32_t>(handle);
    }

    case 0x43c2c0: { // LoadDivGraph
        const std::string name = txt(0);
        const AssetEntry* entry = assets_.find(name);
        if (!entry || !entry->is_image) return -1;
        const auto img = image(*entry);
        if (!img.texture) return -1;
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
            div_handles_.push_back(h);
            core_.set_graph_meta(h, img.texture, w, hpx,
                                 x / img.width, y / img.height,
                                 w / img.width, hpx / img.height,
                                 entry->intrinsic_alpha, false);
        }
        return 0;
    }

    case 0x403e20: { // DeleteGraph
        const std::uint32_t h = arg(0);
        auto it = movies_.find(h);
        if (it != movies_.end()) {
            renderer_.delete_texture(it->second.texture);
            movies_.erase(it);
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
        auto it = movies_.find(arg(0));
        if (it != movies_.end()) it->second.stream.seek_ms(arg(1));
        return 0;
    }
    case 0x406690: { // PlayMovieToGraph
        auto it = movies_.find(arg(0));
        if (it != movies_.end()) it->second.stream.play((arg(1) & 2u) != 0);
        return 0;
    }
    case 0x406700: { // PauseMovieToGraph
        auto it = movies_.find(arg(0));
        if (it != movies_.end()) it->second.stream.pause();
        return 0;
    }
    case 0x4067e0: { // GetMovieStateToGraph
        auto it = movies_.find(arg(0));
        return (it != movies_.end() && it->second.stream.is_playing()) ? 1 : 0;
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
