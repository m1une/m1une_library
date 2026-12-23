---
title: Integer Subset Sum
documentation_of: ../../../algo/dp/subset_sum.hpp
---

## Overview

`m1une::algo::SubsetSum` computes the shortest prefix that can make each
sum using each item at most once. It answers reachability queries for any
prefix and can recover one subset of the original indices.

Let $N$ be the number of weights and $S$ their **total sum**. Construction
takes $O(N+S)$ time and space, or $O(S)$ for positive weights. If only sums
up to a small limit $L$ matter and $S$ is large, use the
[bitset helpers](https://m1une.github.io/m1une_library/algo/dp/knapsack.hpp).
For other constraints, see the
[subset sum guide](https://m1une.github.io/m1une_library/algo/sequence/subset_sum.hpp#choosing-a-subset-sum-algorithm).

## Requirements and behavior

Weights are nonnegative integers. Both $N$ and $S$ must fit in `int`.
The constructor owns its input. Pass `std::move(weights)` to reuse its storage.
Zero weights keep their positions in the input and are skipped during recovery.
The empty subset reaches zero even for an empty input.

`first_prefixes()[s]` stores the smallest length $i$ for which a subset of
`weights[0, i)` sums to $s$, or `-1` if none exists. This one array represents
the entire prefix DP. Query methods leave it unchanged. Targets outside
`[0, S]` are unreachable.

## Methods

| Method | Description | Complexity |
| --- | --- | --- |
| `explicit SubsetSum(std::vector<int> weights)` | Computes the first prefix for every sum. | $O(N+S)$ |
| `int size() const` | Returns the original number of items, including zeros. | $O(1)$ |
| `int total_sum() const` | Returns the sum of all weights. | $O(1)$ |
| `const std::vector<int>& first_prefixes() const` | Returns the table of length $S+1$ by reference. | $O(1)$ |
| `int first_prefix(int sum) const` | Returns the shortest prefix length, or `-1` if unreachable. | $O(1)$ |
| `bool reachable(int sum) const` | Tests the full input. | $O(1)$ |
| `bool reachable_prefix(int length, int sum) const` | Tests `weights[0, length)`. Requires `0 <= length <= size()`. | $O(1)$ |
| `std::optional<std::vector<int>> restore(int sum) const` | Returns increasing zero-based indices in the shortest prefix, or `std::nullopt` if unreachable. | $O(1+K)$ for $K$ returned indices |

If `reachable_prefix(i, s)` is true, all indices returned by `restore(s)`
are less than `i`. For zero, the optional contains an empty vector.

## Example

<!-- verify-run -->
```cpp
#include "algo/dp/subset_sum.hpp"
#include <cassert>
#include <vector>

int main() {
    m1une::algo::SubsetSum sums({0, 5, 2, 5});
    assert(!sums.reachable_prefix(2, 7));
    assert(sums.first_prefix(7) == 3);
    assert(sums.reachable_prefix(3, 7));
    auto indices = sums.restore(7);
    assert(indices && *indices == std::vector<int>({1, 2}));
    assert(!sums.restore(6));
}
```

## Algorithm

The implementation follows [Um_nik's tutorial](https://codeforces.com/blog/entry/160077).
For consecutive positive weights $b$ and $w$, let $D$ be the sums first
reached when adding $b$. The sums newly reached after adding $w$ form runs
with step $b$. If the prefix now totals $M$, every run starts at $p+b$ or
$M-p$ for some $p\in D$. The second candidate uses the complementary subset.
Each new sum is marked once and supplies two candidates for the next step.

A sum first reached at prefix length $i$ must use index $i-1$. Subtracting
that weight leaves a sum reached strictly earlier, so recovery uses only
the first-prefix table and the weights.
