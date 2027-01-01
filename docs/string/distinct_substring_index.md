---
title: Distinct substring rank and selection
documentation_of: ../../string/distinct_substring_index.hpp
---

## Overview

Index the distinct nonempty contiguous substrings of one text in lexicographic order. Return half-open intervals without copying the text. Equal substrings at different positions have one rank. The index owns its arrays and retains no reference to the input.

Ordering follows [suffix_array](https://m1une.github.io/m1une_library/string/suffix_array.hpp). Byte strings use unsigned bytes, other sequences use the element order and require consistent equality. Construction uses $O(N)$ space.

## Methods

| Signature | Behavior | Time |
| --- | --- | --- |
| `explicit DistinctSubstringIndex(const Sequence& text)` | Index the input, compressing generic sequences first. | $O(N)$ for byte strings, $O(N\log N)$ otherwise |
| `long long size() const` | Count distinct nonempty substrings. | $O(1)$ |
| `std::pair<int, int> kth(long long k) const` | Return a representative `[l,r)` of zero-based rank `k`, with `0 <= k < size()`. | $O(\log N)$ |
| `long long rank(int l, int r) const` | Find the zero-based rank of `[l,r)`, requiring `l < r`. | $O(\log N)$ |
| `int count_occurrences(int l, int r) const` | Count occurrences of nonempty `[l,r)` including overlaps. | $O(\log N)$ |

## Example

<!-- verify-run -->
```cpp
#include "string/distinct_substring_index.hpp"
#include <cassert>
int main() {
    m1une::string::DistinctSubstringIndex index("ababa");
    assert(index.size() == 9);
    auto [l, r] = index.kth(2);  // "aba"
    assert(r - l == 3 && index.rank(l, r) == 2);
    assert(index.rank(0, 3) == index.rank(2, 5));
    assert(index.count_occurrences(l, r) == 2);
}
```
