#include "runtime/input/DirectMovement.hpp"

namespace kaikeidou {
void sync_direct_speeds(DirectMotionState& motion, std::uint64_t fast_bits, std::uint64_t slow_bits) {
    double fast = 0.0, slow = 0.0;
    std::memcpy(&fast, &fast_bits, 8);
    std::memcpy(&slow, &slow_bits, 8);
    if (std::isfinite(fast) && fast > 0.0) motion.buf.fast_speed = fast;
    if (std::isfinite(slow) && slow > 0.0) motion.buf.slow_speed = slow;
}

bool apply_direct_movement(DirectMotionState& motion, std::uint64_t& x, std::uint64_t& y, std::uint64_t old_x, std::uint64_t old_y,
                        std::uint64_t speed, std::uint32_t state, std::uint32_t cursor, bool replay) {
    auto real = [](std::uint64_t bits) {
        double value;
        std::memcpy(&value, &bits, 8);
        return value;
    };
    double rx = 0.0, ry = 0.0;
    if (!motion.compute_motion(
            real(x), real(y), real(old_x), real(old_y), real(speed),
            state, cursor, replay, rx, ry)) {
        return false;
    }
    for (unsigned i = 0; i < 2; ++i) {
        std::uint64_t bits;
        const double src = (i == 0) ? rx : ry;
        std::memcpy(&bits, &src, 8);
        auto value = binary_float::binary64(bits);
        value = binary_float::rounded(value, 0, 24);
        const auto rounded = binary_float::to_binary64(value);
        if (i == 0) x = rounded;
        else y = rounded;
    }
    motion.record_motion(real(x), real(y), cursor, replay);
    return true;
}

}
