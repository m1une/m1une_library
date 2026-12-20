---
title: Rollback Dynamic Lazy Monoid Array
documentation_of: ../../../ds/dynamic_array/rollback_dynamic_lazy_monoid_array.hpp
---

## Overview

`RollbackDynamicLazyMonoidArray<ActedMonoid>` is a randomized binary search tree indexed by position with
range actions and range products. `ActedMonoid` must satisfy
`m1une::acted_monoid::IsActedMonoid`. Saved states preserve lazy and reversal
tags without mutating earlier history.

## Methods

Constructors follow [`DynamicLazyMonoidArray`](https://m1une.github.io/m1une_library/ds/dynamic_array/dynamic_lazy_monoid_array.hpp).
Read-only queries carry pending actions down the tree without writing
to nodes or adding rollback records. If `ActedMonoid::commutative` is
`true`, the reversed product is omitted from both nodes and saved copies.
$N$ is the sequence length, $M$ the batch size, and $K$ the output length.

| Method | Description | Complexity |
| --- | --- | --- |
| `int size() const`, `bool empty() const` | Returns the length or checks for an empty sequence. | $O(1)$ |
| `T get(int pos) const`, `T operator[](int pos) const`, `T front() const`, `T back() const` | Reads a single value. | Expected $O(\log N)$ |
| `T prod(int l, int r) const` | Returns the ordered product on `[l, r)`. | Expected $O(\log N)$ |
| `T all_prod() const` | Returns the product of the whole sequence. | $O(1)$ |
| `std::vector<T> to_vector() const`, `std::vector<T> to_vector(int l, int r) const` | Copies all values or only `[l, r)`. | $O(N)$ for all values, expected $O(K + \log N)$ for a range |
| `std::size_t node_count() const` | Number of allocated slots including reusable ones. | $O(1)$ |
| `void reserve(std::size_t capacity)` | Reserves node storage. | $O(V)$ |
| `void clear()` | Detaches the tree and makes its nodes reusable. | $O(1)$ |
| `void insert(...)`, `void push_back(T value)`, `void push_front(T value)`, `void append(...)` | Inserts values. | Expected $O(\log N)$ for one element or $O(M + \log N)$ for a batch |
| `void erase(int pos)`, `void erase(int left, int right)`, `void pop_back()`, `void pop_front()` | Erases values. | Expected $O(\log N)$ |
| `void set(int pos, T value)`, `void set_inplace(int pos, T value)` | Replaces one value. | Expected $O(\log N)$ |
| `void apply(int pos, const F& f)`, `void apply(int left, int right, const F& f)` | Applies an action to one value or `[left, right)`. | Expected $O(\log N)$ |
| `void apply_inplace(...)` | Aliases of the `apply` overloads. | Expected $O(\log N)$ |
| `void reverse(int left, int right)`, `void reverse()` | Reverses a range or the whole sequence. | Expected $O(\log N)$; whole range is $O(1)$ |
| `void rotate(int left, int middle, int right)` | Rotates a range. | Expected $O(\log N)$ |
| `int snapshot()` | Registers the current state and returns its token. | $O(1)$ |
| `int snapshot_count() const` | Returns the number of active snapshots. | $O(1)$ |
| `void reserve_snapshots(int count)` | Reserves snapshot tokens. | $O(H)$ |
| `void rollback(int state)` | Restores the snapshot and discards newer ones. | $O(C + A + S)$ |
| `void clear_history()`, `void release()` | Discards all history, keeping or clearing the sequence respectively. | $O(V + C + H)$ |


Here $V$ counts allocated node slots, $H$ counts active snapshots, and
$C$ counts saved node changes discarded by the operation. For `rollback`,
$A$ counts newly allocated slots removed and $S$ counts newer snapshots.

Erasing a range detaches a subtree. Each subsequent insertion reuses available slots
one at a time. Rollback restores both values and the list of free slots.
Bounds include amortized storage growth.

## Snapshot Semantics

Updates made before the first `snapshot()` retain no rollback data. A snapshot token is positive and valid only on the current path. `rollback(state)` restores that registered state, keeps it active, and invalidates newer snapshots. `clear_history()` commits the current state and invalidates every token. No per-update reversal operation is provided.

Within one snapshot interval, a tree node is saved only before its first mutation; newly allocated nodes are truncated directly by rollback.

## Example

<!-- verify-run -->
```cpp
#include <cassert>
#include <vector>
#include "acted_monoid/range_add_range_sum.hpp"
#include "ds/dynamic_array/rollback_dynamic_lazy_monoid_array.hpp"

using AM = m1une::acted_monoid::RangeAddRangeSum<long long>;
int main() {
    m1une::ds::RollbackDynamicLazyMonoidArray<AM> a(std::vector<long long>{1, 2, 3});
    int state = a.snapshot();
    a.apply(0, 2, 5);
    a.erase(1);
    a.insert(1, {AM::make(7), AM::make(8)});
    assert(a.all_prod().sum == 24);
    a.rollback(state);
    assert(a.all_prod().sum == 6);
}
```
