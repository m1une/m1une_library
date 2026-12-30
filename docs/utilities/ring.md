---
title: Ring
documentation_of: ../../utilities/ring.hpp
---

## Overview

`m1une::utilities::Ring<T>` owns a circular array with vector-style
construction, mutable subscripts and random-access iterators. `a[-1]`
accesses the last element, `a[a.size()]` accesses the first and `a.rotate(k)`
makes the old `a[k]` the new front in $O(1)$ time.

Use [`RingIndex`](https://m1une.github.io/m1une_library/utilities/ring_index.hpp)
when a separate array or segment tree already holds the data.

<!-- verify-run -->
```cpp
#include "utilities/ring.hpp"
#include <algorithm>
#include <cassert>

int main() {
    m1une::utilities::Ring<int> a = {1, 2, 3, 4, 5};
    a.rotate(2);          // 3 4 5 1 2
    a[-1] = 9;            // 3 4 5 1 9
    a.rotate(-1);         // 9 3 4 5 1
    assert(a[5] == 9 && a.back() == 1);
    for (int& x : a) ++x;
    std::sort(a.begin(), a.end());
    std::vector<int> expected = {2, 4, 5, 6, 10};
    assert(a.to_vector() == expected);
}
```

## Construction and access

`T` defaults to `int` and must meet the `std::vector<T>` requirements
of each operation used. Sizes are in $[0,\mathrm{INT\_MAX}]$. Use
`Ring<int> a(n)` for $n$ elements and `Ring<int> a{n}` for one element
equal to $n$. Storage is a vector and a single head index. Times below
count scalar operations and use $N=$ `size()`.

| Method | Behavior | Time |
| --- | --- | --- |
| `Ring()` | Start empty. | $O(1)$ |
| `explicit Ring(int n)` | Value-initialize $n$ elements. | $O(n)$ |
| `Ring(int n, const T& value)` | Fill with $n$ copies of `value`. | $O(n)$ |
| `explicit Ring(std::vector<T> values)` | Take ownership of the vector argument. | $O(N)$ for a copy, $O(1)$ for a move |
| `Ring(std::initializer_list<T> values)` | Copy the listed elements in order. | $O(N)$ |
| `template <std::input_iterator It> Ring(It first, It last)` | Construct from `[first,last)`. | $O(N)$ |
| `int size() const`, `bool empty() const` | Read the length or test for zero elements. | $O(1)$ |
| `reference operator[](long long i)`, `const_reference operator[](long long i) const` | Element at signed offset $i$ from the current front, wrapping in either direction. | $O(1)$ |
| `reference front()`, `const_reference front() const` | Same as `a[0]`. | $O(1)$ |
| `reference back()`, `const_reference back() const` | Same as `a[-1]`. | $O(1)$ |
| `void rotate(long long steps)` | Positive steps rotate left and negative steps rotate right. Empty rings stay empty. | $O(1)$ |
| `std::vector<T> to_vector() const` | Copy the elements in current logical order. | $O(N)$ |

Element access and index operations require a nonempty ring. Rotation
changes only the head index. References remain attached to the same
stored elements. Iterators refer to logical positions, so after a rotation
`*a.begin()` reads the new front.

## Iteration and resizing

Iterators cover one lap in the current order. They are random-access and
the logical range may cross the end of the storage. Standard algorithms,
range-based loops and [Fast I/O](https://m1une.github.io/m1une_library/utilities/fast_io.hpp)
can use this range directly.

| Method | Behavior | Time |
| --- | --- | --- |
| `iterator begin()`, `iterator end()` | Mutable logical range. | $O(1)$ |
| `const_iterator begin() const`, `const_iterator end() const` | Read-only logical range. | $O(1)$ |
| `const_iterator cbegin() const`, `const_iterator cend() const` | Explicit read-only iterators. | $O(1)$ |
| `reverse_iterator rbegin()`, `reverse_iterator rend()` | Traverse from back to front. | $O(1)$ |
| `const_reverse_iterator rbegin() const`, `const_reverse_iterator rend() const` | Read-only reverse iterators. | $O(1)$ |
| `void reserve(int n)` | Reserve capacity, preserving the current order. | $O(N)$ worst case |
| `void clear()` | Remove all elements. | $O(N)$ |
| `void resize(int n)`, `void resize(int n, T value)` | Keep the prefix, dropping excess elements or appending default values or copies of `value`. | $O(N+n)$ worst case |
| `void push_back(T value)` | Append to the logical end. | Amortized $O(1)$ with head zero, $O(N)$ otherwise |
| `void pop_back()` | Remove the logical last element. Requires a nonempty ring. | $O(1)$ with head zero, $O(N)$ otherwise |

When changing length with a nonzero head, `push_back`, `pop_back` and
`resize` first reorder the buffer so the logical front occupies slot zero.
Reacquire references and iterators after changing length. For example,
appending 4 to a rotated sequence `[2, 3, 1]` gives `[2, 3, 1, 4]`.

## Circular positions and intervals

Positions increase clockwise. Distances and membership use logical positions
in $[0,N)$. The right endpoint $r$ may also equal $N$. Interval splitting
returns the corresponding **storage indices** in traversal order, accounting
for the current rotation. See [`RingIndex::Ranges`](https://m1une.github.io/m1une_library/utilities/ring_index.hpp#splitting-intervals)
for the return type.

| Method | Result | Time |
| --- | --- | --- |
| `RingIndex<int> indices() const` | Independent snapshot of the current index mapping. | $O(1)$ |
| `int index(long long i) const` | Storage slot of `a[i]`. | $O(1)$ |
| `int next(int i) const`, `int prev(int i) const` | One step clockwise or counterclockwise. | $O(1)$ |
| `int advance(int i, long long steps) const` | Move by a signed number of steps. | $O(1)$ |
| `int cw_dist(int from, int to) const`, `int ccw_dist(int from, int to) const` | Steps in the indicated direction. | $O(1)$ |
| `int dist(int from, int to) const` | Shorter distance. | $O(1)$ |
| `bool contains(int l, int r, int x) const` | Membership in clockwise $[l,r)$. | $O(1)$ |
| `Ranges split(int l, int r) const` | Split clockwise $[l,r)$, empty if $l=r$. | $O(1)$ |
| `Ranges split_length(int start, int length) const` | Split `length` positions beginning at `start`, with $0\le\mathrm{length}\le N$. | $O(1)$ |
