---
title: Longest Common Substring
documentation_of: ../../string/longest_common_substring.hpp
---

## Overview

`longest_common_substring(first, second)` finds one longest sequence that occurs
as a contiguous substring of both inputs. It returns the matching half-open
interval in each input.

The implementation builds a suffix array and adjacent LCP array over the two
inputs joined by a unique separator. The separator is distinct from every input symbol.

The two inputs may be string literals of different lengths or containers
with `size()`, `operator[]`, `begin()` and `end()`. Both must use the same
sortable, equality-comparable element type.

## Result

| Field or Method | Description | Complexity |
| --- | --- | --- |
| `int first_left`, `int first_right` | Half-open interval in the first sequence. | $O(1)$ |
| `int second_left`, `int second_right` | Half-open interval in the second sequence. | $O(1)$ |
| `int length() const` | Returns the common substring length. | $O(1)$ |
| `bool empty() const` | Returns whether the length is zero. | $O(1)$ |
| `std::pair<int, int> first_interval() const` | Returns `{first_left, first_right}`. | $O(1)$ |
| `std::pair<int, int> second_interval() const` | Returns `{second_left, second_right}`. | $O(1)$ |

If there is no common nonempty substring, all endpoints are zero. When several
maximum substrings exist, any one of them may be returned.

## Function

| Function | Description | Complexity |
| --- | --- | --- |
| `LongestCommonSubstring longest_common_substring(const First& first, const Second& second)` | Finds one longest common substring. | $O((N + M) \log(N + M))$ |

For two byte strings (`std::string`, `std::string_view` or character
arrays), construction takes $O(N+M+\sigma)$ time and space, where
$\sigma=256$ is the byte alphabet size. Bytes map to symbols 1 through
256 and the separator is zero. When $N+M>38$, the first SA-IS step uses
two bucket arrays of 258 integers each, one entry per possible byte plus
the separator and sentinel. Shorter inputs skip these arrays.
Other sequences use coordinate compression and $O(N+M)$ space.

## Example

```cpp
#include "string/longest_common_substring.hpp"

#include <iostream>
#include <string>

int main() {
    std::string first = "xabxac";
    std::string second = "abcabxabcd";
    auto result = m1une::string::longest_common_substring(first, second);

    std::cout << result.first_left << " " << result.first_right << "\n";
    std::cout << result.second_left << " " << result.second_right << "\n";
}
```
