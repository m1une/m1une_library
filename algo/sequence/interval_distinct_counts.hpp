#ifndef M1UNE_ALGO_SEQUENCE_INTERVAL_DISTINCT_COUNTS_HPP
#define M1UNE_ALGO_SEQUENCE_INTERVAL_DISTINCT_COUNTS_HPP 1

#include <algorithm>
#include <cassert>
#include <limits>
#include <numeric>
#include <vector>

namespace m1une::algo {

template <class Color = int>
struct ColoredInterval {
    int l, r;
    Color color;
};

// Count distinct colors covering each position with half-open intervals.
template <class Color = int>
std::vector<int> interval_distinct_counts(int n, std::vector<ColoredInterval<Color>> intervals) {
    assert(0 <= n && n < std::numeric_limits<int>::max());
    assert(intervals.size() <= std::numeric_limits<int>::max());
    std::sort(intervals.begin(), intervals.end(), [](const auto& a, const auto& b) {
        if (a.color < b.color) return true;
        if (b.color < a.color) return false;
        return a.l < b.l;
    });

    std::vector<int> delta(n + 1);
    int end = 0;
    for (int i = 0; i < int(intervals.size()); ++i) {
        const auto& [l, r, color] = intervals[i];
        assert(0 <= l && l <= r && r <= n);
        if (i == 0 || intervals[i - 1].color < color) end = 0;
        // Earlier intervals of this color already cover [l, min(end, r)).
        const int start = std::max(l, end);
        if (start < r) {
            ++delta[start];
            --delta[r];
            end = r;
        }
    }
    delta.pop_back();
    std::partial_sum(delta.begin(), delta.end(), delta.begin());
    return delta;
}

}  // namespace m1une::algo

#endif  // M1UNE_ALGO_SEQUENCE_INTERVAL_DISTINCT_COUNTS_HPP
