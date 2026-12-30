#ifndef M1UNE_FPS_EXPONENTIAL_GENERATING_FUNCTION_HPP
#define M1UNE_FPS_EXPONENTIAL_GENERATING_FUNCTION_HPP 1

#include <cassert>
#include <cstddef>
#include <type_traits>
#include <utility>
#include <vector>

#include "../combinatorics.hpp"
#include "formal_power_series.hpp"

namespace m1une::fps {

// Change between a sequence a[n] and the ordinary coefficients of its
// exponential generating function sum a[n] x^n / n!.
template <class Mint>
FormalPowerSeries<Mint> to_egf(std::vector<Mint> values,
                               const math::Combinatorics<Mint>& comb) {
    assert(values.size() <= std::size_t(comb.maximum()) + 1);
    for (int i = 0; i < int(values.size()); ++i) values[i] *= comb.inverse_factorial(i);
    return FormalPowerSeries<Mint>(std::move(values));
}

template <class Mint>
FormalPowerSeries<Mint> to_egf(std::vector<Mint> values) {
    assert(values.size() <= Mint::mod());
    Mint factorial = 1;
    for (int i = 2; i < int(values.size()); ++i) factorial *= Mint(i);
    Mint inverse = factorial.inv();
    for (int i = int(values.size()) - 1; i >= 2; --i) {
        values[i] *= inverse;
        inverse *= Mint(i);
    }
    return FormalPowerSeries<Mint>(std::move(values));
}

template <class Mint>
std::vector<Mint> from_egf(std::vector<Mint> coefficients,
                           const math::Combinatorics<Mint>& comb) {
    assert(coefficients.size() <= std::size_t(comb.maximum()) + 1);
    for (int i = 0; i < int(coefficients.size()); ++i) coefficients[i] *= comb.factorial(i);
    return coefficients;
}

template <class Mint>
std::vector<Mint> from_egf(std::vector<Mint> coefficients) {
    assert(coefficients.size() <= Mint::mod());
    Mint factorial = 1;
    for (int i = 2; i < int(coefficients.size()); ++i) {
        factorial *= Mint(i);
        coefficients[i] *= factorial;
    }
    return coefficients;
}

// c[k] = sum_i binom(k,i) a[i] b[k-i].
template <class Mint>
std::vector<Mint> binomial_convolution(std::vector<Mint> a, std::vector<Mint> b) {
    if (a.empty() || b.empty()) return {};
    assert(a.size() + b.size() - 1 <= Mint::mod());
    auto left = to_egf(std::move(a));
    auto right = to_egf(std::move(b));
    return from_egf(m1une::fps::convolution(left, right));
}

// b[n] = sum_i binom(n,i) a[i] shift^(n-i). Multiply the EGF by exp(shift*x).
template <class Mint>
std::vector<Mint> binomial_transform(std::vector<Mint> values,
                                      std::type_identity_t<Mint> shift = 1) {
    assert(values.size() <= Mint::mod());
    if (values.size() < 2 || shift == Mint(0)) return values;
    std::vector<Mint> powers(values.size(), Mint(1));
    for (int i = 1; i < int(powers.size()); ++i) powers[i] = powers[i - 1] * shift;
    auto f = to_egf(std::move(values));
    return from_egf(f.mul_trunc(to_egf(std::move(powers))));
}

template <class Mint>
std::vector<Mint> inverse_binomial_transform(std::vector<Mint> values,
                                              std::type_identity_t<Mint> shift = 1) {
    return binomial_transform(std::move(values), Mint(0) - shift);
}

}  // namespace m1une::fps

#endif  // M1UNE_FPS_EXPONENTIAL_GENERATING_FUNCTION_HPP
