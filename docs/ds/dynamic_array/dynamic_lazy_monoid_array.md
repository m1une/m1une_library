---
title: Dynamic Lazy Monoid Array
documentation_of: ../../../ds/dynamic_array/dynamic_lazy_monoid_array.hpp
---

## Overview

`DynamicLazyMonoidArray` supports insertion, deletion, reversal, rotation,
range updates and ordered range products on a sequence. Use zero-based
indices and half-open ranges. Updates mutate the current sequence.
For example, `a.append(a)` appends a copy of the original sequence.

An AVL tree indexes blocks of consecutive values. Each block holds up to
32 values for a commutative monoid with `sizeof(T) <= 16`, or 16 otherwise.
Except for a single root block, blocks stay at least half full.
A full subtree can be updated or reversed without visiting its elements.
Partial operations may scan the two boundary blocks.

## Complexity Notation

* $N$ is the current sequence length.
* $M$ is the number of inserted or appended values.
* $K$ is the number of returned or moved values.
* $V$ counts allocated node and value slots, including erased slots awaiting reuse.

The bounds treat the block capacity and monoid operations as constant.
They include amortized storage growth and recycling. A range deletion
detaches a subtree. Later allocations reclaim its nodes and blocks on
demand. The pool keeps its capacity after `clear()`. Copying the array
copies all $V$ slots in $O(V)$ time.

## Template Parameters

* `ActedMonoid` must satisfy `m1une::acted_monoid::IsActedMonoid`.
  `T` and `F` denote its `value_type` and `operator_type`.
* If `ActedMonoid::commutative` is `true`, nodes omit the reversed product.
  Otherwise both orders are stored to support `reverse`.
* For position-dependent actions, supply `mapping(f, value, offset)`,
  `op_shift(f, offset)` and `op_reverse(f, length)`. The first position
  of an updated range has offset zero.

## Construction

* `DynamicLazyMonoidArray()`
  Constructs an empty sequence. ($O(1)$)

* `DynamicLazyMonoidArray(int n)`
  Constructs a sequence with `n` copies of `ActedMonoid::id()`. ($O(N)$)

* `DynamicLazyMonoidArray(int n, const T& value)`
  Constructs a sequence with `n` copies of `value`. ($O(N)$)

* `DynamicLazyMonoidArray(const std::vector<T>& v)`
  Constructs the sequence from acted-monoid values. ($O(N)$)

* `DynamicLazyMonoidArray(std::vector<T>&& v)`
  Constructs the sequence by moving acted-monoid values. ($O(N)$)

* `DynamicLazyMonoidArray(const std::vector<U>& v)`
  Constructs the sequence from another type using `ActedMonoid::make(x)` if available, otherwise `static_cast<T>(x)`. ($O(N)$)

* `DynamicLazyMonoidArray(std::initializer_list<T> init)`
  Constructs the sequence from an initializer list of acted-monoid values. ($O(N)$)

## Methods

| Method | Description | Complexity |
| --- | --- | --- |
| `int size() const` | Returns the number of elements. | $O(1)$ |
| `bool empty() const` | Returns whether the sequence is empty. | $O(1)$ |
| `void clear()` | Destroys all stored values and keeps pool capacity. | $O(V)$ |
| `void insert(int pos, T value)` | Inserts `value` before index `pos`. | $O(\log N)$ |
| `void insert(int pos, const std::vector<T>& v)`, `void insert(int pos, std::vector<T>&& v)`, `void insert(int pos, std::initializer_list<T> init)` | Inserts the given values before index `pos`. | $O(M + \log N)$ |
| `void insert(int pos, const DynamicLazyMonoidArray& other)` | Inserts a copy of `other` before index `pos`. | $O(M + \log N)$ |
| `void push_back(T value)`, `void push_front(T value)` | Inserts one value at the end or beginning. | $O(\log N)$ |
| `void append(const std::vector<T>& v)`, `void append(std::vector<T>&& v)` | Appends all values in `v`. | $O(M + \log N)$ |
| `void append(const DynamicLazyMonoidArray& other)` | Appends a copy of `other`. | $O(M + \log N)$ |
| `void erase(int pos)` | Removes the value at index `pos`. | $O(\log N)$ |
| `void erase(int l, int r)` | Removes the half-open range `[l, r)`. | $O(\log N)$ |
| `void pop_back()`, `void pop_front()` | Removes one value from the end or beginning. | $O(\log N)$ |
| `T get(int pos)`, `T operator[](int pos)`, `T front()`, `T back()` | Reads a single value after propagating pending actions. | $O(\log N)$ |
| `void set(int pos, T value)` | Replaces index `pos` and rebuilds affected products. | $O(\log N)$ |
| `void reverse(int l, int r)` | Reverses the half-open range `[l, r)`. | $O(\log N)$ |
| `void reverse()` | Reverses the entire sequence. | $O(1)$ |
| `void rotate(int l, int m, int r)` | Moves `[m, r)` before `[l, m)`, like `std::rotate`. | $O(\log N)$ |
| `void apply(int pos, const F& f)` | Applies lazy operator `f` to the value at index `pos`. | $O(\log N)$ |
| `void apply(int l, int r, const F& f)` | Applies lazy operator `f` to every value in `[l, r)`. | $O(\log N)$ |
| `T prod(int l, int r)` | Returns the acted-monoid product over `[l, r)`. | $O(\log N)$ |
| `T all_prod() const` | Returns the acted-monoid product over the whole sequence. | $O(1)$ |
| `std::vector<T> to_vector()` | Pushes lazy tags and dumps the sequence to `std::vector`. | $O(N)$ |
| `std::vector<T> to_vector(int l, int r)` | Dumps `[l, r)` to `std::vector`, where $K = r - l$. | $O(K + \log N)$ |
| `DynamicLazyMonoidArray split_off(int pos)` | Removes `[pos, N)` and returns it as a new sequence with its own pool, where $K = N - \mathrm{pos}$. | $O(K + \log N)$ |

## Notes

`get`, `prod`, and `to_vector` are non-const because they may push pending lazy tags while walking the tree.

`size()` counts positions independently of the aggregate. In particular,
`Array(n)` has $n$ positions even if the identity represents zero elements.
For size-aware acted monoids such as `RangeAddRangeSum`, `ActedMonoid::id()` often has size `0`. In that case, prefer constructing from raw values or from explicit leaf values:

```cpp
using AM = m1une::acted_monoid::RangeAddRangeSum<long long>;
using Array = m1une::ds::DynamicLazyMonoidArray<AM>;

Array a(std::vector<long long>(n, 0)); // uses AM::make(x)
Array b(n, AM::make(0));               // explicit leaf value
```

Order-aware acted monoids should store relative order information such as `size`, `ord`, or `ord_sum`, not immutable global indices. Arithmetic-progression acted monoids use range-local order; to apply a global formula on `[l, r)`, shift the constant term by `a * l`.

## Example

<!-- verify-run -->
```cpp
#include <cassert>
#include "ds/dynamic_array/dynamic_lazy_monoid_array.hpp"
#include "acted_monoid/range_add_range_sum.hpp"
#include <vector>

using AM = m1une::acted_monoid::RangeAddRangeSum<long long>;
using Array = m1une::ds::DynamicLazyMonoidArray<AM>;

int main() {
    Array a(std::vector<long long>{1, 2, 3, 4, 5});

    a.apply(1, 4, 10);                 // {1, 12, 13, 14, 5}
    assert(a.prod(0, 5).sum == 45);

    a.reverse(1, 5);                   // {1, 5, 14, 13, 12}
    a.set(2, AM::make(100));           // {1, 5, 100, 13, 12}

    assert(a.prod(1, 4).sum == 118);
    a.erase(2);
    a.insert(2, {AM::make(7), AM::make(8)});
    assert(a.size() == 6 && a.prod(2, 4).sum == 15);

    return 0;
}
```
