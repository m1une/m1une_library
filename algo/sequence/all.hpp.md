---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: algo/sequence/distinct_subarray.hpp
    title: Maximal Distinct Subarrays
  - icon: ':heavy_check_mark:'
    path: algo/sequence/interval_distinct_counts.hpp
    title: Distinct Colors Covering Each Position
  - icon: ':heavy_check_mark:'
    path: algo/sequence/inversion_count.hpp
    title: Inversion Count
  - icon: ':heavy_check_mark:'
    path: algo/sequence/lis.hpp
    title: Longest Increasing Subsequence (LIS)
  - icon: ':heavy_check_mark:'
    path: algo/sequence/merge_intervals.hpp
    title: Merge Intervals
  - icon: ':heavy_check_mark:'
    path: algo/sequence/mex.hpp
    title: Mex
  - icon: ':heavy_check_mark:'
    path: algo/sequence/monotone_stack.hpp
    title: Previous and Next Smaller or Greater Elements
  - icon: ':heavy_check_mark:'
    path: algo/sequence/non_adjacent_selection.hpp
    title: Non-Adjacent Selection Sums
  - icon: ':heavy_check_mark:'
    path: algo/sequence/number_of_subsequences.hpp
    title: Number of Subsequences
  - icon: ':heavy_check_mark:'
    path: algo/sequence/occurrence_index.hpp
    title: Occurrence Index
  - icon: ':heavy_check_mark:'
    path: algo/sequence/run_length_encoding.hpp
    title: Run Length Encoding
  - icon: ':heavy_check_mark:'
    path: algo/sequence/subarray_sum_count.hpp
    title: Count Subarray Sums
  - icon: ':heavy_check_mark:'
    path: algo/sequence/subset_sum.hpp
    title: Meet-in-the-Middle Subset Sum
  - icon: ':heavy_check_mark:'
    path: algo/sequence/two_best_by_color.hpp
    title: Two best candidates of distinct colors
  - icon: ':heavy_check_mark:'
    path: utilities/compressor.hpp
    title: Compressor
  _extendedRequiredBy:
  - icon: ':warning:'
    path: algo/all.hpp
    title: Algorithms All
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 1 \"algo/sequence/all.hpp\"\n\n\n\n#line 1 \"algo/sequence/distinct_subarray.hpp\"\
    \n\n\n\n#include <algorithm>\n#include <array>\n#include <cassert>\n#include <limits>\n\
    #include <numeric>\n#include <type_traits>\n#include <vector>\n\nnamespace m1une::algo\
    \ {\n\nnamespace detail {\n\n// Fold each repeated key's boundary into the running\
    \ limit in scan order.\ntemplate <bool Start, class Position>\nstd::vector<int>\
    \ scan_distinct_limits(int n, Position position) {\n    std::vector<int> limit(n\
    \ + 1, Start ? 0 : n);\n    if constexpr (Start) {\n        for (int i = 0; i\
    \ < n; ++i) {\n            int& last = position(i);\n            limit[i + 1]\
    \ = std::max(limit[i], last);\n            last = i + 1;\n        }\n    } else\
    \ {\n        for (int i = n; i-- > 0;) {\n            int& next = position(i);\n\
    \            limit[i] = std::min(limit[i + 1], next);\n            next = i;\n\
    \        }\n    }\n    return limit;\n}\n\ntemplate <bool Start, class Sequence>\n\
    std::vector<int> dense_distinct_limits(const Sequence& a, int alphabet_size) {\n\
    \    assert(a.size() < std::numeric_limits<int>::max() && alphabet_size >= 0);\n\
    \    const int n = int(a.size());\n    std::vector<int> pos(alphabet_size, Start\
    \ ? 0 : n);\n    return scan_distinct_limits<Start>(n, [&](int i) -> int& {\n\
    \        assert(a[i] >= 0 && static_cast<std::size_t>(a[i]) < pos.size());\n \
    \       return pos[a[i]];\n    });\n}\n\n// Link each position to the next equal\
    \ key in one stable tie order.\ntemplate <class Sequence, bool Start>\nstd::vector<int>\
    \ distinct_limits(const Sequence& a) {\n    assert(a.size() < std::numeric_limits<int>::max());\n\
    \    int n = int(a.size());\n    using Key = std::remove_cvref_t<decltype(a[0])>;\n\
    \    if constexpr (std::is_integral_v<Key> && sizeof(Key) == 1) {\n        std::array<int,\
    \ 256> pos;\n        pos.fill(Start ? 0 : n);\n        return scan_distinct_limits<Start>(n,\
    \ [&](int i) -> int& {\n            return pos[static_cast<unsigned char>(a[i])];\n\
    \        });\n    }\n    std::vector<int> order(n), limit(n + 1, Start ? 0 : n);\n\
    \    std::iota(order.begin(), order.end(), 0);\n    std::sort(order.begin(), order.end(),\
    \ [&](int i, int j) {\n        if (a[i] < a[j]) return true;\n        if (a[j]\
    \ < a[i]) return false;\n        return i < j;\n    });\n    for (int k = 1; k\
    \ < n; ++k) {\n        int i = order[k - 1], j = order[k];\n        if (a[i] <\
    \ a[j]) continue;\n        if constexpr (Start) limit[j + 1] = i + 1;\n      \
    \  else limit[i] = j;\n    }\n    if constexpr (Start) {\n        for (int r =\
    \ 1; r <= n; ++r) limit[r] = std::max(limit[r], limit[r - 1]);\n    } else {\n\
    \        for (int l = n; l-- > 0;) limit[l] = std::min(limit[l], limit[l + 1]);\n\
    \    }\n    return limit;\n}\n\n}  // namespace detail\n\ntemplate <class Sequence>\n\
    std::vector<int> distinct_subarray_ends(const Sequence& a) {\n    return detail::distinct_limits<Sequence,\
    \ false>(a);\n}\n\ntemplate <class Sequence>\nstd::vector<int> distinct_subarray_starts(const\
    \ Sequence& a) {\n    return detail::distinct_limits<Sequence, true>(a);\n}\n\n\
    template <class Sequence>\nstd::vector<int> distinct_subarray_ends(const Sequence&\
    \ a, int alphabet_size) {\n    return detail::dense_distinct_limits<false>(a,\
    \ alphabet_size);\n}\n\ntemplate <class Sequence>\nstd::vector<int> distinct_subarray_starts(const\
    \ Sequence& a, int alphabet_size) {\n    return detail::dense_distinct_limits<true>(a,\
    \ alphabet_size);\n}\n\n}  // namespace m1une::algo\n\n\n#line 1 \"algo/sequence/interval_distinct_counts.hpp\"\
    \n\n\n\n#line 9 \"algo/sequence/interval_distinct_counts.hpp\"\n\nnamespace m1une::algo\
    \ {\n\ntemplate <class Color = int>\nstruct ColoredInterval {\n    int l, r;\n\
    \    Color color;\n};\n\n// Count distinct colors covering each position with\
    \ half-open intervals.\ntemplate <class Color = int>\nstd::vector<int> interval_distinct_counts(int\
    \ n, std::vector<ColoredInterval<Color>> intervals) {\n    assert(0 <= n && n\
    \ < std::numeric_limits<int>::max());\n    assert(intervals.size() <= std::numeric_limits<int>::max());\n\
    \    std::sort(intervals.begin(), intervals.end(), [](const auto& a, const auto&\
    \ b) {\n        if (a.color < b.color) return true;\n        if (b.color < a.color)\
    \ return false;\n        return a.l < b.l;\n    });\n\n    std::vector<int> delta(n\
    \ + 1);\n    int end = 0;\n    for (int i = 0; i < int(intervals.size()); ++i)\
    \ {\n        const auto& [l, r, color] = intervals[i];\n        assert(0 <= l\
    \ && l <= r && r <= n);\n        if (i == 0 || intervals[i - 1].color < color)\
    \ end = 0;\n        // Earlier intervals of this color already cover [l, min(end,\
    \ r)).\n        const int start = std::max(l, end);\n        if (start < r) {\n\
    \            ++delta[start];\n            --delta[r];\n            end = r;\n\
    \        }\n    }\n    delta.pop_back();\n    std::partial_sum(delta.begin(),\
    \ delta.end(), delta.begin());\n    return delta;\n}\n\n}  // namespace m1une::algo\n\
    \n\n#line 1 \"algo/sequence/inversion_count.hpp\"\n\n\n\n#line 5 \"algo/sequence/inversion_count.hpp\"\
    \n#include <iterator>\n#include <utility>\n#line 8 \"algo/sequence/inversion_count.hpp\"\
    \n\nnamespace m1une {\nnamespace algo {\n\n// Returns the number of pairs (i,\
    \ j) with i < j and a[i] > a[j].\n// The vector is taken by value because merge\
    \ sort rearranges it.\ntemplate <typename T>\nlong long inversion_count(std::vector<T>\
    \ a) {\n    if (std::is_sorted(a.begin(), a.end())) return 0;\n    const int n\
    \ = int(a.size());\n    std::vector<T> temp;\n    temp.reserve(n / 2);\n\n   \
    \ auto merge_sort = [&](auto& self, int l, int r) -> long long {\n        if (r\
    \ - l <= 16) {\n            long long inv = 0;\n            for (int i = l + 1;\
    \ i < r; ++i) {\n                if (!(a[i] < a[i - 1])) continue;\n         \
    \       T value = std::move(a[i]);\n                int j = i;\n             \
    \   do {\n                    a[j] = std::move(a[j - 1]);\n                  \
    \  --j;\n                } while (j > l && value < a[j - 1]);\n              \
    \  a[j] = std::move(value);\n                inv += i - j;\n            }\n  \
    \          return inv;\n        }\n\n        const int m = l + (r - l) / 2;\n\
    \        long long inv = self(self, l, m) + self(self, m, r);\n        if (!(a[m]\
    \ < a[m - 1])) return inv;\n\n        // While the left half has unread elements,\
    \ k < j. When it runs\n        // out, k == j and the remaining right suffix is\
    \ already in place.\n        temp.assign(std::make_move_iterator(a.begin() + l),\n\
    \                    std::make_move_iterator(a.begin() + m));\n        int i =\
    \ 0, j = m, k = l;\n        while (i < m - l && j < r) {\n            if (a[j]\
    \ < temp[i]) {\n                a[k++] = std::move(a[j++]);\n                inv\
    \ += m - l - i;\n            } else {\n                a[k++] = std::move(temp[i++]);\n\
    \            }\n        }\n        std::move(temp.begin() + i, temp.end(), a.begin()\
    \ + k);\n        return inv;\n    };\n\n    return merge_sort(merge_sort, 0, n);\n\
    }\n\n}  // namespace algo\n}  // namespace m1une\n\n\n#line 1 \"algo/sequence/lis.hpp\"\
    \n\n\n\n#line 7 \"algo/sequence/lis.hpp\"\n\nnamespace m1une {\nnamespace algo\
    \ {\n\nnamespace lis_detail {\n\n// Traverse in either direction. Reversing both\
    \ the order of indices and\n// the comparison yields lengths starting at each\
    \ position without negation.\ntemplate <bool Reverse, bool Restore, class T>\n\
    std::vector<int> scan(const std::vector<T>& a, bool strict) {\n    const int n\
    \ = int(a.size());\n    std::vector<int> tails, data(n);\n    // In restoration\
    \ mode tails becomes the output. Keep its capacity\n    // proportional to the\
    \ LIS length even for a long decreasing input.\n    if constexpr (!Restore) tails.reserve(n);\n\
    \    auto less = [&](int i, int j) {\n        if constexpr (Reverse) return a[j]\
    \ < a[i];\n        else return a[i] < a[j];\n    };\n    for (int step = 0; step\
    \ < n; ++step) {\n        const int i = Reverse ? n - 1 - step : step;\n     \
    \   auto it = strict ? std::lower_bound(tails.begin(), tails.end(), i, less)\n\
    \                         : std::upper_bound(tails.begin(), tails.end(), i, less);\n\
    \        const int k = int(it - tails.begin());\n        if constexpr (Restore)\
    \ data[i] = k ? tails[k - 1] : -1;\n        else data[i] = k + 1;\n        if\
    \ (it == tails.end()) tails.push_back(i);\n        else *it = i;\n    }\n    if\
    \ constexpr (!Restore) return data;\n    if (tails.empty()) return {};\n    int\
    \ i = tails.back();\n    for (int k = int(tails.size()) - 1; k >= 0; --k) {\n\
    \        tails[k] = i;\n        i = data[i];\n    }\n    return tails;\n}\n\n\
    }  // namespace lis_detail\n\n// Returns zero-based indices. Set strict=false\
    \ to allow equal neighbors.\ntemplate <class T>\nstd::vector<int> lis(const std::vector<T>&\
    \ a, bool strict = true) {\n    return lis_detail::scan<false, true>(a, strict);\n\
    }\n\ntemplate <class T>\nstd::vector<int> lis_dp(const std::vector<T>& a, bool\
    \ strict = true) {\n    return lis_detail::scan<false, false>(a, strict);\n}\n\
    \nstruct LisInfo {\n    int length = 0;\n    std::vector<int> ending, starting;\n\
    \    std::vector<int> candidates, required;\n};\n\nnamespace lis_detail {\n\n\
    template <class T>\nLisInfo classify(const std::vector<T>& a, bool strict) {\n\
    \    LisInfo result;\n    result.ending = lis_dp(a, strict);\n    result.starting\
    \ = scan<true, false>(a, strict);\n    for (int x : result.ending) result.length\
    \ = std::max(result.length, x);\n    for (int i = 0; i < int(a.size()); ++i) {\n\
    \        if (result.ending[i] + result.starting[i] == result.length + 1) {\n \
    \           result.candidates.push_back(i);\n        }\n    }\n    return result;\n\
    }\n\n}  // namespace lis_detail\n\ntemplate <class T>\nstd::vector<int> lis_candidates(const\
    \ std::vector<T>& a, bool strict = true) {\n    return lis_detail::classify(a,\
    \ strict).candidates;\n}\n\ntemplate <class T>\nLisInfo lis_info(const std::vector<T>&\
    \ a, bool strict = true) {\n    LisInfo result = lis_detail::classify(a, strict);\n\
    \    // Every LIS uses exactly one candidate at each length.\n    std::vector<int>\
    \ count(result.length + 1);\n    for (int i : result.candidates) ++count[result.ending[i]];\n\
    \    for (int i : result.candidates) {\n        if (count[result.ending[i]] ==\
    \ 1) result.required.push_back(i);\n    }\n    return result;\n}\n\ntemplate <class\
    \ Weight>\nstruct WeightedLisResult {\n    Weight weight{};\n    std::vector<int>\
    \ indices;\n};\n\n// Fenwick prefix maxima store ending indices. Index -1 is the\
    \ empty subsequence.\ntemplate <class T, class Weight>\nWeightedLisResult<Weight>\
    \ weighted_lis(const std::vector<T>& a,\n                                    \
    \   const std::vector<Weight>& weights,\n                                    \
    \   bool strict = true) {\n    assert(a.size() == weights.size());\n    const\
    \ int n = int(a.size());\n    std::vector<T> keys = a;\n    std::sort(keys.begin(),\
    \ keys.end());\n    std::vector<int> best(n + 1, -1), parent(n);\n    std::vector<Weight>\
    \ dp(n);\n    auto better = [&](int i, int j) {\n        if (j == -1) return i;\n\
    \        if (i == -1) return Weight{} < dp[j] ? j : i;\n        return dp[i] <\
    \ dp[j] ? j : i;\n    };\n    int last = -1;\n    for (int i = 0; i < n; ++i)\
    \ {\n        const int rank = int(std::lower_bound(keys.begin(), keys.end(), a[i])\
    \ - keys.begin()) + 1;\n        int prev = -1;\n        for (int j = rank - int(strict);\
    \ j; j -= j & -j) prev = better(prev, best[j]);\n        parent[i] = prev;\n \
    \       dp[i] = prev < 0 ? weights[i] : dp[prev] + weights[i];\n        for (int\
    \ j = rank; j <= n; j += j & -j) best[j] = better(best[j], i);\n        last =\
    \ better(last, i);\n    }\n    WeightedLisResult<Weight> result;\n    if (last\
    \ != -1) result.weight = dp[last];\n    for (int i = last; i != -1; i = parent[i])\
    \ result.indices.push_back(i);\n    std::reverse(result.indices.begin(), result.indices.end());\n\
    \    return result;\n}\n\n}  // namespace algo\n}  // namespace m1une\n\n\n#line\
    \ 1 \"algo/sequence/merge_intervals.hpp\"\n\n\n\n#line 6 \"algo/sequence/merge_intervals.hpp\"\
    \n#include <cstddef>\n#line 9 \"algo/sequence/merge_intervals.hpp\"\n\nnamespace\
    \ m1une {\nnamespace algo {\n\n// Returns the union of half-open intervals as\
    \ sorted, disjoint intervals.\ntemplate <typename T>\nstd::vector<std::pair<T,\
    \ T>> merge_intervals(\n    std::vector<std::pair<T, T>> intervals\n) {\n    for\
    \ (const auto& [left, right] : intervals) {\n        if (right < left) assert(false);\n\
    \    }\n\n    std::sort(\n        intervals.begin(),\n        intervals.end(),\n\
    \        [](const auto& lhs, const auto& rhs) {\n            if (lhs.first < rhs.first)\
    \ return true;\n            if (rhs.first < lhs.first) return false;\n       \
    \     return lhs.second < rhs.second;\n        }\n    );\n\n    std::size_t result_size\
    \ = 0;\n    for (std::size_t index = 0; index < intervals.size(); ++index) {\n\
    \        auto& [left, right] = intervals[index];\n        if (!(left < right))\
    \ continue;\n        if (result_size == 0 || intervals[result_size - 1].second\
    \ < left) {\n            if (result_size != index) {\n                intervals[result_size]\
    \ = std::move(intervals[index]);\n            }\n            ++result_size;\n\
    \        } else if (intervals[result_size - 1].second < right) {\n           \
    \ intervals[result_size - 1].second = std::move(right);\n        }\n    }\n  \
    \  intervals.erase(intervals.begin() + result_size, intervals.end());\n    return\
    \ intervals;\n}\n\n}  // namespace algo\n}  // namespace m1une\n\n\n#line 1 \"\
    algo/sequence/mex.hpp\"\n\n\n\n#line 5 \"algo/sequence/mex.hpp\"\n#include <cstdint>\n\
    #line 9 \"algo/sequence/mex.hpp\"\n\nnamespace m1une {\nnamespace algo {\n\n//\
    \ Returns the smallest nonnegative integer absent from values.\ntemplate <class\
    \ T>\nint mex(const std::vector<T>& values) {\n    static_assert(\n        std::is_integral_v<T>\
    \ && sizeof(T) <= sizeof(std::uintmax_t),\n        \"mex requires standard integral\
    \ values\"\n    );\n    assert(values.size() <= static_cast<std::size_t>(std::numeric_limits<int>::max()));\n\
    \    const int n = int(values.size());\n    std::vector<unsigned char> present(n,\
    \ 0);\n    for (T value : values) {\n        if constexpr (std::is_signed_v<T>)\
    \ {\n            if (value < 0) continue;\n        }\n        if (static_cast<std::uintmax_t>(value)\
    \ < static_cast<std::uintmax_t>(n)) {\n            present[int(value)] = 1;\n\
    \        }\n    }\n    int answer = 0;\n    while (answer < n && present[answer])\
    \ ++answer;\n    return answer;\n}\n\n}  // namespace algo\n}  // namespace m1une\n\
    \n\n#line 1 \"algo/sequence/monotone_stack.hpp\"\n\n\n\n#line 7 \"algo/sequence/monotone_stack.hpp\"\
    \n\nnamespace m1une::algo {\n\nnamespace detail {\n\n// The answer at j links\
    \ to the next candidate on the implicit stack.\n// Each skipped candidate is popped\
    \ permanently.\ntemplate <bool Left, class Sequence, class Accept>\nstd::vector<int>\
    \ nearest_indices(const Sequence& a, Accept accept) {\n    assert(a.size() <=\
    \ std::numeric_limits<int>::max());\n    const int n = int(a.size());\n    std::vector<int>\
    \ result(n);\n    constexpr int step = Left ? 1 : -1;\n    const int missing =\
    \ Left ? -1 : n;\n    for (int i = Left ? 0 : n - 1; i != (Left ? n : -1); i +=\
    \ step) {\n        int j = i - step;\n        while (j != missing && !accept(a[j],\
    \ a[i])) j = result[j];\n        result[i] = j;\n    }\n    return result;\n}\n\
    \n}  // namespace detail\n\ntemplate <class Sequence>\nstd::vector<int> previous_smaller(const\
    \ Sequence& a) {\n    return detail::nearest_indices<true>(a, [](const auto& x,\
    \ const auto& y) { return x < y; });\n}\n\ntemplate <class Sequence>\nstd::vector<int>\
    \ previous_smaller_or_equal(const Sequence& a) {\n    return detail::nearest_indices<true>(a,\
    \ [](const auto& x, const auto& y) { return !(y < x); });\n}\n\ntemplate <class\
    \ Sequence>\nstd::vector<int> previous_greater(const Sequence& a) {\n    return\
    \ detail::nearest_indices<true>(a, [](const auto& x, const auto& y) { return y\
    \ < x; });\n}\n\ntemplate <class Sequence>\nstd::vector<int> previous_greater_or_equal(const\
    \ Sequence& a) {\n    return detail::nearest_indices<true>(a, [](const auto& x,\
    \ const auto& y) { return !(x < y); });\n}\n\ntemplate <class Sequence>\nstd::vector<int>\
    \ next_smaller(const Sequence& a) {\n    return detail::nearest_indices<false>(a,\
    \ [](const auto& x, const auto& y) { return x < y; });\n}\n\ntemplate <class Sequence>\n\
    std::vector<int> next_smaller_or_equal(const Sequence& a) {\n    return detail::nearest_indices<false>(a,\
    \ [](const auto& x, const auto& y) { return !(y < x); });\n}\n\ntemplate <class\
    \ Sequence>\nstd::vector<int> next_greater(const Sequence& a) {\n    return detail::nearest_indices<false>(a,\
    \ [](const auto& x, const auto& y) { return y < x; });\n}\n\ntemplate <class Sequence>\n\
    std::vector<int> next_greater_or_equal(const Sequence& a) {\n    return detail::nearest_indices<false>(a,\
    \ [](const auto& x, const auto& y) { return !(x < y); });\n}\n\n}  // namespace\
    \ m1une::algo\n\n\n#line 1 \"algo/sequence/non_adjacent_selection.hpp\"\n\n\n\n\
    #include <functional>\n#include <queue>\n#line 7 \"algo/sequence/non_adjacent_selection.hpp\"\
    \n\nnamespace m1une {\nnamespace algo {\n\nnamespace detail {\n\ntemplate <typename\
    \ T>\nstruct NonAdjacentSelectionEntry {\n    T value;\n    int index;\n};\n\n\
    template <typename T, typename Better>\nstruct NonAdjacentSelectionCompare {\n\
    \    Better better;\n\n    bool operator()(\n        const NonAdjacentSelectionEntry<T>&\
    \ lhs,\n        const NonAdjacentSelectionEntry<T>& rhs\n    ) const {\n     \
    \   if (better(lhs.value, rhs.value)) return false;\n        if (better(rhs.value,\
    \ lhs.value)) return true;\n        return lhs.index > rhs.index;\n    }\n};\n\
    \ntemplate <typename T, typename Better>\nstd::vector<T> non_adjacent_selection_sums(const\
    \ std::vector<T>& values, Better better) {\n    const int n = int(values.size());\n\
    \    std::vector<T> weight = values;\n    std::vector<int> left(n), right(n);\n\
    \    std::vector<char> alive(n, true);\n    for (int i = 0; i < n; ++i) {\n  \
    \      left[i] = i - 1;\n        right[i] = (i + 1 == n ? -1 : i + 1);\n    }\n\
    \n    using Entry = NonAdjacentSelectionEntry<T>;\n    using Compare = NonAdjacentSelectionCompare<T,\
    \ Better>;\n    std::priority_queue<Entry, std::vector<Entry>, Compare> heap(Compare{better});\n\
    \    for (int i = 0; i < n; ++i) heap.push(Entry{weight[i], i});\n\n    std::vector<T>\
    \ result;\n    result.reserve((n + 1) / 2);\n    T sum{};\n    while (int(result.size())\
    \ < (n + 1) / 2) {\n        while (!alive[heap.top().index]) heap.pop();\n   \
    \     const int current = heap.top().index;\n        heap.pop();\n\n        sum\
    \ += weight[current];\n        result.push_back(sum);\n\n        const int l =\
    \ left[current];\n        const int r = right[current];\n        if (l != -1 &&\
    \ r != -1) {\n            weight[current] = weight[l] + weight[r] - weight[current];\n\
    \n            const int ll = left[l];\n            const int rr = right[r];\n\
    \            alive[l] = false;\n            alive[r] = false;\n            left[current]\
    \ = ll;\n            right[current] = rr;\n            if (ll != -1) right[ll]\
    \ = current;\n            if (rr != -1) left[rr] = current;\n            heap.push(Entry{weight[current],\
    \ current});\n        } else {\n            const int ll = (l == -1 ? -1 : left[l]);\n\
    \            const int rr = (r == -1 ? -1 : right[r]);\n            alive[current]\
    \ = false;\n            if (l != -1) alive[l] = false;\n            if (r != -1)\
    \ alive[r] = false;\n            if (ll != -1) right[ll] = rr;\n            if\
    \ (rr != -1) left[rr] = ll;\n        }\n    }\n    return result;\n}\n\n}  //\
    \ namespace detail\n\n// Entry k - 1 is the maximum sum obtained by selecting\
    \ exactly k values, with\n// no two selected indices adjacent.\ntemplate <typename\
    \ T>\nstd::vector<T> maximum_non_adjacent_selection_sums(const std::vector<T>&\
    \ values) {\n    return detail::non_adjacent_selection_sums(values, std::greater<T>{});\n\
    }\n\n// Entry k - 1 is the minimum sum obtained by selecting exactly k values,\
    \ with\n// no two selected indices adjacent.\ntemplate <typename T>\nstd::vector<T>\
    \ minimum_non_adjacent_selection_sums(const std::vector<T>& values) {\n    return\
    \ detail::non_adjacent_selection_sums(values, std::less<T>{});\n}\n\n}  // namespace\
    \ algo\n}  // namespace m1une\n\n\n#line 1 \"algo/sequence/number_of_subsequences.hpp\"\
    \n\n\n\n#line 1 \"utilities/compressor.hpp\"\n\n\n\n#line 7 \"utilities/compressor.hpp\"\
    \n#include <initializer_list>\n#include <optional>\n#include <stdexcept>\n#line\
    \ 12 \"utilities/compressor.hpp\"\n\nnamespace m1une {\nnamespace utilities {\n\
    \ntemplate <typename T, class Compare = std::less<T>>\nstruct Compressor {\n \
    \  private:\n    std::vector<T> _values;\n    [[no_unique_address]] Compare _compare;\n\
    \    bool _built = true;\n\n   public:\n    Compressor() = default;\n\n    explicit\
    \ Compressor(Compare compare) : _compare(std::move(compare)) {}\n\n    explicit\
    \ Compressor(std::vector<T> values, Compare compare = Compare{})\n        : _values(std::move(values)),\
    \ _compare(std::move(compare)) {\n        build();\n    }\n\n    Compressor(std::initializer_list<T>\
    \ values, Compare compare = Compare{})\n        : _values(values), _compare(std::move(compare))\
    \ {\n        build();\n    }\n\n    template <typename Iterator>\n    Compressor(Iterator\
    \ first, Iterator last, Compare compare = Compare{})\n        : _values(first,\
    \ last), _compare(std::move(compare)) {\n        build();\n    }\n\n    void reserve(int\
    \ n) {\n        assert(n >= 0);\n        _values.reserve(n);\n    }\n\n    void\
    \ add(const T& value) {\n        _values.push_back(value);\n        _built = false;\n\
    \    }\n\n    void build() {\n        std::sort(_values.begin(), _values.end(),\
    \ _compare);\n        auto equivalent = [this](const T& a, const T& b) {\n   \
    \         return !_compare(a, b) && !_compare(b, a);\n        };\n        _values.erase(std::unique(_values.begin(),\
    \ _values.end(), equivalent), _values.end());\n        _built = true;\n    }\n\
    \n    std::optional<int> get_if(const T& value) const {\n        const int i =\
    \ lower_bound(value);\n        if (i == size() || _compare(value, _values[i]))\
    \ return std::nullopt;\n        return i;\n    }\n\n    int get(const T& value)\
    \ const {\n        auto index = get_if(value);\n        if (!index) throw std::out_of_range(\"\
    value is not contained in Compressor\");\n        return *index;\n    }\n\n  \
    \  std::vector<int> compress(const std::vector<T>& values) const {\n        assert(_built);\n\
    \        std::vector<int> result;\n        result.reserve(values.size());\n  \
    \      for (const T& value : values) result.push_back(get(value));\n        return\
    \ result;\n    }\n\n    int lower_bound(const T& value) const {\n        assert(_built);\n\
    \        auto it = std::lower_bound(_values.begin(), _values.end(), value, _compare);\n\
    \        return static_cast<int>(it - _values.begin());\n    }\n\n    int upper_bound(const\
    \ T& value) const {\n        assert(_built);\n        auto it = std::upper_bound(_values.begin(),\
    \ _values.end(), value, _compare);\n        return static_cast<int>(it - _values.begin());\n\
    \    }\n\n    bool contains(const T& value) const {\n        return get_if(value).has_value();\n\
    \    }\n\n    typename std::vector<T>::const_reference operator[](int index) const\
    \ {\n        assert(_built);\n        return _values.at(index);\n    }\n\n   \
    \ const std::vector<T>& values() const {\n        assert(_built);\n        return\
    \ _values;\n    }\n\n    int size() const {\n        return static_cast<int>(_values.size());\n\
    \    }\n\n    bool empty() const {\n        return _values.empty();\n    }\n};\n\
    \n}  // namespace utilities\n}  // namespace m1une\n\n\n#line 5 \"algo/sequence/number_of_subsequences.hpp\"\
    \n\n#line 7 \"algo/sequence/number_of_subsequences.hpp\"\n\nnamespace m1une {\n\
    namespace algo {\n\n// Returns the number of distinct nonempty subsequences.\n\
    template <class Mint, class T>\nMint number_of_distinct_subsequences(const std::vector<T>&\
    \ values) {\n    const utilities::Compressor<T> compressed(values);\n    std::vector<Mint>\
    \ previous_total(compressed.size(), Mint(0));\n    Mint total = 1;\n    for (const\
    \ T& value : values) {\n        int rank = compressed.lower_bound(value);\n  \
    \      Mint old_total = total;\n        total = total + total - previous_total[rank];\n\
    \        previous_total[rank] = old_total;\n    }\n    return total - Mint(1);\n\
    }\n\ntemplate <class Mint, class T>\nMint number_of_subsequences(const std::vector<T>&\
    \ values) {\n    return number_of_distinct_subsequences<Mint>(values);\n}\n\n\
    }  // namespace algo\n}  // namespace m1une\n\n\n#line 1 \"algo/sequence/occurrence_index.hpp\"\
    \n\n\n\n#line 8 \"algo/sequence/occurrence_index.hpp\"\n#include <span>\n#line\
    \ 10 \"algo/sequence/occurrence_index.hpp\"\n\nnamespace m1une::algo {\n\n// Positions\
    \ are stored contiguously in (value, index) order.\ntemplate <class T>\nclass\
    \ OccurrenceIndex {\n    std::vector<T> _keys;\n    std::vector<int> _offset;\n\
    \    std::vector<int> _positions;\n\n   public:\n    template <class Sequence>\n\
    \    explicit OccurrenceIndex(const Sequence& values) {\n        assert(values.size()\
    \ <= std::numeric_limits<int>::max());\n        _positions.resize(values.size());\n\
    \        std::iota(_positions.begin(), _positions.end(), 0);\n        std::sort(_positions.begin(),\
    \ _positions.end(), [&](int i, int j) {\n            if (values[i] < values[j])\
    \ return true;\n            if (values[j] < values[i]) return false;\n       \
    \     return i < j;\n        });\n        for (int i = 0; i < size(); ++i) {\n\
    \            const auto& x = values[_positions[i]];\n            if (_keys.empty()\
    \ || _keys.back() < x) {\n                _keys.push_back(x);\n              \
    \  _offset.push_back(i);\n            }\n        }\n        _offset.push_back(size());\n\
    \    }\n\n    int size() const { return int(_positions.size()); }\n\n    std::span<const\
    \ int> positions(const T& x) const {\n        auto it = std::lower_bound(_keys.begin(),\
    \ _keys.end(), x);\n        if (it == _keys.end() || x < *it) return {};\n   \
    \     int k = int(it - _keys.begin());\n        return std::span<const int>(_positions).subspan(_offset[k],\
    \ _offset[k + 1] - _offset[k]);\n    }\n\n    std::span<const int> positions(int\
    \ l, int r, const T& x) const {\n        assert(0 <= l && l <= r && r <= size());\n\
    \        auto p = positions(x);\n        if (p.empty()) return {};\n        auto\
    \ first = l == 0 ? p.begin() : std::lower_bound(p.begin(), p.end(), l);\n    \
    \    auto last = r == size() ? p.end() : std::lower_bound(first, p.end(), r);\n\
    \        return {first, last};\n    }\n\n    int count(int l, int r, const T&\
    \ x) const {\n        return int(positions(l, r, x).size());\n    }\n\n    int\
    \ next(int l, const T& x) const {\n        auto p = positions(l, size(), x);\n\
    \        return p.empty() ? size() : p.front();\n    }\n\n    int prev(int r,\
    \ const T& x) const {\n        auto p = positions(0, r, x);\n        return p.empty()\
    \ ? -1 : p.back();\n    }\n};\n\ntemplate <class Sequence>\nOccurrenceIndex(const\
    \ Sequence&) -> OccurrenceIndex<typename Sequence::value_type>;\n\n}  // namespace\
    \ m1une::algo\n\n\n#line 1 \"algo/sequence/run_length_encoding.hpp\"\n\n\n\n#line\
    \ 9 \"algo/sequence/run_length_encoding.hpp\"\n\nnamespace m1une {\nnamespace\
    \ algo {\n\ntemplate <typename Container>\nauto run_length_encoding(const Container&\
    \ values) {\n    using T = typename Container::value_type;\n    std::vector<std::pair<T,\
    \ long long>> result;\n\n    auto it = std::begin(values);\n    auto last = std::end(values);\n\
    \    if (it == last) {\n        return result;\n    }\n\n    T current = *it;\n\
    \    long long count = 0;\n    for (; it != last; ++it) {\n        if (*it ==\
    \ current) {\n            ++count;\n        } else {\n            result.emplace_back(current,\
    \ count);\n            current = *it;\n            count = 1;\n        }\n   \
    \ }\n    result.emplace_back(current, count);\n    return result;\n}\n\n// Index\
    \ the original positions only when random access to runs is needed.\nclass RunLengthIndex\
    \ {\n    std::vector<int> _id;\n    std::vector<int> _start;\n\n   public:\n \
    \   template <class Sequence>\n    explicit RunLengthIndex(const Sequence& values)\
    \ {\n        assert(values.size() <= std::numeric_limits<int>::max());\n     \
    \   _id.resize(values.size());\n        for (int i = 0; i < size(); ++i) {\n \
    \           if (i == 0 || !(values[i] == values[i - 1])) _start.push_back(i);\n\
    \            _id[i] = int(_start.size()) - 1;\n        }\n        _start.push_back(size());\n\
    \    }\n\n    int size() const { return int(_id.size()); }\n    int run_count()\
    \ const { return int(_start.size() - 1); }\n\n    int run_id(int i) const {\n\
    \        assert(0 <= i && i < size());\n        return _id[i];\n    }\n\n    int\
    \ run_start(int i) const { return _start[run_id(i)]; }\n    int run_end(int i)\
    \ const { return _start[run_id(i) + 1]; }\n\n    std::pair<int, int> range(int\
    \ id) const {\n        assert(0 <= id && id < run_count());\n        return {_start[id],\
    \ _start[id + 1]};\n    }\n};\n\n}  // namespace algo\n}  // namespace m1une\n\
    \n\n#line 1 \"algo/sequence/subarray_sum_count.hpp\"\n\n\n\n#line 10 \"algo/sequence/subarray_sum_count.hpp\"\
    \n\nnamespace m1une::algo {\n\n// Count nonempty subarrays whose sums are in [lower,\
    \ upper).\ntemplate <class T>\nlong long count_subarray_sums(const std::vector<T>&\
    \ a, __int128_t lower, __int128_t upper) {\n    static_assert(std::is_integral_v<T>\
    \ && sizeof(T) <= 8);\n    assert(lower <= upper && a.size() < std::numeric_limits<int>::max());\n\
    \    if (lower == upper || a.empty()) return 0;\n    const int n = int(a.size());\n\
    \    using Wide = __int128_t;\n    if (std::all_of(a.begin(), a.end(), [](T x)\
    \ { return x >= 0; })) {\n        auto below = [&](Wide bound) -> long long {\n\
    \            if (bound <= 0) return 0;\n            long long count = 0;\n   \
    \         Wide sum = 0;\n            for (int l = 0, r = 0; r < n; ++r) {\n  \
    \              sum += a[r];\n                while (sum >= bound) sum -= a[l++];\n\
    \                count += r + 1 - l;\n            }\n            return count;\n\
    \        };\n        return below(upper) - below(lower);\n    }\n\n    std::vector<Wide>\
    \ prefix(n + 1), tmp(n + 1);\n    for (int i = 0; i < n; ++i) prefix[i + 1] =\
    \ prefix[i] + a[i];\n    auto solve = [&](auto& self, int l, int r) -> long long\
    \ {\n        if (r - l <= 1) return 0;\n        int m = l + (r - l) / 2;\n   \
    \     long long result = self(self, l, m) + self(self, m, r);\n        // Both\
    \ windows move right as the left prefix increases.\n        for (int i = l, lo\
    \ = m, hi = m; i < m; ++i) {\n            while (lo < r && prefix[lo] - prefix[i]\
    \ < lower) ++lo;\n            while (hi < r && prefix[hi] - prefix[i] < upper)\
    \ ++hi;\n            result += hi - lo;\n        }\n        auto p = prefix.begin();\n\
    \        std::merge(p + l, p + m, p + m, p + r, tmp.begin() + l);\n        std::copy(tmp.begin()\
    \ + l, tmp.begin() + r, p + l);\n        return result;\n    };\n    return solve(solve,\
    \ 0, n + 1);\n}\n\n}  // namespace m1une::algo\n\n\n#line 1 \"algo/sequence/two_best_by_color.hpp\"\
    \n\n\n\n#line 7 \"algo/sequence/two_best_by_color.hpp\"\n\nnamespace m1une::algo\
    \ {\n\ntemplate <class T, class Compare = std::less<T>>\nclass TwoBestByColor\
    \ {\n   public:\n    struct Entry {\n        int color;\n        T value;\n  \
    \  };\n\n   private:\n    [[no_unique_address]] Compare better;\n    std::optional<Entry>\
    \ first, other;\n\n   public:\n    TwoBestByColor() = default;\n    explicit TwoBestByColor(Compare\
    \ compare) : better(std::move(compare)) {}\n\n    bool offer(int color, const\
    \ T& value) {\n        if (!first || color == first->color) {\n            if\
    \ (first && !better(value, first->value)) return false;\n            first = Entry{color,\
    \ value};\n            return true;\n        }\n        if (other && !better(value,\
    \ other->value)) return false;\n        other = Entry{color, value};\n       \
    \ if (better(other->value, first->value)) std::swap(first, other);\n        return\
    \ true;\n    }\n\n    void merge(const TwoBestByColor& rhs) {\n        if (rhs.first)\
    \ offer(rhs.first->color, rhs.first->value);\n        if (rhs.other) offer(rhs.other->color,\
    \ rhs.other->value);\n    }\n\n    std::optional<Entry> best() const { return\
    \ first; }\n    std::optional<Entry> second() const { return other; }\n    std::optional<Entry>\
    \ excluding(int color) const {\n        return first && first->color == color\
    \ ? other : first;\n    }\n};\n\n}  // namespace m1une::algo\n\n\n#line 1 \"algo/sequence/subset_sum.hpp\"\
    \n\n\n\n#line 8 \"algo/sequence/subset_sum.hpp\"\n\nnamespace m1une {\nnamespace\
    \ algo {\n\nnamespace internal {\n\ntemplate <typename T>\nstd::vector<T> enumerate_sorted_subset_sums(\n\
    \    const std::vector<T>& values,\n    int left,\n    int right\n) {\n    std::vector<T>\
    \ sums(1, T{});\n    std::vector<T> merged;\n\n    for (int i = left; i < right;\
    \ ++i) {\n        const std::size_t size = sums.size();\n        merged.clear();\n\
    \        merged.reserve(size * 2);\n\n        std::size_t without = 0;\n     \
    \   std::size_t with = 0;\n        while (without < size && with < size) {\n \
    \           const T with_current = sums[with] + values[i];\n            if (with_current\
    \ < sums[without]) {\n                merged.push_back(with_current);\n      \
    \          ++with;\n            } else {\n                merged.push_back(sums[without]);\n\
    \                ++without;\n            }\n        }\n        while (without\
    \ < size) {\n            merged.push_back(sums[without]);\n            ++without;\n\
    \        }\n        while (with < size) {\n            merged.push_back(sums[with]\
    \ + values[i]);\n            ++with;\n        }\n        sums.swap(merged);\n\
    \    }\n\n    return sums;\n}\n\n}  // namespace internal\n\n// Returns the sorted\
    \ subset sums of values[0, n / 2) and values[n / 2, n).\ntemplate <typename T>\n\
    std::pair<std::vector<T>, std::vector<T>> enumerate_half_subset_sums(\n    const\
    \ std::vector<T>& values\n) {\n    const int n = int(values.size());\n    const\
    \ int middle = n / 2;\n    return {\n        internal::enumerate_sorted_subset_sums(values,\
    \ 0, middle),\n        internal::enumerate_sorted_subset_sums(values, middle,\
    \ n)\n    };\n}\n\n// Returns the maximum subset sum not exceeding limit.\ntemplate\
    \ <typename T>\nT maximum_subset_sum(const std::vector<T>& values, const T& limit)\
    \ {\n    assert(!(limit < T{}));\n    auto [left_sums, right_sums] = enumerate_half_subset_sums(values);\n\
    \n    T answer{};\n    std::size_t right_count = right_sums.size();\n    for (const\
    \ T& left : left_sums) {\n        while (\n            right_count > 0 &&\n  \
    \          limit < left + right_sums[right_count - 1]\n        ) {\n         \
    \   --right_count;\n        }\n        if (right_count == 0) break;\n\n      \
    \  const T candidate = left + right_sums[right_count - 1];\n        if (answer\
    \ < candidate) answer = candidate;\n    }\n    return answer;\n}\n\n}  // namespace\
    \ algo\n}  // namespace m1une\n\n\n#line 18 \"algo/sequence/all.hpp\"\n\n\n"
  code: '#ifndef M1UNE_ALGO_SEQUENCE_ALL_HPP

    #define M1UNE_ALGO_SEQUENCE_ALL_HPP 1


    #include "distinct_subarray.hpp"

    #include "interval_distinct_counts.hpp"

    #include "inversion_count.hpp"

    #include "lis.hpp"

    #include "merge_intervals.hpp"

    #include "mex.hpp"

    #include "monotone_stack.hpp"

    #include "non_adjacent_selection.hpp"

    #include "number_of_subsequences.hpp"

    #include "occurrence_index.hpp"

    #include "run_length_encoding.hpp"

    #include "subarray_sum_count.hpp"

    #include "two_best_by_color.hpp"

    #include "subset_sum.hpp"


    #endif  // M1UNE_ALGO_SEQUENCE_ALL_HPP

    '
  dependsOn:
  - algo/sequence/distinct_subarray.hpp
  - algo/sequence/interval_distinct_counts.hpp
  - algo/sequence/inversion_count.hpp
  - algo/sequence/lis.hpp
  - algo/sequence/merge_intervals.hpp
  - algo/sequence/mex.hpp
  - algo/sequence/monotone_stack.hpp
  - algo/sequence/non_adjacent_selection.hpp
  - algo/sequence/number_of_subsequences.hpp
  - utilities/compressor.hpp
  - algo/sequence/occurrence_index.hpp
  - algo/sequence/run_length_encoding.hpp
  - algo/sequence/subarray_sum_count.hpp
  - algo/sequence/two_best_by_color.hpp
  - algo/sequence/subset_sum.hpp
  isVerificationFile: false
  path: algo/sequence/all.hpp
  requiredBy:
  - algo/all.hpp
  timestamp: '2026-12-24 23:54:53+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: algo/sequence/all.hpp
layout: document
title: Sequence Algorithms All
---

## Overview

`algo/sequence/all.hpp` includes algorithms and static indexes over sequences.
The public namespace is `m1une::algo`.

## Included Headers

| Header | Contents |
| --- | --- |
| [`algo/sequence/lis.hpp`](https://m1une.github.io/m1une_library/algo/sequence/lis.hpp) | LIS indices, ending and starting lengths, mandatory positions and weighted LIS. |
| [`algo/sequence/distinct_subarray.hpp`](https://m1une.github.io/m1une_library/algo/sequence/distinct_subarray.hpp) | Maximal duplicate-free windows starting or ending at every boundary. |
| [`algo/sequence/interval_distinct_counts.hpp`](https://m1une.github.io/m1une_library/algo/sequence/interval_distinct_counts.hpp) | Count distinct colors covering each position in a batch of intervals. |
| [`algo/sequence/inversion_count.hpp`](https://m1une.github.io/m1une_library/algo/sequence/inversion_count.hpp) | Inversion count by merge sort. |
| [`algo/sequence/merge_intervals.hpp`](https://m1une.github.io/m1une_library/algo/sequence/merge_intervals.hpp) | Union of half-open intervals. |
| [`algo/sequence/mex.hpp`](https://m1une.github.io/m1une_library/algo/sequence/mex.hpp) | Smallest nonnegative integer missing from a sequence. |
| [`algo/sequence/monotone_stack.hpp`](https://m1une.github.io/m1une_library/algo/sequence/monotone_stack.hpp) | Nearest smaller and greater indices on either side, with strict or inclusive comparisons. |
| [`algo/sequence/non_adjacent_selection.hpp`](https://m1une.github.io/m1une_library/algo/sequence/non_adjacent_selection.hpp) | Maximum and minimum exact-count sums with no adjacent selections. |
| [`algo/sequence/number_of_subsequences.hpp`](https://m1une.github.io/m1une_library/algo/sequence/number_of_subsequences.hpp) | Number of distinct nonempty subsequences. |
| [`algo/sequence/occurrence_index.hpp`](https://m1une.github.io/m1une_library/algo/sequence/occurrence_index.hpp) | List or count positions of a value in a range and find its next or previous occurrence. |
| [`algo/sequence/run_length_encoding.hpp`](https://m1une.github.io/m1une_library/algo/sequence/run_length_encoding.hpp) | Compress equal neighbors or jump to the end of the run containing a position. |
| [`algo/sequence/subarray_sum_count.hpp`](https://m1une.github.io/m1une_library/algo/sequence/subarray_sum_count.hpp) | Count nonempty subarrays with a sum in a half-open interval, including signed inputs. |
| [`algo/sequence/two_best_by_color.hpp`](https://m1une.github.io/m1une_library/algo/sequence/two_best_by_color.hpp) | Best candidate after excluding one color, with constant-time merging. |
| [`algo/sequence/subset_sum.hpp`](https://m1une.github.io/m1une_library/algo/sequence/subset_sum.hpp) | Meet-in-the-middle subset-sum helpers. |
