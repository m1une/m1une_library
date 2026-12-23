#ifndef M1UNE_MATH_EXPONENTIAL_POLYNOMIAL_SUM_HPP
#define M1UNE_MATH_EXPONENTIAL_POLYNOMIAL_SUM_HPP 1

#include <cassert>
#include <cstdint>
#include <limits>
#include <vector>

#include "combinatorics.hpp"
#include "fps/formal_power_series.hpp"
#include "prime_sieve.hpp"

namespace m1une::math {

namespace exponential_sum_detail {

template <class Mint>
void check_degree(int degree) {
    assert(0 <= degree && degree <= std::numeric_limits<int>::max() - 2);
    assert(std::uint64_t(degree) + 1 < Mint::mod());
}

// Sample S(t) = sum_{i<t} r^i i^degree. Only primes need exponentiation.
// The sieve is gone before the factorial tables are allocated.
template <class Mint>
std::vector<Mint> samples(Mint r, int degree, int count) {
    std::vector<Mint> values(count + 1);
    PrimeSieve sieve(count - 1);
    values[1] = 1;
    for (int i = 2; i < count; ++i) {
        const int p = sieve.min_prime_factor(i);
        values[i] = i == p ? Mint(i).pow(degree) : values[p] * values[i / p];
    }
    Mint sum = 0, power = 1;
    for (int i = 0; i < count; ++i) {
        const Mint term = power * values[i];
        values[i] = sum;
        sum += term;
        power *= r;
    }
    values[count] = sum;
    return values;
}

// S(t) = C + r^t Q(t), deg Q <= d. Applying (shift - r)^(d+1)
// kills the second term and multiplies C by (1-r)^(d+1).
template <class Mint>
Mint constant(Mint r, const std::vector<Mint>& sums, const Combinatorics<Mint>& comb) {
    const int order = int(sums.size()) - 1;
    Mint result = 0, factor = 1;
    for (int i = 0; i < order; ++i) {
        result += factor * comb.binom(order, i) * sums[order - i];
        factor *= -r;
    }
    return result / (Mint(1) - r).pow(order);
}

// Lagrange interpolation at consecutive nodes, consuming the samples.
template <class Mint>
Mint evaluate(std::vector<Mint>& values, Mint x, const Combinatorics<Mint>& comb) {
    const int d = int(values.size()) - 1;
    if (x.val() <= static_cast<std::uint32_t>(d)) return values[x.val()];
    Mint prefix = 1;
    for (int i = 0; i <= d; ++i) {
        values[i] *= prefix * comb.inverse_factorial(i) * comb.inverse_factorial(d - i);
        prefix *= x - Mint(i);
    }
    Mint result = 0, suffix = 1;
    for (int i = d; i >= 0; --i) {
        result += suffix * values[i];
        suffix *= Mint(i) - x;  // Incorporate (-1)^(d-i) in the next weight.
    }
    return result;
}

// The exponential generating function is (1-r^n exp(nx))/(1-r exp(x)).
// At r=1 remove the common factor -x. The infinite sum uses numerator 1.
template <class Mint>
std::vector<Mint> moments(Mint r, int maximum, long long n, bool infinite) {
    check_degree<Mint>(maximum);
    assert(n >= 0 && (!infinite || r != Mint(1)));
    const int len = maximum + 1;
    if (!infinite && !n) return std::vector<Mint>(len);
    if (r == Mint(0)) {
        std::vector<Mint> result(len);
        result[0] = 1;
        return result;
    }
    const bool ordinary = r == Mint(1);
    Combinatorics<Mint> comb(len);
    fps::FormalPowerSeries<Mint> denominator(len);
    for (int i = 0; i < len; ++i) {
        denominator[i] = ordinary ? comb.inverse_factorial(i + 1) : -r * comb.inverse_factorial(i);
    }
    if (!ordinary) denominator[0] += Mint(1);
    auto result = denominator.inv(len);
    if (!infinite) {
        Mint power = ordinary ? Mint(n) : -r.pow(n);
        // Reuse the denominator buffer for the numerator.
        for (int i = 0; i < len; ++i) {
            denominator[i] = power * comb.inverse_factorial(i + int(ordinary));
            power *= Mint(n);
        }
        if (!ordinary) denominator[0] += Mint(1);
        result *= denominator;
        result.resize(len);
    }
    for (int i = 0; i < len; ++i) result[i] *= comb.factorial(i);
    return result;
}

template <class Mint>
Mint combine(Mint r, const std::vector<Mint>& coefficients, long long n, bool infinite) {
    assert(n >= 0 && (!infinite || r != Mint(1)));
    if (coefficients.empty() || (!infinite && !n)) return 0;
    if (r == Mint(0)) return coefficients[0];
    assert(coefficients.size() < std::numeric_limits<int>::max());
    const auto sums = moments(r, int(coefficients.size()) - 1, n, infinite);
    Mint answer = 0;
    for (std::size_t i = 0; i < sums.size(); ++i) answer += coefficients[i] * sums[i];
    return answer;
}

}  // namespace exponential_sum_detail

template <class Mint>
Mint exponential_power_sum(Mint r, int degree, long long n) {
    exponential_sum_detail::check_degree<Mint>(degree);
    assert(n >= 0);
    if (!n) return 0;
    if (!degree) return r == Mint(1) ? Mint(n) : (Mint(1) - r.pow(n)) / (Mint(1) - r);
    if (r == Mint(0)) return 0;
    const int count = n <= degree + 1 ? int(n) : degree + 1;
    auto sums = exponential_sum_detail::samples(r, degree, count);
    if (n == count) return sums.back();
    Combinatorics<Mint> comb(degree + 1);
    if (r == Mint(1)) return exponential_sum_detail::evaluate(sums, Mint(n), comb);

    const Mint c = exponential_sum_detail::constant(r, sums, comb);
    sums.pop_back();
    const Mint inverse = r.inv();
    Mint power = 1;
    for (auto& s : sums) {
        s = (s - c) * power;
        power *= inverse;
    }
    return c + r.pow(n) * exponential_sum_detail::evaluate(sums, Mint(n), comb);
}

template <class Mint>
Mint exponential_power_sum_limit(Mint r, int degree) {
    exponential_sum_detail::check_degree<Mint>(degree);
    assert(r != Mint(1));
    if (!degree) return (Mint(1) - r).inv();
    if (r == Mint(0)) return 0;
    auto sums = exponential_sum_detail::samples(r, degree, degree + 1);
    return exponential_sum_detail::constant(r, sums, Combinatorics<Mint>(degree + 1));
}

template <class Mint>
std::vector<Mint> exponential_power_sums(Mint r, int maximum, long long n) {
    return exponential_sum_detail::moments(r, maximum, n, false);
}

template <class Mint>
std::vector<Mint> exponential_power_sums_limit(Mint r, int maximum) {
    return exponential_sum_detail::moments(r, maximum, 0, true);
}

template <class Mint>
Mint exponential_polynomial_sum(Mint r, const std::vector<Mint>& coefficients, long long n) {
    return exponential_sum_detail::combine(r, coefficients, n, false);
}

template <class Mint>
Mint exponential_polynomial_sum_limit(Mint r, const std::vector<Mint>& coefficients) {
    return exponential_sum_detail::combine(r, coefficients, 0, true);
}

}  // namespace m1une::math

#endif  // M1UNE_MATH_EXPONENTIAL_POLYNOMIAL_SUM_HPP
