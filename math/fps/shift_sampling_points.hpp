#ifndef M1UNE_FPS_SHIFT_SAMPLING_POINTS_HPP
#define M1UNE_FPS_SHIFT_SAMPLING_POINTS_HPP 1

#include <algorithm>
#include <cassert>
#include <limits>
#include <type_traits>
#include <vector>

#include "../combinatorics.hpp"
#include "lagrange_interpolation.hpp"
#include "middle_product.hpp"

namespace m1une {
namespace fps {

// Given f(0), ..., f(n-1), return f(start), ..., f(start+count-1).
template <class Mint>
std::vector<Mint> shift_sampling_points(const std::vector<Mint>& values,
                                        std::type_identity_t<Mint> start, int count) {
    assert(!values.empty() && values.size() <= Mint::mod());
    assert(count >= 0 && values.size() <= std::size_t(std::numeric_limits<int>::max() - count));
    const int n = int(values.size());
    if (!count) return {};
    if (n == 1) return std::vector<Mint>(count, values[0]);
    if (count == 1) return {lagrange_interpolate(values, start)};
    if (start.val() < values.size() && count <= n - int(start.val())) {
        auto first = values.begin() + start.val();
        return std::vector<Mint>(first, first + count);
    }

    math::Combinatorics<Mint> comb(n - 1);
    std::vector<Mint> weighted(n);
    for (int j = 0; j < n; ++j) {
        Mint w = values[j] * comb.inverse_factorial(j) * comb.inverse_factorial(n - 1 - j);
        weighted[n - 1 - j] = (n - 1 - j) & 1 ? Mint(0) - w : w;
    }

    // Batch-invert all nonzero differences. Omit zero factors from the
    // sliding product and copy known samples directly at coincident points.
    const int length = n + count - 1;
    const Mint first = start - Mint(n - 1);
    std::vector<Mint> inverse(length);
    Mint product = 1, window = 1;
    for (int i = 0; i < length; ++i) {
        inverse[i] = product;
        const Mint x = first + Mint(i);
        if (x != Mint(0)) product *= x;
        if (i == n - 1) window = product;
    }
    Mint suffix = product.inv();
    for (int i = length - 1; i >= 0; --i) {
        const Mint x = first + Mint(i);
        if (x == Mint(0)) inverse[i] = 0;
        else {
            inverse[i] *= suffix;
            suffix *= x;
        }
    }
    const auto sums = middle_product(inverse, weighted);
    std::vector<Mint> result(count);
    for (int i = 0; i < count; ++i) {
        const Mint x = start + Mint(i);
        result[i] = x.val() < values.size() ? values[x.val()] : window * sums[i];
        if (inverse[i] != Mint(0)) window *= inverse[i];
        if (x + Mint(1) != Mint(0)) window *= x + Mint(1);
    }
    return result;
}

}  // namespace fps
}  // namespace m1une

#endif  // M1UNE_FPS_SHIFT_SAMPLING_POINTS_HPP
