---
title: Inversion Count
documentation_of: ../../../algo/sequence/inversion_count.hpp
---

## Overview

Calculates the number of inversions in a sequence. An inversion is a pair of
indices `(i, j)` such that `i < j` and `a[i] > a[j]`.

The implementation uses merge sort and does not require coordinate compression.
Already sorted input takes linear time. Each merge buffers only its left
half, reusing space for at most $\lfloor N/2\rfloor$ elements. For many
queries on a fixed array, use
[RangeInversionCount](https://m1une.github.io/m1une_library/ds/range_query/range_inversion_count.hpp).

The return type is `long long` because a sequence of size $N$ can have
$N(N-1)/2$ inversions.

## Template Parameters

* `T` must be movable and support a strict weak ordering under `<`.
  Equal values do not count as inversions.

## Functions

| Function | Description | Complexity |
| --- | --- | --- |
| `long long inversion_count(std::vector<T> a)` | Returns the total number of inversions. The argument is taken by value. Use `std::move(a)` if you no longer need the original array to avoid an $O(N)$ copy. | $O(N \log N)$ time, $O(N)$ space |

## Counting subarrays below an average

For an integer threshold $x$, build prefix sums of $a_i-x$ starting with
zero. A nonempty subarray `[l,r)` has average strictly below $x$ exactly
when $p_l > p_r$. Counting inversions of the prefix array gives the answer
in $O(N\log N)$ time and $O(N)$ space. Equal prefixes represent a tie.

For a one-based rank $k$, the floor of the k-th smallest average is the
largest integer $x$ for which fewer than $k$ averages are below $x$.
Use [last_true](https://m1une.github.io/m1une_library/algo/search/bisect.hpp)
with a feasible lower bound and an infeasible upper bound. Choose a type
wide enough for every intermediate prefix sum.

<!-- verify-run -->
```cpp
#include "algo/search/bisect.hpp"
#include "algo/sequence/inversion_count.hpp"
#include <cassert>
#include <utility>

int main() {
    std::vector<long long> a = {1, 4, 1};
    long long k = 4;
    auto answer = m1une::algo::last_true(1, 5, [&](long long x) {
        std::vector<long long> p(a.size() + 1);
        for (int i = 0; i < int(a.size()); ++i) p[i + 1] = p[i] + a[i] - x;
        return m1une::algo::inversion_count(std::move(p)) < k;
    });
    assert(answer == 2);  // 1, 1, 2, 2.5, 2.5, 4
}
```

## Example

```cpp
#include "algo/sequence/inversion_count.hpp"
#include <iostream>
#include <vector>

int main() {
    std::vector<int> a = {2, 4, 1, 3, 5};

    const long long inversions = m1une::algo::inversion_count(a);

    // The inversions are:
    // (2, 1) -> indices 0 and 2
    // (4, 1) -> indices 1 and 2
    // (4, 3) -> indices 1 and 3
    std::cout << "Inversions: " << inversions << "\n"; // Output: 3

    // To avoid copying the array if you don't need it afterward:
    // long long fast_invs = m1une::algo::inversion_count(std::move(a));

    return 0;
}
```
