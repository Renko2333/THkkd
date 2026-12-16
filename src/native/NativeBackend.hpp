#pragma once
#include "native/audio/AudioEngine.hpp"
#include "game/session/GameRunner.hpp"
#include "resources/archive/DxaArchive.hpp"
#include "native/graphics/GlRenderer.hpp"
#include "game/session/PlatformBackend.hpp"
#include "native/text/TextAtlas.hpp"
#include "native/video/VideoStream.hpp"
#include <cstdint>
#include <memory>
#include <optional>
#include <string>
#include <unordered_map>
#include <vector>

namespace thkkd {

class NativeBackend final : public kaikeidou::IPlatformBackend {
public:
    NativeBackend(kaikeidou::GameRunner& core, AssetStore& assets, GlRenderer& renderer, TextAtlas& text,
                  AudioEngine& audio);
    ~NativeBackend() override;

    std::vector<std::uint8_t> trainingData() override;
    Handle loadGraph(std::string_view path) override;
    void loadSheet(std::string_view path, const SheetLayout& layout, Handle* frames) override;
    Handle createFont(unsigned size, unsigned thickness, unsigned style) override;
    unsigned textWidth(Handle font, std::string_view text) override;
    Handle loadSound(std::string_view path) override;
    void setVolume(Handle sound, unsigned volume) override;
    void stopSound(Handle sound) override;
    void playSound(Handle sound, unsigned type, bool restart) override;
    Handle openMovie(Slot slot, std::string_view path, bool loop) override;
    void closeMovie(Slot slot) override;
    void seekMovie(Slot slot, unsigned milliseconds) override;
    void setMoviePlaying(Slot slot, bool playing) override;
    void on_file_saved(const char* path) override;

    void transport(bool seeking, std::uint32_t handle, std::uint32_t music) override;
    void sync_videos();
    bool restore_textures();
    void clear_runtime_resources();
    void suspend_media();
    void resume_media();

    FontStyle resolve_font(std::uint32_t handle, int default_size) const;

    const std::string& last_error() const noexcept { return error_; }

private:
    struct Image {
        std::uint32_t texture = 0;
        int width = 0, height = 0;
        bool intrinsic_alpha = false;
    };
    struct Movie {
        Handle graph = 0;
        ArchiveSlice source{};
        std::optional<VideoStream> stream;
        std::uint32_t texture = 0;
        bool loop = false;
    };
    bool prepareMovie(Movie&);

    kaikeidou::GameRunner& core_;
    AssetStore& assets_;
    GlRenderer& renderer_;
    TextAtlas& text_;
    AudioEngine& audio_;

    std::unordered_map<std::string, Image> images_;
    std::array<Movie, kaikeidou::movieLayers.size()> movies_{};
    std::unordered_map<std::uint32_t, FontStyle> fonts_;

    std::uint32_t next_handle_ = 1;
    bool seeking_ = false, suspended_ = false;
    void update_media();
    std::string error_;

    Image image(const AssetEntry& entry, std::uint32_t restore_id = 0);
};

}
