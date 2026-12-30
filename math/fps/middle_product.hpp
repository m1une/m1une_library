#ifndef M1UNE_FPS_MIDDLE_PRODUCT_HPP
#define M1UNE_FPS_MIDDLE_PRODUCT_HPP 1

#include <algorithm>
#include <bit>
#include <cassert>
#include <cstdint>
#include <vector>

#include "convolution.hpp"

namespace m1une::fps {

// All complete windows, in order: result[i] = sum_j values[i+j] * kernel[j].
template <class Mint>
std::vector<Mint> middle_product(const std::vector<Mint>& values,
                                 const std::vector<Mint>& kernel) {
    if (kernel.size() > values.size()) return {};
    if (kernel.empty()) return std::vector<Mint>(values.size() + 1);
    assert(values.size() <= (1u << 30));
    const int n = int(values.size()), m = int(kernel.size());
    const int count = n - m + 1;
    if (std::min(count, m) <= 32) {
        std::vector<Mint> result(count);
        for (int i = 0; i < count; ++i) {
            for (int j = 0; j < m; ++j) result[i] += values[i + j] * kernel[j];
        }
        return result;
    }

    // Only positions [m-1,n) of the product with the reversed kernel matter.
    // A cyclic transform of length >= n wraps into [0,m-1) exclusively.
    if constexpr (internal::has_static_modulus<Mint>::value) {
        const auto length = std::bit_ceil(unsigned(n));
        if ((Mint::mod() - 1) % length == 0) {
            std::vector<Mint> a(length), b(length);
            std::copy(values.begin(), values.end(), a.begin());
            std::reverse_copy(kernel.begin(), kernel.end(), b.begin());
            internal::ntt(a, false);
            internal::ntt(b, false);
            for (unsigned i = 0; i < length; ++i) a[i] *= b[i];
            internal::ntt(a, true);
            return std::vector<Mint>(a.begin() + m - 1, a.begin() + n);
        }
    }
    const std::vector<Mint> reversed(kernel.rbegin(), kernel.rend());
    const auto product = m1une::fps::convolution(values, reversed);
    return std::vector<Mint>(product.begin() + m - 1, product.begin() + n);
}

}  // namespace m1une::fps

#endif  // M1UNE_FPS_MIDDLE_PRODUCT_HPP
