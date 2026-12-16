#pragma once
#include "simulation/background/Video.hpp"
#include <cstdint>
#include <string_view>
#include <vector>

namespace kaikeidou {

class IPlatformBackend {
public:
    using Handle = std::uint32_t;
    using Slot = MovieSlot;
    struct SheetLayout {
        unsigned count, columns, width, height;
    };

    virtual ~IPlatformBackend() = default;
    virtual std::vector<std::uint8_t> trainingData() = 0;
    virtual Handle loadGraph(std::string_view path) = 0;
    virtual void loadSheet(std::string_view path, const SheetLayout& layout, Handle* frames) = 0;
    virtual Handle createFont(unsigned size, unsigned thickness, unsigned style) = 0;
    virtual unsigned textWidth(Handle font, std::string_view text) = 0;
    virtual Handle loadSound(std::string_view path) = 0;
    virtual void setVolume(Handle sound, unsigned volume) = 0;
    virtual void stopSound(Handle sound) = 0;
    virtual void playSound(Handle sound, unsigned type, bool restart) = 0;
    virtual Handle openMovie(Slot slot, std::string_view path, bool loop) = 0;
    virtual void closeMovie(Slot slot) = 0;
    virtual void seekMovie(Slot slot, unsigned milliseconds) = 0;
    virtual void setMoviePlaying(Slot slot, bool playing) = 0;
    virtual void transport(bool, std::uint32_t, std::uint32_t) = 0;
    virtual void on_file_saved(const char* path) = 0;
};

} // namespace kaikeidou
