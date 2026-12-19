#ifndef M1UNE_FPS_COMPOSITIONAL_INVERSE_HPP
#define M1UNE_FPS_COMPOSITIONAL_INVERSE_HPP 1

#include <algorithm>
#include <cassert>
#include <cstdint>

#include "composition.hpp"
#include "power_projection.hpp"

namespace m1une {
namespace fps {

template <class Mint>
FormalPowerSeries<Mint> compositional_inverse(const FormalPowerSeries<Mint>& f,
                                              int degree = -1) {
    using Fps = FormalPowerSeries<Mint>;
    if (degree < 0) degree = int(f.size());
    assert(degree >= 0);
    if (degree == 0) return {};
    assert(f.size() >= 2 && f[0] == Mint(0) && f[1] != Mint(0));
    if (degree == 1) return Fps(1);

    const int limit = std::min<int>(degree, f.size());
    if (std::all_of(f.begin() + 2, f.begin() + limit, [](Mint x) { return x == Mint(0); })) {
        Fps result(degree);
        result[1] = f[1].inv();
        return result;
    }

    const int d = degree - 1;
    if (uint32_t(d) < Mint::mod()) {
        // For g = inverse(f), Lagrange inversion gives
        // [x^d] f(x)^k / k = [x^(d-k)] (x/g(x))^d / d.
        Fps projected = power_projection(f, d);
        projected >>= 1;
        Fps h = projected.integral();  // Divide the k-th projection by k.
        std::reverse(h.begin(), h.end());
        h.pop_back();

        // Normalize to h = (x / (f[1] * g(x)))^d, so h(0) = 1.
        h /= h[0];
        Fps result = (h.log(d) / Mint(-d)).exp(d);
        result /= f[1];
        result <<= 1;
        return result;
    }

    // Division by 1,...,d is unavailable in small characteristic.
    // Newton lifting only needs the inverse of the linear coefficient.
    Fps result(2);
    result[1] = f[1].inv();

    for (int size = 2; size < degree;) {
        const int next_size = std::min(size << 1, degree);
        Fps composed = compose(f.pre(next_size), result, next_size);
        const int correction_size = next_size - size;
        Fps inverse_derivative = composed.derivative().inv(correction_size);
        composed[1] -= Mint(1);
        Fps inverse_jacobian =
            (result.derivative().pre(correction_size) * inverse_derivative)
                .pre(correction_size);
        Fps correction = ((composed >> size) * inverse_jacobian).pre(correction_size);
        correction <<= size;

        result = result.pre(next_size) - correction;
        result.resize(next_size);
        size = next_size;
    }
    return result;
}

}  // namespace fps
}  // namespace m1une

#endif  // M1UNE_FPS_COMPOSITIONAL_INVERSE_HPP
