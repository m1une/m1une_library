---
title: Static Range Inversion Count
documentation_of: ../../../ds/range_query/range_inversion_count.hpp
---

## Overview

`RangeInversionCount<T>` preprocesses a static array and answers inversion
counts for arbitrary subarrays.

For a query `[left, right)`, it returns the number of pairs `(i, j)` satisfying

$$
\mathrm{left}\le i<j<\mathrm{right}
\quad\text{and}\quad
a_i>a_j.
$$

Equal values are not inversions.

## Complexity

| Operation | Complexity |
| --- | --- |
| Construction | $O(N\sqrt N)$ time |
| `query(left, right)` | $O(\sqrt N)$ |

Values require a strict weak ordering under `<`. The length must fit in `int`.
The structure uses $O(N + N\sqrt N / 64)$ machine words with packed 64-bit
masks. Construction also uses $O(N)$ temporary words.

## How It Works

Assign a unique rank to each position by sorting on value, breaking ties by
index. This preserves the order of equal elements. Split the array into
blocks of size $\Theta(\sqrt N)$.

* A triangular table stores inversion counts for consecutive complete blocks.
* At each block boundary a bitvector marks all ranks to its left. Subtracting
  two prefix ranks counts elements smaller than a given rank in complete
  blocks.
* Each block stores its indices in rank order, prefix and suffix inversion
  counts, and local rank masks. These handle the two partial blocks with one
  merge, or subtract the omitted prefix for a range inside a single block.

Each element also stores a 64-bit mask of inversions with the previous
64 positions. A query spanning up to 65 elements uses one population count
per position, even when it crosses a block boundary.

## Methods

| Method | Complexity | Description |
| --- | --- | --- |
| `RangeInversionCount()` | $O(1)$ | Constructs an empty structure. |
| `explicit RangeInversionCount(const std::vector<T>& values)` | $O(N\sqrt N)$ | Builds the static structure. |
| `long long query(int left, int right) const` | $O(\sqrt N)$ | Returns inversions in `[left, right)`. |
| `long long inversion_count(int left, int right) const` | $O(\sqrt N)$ | Alias of `query`. |
| `int size() const` | $O(1)$ | Returns the array size. |
| `bool empty() const` | $O(1)$ | Returns whether the array is empty. |
| `int block_size() const` | $O(1)$ | Returns the selected decomposition block size. |

## Example

```cpp
#include "ds/range_query/range_inversion_count.hpp"

#include <iostream>
#include <vector>

int main() {
    std::vector<int> values = {3, 1, 4, 1, 5};
    m1une::ds::RangeInversionCount<int> inversions(values);

    std::cout << inversions.query(0, 5) << "\n"; // 3
    std::cout << inversions.query(1, 4) << "\n"; // 1
}
```
