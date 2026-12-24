---
title: Longest palindrome in a range
documentation_of: ../../string/range_longest_palindrome.hpp
---

## Overview

Find the leftmost longest palindromic substring contained in any half-open interval. The index uses $O(N)$ space for prefix and suffix queries and range maxima on [Manacher radii](https://m1une.github.io/m1une_library/string/manacher.hpp). Symbols need equality only. For palindrome checks alone use `manacher` directly.

## Methods

| Signature | Behavior | Time |
| --- | --- | --- |
| `explicit RangeLongestPalindrome(const Sequence& text)` | Compute radii and build both indices. | $O(N)$ |
| `explicit RangeLongestPalindrome(ManacherResult radii)` | Use existing radii. Move them to avoid copying. | $O(N)$ |
| `int size() const` | Return the text length. | $O(1)$ |
| `bool is_palindrome(int l, int r) const` | Check all of `[l,r)`, including the empty range. | $O(1)$ |
| `std::pair<int, int> longest(int l, int r) const` | Return the leftmost optimal interval, or `[l,l)` if empty. | $O(1)$ |

## Query algorithm

The longest palindromic prefix and suffix bound the centers to consider.
A center strictly between them has its entire maximal palindrome inside
the query. Otherwise it would yield a longer prefix or suffix. The best
interior candidate comes from a single leftmost range maximum. Ties go
to the prefix first, then the interior, then the suffix.

For each endpoint, palindromic suffix lengths form descending arithmetic
progressions grouped by equal consecutive differences. A shorter border
of a palindrome also occurs at its beginning, so the groups reuse earlier
endpoints. A directory skips higher base-32 length buckets. A difference $p$ is the least period of the palindrome.
A border of length at least $2p$ has the same least period, so a change
of difference reduces the length to less than two thirds. This bounds
the number of groups per bucket. The index uses fixed-width `int` positions and
requires $2N$ to fit in `int`. The reverse index handles prefixes.

## Example

<!-- verify-run -->
```cpp
#include "string/range_longest_palindrome.hpp"
#include <cassert>
int main() {
    m1une::string::RangeLongestPalindrome index("abbaxcdc");
    assert(index.longest(0, 8) == std::pair(0, 4));
    assert(index.longest(4, 8) == std::pair(5, 8));
    assert(index.is_palindrome(1, 3));
}
```
