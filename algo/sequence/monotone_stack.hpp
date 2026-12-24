#ifndef M1UNE_ALGO_SEQUENCE_MONOTONE_STACK_HPP
#define M1UNE_ALGO_SEQUENCE_MONOTONE_STACK_HPP 1

#include <cassert>
#include <limits>
#include <vector>

namespace m1une::algo {

namespace detail {

// The answer at j links to the next candidate on the implicit stack.
// Each skipped candidate is popped permanently.
template <bool Left, class Sequence, class Accept>
std::vector<int> nearest_indices(const Sequence& a, Accept accept) {
    assert(a.size() <= std::numeric_limits<int>::max());
    const int n = int(a.size());
    std::vector<int> result(n);
    constexpr int step = Left ? 1 : -1;
    const int missing = Left ? -1 : n;
    for (int i = Left ? 0 : n - 1; i != (Left ? n : -1); i += step) {
        int j = i - step;
        while (j != missing && !accept(a[j], a[i])) j = result[j];
        result[i] = j;
    }
    return result;
}

}  // namespace detail

template <class Sequence>
std::vector<int> previous_smaller(const Sequence& a) {
    return detail::nearest_indices<true>(a, [](const auto& x, const auto& y) { return x < y; });
}

template <class Sequence>
std::vector<int> previous_smaller_or_equal(const Sequence& a) {
    return detail::nearest_indices<true>(a, [](const auto& x, const auto& y) { return !(y < x); });
}

template <class Sequence>
std::vector<int> previous_greater(const Sequence& a) {
    return detail::nearest_indices<true>(a, [](const auto& x, const auto& y) { return y < x; });
}

template <class Sequence>
std::vector<int> previous_greater_or_equal(const Sequence& a) {
    return detail::nearest_indices<true>(a, [](const auto& x, const auto& y) { return !(x < y); });
}

template <class Sequence>
std::vector<int> next_smaller(const Sequence& a) {
    return detail::nearest_indices<false>(a, [](const auto& x, const auto& y) { return x < y; });
}

template <class Sequence>
std::vector<int> next_smaller_or_equal(const Sequence& a) {
    return detail::nearest_indices<false>(a, [](const auto& x, const auto& y) { return !(y < x); });
}

template <class Sequence>
std::vector<int> next_greater(const Sequence& a) {
    return detail::nearest_indices<false>(a, [](const auto& x, const auto& y) { return y < x; });
}

template <class Sequence>
std::vector<int> next_greater_or_equal(const Sequence& a) {
    return detail::nearest_indices<false>(a, [](const auto& x, const auto& y) { return !(x < y); });
}

}  // namespace m1une::algo

#endif  // M1UNE_ALGO_SEQUENCE_MONOTONE_STACK_HPP
