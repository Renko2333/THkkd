#include "native/NativeBackend.hpp"
#include <algorithm>
#include <SDL3/SDL.h>
#include <cstring>

namespace thkkd {

NativeBackend::NativeBackend(kaikeidou::GameRunner& core, AssetStore& assets, GlRenderer& renderer, TextAtlas& text,
                             AudioEngine& audio)
    : core_(core), assets_(assets), renderer_(renderer), text_(text), audio_(audio) {
    fonts_[0] = FontStyle{16, 400, 0, false, false};
    fonts_[0xffffffffu] = FontStyle{12, 400, 1, true, false};
}

NativeBackend::~NativeBackend() {
    clear_runtime_resources();
}

std::vector<std::uint8_t> NativeBackend::trainingData() {
    std::string path;
#ifndef SDL_PLATFORM_ANDROID
    path = SDL_GetBasePath();
#endif
    path += "resources/training.bin";
    auto* stream = SDL_IOFromFile(path.c_str(), "rb");
    if (!stream) return {};
    const auto size = SDL_GetIOSize(stream);
    std::vector<std::uint8_t> data;
    if (size > 0) {
        data.resize(static_cast<std::size_t>(size));
        if (SDL_ReadIO(stream, data.data(), data.size()) != data.size()) data.clear();
    }
    SDL_CloseIO(stream);
    return data;
}

void NativeBackend::clear_runtime_resources() {
    for (unsigned i = 0; i < movies_.size(); ++i) {
        auto& movie = movies_[i];
        if (movie.graph) closeMovie(static_cast<Slot>(i));
        movie.graph = 0;
    }
    if (seeking_) {
        seeking_ = false;
        update_media();
    }
    for (const auto& [path, image] : images_)
        renderer_.delete_texture(image.texture);
    images_.clear();
    audio_.clear();
    fonts_.clear();
    fonts_[0] = FontStyle{16, 400, 0, false, false};
    fonts_[0xffffffffu] = FontStyle{12, 400, 1, true, false};
    next_handle_ = 1;
}

NativeBackend::Image NativeBackend::image(const AssetEntry& entry, std::uint32_t restore_id) {
    if (!restore_id) {
        const auto it = images_.find(entry.path);
        if (it != images_.end()) return it->second;
    }
    ImageData decoded;
    if (!assets_.image(entry, decoded, error_)) return {};
    Image result;
    result.width = decoded.width;
    result.height = decoded.height;
    result.intrinsic_alpha = decoded.intrinsic_alpha;
    result.texture = renderer_.create_texture(result.width, result.height, decoded.pixels.get(), restore_id);
    if (!result.texture) return {};
    if (!restore_id) images_.emplace(entry.path, result);
    return result;
}

bool NativeBackend::restore_textures() {
    for (const auto& [path, cached] : images_) {
        const auto* entry = assets_.find(path);
        if (!entry || !image(*entry, cached.texture).texture) return false;
    }
    for (auto& movie : movies_) {
        if (!movie.stream) continue;
        auto& v = *movie.stream;
        renderer_.create_texture(v.width(), v.height(), v.pixels(), movie.texture);
    }
    return true;
}

void NativeBackend::sync_videos() {
    for (auto& movie : movies_) {
        if (!movie.stream) continue;
        auto& v = *movie.stream;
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
    for (auto& movie : movies_)
        if (movie.stream) movie.stream->suspend(pause);
    if (pause)
        audio_.suspend();
    else
        audio_.resume();
}

void NativeBackend::transport(bool seeking, std::uint32_t handle, std::uint32_t music) {
    seeking_ = seeking;
    if (!seeking) audio_.seekMusic(handle, music);
    update_media();
}

FontStyle NativeBackend::resolve_font(std::uint32_t handle, int default_size) const {
    auto it = fonts_.find(handle);
    if (it != fonts_.end()) return it->second;
    FontStyle fs = fonts_.at(0);
    fs.size = default_size > 0 ? default_size : 16;
    return fs;
}

void NativeBackend::on_file_saved(const char*) {
}

std::uint32_t NativeBackend::loadGraph(std::string_view path) {
    const std::string name(path);
    const AssetEntry* entry = assets_.find(name);
    if (!entry) {
        error_ = "Missing asset: " + name;
        return -1;
    }
    const auto img = image(*entry);
    if (!img.texture) {
        error_ = "Failed loading image: " + name;
        return -1;
    }
    const auto handle = next_handle_++;
    core_.set_graph_meta(handle, img.texture, img.width, img.height, 0, 0, 1, 1, img.intrinsic_alpha, false);
    return handle;
}

void NativeBackend::loadSheet(std::string_view path, const SheetLayout& layout, Handle* frames) {
    const std::string name(path);
    const AssetEntry* entry = assets_.find(name);
    if (!entry || entry->kind != AssetKind::Image) return;
    const auto img = image(*entry);
    if (!img.texture) return;
    for (std::uint32_t i = 0; i < layout.count; ++i) {
        const std::uint32_t h = next_handle_++;
        const float x = static_cast<float>((i % layout.columns) * layout.width);
        const float y = static_cast<float>((i / layout.columns) * layout.height);
        const float w = static_cast<float>(layout.width);
        const float hpx = static_cast<float>(layout.height);
        frames[i] = h;
        core_.set_graph_meta(h, img.texture, w, hpx, x / img.width, y / img.height, w / img.width, hpx / img.height,
                             img.intrinsic_alpha, false);
    }
}

std::uint32_t NativeBackend::createFont(unsigned size, unsigned thickness, unsigned style) {
    const auto handle = next_handle_++;
    FontStyle font{};
    font.size = static_cast<int>(size);
    font.weight = thickness <= 4 ? 400 : std::min(900u, thickness * 100);
    font.edge = style & 1u;
    font.antialias = style >= 2;
    fonts_[handle] = font;
    return handle;
}

unsigned NativeBackend::textWidth(Handle font, std::string_view text) {
    return text_.measure_width(text.data(), text.size(), resolve_font(font, 16));
}

std::uint32_t NativeBackend::loadSound(std::string_view path) {
    const auto* entry = assets_.find(std::string(path));
    if (!entry) {
        error_ = "Missing audio: " + std::string(path);
        return 0;
    }
    if (entry->kind == AssetKind::Music) return audio_.addMusic(assets_, *entry);
    std::vector<std::uint8_t> bytes;
    if (entry->kind != AssetKind::Effect || !assets_.read(*entry, bytes, error_)) return 0;
    return audio_.addEffect(bytes);
}

void NativeBackend::setVolume(Handle sound, unsigned volume) {
    audio_.setVolume(sound, volume);
}
void NativeBackend::stopSound(Handle sound) {
    audio_.stop(sound);
}
void NativeBackend::playSound(Handle sound, unsigned, bool restart) {
    audio_.play(sound, restart);
}

std::uint32_t NativeBackend::openMovie(Slot slot, std::string_view path, bool loop) {
    const auto* entry = assets_.find(std::string(path));
    if (!entry || entry->kind != AssetKind::Movie) {
        error_ = "Missing video: " + std::string(path);
        return 0;
    }
    auto& movie = movies_[unsigned(slot)];
    if (!movie.graph) movie.graph = next_handle_++;
    movie.source = assets_.movie(*entry);
    movie.loop = loop;
    if (!seeking_ && !prepareMovie(movie)) return 0;
    return movie.graph;
}

bool NativeBackend::prepareMovie(Movie& movie) {
    if (movie.stream) return true;
    if (!movie.source.size) return false;
    auto& stream = movie.stream.emplace();
    if (suspended_ || seeking_) stream.suspend(true);
    if (!stream.open(movie.source, movie.loop)) {
        movie.stream.reset();
        movie.source = {};
        error_ = "Failed opening background video";
        return false;
    }
    movie.texture = renderer_.create_texture(stream.width(), stream.height(), stream.pixels());
    if (!movie.texture) {
        movie.stream.reset();
        movie.source = {};
        error_ = "Failed creating background video texture";
        return false;
    }
    core_.set_graph_meta(movie.graph, movie.texture, stream.width(), stream.height(), 0, 0, 1, 1, false, true);
    return true;
}

void NativeBackend::closeMovie(Slot slot) {
    auto& movie = movies_[unsigned(slot)];
    movie.stream.reset();
    movie.source = {};
    if (!movie.texture) return;
    renderer_.delete_texture(movie.texture);
    movie.texture = 0;
    core_.remove_graph_meta(movie.graph);
}

void NativeBackend::seekMovie(Slot slot, unsigned milliseconds) {
    auto& movie = movies_[unsigned(slot)];
    if (prepareMovie(movie)) movie.stream->seek_ms(milliseconds);
}

void NativeBackend::setMoviePlaying(Slot slot, bool playing) {
    auto& movie = movies_[unsigned(slot)];
    if (playing && !prepareMovie(movie)) return;
    if (movie.stream) movie.stream->setPlaying(playing);
}
}
