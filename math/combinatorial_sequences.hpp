#ifndef M1UNE_MATH_COMBINATORIAL_SEQUENCES_HPP
#define M1UNE_MATH_COMBINATORIAL_SEQUENCES_HPP 1

#include <cassert>
#include <cstdint>
#include <limits>
#include <vector>

#include "fps/formal_power_series.hpp"
#include "bernoulli.hpp"
#include "combinatorics.hpp"
#include "partition_function.hpp"

namespace m1une {
namespace math {

template <class Mint>
std::vector<Mint> catalan_numbers(int maximum) {
    assert(maximum >= 0);
    assert(static_cast<uint64_t>(maximum) + 1 < Mint::mod());

    std::vector<Mint> inverse(maximum + 2);
    inverse[1] = 1;
    for (int i = 2; i <= maximum + 1; i++) {
        inverse[i] = Mint(0) - Mint(Mint::mod() / uint32_t(i)) * inverse[Mint::mod() % uint32_t(i)];
    }

    std::vector<Mint> result(maximum + 1);
    result[0] = 1;
    for (int n = 0; n < maximum; n++) {
        result[n + 1] = result[n] * Mint(2) * Mint(2LL * n + 1) * inverse[n + 2];
    }
    return result;
}

template <class Mint>
std::vector<Mint> bell_numbers(int maximum) {
    assert(maximum >= 0);
    assert(static_cast<uint64_t>(maximum) < Mint::mod());

    using Fps = fps::FormalPowerSeries<Mint>;
    Combinatorics<Mint> combinations(maximum);
    Fps exponent(maximum + 1);
    for (int i = 1; i <= maximum; i++) {
        exponent[i] = combinations.inverse_factorial(i);
    }

    Fps generating_function = exponent.exp(maximum + 1);
    std::vector<Mint> result(maximum + 1);
    for (int i = 0; i <= maximum; i++) {
        result[i] = generating_function[i] * combinations.factorial(i);
    }
    return result;
}

// Coefficients of the falling factorial x(x-1)...(x-n+1), in ascending order.
template <class Mint>
std::vector<Mint> stirling_numbers_first_kind(int n) {
    assert(n >= 0 && static_cast<uint64_t>(n) < Mint::mod());
    if (n == 0) return {Mint(1)};
    if (n == 1) return {Mint(0), Mint(1)};

    // P_{2m}(x) = P_m(x) P_m(x-m).
    const int m = n / 2;
    fps::FormalPowerSeries<Mint> row = stirling_numbers_first_kind<Mint>(m);
    row *= row.taylor_shift(Mint(-m));
    if (n & 1) {
        row.emplace_back(0);
        for (int i = n; i > 0; --i) row[i] = row[i - 1] - Mint(n - 1) * row[i];
    }
    return row;
}

// Count subsets by sum using log(product (1 + x^weight)).
template <class Mint>
std::vector<Mint> subset_sum_counts(const std::vector<int>& weights, int limit) {
    assert(0 <= limit && limit < std::numeric_limits<int>::max());
    assert(static_cast<uint64_t>(limit) < Mint::mod());
    std::vector<int> frequency(limit + 1);
    for (int weight : weights) {
        assert(weight >= 0);
        if (weight <= limit) ++frequency[weight];
    }
    fps::FormalPowerSeries<Mint> logarithm(limit + 1);
    std::vector<Mint> inverse(limit + 1);
    if (limit > 0) inverse[1] = 1;
    for (int i = 2; i <= limit; ++i) {
        inverse[i] = Mint(0) - Mint(Mint::mod() / i) * inverse[Mint::mod() % i];
    }
    for (int v = 1; v <= limit; ++v) {
        if (!frequency[v]) continue;
        const Mint count = frequency[v];
        for (int j = 1; j <= limit / v; ++j) {
            const Mint term = count * inverse[j];
            if (j & 1) logarithm[v * j] += term;
            else logarithm[v * j] -= term;
        }
    }
    auto result = logarithm.exp(limit + 1);
    if (frequency[0]) result *= Mint(2).pow(frequency[0]);
    return result;
}

template <class Mint>
std::vector<Mint> stirling_numbers_second_kind(int n) {
    assert(n >= 0);
    assert(static_cast<uint64_t>(n) < Mint::mod());

    Combinatorics<Mint> combinations(n);
    std::vector<Mint> powers(n + 1);
    std::vector<Mint> signs(n + 1);
    for (int i = 0; i <= n; i++) {
        powers[i] = Mint(i).pow(n) * combinations.inverse_factorial(i);
        signs[i] = combinations.inverse_factorial(i);
        if (i & 1) signs[i] = Mint(0) - signs[i];
    }

    std::vector<Mint> result = fps::convolution(powers, signs);
    result.resize(n + 1);
    return result;
}

namespace detail {

// Extract x^k before powering. Only N-k+1 coefficients of the unit
// series are needed, even when the requested column starts near N.
template <bool FirstKind, class Mint>
std::vector<Mint> stirling_column(int maximum, int k) {
    assert(0 <= maximum && maximum < std::numeric_limits<int>::max());
    assert(k >= 0 && static_cast<uint64_t>(maximum) < Mint::mod());
    std::vector<Mint> result(maximum + 1);
    if (k > maximum) return result;
    if (k == 0 || k == maximum) {
        result[k] = 1;
        return result;
    }

    const int length = maximum - k + 1;
    Combinatorics<Mint> comb(length);
    fps::FormalPowerSeries<Mint> series(length);
    for (int i = 0; i < length; ++i) {
        if constexpr (FirstKind) {
            series[i] = comb.inverse(i + 1);
            if (i & 1) series[i] = -series[i];
        } else {
            series[i] = comb.inverse_factorial(i + 1);
        }
    }
    if (k > 1) series = series.pow(k, length);
    Mint scale = 1;
    for (int n = k; n <= maximum; ++n) {
        if (n > k) scale *= Mint(n);
        result[n] = scale * series[n - k];  // n! / k!
    }
    return result;
}

}  // namespace detail

template <class Mint>
std::vector<Mint> stirling_numbers_first_kind_fixed_k(int maximum, int k) {
    return detail::stirling_column<true, Mint>(maximum, k);
}

template <class Mint>
std::vector<Mint> stirling_numbers_second_kind_fixed_k(int maximum, int k) {
    return detail::stirling_column<false, Mint>(maximum, k);
}

template <class Mint>
std::vector<Mint> derangement_numbers(int maximum) {
    assert(maximum >= 0);

    std::vector<Mint> result(maximum + 1);
    result[0] = 1;
    if (maximum >= 1) result[1] = 0;
    for (int n = 2; n <= maximum; n++) {
        result[n] = Mint(n - 1) * (result[n - 1] + result[n - 2]);
    }
    return result;
}

}  // namespace math
}  // namespace m1une

#endif  // M1UNE_MATH_COMBINATORIAL_SEQUENCES_HPP
