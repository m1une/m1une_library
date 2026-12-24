---
title: Previous and Next Smaller or Greater Elements
documentation_of: ../../../algo/sequence/monotone_stack.hpp
---

## Overview

For every position, find the nearest index on one side whose value satisfies
a comparison with the current value. All functions are in `m1une::algo`.
Use them when the array is fixed and all positions are needed.

The input must have constant-time indexing and `size()`. Values need a strict
weak ordering by `<`. Equivalent values count as equal. The length N must fit
in `int`. Each call returns one vector of N indices and leaves the input
unchanged. The result links each index to its predecessor on a monotone stack,
so the scan takes constant extra space beyond the result.

## Functions

For position i, a previous query returns the largest j below i, or -1 if
absent. A next query returns the smallest j above i, or N if absent. The
comparison below is between the candidate and the current element.

| Signature | Condition | Time |
| --- | --- | --- |
| `template <class Sequence> std::vector<int> previous_smaller(const Sequence& a)` | `a[j] < a[i]` | $O(N)$ |
| `template <class Sequence> std::vector<int> previous_smaller_or_equal(const Sequence& a)` | `a[j] <= a[i]` | $O(N)$ |
| `template <class Sequence> std::vector<int> previous_greater(const Sequence& a)` | `a[j] > a[i]` | $O(N)$ |
| `template <class Sequence> std::vector<int> previous_greater_or_equal(const Sequence& a)` | `a[j] >= a[i]` | $O(N)$ |
| `template <class Sequence> std::vector<int> next_smaller(const Sequence& a)` | `a[j] < a[i]` | $O(N)$ |
| `template <class Sequence> std::vector<int> next_smaller_or_equal(const Sequence& a)` | `a[j] <= a[i]` | $O(N)$ |
| `template <class Sequence> std::vector<int> next_greater(const Sequence& a)` | `a[j] > a[i]` | $O(N)$ |
| `template <class Sequence> std::vector<int> next_greater_or_equal(const Sequence& a)` | `a[j] >= a[i]` | $O(N)$ |

## Example

To sum the minima of all nonempty subarrays, assign ties to the rightmost
minimum. Use a strict comparison on the left and allow equality on the right.
Each subarray then contributes exactly once. Swapping the tie rules assigns
each subarray to its leftmost minimum.

<!-- verify-run -->
```cpp
#include "algo/sequence/monotone_stack.hpp"
#include <cassert>
#include <vector>

int main() {
    using namespace m1une::algo;
    std::vector<int> a{3, 1, 1, 2};
    auto l = previous_smaller(a);
    auto r = next_smaller_or_equal(a);
    long long sum = 0;
    for (int i = 0; i < int(a.size()); ++i) {
        sum += 1LL * a[i] * (i - l[i]) * (r[i] - i);
    }
    assert(l[2] == -1 && r[1] == 2 && sum == 13);
}
```
