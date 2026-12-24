---
title: Count Subarray Sums
documentation_of: ../../../algo/sequence/subarray_sum_count.hpp
---

## Overview

Count nonempty contiguous subarrays with sum in `[lower,upper)`.
Equal subarrays at different positions are counted separately. Use a vector
of integers up to 64 bits, with length below `INT_MAX`. The bounds and
intermediate sums use signed 128-bit integers. The input is unchanged.

Nonnegative arrays use two sliding windows in $O(N)$ time and constant
extra space. Signed inputs use merge sort on prefix sums with $O(N)$
extra space. Each merge counts pairs crossing the midpoint.

## Methods

| Signature | Behavior | Time |
| --- | --- | --- |
| `template <class T> long long count_subarray_sums(const std::vector<T>& a, __int128_t lower, __int128_t upper)` | Requires `lower <= upper`. An empty interval gives zero. | $O(N\log N)$ |

## Example

<!-- verify-run -->
```cpp
#include "algo/sequence/subarray_sum_count.hpp"
#include <cassert>
int main() {
    std::vector<int> a = {2, -1, 2};
    assert(m1une::algo::count_subarray_sums(a, 1, 3) == 4);
}
```
