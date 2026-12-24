---
title: Occurrence Index
documentation_of: ../../../algo/sequence/occurrence_index.hpp
---

## Overview

`m1une::algo::OccurrenceIndex` groups the positions of each value in a static
sequence. Use `positions(l, r, x)` to get the original indices of all matches
in `[l,r)`. The returned span is sorted, so its first, last and k-th positions
are available in constant time after lookup.

Use a [wavelet matrix](https://m1une.github.io/m1une_library/ds/wavelet_matrix/wavelet_matrix.hpp)
when you also need the k-th smallest **value** or a count across a value range.

## Methods

The constructor deduces `T` from `Sequence::value_type`. The input needs
`size()` and indexed access. Keys must be copyable and ordered by `<`.
Equivalent keys share one list. The index owns its data and uses $O(N)$
space. Input indices must fit in `int`. Returned spans borrow the storage of
the index and require it to stay alive and unchanged.

Let $D$ be the number of distinct keys and $F$ the frequency of the queried
key in the entire input.

| Signature | Result | Time |
| --- | --- | --- |
| `template <class Sequence> explicit OccurrenceIndex(const Sequence& values)` | Builds a new index. | $O(N\log N)$ |
| `int size() const` | Input length. | $O(1)$ |
| `std::span<const int> positions(const T& x) const` | All positions of `x`, empty if absent. | $O(\log(D+1))$ |
| `std::span<const int> positions(int l, int r, const T& x) const` | Matching positions in `[l,r)`. | $O(\log(D+1)+\log(F+1))$ |
| `int count(int l, int r, const T& x) const` | Number of matches in `[l,r)`. | $O(\log(D+1)+\log(F+1))$ |
| `int next(int l, const T& x) const` | First match at or after `l`, or `size()`. | $O(\log(D+1)+\log(F+1))$ |
| `int prev(int r, const T& x) const` | Last match strictly before `r`, or `-1`. | $O(\log(D+1)+\log(F+1))$ |

## Example

<!-- verify-run -->
```cpp
#include "algo/sequence/occurrence_index.hpp"
#include <cassert>
#include <string>

int main() {
    m1une::algo::OccurrenceIndex index(std::string("abacaba"));
    auto p = index.positions(1, 6, 'a');
    assert(p.size() == 2 && p[0] == 2 && p[1] == 4);
    assert(index.prev(4, 'a') == 2);
    assert(index.next(4, 'a') == 4);
    assert(index.count(1, 6, 'z') == 0);
}
```
