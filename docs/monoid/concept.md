---
title: Monoid Concept
documentation_of: ../../monoid/concept.hpp
---

## Overview

A monoid defines how to merge adjacent ranges with `M::op` and what to
return for an empty range with `M::id`.

Choose a monoid by what a query should return. Use it as the template
argument of [`Segtree<M>`](https://m1une.github.io/m1une_library/ds/segtree/segtree.hpp) for point
assignments. For updates to a whole interval, see
[Choosing an Acted Monoid](https://m1une.github.io/m1une_library/acted_monoid/concept.hpp#choosing-an-acted-monoid).

## Choosing a Monoid

Each linked type is in `m1une::monoid`. Let `q = seg.prod(l, r)` for
the half-open range $[l,r)$. The result column assumes a nonempty range.
For $l=r$ the result is `M::id()`.

### Numbers and extrema

| Range query | Type `M` | Read from `q` |
| --- | --- | --- |
| Sum or product | [`Add<T>`](https://m1une.github.io/m1une_library/monoid/add.hpp) or [`Mul<T>`](https://m1une.github.io/m1une_library/monoid/mul.hpp) | `q` |
| GCD of nonnegative values | [`Gcd<T>`](https://m1une.github.io/m1une_library/monoid/gcd.hpp) | `q` |
| Bitwise AND, OR or XOR | [`And<T>`](https://m1une.github.io/m1une_library/monoid/and.hpp), [`Or<T>`](https://m1une.github.io/m1une_library/monoid/or.hpp), [`Xor<T>`](https://m1une.github.io/m1une_library/monoid/xor.hpp) | `q` |
| Minimum or maximum | [`Min<T>`](https://m1une.github.io/m1une_library/monoid/min.hpp) or [`Max<T>`](https://m1une.github.io/m1une_library/monoid/max.hpp) | `q` |
| Both extrema | [`MinMax<T>`](https://m1une.github.io/m1une_library/monoid/min_max.hpp) | `q.first`, `q.second` |
| Extremum and its frequency | [`MinCount<T>`](https://m1une.github.io/m1une_library/monoid/min_count.hpp) or [`MaxCount<T>`](https://m1une.github.io/m1une_library/monoid/max_count.hpp) | `q.first`, `q.second` |
| Extremum and its leftmost index | [`ArgMin<T>`](https://m1une.github.io/m1une_library/monoid/arg_min.hpp) or [`ArgMax<T>`](https://m1une.github.io/m1une_library/monoid/arg_max.hpp) | `q.value`, `l + q.ord` |
| Two distinct extrema in ascending or descending order | [`StrictMin2<T>`](https://m1une.github.io/m1une_library/monoid/strict_min2.hpp) or [`StrictMax2<T>`](https://m1une.github.io/m1une_library/monoid/strict_max2.hpp) | `q.opt1`, `q.opt2` |
| Largest or smallest $K$ values with duplicates | [`TopK<T, K>`](https://m1une.github.io/m1une_library/monoid/top_k.hpp) or [`BottomK<T, K>`](https://m1une.github.io/m1une_library/monoid/bottom_k.hpp) | Sorted vector |
| Largest $K$ distinct values with frequencies | [`TopKCount<T, K>`](https://m1une.github.io/m1une_library/monoid/top_k_count.hpp) | Vector of `(value, count)` pairs |
{: .choice-list}

For $[5,5,3]$, `MaxCount` returns $(5,2)$ because the maximum occurs twice.
`StrictMax2` gives the distinct values $5,3$, and `TopK` with $K=2$ returns $[5,5]$.
The strict variants return their sentinel for a missing second value.

### Sequences and functions

| Range query | Type `M` | Read from `q` |
| --- | --- | --- |
| Minimum or maximum nonempty subarray sum | [`MinSubarray<T>`](https://m1une.github.io/m1une_library/monoid/min_subarray.hpp) or [`MaxSubarray<T>`](https://m1une.github.io/m1une_library/monoid/max_subarray.hpp) | `q.opt` with default leaves |
| Longest run of equal values or true bits | [`LongestSame<T>`](https://m1une.github.io/m1une_library/monoid/longest_same.hpp) or [`LongestTrue`](https://m1une.github.io/m1une_library/monoid/longest_true.hpp) | `q.max_len` |
| Pairs $i<j$ with $a_i=1,a_j=0$ | [`BinaryInversion<>`](https://m1une.github.io/m1une_library/monoid/binary_inversion.hpp) | `q.inversions` |
| Longest balanced parenthesis subsequence | [`Bracket`](https://m1une.github.io/m1une_library/monoid/bracket.hpp) | `2 * q.matched` |
| Concatenated string hash | [`RollingHash<>`](https://m1une.github.io/m1une_library/monoid/rolling_hash.hpp) | `q.first` |
| Products in both interval directions | [`Bidirectional<M>`](https://m1une.github.io/m1une_library/monoid/bidirectional.hpp) | `q.forward`, `q.backward` |
| Affine composition $f_l\circ\cdots\circ f_{r-1}$ | [`Affine<T>`](https://m1une.github.io/m1une_library/monoid/affine.hpp) | `q.first * x + q.second` |
| Permutations applied from left to right | [`Permutation<N>`](https://m1une.github.io/m1une_library/monoid/permutation.hpp) | `q[i]` |
| Matrix product from left to right | [`Matrix<T, N>`](https://m1une.github.io/m1une_library/monoid/matrix.hpp) | `q[i][j]` |
| Min-plus or max-plus matrix product | [`MinPlusMatrix<T, N>`](https://m1une.github.io/m1une_library/monoid/min_plus_matrix.hpp) or [`MaxPlusMatrix<T, N>`](https://m1une.github.io/m1une_library/monoid/max_plus_matrix.hpp) | `q[i][j]` |
{: .choice-list}

**Order matters.** With `Affine`, the left function is applied last.
For $f(x)=2x+1$ followed in the array by $g(x)=3x$, the range product
represents $f(g(x))=6x+1$. With `Permutation`, the left permutation is
applied first.

For a segment tree of length $n$, `prod` and `set` use $O(\log n)$
merges. A top-$K$ merge costs $O(K)$ and an $N$ by $N$ matrix merge
costs $O(N^3)$. For assignment tags, see
[`Update<T>`](https://m1une.github.io/m1une_library/monoid/update.hpp). To build a monoid from your
own functions, see [`Wrapper`](https://m1une.github.io/m1une_library/monoid/wrapper.hpp).

### Example with a relative index

`ArgMin` stores the position relative to the query's left endpoint.
The vector constructor builds leaves automatically. Pass a complete
leaf to `set` using `M::make`.

```cpp
#include "ds/segtree/segtree.hpp"
#include "monoid/arg_min.hpp"
#include <cassert>
#include <vector>

int main() {
    using M = m1une::monoid::ArgMin<int>;
    m1une::ds::Segtree<M> seg(std::vector<int>{9, 4, 2, 2});
    int l = 1;
    auto q = seg.prod(l, 4);
    assert(q.value == 2 && l + q.ord == 2);
    seg.set(2, M::make(7));
    assert(l + seg.prod(l, 4).ord == 3);
}
```

## Concept Requirements

To satisfy `m1une::monoid::IsMonoid`, a type `M` must implement:

* `using value_type = T;`
  The type stored by the monoid.

* `static T id();`
  Returns the identity element.

* `static T op(const T& a, const T& b);`
  Combines two values.

Built-in monoids also expose `static constexpr bool commutative`. Generic data
structures may use it to select a faster representation. This member is
deliberately optional and is not part of `IsMonoid`, so a contest-local monoid
may omit it. An omitted flag is treated conservatively by data structures that
inspect it.

## Algebraic Laws and Cost

For all valid values `a`, `b`, and `c`:

* `op(op(a, b), c) == op(a, op(b, c))` (associativity).
* `op(id(), a) == a` and `op(a, id()) == a` (identity).

A range product preserves element order; it does not require
`op(a, b) == op(b, a)`. For function-valued monoids, check the specific
composition order on that monoid's page.

Data-structure bounds usually count each monoid operation and value copy as
constant time. Multiply by their actual costs for matrices, strings, or
variable-length aggregates. The [library guide](https://m1une.github.io/m1une_library/guide.html)
explains the shared notation.

## Group

`m1une::monoid::IsGroup` extends `IsMonoid` with an inverse:

* `static T inv(const T& x);`
  Returns the inverse of `x` with respect to `op`.

The concept checks only that `inv` exists. The type must satisfy the group
laws, but `op` does not need to be commutative.

`m1une::monoid::IsCommutativeGroup` extends `IsGroup`. It has the same
compile-time interface check because C++ concepts cannot prove commutativity;
types used through it must additionally guarantee that `op(a, b) == op(b, a)`.

## Example

```cpp
#include "monoid/concept.hpp"
#include <algorithm>
#include <limits>

struct MinMonoid {
    using value_type = int;
    static constexpr int id() { return std::numeric_limits<int>::max(); }
    static constexpr int op(const int& a, const int& b) { return std::min(a, b); }
};

static_assert(m1une::monoid::IsMonoid<MinMonoid>);
```

## Complexity

These concepts are compile-time interface checks and have no runtime cost.
