---
title: Merge Sort Tree
documentation_of: ../../../ds/range_query/merge_sort_tree.hpp
---

## Overview

`MergeSortTree<T, Sum>` preprocesses a static sequence by storing sorted values
at every segment-tree node. For summable types, it also stores prefix sums. It
supports range frequency and sum queries, order statistics, and
predecessor/successor searches.

Use a merge sort tree when values are arbitrary ordered objects or when a
simple static range-counting structure is convenient. For integral values and
many order-statistic queries, `WaveletMatrix` uses less memory and has faster
queries.

## Requirements

`T` must be copyable and provide a strict weak ordering through `operator<`.
Values equivalent under that ordering are treated as equal. The input sequence
is copied and never modified.

### Choosing the sum type

| Use case | Type | Sum methods |
| --- | --- | --- |
| Count, rank, or find neighbors only | `MergeSortTree<int, void>` | Disabled, no prefix sums |
| Sum 32-bit integers | `MergeSortTree<int>` | Return `long long` |
| Sum larger values | `MergeSortTree<long long, __int128_t>` | Return `__int128_t` on supported compilers |

`Sum` defaults to `long long` for integral types of at most four bytes and
to `T` otherwise. Sum methods require conversion from `T` to `Sum`, an additive
identity `Sum{}`, and addition and subtraction with results convertible to `Sum`.
Types such as `std::string` automatically omit sums.

Construction computes prefix sums even if you never call a sum method.
Choose a type wide enough for all original and sorted prefixes, intermediate
results, and answers. Arithmetic is unchecked.

### Memory

For $N > 0$, let $H = \lceil \log_2 N \rceil$ and let $U$ be the number of
distinct values. Each level stores all sorted runs in one contiguous array.
The tree stores $N(H+1)$ values across levels and $U$ distinct values for
order statistics. Enabling sums adds $NH$ sorted prefix sums and $N+1$
prefix sums in input order.

Fractional cascading adds a bit per merged element and a rank index per
level. Each bit records which child supplied the element. After a binary
search at the root, rank queries translate both slice boundaries to the
child arrays in constant time. Order statistics still binary search the
distinct values.

## Interface

All index ranges are zero-based and half-open.
`const_reference` denotes `typename std::vector<T>::const_reference`
(`const T&` for ordinary types and `bool` for `std::vector<bool>`).

```cpp
template <class T, class Sum = std::conditional_t<
    std::is_integral_v<T> && (sizeof(T) <= 4), long long, T>>
class MergeSortTree;
```

| Method | Description | Complexity |
| --- | --- | --- |
| `MergeSortTree()` | Constructs an empty tree. | $O(1)$ |
| `explicit MergeSortTree(const std::vector<T>& values)` | Builds the tree. | $O(N\log N)$ time and memory |
| `int size() const` | Returns the sequence length. | $O(1)$ |
| `bool empty() const` | Returns whether the sequence is empty. | $O(1)$ |
| `const_reference get(int position) const` | Returns the original value at `position`. | $O(1)$ |
| `const_reference operator[](int position) const` | Equivalent to `get(position)`. | $O(1)$ |
| `int count_less(int left, int right, const T& upper) const` | Counts values less than `upper` in `[left, right)`. | $O(\log N)$ |
| `int count_less_equal(int left, int right, const T& upper) const` | Counts values at most `upper` in `[left, right)`. | $O(\log N)$ |
| `int count(int left, int right, const T& value) const` | Counts values equivalent to `value` in `[left, right)`. | $O(\log N)$ |
| `int count(int left, int right, const T& lower, const T& upper) const` | Counts values in `[lower, upper)` within `[left, right)`. | $O(\log N)$ |
| `Sum range_sum(int left, int right) const` | Returns the sum of all values in `[left, right)`. | $O(1)$ |
| `Sum sum_less(int left, int right, const T& upper) const` | Sums values less than `upper` in `[left, right)`. | $O(\log N)$ |
| `Sum sum_less_equal(int left, int right, const T& upper) const` | Sums values at most `upper` in `[left, right)`. | $O(\log N)$ |
| `Sum sum(int left, int right, const T& value) const` | Sums values equivalent to `value` in `[left, right)`. | $O(\log N)$ |
| `Sum sum(int left, int right, const T& lower, const T& upper) const` | Sums values in `[lower, upper)` within `[left, right)`. | $O(\log N)$ |
| `T kth_smallest(int left, int right, int k) const` | Returns the zero-based `k`-th smallest value. | $O(\log U\log N)$ |
| `T kth_largest(int left, int right, int k) const` | Returns the zero-based `k`-th largest value. | $O(\log U\log N)$ |
| `std::optional<T> prev_value(int left, int right, const T& upper) const` | Returns the greatest value less than `upper`, or `nullopt`. | $O(\log N)$ |
| `std::optional<T> next_value(int left, int right, const T& lower) const` | Returns the smallest value at least `lower`, or `nullopt`. | $O(\log N)$ |

The order-statistic methods require `0 <= k < right - left`. Empty ranges are
valid for every count, sum, and predecessor/successor query. All sum methods
sum the stored values themselves; the bounds only filter which values are
included.

## Example

<!-- verify-run -->
```cpp
#include "ds/range_query/merge_sort_tree.hpp"

#include <cassert>
#include <vector>

int main() {
    std::vector<int> values = {5, 1, 4, 1, 3};
    m1une::ds::MergeSortTree<int> tree(values);
    assert(tree.sum_less_equal(0, 5, 3) == 5);  // 1 + 1 + 3
    assert(tree.sum(1, 5, 2, 5) == 7);          // 4 + 3

    // Use this version when no sums are needed.
    m1une::ds::MergeSortTree<int, void> counts(values);
    assert(counts.count(0, 5, 1) == 2);
    assert(counts.kth_smallest(0, 5, 2) == 3);
}
```
