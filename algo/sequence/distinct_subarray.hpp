#ifndef M1UNE_ALGO_SEQUENCE_DISTINCT_SUBARRAY_HPP
#define M1UNE_ALGO_SEQUENCE_DISTINCT_SUBARRAY_HPP 1

#include <algorithm>
#include <cassert>
#include <limits>
#include <numeric>
#include <vector>

namespace m1une::algo {

namespace detail {

// Link each position to the next equal key in one stable tie order.
template <class Sequence, bool Start>
std::vector<int> distinct_limits(const Sequence& a) {
    assert(a.size() < std::numeric_limits<int>::max());
    int n = int(a.size());
    std::vector<int> order(n), limit(n + 1, Start ? 0 : n);
    std::iota(order.begin(), order.end(), 0);
    std::sort(order.begin(), order.end(), [&](int i, int j) {
        if (a[i] < a[j]) return true;
        if (a[j] < a[i]) return false;
        return i < j;
    });
    for (int k = 1; k < n; ++k) {
        int i = order[k - 1], j = order[k];
        if (a[i] < a[j]) continue;
        if constexpr (Start) limit[j + 1] = i + 1;
        else limit[i] = j;
    }
    if constexpr (Start) {
        for (int r = 1; r <= n; ++r) limit[r] = std::max(limit[r], limit[r - 1]);
    } else {
        for (int l = n; l-- > 0;) limit[l] = std::min(limit[l], limit[l + 1]);
    }
    return limit;
}

}  // namespace detail

template <class Sequence>
std::vector<int> distinct_subarray_ends(const Sequence& a) {
    return detail::distinct_limits<Sequence, false>(a);
}

template <class Sequence>
std::vector<int> distinct_subarray_starts(const Sequence& a) {
    return detail::distinct_limits<Sequence, true>(a);
}

}  // namespace m1une::algo

#endif  // M1UNE_ALGO_SEQUENCE_DISTINCT_SUBARRAY_HPP
