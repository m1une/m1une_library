---
title: Knapsack Helpers
documentation_of: ../../../algo/dp/knapsack.hpp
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
