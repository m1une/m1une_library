#ifndef M1UNE_ALGO_SEQUENCE_LIS_HPP
#define M1UNE_ALGO_SEQUENCE_LIS_HPP 1

#include <algorithm>
#include <cassert>
#include <vector>

namespace m1une {
namespace algo {

namespace lis_detail {

// Traverse in either direction. Reversing both the order of indices and
// the comparison yields lengths starting at each position without negation.
template <bool Reverse, bool Restore, class T>
std::vector<int> scan(const std::vector<T>& a, bool strict) {
    const int n = int(a.size());
    std::vector<int> tails, data(n);
    // In restoration mode tails becomes the output. Keep its capacity
    // proportional to the LIS length even for a long decreasing input.
    if constexpr (!Restore) tails.reserve(n);
    auto less = [&](int i, int j) {
        if constexpr (Reverse) return a[j] < a[i];
        else return a[i] < a[j];
    };
    for (int step = 0; step < n; ++step) {
        const int i = Reverse ? n - 1 - step : step;
        auto it = strict ? std::lower_bound(tails.begin(), tails.end(), i, less)
                         : std::upper_bound(tails.begin(), tails.end(), i, less);
        const int k = int(it - tails.begin());
        if constexpr (Restore) data[i] = k ? tails[k - 1] : -1;
        else data[i] = k + 1;
        if (it == tails.end()) tails.push_back(i);
        else *it = i;
    }
    if constexpr (!Restore) return data;
    if (tails.empty()) return {};
    int i = tails.back();
    for (int k = int(tails.size()) - 1; k >= 0; --k) {
        tails[k] = i;
        i = data[i];
    }
    return tails;
}

}  // namespace lis_detail

// Returns zero-based indices. Set strict=false to allow equal neighbors.
template <class T>
std::vector<int> lis(const std::vector<T>& a, bool strict = true) {
    return lis_detail::scan<false, true>(a, strict);
}

template <class T>
std::vector<int> lis_dp(const std::vector<T>& a, bool strict = true) {
    return lis_detail::scan<false, false>(a, strict);
}

struct LisInfo {
    int length = 0;
    std::vector<int> ending, starting;
    std::vector<int> candidates, required;
};

namespace lis_detail {

template <class T>
LisInfo classify(const std::vector<T>& a, bool strict) {
    LisInfo result;
    result.ending = lis_dp(a, strict);
    result.starting = scan<true, false>(a, strict);
    for (int x : result.ending) result.length = std::max(result.length, x);
    for (int i = 0; i < int(a.size()); ++i) {
        if (result.ending[i] + result.starting[i] == result.length + 1) {
            result.candidates.push_back(i);
        }
    }
    return result;
}

}  // namespace lis_detail

template <class T>
std::vector<int> lis_candidates(const std::vector<T>& a, bool strict = true) {
    return lis_detail::classify(a, strict).candidates;
}

template <class T>
LisInfo lis_info(const std::vector<T>& a, bool strict = true) {
    LisInfo result = lis_detail::classify(a, strict);
    // Every LIS uses exactly one candidate at each length.
    std::vector<int> count(result.length + 1);
    for (int i : result.candidates) ++count[result.ending[i]];
    for (int i : result.candidates) {
        if (count[result.ending[i]] == 1) result.required.push_back(i);
    }
    return result;
}

template <class Weight>
struct WeightedLisResult {
    Weight weight{};
    std::vector<int> indices;
};

// Fenwick prefix maxima store ending indices. Index -1 is the empty subsequence.
template <class T, class Weight>
WeightedLisResult<Weight> weighted_lis(const std::vector<T>& a,
                                       const std::vector<Weight>& weights,
                                       bool strict = true) {
    assert(a.size() == weights.size());
    const int n = int(a.size());
    std::vector<T> keys = a;
    std::sort(keys.begin(), keys.end());
    std::vector<int> best(n + 1, -1), parent(n);
    std::vector<Weight> dp(n);
    auto better = [&](int i, int j) {
        if (j == -1) return i;
        if (i == -1) return Weight{} < dp[j] ? j : i;
        return dp[i] < dp[j] ? j : i;
    };
    int last = -1;
    for (int i = 0; i < n; ++i) {
        const int rank = int(std::lower_bound(keys.begin(), keys.end(), a[i]) - keys.begin()) + 1;
        int prev = -1;
        for (int j = rank - int(strict); j; j -= j & -j) prev = better(prev, best[j]);
        parent[i] = prev;
        dp[i] = prev < 0 ? weights[i] : dp[prev] + weights[i];
        for (int j = rank; j <= n; j += j & -j) best[j] = better(best[j], i);
        last = better(last, i);
    }
    WeightedLisResult<Weight> result;
    if (last != -1) result.weight = dp[last];
    for (int i = last; i != -1; i = parent[i]) result.indices.push_back(i);
    std::reverse(result.indices.begin(), result.indices.end());
    return result;
}

}  // namespace algo
}  // namespace m1une

#endif  // M1UNE_ALGO_SEQUENCE_LIS_HPP
