#pragma once
#include <cstdint>
#include <memory>

namespace thkkd {
class WmvDecoder {
public:
    WmvDecoder();
    ~WmvDecoder();
    bool open(const char* path);
    bool seek(std::uint32_t ms);
    double next();
    void render(std::uint8_t* rgba);
    int width() const noexcept;
    int height() const noexcept;
    std::size_t frame_size() const noexcept;

private:
    struct State;
    std::unique_ptr<State> state_;
};
}
