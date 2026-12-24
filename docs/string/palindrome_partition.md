---
title: Minimum palindrome partition
documentation_of: ../../string/palindrome_partition.hpp
---

## Overview

Split a sequence into the fewest nonempty palindromes. The empty sequence needs zero pieces. Only the restoration call allocates predecessors. The DP groups palindromic suffixes by their length difference along [Eertree](https://m1une.github.io/m1une_library/string/eertree.hpp) series links.

The default alphabet is lowercase English. Set `<A, F>` to accept codes in `[F,F+A)`, or pass an existing `Eertree<A, F>`. For fixed alphabet size the space is $O(N)$. Building a new tree takes $O(AN)$ time and space for variable alphabet size. The table assumes fixed $A$.

## Methods

| Signature | Behavior | Time |
| --- | --- | --- |
| `int minimum_palindrome_partition_count(const Sequence& text)` | Minimum number of pieces. | $O(N\log(N+1))$ |
| `std::vector<int> minimum_palindrome_partition_dp(const Sequence& text)` | Minimum for every prefix `[0,i)`, including `dp[0] = 0`. | $O(N\log(N+1))$ |
| `std::vector<std::pair<int, int>> minimum_palindrome_partition(const Sequence& text)` | One optimal partition as half-open intervals in input order. | $O(N\log(N+1))$ |
| `int minimum_palindrome_partition_count(const Eertree<A, F>& tree)` | Minimum using an existing tree. | $O(N\log(N+1))$ |
| `std::vector<int> minimum_palindrome_partition_dp(const Eertree<A, F>& tree)` | Prefix costs using an existing tree. | $O(N\log(N+1))$ |
| `std::vector<std::pair<int, int>> minimum_palindrome_partition(const Eertree<A, F>& tree)` | Restore using an existing tree. | $O(N\log(N+1))$ |

## Example

<!-- verify-run -->
```cpp
#include "string/palindrome_partition.hpp"
#include <cassert>
int main() {
    using namespace m1une::string;
    auto dp = minimum_palindrome_partition_dp("aab");
    assert(dp == std::vector<int>({0, 1, 1, 2}));
    auto parts = minimum_palindrome_partition("aab");
    assert(parts.size() == 2 && parts[0] == std::pair(0, 2));
    std::vector<int> x = {0, 1, 0};
    assert((minimum_palindrome_partition_count<2, 0>(x) == 1));
}
```
