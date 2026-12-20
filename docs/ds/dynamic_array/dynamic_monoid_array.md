---
title: Dynamic Monoid Array
documentation_of: ../../../ds/dynamic_array/dynamic_monoid_array.hpp
---

## Overview

`DynamicMonoidArray` uses a randomized binary search tree indexed by position for dynamic sequences with range product queries. It supports indexed insertion, deletion, reversal, rotation, splitting, concatenation, and monoid products over half-open ranges.

For a non-commutative monoid, nodes store both forward and reversed products.
Set `Monoid::commutative = true` only when the order never affects the result.
This saves one `T` per node and skips the reverse product calculation.

Joining two sequences chooses a root with probability proportional to
each side's length. A batch is built in linear time, including when the
array reuses slots from earlier erasures. `a.append(a)` appends a copy of
the original sequence.

## Complexity Notation

In this document:

* $N$ is the current number of elements in the sequence.
* $M$ is the number of elements inserted or appended from another container.
* $K$ is the number of elements returned or moved into a newly returned sequence.
* $V$ is the number of allocated node slots, including erased nodes.

Tree operation bounds are expected and include amortized vector growth.
Erasing a range detaches the entire subtree. Later insertions reuse those
slots one at a time. The pool retains storage at its peak capacity, and
detached values may remain alive until overwritten or cleared.
A bulk constructor reserves about 12.5% extra slots to accommodate
insertions without immediately reallocating the entire pool.

## Template Parameters

* `Monoid`: A monoid satisfying `m1une::monoid::IsMonoid`.

## Construction

* `DynamicMonoidArray()`
  Constructs an empty sequence. ($O(1)$)

* `DynamicMonoidArray(int n)`
  Constructs a sequence with `n` copies of `Monoid::id()`. ($O(N)$)

* `DynamicMonoidArray(int n, const T& value)`
  Constructs a sequence with `n` copies of `value`, like `std::vector<T>(n, value)`. ($O(N)$)

* `DynamicMonoidArray(const std::vector<T>& v)`
  Constructs the sequence from monoid values. ($O(N)$)

* `DynamicMonoidArray(std::vector<T>&& v)`
  Constructs the sequence by moving monoid values. ($O(N)$)

* `DynamicMonoidArray(const std::vector<U>& v)`
  Constructs the sequence from another type using `Monoid::make(x)` if available, otherwise `static_cast<T>(x)`. ($O(N)$)

* `DynamicMonoidArray(std::initializer_list<T> init)`
  Constructs the sequence from an initializer list of monoid values. ($O(N)$)

## Methods

| Method | Description | Complexity |
| --- | --- | --- |
| `int size() const` | Returns the number of elements. | $O(1)$ |
| `bool empty() const` | Returns whether the sequence is empty. | $O(1)$ |
| `void clear()` | Destroys all stored values and keeps pool capacity. | $O(V)$ |
| `void insert(int pos, T value)` | Inserts `value` before index `pos`. | $O(\log N)$ |
| `void insert(int pos, const std::vector<T>& v)` | Inserts every value in `v` before index `pos`. | $O(M + \log N)$ |
| `void insert(int pos, const DynamicMonoidArray& other)` | Inserts a copy of `other` before index `pos`. | $O(M + \log N)$ |
| `void push_back(T value)`, `void push_front(T value)` | Inserts one value at the end or beginning. | $O(\log N)$ |
| `void append(const std::vector<T>& v)` | Appends all values in `v`. | $O(M + \log N)$ |
| `void append(const DynamicMonoidArray& other)` | Appends a copy of `other`. | $O(M + \log N)$ |
| `void erase(int pos)` | Removes the value at index `pos`. | $O(\log N)$ |
| `void erase(int l, int r)` | Removes the half-open range `[l, r)`. | $O(\log N)$ |
| `void pop_back()`, `void pop_front()` | Removes one value from the end or beginning. | $O(\log N)$ |
| `T get(int pos) const` | Returns the value at index `pos`. | $O(\log N)$ |
| `void set(int pos, T value)` | Replaces index `pos` and rebuilds affected products. | $O(\log N)$ |
| `void reverse(int l, int r)` | Reverses the half-open range `[l, r)`. | $O(\log N)$ |
| `void reverse()` | Reverses the entire sequence. | $O(1)$ |
| `void rotate(int l, int m, int r)` | Moves `[m, r)` before `[l, m)`, like `std::rotate`. | $O(\log N)$ |
| `T prod(int l, int r) const` | Returns the monoid product over `[l, r)`. | $O(\log N)$ |
| `T all_prod() const` | Returns the monoid product over the whole sequence. | $O(1)$ |
| `std::vector<T> to_vector() const` | Dumps the sequence to `std::vector`. | $O(N)$ |
| `std::vector<T> to_vector(int l, int r) const` | Dumps `[l, r)` to `std::vector`, where $K = r - l$. | $O(K + \log N)$ |
| `DynamicMonoidArray split_off(int pos)` | Removes `[pos, N)` and returns it as a new sequence with its own pool, where $K = N - \mathrm{pos}$. | $O(K + \log N)$ |

## Notes

Unlike `DynamicArray`, this structure does not expose mutable references to elements. Use `set(pos, value)` to update a value so that stored monoid products remain correct.

Order-aware monoids should store relative order information such as `size` and `ord`, not immutable global indices. For example, `monoid::ArgMin` returns `ord` relative to the queried range, so it remains valid after insertions, deletions, and reversals.

## Example

<!-- verify-run -->
```cpp
#include <cassert>
#include "ds/dynamic_array/dynamic_monoid_array.hpp"
#include "monoid/add.hpp"

using Monoid = m1une::monoid::Add<long long>;
using Array = m1une::ds::DynamicMonoidArray<Monoid>;

int main() {
    Array a = {1, 2, 3, 4, 5};

    assert(a.prod(1, 4) == 9);

    a.reverse(1, 5);                   // {1, 5, 4, 3, 2}
    a.set(2, 10);                      // {1, 5, 10, 3, 2}
    a.insert(3, 7);                    // {1, 5, 10, 7, 3, 2}

    assert(a.prod(0, 4) == 23);

    return 0;
}
```
