---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: algo/dp/knapsack.hpp
    title: Knapsack Helpers
  - icon: ':heavy_check_mark:'
    path: algo/dp/knuth_optimization.hpp
    title: Knuth Optimization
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
    #include <deque>\n#include <limits>\n#include <vector>\n\nnamespace m1une {\n\
    namespace algo {\n\nnamespace internal {\n\nusing SubsetSumWord = unsigned long\
    \ long;\n\ninline std::vector<SubsetSumWord> subset_sum_reachability_bits(\n \
    \   const std::vector<int>& weights,\n    int limit\n) {\n    assert(0 <= limit);\n\
    \    using Word = SubsetSumWord;\n    constexpr int word_bits = std::numeric_limits<Word>::digits;\n\
    \n    const std::size_t bit_count = std::size_t(limit) + 1;\n    std::vector<Word>\
    \ bits((bit_count + word_bits - 1) / word_bits, Word(0));\n    bits[0] = Word(1);\n\
    \n    auto trim = [&]() {\n        const int extra = int(bit_count % word_bits);\n\
    \        if (extra != 0) {\n            bits.back() &= (Word(1) << extra) - Word(1);\n\
    \        }\n    };\n\n    for (int weight : weights) {\n        assert(0 <= weight);\n\
    \        if (weight == 0 || limit < weight) continue;\n\n        const std::size_t\
    \ word_shift = std::size_t(weight / word_bits);\n        const int bit_shift =\
    \ weight % word_bits;\n        for (std::size_t i = bits.size() - word_shift;\
    \ i-- > 0;) {\n            const Word source = bits[i];\n            if (source\
    \ == Word(0)) continue;\n            const std::size_t target = i + word_shift;\n\
    \            bits[target] |= source << bit_shift;\n            if (bit_shift !=\
    \ 0 && target + 1 < bits.size()) {\n                bits[target + 1] |= source\
    \ >> (word_bits - bit_shift);\n            }\n        }\n        trim();\n   \
    \ }\n    return bits;\n}\n\n}  // namespace internal\n\ninline std::vector<char>\
    \ subset_sum_reachable(const std::vector<int>& weights, int limit) {\n    using\
    \ Word = internal::SubsetSumWord;\n    constexpr int word_bits = std::numeric_limits<Word>::digits;\n\
    \    const std::vector<Word> bits =\n        internal::subset_sum_reachability_bits(weights,\
    \ limit);\n\n    std::vector<char> reachable(std::size_t(limit) + 1, 0);\n   \
    \ for (int sum = 0; sum <= limit; ++sum) {\n        reachable[sum] = char((bits[std::size_t(sum\
    \ / word_bits)] >> (sum % word_bits)) & Word(1));\n    }\n    return reachable;\n\
    }\n\n// Returns the maximum subset sum not exceeding limit.\ninline int subset_sum_max_value(const\
    \ std::vector<int>& weights, int limit) {\n    using Word = internal::SubsetSumWord;\n\
    \    constexpr int word_bits = std::numeric_limits<Word>::digits;\n    const std::vector<Word>\
    \ bits =\n        internal::subset_sum_reachability_bits(weights, limit);\n\n\
    \    for (std::size_t i = bits.size(); i-- > 0;) {\n        if (bits[i] != Word(0))\
    \ {\n            return int(i * word_bits + std::bit_width(bits[i]) - 1);\n  \
    \      }\n    }\n    return 0;\n}\n\ntemplate <typename Value = long long>\nstd::vector<Value>\
    \ zero_one_knapsack_max_value(\n    const std::vector<int>& weights,\n    const\
    \ std::vector<Value>& values,\n    int capacity,\n    Value neg_inf = std::numeric_limits<Value>::lowest()\
    \ / Value(4)\n) {\n    assert(weights.size() == values.size());\n    assert(0\
    \ <= capacity);\n\n    std::vector<Value> dp(std::size_t(capacity) + 1, neg_inf);\n\
    \    dp[0] = Value{};\n    for (std::size_t item = 0; item < weights.size(); ++item)\
    \ {\n        const int weight = weights[item];\n        assert(0 <= weight);\n\
    \        for (int current = capacity; weight <= current; --current) {\n      \
    \      if (dp[current - weight] == neg_inf) continue;\n            dp[current]\
    \ = std::max(dp[current], dp[current - weight] + values[item]);\n        }\n \
    \   }\n\n    for (int current = 1; current <= capacity; ++current) {\n       \
    \ dp[current] = std::max(dp[current], dp[current - 1]);\n    }\n    return dp;\n\
    }\n\ntemplate <typename Value = long long>\nstd::vector<Value> bounded_knapsack_max_value(\n\
    \    const std::vector<int>& weights,\n    const std::vector<Value>& values,\n\
    \    const std::vector<int>& counts,\n    int capacity,\n    Value neg_inf = std::numeric_limits<Value>::lowest()\
    \ / Value(4)\n) {\n    assert(weights.size() == values.size());\n    assert(weights.size()\
    \ == counts.size());\n    assert(0 <= capacity);\n\n    std::vector<Value> dp(std::size_t(capacity)\
    \ + 1, neg_inf);\n    dp[0] = Value{};\n\n    for (std::size_t item = 0; item\
    \ < weights.size(); ++item) {\n        const int weight = weights[item];\n   \
    \     const Value value = values[item];\n        const int count = counts[item];\n\
    \        assert(0 <= weight);\n        assert(0 <= count);\n        if (count\
    \ == 0) continue;\n\n        if (weight == 0) {\n            if (Value{} < value)\
    \ {\n                const Value gain = value * Value(count);\n              \
    \  for (Value& current : dp) {\n                    if (current != neg_inf) current\
    \ += gain;\n                }\n            }\n            continue;\n        }\n\
    \n        std::vector<Value> next = dp;\n        for (int residue = 0; residue\
    \ < weight && residue <= capacity; ++residue) {\n            std::deque<int> indices;\n\
    \            std::deque<Value> bases;\n            int k = 0;\n            for\
    \ (int current = residue; current <= capacity; current += weight, ++k) {\n   \
    \             if (dp[current] != neg_inf) {\n                    const Value base\
    \ = dp[current] - Value(k) * value;\n                    while (!bases.empty()\
    \ && bases.back() <= base) {\n                        bases.pop_back();\n    \
    \                    indices.pop_back();\n                    }\n            \
    \        bases.push_back(base);\n                    indices.push_back(k);\n \
    \               }\n\n                while (!indices.empty() && indices.front()\
    \ < k - count) {\n                    indices.pop_front();\n                 \
    \   bases.pop_front();\n                }\n                if (!bases.empty())\
    \ {\n                    next[current] = std::max(next[current], bases.front()\
    \ + Value(k) * value);\n                }\n            }\n        }\n        dp.swap(next);\n\
    \    }\n\n    for (int current = 1; current <= capacity; ++current) {\n      \
    \  dp[current] = std::max(dp[current], dp[current - 1]);\n    }\n    return dp;\n\
    }\n\ntemplate <typename Weight = long long>\nstd::vector<Weight> zero_one_knapsack_min_weight_for_value(\n\
    \    const std::vector<Weight>& weights,\n    const std::vector<int>& values,\n\
    \    int value_limit,\n    Weight inf = std::numeric_limits<Weight>::max() / Weight(4)\n\
    ) {\n    assert(weights.size() == values.size());\n    assert(0 <= value_limit);\n\
    \n    std::vector<Weight> dp(std::size_t(value_limit) + 1, inf);\n    dp[0] =\
    \ Weight{};\n    for (std::size_t item = 0; item < weights.size(); ++item) {\n\
    \        assert(Weight{} <= weights[item]);\n        assert(0 <= values[item]);\n\
    \        for (int value = value_limit; values[item] <= value; --value) {\n   \
    \         if (dp[value - values[item]] == inf) continue;\n            dp[value]\
    \ = std::min(dp[value], dp[value - values[item]] + weights[item]);\n        }\n\
    \    }\n    return dp;\n}\n\n}  // namespace algo\n}  // namespace m1une\n\n\n\
    #line 1 \"algo/dp/knuth_optimization.hpp\"\n\n\n\n#line 6 \"algo/dp/knuth_optimization.hpp\"\
    \n#include <type_traits>\n#line 8 \"algo/dp/knuth_optimization.hpp\"\n\nnamespace\
    \ m1une {\nnamespace algo {\n\ntemplate <class T>\nstruct KnuthOptimizationResult\
    \ {\n    std::vector<std::vector<T>> value;\n    std::vector<std::vector<int>>\
    \ split;\n\n    T optimum() const {\n        return value[0].back();\n    }\n\
    };\n\ntemplate <class IntervalCost>\nauto knuth_optimization(int element_count,\
    \ IntervalCost interval_cost)\n    -> KnuthOptimizationResult<\n        std::decay_t<std::invoke_result_t<IntervalCost,\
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
    }\n\n}  // namespace algo\n}  // namespace m1une\n\n\n#line 6 \"algo/dp/all.hpp\"\
    \n\n\n"
  code: '#ifndef M1UNE_ALGO_DP_ALL_HPP

    #define M1UNE_ALGO_DP_ALL_HPP 1


    #include "knapsack.hpp"

    #include "knuth_optimization.hpp"


    #endif  // M1UNE_ALGO_DP_ALL_HPP

    '
  dependsOn:
  - algo/dp/knapsack.hpp
  - algo/dp/knuth_optimization.hpp
  isVerificationFile: false
  path: algo/dp/all.hpp
  requiredBy:
  - algo/all.hpp
  timestamp: '2026-10-30 15:56:19+09:00'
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
| $g_j=\min_i(f_i+C(i,j))$ | Previous layer fixed, leftmost minimizing indices nondecreasing | [`monotone_transition`](https://m1une.github.io/m1une_library/convex/monge_transition.hpp) | $O(H+W\log(H+1))$ |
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
| [`algo/dp/knapsack.hpp`](https://m1une.github.io/m1une_library/algo/dp/knapsack.hpp) | Subset-sum and knapsack helper routines. |
| [`algo/dp/knuth_optimization.hpp`](https://m1une.github.io/m1une_library/algo/dp/knuth_optimization.hpp) | Interval DP with monotone optimal splits, including optimal BST / adjacent merging. |
