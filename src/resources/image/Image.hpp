#pragma once
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

namespace thkkd {
struct PixelDeleter {
    void operator()(std::uint8_t* pixels) const noexcept;
};

struct ImageData {
    int width = 0, height = 0;
    bool intrinsic_alpha = false;
    std::unique_ptr<std::uint8_t, PixelDeleter> pixels;
};

bool decode_image(const std::vector<std::uint8_t>& source,
                  const std::vector<std::uint8_t>& mask, ImageData& image, std::string& error);
}
