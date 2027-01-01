---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: utilities/detail/bit_shift.hpp
    title: utilities/detail/bit_shift.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: algo/all.hpp
    title: Algorithms All
  - icon: ':warning:'
    path: algo/dp/all.hpp
    title: DP Algorithms All
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/algo/dp/bounded_knapsack.test.cpp
    title: verify/algo/dp/bounded_knapsack.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/algo/dp/knapsack.test.cpp
    title: verify/algo/dp/knapsack.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/algo/dp/zero_one_knapsack.test.cpp
    title: verify/algo/dp/zero_one_knapsack.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 1 \"algo/dp/knapsack.hpp\"\n\n\n\n#include <algorithm>\n#include\
    \ <bit>\n#include <cassert>\n#include <cstddef>\n#include <deque>\n#include <limits>\n\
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
    }  // namespace algo\n}  // namespace m1une\n\n\n"
  code: "#ifndef M1UNE_ALGO_DP_KNAPSACK_HPP\n#define M1UNE_ALGO_DP_KNAPSACK_HPP 1\n\
    \n#include <algorithm>\n#include <bit>\n#include <cassert>\n#include <cstddef>\n\
    #include <deque>\n#include <limits>\n#include <optional>\n#include <type_traits>\n\
    #include <utility>\n#include <vector>\n\n#include \"../../utilities/detail/bit_shift.hpp\"\
    \n\nnamespace m1une {\nnamespace algo {\n\nnamespace internal {\n\nusing SubsetSumWord\
    \ = unsigned long long;\n\ninline std::vector<SubsetSumWord> subset_sum_reachability_bits(\n\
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
    }  // namespace algo\n}  // namespace m1une\n\n#endif  // M1UNE_ALGO_DP_KNAPSACK_HPP\n"
  dependsOn:
  - utilities/detail/bit_shift.hpp
  isVerificationFile: false
  path: algo/dp/knapsack.hpp
  requiredBy:
  - algo/dp/all.hpp
  - algo/all.hpp
  timestamp: '2026-12-24 15:15:53+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/algo/dp/knapsack.test.cpp
  - verify/algo/dp/bounded_knapsack.test.cpp
  - verify/algo/dp/zero_one_knapsack.test.cpp
documentation_of: algo/dp/knapsack.hpp
layout: document
title: Knapsack Helpers
---

## Overview

This header provides small, explicit helpers for common subset-sum and knapsack
DP patterns. The public namespace is `m1une::algo`.

Weights and capacities are nonnegative. Ranges are indexed by exact sum,
capacity, or value depending on the function.

For prefix reachability or recovering a subset when the total weight is
manageable, use [`SubsetSum`](https://m1une.github.io/m1une_library/algo/dp/subset_sum.hpp).
For recovery with a small target limit and large weights, use
[`subset_sum_with_restore`](https://m1une.github.io/m1une_library/algo/dp/subset_sum.hpp#bounded-targets).
For a small number of items and a large sum limit, see
[Choosing a subset sum algorithm](https://m1une.github.io/m1une_library/algo/sequence/subset_sum.hpp#choosing-a-subset-sum-algorithm).

## Functions

| Function | Description | Complexity |
| --- | --- | --- |
| `std::vector<char> subset_sum_reachable(const std::vector<int>& weights, int limit)` | Returns a vector where `result[s]` says whether sum `s` is reachable. | $O(NL/w + L)$ time, $O(L/w)$ working memory plus $O(L)$ returned memory |
| `int subset_sum_max_value(const std::vector<int>& weights, int limit)` | Returns the maximum reachable subset sum not exceeding `limit`. | $O(NL/w)$ time, $O(L/w)$ memory |
| `std::vector<Value> zero_one_knapsack_max_value(const std::vector<int>& weights, const std::vector<Value>& values, int capacity, Value neg_inf = std::numeric_limits<Value>::lowest() / Value(4))` | Selects each item at most once. | $O(NC)$ time, $O(C)$ memory |
| `std::vector<Value> bounded_knapsack_max_value(const std::vector<int>& weights, const std::vector<Value>& values, const std::vector<int>& counts, int capacity, Value neg_inf = std::numeric_limits<Value>::lowest() / Value(4))` | Selects up to `counts[i]` copies of each item. | $O(NC)$ time, $O(C)$ memory |
| `std::vector<Weight> zero_one_knapsack_min_weight_for_value(const std::vector<Weight>& weights, const std::vector<int>& values, int value_limit, Weight inf = std::numeric_limits<Weight>::max() / Weight(4))` | Minimizes weight at each exact value using each item at most once. | $O(NV)$ time, $O(V)$ memory |

Here $N$ is the item count, $L$ is `limit`, $C$ is `capacity`, $V$ is
`value_limit`, and $w$ is the bit width of `unsigned long long`.
The item arrays must have equal lengths. Counts and limits must be nonnegative.
`Value` and `Weight` default to `long long`.

Both max-value functions return `capacity + 1` entries. Entry `c` is the
best value with total weight at most `c`. The empty selection is valid at
every capacity. Signed and unsigned integer values are supported, including
positive values at zero weight. The optimum must fit in `Value`. The optional
`neg_inf` argument is retained for compatibility and ignored.

The min-weight function requires nonnegative values and returns `value_limit + 1`
entries. An unreachable value gets `inf`. The DP tracks reachability separately,
so a reachable cost can equal or exceed `inf`. Choose an unused marker if the
caller needs to distinguish those cases. For integral weights the DP skips
sums above the representable maximum. If no representable cost exists for an
entry, its result is `inf`.

For incremental updates, see
[DynamicBitset::or_shift_left](https://m1une.github.io/m1une_library/utilities/dynamic_bitset.hpp).

`subset_sum_max_value` treats every input weight as both its cost and its value.
Each weight can be selected at most once. Unlike `subset_sum_reachable`, it does
not materialize all `limit + 1` answers, so its total memory remains packed.

**Packed DP cost.** With $L=10^6$ and $w=64$, the working row takes
15,626 words (125,008 bytes). Each shift visits at most that many words.
`subset_sum_reachable` also writes 1,000,001 individual output bytes.
Use `subset_sum_max_value` to skip this final expansion when only the
largest reachable sum matters.

## Recovering a 0/1 selection

Use a weight-indexed DP for small capacity $C$, or a value-indexed DP for
small total value $V$. To request a minimum-weight subset of **exact** value
$T$, only columns through $T$ are needed.

`KnapsackResult<Value, Weight = int>` contains `Value value`, `Weight weight`
and `std::vector<int> indices`. The indices are strictly increasing and
zero-based. Each function returns one optimum. Ties may produce different
subsets. No input is changed. The original value-only functions keep one
DP row and do no reconstruction work.

| Function | Result | Time | Auxiliary space |
| --- | --- | --- | --- |
| `KnapsackResult<Value> zero_one_knapsack_with_restore(const std::vector<int>& weights, const std::vector<Value>& values, int capacity)` | Maximum value at weight at most `capacity`. | $O(NC)$ | $O(C+\log N)$ |
| `KnapsackResult<int, Weight> zero_one_knapsack_by_value_with_restore(const std::vector<Weight>& weights, const std::vector<int>& values, std::type_identity_t<Weight> capacity)` | Maximum value under the weight limit, breaking ties by smaller weight. | $O(NV)$ | $O(V+\log N)$ |
| `std::optional<KnapsackResult<int, Weight>> zero_one_knapsack_min_weight_for_value_with_restore(const std::vector<Weight>& weights, const std::vector<int>& values, int target)` | Minimum weight for exact `target`, or `std::nullopt` when no representable solution exists. | $O(NT)$ | $O(T+\log N)$ |

The space bounds exclude the output. Require equal lengths fitting in
`int` and nonnegative weights, capacity and target. The weight-indexed
version supports negative values and profitable zero-weight items. The
optimum must fit in `Value`. Both value-indexed versions require nonnegative
integer values. For the budget query, $V$ must fit in `int`. Integral
weight sums that overflow are skipped. Zero is attainable by the empty set.

To reconstruct the selection, split the items into halves and compute
a DP row for each. Find an optimal division of the budget or target, release
both rows, then recurse on the two halves. The subproblems split the budget
while the number of items per subproblem halves at each level.

<!-- verify-run -->
```cpp
#include "algo/dp/knapsack.hpp"
#include <cassert>
#include <vector>

int main() {
    using namespace m1une::algo;
    std::vector<int> weights = {0, 3, 4, 5};
    std::vector<int> values = {2, 4, 5, 6};
    auto best = zero_one_knapsack_with_restore(weights, values, 7);
    assert(best.value == 11 && best.weight == 7);
    assert(best.indices == std::vector<int>({0, 1, 2}));

    std::vector<long long> large = {0, 3000000000LL, 4000000000LL, 5000000000LL};
    auto other = zero_one_knapsack_by_value_with_restore(large, values, 7000000000LL);
    assert(other.value == 11 && other.indices == best.indices);
    auto exact = zero_one_knapsack_min_weight_for_value_with_restore(large, values, 6);
    assert(exact && exact->weight == 3000000000LL);
    assert(!zero_one_knapsack_min_weight_for_value_with_restore(large, values, 1));
}
```

## Item prefix tables

Call these functions when intermediate rows are needed. Row `i` uses items
`[0,i)`. Row zero represents no items. Skipped items and zero counts still
produce a row. The last row equals the corresponding function without the
`_dp` suffix. Those functions keep their original working space.

| Function | Meaning of `dp[i][j]` | Time and memory |
| --- | --- | --- |
| `std::vector<std::vector<char>> subset_sum_reachable_dp(const std::vector<int>& weights, int limit)` | Whether the exact sum `j` is reachable. | $O(NL)$ |
| `std::vector<std::vector<Value>> zero_one_knapsack_max_value_dp(const std::vector<int>& weights, const std::vector<Value>& values, int capacity)` | Best value at total weight at most `j`, using each item at most once. | $O(NC)$ |
| `std::vector<std::vector<Value>> bounded_knapsack_max_value_dp(const std::vector<int>& weights, const std::vector<Value>& values, const std::vector<int>& counts, int capacity)` | Best value at capacity `j` with the given multiplicity limits. | $O(NC)$ |
| `std::vector<std::vector<Weight>> zero_one_knapsack_min_weight_for_value_dp(const std::vector<Weight>& weights, const std::vector<int>& values, int value_limit, Weight inf = std::numeric_limits<Weight>::max() / Weight(4))` | Minimum weight for exact value `j`, or `inf` when unreachable. | $O(NV)$ |

`Value` and `Weight` default to `long long`. The last column is included.
Use an `inf` distinct from every feasible weight to detect unreachable states.

<!-- verify-run -->
```cpp
#include "algo/dp/knapsack.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<int> weights{2, 3, 1}, values{4, 6, 3};
    auto dp = m1une::algo::zero_one_knapsack_max_value_dp(weights, values, 3);
    assert(dp[0][3] == 0 && dp[2][3] == 6 && dp[3][3] == 7);
    auto possible = m1une::algo::subset_sum_reachable_dp(weights, 4);
    assert(!possible[2][4] && possible[3][4]);
}
```

## Example

```cpp
#include "algo/dp/knapsack.hpp"

#include <iostream>
#include <vector>

int main() {
    std::vector<int> weights = {2, 3, 4};
    std::vector<long long> values = {4, 5, 7};

    std::vector<long long> best =
        m1une::algo::zero_one_knapsack_max_value(weights, values, 5);
    std::cout << best[5] << '\n';

    std::cout << m1une::algo::subset_sum_max_value(weights, 6) << '\n';
}
```

## Restoring bounded item counts

For an at-most capacity $C$, recover how many copies to take of each item. `BoundedKnapsackResult<Value>` has fields `Value value`, `int weight` and `std::vector<int> counts` in original item order. Counts and weights must be nonnegative. Take all profitable weight-zero items even when $C=0$. Values and feasible gains must fit `Value`.

The split uses two monotone-queue DP rows. It releases both before recursing, using $O(N+C)$ space including the result. Use `bounded_knapsack_max_value` for just the last row.

| Signature | Behavior | Time |
| --- | --- | --- |
| `BoundedKnapsackResult<Value> bounded_knapsack_with_restore(const std::vector<int>& weights, const std::vector<Value>& values, const std::vector<int>& counts, int capacity)` | Return one optimal choice and its total value and weight. | $O(NC)$ |

<!-- verify-run -->
```cpp
#include "algo/dp/knapsack.hpp"
#include <cassert>
int main() {
    std::vector<int> w = {0, 2, 3}, v = {1, 3, 4}, limits = {2, 5, 1};
    auto best = m1une::algo::bounded_knapsack_with_restore(w, v, limits, 7);
    assert(best.value == 12 && best.weight == 7);
    assert(best.counts == std::vector<int>({2, 2, 1}));
}
```
