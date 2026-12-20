---
title: Static Range Mode Query
documentation_of: ../../../ds/range_query/static_range_mode_query.hpp
---

## Overview

`StaticRangeModeQuery<T>` preprocesses a static array and finds a mode of any
nonempty subarray `[left, right)`. A query returns the mode and its frequency.
If several values have maximum frequency, any one of them may be returned.

The array is divided into blocks of size $\lceil\sqrt N\rceil$. The structure
stores a mode and its frequency for every range of complete blocks. It also
stores the sorted positions of each distinct value.

A query starts with the best frequency $f$ in the complete blocks. Any
value that improves it must occur in a partial block at either end. For
each position in the left partial block, check whether the occurrence $f$
steps ahead is still in the query. Do the symmetric check backwards on the
right. Each successful check increases $f$, so there are at most as many
increases as there are positions in the two partial blocks.

## Requirements

`T` must support `<` and equality consistently. The values are coordinate
compressed during construction. The input array is not modified.

## Complexity

| Operation | Time | Memory |
| --- | --- | --- |
| Construction | $O(N\sqrt N)$ | $O(N)$ |
| Query | $O(\sqrt N)$ | $O(1)$ extra space |

## Methods

| Method | Complexity | Description |
| --- | --- | --- |
| `StaticRangeModeQuery()` | $O(1)$ | Constructs an empty structure. |
| `explicit StaticRangeModeQuery(const std::vector<T>& values)` | $O(N\sqrt N)$ | Builds the static structure. |
| `result_type query(int left, int right) const` | $O(\sqrt N)$ | Returns `{mode, frequency}` for nonempty `[left, right)`. |
| `result_type mode(int left, int right) const` | $O(\sqrt N)$ | Alias of `query`. |
| `int size() const` | $O(1)$ | Returns the array size. |
| `bool empty() const` | $O(1)$ | Returns whether the array is empty. |
| `int block_size() const` | $O(1)$ | Returns the selected block size. |

`result_type` is `std::pair<T, int>`. Both query methods are read-only and
allocate no workspace.

## Example

```cpp
#include "ds/range_query/static_range_mode_query.hpp"

#include <iostream>
#include <vector>

int main() {
    std::vector<int> values = {1, 2, 2, 3, 3, 3};
    m1une::ds::StaticRangeModeQuery<int> modes(values);

    auto answer = modes.query(1, 6);
    std::cout << answer.first << " " << answer.second << "\n"; // 3 3
}
```
