---
title: Run Length Encoding
documentation_of: ../../../algo/sequence/run_length_encoding.hpp
---

## Overview

`m1une::algo::run_length_encoding` compresses consecutive equal values into
`(value, count)` pairs. It reads an iterable container and stores only the
$R$ output runs. Use `m1une::algo::RunLengthIndex` when given a position
in the original sequence and asked where its run starts or ends.

The index needs `size()`, indexed access, equality comparison and a length
that fits in `int`. It owns $O(N+R)$ integers and keeps no copy of the
input values. An empty sequence has zero runs.

## Functions

| Function | Description | Complexity |
| --- | --- | --- |
| `template <typename Container> auto run_length_encoding(const Container& values)` | Returns `std::vector<std::pair<T, long long>>` for consecutive runs, where `T` is the container's value type. | $O(N)$ |
| `template <class Sequence> explicit RunLengthIndex(const Sequence& values)` | Builds the index. | $O(N)$ |
| `int size() const` | Original length. | $O(1)$ |
| `int run_count() const` | Number of runs. | $O(1)$ |
| `int run_id(int i) const` | Zero-based run ID containing position `i`. | $O(1)$ |
| `int run_start(int i) const` | First position of the run containing `i`. | $O(1)$ |
| `int run_end(int i) const` | Exclusive end of the run containing `i`. | $O(1)$ |
| `std::pair<int, int> range(int id) const` | Original half-open interval for run number `id`. | $O(1)$ |

## Example

<!-- verify-run -->
```cpp
#include "algo/sequence/run_length_encoding.hpp"
#include <cassert>
#include <string>

int main() {
    std::string s = "aaabbc";
    auto runs = m1une::algo::run_length_encoding(s);
    // ('a', 3), ('b', 2), ('c', 1)
    m1une::algo::RunLengthIndex index(s);
    assert(index.run_end(1) == 3);
    assert(index.run_start(4) == 3);
    assert(runs[index.run_id(4)].first == 'b');
}
```
