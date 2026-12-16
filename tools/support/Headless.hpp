#pragma once
#include "game/session/PlatformBackend.hpp"

namespace kaikeidou {
class HeadlessBackend : public IPlatformBackend {
    using Bytes = std::vector<std::uint8_t>;

protected:
    Handle next = 0;
    std::array<Handle, movieLayers.size()> movies{};

public:
    const Bytes* catalog = nullptr;
    Bytes trainingData() override { return catalog ? *catalog : Bytes{}; }
    Handle loadGraph(std::string_view) override { return ++next; }
    void loadSheet(std::string_view, const SheetLayout& layout, Handle* frames) override {
        for (unsigned i = 0; i < layout.count; ++i)
            frames[i] = ++next;
    }
    Handle createFont(unsigned, unsigned, unsigned) override { return ++next; }
    unsigned textWidth(Handle, std::string_view) override { return 0; }
    Handle loadSound(std::string_view) override { return ++next; }
    void setVolume(Handle, unsigned) override {}
    void stopSound(Handle) override {}
    void playSound(Handle, unsigned, bool) override {}
    Handle openMovie(Slot slot, std::string_view, bool) override {
        auto& graph = movies[unsigned(slot)];
        if (!graph) graph = ++next;
        return graph;
    }
    void closeMovie(Slot) override {}
    void seekMovie(Slot, unsigned) override {}
    void setMoviePlaying(Slot, bool) override {}
    void transport(bool, Handle, Handle) override {}
    void on_file_saved(const char*) override {}
};
}
