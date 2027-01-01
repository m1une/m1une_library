---
title: Levenshtein Distance
documentation_of: ../../string/levenshtein_distance.hpp
---

## Overview

`levenshtein_distance(first, second)` returns the minimum number of single-element
edits needed to transform one sequence into the other. Each insertion, deletion,
or substitution costs one.

The function works with indexable sequences such as `std::string` and
`std::vector<int>`. Both sequences must provide `size()` and equality-comparable
elements.

## Function

```cpp
template <class Sequence1, class Sequence2>
int levenshtein_distance(
    const Sequence1& first,
    const Sequence2& second);

template <class Sequence1, class Sequence2>
int levenshtein_distance(
    const Sequence1& first,
    const Sequence2& second,
    int max_distance);
```

| Function | Description | Complexity |
| --- | --- | --- |
| `template <class Sequence1, class Sequence2> std::vector<std::vector<int>> levenshtein_distance_dp(const Sequence1& a, const Sequence2& b)` | Returns edit distances for all prefix pairs. | $O(NM)$ time and memory. |
| `levenshtein_distance(first, second)` | Returns the unit-cost edit distance. | For bytes, $O(\sigma+LS/w)$ time and $O(\sigma+DS/w)$ space. Otherwise $O(NM)$ time and $O(S)$ space. |
| `levenshtein_distance(first, second, max_distance)` | Returns the distance if it is at most $K$ and $K+1$ otherwise. | $O(K(N+M))$ time for $K>0$ and $O(\min(N,M,K))$ memory. |

Let $L=\max(N,M)$ and $S=\min(N,M)$. When both sequences have the same
one-byte integral element type, the unbounded distance uses Myers'
bit-vector algorithm. It packs $w=64$ differences per word. Even for two
one-byte inputs it initializes a lookup table of $\sigma=256$ integers
(1 KiB with 32-bit `int`). Each of the $D$ distinct bytes in the shorter
sequence gets one mask. Absent bytes share a zero mask. An empty input
skips the table, as do the bounded overload and ordinary row DP.
Mixed element types and other equality-comparable values use row DP.

Empty sequences are supported. In particular, the distance from an empty
sequence to a sequence of length $N$ is $N$.

Use the bounded overload when only distances up to `max_distance` matter, or
when the distance is known to be at most that value. It evaluates only the
width-$2K+1$ diagonal band that can contain an edit sequence of at most $K$
operations. `max_distance` must be nonnegative. For $K=0$, the algorithm
checks equality in $O(N+M)$ time and $O(1)$ space.

## Prefix queries

The full table is available on request. Entry `dp[i][j]` compares `a[0,i)`
and `b[0,j)`. Row zero contains the insertion costs and column zero the
deletion costs. The distance-only overloads keep their compact working rows.

<!-- verify-run -->
```cpp
#include "string/levenshtein_distance.hpp"
#include <cassert>

int main() {
    auto dp = m1une::string::levenshtein_distance_dp("kitten", "sitting");
    assert(dp[0][3] == 3 && dp[3][3] == 1 && dp[6][7] == 3);
}
```

## Example

```cpp
#include "string/levenshtein_distance.hpp"

#include <iostream>
#include <string>

int main() {
    std::string first = "kitten";
    std::string second = "sitting";

    std::cout << m1une::string::levenshtein_distance(first, second, 3) << "\n";
    // 3: substitute k -> s, substitute e -> i, then insert g.
}
```

## Restoring the edits

Use Hirschberg with unit insertion, deletion and replacement costs. Equal symbols are skipped. Each `LevenshteinEdit` stores a `Type` and the lengths `i, j` of the original input and target prefixes consumed before this edit. Apply edits in order at position `j` of the current sequence. Insert and replace use `second[j]`. Erase and replace consume `first[i]`.

Working memory is $O(\min(N,M) + \log(N+M))$ beyond the returned edits. Distance-only queries never construct this script.

| Signature | Behavior | Time |
| --- | --- | --- |
| `std::vector<LevenshteinEdit> levenshtein_edit_script(const A& first, const B& second)` | Return one optimal sequence of edits, without unchanged positions. | $O(NM)$ |

<!-- verify-run -->
```cpp
#include "string/levenshtein_distance.hpp"
#include <cassert>
#include <string>
int main() {
    using namespace m1une::string;
    using Type = LevenshteinEdit::Type;
    std::string s = "kitten", t = "sitting";
    auto edits = levenshtein_edit_script(s, t);
    for (auto [type, i, j] : edits) {
        if (type == Type::Erase) s.erase(j, 1);
        if (type == Type::Insert) s.insert(j, 1, t[j]);
        if (type == Type::Replace) s[j] = t[j];
    }
    assert(s == t && edits.size() == 3);
}
```
