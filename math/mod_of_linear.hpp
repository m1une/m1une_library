#ifndef M1UNE_MATH_MOD_OF_LINEAR_HPP
#define M1UNE_MATH_MOD_OF_LINEAR_HPP 1

#include <algorithm>
#include <cassert>
#include <cstdint>

#include "generalized_floor_sum.hpp"
#include "number_theory.hpp"

namespace m1une::math {

namespace mod_of_linear_detail {

// a and b are canonical residues. For each positive quotient q, the first
// term in its block has remainder (b - q * m) mod a. Visit the quotients
// in descending order to get step m mod a, as in Euclid's algorithm.
inline long long minimum(long long n, long long m, long long a, long long b) {
    long long best = b;
    while (best && a) {
        const __int128_t end = __int128_t(a) * (n - 1) + b;
        if (end < m) break;
        n = static_cast<long long>(end / m);
        b = static_cast<long long>(end % m) % a;
        best = std::min(best, b);
        const long long next = m % a;
        m = a;
        a = next;
    }
    return best;
}

// Reachable residues have the form b % g + j*g. Their earliest indices
// form another modular progression, this time modulo the period m/g.
inline long long first(long long n, long long m, long long a, long long b,
                       long long l, long long r) {
    if (n == 0 || l == r) return -1;
    if (l <= b && b < r) return 0;
    const auto [g, inv] = inv_gcd(a, m);
    auto below = [&](long long x) { return x / g + (x % g > b % g); };
    const long long lo = below(l), hi = below(r);
    if (lo == hi) return -1;
    const long long period = m / g;
    const auto start = static_cast<long long>(__int128_t(lo - b / g) * inv % period);
    const long long i = minimum(hi - lo, period, inv, internal::safe_mod(start, period));
    return i < n ? i : -1;
}

}  // namespace mod_of_linear_detail

// All functions use indices 0 <= i < n and least nonnegative residues.
inline long long min_of_mod_of_linear(long long n, long long m, long long a, long long b) {
    assert(n > 0 && m > 0);
    return mod_of_linear_detail::minimum(n, m, internal::safe_mod(a, m), internal::safe_mod(b, m));
}

inline long long max_of_mod_of_linear(long long n, long long m, long long a, long long b) {
    assert(n > 0 && m > 0);
    // Reflect each residue y to m-1-y without negating LLONG_MIN.
    return m - 1 - mod_of_linear_detail::minimum(
        n, m, internal::safe_mod(-(a % m), m), m - 1 - internal::safe_mod(b, m));
}

inline long long first_mod_of_linear(long long n, long long m, long long a, long long b,
                                     long long l, long long r) {
    assert(n >= 0 && m > 0 && 0 <= l && l <= r && r <= m);
    return mod_of_linear_detail::first(n, m, internal::safe_mod(a, m), internal::safe_mod(b, m), l, r);
}

inline long long last_mod_of_linear(long long n, long long m, long long a, long long b,
                                    long long l, long long r) {
    assert(n >= 0 && m > 0 && 0 <= l && l <= r && r <= m);
    if (n == 0) return -1;
    const auto end = static_cast<long long>((__int128_t(a) * (n - 1) + b) % m);
    const long long i = first_mod_of_linear(n, m, -(a % m), end, l, r);
    return i < 0 ? -1 : n - 1 - i;
}

inline long long argmin_of_mod_of_linear(long long n, long long m, long long a, long long b) {
    const long long x = min_of_mod_of_linear(n, m, a, b);
    return first_mod_of_linear(n, m, a, b, x, x + 1);
}

inline long long argmax_of_mod_of_linear(long long n, long long m, long long a, long long b) {
    const long long x = max_of_mod_of_linear(n, m, a, b);
    return first_mod_of_linear(n, m, a, b, x, x + 1);
}

inline __int128_t sum_of_mod_of_linear(long long n, long long m, long long a, long long b) {
    assert(n >= 0 && m > 0);
    if (n == 0) return 0;
    a = internal::safe_mod(a, m);
    b = internal::safe_mod(b, m);
    // Both terms may exceed 128 bits. Their difference lies in [0, n*m),
    // so computing modulo 2^128 recovers the exact sum.
    const __uint128_t raw = __uint128_t(n) * (n - 1) / 2 * a + __uint128_t(n) * b;
    return __int128_t(raw - internal::floor_sum_unsigned(n, m, a, b) * m);
}

inline long long count_mod_of_linear(long long n, long long m, long long a, long long b,
                                     long long l, long long r) {
    assert(n >= 0 && m > 0 && 0 <= l && l <= r && r <= m);
    if (n == 0 || l == r) return 0;
    a = internal::safe_mod(a, m);
    const auto base = static_cast<unsigned long long>(internal::safe_mod(b, m)) + m;
    // Shifting by m-x adds one to the quotient exactly for residues >= x.
    return static_cast<long long>(internal::floor_sum_unsigned(n, m, a, base - l)
                                - internal::floor_sum_unsigned(n, m, a, base - r));
}

inline long long kth_smallest_mod_of_linear(long long n, long long m, long long a, long long b,
                                            long long k) {
    assert(m > 0 && 0 <= k && k < n);
    a = internal::safe_mod(a, m);
    b = internal::safe_mod(b, m);
    const auto base = internal::floor_sum_unsigned(n, m, a, b);
    long long lo = 0, hi = m - 1;
    while (lo < hi) {
        const long long mid = lo + (hi - lo) / 2;
        const auto shift = static_cast<unsigned long long>(b) + (m - 1 - mid);
        const auto greater = internal::floor_sum_unsigned(n, m, a, shift) - base;
        if (greater < __uint128_t(n - k)) hi = mid;
        else lo = mid + 1;
    }
    return lo;
}

// Sum residues in the value interval [l, r), with multiplicity.
inline __int128_t range_sum_mod_of_linear(long long n, long long m, long long a, long long b,
                                          long long l, long long r) {
    assert(n >= 0 && m > 0 && 0 <= l && l <= r && r <= m);
    if (!n || l == r) return 0;
    if (l == 0 && r == m) return sum_of_mod_of_linear(n, m, a, b);
    a = internal::safe_mod(a, m);
    b = internal::safe_mod(b, m);
    // Write ai+b = mq+y. The two floors differ only for l <= y < r,
    // where they are q and q-1. The difference of their squares is 2q-1.
    using U = __uint128_t;
    const auto left = generalized_floor_sum_table<U, 1, 2>(n, m, a, b - l);
    const auto right = generalized_floor_sum_table<U, 1, 2>(n, m, a, b - r);
    const U count = left[0][1] - right[0][1];
    const U indices = left[1][1] - right[1][1];
    // Take differences modulo 2^128 before dividing. Since 0 <= q <= i,
    // twice the selected quotient sum fits exactly, even if the moments wrap.
    const U quotients = (left[0][2] - right[0][2] + count) / 2;
    return __int128_t(a * indices + b * count - m * quotients);
}

inline __int128_t sum_k_smallest_mod_of_linear(long long n, long long m, long long a,
                                               long long b, long long k) {
    assert(m > 0 && 0 <= k && k <= n);
    if (!k) return 0;
    if (k == n) return sum_of_mod_of_linear(n, m, a, b);
    const long long x = kth_smallest_mod_of_linear(n, m, a, b, k - 1);
    const long long below = count_mod_of_linear(n, m, a, b, 0, x);
    return range_sum_mod_of_linear(n, m, a, b, 0, x) + __int128_t(x) * (k - below);
}

inline __int128_t sum_k_largest_mod_of_linear(long long n, long long m, long long a,
                                              long long b, long long k) {
    assert(m > 0 && 0 <= k && k <= n);
    if (!k) return 0;
    return sum_of_mod_of_linear(n, m, a, b) - sum_k_smallest_mod_of_linear(n, m, a, b, n - k);
}

}  // namespace m1une::math

#endif  // M1UNE_MATH_MOD_OF_LINEAR_HPP
