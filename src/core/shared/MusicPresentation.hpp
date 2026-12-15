// 原652D80..652ED0音乐切换，以及6134C7..61354B提示数值更新。
#pragma once
#include "core/shared/MusicPresentationContext.hpp"
#include "core/shared/MusicPresentationServices.hpp"
#include "core/shared/MusicPresentationConstants.hpp"
#include "core/shared/MusicPresentationArithmetic.hpp"
#include <cstring>
#include <string>
namespace kaikeidou {
inline void announce_music(MusicBanner& banner, std::uint32_t track) {
    banner.ticks = 420;
    banner.x = 0x4089000000000000ull;
    const auto title = music_presentation_detail::title(track);
    std::memcpy(banner.text.data(), "BGM ", 4);
    std::memcpy(banner.text.data() + 4, title.data(), title.size());
    banner.text[4 + title.size()] = 0;
}
inline void switch_music(std::uint32_t track, std::uint32_t mode, MusicPresentationContext& context,
                         const std::uint32_t& outer_scene, const std::uint32_t& scene, const std::uint32_t& volume,
                         unsigned precision, MusicPresentationServices& services) {
    services.set_create_sound_data_type(2);
    services.stop_sound(context.audio_handle);
    if (track != context.current_track) {
        if (mode != 0) {
            services.delete_sound(context.audio_handle, 0);
            if (outer_scene == 100 && scene == 0) announce_music(context.banner, track);
        }
        std::string path = "bgm/bgm00.mp3";
        if (track != 0) {
            const auto remainder = music_presentation_detail::signed_word(track) % 2;
            const auto bank =
                music_presentation_detail::signed_word(music_presentation_detail::filename_bank(track, precision));
            path = "bgm/bgm" + std::to_string(bank) + std::to_string(1 - remainder) + ".mp3";
        }
        context.audio_handle = static_cast<std::uint32_t>(services.load_sound(path, 3, 0xffffffffu));
        const auto live_handle = context.audio_handle;
        const auto adjusted = music_presentation_detail::volume(volume, precision);
        services.set_volume(adjusted, live_handle);
    }
    services.play_sound(context.audio_handle, 3, mode);
    context.current_track = track;
}
inline void update_music_presentation(MusicPresentationContext& context, unsigned precision) {
    if (context.banner.ticks == 0) return;
    context.banner.ticks = context.banner.ticks - 1u;
    const auto timer = music_presentation_detail::signed_word(context.banner.ticks);
    if (timer >= 360) return;
    if (timer >= 100)
        context.banner.x =
            ease_option_value(context.banner.x, 0x4077c00000000000ull, 0x4034000000000000ull, precision);
    else if (timer <= 60)
        context.banner.x =
            ease_option_value(context.banner.x, 0x4089000000000000ull, 0x403e000000000000ull, precision);
}
}
