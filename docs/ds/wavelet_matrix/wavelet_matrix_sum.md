---
title: Wavelet Matrix with Sums
documentation_of: ../../../ds/wavelet_matrix/wavelet_matrix_sum.hpp
---

## Overview

`m1une::ds::WaveletMatrixSum` is a static wavelet matrix that stores an
additive weight for every value. It supports range order statistics together
with:

* total weight in an index range,
* total weight for values below a bound or inside a value interval, and
* total weight of the smallest or largest `k` values, plus predicate-based
  searches for the maximum valid `k`.

By default, each value is also its weight, producing ordinary sums of selected
values. A separate weight vector can instead represent costs, counts, or other
additive data.

Signed values are ordered across their full type range by an internal sign-bit
transform. No coordinate compression is required.

Levels are packed and stable-partitioned one machine word at a time, avoiding
an unpredictable branch for every value. AVX2 bit extraction and BMI2 rank
masking are selected when the corresponding instruction sets are enabled at
compile time, with compact scalar fallbacks otherwise.

## Template Parameters

* `T`: A non-`bool` integral value type used for ordering.
* `Sum`: The weight and sum type. It defaults to `long long` for keys of at most
  four bytes and to `T` otherwise.

`Sum{}` must be the additive identity, and `Sum` must support addition and
subtraction. Choose a sufficiently wide type because arithmetic overflow is not
checked.

Let $B$ be the bit width of `T`. Let $L$ be the bit width of the difference between the largest and smallest
keys, computed in unsigned arithmetic. The matrix uses zero levels for equal
keys. Even across zero, keys from `-1000` to `1000` need only 11 levels.
If dropping common leading bits already achieves this width, construction
skips the pass that subtracts the minimum key.

## Construction

| Constructor | Description | Time |
| --- | --- | --- |
| `WaveletMatrixSum()` | Creates an empty matrix. | $O(1)$ |
| `explicit WaveletMatrixSum(const std::vector<T>& values)` | Uses each key as its weight. Requires conversion from `T` to `Sum`. | $O(NL + N)$ |
| `template <class Weight = Sum> WaveletMatrixSum(const std::vector<T>& values, const std::vector<Weight>& weights)` | Pairs each key with the weight at the same index. The lengths must match. | $O(NL + N)$ |

`Weight` defaults to `Sum`. When `T` is an integral type of at most four
bytes and `Sum` is `long long`, the constructor also accepts `std::vector<T>`
for weights. For example, you can pass two `std::vector<int>` arrays and
still get `long long` sums.

### Memory

Each level stores prefix sums only for keys whose bit is zero. If a level
has $Z$ such keys, its prefix array contains $Z+1$ entries. The matrix also
keeps two full prefix arrays for the original and final key orders. Total
storage is $O(NL + N)$.

## Methods

All index and value intervals are half-open.

| Method | Description | Complexity |
| --- | --- | --- |
| `int size() const` | Returns the sequence length. | $O(1)$ |
| `bool empty() const` | Returns whether the sequence is empty. | $O(1)$ |
| `T access(int p) const` | Returns the value at index `p`. | $O(L)$ |
| `T operator[](int p) const` | Equivalent to `access(p)`. | $O(L)$ |
| `int rank(T x, int r) const` | Counts occurrences of `x` in `[0, r)`. | $O(L)$ |
| `int rank(T x, int l, int r) const` | Counts occurrences of `x` in `[l, r)`. | $O(L)$ |
| `T kth_smallest(int l, int r, int k) const` | Returns the zero-based `k`-th smallest value. | $O(L)$ |
| `T kth_largest(int l, int r, int k) const` | Returns the zero-based `k`-th largest value. | $O(L)$ |
| `int range_freq(int l, int r, T upper) const` | Counts values less than `upper`. | $O(L)$ |
| `int range_freq(int l, int r, T lower, T upper) const` | Counts values in `[lower, upper)`. | $O(L)$ |
| `std::optional<T> prev_value(int l, int r, T upper) const` | Returns the greatest value less than `upper`, or `nullopt`. | $O(L)$ |
| `std::optional<T> next_value(int l, int r, T lower) const` | Returns the smallest value at least `lower`, or `nullopt`. | $O(L)$ |
| `Sum range_sum(int l, int r) const` | Returns the total weight in `[l, r)`. | $O(1)$ |
| `Sum range_sum(int l, int r, T upper) const` | Sums weights whose values are less than `upper`. | $O(L)$ |
| `Sum range_sum(int l, int r, T lower, T upper) const` | Sums weights whose values are in `[lower, upper)`. | $O(L)$ |
| `Sum sum_k_smallest(int l, int r, int k) const` | Sums the weights of the smallest `k` values. | $O(L)$ |
| `Sum sum_k_largest(int l, int r, int k) const` | Sums the weights of the largest `k` values. | $O(L)$ |
| `template <class Predicate> int max_count_smallest(int left, int right, Predicate predicate) const` | Returns the largest `k` for which `predicate(sum_k_smallest(left, right, k))` is true. | $O(L + \log N)$ |
| `template <class Predicate> int max_count_largest(int left, int right, Predicate predicate) const` | Returns the largest `k` for which `predicate(sum_k_largest(left, right, k))` is true. | $O(L + \log N)$ |

The `k` used by sum methods may range from `0` through `r - l`, inclusive. If
equal values have different weights, `sum_k_smallest` selects ties in original
index order, while `sum_k_largest` selects them in reverse original index order.

For `max_count_smallest` and `max_count_largest`, `predicate(Sum{})` must be
true. Over `k = 0, 1, ..., r - l`, the predicate results for the corresponding
sums must consist of zero or more `true` values followed by zero or more
`false` values. The predicate must not have side effects. Tie ordering is the
same as for the corresponding `sum_k` method.

## Example

<!-- verify-run -->
```cpp
#include "ds/wavelet_matrix/wavelet_matrix_sum.hpp"

#include <cassert>
#include <vector>

int main() {
    std::vector<int> values = {5, -2, 8, 5, 1};
    m1une::ds::WaveletMatrixSum<int> matrix(values);

    assert(matrix.range_sum(0, 5, 0, 6) == 11);
    assert(matrix.sum_k_smallest(0, 5, 3) == 4);

    std::vector<int> keys = {4, 1, 4, 2};
    std::vector<int> weights = {10, 20, 30, 40};
    m1une::ds::WaveletMatrixSum<int> weighted(keys, weights);

    assert(weighted.range_sum(0, 4, 2, 5) == 80);
}
```
