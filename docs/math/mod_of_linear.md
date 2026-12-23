---
title: Mod of Linear
documentation_of: ../../math/mod_of_linear.hpp
---

## Overview

`m1une::math::ModOfLinear` represents the sequence
$y_i=(ai+b)\bmod m$ for $0\le i<n$, taking remainders in $[0,m)$.
It stores four integers, so even a sequence of length $10^{18}$ can be
queried directly. The [free functions](https://m1une.github.io/m1une_library/math/mod_of_linear.hpp#functions)
are also available for one-off queries.

Use `slice(L, R)` to select an **index interval** and `count(l, r)` or
`stats(l, r)` to filter by a **value interval**. Positions returned by a
slice start at zero. Add `L` to a successful position to recover its
original index.

<!-- verify-run -->
```cpp
#include "math/mod_of_linear.hpp"
#include <cassert>

int main() {
    using m1une::math::ModOfLinear;
    ModOfLinear seq(8, 10, 4, 1); // 1, 5, 9, 3, 7, 1, 5, 9
    assert(seq.period() == 5 && seq.distinct_count() == 5);
    assert(seq.frequency(5) == 2);
    auto hits = seq.stats(3, 8); // Positions 1, 3, 4, 6
    assert(hits.count == 4 && hits.sum == 20 && hits.index_sum == 14);
    assert(seq.kth_index(3, 8, 2) == 4);  // Third hit in index order
    assert(seq.kth_smallest_index(1) == 5); // Second 1 in sorted order
    assert(seq.prev_value(5) == 3 && seq.next_value(5) == 5);

    auto part = seq.slice(2, 6); // 9, 3, 7, 1
    assert(part.first(3, 8) == 1 && part.sum(3, 8) == 10);
    assert(part.inversion_count() == 5);
    assert(part.sum_prefix_min() == 16); // 9 + 3 + 3 + 1
}
```

## Methods

Require `n >= 0` and `m > 0`. Both `a` and `b` may be any signed 64-bit
integers. All ranks are zero-based. Queries leave the sequence unchanged
and use $O(1)$ space apart from returned vectors. Sums and inversion counts
are exact signed 128-bit integers. In the bounds below, $C=2+n+m$ and
$\log m$ stands for $\log_2(m+1)$.

| Method | Result | Time |
| --- | --- | --- |
| `ModOfLinear(long long n, long long m, long long a, long long b)` | Stores the length, modulus and normalized coefficients. | $O(1)$ |
| `long long size() const` | Number of terms. | $O(1)$ |
| `long long modulus() const` | Modulus `m`. | $O(1)$ |
| `long long period() const` | Least positive period of the infinite progression, even if `n` is smaller. | $O(\log m)$ |
| `long long operator[](long long i) const` | Term at `0 <= i < n`. | $O(1)$ |
| `ModOfLinear slice(long long l, long long r) const` | Independent sequence with terms from indices `[l, r)`. Requires `0 <= l <= r <= n`. | $O(1)$ |

### Values and positions

The four extrema queries require `n > 0`. For all methods below taking
`l, r`, require `0 <= l <= r <= m`. An empty range contains no matches.

| Method | Result | Time |
| --- | --- | --- |
| `long long min() const` | Minimum value. | $O(\log m)$ |
| `long long max() const` | Maximum value. | $O(\log m)$ |
| `long long argmin() const` | First index of the minimum. | $O(\log m)$ |
| `long long argmax() const` | First index of the maximum. | $O(\log m)$ |
| `long long distinct_count() const` | Number of different values. | $O(\log m)$ |
| `long long distinct_count(long long l, long long r) const` | Number of different values in `[l, r)`. | $O(\log m)$ |
| `long long frequency(long long x) const` | Number of occurrences of `x`, for `0 <= x < m`. | $O(\log m)$ |
| `long long count(long long l, long long r) const` | Number of terms in `[l, r)`, counting duplicates. | $O(\log m)$ |
| `long long first(long long l, long long r) const` | First matching index, or `-1`. | $O(\log m)$ |
| `long long last(long long l, long long r) const` | Last matching index, or `-1`. | $O(\log m)$ |
| `long long kth_index(long long l, long long r, long long k) const` | Matching index of rank `k` in **index order**, or `-1` if absent. Requires `k >= 0`. | $O(\log^2 m)$ |
| `std::optional<long long> prev_value(long long x) const` | Largest value strictly below `x`, or `std::nullopt`. Requires `0 <= x <= m`. | $O(\log m)$ |
| `std::optional<long long> next_value(long long x) const` | Smallest value at least `x`, or `std::nullopt`. Requires `0 <= x <= m`. | $O(\log m)$ |

### Ranks and sums

Ranks require `0 <= k < n`. The two sums of `k` terms accept `0 <= k <= n`.
Equal values contribute separately. `ModOfLinearStats` contains `long long count`,
`__int128_t sum` and `__int128_t index_sum`. For a slice starting at `L`, add
`__int128_t(L) * count` to `index_sum` to obtain the original index sum.

| Method | Result | Time |
| --- | --- | --- |
| `long long kth_smallest(long long k) const` | Value of rank `k` in ascending order. | $O(\log^2 m)$ |
| `long long kth_largest(long long k) const` | Value of rank `k` in descending order. | $O(\log^2 m)$ |
| `long long kth_smallest_index(long long k) const` | Original index of rank `k` after sorting by `(value, index)`. | $O(\log^2 m)$ |
| `__int128_t sum() const` | Sum of all terms. | $O(\log m)$ |
| `__int128_t sum(long long l, long long r) const` | Sum of terms in `[l, r)`. | $O(\log C)$ |
| `ModOfLinearStats stats(long long l, long long r) const` | Count, value sum and index sum of matches in `[l, r)`. | $O(\log C)$ |
| `__int128_t sum_k_smallest(long long k) const` | Sum of the smallest `k` terms. | $O(\log^2 m+\log C)$ |
| `__int128_t sum_k_largest(long long k) const` | Sum of the largest `k` terms. | $O(\log^2 m+\log C)$ |
| `__int128_t inversion_count() const` | Number of pairs $i<j$ with $y_i>y_j$. | $O(\log C)$ |

## Prefix records

A minimum record occurs at index zero and whenever a value is strictly
smaller than every preceding value. Maximum records use the opposite
inequality. Each `ModOfLinearRun` describes `count` consecutive records
in increasing index order. Its five fields are `long long`. For
`0 <= t < count` the record is at `index + t * index_step` and its
value is `value + t * value_step`. Runs never share a record. The vector
contains $O(\log m)$ runs even when every index sets a record.

The two sums include **every nonempty prefix**, including those where the
extremum stays unchanged. They do not allocate a vector. An empty sequence
gives empty vectors and zero sums.

| Method | Result | Time |
| --- | --- | --- |
| `std::vector<ModOfLinearRun> prefix_minima() const` | Compressed minimum records. | $O(\log m)$ |
| `std::vector<ModOfLinearRun> prefix_maxima() const` | Compressed maximum records. | $O(\log m)$ |
| `__int128_t sum_prefix_min() const` | Sum of the running minima. | $O(\log m)$ |
| `__int128_t sum_prefix_max() const` | Sum of the running maxima. | $O(\log m)$ |

<!-- verify-run -->
```cpp
#include "math/mod_of_linear.hpp"
#include <cassert>

int main() {
    constexpr long long n = 1'000'000'000'000'000'000LL;
    m1une::math::ModOfLinear descending(n, n, -1, -1);
    auto runs = descending.prefix_minima();
    assert(runs.size() == 1 && runs[0].count == n);
    assert(runs[0].index_step == 1 && runs[0].value_step == -1);
    assert(descending.sum_prefix_min() == __int128_t(n) * (n - 1) / 2);
}
```

## Functions

The common arguments satisfy `n >= 0` and `m > 0`. Extrema and their
positions require `n > 0`. Bounds `0 <= l <= r <= m` refer to **residues**.
The count includes every occurrence. Position searches by value interval return `-1`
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
| `long long count_distinct_mod_of_linear(long long n, long long m, long long a, long long b)` | Number of distinct residues. | $O(\log m)$ |
| `long long count_distinct_mod_of_linear(long long n, long long m, long long a, long long b, long long l, long long r)` | Number of distinct residues in `[l, r)`. | $O(\log m)$ |
| `long long frequency_mod_of_linear(long long n, long long m, long long a, long long b, long long x)` | Occurrences of `0 <= x < m`. | $O(\log m)$ |
| `long long kth_index_mod_of_linear(long long n, long long m, long long a, long long b, long long l, long long r, long long k)` | Matching index of zero-based rank `k >= 0`, or `-1`. | $O(\log^2 m)$ |
| `ModOfLinearStats range_stats_mod_of_linear(long long n, long long m, long long a, long long b, long long l, long long r)` | Count, value sum and index sum for `[l, r)`. | $O(\log C)$ |
| `__int128_t inversion_count_mod_of_linear(long long n, long long m, long long a, long long b)` | Strict inversion count. | $O(\log C)$ |
| `std::vector<ModOfLinearRun> prefix_minima_mod_of_linear(long long n, long long m, long long a, long long b)` | Compressed minimum records. | $O(\log m)$ |
| `std::vector<ModOfLinearRun> prefix_maxima_mod_of_linear(long long n, long long m, long long a, long long b)` | Compressed maximum records. | $O(\log m)$ |
| `long long first_mod_of_linear(long long n, long long m, long long a, long long b, long long l, long long r)` | First matching index. | $O(\log m)$ |
| `long long last_mod_of_linear(long long n, long long m, long long a, long long b, long long l, long long r)` | Last matching index. | $O(\log m)$ |
| `long long kth_smallest_mod_of_linear(long long n, long long m, long long a, long long b, long long k)` | Value at zero-based rank `k` after sorting with duplicates. Requires `0 <= k < n`. | $O(\log^2 m)$ |

For an **index** interval `[L, R)`, use `ModOfLinear(n, m, a, b).slice(L, R)`.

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
Each period of length $m/g$ visits each reachable residue once. For `kth_index`,
skip whole periods, select the remaining rank among hit positions in a
single period and check that the result is inside the finite sequence.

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

### Inversions

For $i<j$, adding $a(j-i)$ to $ai+b$ produces an extra carry exactly when
$y_i>y_j$. With $q_i=\lfloor(ai+b)/m\rfloor$, the indicator is
$q_j-q_i-\lfloor a(j-i)/m\rfloor$. Summing by endpoint and by distance
reduces the count to two floor moment tables of degree one.

### Compressing records

For $0<a<m$, start with steps $(1,a)$ and $(1,-(m-a))$. Write the
current steps as $(p,u)$ and $(q,-d)$ with $pd+qu=m$. These steps generate every pair of index and value changes
consistent with the progression. At a minimum record of value $x$, a
better value requires a change in $[-x,0)$.

If $d>x$, an improving step must combine both steps with positive
integer coefficients. Add whole multiples of one step to the other,
as in the Euclidean algorithm, stopping as soon as $d\le x$. Now the
earliest improvement is $q$ positions away. Repeat that drop until it no
longer fits, then continue the reduction. A quotient interrupted by a
drop leaves $x<u$, so it finishes in at most one further batch. This
bounds the run count by $O(\log m)$. For prefix sums, a drop of $d$ at
index $i$ reduces the total by $d(n-i)$. The contributions within a run
form an arithmetic progression. Applying the reflection
$y\mapsto m-1-y$ gives the maximum queries.
