---
title: Maximal Distinct Subarrays
documentation_of: ../../../algo/sequence/distinct_subarray.hpp
---

## Overview

Find the longest interval with no repeated value at each boundary.
For `0 <= l <= r <= N`, the values in `[l,r)` are distinct exactly when
`r <= ends[l]`, equivalently `starts[r] <= l`.

The sequence must provide `size()` and constant-time indexing, with
$N$ below `INT_MAX`. Keys are compared by `<`. Sorting positions by key
and index finds consecutive occurrences. A suffix minimum or prefix
maximum then propagates the constraints. Each call uses $O(N)$ space
and returns an independent nondecreasing array of length $N+1$.

## Methods

| Signature | Behavior | Time |
| --- | --- | --- |
| `template <class Sequence> std::vector<int> distinct_subarray_ends(const Sequence& a)` | Greatest exclusive end for each left boundary. `ends[N] = N`. | $O(N\log N)$ |
| `template <class Sequence> std::vector<int> distinct_subarray_starts(const Sequence& a)` | Smallest start for each exclusive right boundary. `starts[0] = 0`. | $O(N\log N)$ |

## Example

<!-- verify-run -->
```cpp
#include "algo/sequence/distinct_subarray.hpp"
#include <cassert>
#include <string>

int main() {
    auto ends = m1une::algo::distinct_subarray_ends(std::string("abac"));
    long long count = 0;
    for (int l = 0; l < 4; ++l) count += ends[l] - l;
    assert(ends[0] == 2 && count == 8);
}
```
