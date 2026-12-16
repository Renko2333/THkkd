#pragma once
#include "game/session/PlatformBackend.hpp"

namespace kaikeidou {
class HeadlessBackend : public IPlatformBackend {
    using Bytes = std::vector<std::uint8_t>;

protected:
    Handle next = 0;

public:
    const Bytes* catalog = nullptr;
    Bytes trainingData() override { return catalog ? *catalog : Bytes{}; }
    Handle loadGraph(std::string_view) override { return ++next; }
    void loadSheet(std::string_view, const SheetLayout& layout, Handle* frames) override {
        for (unsigned i = 0; i < layout.count; ++i)
            frames[i] = ++next;
    }
    void releaseGraph(Handle) override {}
    Handle createFont(unsigned, unsigned, unsigned) override { return ++next; }
    unsigned textWidth(Handle, std::string_view) override { return 0; }
    Handle loadSound(std::string_view) override { return ++next; }
    void setVolume(Handle, unsigned) override {}
    void stopSound(Handle) override {}
    void playSound(Handle, unsigned, bool) override {}
    void seekMovie(Handle, unsigned) override {}
    void playMovie(Handle, unsigned) override {}
    void pauseMovie(Handle) override {}
    bool moviePlaying(Handle) override { return true; }
    void transport(bool, Handle, Handle) override {}
    void on_file_saved(const char*) override {}
};
}
