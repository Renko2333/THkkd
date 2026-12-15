#pragma once
#include <cstdint>
#include <string_view>

namespace kaikeidou {

class IPlatformBackend {
public:
    virtual ~IPlatformBackend() = default;
    virtual std::int32_t platform_call(
        std::uint32_t api,
        const std::uint32_t* args, std::uint32_t arg_count,
        const std::string_view* texts, std::uint32_t text_count,
        const std::uint8_t* bytes, std::uint32_t byte_count) = 0;
    virtual void read_div_handles(std::uint32_t* out, std::uint32_t count) = 0;
    virtual void transport(bool, std::uint32_t, std::uint32_t) = 0;
    virtual void on_file_saved(const char* path) = 0;
};

} // namespace kaikeidou
