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

Let $N$ = `size()`.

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
| `int compare_suffix(int i, int j) const` | Lexicographically compares suffixes. | $O(1)$ |
| `int compare(int l1, int r1, int l2, int r2) const` | Lexicographically compares two half-open substrings. | $O(1)$ |

`longest_common_extension(i, i)` returns $N - i$. Positions `i` and `j` may be
$N$, representing the empty suffix. Other indices must be in `[0, N]`.

`compare_suffix` and `compare` return `-1`, `0`, or `1`.

The memory usage is $O(N)$.

## Example

```cpp
#include "string/longest_common_extension.hpp"

#include <iostream>
#include <string>

int main() {
    std::string text = "banana";
    m1une::string::LongestCommonExtension<> extension(text);

    std::cout << extension.longest_common_extension(1, 3) << "\n"; // 3
    std::cout << extension.compare(1, 4, 3, 6) << "\n";            // 0
}
```
