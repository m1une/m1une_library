#ifndef M1UNE_MATH_MOD_OF_LINEAR_HPP
#define M1UNE_MATH_MOD_OF_LINEAR_HPP 1

#include <algorithm>
#include <cassert>
#include <cstdint>
#include <numeric>
#include <optional>
#include <vector>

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

// All indices hitting [l, r) in one period form a modular progression
// when listed in order of residue, not necessarily in order of index.
struct Hits {
    long long count, period, step, start;
};

inline Hits hits(long long m, long long a, long long b, long long l, long long r) {
    const auto [g, inv] = inv_gcd(a, m);
    auto below = [&](long long x) { return x / g + (x % g > b % g); };
    const long long lo = below(l), hi = below(r);
    const long long period = m / g;
    const auto start = static_cast<long long>(__int128_t(lo - b / g) * inv % period);
    return {hi - lo, period, inv, internal::safe_mod(start, period)};
}

inline long long first(long long n, long long m, long long a, long long b,
                       long long l, long long r) {
    if (n == 0 || l == r) return -1;
    if (l <= b && b < r) return 0;
    const auto h = hits(m, a, b, l, r);
    if (!h.count) return -1;
    const long long i = minimum(h.count, h.period, h.step, h.start);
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

inline long long count_distinct_mod_of_linear(long long n, long long m, long long a, long long /*b*/) {
    assert(n >= 0 && m > 0);
    return std::min(n, m / std::gcd(internal::safe_mod(a, m), m));
}

inline long long count_distinct_mod_of_linear(long long n, long long m, long long a, long long b,
                                              long long l, long long r) {
    const long long len = count_distinct_mod_of_linear(n, m, a, b);
    return count_mod_of_linear(len, m, a, b, l, r);
}

inline long long frequency_mod_of_linear(long long n, long long m, long long a,
                                         long long b, long long x) {
    assert(n >= 0 && m > 0 && 0 <= x && x < m);
    if (!n) return 0;
    const auto h = mod_of_linear_detail::hits(m, a, internal::safe_mod(b, m), x, x + 1);
    return !h.count || n <= h.start ? 0 : 1 + (n - 1 - h.start) / h.period;
}

inline long long kth_smallest_mod_of_linear(long long n, long long m, long long a, long long b,
                                            long long k) {
    assert(m > 0 && 0 <= k && k < n);
    a = internal::safe_mod(a, m);
    b = internal::safe_mod(b, m);
    if (a == 0 || n == 1) return b;
    if (k == 0) return mod_of_linear_detail::minimum(n, m, a, b);
    if (k == n - 1) return max_of_mod_of_linear(n, m, a, b);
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

// Select by index among matches, with k counted from zero.
inline long long kth_index_mod_of_linear(long long n, long long m, long long a, long long b,
                                        long long l, long long r, long long k) {
    assert(n >= 0 && m > 0 && 0 <= l && l <= r && r <= m && k >= 0);
    if (k >= n || l == r) return -1;
    if (l == 0 && r == m) return k;
    if (!k) return first_mod_of_linear(n, m, a, b, l, r);
    const auto h = mod_of_linear_detail::hits(m, a, internal::safe_mod(b, m), l, r);
    if (!h.count) return -1;
    const __int128_t offset = __int128_t(k / h.count) * h.period;
    if (offset >= n) return -1;
    const long long pos = kth_smallest_mod_of_linear(
        h.count, h.period, h.step, h.start, k % h.count);
    return offset + pos < n ? static_cast<long long>(offset + pos) : -1;
}

struct ModOfLinearStats {
    long long count;
    __int128_t sum, index_sum;
};

inline ModOfLinearStats range_stats_mod_of_linear(long long n, long long m, long long a,
                                                  long long b, long long l, long long r) {
    assert(n >= 0 && m > 0 && 0 <= l && l <= r && r <= m);
    if (!n || l == r) return {};
    if (l == 0 && r == m) {
        return {n, sum_of_mod_of_linear(n, m, a, b), __int128_t(n) * (n - 1) / 2};
    }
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
    return {static_cast<long long>(count), __int128_t(a * indices + b * count - m * quotients),
            __int128_t(indices)};
}

inline __int128_t range_sum_mod_of_linear(long long n, long long m, long long a, long long b,
                                          long long l, long long r) {
    return range_stats_mod_of_linear(n, m, a, b, l, r).sum;
}

inline __int128_t inversion_count_mod_of_linear(long long n, long long m, long long a, long long b) {
    assert(n >= 0 && m > 0);
    a = internal::safe_mod(a, m);
    if (n <= 1 || !a) return 0;
    b = internal::safe_mod(b, m);
    // For i < j, the carry q(j)-q(i)-floor(a*(j-i)/m) is exactly [y_i > y_j].
    // Sum by endpoint and by distance. Only the final count needs to fit.
    using U = __uint128_t;
    const auto q = generalized_floor_sum_table<U, 1, 1>(n, m, a, b);
    const auto d = b ? generalized_floor_sum_table<U, 1, 1>(n, m, a, 0LL) : q;
    return __int128_t(2 * q[1][1] - (n - 1) * q[0][1] - n * d[0][1] + d[1][1]);
}

inline __int128_t sum_k_smallest_mod_of_linear(long long n, long long m, long long a,
                                               long long b, long long k) {
    assert(m > 0 && 0 <= k && k <= n);
    if (!k) return 0;
    if (k == n) return sum_of_mod_of_linear(n, m, a, b);
    const long long x = kth_smallest_mod_of_linear(n, m, a, b, k - 1);
    const auto below = range_stats_mod_of_linear(n, m, a, b, 0, x);
    return below.sum + __int128_t(x) * (k - below.count);
}

inline __int128_t sum_k_largest_mod_of_linear(long long n, long long m, long long a,
                                              long long b, long long k) {
    assert(m > 0 && 0 <= k && k <= n);
    if (!k) return 0;
    return sum_of_mod_of_linear(n, m, a, b) - sum_k_smallest_mod_of_linear(n, m, a, b, n - k);
}

// A run represents (index + t*index_step, value + t*value_step), 0 <= t < count.
struct ModOfLinearRun {
    long long index, value, index_step, value_step, count;
};

namespace mod_of_linear_detail {

// After a record at i of value x, the next improvement needs a step
// (time, change) with -x <= change < 0. The two steps (p, up), (q, -down)
// generate all possible steps, with p*down + q*up = m. When down > x,
// any improving step must combine both with positive coefficients.
// Batch Euclidean subtractions, stopping as soon as down <= x.
template <class F>
void for_each_drop(long long n, long long m, long long a, long long x, F emit) {
    long long p = 1, q = 1, up = a, down = m - a;
    long long i = 0;
    while (up && down && x && q < n - i) {
        if (down <= x) {
            // Repeat the earliest feasible drop until it can no longer fit.
            const long long count = std::min(x / down, (n - 1 - i) / q);
            emit(i, x, q, down, count);
            i += count * q;
            x -= count * down;
        } else if (up >= down) {
            p += (up / down) * q;
            up %= down;
        } else {
            const long long steps = std::min(down / up, 1 + (down - x - 1) / up);
            q += steps * p;
            down -= steps * up;
        }
    }
}

inline std::vector<ModOfLinearRun> records(long long n, long long m, long long a,
                                           long long b, bool maxima) {
    if (!n) return {};
    std::vector<ModOfLinearRun> result;
    // Reflect maxima into minima. The first run includes index zero.
    for_each_drop(n, m, maxima && a ? m - a : a, maxima ? m - 1 - b : b,
                  [&](long long i, long long x, long long q, long long drop, long long count) {
        const long long skip = i != 0;
        const long long value = maxima ? m - 1 - x : x;
        const long long step = maxima ? drop : -drop;
        result.push_back({i + skip * q, value + skip * step, q, step, count + 1 - skip});
    });
    if (result.empty()) result.push_back({0, b, 0, 0, 1});
    return result;
}

inline __int128_t prefix_min_sum(long long n, long long m, long long a, long long b) {
    __int128_t result = __int128_t(n) * b;
    for_each_drop(n, m, a, b, [&](long long i, long long, long long q, long long drop, long long count) {
        // The t-th drop reduces the sum by drop * (n - i - t*q).
        const __int128_t twice_average = __int128_t(2) * (n - i) - __int128_t(count + 1) * q;
        result -= __int128_t(drop) * count * twice_average / 2;
    });
    return result;
}

}  // namespace mod_of_linear_detail

inline std::vector<ModOfLinearRun> prefix_minima_mod_of_linear(long long n, long long m,
                                                              long long a, long long b) {
    assert(n >= 0 && m > 0);
    return mod_of_linear_detail::records(n, m, internal::safe_mod(a, m), internal::safe_mod(b, m), false);
}

inline std::vector<ModOfLinearRun> prefix_maxima_mod_of_linear(long long n, long long m,
                                                              long long a, long long b) {
    assert(n >= 0 && m > 0);
    return mod_of_linear_detail::records(n, m, internal::safe_mod(a, m), internal::safe_mod(b, m), true);
}

// A constant-size view of y[i] = (a*i + b) mod m, with local indices in [0, n).
class ModOfLinear {
    long long _n, _m, _a, _b;

    long long term(long long i) const {
        return static_cast<long long>((__int128_t(_a) * i + _b) % _m);
    }

   public:
    ModOfLinear(long long n, long long m, long long a, long long b) : _n(n), _m(m) {
        assert(n >= 0 && m > 0);
        _a = internal::safe_mod(a, m);
        _b = internal::safe_mod(b, m);
    }

    long long size() const { return _n; }
    long long modulus() const { return _m; }
    long long period() const { return _m / std::gcd(_a, _m); }

    long long operator[](long long i) const {
        assert(0 <= i && i < _n);
        return term(i);
    }

    ModOfLinear slice(long long l, long long r) const {
        assert(0 <= l && l <= r && r <= _n);
        return ModOfLinear(r - l, _m, _a, term(l));
    }

    long long min() const {
        assert(_n > 0);
        return mod_of_linear_detail::minimum(_n, _m, _a, _b);
    }
    long long max() const { return max_of_mod_of_linear(_n, _m, _a, _b); }
    long long argmin() const { return argmin_of_mod_of_linear(_n, _m, _a, _b); }
    long long argmax() const { return argmax_of_mod_of_linear(_n, _m, _a, _b); }

    long long distinct_count() const { return count_distinct_mod_of_linear(_n, _m, _a, _b); }
    long long distinct_count(long long l, long long r) const {
        return count_distinct_mod_of_linear(_n, _m, _a, _b, l, r);
    }
    long long frequency(long long x) const {
        return frequency_mod_of_linear(_n, _m, _a, _b, x);
    }
    long long count(long long l, long long r) const {
        return count_mod_of_linear(_n, _m, _a, _b, l, r);
    }
    long long first(long long l, long long r) const {
        return first_mod_of_linear(_n, _m, _a, _b, l, r);
    }
    long long last(long long l, long long r) const {
        return last_mod_of_linear(_n, _m, _a, _b, l, r);
    }
    long long kth_index(long long l, long long r, long long k) const {
        return kth_index_mod_of_linear(_n, _m, _a, _b, l, r, k);
    }

    // Rotating residues by -x puts the two neighbors at opposite ends.
    std::optional<long long> next_value(long long x) const {
        assert(0 <= x && x <= _m);
        if (!_n || x == _m) return std::nullopt;
        const long long d = min_of_mod_of_linear(_n, _m, _a, _b - x);
        if (d >= _m - x) return std::nullopt;
        return x + d;
    }
    std::optional<long long> prev_value(long long x) const {
        assert(0 <= x && x <= _m);
        if (!_n || x == 0) return std::nullopt;
        const long long d = max_of_mod_of_linear(_n, _m, _a, _b - x);
        if (d < _m - x) return std::nullopt;
        return d - (_m - x);
    }

    long long kth_smallest(long long k) const {
        return kth_smallest_mod_of_linear(_n, _m, _a, _b, k);
    }
    long long kth_largest(long long k) const {
        assert(0 <= k && k < _n);
        return kth_smallest(_n - 1 - k);
    }
    // The k-th index after sorting by (value, index).
    long long kth_smallest_index(long long k) const {
        const long long x = kth_smallest(k);
        return kth_index(x, x + 1, k - count(0, x));
    }

    __int128_t sum() const { return sum_of_mod_of_linear(_n, _m, _a, _b); }
    __int128_t sum(long long l, long long r) const { return stats(l, r).sum; }
    ModOfLinearStats stats(long long l, long long r) const {
        return range_stats_mod_of_linear(_n, _m, _a, _b, l, r);
    }
    __int128_t sum_k_smallest(long long k) const {
        return sum_k_smallest_mod_of_linear(_n, _m, _a, _b, k);
    }
    __int128_t sum_k_largest(long long k) const {
        return sum_k_largest_mod_of_linear(_n, _m, _a, _b, k);
    }
    __int128_t inversion_count() const {
        return inversion_count_mod_of_linear(_n, _m, _a, _b);
    }

    std::vector<ModOfLinearRun> prefix_minima() const {
        return mod_of_linear_detail::records(_n, _m, _a, _b, false);
    }
    std::vector<ModOfLinearRun> prefix_maxima() const {
        return mod_of_linear_detail::records(_n, _m, _a, _b, true);
    }
    __int128_t sum_prefix_min() const {
        return mod_of_linear_detail::prefix_min_sum(_n, _m, _a, _b);
    }
    __int128_t sum_prefix_max() const {
        return __int128_t(_n) * (_m - 1) -
               mod_of_linear_detail::prefix_min_sum(_n, _m, _a ? _m - _a : 0, _m - 1 - _b);
    }
};

}  // namespace m1une::math

#endif  // M1UNE_MATH_MOD_OF_LINEAR_HPP
