#ifndef M1UNE_MATH_FACTORIAL_LARGE_HPP
#define M1UNE_MATH_FACTORIAL_LARGE_HPP 1

#include <algorithm>
#include <cassert>
#include <cstdint>
#include <vector>

#include "fps/shift_sampling_points.hpp"

namespace m1une::math {

namespace large_factorial_detail {

constexpr int block_size(std::uint32_t n) {
    int b = 1;
    while (4LL * b * b <= n) b *= 2;
    return b;
}

// Return (i*B)! for i = 0..count. B is a power of two.
// Store samples at x = 0..d of F_d(x) = product_{j=1..d} (B*x+j).
template <class Mint>
std::vector<Mint> blocks(int b, int count) {
    const Mint step = Mint(b).inv();
    std::vector<Mint> samples = {Mint(1), Mint(b + 1)};
    for (int d = 1; d < b; d *= 2) {
        // F_{2d}(x) = F_d(x) F_d(x + d/B).
        auto right = fps::shift_sampling_points(samples, step * Mint(d), 2 * d + 1);
        auto extra = fps::shift_sampling_points(samples, Mint(d + 1), d);
        samples.insert(samples.end(), extra.begin(), extra.end());
        for (int i = 0; i <= 2 * d; ++i) samples[i] *= right[i];
    }
    if (count > b + 1) {
        auto extra = fps::shift_sampling_points(samples, Mint(b + 1), count - b - 1);
        samples.insert(samples.end(), extra.begin(), extra.end());
    }
    samples.resize(count + 1);
    for (int i = count; i > 0; --i) samples[i] = samples[i - 1];
    samples[0] = 1;
    for (int i = 1; i <= count; ++i) samples[i] *= samples[i - 1];
    return samples;
}

template <class Mint>
Mint finish(Mint result, std::uint32_t start, std::uint32_t n) {
    for (std::uint32_t i = start; i < n; ++i) result *= Mint(i + 1);
    return result;
}

}  // namespace large_factorial_detail

// One query. Wilson's theorem lets us work from the nearer end.
template <class Mint>
Mint factorial_large(long long n) {
    constexpr long long p = Mint::mod();
    static_assert(p >= 2);
    assert(n >= 0);
    if (n >= p) return Mint(0);
    const auto m = std::uint32_t(std::min(n, p - 1 - n));
    Mint value = 1;
    std::uint32_t start = 0;
    if constexpr (p > 8192) {
        if (m >= 4096) {
            const int b = large_factorial_detail::block_size(m);
            value = large_factorial_detail::blocks<Mint>(b, int(m / b)).back();
            start = m - m % b;
        }
    }
    value = large_factorial_detail::finish(value, start, m);
    if (m == n) return value;
    const Mint inverse = value.inv();
    return n % 2 ? inverse : -inverse;
}

// Reuse block boundaries across queries. The cap trades a larger table
// for at most 2047 multiplications in the tail of each factorial.
template <class Mint>
class LargeFactorial {
    static constexpr std::uint32_t p = Mint::mod();
    static_assert(p >= 2);
    static constexpr int block = p <= 4096 ? 1 :
        std::min(2048, large_factorial_detail::block_size(p - 1));
    std::vector<Mint> _prefix;

   public:
    LargeFactorial() {
        if constexpr (block == 1) {
            _prefix.assign(p, Mint(1));
            for (std::uint32_t i = 1; i < p; ++i) _prefix[i] = _prefix[i - 1] * Mint(i);
        } else {
            _prefix = large_factorial_detail::blocks<Mint>(block, (p - 1) / block);
        }
    }

    Mint factorial(long long n) const {
        assert(n >= 0);
        if (n >= p) return Mint(0);
        return large_factorial_detail::finish(_prefix[n / block], std::uint32_t(n - n % block),
                                              std::uint32_t(n));
    }

    Mint inverse_factorial(long long n) const {
        assert(0 <= n && n < p);
        return factorial(n).inv();
    }

    // Lucas digits share a single final inversion.
    Mint binom(long long n, long long k) const {
        assert(n >= 0);
        if (k < 0 || k > n) return Mint(0);
        Mint numerator = 1, denominator = 1;
        while (k > 0) {
            const long long a = n % p, b = k % p;
            if (b > a) return Mint(0);
            if (b != 0 && b != a) {
                numerator *= factorial(a);
                denominator *= factorial(b) * factorial(a - b);
            }
            n /= p;
            k /= p;
        }
        return numerator * denominator.inv();
    }
};

}  // namespace m1une::math

#endif  // M1UNE_MATH_FACTORIAL_LARGE_HPP
