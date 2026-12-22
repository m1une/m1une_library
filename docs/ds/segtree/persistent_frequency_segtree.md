---
title: Persistent Frequency Segment Tree
documentation_of: ../../../ds/segtree/persistent_frequency_segtree.hpp
---

## Overview

`m1une::ds::PersistentFrequencySegtree` stores histograms over integer keys
in `[0, sigma)`. Version zero is empty. Bulk construction makes version `i`
the histogram of `values[0, i)`. Subtracting versions `l` and `r` then gives
the histogram of `[l, r)`. Descending both roots together finds a rank in
one traversal.

## Requirements and behavior

Choose `sigma >= 0`. Compress arbitrary keys first. Let
$H = 1 + \lceil\log_2(\max(1,\mathrm{sigma}))\rceil$.
Each insertion copies at most $H$ nodes and keeps all previous versions.
Storage grows by $O(H)$ per insertion until the object is destroyed.
Version counts, total nodes and the size of each histogram must fit in `int`.

Version IDs are zero-based. `range_freq` returns a signed difference for
any two versions. For `kth_smallest`, every frequency in `after` must be
at least its frequency in `before`. This holds whenever `before` is an
ancestor of `after`. Queries do not create versions.

## Methods

| Method | Description | Complexity |
| --- | --- | --- |
| `explicit PersistentFrequencySegtree(int sigma)` | Creates only the empty version. | $O(1)$ |
| `PersistentFrequencySegtree(int sigma, const std::vector<int>& values)` | Creates all $N+1$ prefix versions. | $O(1+NH)$ |
| `int version_count() const` | Counts all versions, including version zero. | $O(1)$ |
| `int size(int version) const` | Returns total multiplicity. | $O(1)$ |
| `int add(int version, int x, int count = 1)` | Inserts `count > 0` copies of `x` into a new branch and returns its ID. | Amortized $O(H)$ |
| `int range_freq(int before, int after, int lower, int upper) const` | Returns the count in `[lower, upper)` in `after` minus that in `before`. Both bounds lie in `[0, sigma]`. | $O(H)$ |
| `int kth_smallest(int before, int after, int k) const` | Selects rank `0 <= k < size(after) - size(before)` in the difference. | $O(H)$ |

## Example

<!-- verify-run -->
```cpp
#include "ds/segtree/persistent_frequency_segtree.hpp"
#include <cassert>

int main() {
    m1une::ds::PersistentFrequencySegtree tree(6, {4, 1, 4, 2});
    assert(tree.kth_smallest(1, 4, 1) == 2);
    assert(tree.range_freq(0, 4, 2, 5) == 3);
    int branch = tree.add(1, 0, 2);
    assert(tree.kth_smallest(1, branch, 1) == 0);
    assert(tree.size(1) == 1);
}
```
