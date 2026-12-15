#include "resources/image/Image.hpp"
#define STB_IMAGE_IMPLEMENTATION
#define STBI_NO_HDR
#define STBI_NO_LINEAR
#define STBI_ONLY_BMP
#define STBI_ONLY_JPEG
#define STBI_ONLY_PNG
#include "stb_image.h"

namespace thkkd {
void PixelDeleter::operator()(std::uint8_t* pixels) const noexcept {
    stbi_image_free(pixels);
}

bool decode_image(const std::vector<std::uint8_t>& source, const std::vector<std::uint8_t>& mask,
                  ImageData& image, std::string& error) {
    int width, height, channels;
    if (!stbi_info_from_memory(source.data(), static_cast<int>(source.size()), &width, &height, &channels) ||
        width <= 0 || height <= 0 || std::uint64_t(width) * height > 16777216) {
        error = "图像尺寸无效";
        return false;
    }
    image.pixels.reset(stbi_load_from_memory(source.data(), static_cast<int>(source.size()),
                                             &image.width, &image.height, nullptr, 4));
    if (!image.pixels) {
        error = "图像解码失败";
        return false;
    }
    image.intrinsic_alpha = channels == 4 || channels == 2 || !mask.empty();
    if (mask.empty()) return true;
    int w, h;
    const int size = static_cast<int>(mask.size());
    if (!stbi_info_from_memory(mask.data(), size, &w, &h, nullptr) || w != image.width || h != image.height) {
        error = "图像蒙版尺寸不匹配";
        return false;
    }
    std::unique_ptr<stbi_uc, PixelDeleter> alpha(stbi_load_from_memory(mask.data(), size, &w, &h, nullptr, 4));
    if (!alpha) {
        error = "图像蒙版解码失败";
        return false;
    }
    const auto count = static_cast<std::size_t>(w) * h;
    auto* pixels = image.pixels.get();
    for (std::size_t i = 0; i < count; ++i) {
        auto& a = pixels[i * 4 + 3];
        a = static_cast<std::uint8_t>((a * alpha.get()[i * 4] + 127u) / 255u);
    }
    return true;
}
}
