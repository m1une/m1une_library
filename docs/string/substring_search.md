---
title: Substring Search in a Text Interval
documentation_of: ../../string/substring_search.hpp
---

## Overview

`m1une::string::SubstringSearch<Sequence>` counts overlapping matches fully
contained in a half-open text interval and locates a match in **text order**.
It indexes the suffix starts with a
[wavelet matrix](https://m1une.github.io/m1une_library/ds/wavelet_matrix/wavelet_matrix.hpp).
For global counts and suffix ranks alone,
[LongestCommonExtension](https://m1une.github.io/m1une_library/string/longest_common_extension.hpp#pattern-search)
provides the same pattern search with less preprocessing.

## Requirements and behavior

`Sequence` defaults to `std::string`. It must support random access, iteration
and `size()`. Symbols need consistent equality and ordering. Use the same
alphabet for the pattern. Strings and string views use unsigned byte order
and support patterns of `std::vector<unsigned char>` with the same byte values.
Character-array patterns omit one trailing null, preserving embedded nulls.
A `std::string_view` text must remain valid and unchanged during use.

For text length $N$ and pattern length $M$, use `0 <= l <= r <= N`.
A nonempty match at `i` requires `l <= i` and `i + M <= r`. An empty pattern
matches all $r-l+1$ boundaries, including `r`. Suffix ranks refer only to the
$N$ nonempty suffixes, so `equal_range("")` returns `[0, N)`.

## Methods

Construction uses $O(N)$ words plus $O(N\log N)$ bits for the wavelet matrix.
All queries use constant extra space and leave the index unchanged.

| Method | Result | Time |
| --- | --- | --- |
| `explicit SubstringSearch(Sequence sequence)` | Builds an index on the supplied text. | $O(N\log N)$ |
| `int size() const` | Text length. | $O(1)$ |
| `const LongestCommonExtension<Sequence>& lce() const` | Gives access to the suffix array, ranks, LCP array and LCE queries. | $O(1)$ |
| `template <class Pattern> std::pair<int, int> equal_range(const Pattern& pattern) const` | Half-open range of matching suffix ranks, empty on a miss. | $O(M+\log N)$ |
| `template <class Pattern> int count_occurrences(const Pattern& pattern) const` | Count in the whole text. | $O(M+\log N)$ |
| `template <class Pattern> int count_occurrences(const Pattern& pattern, int l, int r) const` | Count in `[l, r)`. | $O(M+\log N)$ |
| `template <class Pattern> int first_occurrence(const Pattern& pattern, int l, int r) const` | Leftmost starting position, or `-1`. | $O(M+\log N)$ |
| `template <class Pattern> int kth_occurrence(const Pattern& pattern, int l, int r, int k) const` | Zero-based `k`-th starting position, or `-1` if absent. Requires `k >= 0`. | $O(M+\log N)$ |

## Example

<!-- verify-run -->
```cpp
#include "string/substring_search.hpp"
#include <cassert>
#include <vector>

int main() {
    m1une::string::SubstringSearch text("banana");
    assert(text.count_occurrences("ana") == 2);
    assert(text.count_occurrences("ana", 0, 5) == 1);
    assert(text.first_occurrence("ana", 2, 6) == 3);
    assert(text.kth_occurrence("ana", 0, 6, 1) == 3);
    auto [l, r] = text.equal_range("ana");
    assert(r - l == 2 && text.lce().suffix_array()[l] == 3);

    m1une::string::SubstringSearch numbers(std::vector<int>{2, -1, 2, -1});
    assert(numbers.first_occurrence(std::vector<int>{2, -1}, 1, 4) == 2);
}
```
