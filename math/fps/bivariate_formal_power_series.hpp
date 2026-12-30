#ifndef M1UNE_FPS_BIVARIATE_FORMAL_POWER_SERIES_HPP
#define M1UNE_FPS_BIVARIATE_FORMAL_POWER_SERIES_HPP 1

#include <algorithm>
#include <bit>
#include <cassert>
#include <cstddef>
#include <vector>

#include "formal_power_series.hpp"

namespace m1une::fps {

// Invert f[i][j] = [x^i y^j] f modulo (x^n, y^m).
template <class Mint>
std::vector<std::vector<Mint>> bivariate_fps_inv(const std::vector<std::vector<Mint>>& f) {
    assert(!f.empty() && !f[0].empty() && f[0][0] != Mint(0));
    assert(f.size() <= (1u << 30) && f[0].size() <= (1u << 30));
    const int n = int(f.size()), m = int(f[0].size());
    for ([[maybe_unused]] const auto& row : f) assert(int(row.size()) == m);
    using Fps = FormalPowerSeries<Mint>;
    using Row = std::vector<Mint>;
    std::vector<Row> g;
    g.reserve(n);
    if (m == 1) {
        Fps column(n);
        for (int i = 0; i < n; ++i) column[i] = f[i][0];
        for (Mint x : column.inv()) g.emplace_back(1, x);
        return g;
    }
    g.push_back(Fps(f[0]).inv());

    // Padding keeps products in y from carrying into the next x degree.
    const std::size_t stride = 2 * std::size_t(m) - 1;
    assert(n == 1 || n * stride <= (1u << 29));
    for (int h = 1; h < n; h *= 2) {
        const int end = std::min(2 * h, n);
        const std::size_t length = end * stride;
        const std::size_t transform = std::bit_ceil(length);
        const bool cyclic = transform >= 64 && (Mint::mod() - 1) % transform == 0;
        Row a(cyclic ? transform : length), b(cyclic ? transform : h * stride);
        for (int i = 0; i < end; ++i) {
            std::copy_n(f[i].begin(), m, a.begin() + i * stride);
        }
        for (int i = 0; i < h; ++i) {
            std::copy_n(g[i].begin(), m, b.begin() + i * stride);
        }
        // Only rows [h,end) are needed in both products. With a cyclic
        // transform of length >= end*stride, every wrapped term lands below h.
        if (cyclic) internal::ntt(b, false);
        auto multiply_by_g = [&] {
            if (cyclic) {
                internal::ntt(a, false);
                for (std::size_t i = 0; i < transform; ++i) a[i] *= b[i];
                internal::ntt(a, true);
            } else {
                a = m1une::fps::convolution(a, b);
                a.resize(length);
            }
        };
        multiply_by_g();
        // g <- g - (fg - 1)g. The low h rows of fg - 1 are already zero.
        std::fill_n(a.begin(), h * stride, Mint(0));
        for (int i = h; i < end; ++i) {
            std::fill(a.begin() + i * stride + m, a.begin() + (i + 1) * stride, Mint(0));
        }
        std::fill(a.begin() + length, a.end(), Mint(0));
        multiply_by_g();
        for (int i = h; i < end; ++i) {
            auto& row = g.emplace_back(m);
            for (int j = 0; j < m; ++j) row[j] = Mint(0) - a[i * stride + j];
        }
    }
    return g;
}

}  // namespace m1une::fps

#endif  // M1UNE_FPS_BIVARIATE_FORMAL_POWER_SERIES_HPP
