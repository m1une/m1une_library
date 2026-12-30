---
title: Acted Monoid Concept
documentation_of: ../../acted_monoid/concept.hpp
---

## Overview

An acted monoid describes how to merge adjacent ranges (`op`), apply an
update to a range (`mapping`) and combine pending updates (`op_comp`).

For [`LazySegtree<AM>`](https://m1une.github.io/m1une_library/ds/segtree/lazy_segtree.hpp), choose the
type `AM` by pairing an update with the quantity you want to query.
For point assignments alone, see [Choosing a Monoid](https://m1une.github.io/m1une_library/monoid/concept.hpp#choosing-a-monoid).

## Choosing an Acted Monoid

All types below are in `m1une::acted_monoid`. The update column gives
the third argument of `seg.apply(l, r, tag)`. Read the result from
`q = seg.prod(l, r)`. Both calls use $[l,r)$.

### Add or multiply

| Update and tag | Query | Type `AM` | Result |
| --- | --- | --- | --- |
| Add `v` | Sum | [`RangeAddRangeSum<T>`](https://m1une.github.io/m1une_library/acted_monoid/range_add_range_sum.hpp) | `q.sum` |
| Add `v` | Minimum | [`RangeAddRangeMin<T>`](https://m1une.github.io/m1une_library/acted_monoid/range_add_range_min.hpp) | `q` |
| Add `v` | Maximum | [`RangeAddRangeMax<T>`](https://m1une.github.io/m1une_library/acted_monoid/range_add_range_max.hpp) | `q` |
| Add `v` | Minimum and count | [`RangeAddRangeMinCount<T>`](https://m1une.github.io/m1une_library/acted_monoid/range_add_range_min_count.hpp) | `q.first`, `q.second` |
| Add `v` | Maximum and count | [`RangeAddRangeMaxCount<T>`](https://m1une.github.io/m1une_library/acted_monoid/range_add_range_max_count.hpp) | `q.first`, `q.second` |
| Add `v` | Leftmost minimum | [`RangeAddRangeArgMin<T>`](https://m1une.github.io/m1une_library/acted_monoid/range_add_range_arg_min.hpp) | `q.value`, `l + q.ord` |
| Add `v` | Leftmost maximum | [`RangeAddRangeArgMax<T>`](https://m1une.github.io/m1une_library/acted_monoid/range_add_range_arg_max.hpp) | `q.max_val`, `l + q.ord` |
| Add `v` | GCD | [`RangeAddRangeGcd<T>`](https://m1une.github.io/m1une_library/acted_monoid/range_add_range_gcd.hpp) | `AM::gcd(q)` |
| Multiply by `v` | Sum | [`RangeMulRangeSum<T>`](https://m1une.github.io/m1une_library/acted_monoid/range_mul_range_sum.hpp) | `q` |
{: .choice-list}

For both position queries, use a nonempty range. The stored offset
`q.ord` starts at zero within the range.

### Range chmin and chmax

Pass the scalar bound `v` directly to `seg.apply(l, r, v)`. Each combination
uses an ordinary lazy segment tree with one scalar per aggregate and tag.

| Update | Query | Type `AM` | Result |
| --- | --- | --- | --- |
| $a_i\gets\min(a_i,v)$ | Minimum | [`RangeChminRangeMin<T>`](https://m1une.github.io/m1une_library/acted_monoid/range_chmin_range_min.hpp) | `q` |
| $a_i\gets\min(a_i,v)$ | Maximum | [`RangeChminRangeMax<T>`](https://m1une.github.io/m1une_library/acted_monoid/range_chmin_range_max.hpp) | `q` |
| $a_i\gets\max(a_i,v)$ | Minimum | [`RangeChmaxRangeMin<T>`](https://m1une.github.io/m1une_library/acted_monoid/range_chmax_range_min.hpp) | `q` |
| $a_i\gets\max(a_i,v)$ | Maximum | [`RangeChmaxRangeMax<T>`](https://m1une.github.io/m1une_library/acted_monoid/range_chmax_range_max.hpp) | `q` |
{: .choice-list}

Initialize from a vector of real values because each mapping preserves
`AM::id()` for empty segments. For a mix of chmin, chmax and addition
with range sums, see [`ChminChmaxAddSegtree`](https://m1une.github.io/m1une_library/ds/segtree/chmin_chmax_add_segtree.hpp).

### Assign a constant

| Assign with tag | Query | Type `AM` | Result |
| --- | --- | --- | --- |
| `v` | Sum | [`RangeUpdateRangeSum<T>`](https://m1une.github.io/m1une_library/acted_monoid/range_update_range_sum.hpp) | `q.sum` |
| `v` | Minimum | [`RangeUpdateRangeMin<T>`](https://m1une.github.io/m1une_library/acted_monoid/range_update_range_min.hpp) | `q` |
| `v` | Maximum | [`RangeUpdateRangeMax<T>`](https://m1une.github.io/m1une_library/acted_monoid/range_update_range_max.hpp) | `q` |
| `v` | Maximum subarray sum, empty allowed | [`RangeUpdateRangeMaxSubarray<T>`](https://m1une.github.io/m1une_library/acted_monoid/range_update_range_max_subarray.hpp) | `q.max_sub` |
| `true` or `false` | Longest run of true bits | [`RangeUpdateRangeLongestTrue`](https://m1une.github.io/m1une_library/acted_monoid/range_update_range_longest_true.hpp) | `q.max_len` |
| Value of monoid `M` | Product under `M::op` | [`RangeUpdateRangeProduct<M>`](https://m1une.github.io/m1une_library/acted_monoid/range_update_range_product.hpp) | `q.product` |
{: .choice-list}

Assignment actions use `std::optional`. Assigning zero or `false` is a
real update. `std::nullopt` leaves the interval unchanged.

### Affine functions and arithmetic progressions

For an affine update, pass `{a, b}` to replace each value $v$ by $av+b$.
For a linear update (an arithmetic progression), the pair describes $a(i-l)+b$ at
index $i$. Its first term is $b$ even when $l$ is nonzero.

| Update | Query | Type `AM` | Result |
| --- | --- | --- | --- |
| Affine | Sum | [`RangeAffineRangeSum<T>`](https://m1une.github.io/m1une_library/acted_monoid/range_affine_range_sum.hpp) | `q.sum` |
| Affine | Sum and sum of squares | [`RangeAffineRangeSumOfSquares<T>`](https://m1une.github.io/m1une_library/acted_monoid/range_affine_range_sum_of_squares.hpp) | `q.sum`, `q.sum_sq` |
| Affine | Both extrema | [`RangeAffineRangeMinMax<T>`](https://m1une.github.io/m1une_library/acted_monoid/range_affine_range_min_max.hpp) | `q.min_val`, `q.max_val` |
| Add $a(i-l)+b$ | Sum | [`RangeLinearAddRangeSum<T>`](https://m1une.github.io/m1une_library/acted_monoid/range_linear_add_range_sum.hpp) | `q.sum` |
| Assign $a(i-l)+b$ | Sum | [`RangeLinearUpdateRangeSum<T>`](https://m1une.github.io/m1une_library/acted_monoid/range_linear_update_range_sum.hpp) | `q.sum` |
| Assign $a(i-l)+b$ | Both extrema | [`RangeLinearUpdateRangeMinMax<T>`](https://m1une.github.io/m1une_library/acted_monoid/range_linear_update_range_min_max.hpp) | `q.min_val`, `q.max_val` |
{: .choice-list}

For linear assignment, pass `std::pair<T, T>{a, b}` to construct the optional
tag. For example, assigning the pair $(2,5)$ on $[3,6)$ writes $5,7,9$.

For linear **addition** with minimum queries, use the standalone
[RangeLinearAddRangeMin](https://m1une.github.io/m1une_library/ds/range_query/range_linear_add_range_min.hpp).
It uses absolute indices. To add the same $5,7,9$ on $[3,6)$, call
`add(3, 6, 2, -1)`.

### Bits and masks

| Update and tag | Query | Type `AM` | Result |
| --- | --- | --- | --- |
| Flip bits with `true` | Number of ones | [`RangeFlipRangeSum<>`](https://m1une.github.io/m1une_library/acted_monoid/range_flip_range_sum.hpp) | `q.sum` |
| Flip bits with `true` | Binary inversions | [`RangeFlipRangeBinaryInversion<>`](https://m1une.github.io/m1une_library/acted_monoid/range_flip_range_binary_inversion.hpp) | `q.inversions` |
| XOR with `mask` | XOR | [`RangeXorRangeXor<T>`](https://m1une.github.io/m1une_library/acted_monoid/range_xor_range_xor.hpp) | `q.val` |
| XOR with `mask` | Sum | [`RangeXorRangeSum<T, B>`](https://m1une.github.io/m1une_library/acted_monoid/range_xor_range_sum.hpp) | `q.sum` |
| OR with `mask` | Sum | [`RangeOrRangeSum<T, B>`](https://m1une.github.io/m1une_library/acted_monoid/range_or_range_sum.hpp) | `q.sum` |
| Mix AND, OR and XOR | Sum | [`RangeBitwiseAndOrXorRangeSum<T, B>`](https://m1une.github.io/m1une_library/acted_monoid/range_bitwise_and_or_xor_range_sum.hpp) | `q.sum` |
{: .choice-list}

For mixed masks, pass `AM::make_and(mask)`, `AM::make_or(mask)` or
`AM::make_xor(mask)`. Choose $B$ to cover every bit of the nonnegative
values and masks. Choose `T` wide enough for the total sum.

A lazy tree of length $n$ uses $O(\log n)$ node operations per range
update or query. The bit-counting sum variants cost $O(B)$ per node.
`RangeUpdateRangeProduct` can take $O(\log n)$ monoid operations per
mapping, including when a query pushes a pending assignment.

### Example with mixed updates

Use `RangeAffineRangeSum` when the same array receives additions,
multiplications and assignments. Initialize from actual values so that
each leaf has size one. `LazySegtree<AM>(n)` initializes leaves with
`AM::id()`, which has size zero for this type.

<!-- verify-run -->
```cpp
#include "acted_monoid/range_affine_range_sum.hpp"
#include "ds/segtree/lazy_segtree.hpp"
#include <cassert>
#include <vector>

int main() {
    using AM = m1une::acted_monoid::RangeAffineRangeSum<long long>;
    m1une::ds::LazySegtree<AM> seg(std::vector<long long>{1, 2, 3, 4});
    seg.apply(0, 2, {1, 3});  // Add 3         -> 4, 5, 3, 4
    seg.apply(1, 3, {2, 0});  // Multiply by 2 -> 4, 10, 6, 4
    seg.apply(2, 4, {0, 5});  // Assign 5      -> 4, 10, 5, 5
    assert(seg.prod(1, 4).sum == 20);
    assert(seg.all_prod().sum == 24);
}
```

## Requirements

The concept requires the type to implement these members:

* `using value_type`
  The type stored for each segment.

* `using operator_type`
  The type stored for each lazy operation.

* `static value_type id()`
  Returns the identity element of the value monoid.

* `static value_type op(const value_type& a, const value_type& b)`
  Combines two segment values.

* `static operator_type op_id()`
  Returns the identity operation.

* `static operator_type op_comp(const operator_type& f, const operator_type& g)`
  Composes two operators. The order is `f(g(x))`: apply `g` first, then `f`.

* `static value_type mapping(const operator_type& f, const value_type& x)`
  Applies operator `f` to value `x`.

The concept checks that these expressions are valid and return the exact stated
types. It does not require any operation to be `constexpr`. Associativity,
identity laws, and the interaction between `mapping` and `op` must be satisfied
by the implementation.

Built-in acted monoids also expose two metadata flags:

* `static constexpr bool commutative` describes the value operation `op`.
* `static constexpr bool operator_commutative` describes the operator operation
  `op_comp`.

Generic data structures may use these flags to select faster representations or
algorithms. Both members are deliberately optional and are not part of
`IsActedMonoid`, so a contest-local acted monoid may omit them. An omitted flag
is treated conservatively by data structures that inspect it.

## Algebraic Laws

In addition to the value-monoid laws, update composition must be associative
with identity `op_id()`. For valid values and operators:

* `mapping(op_id(), x) == x`.
* `mapping(op_comp(f, g), x) == mapping(f, mapping(g, x))`.
* `mapping(f, op(a, b)) == op(mapping(f, a), mapping(f, b))`.

These equations describe ordinary, position-independent actions. Some supplied
arithmetic-progression actions use `mapping(f, x, offset)` and `op_shift`;
when splitting a segment, its right child's update must be shifted by the
left child's length. Use a data structure supporting those hooks, as shown on
the action's page.

An aggregate's `size` describes the elements it represents. `id()` has size
zero, while `make(v)` creates one element; filling leaves with `id()` does not
create ordinary zero-valued elements. See the
[initialization guide](https://m1une.github.io/m1une_library/guide.html#monoids-and-updates).

## Commutative Acted Group

`m1une::acted_monoid::IsCommutativeActedGroup` extends `IsActedMonoid` with an
inverse for the value monoid:

* `static value_type inv(const value_type& x)`
  Returns the inverse of `x` with respect to the value operation `op`.

The concept checks only the interface. The value operation should satisfy the
commutative group laws, and `mapping` should still distribute over `op`.

## Example

This custom action stores a sum and a segment length, and adds a constant to
all elements in a range:

<!-- verify-run -->
```cpp
#include "acted_monoid/concept.hpp"
#include "ds/segtree/lazy_segtree.hpp"
#include <cassert>
#include <vector>

struct RangeAddSum {
    struct value_type {
        long long sum;
        long long size;
    };
    using operator_type = long long;

    static value_type id() { return {0, 0}; }
    static value_type op(const value_type& a, const value_type& b) {
        return {a.sum + b.sum, a.size + b.size};
    }
    static operator_type op_id() { return 0; }
    static operator_type op_comp(const operator_type& f, const operator_type& g) {
        return f + g;
    }
    static value_type mapping(const operator_type& f, const value_type& x) {
        return {x.sum + f * x.size, x.size};
    }
    static value_type make(long long value) { return {value, 1}; }
};

static_assert(m1une::acted_monoid::IsActedMonoid<RangeAddSum>);

int main() {
    m1une::ds::LazySegtree<RangeAddSum> seg(std::vector<long long>{1, 2, 3});
    seg.apply(0, 2, 5);
    assert(seg.prod(0, 3).sum == 16);
}
```

## Complexity

These concepts are compile-time interface checks and have no runtime cost.
