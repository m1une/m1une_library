---
title: Maximal Distinct Subarrays
documentation_of: ../../../algo/sequence/distinct_subarray.hpp
---

## Overview

Find the longest interval with no repeated value at each boundary.
For `0 <= l <= r <= N`, the values in `[l,r)` are distinct exactly when
`r <= ends[l]`, equivalently `starts[r] <= l`.

The sequence must provide `size()` and constant-time indexing, with
$N$ below `INT_MAX`. Each call returns an independent nondecreasing array
of length $N+1$ and leaves the sequence unchanged.

- One-byte integral keys such as `char` use a 256-entry table of last
  positions. Signed bytes are indexed by their unsigned representation.
- For integer keys already in `[0, alphabet_size)`, pass a nonnegative
  alphabet size A to use an A-entry table. This takes $O(N+A)$ total space.
- For other ordered keys the single-argument functions sort positions by
  key and index. A suffix minimum or prefix maximum propagates the boundaries.
  Equivalence is defined by `<`. Total space is $O(N)$.


## Methods

| Signature | Behavior | Time |
| --- | --- | --- |
| `template <class Sequence> std::vector<int> distinct_subarray_ends(const Sequence& a)` | Greatest exclusive end for each left boundary. `ends[N] = N`. | $O(N)$ for bytes, $O(N\log N)$ otherwise |
| `template <class Sequence> std::vector<int> distinct_subarray_starts(const Sequence& a)` | Smallest start for each exclusive right boundary. `starts[0] = 0`. | $O(N)$ for bytes, $O(N\log N)$ otherwise |
| `template <class Sequence> std::vector<int> distinct_subarray_ends(const Sequence& a, int alphabet_size)` | Exclusive ends using dense integer keys. | $O(N+A)$ |
| `template <class Sequence> std::vector<int> distinct_subarray_starts(const Sequence& a, int alphabet_size)` | Starts using dense integer keys. | $O(N+A)$ |

## Example

<!-- verify-run -->
```cpp
#include "algo/sequence/distinct_subarray.hpp"
#include <cassert>
#include <string>
#include <vector>

int main() {
    auto ends = m1une::algo::distinct_subarray_ends(std::string("abac"));
    std::vector<int> ids{0, 1, 0, 2};
    assert(ends == m1une::algo::distinct_subarray_ends(ids, 3));
    long long count = 0;
    for (int l = 0; l < 4; ++l) count += ends[l] - l;
    assert(ends[0] == 2 && count == 8);
}
```
