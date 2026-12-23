---
title: Mod of Linear
documentation_of: ../../math/mod_of_linear.hpp
---

## Overview

For $0\le i<n$, let $y_i=(ai+b)\bmod m$ be the least nonnegative
remainder. The functions in `m1une::math` work directly on the four
parameters without enumerating the sequence. Negative `a` and `b` are
allowed. All functions take $O(1)$ extra space.

Use `min_of_mod_of_linear` and `max_of_mod_of_linear` for values, or
`argmin_of_mod_of_linear` and `argmax_of_mod_of_linear` for their first
positions. To find an occurrence of a specific value $v$, search the
residue interval $[v,v+1)$.

## Functions

The common arguments satisfy `n >= 0` and `m > 0`. Extrema and their
positions require `n > 0`. Bounds `0 <= l <= r <= m` refer to **residues**.
The count includes every occurrence. Both position searches return `-1`
if no index matches. An empty sequence has count and sum zero.
In the two sums of `k` terms, `0 <= k <= n` is a count. Equal residues are
taken as many times as needed. All sums are exact. Let $C=2+n+m$ in the
complexity bounds for the conditional and ranked sums.

| Function | Result | Time |
| --- | --- | --- |
| `long long min_of_mod_of_linear(long long n, long long m, long long a, long long b)` | Minimum residue. | $O(\log m)$ |
| `long long max_of_mod_of_linear(long long n, long long m, long long a, long long b)` | Maximum residue. | $O(\log m)$ |
| `long long argmin_of_mod_of_linear(long long n, long long m, long long a, long long b)` | First index of the minimum. | $O(\log m)$ |
| `long long argmax_of_mod_of_linear(long long n, long long m, long long a, long long b)` | First index of the maximum. | $O(\log m)$ |
| `__int128_t sum_of_mod_of_linear(long long n, long long m, long long a, long long b)` | Exact sum of the residues. | $O(\log m)$ |
| `long long count_mod_of_linear(long long n, long long m, long long a, long long b, long long l, long long r)` | Number of indices with $l\le y_i<r$. | $O(\log m)$ |
| `__int128_t range_sum_mod_of_linear(long long n, long long m, long long a, long long b, long long l, long long r)` | Sum of all residues in `[l, r)`. | $O(\log C)$ |
| `__int128_t sum_k_smallest_mod_of_linear(long long n, long long m, long long a, long long b, long long k)` | Sum of the smallest `k` residues. | $O(\log^2 m + \log C)$ |
| `__int128_t sum_k_largest_mod_of_linear(long long n, long long m, long long a, long long b, long long k)` | Sum of the largest `k` residues. | $O(\log^2 m + \log C)$ |
| `long long first_mod_of_linear(long long n, long long m, long long a, long long b, long long l, long long r)` | First matching index. | $O(\log m)$ |
| `long long last_mod_of_linear(long long n, long long m, long long a, long long b, long long l, long long r)` | Last matching index. | $O(\log m)$ |
| `long long kth_smallest_mod_of_linear(long long n, long long m, long long a, long long b, long long k)` | Value at zero-based rank `k` after sorting with duplicates. Requires `0 <= k < n`. | $O(\log^2 m)$ |

For an **index** interval $[L,R)$, use `n = R - L` and replace `b` by
`(__int128_t(a) * L + b) % m`. Add `L` to each successful index result.
The length must fit in `long long`.

## Example

<!-- verify-run -->
```cpp
#include "math/mod_of_linear.hpp"
#include <cassert>

int main() {
    using namespace m1une::math;
    // 4, 1, 8, 5, 2, 9, 6
    assert(min_of_mod_of_linear(7, 10, -3, 4) == 1);
    assert(argmax_of_mod_of_linear(7, 10, -3, 4) == 5);
    assert(sum_of_mod_of_linear(7, 10, -3, 4) == 35);
    assert(count_mod_of_linear(7, 10, -3, 4, 2, 6) == 3);
    assert(range_sum_mod_of_linear(7, 10, -3, 4, 2, 6) == 11);
    assert(sum_k_smallest_mod_of_linear(7, 10, -3, 4, 3) == 7);
    assert(sum_k_largest_mod_of_linear(7, 10, -3, 4, 2) == 17);
    assert(first_mod_of_linear(7, 10, -3, 4, 2, 6) == 0);
    assert(last_mod_of_linear(7, 10, -3, 4, 2, 6) == 4);
    assert(kth_smallest_mod_of_linear(7, 10, -3, 4, 2) == 4);
}
```

## How it works

After normalizing $a,b$ into $[0,m)$, the minimum is either $b$ or the
first residue after crossing a multiple $qm$. For $a>0$, that residue
is $(b-qm)\bmod a$. Traversing the positive quotients in reverse gives
a new progression with step $m\bmod a$ and modulus $a$. The moduli
therefore decrease as in Euclid's algorithm.

Let $g=\gcd(a,m)$. Reachable residues over a full period differ by $g$.
Their first indices form a modular progression modulo $m/g$, using the
inverse of $a/g$ for the step. Minimizing this progression finds the first
hit of a residue interval. Reversing the input gives the last hit.

For counts, shifting $ai+b$ by $m-x$ increases its quotient by one exactly
when $y_i\ge x$. Two
[floor sums](https://m1une.github.io/m1une_library/math/number_theory.hpp#floor-sum)
give an interval count. Binary search on the residue gives the requested
rank. The sum uses unsigned 128-bit arithmetic for cancellation and fits
in signed 128 bits because it is at most $n(m-1)$.

For conditional sums, write $ai+b=mq_i+y_i$ and let
$h_i(x)=\lfloor(ai+b-x)/m\rfloor$. The difference $h_i(l)-h_i(r)$
is the indicator of $l\le y_i<r$. On that interval the two terms are
$q_i$ and $q_i-1$, so the difference of their squares is $2q_i-1$.
Two [floor moment tables](https://m1une.github.io/m1une_library/math/generalized_floor_sum.hpp)
therefore give the selected count, index sum and quotient sum. A rank query
finds the cutoff for the smallest `k` terms. Sum strictly smaller values,
then fill any remaining places with the cutoff itself.
