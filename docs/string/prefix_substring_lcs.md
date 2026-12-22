---
title: Prefix-Substring LCS
documentation_of: ../../string/prefix_substring_lcs.hpp
---

## Overview

`PrefixSubstringLcs` records queries for the length of a longest common
subsequence of `first[0..a)` and `second[b..c)`, then evaluates the complete
batch efficiently. Answers are returned in query insertion order.

The structure uses a seaweed permutation for semi-local LCS and processes the
queries offline. It stores copies of both input sequences. Each sequence must
provide `size()` and `operator[]`, and `first[i] == second[j]` must be valid.

Let $N$ and $M$ be the sequence lengths and $Q$ the number of queries.
Ignore queries with an empty prefix or substring when defining the working
range. Let $P$ be the longest remaining prefix, $A$ the number of distinct
remaining prefix lengths and $W$ the length of the smallest interval covering
all remaining substrings. For example, a single query `(100, 9500, 9600)`
uses $P=W=100$ regardless of the lengths of the unused tails.

## Methods

| Method | Description | Complexity |
| --- | --- | --- |
| `PrefixSubstringLcs(FirstSequence first, SecondSequence second)` | Copies or moves the two sequences. | $O(N + M)$ |
| `int first_size() const` | Returns $N$. | $O(1)$ |
| `int second_size() const` | Returns $M$. | $O(1)$ |
| `int query_count() const` | Returns the number of recorded queries. | $O(1)$ |
| `bool empty() const` | Returns whether no queries are recorded. | $O(1)$ |
| `void reserve(int query_capacity)` | Reserves storage for queries. | $O(Q)$ worst case |
| `void clear()` | Removes all queries while preserving the two sequences. | $O(Q)$ |
| `int add_query(int a, int b, int c)` | Records `LCS(first[0..a), second[b..c))` and returns its insertion-order ID. | Amortized $O(1)$ |
| `std::vector<int> calculate() const` | Returns all recorded answers in insertion order. | $O(PW + (AW+Q)\log(W+2))$ |

`calculate()` uses $O(P + W + Q)$ auxiliary memory. It does not mutate
the object, so it may be called repeatedly. An empty prefix or empty
substring has answer zero. If all queries are empty, the method returns
in $O(1+Q)$ time without comparing symbols.

Indices are zero-based and substring ranges are half-open. A query must satisfy
`0 <= a <= N` and `0 <= b <= c <= M`.

## Example

```cpp
#include "string/prefix_substring_lcs.hpp"

#include <iostream>
#include <string>

int main() {
    std::string first = "abac";
    std::string second = "cababa";
    m1une::string::PrefixSubstringLcs solver(first, second);

    solver.add_query(3, 1, 5);
    solver.add_query(4, 0, 3);
    for (int answer : solver.calculate()) {
        std::cout << answer << "\n";
    }
}
```
