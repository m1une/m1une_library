#ifndef M1UNE_FPS_INTERNAL_ONLINE_CONVOLUTION_HPP
#define M1UNE_FPS_INTERNAL_ONLINE_CONVOLUTION_HPP 1

#include <algorithm>
#include <vector>

#include "../convolution.hpp"

namespace m1une::fps::internal {

// Direct products stay cheaper for longer when convolution needs CRT.
template <class Mint>
inline constexpr int online_convolution_block = [] {
    if constexpr (has_static_modulus<Mint>::value) {
        if ((Mint::mod() - 1) % 64 == 0) return 32;
    }
    return 256;
}();

template <class Mint>
std::vector<Mint> ntt_tail(const std::vector<Mint>& values, int w) {
    std::vector<Mint> f(2 * w);
    std::copy(values.end() - w, values.end(), f.begin());
    ntt(f, false);
    return f;
}

}  // namespace m1une::fps::internal

#endif  // M1UNE_FPS_INTERNAL_ONLINE_CONVOLUTION_HPP
