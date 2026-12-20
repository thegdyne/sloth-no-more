#pragma once

#include <bit>
#include <cmath>
#include <cstdint>

// Small things the parts share.
namespace capsule
{
// Controls and the sloths are worked out this often, counted from the start, so the host's buffer size doesn't matter.
inline constexpr int tickSamples = 32;

// Not infinite and not NaN. It looks at the bits, because fast maths (on in release builds) lets the compiler
// assume that std::isfinite is always true.
inline bool isSane (double value) noexcept
{
    constexpr auto exponent = std::uint64_t { 0x7ff0000000000000 };
    return (std::bit_cast<std::uint64_t> (value) & exponent) != exponent;
}

// A value that eases to a new one, a sample at a time.
struct Glide
{
    double now = 0.0, to = 0.0;

    double tick (double step) noexcept { return now += (to - now) * step; }
    void jump() noexcept { now = to; }
};

// The step for one that takes this long.
inline double glideOver (double seconds, double rate) noexcept { return 1.0 - std::exp (-1.0 / (seconds * rate)); }
}
