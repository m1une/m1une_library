#ifndef M1UNE_FPS_POLYNOMIAL_POW_MOD_HPP
#define M1UNE_FPS_POLYNOMIAL_POW_MOD_HPP 1

#include <algorithm>
#include <bit>
#include <cassert>
#include <cstdint>
#include <utility>

#include "formal_power_series.hpp"

namespace m1une::fps {

// Remainder of base^exponent modulo modulus, with trailing zeroes removed.
template <class Mint>
FormalPowerSeries<Mint> polynomial_pow_mod(FormalPowerSeries<Mint> base,
                                           std::uint64_t exponent,
                                           FormalPowerSeries<Mint> modulus) {
    using Fps = FormalPowerSeries<Mint>;
    modulus.shrink();
    assert(!modulus.empty());
    const int d = int(modulus.size()) - 1;
    if (!d) return {};
    if (!exponent) return Fps{Mint(1)};
    base.shrink();
    const Mint inverse_leading = modulus.back().inv();
    Fps reciprocal;
    auto reduce = [&](Fps value) {
        const int high = int(value.size()) - d;
        if (high <= 0) return value;
        if (std::min(high, d) <= 32) {
            for (int i = high - 1; i >= 0; --i) {
                Mint scale = value[d + i] * inverse_leading;
                for (int j = 0; j < d; ++j) value[i + j] -= scale * modulus[j];
            }
        } else {
            // The first reduction may have a long dividend. All later
            // products have degree at most 2d-2 and share this reciprocal.
            if (reciprocal.empty()) reciprocal = modulus.reversed().inv(std::max(high, d - 1));
            Fps top(value.rbegin(), value.rbegin() + high);
            Fps quotient = top.mul_trunc(reciprocal, high);
            std::reverse(quotient.begin(), quotient.end());
            auto low = quotient.mul_trunc(modulus, d);
            for (int i = 0; i < d; ++i) value[i] -= low[i];
        }
        value.resize(d);
        value.shrink();
        return value;
    };
    base = reduce(std::move(base));
    if (base.empty() || exponent == 1) return base;
    Fps result = base;
    for (int bit = int(std::bit_width(exponent)) - 2; bit >= 0; --bit) {
        result = reduce(m1une::fps::convolution(result, result));
        if ((exponent >> bit) & 1) result = reduce(m1une::fps::convolution(result, base));
        if (result.empty()) break;
    }
    return result;
}

}  // namespace m1une::fps

#endif  // M1UNE_FPS_POLYNOMIAL_POW_MOD_HPP
