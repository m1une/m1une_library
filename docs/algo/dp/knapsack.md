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
