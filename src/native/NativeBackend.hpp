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
#include <string>
#include <unordered_map>
#include <vector>

namespace thkkd {

class NativeBackend final : public kaikeidou::IPlatformBackend {
public:
    NativeBackend(kaikeidou::GameRunner& core,
                    AssetStore& assets,
                    GlRenderer& renderer,
                    TextAtlas& text,
                    AudioEngine& audio);
    ~NativeBackend() override;

    std::int32_t platform_call(
        std::uint32_t api,
        const std::uint32_t* args, std::uint32_t arg_count,
        const std::string_view* texts, std::uint32_t text_count,
        const std::uint8_t* bytes, std::uint32_t byte_count) override;

    void read_div_handles(std::uint32_t* out, std::uint32_t count) override;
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
        VideoStream stream;
        std::uint32_t texture = 0;
    };

    kaikeidou::GameRunner& core_;
    AssetStore& assets_;
    GlRenderer& renderer_;
    TextAtlas& text_;
    AudioEngine& audio_;

    std::unordered_map<std::string, Image> images_;
    std::unordered_map<std::uint32_t, Movie> movies_;
    std::vector<std::uint32_t> div_handles_;
    std::unordered_map<std::uint32_t, FontStyle> fonts_;
    std::unordered_map<std::uint32_t, std::uint32_t> sound_map_; // dx_handle -> audio_engine handle

    std::uint32_t next_handle_ = 1;
    bool seeking_ = false, suspended_ = false;
    void update_media();
    int default_font_size_ = 16;
    std::string error_;

    Image image(const AssetEntry& entry, std::uint32_t restore_id = 0);
};

}
