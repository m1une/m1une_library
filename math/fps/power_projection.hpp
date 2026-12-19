#ifndef M1UNE_FPS_POWER_PROJECTION_HPP
#define M1UNE_FPS_POWER_PROJECTION_HPP 1

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <utility>
#include <vector>

#include "formal_power_series.hpp"

namespace m1une {
namespace fps {

// Returns [x^degree] g(x) f(x)^k for 0 <= k < count.
template <class Mint>
FormalPowerSeries<Mint> power_projection(const FormalPowerSeries<Mint>& f,
                                         const FormalPowerSeries<Mint>& g,
                                         int degree, int count = -1) {
    using Fps = FormalPowerSeries<Mint>;
    assert(degree >= 0 && count >= -1);
    if (count == -1) count = degree + 1;
    if (count == 0) return {};
    if (degree == 0 || f.size() <= 1 || g.empty() || count == 1) {
        Fps result(count);
        if (degree < int(g.size())) result[0] = g[degree];
        if (!f.empty() && result[0] != Mint(0)) {
            for (int k = 1; k < count; k++) result[k] = result[k - 1] * f[0];
        }
        return result;
    }

    // Extract [x^degree] P(x,y)/(1-y R(x,y)), initially P=g, R=f.
    // Pack each y coefficient into a block padded for multiplication in x.
    int blocks = 1;
    std::size_t stride = 2 * (std::size_t(degree) + 1);
    std::vector<Mint> p(stride), r(stride);
    std::copy_n(g.begin(), std::min<int>(g.size(), degree + 1), p.begin());
    std::copy_n(f.begin(), std::min<int>(f.size(), degree + 1), r.begin());

    while (degree > 0) {
        // Multiply both parts by 1-y R(-x,y). The denominator becomes even
        // in x, so keep only terms of P with the requested parity.
        std::vector<Mint> conjugate = r;
        for (std::size_t i = 1; i < conjugate.size(); i += 2) {
            conjugate[i] = Mint(0) - conjugate[i];
        }
        auto pr = convolution(p, conjugate);
        auto rr = convolution(r, conjugate);
        const int next_blocks = std::min(2 * blocks, count);
        const std::size_t next_stride = 2 * (degree / 2 + 1);
        std::vector<Mint> next_p(next_stride * next_blocks), next_r(next_stride * next_blocks);
        for (int j = 0; j < next_blocks; j++) {
            for (int i = 0; i <= degree / 2; i++) {
                const std::size_t dst = j * next_stride + i;
                const std::size_t src = j * stride + 2 * i;
                if (j < blocks) {
                    next_p[dst] = p[src + (degree & 1)];
                    next_r[dst] = r[src] + r[src];
                }
                if (j > 0) {
                    next_p[dst] -= pr[src - stride + (degree & 1)];
                    next_r[dst] -= rr[src - stride];
                }
            }
        }
        p = std::move(next_p);
        r = std::move(next_r);
        stride = next_stride;
        blocks = next_blocks;
        degree >>= 1;
    }

    // Only x^0 remains. When f(0)=0 the denominator is already 1.
    Fps result(count);
    for (int j = 0; j < blocks; j++) result[j] = p[j * stride];
    if (f[0] == Mint(0)) return result;
    Fps denominator(count);
    denominator[0] = 1;
    for (int j = 0; j < blocks && j + 1 < count; j++) denominator[j + 1] -= r[j * stride];
    return (result * denominator.inv(count)).pre(count);
}

template <class Mint>
FormalPowerSeries<Mint> power_projection(const FormalPowerSeries<Mint>& f,
                                         int degree, int count = -1) {
    return power_projection(f, FormalPowerSeries<Mint>{1}, degree, count);
}

}  // namespace fps
}  // namespace m1une

#endif  // M1UNE_FPS_POWER_PROJECTION_HPP
