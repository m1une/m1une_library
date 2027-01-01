---
title: Longest Common Subsequence
documentation_of: ../../string/longest_common_subsequence.hpp
---

## Overview

`longest_common_subsequence(first, second)` finds one longest sequence that is
a subsequence of both inputs. The returned object stores matched index pairs,
so the values can be recovered from either input.

Use `longest_common_subsequence_length(first, second)` when only the length is
needed. It avoids storing the full DP table.

`FirstSequence` and `SecondSequence` must provide `size()` and `operator[]`.
The expression `first[i] == second[j]` must be valid. For example, two
`std::vector<long long>` inputs work directly. Character arrays ignore one
trailing null terminator and preserve embedded nulls.

## Result

| Field or Method | Description | Complexity |
| --- | --- | --- |
| `std::vector<std::pair<int, int>> matches` | Matched index pairs in increasing order. | $O(1)$ |
| `int length() const` | Returns the LCS length. | $O(1)$ |
| `bool empty() const` | Returns whether the length is zero. | $O(1)$ |
| `std::vector<int> first_indices() const` | Returns matched indices in the first sequence. | $O(L)$ |
| `std::vector<int> second_indices() const` | Returns matched indices in the second sequence. | $O(L)$ |
| `std::vector<T> values_from_first(first) const` | Returns the matched values from the first sequence. | $O(L)$ |
| `std::vector<T> values_from_second(second) const` | Returns the matched values from the second sequence. | $O(L)$ |

Here $L$ is the LCS length. If several longest subsequences exist, any one of
them may be returned.

## Functions

Let $N$ and $M$ be the lengths of the first and second sequences. The table
gives the general bounds. Byte strings can use the faster paths below.

| Function | Description | Complexity |
| --- | --- | --- |
| `int longest_common_subsequence_length(const FirstSequence& first, const SecondSequence& second)` | Returns the LCS length. | $O(NM)$ time, $O(\min(N, M))$ memory |
| `template <class A, class B> std::vector<int> longest_common_subsequence_prefix_lengths(const A& first, const B& second)` | Last row only. Entry j compares all of first with `second[0,j)`. | $O(NM)$ time and $O(M)$ memory |
| `std::vector<std::vector<int>> longest_common_subsequence_dp(const FirstSequence& first, const SecondSequence& second)` | Returns all prefix lengths. Entry `dp[i][j]` is the LCS length of `first[0,i)` and `second[0,j)`. | $O(NM)$ time and memory |
| `LongestCommonSubsequence longest_common_subsequence(const FirstSequence& first, const SecondSequence& second)` | Returns one LCS as matched index pairs. | $O(NM)$ time and memory |

### Bit-parallel DP for byte strings

**Each bit-parallel call initializes a lookup table of $\sigma=256$ integers**
(1 KiB with 32-bit `int`), even if the input contains only one distinct
byte. The table maps byte values to masks. Only the $D$ distinct bytes
in the column sequence get a mask, and the DP uses one more packed row.

For two byte strings (`std::string`, `std::string_view` or character arrays),
let $S=\min(N,M)$ and $w=64$ bits per word.

| Function | When bit-parallel DP runs | Column sequence | Time | Extra space beyond the result |
| --- | --- | --- | --- | --- |
| `longest_common_subsequence_length` | $S\ge 64$ | Shorter input (second on ties) | $O(\sigma+NM/w)$ | $O(\sigma+DS/w)$ |
| `longest_common_subsequence_prefix_lengths` | $N\ge 16$ and $M\ge 64$ | Second input | $O(\sigma+M+(N+D)M/w)$ | $O(\sigma+DM/w)$ |

Below these thresholds, both functions skip the lookup table and use ordinary
row DP for nonempty inputs. For example, with $N=M=64$ and only one distinct
byte, the length query uses 256 `int` entries plus two 64-bit words. With
$N=M=32$ it uses just one row of 33 `int` entries. The full-table functions
`longest_common_subsequence_dp` and `longest_common_subsequence` always
skip the byte lookup table.

**Work per row.** With two 4096-byte strings, a length query visits
at most 64 packed words per row, or 262,144 word iterations across
all rows. Ordinary row DP updates 16,777,216 cells. The packed loop
skips a row entirely when its byte is absent from the column sequence.

## Prefix queries

Use `longest_common_subsequence_prefix_lengths` to obtain the final row
directly. The second input always provides the columns, including when
it is longer. The bit-parallel version expands the packed increments by
prefix summation to produce $M+1$ integers.
The length-only API skips that expansion and keeps the shorter input
as the column sequence.

The table has `N + 1` rows and `M + 1` columns. Row zero and column zero
represent empty prefixes. Each lookup takes $O(1)$. For offline queries
where the second range may start later, see
[Prefix-Substring LCS](https://m1une.github.io/m1une_library/string/prefix_substring_lcs.hpp).

<!-- verify-run -->
```cpp
#include "string/longest_common_subsequence.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<int> a{1, 3, 2, 4}, b{3, 1, 2};
    auto last = m1une::string::longest_common_subsequence_prefix_lengths(a, b);
    std::vector<int> expected{0, 1, 1, 2};
    assert(last == expected);
    const auto dp = m1une::string::longest_common_subsequence_dp(a, b);
    assert(last == dp.back());
    assert(dp[0][3] == 0);
    assert(dp[2][2] == 1);
    assert(dp[3][3] == 2);
    assert(dp.back().back() == m1une::string::longest_common_subsequence_length(a, b));
}
```

## Example

```cpp
#include "string/longest_common_subsequence.hpp"

#include <iostream>
#include <string>

int main() {
    std::string first = "abcbdab";
    std::string second = "bdcaba";
    auto result = m1une::string::longest_common_subsequence(first, second);

    std::cout << result.length() << "\n"; // 4
    for (char value : result.values_from_first(first)) {
        std::cout << value;
    }
    std::cout << "\n";
}
```

## Low memory and sparse matches

Choose Hirschberg for restoration when the full table is too large. It keeps
two rows and a logarithmic recursion stack. For byte strings, each forward
or reverse pass over at least 16 rows and 128 columns uses bit-parallel DP
and initializes its own 256-entry lookup table. The passes run sequentially.
The two rows and temporary masks together
take $O(\min(N,M))$ space for a fixed byte alphabet. Overlapping ties can
yield different valid indices from full-table restoration.

Hunt–Szymanski is useful for permutations or large alphabets. Let $R$ count all equal pairs of positions and $M$ be the second length. Equality must agree with the strict weak ordering of the common element type after conversion. The common type must preserve equality. If the second element type needs
conversion, the second sequence must also provide `begin()` and `end()`.
The length query needs $O(M)$ space. Restoration needs up to $O(M+R)$ space. If most symbols match, prefer the regular length function or linear-space restoration.

| Signature | Behavior | Time |
| --- | --- | --- |
| `LongestCommonSubsequence longest_common_subsequence_linear_space(const A& first, const B& second)` | Return matched index pairs using Hirschberg. | $O(NM)$ |
| `int sparse_longest_common_subsequence_length(const A& first, const B& second)` | Length without a predecessor history. | $O((N+M+R)\log M)$ |
| `LongestCommonSubsequence sparse_longest_common_subsequence(const A& first, const B& second)` | Restore via a strictly increasing subsequence of match positions. | $O((N+M+R)\log M)$ |

<!-- verify-run -->
```cpp
#include "string/longest_common_subsequence.hpp"
#include <cassert>
int main() {
    using namespace m1une::string;
    std::vector<int> a = {9, 3, 7, 3}, b = {3, 9, 7, 3};
    auto x = longest_common_subsequence_linear_space(a, b);
    auto y = sparse_longest_common_subsequence(a, b);
    assert(x.length() == 3 && y.length() == 3);
    assert(y.values_from_first(a) == y.values_from_second(b));
    assert(sparse_longest_common_subsequence_length(a, b) == 3);
}
```
