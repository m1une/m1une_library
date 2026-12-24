---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: algo/dp/all.hpp
    title: DP Algorithms All
  - icon: ':heavy_check_mark:'
    path: algo/dp/knapsack.hpp
    title: Knapsack Helpers
  - icon: ':heavy_check_mark:'
    path: algo/dp/knuth_optimization.hpp
    title: Knuth Optimization
  - icon: ':heavy_check_mark:'
    path: algo/dp/subset_sum.hpp
    title: Integer Subset Sum
  - icon: ':warning:'
    path: algo/enumeration/all.hpp
    title: Enumeration Algorithms All
  - icon: ':heavy_check_mark:'
    path: algo/enumeration/combination.hpp
    title: Combination Masks
  - icon: ':heavy_check_mark:'
    path: algo/enumeration/gray_code.hpp
    title: Gray Code
  - icon: ':heavy_check_mark:'
    path: algo/enumeration/permutation_lexicographical_order.hpp
    title: Permutation Lexicographical Order
  - icon: ':heavy_check_mark:'
    path: algo/enumeration/segtree_range.hpp
    title: Segment Tree Range Split
  - icon: ':heavy_check_mark:'
    path: algo/enumeration/submask.hpp
    title: Submask Enumeration
  - icon: ':warning:'
    path: algo/offline/all.hpp
    title: Offline Algorithms All
  - icon: ':heavy_check_mark:'
    path: algo/offline/cdq_divide_and_conquer.hpp
    title: CDQ Divide And Conquer
  - icon: ':heavy_check_mark:'
    path: algo/offline/mo.hpp
    title: Mo's Algorithm
  - icon: ':heavy_check_mark:'
    path: algo/offline/mo_with_updates.hpp
    title: Mo's Algorithm with Updates
  - icon: ':heavy_check_mark:'
    path: algo/offline/parallel_binary_search.hpp
    title: Parallel Binary Search
  - icon: ':heavy_check_mark:'
    path: algo/offline/stride_additions.hpp
    title: Offline Stride Additions
  - icon: ':warning:'
    path: algo/search/all.hpp
    title: Search Algorithms All
  - icon: ':heavy_check_mark:'
    path: algo/search/bisect.hpp
    title: Bisect
  - icon: ':heavy_check_mark:'
    path: algo/search/golden_section_search.hpp
    title: Golden Section Search
  - icon: ':heavy_check_mark:'
    path: algo/search/ternary_search.hpp
    title: Ternary Search
  - icon: ':warning:'
    path: algo/sequence/all.hpp
    title: Sequence Algorithms All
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
  - icon: ':heavy_check_mark:'
    path: utilities/detail/bit_shift.hpp
    title: utilities/detail/bit_shift.hpp
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 1 \"algo/all.hpp\"\n\n\n\n#line 1 \"algo/dp/all.hpp\"\n\n\n\n\
    #line 1 \"algo/dp/knapsack.hpp\"\n\n\n\n#include <algorithm>\n#include <bit>\n\
    #include <cassert>\n#include <cstddef>\n#include <deque>\n#include <limits>\n\
    #include <optional>\n#include <type_traits>\n#include <utility>\n#include <vector>\n\
    \n#line 1 \"utilities/detail/bit_shift.hpp\"\n\n\n\n#line 10 \"utilities/detail/bit_shift.hpp\"\
    \n\nnamespace m1une {\nnamespace utilities {\nnamespace detail {\n\n// Shift packed\
    \ unsigned words in place. The caller masks the last word.\n// An optional callback\
    \ observes only newly set bits of an OR shift.\ntemplate <bool Merge, class Word,\
    \ class OnNew = std::nullptr_t>\nvoid shift_left_blocks(std::vector<Word>& blocks,\
    \ int k, OnNew on_new = nullptr) {\n    constexpr int width = std::numeric_limits<Word>::digits;\n\
    \    assert(k >= 0);\n    const std::size_t offset = k / width;\n    const int\
    \ shift = k % width;\n    assert(offset <= blocks.size());\n    // Descending\
    \ writes preserve every source, including when offset == 0.\n    for (std::size_t\
    \ i = blocks.size(); i > offset;) {\n        const std::size_t src = --i - offset;\n\
    \        Word value = blocks[src] << shift;\n        if (shift && src) value |=\
    \ blocks[src - 1] >> (width - shift);\n        if constexpr (Merge) {\n      \
    \      if constexpr (!std::is_same_v<OnNew, std::nullptr_t>) {\n             \
    \   const Word fresh = value & ~blocks[i];\n                if (fresh) on_new(i,\
    \ fresh);\n            }\n            blocks[i] |= value;\n        } else {\n\
    \            blocks[i] = value;\n        }\n    }\n    if constexpr (!Merge) std::fill_n(blocks.begin(),\
    \ offset, Word(0));\n}\n\n}  // namespace detail\n}  // namespace utilities\n\
    }  // namespace m1une\n\n\n#line 16 \"algo/dp/knapsack.hpp\"\n\nnamespace m1une\
    \ {\nnamespace algo {\n\nnamespace internal {\n\nusing SubsetSumWord = unsigned\
    \ long long;\n\ninline std::vector<SubsetSumWord> subset_sum_reachability_bits(\n\
    \    const std::vector<int>& weights,\n    int limit\n) {\n    assert(0 <= limit);\n\
    \    using Word = SubsetSumWord;\n    constexpr int word_bits = std::numeric_limits<Word>::digits;\n\
    \n    const std::size_t bit_count = std::size_t(limit) + 1;\n    std::vector<Word>\
    \ bits((bit_count + word_bits - 1) / word_bits, Word(0));\n    bits[0] = Word(1);\n\
    \n    auto trim = [&]() {\n        const int extra = int(bit_count % word_bits);\n\
    \        if (extra != 0) {\n            bits.back() &= (Word(1) << extra) - Word(1);\n\
    \        }\n    };\n\n    for (int weight : weights) {\n        assert(0 <= weight);\n\
    \        if (weight == 0 || limit < weight) continue;\n\n        utilities::detail::shift_left_blocks<true>(bits,\
    \ weight);\n        trim();\n    }\n    return bits;\n}\n\n}  // namespace internal\n\
    \ninline std::vector<char> subset_sum_reachable(const std::vector<int>& weights,\
    \ int limit) {\n    using Word = internal::SubsetSumWord;\n    constexpr int word_bits\
    \ = std::numeric_limits<Word>::digits;\n    const std::vector<Word> bits =\n \
    \       internal::subset_sum_reachability_bits(weights, limit);\n\n    std::vector<char>\
    \ reachable(std::size_t(limit) + 1, 0);\n    for (std::size_t sum = 0; sum < reachable.size();\
    \ ++sum) {\n        reachable[sum] = char((bits[sum / word_bits] >> (sum % word_bits))\
    \ & Word(1));\n    }\n    return reachable;\n}\n\n// Returns the maximum subset\
    \ sum not exceeding limit.\ninline int subset_sum_max_value(const std::vector<int>&\
    \ weights, int limit) {\n    using Word = internal::SubsetSumWord;\n    constexpr\
    \ int word_bits = std::numeric_limits<Word>::digits;\n    const std::vector<Word>\
    \ bits =\n        internal::subset_sum_reachability_bits(weights, limit);\n\n\
    \    for (std::size_t i = bits.size(); i-- > 0;) {\n        if (bits[i] != Word(0))\
    \ {\n            return int(i * word_bits + std::bit_width(bits[i]) - 1);\n  \
    \      }\n    }\n    return 0;\n}\n\nnamespace internal {\n\n// The ordinary APIs\
    \ keep one row. The table APIs save each item prefix,\n// including repeated rows\
    \ for items that cannot improve the answer.\ntemplate <bool KeepRows, class T,\
    \ class Update>\nauto knapsack_rows(std::size_t count, std::vector<T> dp, Update\
    \ update) {\n    if constexpr (KeepRows) {\n        std::vector<std::vector<T>>\
    \ rows;\n        rows.reserve(count + 1);\n        for (std::size_t item = 0;\
    \ item < count; ++item) {\n            rows.push_back(dp);\n            update(item,\
    \ dp);\n        }\n        rows.push_back(std::move(dp));\n        return rows;\n\
    \    } else {\n        for (std::size_t item = 0; item < count; ++item) update(item,\
    \ dp);\n        return dp;\n    }\n}\n\ntemplate <class Value>\nvoid knapsack_add_item(std::vector<Value>&\
    \ dp, int weight, Value value) {\n    assert(0 <= weight);\n    if (!(Value{}\
    \ < value)) return;\n    for (int c = int(dp.size() - 1); weight <= c; --c) {\n\
    \        dp[c] = std::max(dp[c], Value(dp[c - weight] + value));\n    }\n}\n\n\
    template <bool KeepRows, typename Value>\nauto zero_one_knapsack_max_value_impl(\n\
    \    const std::vector<int>& weights,\n    const std::vector<Value>& values,\n\
    \    int capacity\n) {\n    assert(weights.size() == values.size());\n    assert(0\
    \ <= capacity);\n\n    // Every capacity admits the empty subset. No sentinel\
    \ is needed.\n    std::vector<Value> initial(std::size_t(capacity) + 1, Value{});\n\
    \    auto update = [&](std::size_t item, std::vector<Value>& dp) {\n        knapsack_add_item<Value>(dp,\
    \ weights[item], values[item]);\n    };\n    return knapsack_rows<KeepRows>(weights.size(),\
    \ std::move(initial), update);\n}\n\ntemplate <class Value>\nvoid bounded_knapsack_add_item(\n\
    \    std::vector<Value>& dp, int weight, Value value, int count,\n    std::deque<std::pair<int,\
    \ Value>>& candidates\n) {\n    const int capacity = int(dp.size() - 1);\n   \
    \ assert(0 <= weight && 0 <= count);\n    if (count == 0 || capacity < weight\
    \ || !(Value{} < value)) return;\n\n    if (weight == 0) {\n        const Value\
    \ gain = value * Value(count);\n        for (Value& current : dp) current += gain;\n\
    \        return;\n    }\n\n    for (int residue = 0; residue < weight; ++residue)\
    \ {\n        candidates.clear();\n        for (int current = residue, k = 0;;\
    \ current += weight, ++k) {\n            // Keep old dp entries in decreasing\
    \ order of dp[j] - j * value.\n            // Evaluate only feasible gains, so\
    \ even k * value need not fit.\n            auto score = [&](const auto& entry)\
    \ -> Value {\n                return entry.second + Value(k - entry.first) * value;\n\
    \            };\n            if (!candidates.empty() && candidates.front().first\
    \ < k - count) {\n                candidates.pop_front();\n            }\n   \
    \         while (!candidates.empty() && score(candidates.back()) <= dp[current])\
    \ {\n                candidates.pop_back();\n            }\n            candidates.emplace_back(k,\
    \ dp[current]);\n            dp[current] = score(candidates.front());\n      \
    \      if (capacity - current < weight) break;\n        }\n    }\n}\n\ntemplate\
    \ <bool KeepRows, typename Value>\nauto bounded_knapsack_max_value_impl(\n   \
    \ const std::vector<int>& weights,\n    const std::vector<Value>& values,\n  \
    \  const std::vector<int>& counts,\n    int capacity\n) {\n    assert(weights.size()\
    \ == values.size());\n    assert(weights.size() == counts.size());\n    assert(0\
    \ <= capacity);\n\n    std::vector<Value> initial(std::size_t(capacity) + 1, Value{});\n\
    \    std::deque<std::pair<int, Value>> candidates;\n    auto update = [&](std::size_t\
    \ item, std::vector<Value>& dp) {\n        bounded_knapsack_add_item<Value>(\n\
    \            dp, weights[item], values[item], counts[item], candidates);\n   \
    \ };\n    return knapsack_rows<KeepRows>(weights.size(), std::move(initial), update);\n\
    }\n\ntemplate <class Weight>\nbool knapsack_weight_fits(Weight a, Weight b) {\n\
    \    if constexpr (std::numeric_limits<Weight>::is_integer) {\n        return\
    \ b <= std::numeric_limits<Weight>::max() - a;\n    }\n    return true;\n}\n\n\
    template <class Weight>\nvoid knapsack_add_cost(std::vector<Weight>& dp, std::vector<char>&\
    \ reachable, Weight weight, int value) {\n    assert(Weight{} <= weight && 0 <=\
    \ value);\n    for (int v = int(dp.size() - 1); value <= v; --v) {\n        const\
    \ int from = v - value;\n        if (!reachable[from] || !knapsack_weight_fits<Weight>(dp[from],\
    \ weight)) continue;\n        const Weight cost = dp[from] + weight;\n       \
    \ if (!reachable[v] || cost < dp[v]) {\n            dp[v] = cost;\n          \
    \  reachable[v] = 1;\n        }\n    }\n}\n\ntemplate <bool KeepRows, typename\
    \ Weight>\nauto zero_one_knapsack_min_weight_for_value_impl(\n    const std::vector<Weight>&\
    \ weights,\n    const std::vector<int>& values,\n    int value_limit,\n    Weight\
    \ inf\n) {\n    assert(weights.size() == values.size());\n    assert(0 <= value_limit);\n\
    \n    std::vector<Weight> initial(std::size_t(value_limit) + 1, inf);\n    //\
    \ A valid cost can equal or exceed the caller's unreachable marker.\n    std::vector<char>\
    \ reachable(initial.size());\n    reachable[0] = 1;\n    initial[0] = Weight{};\n\
    \    auto update = [&](std::size_t item, std::vector<Weight>& dp) {\n        knapsack_add_cost<Weight>(dp,\
    \ reachable, weights[item], values[item]);\n    };\n    return knapsack_rows<KeepRows>(weights.size(),\
    \ std::move(initial), update);\n}\n\ntemplate <class Weight>\nstruct KnapsackCosts\
    \ {\n    std::vector<Weight> cost;\n    std::vector<char> reachable;\n\n    KnapsackCosts(const\
    \ std::vector<Weight>& weights, const std::vector<int>& values,\n            \
    \      int l, int r, int target)\n        : cost(std::size_t(target) + 1), reachable(cost.size())\
    \ {\n        reachable[0] = 1;\n        for (int i = l; i < r; ++i) knapsack_add_cost<Weight>(cost,\
    \ reachable, weights[i], values[i]);\n    }\n};\n\n}  // namespace internal\n\n\
    // Row i uses only weights[0, i). Column s denotes the exact sum.\ninline std::vector<std::vector<char>>\
    \ subset_sum_reachable_dp(\n    const std::vector<int>& weights,\n    int limit\n\
    ) {\n    assert(0 <= limit);\n    std::vector<char> initial(std::size_t(limit)\
    \ + 1);\n    initial[0] = 1;\n    return internal::knapsack_rows<true>(weights.size(),\
    \ std::move(initial),\n        [&](std::size_t item, std::vector<char>& dp) {\n\
    \            const int weight = weights[item];\n            assert(0 <= weight);\n\
    \            for (int s = limit; s >= weight; --s) dp[s] |= dp[s - weight];\n\
    \        });\n}\n\ntemplate <typename Value = long long>\nstd::vector<Value> zero_one_knapsack_max_value(\n\
    \    const std::vector<int>& weights,\n    const std::vector<Value>& values,\n\
    \    int capacity,\n    [[maybe_unused]] Value neg_inf = std::numeric_limits<Value>::lowest()\
    \ / Value(4)\n) {\n    return internal::zero_one_knapsack_max_value_impl<false>(weights,\
    \ values, capacity);\n}\n\ntemplate <typename Value = long long>\nstd::vector<std::vector<Value>>\
    \ zero_one_knapsack_max_value_dp(\n    const std::vector<int>& weights,\n    const\
    \ std::vector<Value>& values,\n    int capacity\n) {\n    return internal::zero_one_knapsack_max_value_impl<true>(weights,\
    \ values, capacity);\n}\n\ntemplate <typename Value = long long>\nstd::vector<Value>\
    \ bounded_knapsack_max_value(\n    const std::vector<int>& weights,\n    const\
    \ std::vector<Value>& values,\n    const std::vector<int>& counts,\n    int capacity,\n\
    \    [[maybe_unused]] Value neg_inf = std::numeric_limits<Value>::lowest() / Value(4)\n\
    ) {\n    return internal::bounded_knapsack_max_value_impl<false>(weights, values,\
    \ counts, capacity);\n}\n\ntemplate <typename Value = long long>\nstd::vector<std::vector<Value>>\
    \ bounded_knapsack_max_value_dp(\n    const std::vector<int>& weights,\n    const\
    \ std::vector<Value>& values,\n    const std::vector<int>& counts,\n    int capacity\n\
    ) {\n    return internal::bounded_knapsack_max_value_impl<true>(weights, values,\
    \ counts, capacity);\n}\n\ntemplate <typename Weight = long long>\nstd::vector<Weight>\
    \ zero_one_knapsack_min_weight_for_value(\n    const std::vector<Weight>& weights,\n\
    \    const std::vector<int>& values,\n    int value_limit,\n    Weight inf = std::numeric_limits<Weight>::max()\
    \ / Weight(4)\n) {\n    return internal::zero_one_knapsack_min_weight_for_value_impl<false>(weights,\
    \ values, value_limit, inf);\n}\n\ntemplate <typename Weight = long long>\nstd::vector<std::vector<Weight>>\
    \ zero_one_knapsack_min_weight_for_value_dp(\n    const std::vector<Weight>& weights,\n\
    \    const std::vector<int>& values,\n    int value_limit,\n    Weight inf = std::numeric_limits<Weight>::max()\
    \ / Weight(4)\n) {\n    return internal::zero_one_knapsack_min_weight_for_value_impl<true>(weights,\
    \ values, value_limit, inf);\n}\n\ntemplate <class Value, class Weight = int>\n\
    struct KnapsackResult {\n    Value value{};\n    Weight weight{};\n    std::vector<int>\
    \ indices;\n};\n\ntemplate <class Value>\nstruct BoundedKnapsackResult {\n   \
    \ Value value{};\n    int weight = 0;\n    std::vector<int> counts;\n};\n\ntemplate\
    \ <class Value>\nBoundedKnapsackResult<Value> bounded_knapsack_with_restore(\n\
    \    const std::vector<int>& weights, const std::vector<Value>& values,\n    const\
    \ std::vector<int>& counts, int capacity\n) {\n    assert(weights.size() == values.size()\
    \ && weights.size() == counts.size());\n    assert(weights.size() <= std::numeric_limits<int>::max()\
    \ && capacity >= 0);\n    BoundedKnapsackResult<Value> result;\n    result.counts.resize(weights.size());\n\
    \    std::deque<std::pair<int, Value>> candidates;\n    auto split = [&](int l,\
    \ int mid, int r, int cap) {\n        std::vector<Value> left(std::size_t(cap)\
    \ + 1), right(left.size());\n        for (int i = l; i < r; ++i) {\n         \
    \   internal::bounded_knapsack_add_item<Value>(\n                i < mid ? left\
    \ : right, weights[i], values[i], counts[i], candidates);\n        }\n       \
    \ int best = 0;\n        for (int c = cap; c > 0; --c) {\n            if (left[best]\
    \ + right[cap - best] < left[c] + right[cap - c]) best = c;\n        }\n     \
    \   return best;\n    };\n    auto restore = [&](auto& self, int l, int r, int\
    \ cap) -> void {\n        if (!cap || r - l <= 1) {\n            for (int i =\
    \ l; i < r; ++i) {\n                assert(weights[i] >= 0 && counts[i] >= 0);\n\
    \                if (!(Value{} < values[i])) continue;\n                int k\
    \ = weights[i] ? std::min(counts[i], cap / weights[i]) : counts[i];\n        \
    \        result.counts[i] = k;\n                result.weight += k * weights[i];\n\
    \                result.value += Value(k) * values[i];\n            }\n      \
    \      return;\n        }\n        int mid = l + (r - l) / 2;\n        int c =\
    \ split(l, mid, r, cap);\n        self(self, l, mid, c);\n        self(self, mid,\
    \ r, cap - c);\n    };\n    restore(restore, 0, int(weights.size()), capacity);\n\
    \    return result;\n}\n\n// Split the capacity between two disjoint item ranges.\
    \ The rows are local\n// to split(), so they are released before either child\
    \ is visited.\ntemplate <class Value>\nKnapsackResult<Value> zero_one_knapsack_with_restore(\n\
    \    const std::vector<int>& weights, const std::vector<Value>& values, int capacity\n\
    ) {\n    assert(weights.size() == values.size() && weights.size() <= std::numeric_limits<int>::max());\n\
    \    assert(capacity >= 0);\n    KnapsackResult<Value> result;\n    auto split\
    \ = [&](int l, int mid, int r, int cap) {\n        std::vector<Value> left(std::size_t(cap)\
    \ + 1), right(left.size());\n        for (int i = l; i < mid; ++i) internal::knapsack_add_item<Value>(left,\
    \ weights[i], values[i]);\n        for (int i = mid; i < r; ++i) internal::knapsack_add_item<Value>(right,\
    \ weights[i], values[i]);\n        int best = 0;\n        for (int c = cap; c\
    \ > 0; --c) {\n            if (left[best] + right[cap - best] < left[c] + right[cap\
    \ - c]) best = c;\n        }\n        return best;\n    };\n    auto restore =\
    \ [&](auto& self, int l, int r, int cap) -> void {\n        if (!cap || r - l\
    \ <= 1) {\n            // A zero capacity can still select every profitable free\
    \ item.\n            for (int i = l; i < r; ++i) {\n                assert(weights[i]\
    \ >= 0);\n                if (weights[i] <= cap && Value{} < values[i]) {\n  \
    \                  result.indices.push_back(i);\n                    result.weight\
    \ += weights[i];\n                    result.value += values[i];\n           \
    \     }\n            }\n            return;\n        }\n        const int mid\
    \ = l + (r - l) / 2;\n        const int c = split(l, mid, r, cap);\n        self(self,\
    \ l, mid, c);\n        self(self, mid, r, cap - c);\n    };\n    restore(restore,\
    \ 0, int(weights.size()), capacity);\n    return result;\n}\n\n// Minimum weight\
    \ for an exact target. Keep reachability separate so a\n// representable optimum\
    \ equal to numeric_limits<Weight>::max() is valid.\ntemplate <class Weight>\n\
    std::optional<KnapsackResult<int, Weight>> zero_one_knapsack_min_weight_for_value_with_restore(\n\
    \    const std::vector<Weight>& weights, const std::vector<int>& values, int target\n\
    ) {\n    assert(weights.size() == values.size() && weights.size() <= std::numeric_limits<int>::max());\n\
    \    assert(target >= 0);\n    for (int i = 0; i < int(weights.size()); ++i) assert(Weight{}\
    \ <= weights[i] && values[i] >= 0);\n    KnapsackResult<int, Weight> result;\n\
    \    result.value = target;\n    auto split = [&](int l, int mid, int r, int goal)\
    \ {\n        internal::KnapsackCosts<Weight> left(weights, values, l, mid, goal);\n\
    \        internal::KnapsackCosts<Weight> right(weights, values, mid, r, goal);\n\
    \        int best = -1;\n        Weight minimum{};\n        for (int v = goal;\
    \ v >= 0; --v) {\n            if (!left.reachable[v] || !right.reachable[goal\
    \ - v]) continue;\n            const Weight a = left.cost[v], b = right.cost[goal\
    \ - v];\n            if (!internal::knapsack_weight_fits(a, b)) continue;\n  \
    \          if (best == -1 || a + b < minimum) {\n                best = v;\n \
    \               minimum = a + b;\n            }\n        }\n        return best;\n\
    \    };\n    auto restore = [&](auto& self, int l, int r, int goal) -> bool {\n\
    \        if (!goal) return true;\n        if (r - l <= 1) {\n            if (l\
    \ == r || values[l] != goal) return false;\n            result.indices.push_back(l);\n\
    \            result.weight += weights[l];\n            return true;\n        }\n\
    \        const int mid = l + (r - l) / 2;\n        const int v = split(l, mid,\
    \ r, goal);\n        return v >= 0 && self(self, l, mid, v) && self(self, mid,\
    \ r, goal - v);\n    };\n    if (!restore(restore, 0, int(weights.size()), target))\
    \ return std::nullopt;\n    return result;\n}\n\n// Maximize value with a large\
    \ capacity and a small total value.\ntemplate <class Weight>\nKnapsackResult<int,\
    \ Weight> zero_one_knapsack_by_value_with_restore(\n    const std::vector<Weight>&\
    \ weights, const std::vector<int>& values,\n    std::type_identity_t<Weight> capacity\n\
    ) {\n    assert(weights.size() == values.size() && weights.size() <= std::numeric_limits<int>::max());\n\
    \    assert(Weight{} <= capacity);\n    int target = 0;\n    for (int v : values)\
    \ {\n        assert(0 <= v && v <= std::numeric_limits<int>::max() - target);\n\
    \        target += v;\n    }\n    {\n        internal::KnapsackCosts<Weight> row(weights,\
    \ values, 0, int(weights.size()), target);\n        while (!row.reachable[target]\
    \ || capacity < row.cost[target]) --target;\n    }\n    auto result = zero_one_knapsack_min_weight_for_value_with_restore(weights,\
    \ values, target);\n    assert(result);\n    return std::move(*result);\n}\n\n\
    }  // namespace algo\n}  // namespace m1une\n\n\n#line 1 \"algo/dp/knuth_optimization.hpp\"\
    \n\n\n\n#line 8 \"algo/dp/knuth_optimization.hpp\"\n\nnamespace m1une {\nnamespace\
    \ algo {\n\ntemplate <class T>\nstruct KnuthOptimizationResult {\n    std::vector<std::vector<T>>\
    \ value;\n    std::vector<std::vector<int>> split;\n\n    T optimum() const {\n\
    \        return value[0].back();\n    }\n};\n\ntemplate <class IntervalCost>\n\
    auto knuth_optimization(int element_count, IntervalCost interval_cost)\n    ->\
    \ KnuthOptimizationResult<\n        std::decay_t<std::invoke_result_t<IntervalCost,\
    \ int, int>>> {\n    assert(element_count >= 0);\n    using T = std::decay_t<std::invoke_result_t<IntervalCost,\
    \ int, int>>;\n\n    KnuthOptimizationResult<T> result;\n    result.value.assign(element_count\
    \ + 1, std::vector<T>(element_count + 1, T()));\n    result.split.assign(element_count\
    \ + 1, std::vector<int>(element_count + 1, -1));\n\n    for (int left = 0; left\
    \ <= element_count; left++) result.split[left][left] = left;\n    for (int left\
    \ = 0; left < element_count; left++) result.split[left][left + 1] = left + 1;\n\
    \n    for (int length = 2; length <= element_count; length++) {\n        for (int\
    \ left = 0; left + length <= element_count; left++) {\n            int right =\
    \ left + length;\n            int first = std::max(left + 1, result.split[left][right\
    \ - 1]);\n            int last = std::min(right - 1, result.split[left + 1][right]);\n\
    \            assert(first <= last);\n\n            int best = first;\n       \
    \     T best_value = result.value[left][best] + result.value[best][right];\n \
    \           for (int split = first + 1; split <= last; split++) {\n          \
    \      T candidate = result.value[left][split] + result.value[split][right];\n\
    \                if (candidate < best_value) {\n                    best = split;\n\
    \                    best_value = candidate;\n                }\n            }\n\
    \            result.value[left][right] = best_value + interval_cost(left, right);\n\
    \            result.split[left][right] = best;\n        }\n    }\n    return result;\n\
    }\n\n}  // namespace algo\n}  // namespace m1une\n\n\n#line 1 \"algo/dp/subset_sum.hpp\"\
    \n\n\n\n#line 7 \"algo/dp/subset_sum.hpp\"\n#include <concepts>\n#line 14 \"algo/dp/subset_sum.hpp\"\
    \n\n#line 16 \"algo/dp/subset_sum.hpp\"\n\nnamespace m1une::algo {\n\n// 0/1 subset\
    \ sums for all prefixes, in O(n + sum(weights)) time and space.\nclass SubsetSum\
    \ {\n    std::vector<int> _weights;\n    std::vector<int> _first;\n\n   public:\n\
    \    explicit SubsetSum(std::vector<int> weights) : _weights(std::move(weights))\
    \ {\n        assert(_weights.size() <= std::numeric_limits<int>::max());\n   \
    \     int total = 0;\n        for (int w : _weights) {\n            assert(0 <=\
    \ w && w <= std::numeric_limits<int>::max() - total);\n            total += w;\n\
    \        }\n        _first.assign(std::size_t(total) + 1, -1);\n        _first[0]\
    \ = 0;\n\n        // A zero changes no sums. Keep the last positive step and its\
    \ new sums.\n        int step = 0, prefix_sum = 0;\n        std::vector<int> previous,\
    \ current;\n        for (int i = 0; i < size(); ++i) {\n            const int\
    \ w = _weights[i];\n            if (w == 0) continue;\n            prefix_sum\
    \ += w;\n            if (step == 0) {\n                _first[w] = i + 1;\n  \
    \              previous.push_back(w);\n                step = w;\n           \
    \     continue;\n            }\n\n            current.clear();\n            //\
    \ Walk one run of new sums. The predecessor must predate this item.\n        \
    \    auto extend = [&](long long x) {\n                while (x >= w && x <= prefix_sum\
    \ && _first[x] == -1) {\n                    const int from = _first[x - w];\n\
    \                    if (from == -1 || from == i + 1) break;\n               \
    \     _first[x] = i + 1;\n                    current.push_back(int(x));\n   \
    \                 x += step;\n                }\n            };\n            //\
    \ Each run starts one step past a previous new sum, or at its\n            //\
    \ complement in the current prefix. Candidates may exceed INT_MAX.\n         \
    \   for (int p : previous) {\n                extend(static_cast<long long>(p)\
    \ + step);\n                extend(prefix_sum - p);\n            }\n         \
    \   previous.swap(current);\n            step = w;\n        }\n    }\n\n    int\
    \ size() const { return int(_weights.size()); }\n    int total_sum() const { return\
    \ int(_first.size() - 1); }\n\n    // Minimum prefix length that reaches each\
    \ sum, or -1 if unreachable.\n    const std::vector<int>& first_prefixes() const\
    \ { return _first; }\n\n    int first_prefix(int sum) const {\n        return\
    \ 0 <= sum && sum <= total_sum() ? _first[sum] : -1;\n    }\n\n    bool reachable(int\
    \ sum) const { return first_prefix(sum) != -1; }\n\n    bool reachable_prefix(int\
    \ length, int sum) const {\n        assert(0 <= length && length <= size());\n\
    \        const int first = first_prefix(sum);\n        return first != -1 && first\
    \ <= length;\n    }\n\n    // The earliest prefix forces its last item, so indices\
    \ strictly decrease.\n    std::optional<std::vector<int>> restore(int sum) const\
    \ {\n        if (!reachable(sum)) return std::nullopt;\n        std::vector<int>\
    \ indices;\n        while (sum > 0) {\n            const int i = _first[sum] -\
    \ 1;\n            indices.push_back(i);\n            sum -= _weights[i];\n   \
    \     }\n        std::reverse(indices.begin(), indices.end());\n        return\
    \ indices;\n    }\n};\n\n// Bounded target, still 0/1 items. Store two integers\
    \ per sum and no input copy.\nclass BoundedSubsetSum {\n    int _n;\n    std::vector<int>\
    \ _first, _previous;\n\n   public:\n    template <std::integral T = int>\n   \
    \ BoundedSubsetSum(const std::vector<T>& weights, int limit) {\n        assert(limit\
    \ >= 0 && weights.size() <= std::numeric_limits<int>::max());\n        _n = int(weights.size());\n\
    \        _first.assign(std::size_t(limit) + 1, -1);\n        _previous.resize(_first.size());\n\
    \        _first[0] = 0;\n        using Word = unsigned long long;\n        constexpr\
    \ int width = std::numeric_limits<Word>::digits;\n        std::vector<Word> bits(limit\
    \ / width + 1);\n        bits[0] = 1;\n        // Padding cannot shift back into\
    \ the domain. Mark it as already seen.\n        const int used = int(_first.size()\
    \ % width);\n        if (used) bits.back() |= ~Word(0) << used;\n        for (int\
    \ i = 0; i < _n; ++i) {\n            assert(weights[i] >= 0);\n            if\
    \ (!weights[i] || weights[i] > static_cast<std::common_type_t<T, int>>(limit))\
    \ continue;\n            const int w = int(weights[i]);\n            utilities::detail::shift_left_blocks<true>(bits,\
    \ w, [&](std::size_t block, Word fresh) {\n                while (fresh) {\n \
    \                   const int s = int(block * width + std::countr_zero(fresh));\n\
    \                    _first[s] = i + 1;\n                    _previous[s] = s\
    \ - w;\n                    fresh &= fresh - 1;\n                }\n         \
    \   });\n        }\n    }\n\n    int size() const { return _n; }\n    int limit()\
    \ const { return int(_first.size() - 1); }\n    const std::vector<int>& first_prefixes()\
    \ const { return _first; }\n    int first_prefix(int sum) const {\n        return\
    \ 0 <= sum && sum <= limit() ? _first[sum] : -1;\n    }\n    bool reachable(int\
    \ sum) const { return first_prefix(sum) != -1; }\n    bool reachable_prefix(int\
    \ length, int sum) const {\n        assert(0 <= length && length <= size());\n\
    \        const int first = first_prefix(sum);\n        return first != -1 && first\
    \ <= length;\n    }\n    std::optional<std::vector<int>> restore(int sum) const\
    \ {\n        if (!reachable(sum)) return std::nullopt;\n        std::vector<int>\
    \ indices;\n        for (; sum > 0; sum = _previous[sum]) indices.push_back(_first[sum]\
    \ - 1);\n        std::reverse(indices.begin(), indices.end());\n        return\
    \ indices;\n    }\n};\n\ntemplate <std::integral T = int>\nBoundedSubsetSum subset_sum_with_restore(const\
    \ std::vector<T>& weights, int limit) {\n    return BoundedSubsetSum(weights,\
    \ limit);\n}\n\n}  // namespace m1une::algo\n\n\n#line 7 \"algo/dp/all.hpp\"\n\
    \n\n#line 1 \"algo/enumeration/all.hpp\"\n\n\n\n#line 1 \"algo/enumeration/combination.hpp\"\
    \n\n\n\n#line 6 \"algo/enumeration/combination.hpp\"\n#include <cstdint>\n#line\
    \ 9 \"algo/enumeration/combination.hpp\"\n\nnamespace m1une {\nnamespace algo\
    \ {\n\nnamespace internal {\n\ntemplate <std::unsigned_integral UInt>\nrequires(!std::same_as<std::remove_cv_t<UInt>,\
    \ bool>)\nUInt combination_low_bits(int bit_count) {\n    constexpr int digits\
    \ = std::numeric_limits<UInt>::digits;\n    assert(0 <= bit_count && bit_count\
    \ <= digits);\n    if (bit_count == digits) return ~UInt(0);\n    return (UInt(1)\
    \ << bit_count) - UInt(1);\n}\n\n}  // namespace internal\n\ntemplate <std::unsigned_integral\
    \ UInt = std::uint64_t>\nrequires(!std::same_as<std::remove_cv_t<UInt>, bool>)\n\
    UInt first_combination_mask(int bit_count, int choose) {\n    constexpr int digits\
    \ = std::numeric_limits<UInt>::digits;\n    assert(0 <= choose && choose <= bit_count\
    \ && bit_count <= digits);\n    if (choose == 0) return UInt(0);\n    if (choose\
    \ == bit_count) return internal::combination_low_bits<UInt>(bit_count);\n    return\
    \ (UInt(1) << choose) - UInt(1);\n}\n\ntemplate <std::unsigned_integral UInt>\n\
    requires(!std::same_as<std::remove_cv_t<UInt>, bool>)\nbool next_combination_mask(UInt&\
    \ mask, int bit_count) {\n    const UInt universe = internal::combination_low_bits<UInt>(bit_count);\n\
    \    assert((mask & ~universe) == 0);\n    if (mask == 0) return false;\n\n  \
    \  const UInt lowest = mask & (~mask + UInt(1));\n    const UInt ripple = mask\
    \ + lowest;\n    if (ripple == 0 || (ripple & ~universe) != 0) return false;\n\
    \n    const UInt next = (((ripple ^ mask) >> 2) / lowest) | ripple;\n    if ((next\
    \ & ~universe) != 0) return false;\n    mask = next;\n    return true;\n}\n\n\
    template <std::unsigned_integral UInt = std::uint64_t, class F>\nrequires(!std::same_as<std::remove_cv_t<UInt>,\
    \ bool>)\nvoid for_each_combination_mask(int bit_count, int choose, F f) {\n \
    \   constexpr int digits = std::numeric_limits<UInt>::digits;\n    assert(0 <=\
    \ choose && choose <= bit_count && bit_count <= digits);\n    UInt mask = first_combination_mask<UInt>(bit_count,\
    \ choose);\n    while (true) {\n        f(mask);\n        if (!next_combination_mask(mask,\
    \ bit_count)) break;\n    }\n}\n\n}  // namespace algo\n}  // namespace m1une\n\
    \n\n#line 1 \"algo/enumeration/gray_code.hpp\"\n\n\n\n#line 11 \"algo/enumeration/gray_code.hpp\"\
    \n\nnamespace m1une {\nnamespace algo {\n\n// Converts a binary value to its binary-reflected\
    \ Gray code.\ntemplate <std::unsigned_integral UInt>\nrequires(!std::same_as<std::remove_cv_t<UInt>,\
    \ bool>)\nconstexpr UInt gray_encode(UInt value) noexcept {\n    return value\
    \ ^ (value >> 1);\n}\n\n// Converts a binary-reflected Gray code to the corresponding\
    \ binary value.\ntemplate <std::unsigned_integral UInt>\nrequires(!std::same_as<std::remove_cv_t<UInt>,\
    \ bool>)\nconstexpr UInt gray_decode(UInt code) noexcept {\n    for (int shift\
    \ = 1; shift < std::numeric_limits<UInt>::digits;\n         shift <<= 1) {\n \
    \       code ^= code >> shift;\n    }\n    return code;\n}\n\n// Returns all bit_count-bit\
    \ binary-reflected Gray codes in traversal order.\ntemplate <std::unsigned_integral\
    \ UInt = std::uint64_t>\nrequires(!std::same_as<std::remove_cv_t<UInt>, bool>)\n\
    std::vector<UInt> gray_code_sequence(int bit_count) {\n    constexpr int uint_digits\
    \ = std::numeric_limits<UInt>::digits;\n    constexpr int size_digits = std::numeric_limits<std::size_t>::digits;\n\
    \    assert(0 <= bit_count);\n    assert(bit_count <= uint_digits);\n    assert(bit_count\
    \ < size_digits);\n    if (bit_count < 0 || uint_digits < bit_count || size_digits\
    \ <= bit_count) {\n        return {};\n    }\n\n    const std::size_t size = std::size_t(1)\
    \ << bit_count;\n    std::vector<UInt> result(size);\n    for (std::size_t index\
    \ = 0; index < size; ++index) {\n        result[index] = gray_encode(static_cast<UInt>(index));\n\
    \    }\n    return result;\n}\n\n}  // namespace algo\n}  // namespace m1une\n\
    \n\n#line 1 \"algo/enumeration/permutation_lexicographical_order.hpp\"\n\n\n\n\
    #line 12 \"algo/enumeration/permutation_lexicographical_order.hpp\"\n\nnamespace\
    \ m1une {\nnamespace algo {\n\nnamespace internal {\n\nstruct PermutationOrderFenwick\
    \ {\n    std::vector<int> data;\n\n    explicit PermutationOrderFenwick(int size)\
    \ : data(size + 1) {}\n\n    void add(int index, int value) {\n        for (index++;\
    \ index < int(data.size()); index += index & -index) {\n            data[index]\
    \ += value;\n        }\n    }\n\n    int prefix_sum(int right) const {\n     \
    \   int result = 0;\n        for (; 0 < right; right -= right & -right) result\
    \ += data[right];\n        return result;\n    }\n\n    int kth(int order) const\
    \ {\n        int index = 0;\n        int accumulated = 0;\n        int step =\
    \ 1;\n        while (step < int(data.size())) step <<= 1;\n        for (; 0 <\
    \ step; step >>= 1) {\n            const int next = index + step;\n          \
    \  if (next < int(data.size()) &&\n                accumulated + data[next] <=\
    \ order) {\n                index = next;\n                accumulated += data[next];\n\
    \            }\n        }\n        return index;\n    }\n};\n\n}  // namespace\
    \ internal\n\n// Returns the zero-based lexicographical rank of a permutation\
    \ of [0, n).\n// Returns nullopt when the sequence is invalid or the rank does\
    \ not fit in UInt.\ntemplate <\n    std::unsigned_integral UInt = std::uint64_t,\n\
    \    class Permutation\n>\nrequires(!std::same_as<std::remove_cv_t<UInt>, bool>)\n\
    std::optional<UInt> checked_permutation_lexicographical_rank(\n    const Permutation&\
    \ permutation\n) {\n    const int size = int(permutation.size());\n    internal::PermutationOrderFenwick\
    \ fenwick(size);\n    for (int value = 0; value < size; value++) fenwick.add(value,\
    \ 1);\n\n    UInt rank = 0;\n    constexpr UInt limit = std::numeric_limits<UInt>::max();\n\
    \    for (int index = 0; index < size; index++) {\n        const auto& value_reference\
    \ = permutation[index];\n        using Value = std::remove_cvref_t<decltype(value_reference)>;\n\
    \        static_assert(std::integral<Value>);\n        static_assert(!std::same_as<Value,\
    \ bool>);\n\n        if (std::cmp_less(value_reference, 0) ||\n            std::cmp_greater_equal(value_reference,\
    \ size)) {\n            return std::nullopt;\n        }\n        const int value\
    \ = int(value_reference);\n        if (fenwick.prefix_sum(value + 1) == fenwick.prefix_sum(value))\
    \ {\n            return std::nullopt;\n        }\n\n        const std::uintmax_t\
    \ smaller = fenwick.prefix_sum(value);\n        const std::uintmax_t remaining\
    \ = size - index;\n        if (smaller > std::uintmax_t(limit) ||\n          \
    \  std::uintmax_t(rank) >\n                (std::uintmax_t(limit) - smaller) /\
    \ remaining) {\n            return std::nullopt;\n        }\n        rank = UInt(std::uintmax_t(rank)\
    \ * remaining + smaller);\n        fenwick.add(value, -1);\n    }\n    return\
    \ rank;\n}\n\n// Every value must occur exactly once in [0, n), and the rank must\
    \ fit in UInt.\ntemplate <\n    std::unsigned_integral UInt = std::uint64_t,\n\
    \    class Permutation\n>\nrequires(!std::same_as<std::remove_cv_t<UInt>, bool>)\n\
    UInt permutation_lexicographical_rank(const Permutation& permutation) {\n    const\
    \ std::optional<UInt> result =\n        checked_permutation_lexicographical_rank<UInt>(permutation);\n\
    \    assert(result.has_value());\n    return result.value_or(UInt(0));\n}\n\n\
    // Returns the permutation of [0, size) with the given zero-based rank.\n// Returns\
    \ nullopt when size is negative or rank is at least size factorial.\ntemplate\
    \ <std::unsigned_integral UInt = std::uint64_t>\nrequires(!std::same_as<std::remove_cv_t<UInt>,\
    \ bool>)\nstd::optional<std::vector<int>> checked_kth_lexicographical_permutation(\n\
    \    int size,\n    UInt rank\n) {\n    if (size < 0) return std::nullopt;\n\n\
    \    std::vector<int> lehmer_code(size);\n    UInt remaining_rank = rank;\n  \
    \  for (int base = 1; base <= size && remaining_rank != 0; base++) {\n       \
    \ lehmer_code[size - base] = int(remaining_rank % UInt(base));\n        remaining_rank\
    \ /= UInt(base);\n    }\n    if (remaining_rank != 0) return std::nullopt;\n\n\
    \    internal::PermutationOrderFenwick fenwick(size);\n    for (int value = 0;\
    \ value < size; value++) fenwick.add(value, 1);\n\n    std::vector<int> permutation(size);\n\
    \    for (int index = 0; index < size; index++) {\n        const int value = fenwick.kth(lehmer_code[index]);\n\
    \        permutation[index] = value;\n        fenwick.add(value, -1);\n    }\n\
    \    return permutation;\n}\n\n// Rank must be less than size factorial.\ntemplate\
    \ <std::unsigned_integral UInt = std::uint64_t>\nrequires(!std::same_as<std::remove_cv_t<UInt>,\
    \ bool>)\nstd::vector<int> kth_lexicographical_permutation(int size, UInt rank)\
    \ {\n    std::optional<std::vector<int>> result =\n        checked_kth_lexicographical_permutation(size,\
    \ rank);\n    assert(result.has_value());\n    return result.value_or(std::vector<int>());\n\
    }\n\n}  // namespace algo\n}  // namespace m1une\n\n\n#line 1 \"algo/enumeration/segtree_range.hpp\"\
    \n\n\n\n#line 10 \"algo/enumeration/segtree_range.hpp\"\n\nnamespace m1une {\n\
    namespace algo {\n\n// Splits [left, right) into maximal segment-tree ranges from\
    \ left to right.\ntemplate <std::integral Int>\nrequires(!std::same_as<std::remove_cv_t<Int>,\
    \ bool>)\nstd::vector<std::pair<Int, Int>> split_segtree_range(Int left, Int right)\
    \ {\n    if constexpr (std::signed_integral<Int>) assert(Int(0) <= left);\n  \
    \  assert(left <= right);\n    if constexpr (std::signed_integral<Int>) {\n  \
    \      if (left < 0) return {};\n    }\n    if (right < left) return {};\n\n \
    \   using UInt = std::make_unsigned_t<Int>;\n    UInt position = static_cast<UInt>(left);\n\
    \    const UInt end = static_cast<UInt>(right);\n    std::vector<std::pair<Int,\
    \ Int>> result;\n    if (position == end) return result;\n    result.reserve(2\
    \ * std::bit_width(end - position));\n\n    while (position < end) {\n       \
    \ UInt length = std::bit_floor(end - position);\n        if (position != 0) {\n\
    \            const UInt alignment = position & (~position + UInt(1));\n      \
    \      if (alignment < length) length = alignment;\n        }\n        const UInt\
    \ next = position + length;\n        result.emplace_back(\n            static_cast<Int>(position),\
    \ static_cast<Int>(next)\n        );\n        position = next;\n    }\n    return\
    \ result;\n}\n\n}  // namespace algo\n}  // namespace m1une\n\n\n#line 1 \"algo/enumeration/submask.hpp\"\
    \n\n\n\n#line 8 \"algo/enumeration/submask.hpp\"\n\nnamespace m1une {\nnamespace\
    \ algo {\n\nnamespace internal {\n\ntemplate <std::unsigned_integral UInt>\nrequires(!std::same_as<std::remove_cv_t<UInt>,\
    \ bool>)\nUInt submask_low_bits(int bit_count) {\n    constexpr int digits = std::numeric_limits<UInt>::digits;\n\
    \    assert(0 <= bit_count && bit_count <= digits);\n    if (bit_count == digits)\
    \ return ~UInt(0);\n    return (UInt(1) << bit_count) - UInt(1);\n}\n\n}  // namespace\
    \ internal\n\ntemplate <std::unsigned_integral UInt, class F>\nrequires(!std::same_as<std::remove_cv_t<UInt>,\
    \ bool>)\nvoid for_each_submask(UInt mask, F f) {\n    UInt submask = mask;\n\
    \    while (true) {\n        f(submask);\n        if (submask == 0) break;\n \
    \       submask = (submask - 1) & mask;\n    }\n}\n\ntemplate <std::unsigned_integral\
    \ UInt, class F>\nrequires(!std::same_as<std::remove_cv_t<UInt>, bool>)\nvoid\
    \ for_each_nonzero_submask(UInt mask, F f) {\n    for (UInt submask = mask; submask\
    \ != 0; submask = (submask - 1) & mask) {\n        f(submask);\n    }\n}\n\ntemplate\
    \ <std::unsigned_integral UInt, class F>\nrequires(!std::same_as<std::remove_cv_t<UInt>,\
    \ bool>)\nvoid for_each_supermask(UInt mask, int bit_count, F f) {\n    const\
    \ UInt universe = internal::submask_low_bits<UInt>(bit_count);\n    assert((mask\
    \ & ~universe) == 0);\n    const UInt free_bits = universe ^ mask;\n    for_each_submask(free_bits,\
    \ [&](UInt added_bits) {\n        f(mask | added_bits);\n    });\n}\n\n}  // namespace\
    \ algo\n}  // namespace m1une\n\n\n#line 9 \"algo/enumeration/all.hpp\"\n\n\n\
    #line 1 \"algo/offline/all.hpp\"\n\n\n\n#line 1 \"algo/offline/cdq_divide_and_conquer.hpp\"\
    \n\n\n\n#line 5 \"algo/offline/cdq_divide_and_conquer.hpp\"\n\nnamespace m1une\
    \ {\nnamespace algo {\n\ntemplate <class SolveCross>\nvoid cdq_divide_and_conquer(int\
    \ left, int right, SolveCross solve_cross) {\n    assert(left <= right);\n\n \
    \   auto dfs = [&](auto& self, int l, int r) -> void {\n        if (r - l <= 1)\
    \ return;\n        const int middle = l + (r - l) / 2;\n        self(self, l,\
    \ middle);\n        self(self, middle, r);\n        solve_cross(l, middle, r);\n\
    \    };\n    dfs(dfs, left, right);\n}\n\ntemplate <class SolveCross>\nvoid cdq_divide_and_conquer(int\
    \ n, SolveCross solve_cross) {\n    assert(0 <= n);\n    cdq_divide_and_conquer(0,\
    \ n, solve_cross);\n}\n\n}  // namespace algo\n}  // namespace m1une\n\n\n#line\
    \ 1 \"algo/offline/mo.hpp\"\n\n\n\n#line 6 \"algo/offline/mo.hpp\"\n#include <cmath>\n\
    #include <numeric>\n#line 9 \"algo/offline/mo.hpp\"\n\nnamespace m1une {\nnamespace\
    \ algo {\n\n// Offline Mo's algorithm for half-open array ranges.\nstruct Mo {\n\
    \    struct Query {\n        int left;\n        int right;\n        int id;\n\
    \    };\n\n   private:\n    int _n;\n    std::vector<Query> _queries;\n\n   public:\n\
    \    Mo() : _n(0) {}\n\n    explicit Mo(int n) : _n(n) {\n        assert(0 <=\
    \ n);\n    }\n\n    int size() const {\n        return _n;\n    }\n\n    int query_count()\
    \ const {\n        return int(_queries.size());\n    }\n\n    bool empty() const\
    \ {\n        return _queries.empty();\n    }\n\n    const std::vector<Query>&\
    \ queries() const {\n        return _queries;\n    }\n\n    void reserve(int query_capacity)\
    \ {\n        assert(0 <= query_capacity);\n        _queries.reserve(query_capacity);\n\
    \    }\n\n    void clear() {\n        _queries.clear();\n    }\n\n    // Adds\
    \ [left, right) and returns its insertion-order ID.\n    int add_query(int left,\
    \ int right) {\n        assert(0 <= left && left <= right && right <= _n);\n \
    \       int id = query_count();\n        _queries.push_back(Query{left, right,\
    \ id});\n        return id;\n    }\n\n    // Returns query IDs in Mo order. A\
    \ non-positive block size selects one\n    // automatically.\n    std::vector<int>\
    \ order(int block_size = 0) const {\n        int query_size = query_count();\n\
    \        std::vector<int> result(query_size);\n        std::iota(result.begin(),\
    \ result.end(), 0);\n        if (query_size == 0) return result;\n\n        if\
    \ (block_size <= 0) {\n            block_size = std::max(1, int(_n / std::sqrt(static_cast<double>(query_size))));\n\
    \        }\n\n        std::sort(result.begin(), result.end(), [&](int first, int\
    \ second) {\n            const Query& a = _queries[first];\n            const\
    \ Query& b = _queries[second];\n            int first_block = a.left / block_size;\n\
    \            int second_block = b.left / block_size;\n            if (first_block\
    \ != second_block) {\n                return first_block < second_block;\n   \
    \         }\n            if (first_block & 1) return a.right > b.right;\n    \
    \        return a.right < b.right;\n        });\n        return result;\n    }\n\
    \n    // Maintains [left, right). Each movement callback receives the array index\n\
    \    // being inserted or erased. `answer(query_id)` stores or reports a result.\n\
    \    template <class AddLeft, class AddRight, class RemoveLeft, class RemoveRight,\
    \ class Answer>\n    void run(AddLeft add_left, AddRight add_right, RemoveLeft\
    \ remove_left, RemoveRight remove_right, Answer answer,\n             int block_size\
    \ = 0) const {\n        int left = 0;\n        int right = 0;\n        for (int\
    \ query_index : order(block_size)) {\n            const Query& query = _queries[query_index];\n\
    \            while (query.left < left) add_left(--left);\n            while (right\
    \ < query.right) add_right(right++);\n            while (left < query.left) remove_left(left++);\n\
    \            while (query.right < right) remove_right(--right);\n            answer(query.id);\n\
    \        }\n    }\n\n    // Convenience overload for statistics whose update is\
    \ independent of\n    // which side moves.\n    template <class Add, class Remove,\
    \ class Answer>\n    void run(Add add, Remove remove, Answer answer, int block_size\
    \ = 0) const {\n        run(add, add, remove, remove, answer, block_size);\n \
    \   }\n};\n\n}  // namespace algo\n}  // namespace m1une\n\n\n#line 1 \"algo/offline/mo_with_updates.hpp\"\
    \n\n\n\n#line 10 \"algo/offline/mo_with_updates.hpp\"\n\nnamespace m1une {\nnamespace\
    \ algo {\n\n// Offline Mo ordering in (left, right, update time). Array values\
    \ and the\n// before/after values of each point update are owned by the caller.\n\
    struct MoWithUpdates {\n    struct Query {\n        int left;\n        int right;\n\
    \        int time;\n        int id;\n    };\n\n   private:\n    int _n;\n    int\
    \ _update_count = 0;\n    std::vector<Query> _queries;\n\n   public:\n    MoWithUpdates()\
    \ : _n(0) {}\n\n    explicit MoWithUpdates(int n) : _n(n) { assert(0 <= n); }\n\
    \n    int size() const { return _n; }\n\n    int query_count() const { return\
    \ int(_queries.size()); }\n\n    int update_count() const { return _update_count;\
    \ }\n\n    bool empty() const { return _queries.empty(); }\n\n    const std::vector<Query>&\
    \ queries() const { return _queries; }\n\n    void reserve(int query_capacity)\
    \ {\n        assert(0 <= query_capacity);\n        _queries.reserve(query_capacity);\n\
    \    }\n\n    void clear() {\n        _queries.clear();\n        _update_count\
    \ = 0;\n    }\n\n    // Registers one update and returns its zero-based ID. Time\
    \ t means that\n    // updates [0, t) have been applied, including any no-op assignments.\n\
    \    int add_update() {\n        assert(_update_count < std::numeric_limits<int>::max());\n\
    \        return _update_count++;\n    }\n\n    int add_query(int left, int right)\
    \ { return add_query(left, right, _update_count); }\n\n    // Historical times\
    \ are allowed, but the updates must already be registered.\n    int add_query(int\
    \ left, int right, int time) {\n        assert(0 <= left && left <= right && right\
    \ <= _n);\n        assert(0 <= time && time <= _update_count);\n        assert(_queries.size()\
    \ < std::size_t(std::numeric_limits<int>::max()));\n        const int id = query_count();\n\
    \        _queries.push_back(Query{left, right, time, id});\n        return id;\n\
    \    }\n\n    std::vector<int> order(int block_size = 0) const {\n        const\
    \ int q = query_count();\n        if (q == 0) return {};\n        auto times =\
    \ std::minmax_element(_queries.begin(), _queries.end(),\n            [](const\
    \ Query& a, const Query& b) { return a.time < b.time; });\n        const int time_span\
    \ = times.second->time - times.first->time;\n        if (block_size <= 0) {\n\
    \            const double n = _n;\n            const double static_size = n /\
    \ std::sqrt(double(q));\n            const double dynamic_size = std::cbrt(n *\
    \ n * double(time_span) / double(q));\n            const double estimate = std::max(static_size,\
    \ dynamic_size);\n            block_size = int(std::clamp(estimate, 1.0, double(std::max(1,\
    \ _n))));\n        }\n\n        struct Entry {\n            int left_block;\n\
    \            int right_block;\n            int time;\n            int id;\n  \
    \      };\n        std::vector<Entry> entries;\n        entries.reserve(q);\n\
    \        for (const Query& query : _queries) {\n            entries.push_back(Entry{\n\
    \                query.left / block_size, query.right / block_size, query.time,\
    \ query.id});\n        }\n        std::sort(entries.begin(), entries.end(), [&](const\
    \ Entry& a, const Entry& b) {\n            if (a.left_block != b.left_block) return\
    \ a.left_block < b.left_block;\n            const bool reverse_right = (a.left_block\
    \ & 1) != 0;\n            if (time_span != 0) {\n                if (a.right_block\
    \ != b.right_block) {\n                    return reverse_right ? a.right_block\
    \ > b.right_block : a.right_block < b.right_block;\n                }\n      \
    \          if (a.time != b.time) {\n                    return ((a.left_block\
    \ ^ a.right_block) & 1) ? a.time > b.time : a.time < b.time;\n               \
    \ }\n            }\n            const int a_right = _queries[a.id].right;\n  \
    \          const int b_right = _queries[b.id].right;\n            if (a_right\
    \ != b_right) return reverse_right ? a_right > b_right : a_right < b_right;\n\
    \            return a.id < b.id;\n        });\n        std::vector<int> result;\n\
    \        result.reserve(q);\n        for (const Entry& entry : entries) result.push_back(entry.id);\n\
    \        return result;\n    }\n\n    // apply(id, left, right) moves time id\
    \ -> id + 1; undo(id, left, right)\n    // reverses that update. Both must update\
    \ the array even outside the active\n    // range, and must repair the maintained\
    \ answer when necessary inside it.\n    template <class AddLeft, class AddRight,\
    \ class RemoveLeft, class RemoveRight,\n              class Apply, class Undo,\
    \ class Answer>\n    void run(AddLeft add_left, AddRight add_right, RemoveLeft\
    \ remove_left, RemoveRight remove_right,\n             Apply apply, Undo undo,\
    \ Answer answer, int block_size = 0) const {\n        int left = 0;\n        int\
    \ right = 0;\n        int time = 0;\n        for (int query_index : order(block_size))\
    \ {\n            const Query& query = _queries[query_index];\n            while\
    \ (time < query.time) {\n                apply(time, left, right);\n         \
    \       ++time;\n            }\n            while (query.time < time) {\n    \
    \            --time;\n                undo(time, left, right);\n            }\n\
    \            while (query.left < left) add_left(--left);\n            while (right\
    \ < query.right) add_right(right++);\n            while (left < query.left) remove_left(left++);\n\
    \            while (query.right < right) remove_right(--right);\n            answer(query.id);\n\
    \        }\n    }\n\n    template <class Add, class Remove, class Apply, class\
    \ Undo, class Answer>\n    void run(Add add, Remove remove, Apply apply, Undo\
    \ undo, Answer answer,\n             int block_size = 0) const {\n        run(add,\
    \ add, remove, remove, apply, undo, answer, block_size);\n    }\n};\n\n}  // namespace\
    \ algo\n}  // namespace m1une\n\n\n#line 1 \"algo/offline/parallel_binary_search.hpp\"\
    \n\n\n\n#line 9 \"algo/offline/parallel_binary_search.hpp\"\n\nnamespace m1une\
    \ {\nnamespace algo {\n\ntemplate <class Apply, class Check, class Reset>\nstd::vector<int>\
    \ parallel_binary_search(\n    int query_count,\n    int event_count,\n    Apply\
    \ apply,\n    Check check,\n    Reset reset\n) {\n    assert(0 <= query_count);\n\
    \    assert(0 <= event_count && event_count < std::numeric_limits<int>::max());\n\
    \    if (query_count == 0) return {};\n\n    std::vector<int> low(query_count,\
    \ -1);\n    std::vector<int> high(query_count, event_count + 1);\n    std::vector<int>\
    \ head(event_count + 1, -1), next(query_count);\n\n    while (true) {\n      \
    \  int last = -1;\n        // Link in reverse so checks at the same prefix keep\
    \ query order.\n        for (int query = query_count - 1; query >= 0; --query)\
    \ {\n            if (low[query] + 1 == high[query]) continue;\n            const\
    \ int middle = std::midpoint(low[query], high[query]);\n            next[query]\
    \ = head[middle];\n            head[middle] = query;\n            last = std::max(last,\
    \ middle);\n        }\n        if (last < 0) break;\n\n        reset();\n    \
    \    for (int middle = 0; middle <= last; ++middle) {\n            if (middle\
    \ > 0) apply(middle - 1);\n            for (int query = head[middle]; query !=\
    \ -1; query = next[query]) {\n                if (check(query)) high[query] =\
    \ middle;\n                else low[query] = middle;\n            }\n        \
    \    head[middle] = -1;\n        }\n    }\n\n    return high;\n}\n\n}  // namespace\
    \ algo\n}  // namespace m1une\n\n\n#line 1 \"algo/offline/stride_additions.hpp\"\
    \n\n\n\n#line 10 \"algo/offline/stride_additions.hpp\"\n\nnamespace m1une::algo\
    \ {\n\ntemplate <class T>\nstruct StrideAddition {\n    int left, right, step;\n\
    \    T value;\n};\n\n// Add value at left, left + step, ... strictly before right.\n\
    template <class T>\nstd::vector<T> stride_additions(int n, const std::vector<StrideAddition<T>>&\
    \ updates) {\n    assert(n >= 0 && updates.size() <= std::size_t(std::numeric_limits<int>::max()));\n\
    \    int limit = std::min(n, int(std::ceil(std::sqrt(updates.size()))));\n   \
    \ std::vector<std::vector<int>> groups(limit + 1);\n    std::vector<long long>\
    \ visits(limit + 1);\n    // A cancellation can negate the minimum signed value.\
    \ Accumulate modulo\n    // the word size for built-in integers, including at\
    \ the last update.\n    using Cell = typename std::conditional_t<std::is_integral_v<T>\
    \ && std::is_signed_v<T>,\n                                              std::make_unsigned<T>,\
    \ std::type_identity<T>>::type;\n    std::vector<T> result(n);\n    std::vector<Cell>\
    \ diff;\n    auto direct = [&](const StrideAddition<T>& u) {\n        for (long\
    \ long i = u.left; i < u.right; i += u.step) result[i] += Cell(u.value);\n   \
    \ };\n    for (int i = 0; i < int(updates.size()); ++i) {\n        const auto&\
    \ u = updates[i];\n        assert(0 <= u.left && u.left <= u.right && u.right\
    \ <= n && u.step > 0);\n        if (u.left == u.right) continue;\n        if (u.step\
    \ > limit) {\n            direct(u);\n        } else {\n            groups[u.step].push_back(i);\n\
    \            visits[u.step] += 1 + (u.right - u.left - 1) / u.step;\n        }\n\
    \    }\n    for (int d = 1; d <= limit; ++d) {\n        if (visits[d] <= n) {\n\
    \            for (int i : groups[d]) direct(updates[i]);\n            continue;\n\
    \        }\n        diff.assign(n, Cell{});\n        for (int i : groups[d]) {\n\
    \            const auto& u = updates[i];\n            diff[u.left] += u.value;\n\
    \            // Cancel at the first index in this progression outside the range.\n\
    \            long long stop = u.left + (1LL + (u.right - u.left - 1) / d) * d;\n\
    \            if (stop < n) diff[stop] -= u.value;\n        }\n        for (int\
    \ i = 0; i < d; ++i) result[i] += diff[i];\n        for (int i = d; i < n; ++i)\
    \ {\n            diff[i] += diff[i - d];\n            result[i] += diff[i];\n\
    \        }\n    }\n    return result;\n}\n\n}  // namespace m1une::algo\n\n\n\
    #line 9 \"algo/offline/all.hpp\"\n\n\n#line 1 \"algo/search/all.hpp\"\n\n\n\n\
    #line 1 \"algo/search/bisect.hpp\"\n\n\n\n#line 5 \"algo/search/bisect.hpp\"\n\
    \nnamespace m1une {\nnamespace algo {\n\ntemplate <typename F>\nlong long first_true(long\
    \ long ng, long long ok, F pred) {\n    auto distance = [](long long a, long long\
    \ b) {\n        return a > b ? static_cast<__int128_t>(a) - b : static_cast<__int128_t>(b)\
    \ - a;\n    };\n    while (distance(ng, ok) > 1) {\n        long long mid = std::midpoint(ng,\
    \ ok);\n        if (pred(mid)) {\n            ok = mid;\n        } else {\n  \
    \          ng = mid;\n        }\n    }\n    return ok;\n}\n\ntemplate <typename\
    \ F>\nlong long last_true(long long ok, long long ng, F pred) {\n    auto distance\
    \ = [](long long a, long long b) {\n        return a > b ? static_cast<__int128_t>(a)\
    \ - b : static_cast<__int128_t>(b) - a;\n    };\n    while (distance(ok, ng) >\
    \ 1) {\n        long long mid = std::midpoint(ok, ng);\n        if (pred(mid))\
    \ {\n            ok = mid;\n        } else {\n            ng = mid;\n        }\n\
    \    }\n    return ok;\n}\n\ntemplate <typename F>\ndouble real_first_true(double\
    \ ng, double ok, F pred, int iterations = 80) {\n    for (int i = 0; i < iterations;\
    \ ++i) {\n        const double mid = std::midpoint(ng, ok);\n        if (mid ==\
    \ ng || mid == ok) break;\n        if (pred(mid)) {\n            ok = mid;\n \
    \       } else {\n            ng = mid;\n        }\n    }\n    return ok;\n}\n\
    \n}  // namespace algo\n}  // namespace m1une\n\n\n#line 1 \"algo/search/golden_section_search.hpp\"\
    \n\n\n\n#line 11 \"algo/search/golden_section_search.hpp\"\n\nnamespace m1une\
    \ {\nnamespace algo {\n\nnamespace detail {\n\ntemplate <std::integral Int, class\
    \ F, class Compare>\nInt integer_golden_section_search(Int left, Int right, F\
    \ f, Compare comp) {\n    assert(left < right);\n\n    using UInt = std::make_unsigned_t<Int>;\n\
    \    using Uint128 = unsigned __int128;\n    const Uint128 n = UInt(UInt(right)\
    \ - UInt(left));\n\n    auto add_offset = [left](Uint128 offset) -> Int {\n  \
    \      if constexpr (std::signed_integral<Int>) {\n            if (left < 0) {\n\
    \                const Uint128 negative_count = static_cast<Uint128>(-(left +\
    \ 1)) + 1;\n                if (offset < negative_count) {\n                 \
    \   return static_cast<Int>(left + static_cast<Int>(offset));\n              \
    \  }\n                return static_cast<Int>(offset - negative_count);\n    \
    \        }\n        }\n        return static_cast<Int>(left + static_cast<Int>(offset));\n\
    \    };\n\n    using Value = std::decay_t<decltype(f(left))>;\n    struct Evaluated\
    \ {\n        Uint128 pos;\n        const Value* value;\n    };\n\n    Uint128\
    \ fib0 = 1;\n    Uint128 fib1 = 1;\n    Uint128 fib2 = 2;\n    int k = 2;\n  \
    \  while (fib2 < n) {\n        fib0 = fib1;\n        fib1 = fib2;\n        fib2\
    \ = fib0 + fib1;\n        // A padded Fibonacci interval can exceed even 128 bits.\n\
    \        if (fib2 < fib1) break;\n        ++k;\n    }\n\n    std::vector<std::pair<Uint128,\
    \ Value>> cache;\n    cache.reserve(fib2 < n ? 256 : static_cast<unsigned>(k)\
    \ + 4);\n\n    auto find_cached = [&](Uint128 pos) -> const Value* {\n       \
    \ for (const auto& [cached_pos, value] : cache) {\n            if (cached_pos\
    \ == pos) return &value;\n        }\n        return nullptr;\n    };\n\n    auto\
    \ advance_fibonacci = [&]() {\n        const Uint128 old0 = fib0;\n        const\
    \ Uint128 old1 = fib1;\n        fib0 = old1 - old0;\n        fib1 = old0;\n  \
    \      fib2 = old1;\n        --k;\n    };\n\n    auto eval = [&](Uint128 pos)\
    \ -> Evaluated {\n        if (pos >= n) return Evaluated{pos, nullptr};\n    \
    \    if (const Value* value = find_cached(pos)) return Evaluated{pos, value};\n\
    \        cache.emplace_back(pos, f(add_offset(pos)));\n        return Evaluated{pos,\
    \ &cache.back().second};\n    };\n\n    auto get_value = [&](Uint128 pos) -> const\
    \ Value& {\n        if (const Value* value = find_cached(pos)) return *value;\n\
    \        cache.emplace_back(pos, f(add_offset(pos)));\n        return cache.back().second;\n\
    \    };\n\n    if (fib2 < n) {\n        // Only possible for a nearly full-width\
    \ 128-bit interval.\n        Uint128 lo = 0, hi = n - 1;\n        while (lo <\
    \ hi) {\n            const Uint128 mid = lo + (hi - lo) / 2;\n            if (comp(get_value(mid\
    \ + 1), get_value(mid))) lo = mid + 1;\n            else hi = mid;\n        }\n\
    \        return add_offset(lo);\n    }\n\n    auto scan = [&](Uint128 scan_left,\
    \ Uint128 scan_right) -> Int {\n        Int best = add_offset(scan_left);\n  \
    \      const Value* best_value = &get_value(scan_left);\n        for (Uint128\
    \ pos = scan_left + 1; pos <= scan_right; ++pos) {\n            Int x = add_offset(pos);\n\
    \            const Value& value = get_value(pos);\n            if (comp(value,\
    \ *best_value)) {\n                best = x;\n                best_value = &value;\n\
    \            }\n        }\n        return best;\n    };\n\n    if (n <= 3) return\
    \ scan(0, n - 1);\n\n    auto better = [&](const Evaluated& a, const Evaluated&\
    \ b) -> bool {\n        if ((a.value != nullptr) != (b.value != nullptr)) return\
    \ a.value != nullptr;\n        if (a.value == nullptr) return false;\n       \
    \ return comp(*a.value, *b.value);\n    };\n\n    Uint128 left_pos = 0;\n    Uint128\
    \ right_pos = fib2 - 1;\n    Uint128 x1 = left_pos + fib0 - 1;\n    Uint128 x2\
    \ = left_pos + fib1 - 1;\n    Evaluated y1 = eval(x1);\n    Evaluated y2 = eval(x2);\n\
    \n    while (k > 2) {\n        if (better(y2, y1)) {\n            left_pos = x1\
    \ + 1;\n            x1 = x2;\n            y1 = y2;\n            advance_fibonacci();\n\
    \            if (k == 2) break;\n            x2 = left_pos + fib1 - 1;\n     \
    \       y2 = eval(x2);\n        } else {\n            right_pos = x2;\n      \
    \      x2 = x1;\n            y2 = y1;\n            advance_fibonacci();\n    \
    \        if (k == 2) break;\n            x1 = left_pos + fib0 - 1;\n         \
    \   y1 = eval(x1);\n        }\n    }\n\n    const Uint128 last_valid = n - 1;\n\
    \    if (right_pos > last_valid) right_pos = last_valid;\n    assert(left_pos\
    \ <= right_pos);\n    return scan(left_pos, right_pos);\n}\n\n}  // namespace\
    \ detail\n\ntemplate <std::integral Int, class F>\nInt golden_section_search_argmin(Int\
    \ left, Int right, F f) {\n    return detail::integer_golden_section_search(left,\
    \ right, f, [](const auto& a, const auto& b) { return a < b; });\n}\n\ntemplate\
    \ <std::integral Int, class F>\nInt golden_section_search_argmax(Int left, Int\
    \ right, F f) {\n    return detail::integer_golden_section_search(left, right,\
    \ f, [](const auto& a, const auto& b) { return b < a; });\n}\n\ntemplate <class\
    \ F>\ndouble golden_section_search_argmin(double left, double right, F f, int\
    \ iterations = 100) {\n    assert(left <= right);\n    assert(0 <= iterations);\n\
    \    if (left == right || iterations == 0) return std::midpoint(left, right);\n\
    \n    constexpr double inv_phi = 0.6180339887498948482045868343656381177203;\n\
    \    double x1 = std::lerp(right, left, inv_phi);\n    double x2 = std::lerp(left,\
    \ right, inv_phi);\n    auto y1 = f(x1);\n    auto y2 = f(x2);\n\n    for (int\
    \ i = 1; i < iterations; ++i) {\n        if (y2 < y1) {\n            left = x1;\n\
    \            x1 = x2;\n            y1 = std::move(y2);\n            x2 = std::lerp(left,\
    \ right, inv_phi);\n            y2 = f(x2);\n        } else {\n            right\
    \ = x2;\n            x2 = x1;\n            y2 = std::move(y1);\n            x1\
    \ = std::lerp(right, left, inv_phi);\n            y1 = f(x1);\n        }\n   \
    \ }\n\n    if (y2 < y1) {\n        left = x1;\n    } else {\n        right = x2;\n\
    \    }\n    return std::midpoint(left, right);\n}\n\ntemplate <class F>\ndouble\
    \ golden_section_search_argmax(double left, double right, F f, int iterations\
    \ = 100) {\n    assert(left <= right);\n    assert(0 <= iterations);\n    if (left\
    \ == right || iterations == 0) return std::midpoint(left, right);\n\n    constexpr\
    \ double inv_phi = 0.6180339887498948482045868343656381177203;\n    double x1\
    \ = std::lerp(right, left, inv_phi);\n    double x2 = std::lerp(left, right, inv_phi);\n\
    \    auto y1 = f(x1);\n    auto y2 = f(x2);\n\n    for (int i = 1; i < iterations;\
    \ ++i) {\n        if (y1 < y2) {\n            left = x1;\n            x1 = x2;\n\
    \            y1 = std::move(y2);\n            x2 = std::lerp(left, right, inv_phi);\n\
    \            y2 = f(x2);\n        } else {\n            right = x2;\n        \
    \    x2 = x1;\n            y2 = std::move(y1);\n            x1 = std::lerp(right,\
    \ left, inv_phi);\n            y1 = f(x1);\n        }\n    }\n\n    if (y1 < y2)\
    \ {\n        left = x1;\n    } else {\n        right = x2;\n    }\n    return\
    \ std::midpoint(left, right);\n}\n\n}  // namespace algo\n}  // namespace m1une\n\
    \n\n#line 1 \"algo/search/ternary_search.hpp\"\n\n\n\n#line 9 \"algo/search/ternary_search.hpp\"\
    \n\nnamespace m1une {\nnamespace algo {\n\ntemplate <std::integral Int, class\
    \ F>\nInt ternary_search_argmin(Int left, Int right, F f) {\n    assert(left <\
    \ right);\n    using UInt = std::make_unsigned_t<Int>;\n    while (true) {\n \
    \       const UInt width = UInt(UInt(right) - UInt(left));\n        if (width\
    \ <= 3) break;\n        const Int third = Int(width / 3);\n        const Int middle_left\
    \ = left + third;\n        const Int middle_right = right - third;\n        if\
    \ (f(middle_right) < f(middle_left)) {\n            left = middle_left + 1;\n\
    \        } else {\n            right = middle_right;\n        }\n    }\n\n   \
    \ Int best = left;\n    auto best_value = f(best);\n    for (Int x = left + 1;\
    \ x < right; ++x) {\n        auto value = f(x);\n        if (value < best_value)\
    \ {\n            best = x;\n            best_value = value;\n        }\n    }\n\
    \    return best;\n}\n\ntemplate <std::integral Int, class F>\nInt ternary_search_argmax(Int\
    \ left, Int right, F f) {\n    assert(left < right);\n    using UInt = std::make_unsigned_t<Int>;\n\
    \    while (true) {\n        const UInt width = UInt(UInt(right) - UInt(left));\n\
    \        if (width <= 3) break;\n        const Int third = Int(width / 3);\n \
    \       const Int middle_left = left + third;\n        const Int middle_right\
    \ = right - third;\n        if (f(middle_left) < f(middle_right)) {\n        \
    \    left = middle_left + 1;\n        } else {\n            right = middle_right;\n\
    \        }\n    }\n\n    Int best = left;\n    auto best_value = f(best);\n  \
    \  for (Int x = left + 1; x < right; ++x) {\n        auto value = f(x);\n    \
    \    if (best_value < value) {\n            best = x;\n            best_value\
    \ = value;\n        }\n    }\n    return best;\n}\n\ntemplate <class F>\ndouble\
    \ real_ternary_search_argmin(double left, double right, F f, int iterations =\
    \ 100) {\n    assert(left <= right);\n    assert(0 <= iterations);\n    for (int\
    \ i = 0; i < iterations; ++i) {\n        const double middle_left = std::lerp(left,\
    \ right, 1.0 / 3.0);\n        const double middle_right = std::lerp(right, left,\
    \ 1.0 / 3.0);\n        if (f(middle_right) < f(middle_left)) {\n            left\
    \ = middle_left;\n        } else {\n            right = middle_right;\n      \
    \  }\n    }\n    return std::midpoint(left, right);\n}\n\ntemplate <class F>\n\
    double real_ternary_search_argmax(double left, double right, F f, int iterations\
    \ = 100) {\n    assert(left <= right);\n    assert(0 <= iterations);\n    for\
    \ (int i = 0; i < iterations; ++i) {\n        const double middle_left = std::lerp(left,\
    \ right, 1.0 / 3.0);\n        const double middle_right = std::lerp(right, left,\
    \ 1.0 / 3.0);\n        if (f(middle_left) < f(middle_right)) {\n            left\
    \ = middle_left;\n        } else {\n            right = middle_right;\n      \
    \  }\n    }\n    return std::midpoint(left, right);\n}\n\n}  // namespace algo\n\
    }  // namespace m1une\n\n\n#line 7 \"algo/search/all.hpp\"\n\n\n#line 1 \"algo/sequence/all.hpp\"\
    \n\n\n\n#line 1 \"algo/sequence/distinct_subarray.hpp\"\n\n\n\n#line 5 \"algo/sequence/distinct_subarray.hpp\"\
    \n#include <array>\n#line 11 \"algo/sequence/distinct_subarray.hpp\"\n\nnamespace\
    \ m1une::algo {\n\nnamespace detail {\n\n// Fold each repeated key's boundary\
    \ into the running limit in scan order.\ntemplate <bool Start, class Position>\n\
    std::vector<int> scan_distinct_limits(int n, Position position) {\n    std::vector<int>\
    \ limit(n + 1, Start ? 0 : n);\n    if constexpr (Start) {\n        for (int i\
    \ = 0; i < n; ++i) {\n            int& last = position(i);\n            limit[i\
    \ + 1] = std::max(limit[i], last);\n            last = i + 1;\n        }\n   \
    \ } else {\n        for (int i = n; i-- > 0;) {\n            int& next = position(i);\n\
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
    \n#include <iterator>\n#line 8 \"algo/sequence/inversion_count.hpp\"\n\nnamespace\
    \ m1une {\nnamespace algo {\n\n// Returns the number of pairs (i, j) with i <\
    \ j and a[i] > a[j].\n// The vector is taken by value because merge sort rearranges\
    \ it.\ntemplate <typename T>\nlong long inversion_count(std::vector<T> a) {\n\
    \    if (std::is_sorted(a.begin(), a.end())) return 0;\n    const int n = int(a.size());\n\
    \    std::vector<T> temp;\n    temp.reserve(n / 2);\n\n    auto merge_sort = [&](auto&\
    \ self, int l, int r) -> long long {\n        if (r - l <= 16) {\n           \
    \ long long inv = 0;\n            for (int i = l + 1; i < r; ++i) {\n        \
    \        if (!(a[i] < a[i - 1])) continue;\n                T value = std::move(a[i]);\n\
    \                int j = i;\n                do {\n                    a[j] =\
    \ std::move(a[j - 1]);\n                    --j;\n                } while (j >\
    \ l && value < a[j - 1]);\n                a[j] = std::move(value);\n        \
    \        inv += i - j;\n            }\n            return inv;\n        }\n\n\
    \        const int m = l + (r - l) / 2;\n        long long inv = self(self, l,\
    \ m) + self(self, m, r);\n        if (!(a[m] < a[m - 1])) return inv;\n\n    \
    \    // While the left half has unread elements, k < j. When it runs\n       \
    \ // out, k == j and the remaining right suffix is already in place.\n       \
    \ temp.assign(std::make_move_iterator(a.begin() + l),\n                    std::make_move_iterator(a.begin()\
    \ + m));\n        int i = 0, j = m, k = l;\n        while (i < m - l && j < r)\
    \ {\n            if (a[j] < temp[i]) {\n                a[k++] = std::move(a[j++]);\n\
    \                inv += m - l - i;\n            } else {\n                a[k++]\
    \ = std::move(temp[i++]);\n            }\n        }\n        std::move(temp.begin()\
    \ + i, temp.end(), a.begin() + k);\n        return inv;\n    };\n\n    return\
    \ merge_sort(merge_sort, 0, n);\n}\n\n}  // namespace algo\n}  // namespace m1une\n\
    \n\n#line 1 \"algo/sequence/lis.hpp\"\n\n\n\n#line 7 \"algo/sequence/lis.hpp\"\
    \n\nnamespace m1une {\nnamespace algo {\n\nnamespace lis_detail {\n\n// Traverse\
    \ in either direction. Reversing both the order of indices and\n// the comparison\
    \ yields lengths starting at each position without negation.\ntemplate <bool Reverse,\
    \ bool Restore, class T>\nstd::vector<int> scan(const std::vector<T>& a, bool\
    \ strict) {\n    const int n = int(a.size());\n    std::vector<int> tails, data(n);\n\
    \    // In restoration mode tails becomes the output. Keep its capacity\n    //\
    \ proportional to the LIS length even for a long decreasing input.\n    if constexpr\
    \ (!Restore) tails.reserve(n);\n    auto less = [&](int i, int j) {\n        if\
    \ constexpr (Reverse) return a[j] < a[i];\n        else return a[i] < a[j];\n\
    \    };\n    for (int step = 0; step < n; ++step) {\n        const int i = Reverse\
    \ ? n - 1 - step : step;\n        auto it = strict ? std::lower_bound(tails.begin(),\
    \ tails.end(), i, less)\n                         : std::upper_bound(tails.begin(),\
    \ tails.end(), i, less);\n        const int k = int(it - tails.begin());\n   \
    \     if constexpr (Restore) data[i] = k ? tails[k - 1] : -1;\n        else data[i]\
    \ = k + 1;\n        if (it == tails.end()) tails.push_back(i);\n        else *it\
    \ = i;\n    }\n    if constexpr (!Restore) return data;\n    if (tails.empty())\
    \ return {};\n    int i = tails.back();\n    for (int k = int(tails.size()) -\
    \ 1; k >= 0; --k) {\n        tails[k] = i;\n        i = data[i];\n    }\n    return\
    \ tails;\n}\n\n}  // namespace lis_detail\n\n// Returns zero-based indices. Set\
    \ strict=false to allow equal neighbors.\ntemplate <class T>\nstd::vector<int>\
    \ lis(const std::vector<T>& a, bool strict = true) {\n    return lis_detail::scan<false,\
    \ true>(a, strict);\n}\n\ntemplate <class T>\nstd::vector<int> lis_dp(const std::vector<T>&\
    \ a, bool strict = true) {\n    return lis_detail::scan<false, false>(a, strict);\n\
    }\n\nstruct LisInfo {\n    int length = 0;\n    std::vector<int> ending, starting;\n\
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
    \ 1 \"algo/sequence/merge_intervals.hpp\"\n\n\n\n#line 9 \"algo/sequence/merge_intervals.hpp\"\
    \n\nnamespace m1une {\nnamespace algo {\n\n// Returns the union of half-open intervals\
    \ as sorted, disjoint intervals.\ntemplate <typename T>\nstd::vector<std::pair<T,\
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
    algo/sequence/mex.hpp\"\n\n\n\n#line 9 \"algo/sequence/mex.hpp\"\n\nnamespace\
    \ m1une {\nnamespace algo {\n\n// Returns the smallest nonnegative integer absent\
    \ from values.\ntemplate <class T>\nint mex(const std::vector<T>& values) {\n\
    \    static_assert(\n        std::is_integral_v<T> && sizeof(T) <= sizeof(std::uintmax_t),\n\
    \        \"mex requires standard integral values\"\n    );\n    assert(values.size()\
    \ <= static_cast<std::size_t>(std::numeric_limits<int>::max()));\n    const int\
    \ n = int(values.size());\n    std::vector<unsigned char> present(n, 0);\n   \
    \ for (T value : values) {\n        if constexpr (std::is_signed_v<T>) {\n   \
    \         if (value < 0) continue;\n        }\n        if (static_cast<std::uintmax_t>(value)\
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
    \n#include <initializer_list>\n#line 9 \"utilities/compressor.hpp\"\n#include\
    \ <stdexcept>\n#line 12 \"utilities/compressor.hpp\"\n\nnamespace m1une {\nnamespace\
    \ utilities {\n\ntemplate <typename T, class Compare = std::less<T>>\nstruct Compressor\
    \ {\n   private:\n    std::vector<T> _values;\n    [[no_unique_address]] Compare\
    \ _compare;\n    bool _built = true;\n\n   public:\n    Compressor() = default;\n\
    \n    explicit Compressor(Compare compare) : _compare(std::move(compare)) {}\n\
    \n    explicit Compressor(std::vector<T> values, Compare compare = Compare{})\n\
    \        : _values(std::move(values)), _compare(std::move(compare)) {\n      \
    \  build();\n    }\n\n    Compressor(std::initializer_list<T> values, Compare\
    \ compare = Compare{})\n        : _values(values), _compare(std::move(compare))\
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
    \ algo\n}  // namespace m1une\n\n\n#line 18 \"algo/sequence/all.hpp\"\n\n\n#line\
    \ 9 \"algo/all.hpp\"\n\n\n"
  code: '#ifndef M1UNE_ALGO_ALL_HPP

    #define M1UNE_ALGO_ALL_HPP 1


    #include "dp/all.hpp"

    #include "enumeration/all.hpp"

    #include "offline/all.hpp"

    #include "search/all.hpp"

    #include "sequence/all.hpp"


    #endif  // M1UNE_ALGO_ALL_HPP

    '
  dependsOn:
  - algo/dp/all.hpp
  - algo/dp/knapsack.hpp
  - utilities/detail/bit_shift.hpp
  - algo/dp/knuth_optimization.hpp
  - algo/dp/subset_sum.hpp
  - algo/enumeration/all.hpp
  - algo/enumeration/combination.hpp
  - algo/enumeration/gray_code.hpp
  - algo/enumeration/permutation_lexicographical_order.hpp
  - algo/enumeration/segtree_range.hpp
  - algo/enumeration/submask.hpp
  - algo/offline/all.hpp
  - algo/offline/cdq_divide_and_conquer.hpp
  - algo/offline/mo.hpp
  - algo/offline/mo_with_updates.hpp
  - algo/offline/parallel_binary_search.hpp
  - algo/offline/stride_additions.hpp
  - algo/search/all.hpp
  - algo/search/bisect.hpp
  - algo/search/golden_section_search.hpp
  - algo/search/ternary_search.hpp
  - algo/sequence/all.hpp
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
  path: algo/all.hpp
  requiredBy: []
  timestamp: '2026-12-24 23:54:53+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: algo/all.hpp
layout: document
title: Algorithms All
---

## Overview

`algo/all.hpp` includes one-shot, domain-neutral algorithms. The public
namespace is `m1une::algo`; subdirectories are only browsing categories.

The [DP optimization guide](https://m1une.github.io/m1une_library/algo/dp/all.hpp#choosing-a-dp-optimization)
compares interval DP, line queries and Monge transitions across `algo/dp/`
and `convex/`.

DP results such as [`SubsetSum`](https://m1une.github.io/m1une_library/algo/dp/subset_sum.hpp)
expose the computed table and support solution recovery. General-purpose
range query structures such as cumulative sums live in `ds/range_query/`.

## Included Headers

| Header | Contents |
| --- | --- |
| [`algo/sequence/all.hpp`](https://m1une.github.io/m1une_library/algo/sequence/all.hpp) | Sequence and array algorithms such as LIS, inversion count, non-adjacent selection, run-length encoding, and meet-in-the-middle subset sum. |
| [`algo/search/all.hpp`](https://m1une.github.io/m1une_library/algo/search/all.hpp) | Search-over-answer and unimodal optimization helpers. |
| [`algo/offline/all.hpp`](https://m1une.github.io/m1une_library/algo/offline/all.hpp) | Mo with or without point updates, stride additions, CDQ divide-and-conquer and parallel binary search. |
| [`algo/enumeration/all.hpp`](https://m1une.github.io/m1une_library/algo/enumeration/all.hpp) | Combinatorial traversal helpers such as Gray-code enumeration. |
| [`algo/dp/all.hpp`](https://m1une.github.io/m1une_library/algo/dp/all.hpp) | Knapsack, prefix subset sum, and Knuth optimization. |
