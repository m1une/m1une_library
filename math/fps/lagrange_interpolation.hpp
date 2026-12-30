#ifndef M1UNE_FPS_LAGRANGE_INTERPOLATION_HPP
#define M1UNE_FPS_LAGRANGE_INTERPOLATION_HPP 1

#include <cassert>
#include <type_traits>
#include <utility>
#include <vector>

#include "../combinatorics.hpp"

namespace m1une::fps {

namespace internal {

// Reuse the samples as prefix-product storage. The backward pass includes
// the sign (-1)^(d-i) of the denominator in the suffix product.
template <class Mint>
Mint lagrange_at_consecutive(std::vector<Mint>& values, Mint x,
                             const math::Combinatorics<Mint>& comb) {
    const int d = int(values.size()) - 1;
    assert(d >= 0 && comb.maximum() >= d);
    if (x.val() < values.size()) return values[x.val()];
    Mint prefix = 1;
    for (int i = 0; i <= d; ++i) {
        values[i] *= prefix * comb.inverse_factorial(i) * comb.inverse_factorial(d - i);
        prefix *= x - Mint(i);
    }
    Mint result = 0, suffix = 1;
    for (int i = d; i >= 0; --i) {
        result += suffix * values[i];
        suffix *= Mint(i) - x;
    }
    return result;
}

}  // namespace internal

// Given values[i] = f(start + i*step), return f(x) for deg f < values.size().
template <class Mint>
Mint lagrange_interpolate(const std::vector<Mint>& values, std::type_identity_t<Mint> x,
                          std::type_identity_t<Mint> start = 0,
                          std::type_identity_t<Mint> step = 1) {
    assert(!values.empty() && values.size() <= Mint::mod());
    if (values.size() == 1) return values[0];
    assert(step != Mint(0));
    x -= start;
    if (step != Mint(1)) x /= step;
    if (x.val() < values.size()) return values[x.val()];
    math::Combinatorics<Mint> comb(int(values.size()) - 1);
    auto work = values;
    return internal::lagrange_at_consecutive(work, x, comb);
}

}  // namespace m1une::fps

#endif  // M1UNE_FPS_LAGRANGE_INTERPOLATION_HPP
