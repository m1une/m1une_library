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
up to a small limit $L$ matter and $S$ is large, use `subset_sum_with_restore`
for reconstruction or the lightweight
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
| `std::optional<std::vector<int>> restore(int sum) const` | Returns increasing zero-based indices in the shortest prefix, or `std::nullopt` if unreachable. | $O(K)$ for $K$ returned indices |

If `reachable_prefix(i, s)` is true, all indices returned by `restore(s)`
are less than `i`. For zero, the optional contains an empty vector.

## Bounded targets

`m1une::algo::subset_sum_with_restore(weights, limit)` creates a
`BoundedSubsetSum`. Items are still used at most once. Only sums from zero
through `limit` are recorded. Individual weights can exceed the limit, and
the total need not fit in any integer type. `T` is an integral type, defaulting
to `int`. Weights must be nonnegative and `limit` must be a nonnegative `int`.

Let $L$ be `limit` and $w$ the bit width of `unsigned long long`.
Each shift scans $O(L/w)$ words and records a predecessor only when
a sum first becomes reachable. The result stores two
integer arrays of length $L+1$ and keeps no reference or copy of the input.
Queries use the same prefix convention as `SubsetSum`. A target outside
`[0, limit]` is treated as unreachable.

**Memory for reconstruction.** At $L=10^6$ with 32-bit `int` and $w=64$,
the two result arrays together take 8,000,008 bytes. The packed working
row needs only 125,008 bytes during construction. If you only need the
largest reachable sum, `subset_sum_max_value` avoids both result arrays.

| Method or function | Result | Time |
| --- | --- | --- |
| `BoundedSubsetSum(const std::vector<T>& weights, int limit)` | Builds the bounded tables. | $O(NL/w+L)$ |
| `BoundedSubsetSum subset_sum_with_restore(const std::vector<T>& weights, int limit)` | Returns the same index by value. | $O(NL/w+L)$ |
| `int size() const` | Original number of items. | $O(1)$ |
| `int limit() const` | Largest tracked target. | $O(1)$ |
| `const std::vector<int>& first_prefixes() const` | Earliest prefix lengths by reference. | $O(1)$ |
| `int first_prefix(int sum) const` | Earliest length or `-1`. | $O(1)$ |
| `bool reachable(int sum) const` | Whether a tracked subset exists. | $O(1)$ |
| `bool reachable_prefix(int length, int sum) const` | Whether the first `length` items suffice. Requires `0 <= length <= size()`. | $O(1)$ |
| `std::optional<std::vector<int>> restore(int sum) const` | Increasing original indices, or `std::nullopt`. | $O(K)$ for $K$ indices |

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

    std::vector<long long> weights = {5, 1000000000000LL, 2, 9};
    auto small = m1une::algo::subset_sum_with_restore(weights, 7);
    assert(small.restore(7).value() == std::vector<int>({0, 2}));
    assert(!small.reachable(9)); // Above the tracked limit.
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
