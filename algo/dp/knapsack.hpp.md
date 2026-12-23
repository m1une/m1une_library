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
    #include <type_traits>\n#include <utility>\n#include <vector>\n\n#line 1 \"utilities/detail/bit_shift.hpp\"\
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
    }  // namespace m1une\n\n\n#line 15 \"algo/dp/knapsack.hpp\"\n\nnamespace m1une\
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
    \ dp);\n        return dp;\n    }\n}\n\ntemplate <bool KeepRows, typename Value>\n\
    auto zero_one_knapsack_max_value_impl(\n    const std::vector<int>& weights,\n\
    \    const std::vector<Value>& values,\n    int capacity\n) {\n    assert(weights.size()\
    \ == values.size());\n    assert(0 <= capacity);\n\n    // Every capacity admits\
    \ the empty subset. No sentinel is needed.\n    std::vector<Value> initial(std::size_t(capacity)\
    \ + 1, Value{});\n    auto update = [&](std::size_t item, std::vector<Value>&\
    \ dp) {\n        const int weight = weights[item];\n        assert(0 <= weight);\n\
    \        if (!(Value{} < values[item])) return;\n        for (int current = capacity;\
    \ weight <= current; --current) {\n            dp[current] = std::max(dp[current],\
    \ Value(dp[current - weight] + values[item]));\n        }\n    };\n    return\
    \ knapsack_rows<KeepRows>(weights.size(), std::move(initial), update);\n}\n\n\
    template <bool KeepRows, typename Value>\nauto bounded_knapsack_max_value_impl(\n\
    \    const std::vector<int>& weights,\n    const std::vector<Value>& values,\n\
    \    const std::vector<int>& counts,\n    int capacity\n) {\n    assert(weights.size()\
    \ == values.size());\n    assert(weights.size() == counts.size());\n    assert(0\
    \ <= capacity);\n\n    std::vector<Value> initial(std::size_t(capacity) + 1, Value{});\n\
    \    std::deque<std::pair<int, Value>> candidates;\n    auto update = [&](std::size_t\
    \ item, std::vector<Value>& dp) {\n        const int weight = weights[item], count\
    \ = counts[item];\n        const Value value = values[item];\n        assert(0\
    \ <= weight && 0 <= count);\n        if (count == 0 || capacity < weight || !(Value{}\
    \ < value)) return;\n\n        if (weight == 0) {\n            const Value gain\
    \ = value * Value(count);\n            for (Value& current : dp) current += gain;\n\
    \            return;\n        }\n\n        for (int residue = 0; residue < weight;\
    \ ++residue) {\n            candidates.clear();\n            for (int current\
    \ = residue, k = 0;; current += weight, ++k) {\n                // Keep old dp\
    \ entries in decreasing order of dp[j] - j * value.\n                // Evaluate\
    \ only feasible gains, so even k * value need not fit.\n                auto score\
    \ = [&](const auto& entry) -> Value {\n                    return entry.second\
    \ + Value(k - entry.first) * value;\n                };\n                if (!candidates.empty()\
    \ && candidates.front().first < k - count) {\n                    candidates.pop_front();\n\
    \                }\n                while (!candidates.empty() && score(candidates.back())\
    \ <= dp[current]) {\n                    candidates.pop_back();\n            \
    \    }\n                candidates.emplace_back(k, dp[current]);\n           \
    \     dp[current] = score(candidates.front());\n                if (capacity -\
    \ current < weight) break;\n            }\n        }\n    };\n    return knapsack_rows<KeepRows>(weights.size(),\
    \ std::move(initial), update);\n}\n\ntemplate <bool KeepRows, typename Weight>\n\
    auto zero_one_knapsack_min_weight_for_value_impl(\n    const std::vector<Weight>&\
    \ weights,\n    const std::vector<int>& values,\n    int value_limit,\n    Weight\
    \ inf\n) {\n    assert(weights.size() == values.size());\n    assert(0 <= value_limit);\n\
    \n    std::vector<Weight> initial(std::size_t(value_limit) + 1, inf);\n    //\
    \ A valid cost can equal or exceed the caller's unreachable marker.\n    std::vector<char>\
    \ reachable(initial.size());\n    reachable[0] = 1;\n    initial[0] = Weight{};\n\
    \    auto update = [&](std::size_t item, std::vector<Weight>& dp) {\n        assert(Weight{}\
    \ <= weights[item]);\n        assert(0 <= values[item]);\n        for (int value\
    \ = value_limit; values[item] <= value; --value) {\n            const int from\
    \ = value - values[item];\n            if (!reachable[from]) continue;\n     \
    \       if constexpr (std::is_integral_v<Weight>) {\n                if (std::numeric_limits<Weight>::max()\
    \ - dp[from] < weights[item]) continue;\n            }\n            const Weight\
    \ cost = dp[from] + weights[item];\n            if (!reachable[value] || cost\
    \ < dp[value]) {\n                dp[value] = cost;\n                reachable[value]\
    \ = 1;\n            }\n        }\n    };\n    return knapsack_rows<KeepRows>(weights.size(),\
    \ std::move(initial), update);\n}\n\n}  // namespace internal\n\n// Row i uses\
    \ only weights[0, i). Column s denotes the exact sum.\ninline std::vector<std::vector<char>>\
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
    \ values, value_limit, inf);\n}\n\n}  // namespace algo\n}  // namespace m1une\n\
    \n\n"
  code: "#ifndef M1UNE_ALGO_DP_KNAPSACK_HPP\n#define M1UNE_ALGO_DP_KNAPSACK_HPP 1\n\
    \n#include <algorithm>\n#include <bit>\n#include <cassert>\n#include <cstddef>\n\
    #include <deque>\n#include <limits>\n#include <type_traits>\n#include <utility>\n\
    #include <vector>\n\n#include \"../../utilities/detail/bit_shift.hpp\"\n\nnamespace\
    \ m1une {\nnamespace algo {\n\nnamespace internal {\n\nusing SubsetSumWord = unsigned\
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
    \ dp);\n        return dp;\n    }\n}\n\ntemplate <bool KeepRows, typename Value>\n\
    auto zero_one_knapsack_max_value_impl(\n    const std::vector<int>& weights,\n\
    \    const std::vector<Value>& values,\n    int capacity\n) {\n    assert(weights.size()\
    \ == values.size());\n    assert(0 <= capacity);\n\n    // Every capacity admits\
    \ the empty subset. No sentinel is needed.\n    std::vector<Value> initial(std::size_t(capacity)\
    \ + 1, Value{});\n    auto update = [&](std::size_t item, std::vector<Value>&\
    \ dp) {\n        const int weight = weights[item];\n        assert(0 <= weight);\n\
    \        if (!(Value{} < values[item])) return;\n        for (int current = capacity;\
    \ weight <= current; --current) {\n            dp[current] = std::max(dp[current],\
    \ Value(dp[current - weight] + values[item]));\n        }\n    };\n    return\
    \ knapsack_rows<KeepRows>(weights.size(), std::move(initial), update);\n}\n\n\
    template <bool KeepRows, typename Value>\nauto bounded_knapsack_max_value_impl(\n\
    \    const std::vector<int>& weights,\n    const std::vector<Value>& values,\n\
    \    const std::vector<int>& counts,\n    int capacity\n) {\n    assert(weights.size()\
    \ == values.size());\n    assert(weights.size() == counts.size());\n    assert(0\
    \ <= capacity);\n\n    std::vector<Value> initial(std::size_t(capacity) + 1, Value{});\n\
    \    std::deque<std::pair<int, Value>> candidates;\n    auto update = [&](std::size_t\
    \ item, std::vector<Value>& dp) {\n        const int weight = weights[item], count\
    \ = counts[item];\n        const Value value = values[item];\n        assert(0\
    \ <= weight && 0 <= count);\n        if (count == 0 || capacity < weight || !(Value{}\
    \ < value)) return;\n\n        if (weight == 0) {\n            const Value gain\
    \ = value * Value(count);\n            for (Value& current : dp) current += gain;\n\
    \            return;\n        }\n\n        for (int residue = 0; residue < weight;\
    \ ++residue) {\n            candidates.clear();\n            for (int current\
    \ = residue, k = 0;; current += weight, ++k) {\n                // Keep old dp\
    \ entries in decreasing order of dp[j] - j * value.\n                // Evaluate\
    \ only feasible gains, so even k * value need not fit.\n                auto score\
    \ = [&](const auto& entry) -> Value {\n                    return entry.second\
    \ + Value(k - entry.first) * value;\n                };\n                if (!candidates.empty()\
    \ && candidates.front().first < k - count) {\n                    candidates.pop_front();\n\
    \                }\n                while (!candidates.empty() && score(candidates.back())\
    \ <= dp[current]) {\n                    candidates.pop_back();\n            \
    \    }\n                candidates.emplace_back(k, dp[current]);\n           \
    \     dp[current] = score(candidates.front());\n                if (capacity -\
    \ current < weight) break;\n            }\n        }\n    };\n    return knapsack_rows<KeepRows>(weights.size(),\
    \ std::move(initial), update);\n}\n\ntemplate <bool KeepRows, typename Weight>\n\
    auto zero_one_knapsack_min_weight_for_value_impl(\n    const std::vector<Weight>&\
    \ weights,\n    const std::vector<int>& values,\n    int value_limit,\n    Weight\
    \ inf\n) {\n    assert(weights.size() == values.size());\n    assert(0 <= value_limit);\n\
    \n    std::vector<Weight> initial(std::size_t(value_limit) + 1, inf);\n    //\
    \ A valid cost can equal or exceed the caller's unreachable marker.\n    std::vector<char>\
    \ reachable(initial.size());\n    reachable[0] = 1;\n    initial[0] = Weight{};\n\
    \    auto update = [&](std::size_t item, std::vector<Weight>& dp) {\n        assert(Weight{}\
    \ <= weights[item]);\n        assert(0 <= values[item]);\n        for (int value\
    \ = value_limit; values[item] <= value; --value) {\n            const int from\
    \ = value - values[item];\n            if (!reachable[from]) continue;\n     \
    \       if constexpr (std::is_integral_v<Weight>) {\n                if (std::numeric_limits<Weight>::max()\
    \ - dp[from] < weights[item]) continue;\n            }\n            const Weight\
    \ cost = dp[from] + weights[item];\n            if (!reachable[value] || cost\
    \ < dp[value]) {\n                dp[value] = cost;\n                reachable[value]\
    \ = 1;\n            }\n        }\n    };\n    return knapsack_rows<KeepRows>(weights.size(),\
    \ std::move(initial), update);\n}\n\n}  // namespace internal\n\n// Row i uses\
    \ only weights[0, i). Column s denotes the exact sum.\ninline std::vector<std::vector<char>>\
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
    \ values, value_limit, inf);\n}\n\n}  // namespace algo\n}  // namespace m1une\n\
    \n#endif  // M1UNE_ALGO_DP_KNAPSACK_HPP\n"
  dependsOn:
  - utilities/detail/bit_shift.hpp
  isVerificationFile: false
  path: algo/dp/knapsack.hpp
  requiredBy:
  - algo/all.hpp
  - algo/dp/all.hpp
  timestamp: '2026-12-23 16:23:01+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/algo/dp/bounded_knapsack.test.cpp
  - verify/algo/dp/zero_one_knapsack.test.cpp
  - verify/algo/dp/knapsack.test.cpp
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
| `std::vector<char> subset_sum_reachable(const std::vector<int>& weights, int limit)` | Returns a vector where `result[s]` says whether sum `s` is reachable. | $O(NL / W + L)$ time, $O(L / W)$ working memory plus $O(L)$ returned memory |
| `int subset_sum_max_value(const std::vector<int>& weights, int limit)` | Returns the maximum reachable subset sum not exceeding `limit`. | $O(NL / W)$ time, $O(L / W)$ memory |
| `std::vector<Value> zero_one_knapsack_max_value(const std::vector<int>& weights, const std::vector<Value>& values, int capacity, Value neg_inf = std::numeric_limits<Value>::lowest() / Value(4))` | Selects each item at most once. | $O(N(C+1))$ time, $O(C+1)$ memory |
| `std::vector<Value> bounded_knapsack_max_value(const std::vector<int>& weights, const std::vector<Value>& values, const std::vector<int>& counts, int capacity, Value neg_inf = std::numeric_limits<Value>::lowest() / Value(4))` | Selects up to `counts[i]` copies of each item. | $O(N(C+1))$ time, $O(C+1)$ memory |
| `std::vector<Weight> zero_one_knapsack_min_weight_for_value(const std::vector<Weight>& weights, const std::vector<int>& values, int value_limit, Weight inf = std::numeric_limits<Weight>::max() / Weight(4))` | Minimizes weight at each exact value using each item at most once. | $O(N(V+1))$ time, $O(V+1)$ memory |

Here $N$ is the item count, $L$ is `limit`, $C$ is `capacity`, $V$ is
`value_limit`, and $W$ is the number of bits per unsigned machine word.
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

## Item prefix tables

Call these functions when intermediate rows are needed. Row `i` uses items
`[0,i)`. Row zero represents no items. Skipped items and zero counts still
produce a row. The last row equals the corresponding function without the
`_dp` suffix. Those functions keep their original working space.

| Function | Meaning of `dp[i][j]` | Time and memory |
| --- | --- | --- |
| `std::vector<std::vector<char>> subset_sum_reachable_dp(const std::vector<int>& weights, int limit)` | Whether the exact sum `j` is reachable. | $O((N+1)(L+1))$ |
| `std::vector<std::vector<Value>> zero_one_knapsack_max_value_dp(const std::vector<int>& weights, const std::vector<Value>& values, int capacity)` | Best value at total weight at most `j`, using each item at most once. | $O((N+1)(C+1))$ |
| `std::vector<std::vector<Value>> bounded_knapsack_max_value_dp(const std::vector<int>& weights, const std::vector<Value>& values, const std::vector<int>& counts, int capacity)` | Best value at capacity `j` with the given multiplicity limits. | $O((N+1)(C+1))$ |
| `std::vector<std::vector<Weight>> zero_one_knapsack_min_weight_for_value_dp(const std::vector<Weight>& weights, const std::vector<int>& values, int value_limit, Weight inf = std::numeric_limits<Weight>::max() / Weight(4))` | Minimum weight for exact value `j`, or `inf` when unreachable. | $O((N+1)(V+1))$ |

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
