#ifndef M1UNE_ALGO_SEQUENCE_DISTINCT_SUBARRAY_HPP
#define M1UNE_ALGO_SEQUENCE_DISTINCT_SUBARRAY_HPP 1

#include <algorithm>
#include <array>
#include <cassert>
#include <limits>
#include <numeric>
#include <type_traits>
#include <vector>

namespace m1une::algo {

namespace detail {

// Fold each repeated key's boundary into the running limit in scan order.
template <bool Start, class Position>
std::vector<int> scan_distinct_limits(int n, Position position) {
    std::vector<int> limit(n + 1, Start ? 0 : n);
    if constexpr (Start) {
        for (int i = 0; i < n; ++i) {
            int& last = position(i);
            limit[i + 1] = std::max(limit[i], last);
            last = i + 1;
        }
    } else {
        for (int i = n; i-- > 0;) {
            int& next = position(i);
            limit[i] = std::min(limit[i + 1], next);
            next = i;
        }
    }
    return limit;
}

template <bool Start, class Sequence>
std::vector<int> dense_distinct_limits(const Sequence& a, int alphabet_size) {
    assert(a.size() < std::numeric_limits<int>::max() && alphabet_size >= 0);
    const int n = int(a.size());
    std::vector<int> pos(alphabet_size, Start ? 0 : n);
    return scan_distinct_limits<Start>(n, [&](int i) -> int& {
        assert(a[i] >= 0 && static_cast<std::size_t>(a[i]) < pos.size());
        return pos[a[i]];
    });
}

// Link each position to the next equal key in one stable tie order.
template <class Sequence, bool Start>
std::vector<int> distinct_limits(const Sequence& a) {
    assert(a.size() < std::numeric_limits<int>::max());
    int n = int(a.size());
    using Key = std::remove_cvref_t<decltype(a[0])>;
    if constexpr (std::is_integral_v<Key> && sizeof(Key) == 1) {
        std::array<int, 256> pos;
        pos.fill(Start ? 0 : n);
        return scan_distinct_limits<Start>(n, [&](int i) -> int& {
            return pos[static_cast<unsigned char>(a[i])];
        });
    }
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

template <class Sequence>
std::vector<int> distinct_subarray_ends(const Sequence& a, int alphabet_size) {
    return detail::dense_distinct_limits<false>(a, alphabet_size);
}

template <class Sequence>
std::vector<int> distinct_subarray_starts(const Sequence& a, int alphabet_size) {
    return detail::dense_distinct_limits<true>(a, alphabet_size);
}

}  // namespace m1une::algo

#endif  // M1UNE_ALGO_SEQUENCE_DISTINCT_SUBARRAY_HPP
