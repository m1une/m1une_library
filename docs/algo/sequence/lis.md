---
title: Longest Increasing Subsequence (LIS)
documentation_of: ../../../algo/sequence/lis.hpp
---

## Overview

Use `m1une::algo::lis` for one longest increasing subsequence or `lis_dp`
for the best length ending at each position. `lis_info` also classifies
which positions can or must occur in an optimal solution. `weighted_lis`
maximizes total weight and reconstructs one solution.

## Requirements and behavior

All indices are zero-based. All functions use `<` on `T` and take `strict = false`
to allow equal adjacent values. For the weighted version, both arrays
must have equal length. `Weight{}` is zero. Comparison, addition and every
intermediate sum must be supported by `Weight`. The empty subsequence is
allowed and is returned when the best weight is zero.

## Functions

Each call uses $O(N)$ space. No reverse pass is needed for `lis` or `lis_dp`.

| Function | Result | Time |
| --- | --- | --- |
| `std::vector<int> lis(const std::vector<T>& a, bool strict = true)` | Indices of one longest subsequence. | $O(N\log N)$ |
| `std::vector<int> lis_dp(const std::vector<T>& a, bool strict = true)` | Length of the longest subsequence ending at each index, including that index. | $O(N\log N)$ |
| `LisInfo lis_info(const std::vector<T>& a, bool strict = true)` | Length, both DP arrays and both index lists. | $O(N\log N)$ |
| `std::vector<int> lis_candidates(const std::vector<T>& a, bool strict = true)` | Indices belonging to at least one LIS, in increasing order. | $O(N\log N)$ |
| `WeightedLisResult<Weight> weighted_lis(const std::vector<T>& a, const std::vector<Weight>& weights, bool strict = true)` | Maximum `weight` and increasing `indices`. | $O(N\log N)$ |

`LisInfo` stores `int length` and four `std::vector<int>` fields.
`ending[i]` and `starting[i]` include `i`. Index `i` belongs to `candidates`
exactly when `ending[i] + starting[i] == length + 1`. Each LIS picks exactly
one candidate at each ending length. A candidate is in `required` if it is
the only choice at its length. Both lists contain original indices in
increasing order. Empty input yields length zero and empty lists.

## Example

<!-- verify-run -->
```cpp
#include "algo/sequence/lis.hpp"
#include <cassert>
#include <vector>

int main() {
    using namespace m1une::algo;
    std::vector<int> a = {1, 3, 2, 4};
    auto info = lis_info(a);
    assert(info.ending == std::vector<int>({1, 2, 2, 3}));
    assert(info.length == 3 && info.candidates.size() == 4);
    assert(info.required == std::vector<int>({0, 3}));
    std::vector<long long> weights = {2, 5, 8, -4};
    auto best = weighted_lis(a, weights);
    assert(best.weight == 10 && best.indices == std::vector<int>({0, 2}));
}
```
