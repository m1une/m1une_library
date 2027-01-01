---
title: Suffix Array and LCP Array
documentation_of: ../../string/suffix_array.hpp
---

## Overview

A suffix array lists every suffix starting position in lexicographic order.
Together with the LCP array, it is useful for substring counting, repeated
substrings, lexicographic queries, and offline pattern matching.

SA-IS builds the suffix array in linear time for byte strings. Small inputs
use direct comparison or doubling. For integer keys with a known small
upper bound, pass it explicitly to skip coordinate compression.
`lcp_array` uses Kasai's algorithm and runs in $O(N)$.

`suffix_array` supports `std::string` and other indexable sequences whose
elements are sortable. String bytes are compared as unsigned characters.

## Requirements

$N$ is the input length. The input must support `size()` and indexed access.
All returned positions and LCP lengths refer to the original sequence; the
empty suffix at position $N$ is not included in the suffix array.

Generic suffix-array construction also needs iterators `begin()` and `end()`,
and element comparisons `<` and `==` must agree. `lcp_array` requires the suffix
array of this same sequence, not just an arbitrary permutation of its indices.
The length including the sentinel must fit in `int`. For the bounded overload
require `0 <= upper <= INT_MAX - 2` and each key in `[0, upper]`.
It uses $O(N+\mathrm{upper})$ auxiliary space. Other overloads use $O(N)$.

The first SA-IS step uses two integer arrays indexed by symbol. For byte
strings each has 257 entries (256 byte values and a sentinel), even if the text
uses only one distinct byte. For bounded integers each has `upper + 2`
entries. Inputs of length $N<40$ skip these arrays.

## Functions

| Function | Description | Complexity |
| --- | --- | --- |
| `std::vector<int> suffix_array(const std::string& text)` | Sorts suffixes by unsigned bytes, including embedded zeroes. | $O(N)$ |
| `std::vector<int> suffix_array(std::string_view text)` | Sorts a byte view. | $O(N)$ |
| `template <std::size_t N> std::vector<int> suffix_array(const char (&text)[N])` | Omits one final null if present. | $O(N)$ |
| `std::vector<int> suffix_array(const std::vector<int>& sequence, int upper)` | Sorts integer keys using an inclusive upper bound. | $O(N+\mathrm{upper})$ |
| `template <class Sequence> std::vector<int> suffix_array(const Sequence& sequence)` | Returns suffix starting positions in lexicographic order. | $O(N \log N)$ |
| `template <class Sequence> std::vector<int> lcp_array(const Sequence& sequence, const std::vector<int>& suffixes)` | Returns LCP lengths of adjacent suffixes. The result has length `max(N - 1, 0)`. | $O(N)$ |

For `lcp = lcp_array(s, sa)`, `lcp[i]` is the longest common prefix length of
suffixes `s[sa[i]..]` and `s[sa[i + 1]..]`.

## Example

```cpp
#include "string/suffix_array.hpp"

#include <iostream>
#include <string>

int main() {
    std::string text = "banana";
    auto suffixes = m1une::string::suffix_array(text);
    auto lcp = m1une::string::lcp_array(text, suffixes);

    for (int position : suffixes) std::cout << position << " ";
    std::cout << "\n"; // 5 3 1 0 4 2
}
```
