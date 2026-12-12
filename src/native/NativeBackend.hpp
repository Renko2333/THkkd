#pragma once
#include "native/audio/AudioEngine.hpp"
#include "runtime/host/GameRunner.hpp"
#include "runtime/resources/DxaArchive.hpp"
#include "native/graphics/GlesRenderer.hpp"
#include "runtime/host/PlatformBackend.hpp"
#include "native/text/TextAtlas.hpp"
#include "native/video/VideoDecoder.hpp"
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
                    GlesRenderer& renderer,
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

    void sync_videos();
    void clear_runtime_resources();
    void suspend_media();
    void resume_media();

    FontStyle resolve_font(std::uint32_t handle, int default_size) const;

    const std::string& last_error() const noexcept { return error_; }

private:
    struct GraphHandle {
        std::uint32_t tex_id = 0;
        float w = 0.0f;
        float h = 0.0f;
        bool has_alpha = false;
        bool owns_texture = false;
        std::shared_ptr<VideoStream> video;
        bool video_dims_set = false;
    };

    kaikeidou::GameRunner& core_;
    AssetStore& assets_;
    GlesRenderer& renderer_;
    TextAtlas& text_;
    AudioEngine& audio_;

    std::unordered_map<std::string, std::uint32_t> cached_image_tex_;
    std::unordered_map<std::uint32_t, GraphHandle> graphs_;
    std::vector<std::uint32_t> div_handles_;
    std::unordered_map<std::uint32_t, FontStyle> fonts_;
    std::unordered_map<std::uint32_t, std::uint32_t> sound_map_; // dx_handle -> audio_engine handle

    std::uint32_t next_handle_ = 1;
    int default_font_size_ = 16;
    std::uint32_t rng_seed_ = 0x6d2b79f5u;
    std::vector<std::uint8_t> video_upload_scratch_;
    std::string error_;

    std::uint32_t load_image_texture(const AssetEntry& entry, int& out_w, int& out_h);
    void sync_video_handle(std::uint32_t handle, GraphHandle& gh);
};

} // namespace thkkd
