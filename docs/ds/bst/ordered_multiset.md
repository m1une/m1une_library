---
title: Ordered Multiset
documentation_of: ../../../ds/bst/ordered_multiset.hpp
---

## Overview

`OrderedMultiset` is a weight-balanced binary search tree for multisets. It stores equal keys as one node
with a multiplicity, so it supports standard multiset operations plus
order-statistics queries such as k-th element and rank. Nodes come from a
recyclable block arena, avoiding general-purpose per-node allocation.

The arena is shared by each `OrderedMultiset<T, Compare, Sum>` specialization.
Erased or destroyed nodes are reused, while the arena's peak capacity is
retained until program exit.

`split(key)` consumes a tree and partitions it into keys `< key` and keys
`>= key`. `merge(other)` consumes two trees whose key ranges are strictly
ordered. Equal keys therefore cannot occur across the merge boundary.

Pointers returned by bound and predecessor/successor methods remain valid until the multiset is modified.

## Template Parameters

* `T`: The key type.
* `Compare` is the ordering predicate and defaults to `std::less<T>`.
* `Sum` defaults to `void`. Use [OrderedMultisetSum](https://m1une.github.io/m1une_library/ds/bst/ordered_multiset.hpp#sliding-medians-and-sums)
  for optional subtree sums with the default ordering.

Trees passed to `merge` must use equivalent comparator state.

## Construction

* `OrderedMultiset()`
  Constructs an empty multiset. ($O(1)$)

* `OrderedMultiset(Compare compare)`
  Constructs an empty multiset with a custom comparator. ($O(1)$)

* `OrderedMultiset(std::initializer_list<T> init)`
  Constructs a multiset from an initializer list. ($O(N \log N)$)

* `OrderedMultiset(Iterator first, Iterator last)`
  Constructs a multiset from a range. ($O(N \log N)$)

## Methods

| Method | Description | Complexity |
| --- | --- | --- |
| `int size() const` | Returns the total number of elements, including duplicates. | $O(1)$ |
| `int unique_size() const` | Returns the number of distinct keys. | $O(1)$ |
| `bool empty() const` | Returns whether the multiset is empty. | $O(1)$ |
| `void clear()` | Removes all elements and returns their nodes to the arena. | $O(N)$ |
| `void insert(T key, int multiplicity = 1)` | Inserts `multiplicity` copies of `key`. | $O(\log N)$ |
| `bool erase_one(const T& key)` | Removes one copy of `key`; returns whether an element was removed. | $O(\log N)$ |
| `bool erase(const T& key)` | Alias for `erase_one(key)`. | $O(\log N)$ |
| `int erase_all(const T& key)` | Removes all copies of `key` and returns the number removed. | $O(\log N)$ |
| `bool contains(const T& key) const` | Returns whether `key` exists. | $O(\log N)$ |
| `int count(const T& key) const` | Returns the multiplicity of `key`. | $O(\log N)$ |
| `const T* find_by_order(int k) const` | Returns a pointer to the zero-based `k`-th smallest element. Requires `0 <= k < size()`. | $O(\log N)$ |
| `T kth(int k) const` | Returns the zero-based `k`-th smallest element by value. Requires `0 <= k < size()`. | $O(\log N)$ |
| `int order_of_key(const T& key) const` | Returns the number of elements strictly less than `key`. | $O(\log N)$ |
| `int count_less(const T& key) const` | Alias for `order_of_key(key)`. | $O(\log N)$ |
| `int count_less_equal(const T& key) const` | Returns the number of elements less than or equal to `key`. | $O(\log N)$ |
| `int count_greater(const T& key) const` | Returns the number of elements strictly greater than `key`. | $O(\log N)$ |
| `int count_greater_equal(const T& key) const` | Returns the number of elements greater than or equal to `key`. | $O(\log N)$ |
| `const T* lower_bound(const T& key) const`, `const T* min_ge(const T& key) const` | Returns the smallest element greater than or equal to `key`, or `nullptr`. | $O(\log N)$ |
| `const T* upper_bound(const T& key) const`, `const T* min_gt(const T& key) const` | Returns the smallest element strictly greater than `key`, or `nullptr`. | $O(\log N)$ |
| `const T* max_le(const T& key) const` | Returns the largest element less than or equal to `key`, or `nullptr`. | $O(\log N)$ |
| `const T* max_lt(const T& key) const` | Returns the largest element strictly less than `key`, or `nullptr`. | $O(\log N)$ |
| `const T* min() const`, `const T* max() const` | Returns the minimum or maximum element, or `nullptr` if the multiset is empty. | $O(\log N)$ |
| `std::pair<OrderedMultiset, OrderedMultiset> split(const T& key) &&` | Consumes the multiset and returns `{less, greater_equal}`. | $O(\log N)$ |
| `OrderedMultiset merge(OrderedMultiset other) &&` | Consumes both multisets and returns their union. Requires every key in `*this` to be smaller than every key in `other`. | $O(\log(N + M))$ |
| `std::vector<T> to_vector() const` | Returns all elements in sorted order, including duplicates. | $O(N)$ |

## Example

```cpp
#include "ds/bst/ordered_multiset.hpp"

#include <iostream>
#include <utility>

int main() {
    m1une::ds::OrderedMultiset<int> ms = {3, 1, 3, 5};

    ms.insert(2);
    ms.erase_one(3);

    auto [small, large] = std::move(ms).split(3);
    ms = std::move(small).merge(std::move(large));

    std::cout << ms.kth(2) << "\n";           // 3
    std::cout << ms.order_of_key(4) << "\n";  // 3

    if (auto p = ms.max_le(4)) {
        std::cout << *p << "\n";              // 3
    }
}
```

## Sliding medians and sums

Use `m1une::ds::OrderedMultisetSum<T, Sum>` for integer keys. It is an
alias of `OrderedMultiset<T, std::less<T>, Sum>`. All the constructors,
updates, split and merge operations above apply. Each node adds one
unsigned accumulator. The default result type is `long long`. Choose
`__int128_t` if needed. Return values must fit in `Sum`. The ordinary
`OrderedMultiset` stores no sums and also supports `median()`.
All rank and sum operations include repeated keys.

| Signature | Behavior | Time |
| --- | --- | --- |
| `T median() const` | Lower median in comparison order. Requires a nonempty set. | $O(\log N)$ |
| `Sum sum() const` | Sum of all elements. | $O(1)$ |
| `Sum sum_k_smallest(int k) const` | Sum of the first k elements, `0 <= k <= size()`. | $O(\log N)$ |
| `Sum sum_k_largest(int k) const` | Sum of the last k elements with the same bounds. | $O(\log N)$ |
| `Sum sum_abs_diff(const T& x) const` | Sum of absolute deviations from x. | $O(\log N)$ |
| `Sum min_abs_diff_sum() const` | Minimum over all x, attained at a median. Zero for an empty set. | $O(\log N)$ |

<!-- verify-run -->
```cpp
#include "ds/bst/ordered_multiset.hpp"
#include <cassert>
int main() {
    m1une::ds::OrderedMultisetSum<int> window = {1, 5, 5, 8};
    assert(window.median() == 5 && window.sum_k_smallest(2) == 6);
    assert(window.min_abs_diff_sum() == 7);
    window.erase_one(1);
    window.insert(7);
    assert(window.sum_k_largest(2) == 15);
}
```
