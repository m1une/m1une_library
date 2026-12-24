#ifndef M1UNE_ALGO_SEQUENCE_SUBARRAY_SUM_COUNT_HPP
#define M1UNE_ALGO_SEQUENCE_SUBARRAY_SUM_COUNT_HPP 1

#include <algorithm>
#include <cassert>
#include <cstdint>
#include <limits>
#include <type_traits>
#include <vector>

namespace m1une::algo {

// Count nonempty subarrays whose sums are in [lower, upper).
template <class T>
long long count_subarray_sums(const std::vector<T>& a, __int128_t lower, __int128_t upper) {
    static_assert(std::is_integral_v<T> && sizeof(T) <= 8);
    assert(lower <= upper && a.size() < std::numeric_limits<int>::max());
    if (lower == upper || a.empty()) return 0;
    const int n = int(a.size());
    using Wide = __int128_t;
    if (std::all_of(a.begin(), a.end(), [](T x) { return x >= 0; })) {
        auto below = [&](Wide bound) -> long long {
            if (bound <= 0) return 0;
            long long count = 0;
            Wide sum = 0;
            for (int l = 0, r = 0; r < n; ++r) {
                sum += a[r];
                while (sum >= bound) sum -= a[l++];
                count += r + 1 - l;
            }
            return count;
        };
        return below(upper) - below(lower);
    }

    std::vector<Wide> prefix(n + 1), tmp(n + 1);
    for (int i = 0; i < n; ++i) prefix[i + 1] = prefix[i] + a[i];
    auto solve = [&](auto& self, int l, int r) -> long long {
        if (r - l <= 1) return 0;
        int m = l + (r - l) / 2;
        long long result = self(self, l, m) + self(self, m, r);
        // Both windows move right as the left prefix increases.
        for (int i = l, lo = m, hi = m; i < m; ++i) {
            while (lo < r && prefix[lo] - prefix[i] < lower) ++lo;
            while (hi < r && prefix[hi] - prefix[i] < upper) ++hi;
            result += hi - lo;
        }
        auto p = prefix.begin();
        std::merge(p + l, p + m, p + m, p + r, tmp.begin() + l);
        std::copy(tmp.begin() + l, tmp.begin() + r, p + l);
        return result;
    };
    return solve(solve, 0, n + 1);
}

}  // namespace m1une::algo

#endif  // M1UNE_ALGO_SEQUENCE_SUBARRAY_SUM_COUNT_HPP
