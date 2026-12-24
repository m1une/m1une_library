---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: algo/dp/knapsack.hpp
    title: Knapsack Helpers
  - icon: ':heavy_check_mark:'
    path: algo/dp/knuth_optimization.hpp
    title: Knuth Optimization
  - icon: ':heavy_check_mark:'
    path: algo/dp/subset_sum.hpp
    title: Integer Subset Sum
  - icon: ':heavy_check_mark:'
    path: utilities/detail/bit_shift.hpp
    title: utilities/detail/bit_shift.hpp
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
  bundledCode: "#line 1 \"algo/dp/all.hpp\"\n\n\n\n#line 1 \"algo/dp/knapsack.hpp\"\
    \n\n\n\n#include <algorithm>\n#include <bit>\n#include <cassert>\n#include <cstddef>\n\
    #include <deque>\n#include <limits>\n#include <optional>\n#include <type_traits>\n\
    #include <utility>\n#include <vector>\n\n#line 1 \"utilities/detail/bit_shift.hpp\"\
    \n\n\n\n#line 10 \"utilities/detail/bit_shift.hpp\"\n\nnamespace m1une {\nnamespace\
    \ utilities {\nnamespace detail {\n\n// Shift packed unsigned words in place.\
    \ The caller masks the last word.\n// An optional callback observes only newly\
    \ set bits of an OR shift.\ntemplate <bool Merge, class Word, class OnNew = std::nullptr_t>\n\
    void shift_left_blocks(std::vector<Word>& blocks, int k, OnNew on_new = nullptr)\
    \ {\n    constexpr int width = std::numeric_limits<Word>::digits;\n    assert(k\
    \ >= 0);\n    const std::size_t offset = k / width;\n    const int shift = k %\
    \ width;\n    assert(offset <= blocks.size());\n    // Descending writes preserve\
    \ every source, including when offset == 0.\n    for (std::size_t i = blocks.size();\
    \ i > offset;) {\n        const std::size_t src = --i - offset;\n        Word\
    \ value = blocks[src] << shift;\n        if (shift && src) value |= blocks[src\
    \ - 1] >> (width - shift);\n        if constexpr (Merge) {\n            if constexpr\
    \ (!std::is_same_v<OnNew, std::nullptr_t>) {\n                const Word fresh\
    \ = value & ~blocks[i];\n                if (fresh) on_new(i, fresh);\n      \
    \      }\n            blocks[i] |= value;\n        } else {\n            blocks[i]\
    \ = value;\n        }\n    }\n    if constexpr (!Merge) std::fill_n(blocks.begin(),\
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
    \n\n"
  code: '#ifndef M1UNE_ALGO_DP_ALL_HPP

    #define M1UNE_ALGO_DP_ALL_HPP 1


    #include "knapsack.hpp"

    #include "knuth_optimization.hpp"

    #include "subset_sum.hpp"


    #endif  // M1UNE_ALGO_DP_ALL_HPP

    '
  dependsOn:
  - algo/dp/knapsack.hpp
  - utilities/detail/bit_shift.hpp
  - algo/dp/knuth_optimization.hpp
  - algo/dp/subset_sum.hpp
  isVerificationFile: false
  path: algo/dp/all.hpp
  requiredBy:
  - algo/all.hpp
  timestamp: '2026-12-24 15:15:53+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: algo/dp/all.hpp
layout: document
title: DP Algorithms All
---

## Overview

`algo/dp/all.hpp` includes domain-neutral dynamic-programming helpers. The
public namespace is `m1une::algo`.

Convex DP optimizations live under `convex/`.

## Choosing a DP Optimization

First check whether every candidate on the right-hand side is already
known. A completed previous layer permits a different evaluation order
from a recurrence that reads its own earlier states.

Let $N$ count states, $H$ targets, $W$ sources and $U$ integer coordinates
in a line-query domain. Assume constant-time cost evaluation. Include the
linked `convex/` headers separately.

### Affine transitions

For $d_j=\min_{i<j}(a_i x_j+b_i)$, query before inserting line $j$.
The intercept may depend on $d_i$ as soon as that value is final.
Both line containers use signed integral inputs.

| Condition | Use | Time |
| --- | --- | --- |
| Slopes arrive in nondecreasing order, queries in any order | [`MinConvexHullTrick`](https://m1une.github.io/m1une_library/convex/convex_hull_trick.hpp) | Amortized $O(1)$ insertion, $O(\log N)$ query |
| Arbitrary slopes on a bounded integer domain | [`MinLiChaoTree`](https://m1une.github.io/m1une_library/convex/li_chao_tree.hpp) | $O(\log U)$ per insertion or query |
| Each line is valid only for $l\le x<r$ | [`MinLiChaoTree::add_segment`](https://m1une.github.io/m1une_library/convex/li_chao_tree.hpp) | $O(\log^2 U)$ insertion, $O(\log U)$ query |

For example, expanding $d_i+(x_j-x_i)^2$ gives slope $-2x_i$ and
intercept $d_i+x_i^2$, with $x_j^2$ added after the query. If $x_i$ is
increasing, insert slope $2x_i$ and query at $-x_j$ to satisfy the
nondecreasing-slope requirement.

### Structured costs

| Recurrence | Required structure | Use | Time |
| --- | --- | --- | --- |
| $g_j=\min_i(f_i+C(i,j))$ | Previous layer fixed, leftmost minimizing indices nondecreasing | [`monotone_transition`](https://m1une.github.io/m1une_library/convex/monge_transition.hpp) | $O(H+W\log H)$ |
| Same layer transition | Previous layer fixed, Monge cost matrix | [`monge_transition`](https://m1une.github.io/m1une_library/convex/monge_transition.hpp) | $O(H+W)$ |
| $d_j=\min_{i\le j-D}(d_i+C(i,j))$ | Forward Monge recurrence from $d_0=0$, minimum step $D\ge 1$ | [`monge_shortest_path`](https://m1une.github.io/m1une_library/convex/monge_shortest_path.hpp) | $O(N)$ |
| $d_{l,r}=w(l,r)+\min_{l<k<r}(d_{l,k}+d_{k,r})$ | Leftmost splits satisfy Knuth monotonicity | [`knuth_optimization`](https://m1une.github.io/m1une_library/algo/dp/knuth_optimization.hpp) | $O(N^2)$ |
| $c_k=\min_{i+j=k}(a_i+b_j)$ | Second sequence is discrete convex | [`min_plus_convolution_convex`](https://m1une.github.io/m1une_library/convex/min_plus_convolution.hpp) | Linear in the two input lengths |

For Knuth optimization, verify
$\operatorname{opt}(l,r-1)\le\operatorname{opt}(l,r)\le\operatorname{opt}(l+1,r)$.
For Monge inequalities, tie rules, anti-Monge costs and invalid transitions,
see the [Monge guide](https://m1une.github.io/m1une_library/convex/monge/all.hpp).

## Included Headers

| Header | Contents |
| --- | --- |
| [`algo/dp/knapsack.hpp`](https://m1une.github.io/m1une_library/algo/dp/knapsack.hpp) | Bitset subset sum, knapsack DP tables, bounded item counts and 0/1 reconstruction by weight or value. |
| [`algo/dp/knuth_optimization.hpp`](https://m1une.github.io/m1une_library/algo/dp/knuth_optimization.hpp) | Interval DP with monotone optimal splits, including optimal BST / adjacent merging. |
| [`algo/dp/subset_sum.hpp`](https://m1une.github.io/m1une_library/algo/dp/subset_sum.hpp) | Prefix reachability and recovery for all sums or a bounded target. |
