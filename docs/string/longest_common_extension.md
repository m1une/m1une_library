---
title: Longest Common Extension
documentation_of: ../../string/longest_common_extension.hpp
---

## Overview

`LongestCommonExtension` is a static structure for longest-common-extension
queries on one sequence. It returns the longest common prefix length of suffixes
starting at two positions, which is useful for substring comparison, runs,
repetitions, and suffix-array based string problems.

The implementation builds a [suffix array](https://m1une.github.io/m1une_library/string/suffix_array.hpp)
and stores adjacent LCP lengths in [Linear RMQ](https://m1une.github.io/m1une_library/ds/range_query/linear_rmq.hpp). Queries are deterministic and do not use hashing.

`Sequence` must provide `size()`, `operator[]`, `begin()`, and `end()`.
Elements must be sortable for construction. Both comparison methods use the
same order as `suffix_array()`. In particular, `std::string` and
`std::string_view` compare bytes as unsigned values on every platform.

## Methods

Let $N$ = `size()` and $M$ be the pattern length.

| Method | Description | Complexity |
| --- | --- | --- |
| `LongestCommonExtension()` | Creates an empty structure. | $O(1)$ |
| `LongestCommonExtension(const Sequence& sequence)` | Copies `sequence` and builds the structure. | $O(N)$ for `std::string` and `std::string_view`, $O(N \log N)$ otherwise |
| `LongestCommonExtension(Sequence&& sequence)` | Moves `sequence` and builds the structure. | $O(N)$ for `std::string` and `std::string_view`, $O(N \log N)$ otherwise |
| `int size() const` | Returns $N$. | $O(1)$ |
| `bool empty() const` | Returns whether $N = 0$. | $O(1)$ |
| `const Sequence& sequence() const` | Returns the stored sequence. | $O(1)$ |
| `const std::vector<int>& suffix_array() const` | Returns suffix starts in lexicographic order. | $O(1)$ |
| `const std::vector<int>& rank() const` | Returns inverse suffix-array ranks. | $O(1)$ |
| `const std::vector<int>& lcp_array() const` | Returns adjacent suffix LCP lengths. | $O(1)$ |
| `int longest_common_extension(int i, int j) const` | Returns `LCP(sequence[i..], sequence[j..])`. | $O(1)$ |
| `int longest_common_extension(int i, int j, int limit) const` | Returns `min(longest_common_extension(i, j), limit)`. | $O(1)$ |
| `int lcp(int i, int j) const` | Alias of `longest_common_extension(i, j)`. | $O(1)$ |
| `int operator()(int i, int j) const` | Alias of `longest_common_extension(i, j)`. | $O(1)$ |
| `template <class Pattern> std::pair<int, int> equal_range(const Pattern& pattern) const` | Half-open range of suffix ranks beginning with the pattern. | $O(M+\log N)$ |
| `template <class Pattern> int count_occurrences(const Pattern& pattern) const` | Number of matches, including overlaps. | $O(M+\log N)$ |
| `int compare_suffix(int i, int j) const` | Lexicographically compares suffixes. | $O(1)$ |
| `int compare(int l1, int r1, int l2, int r2) const` | Lexicographically compares two half-open substrings. | $O(1)$ |

`longest_common_extension(i, i)` returns $N - i$. Positions `i` and `j` may be
$N$, representing the empty suffix. Other indices must be in `[0, N]`.

`compare_suffix` and `compare` return `-1`, `0`, or `1`.

The memory usage is $O(N)$.

## Pattern search

`equal_range` returns insertion ranks `[p, p)` on a miss. For an empty pattern
it returns `[0, N)`, covering the stored suffixes. `count_occurrences` includes
the extra boundary after the text, giving $N+1$ matches for an empty pattern.
Use comparable symbols from the same alphabet as the text. For a
`std::string` or `std::string_view` text, both equality and ordering read
plain `char` as unsigned bytes. A pattern of type `std::vector<unsigned char>`
can therefore match all 256 bytes. Integer keys outside 0 through 255
keep their numeric values. Character-array
patterns drop one trailing null and retain embedded nulls.

The binary search remembers the longest matched prefix. A suffix LCP query
either determines the next comparison or lets the scan resume at the first
unmatched position. Searching uses constant additional space. For matches
restricted to a text interval, use [SubstringSearch](https://m1une.github.io/m1une_library/string/substring_search.hpp).

## Example

```cpp
#include "string/longest_common_extension.hpp"

#include <iostream>
#include <string>

int main() {
    std::string text = "banana";
    m1une::string::LongestCommonExtension<> extension(text);

    auto [l, r] = extension.equal_range("ana");
    std::cout << r - l << "\n"; // 2
    std::cout << extension.longest_common_extension(1, 3) << "\n"; // 3
    std::cout << extension.compare(1, 4, 3, 6) << "\n";            // 0
}
```
