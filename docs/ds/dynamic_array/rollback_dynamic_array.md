---
title: Rollback Dynamic Array
documentation_of: ../../../ds/dynamic_array/rollback_dynamic_array.hpp
---

## Overview

`RollbackDynamicArray<T>` is a mutable sequence backed by a randomized binary search tree with insertion, erasure, assignment, reversal, rotation, and registered snapshots.

The sequence is stored in [`DynamicArray<T>`](https://m1une.github.io/m1une_library/ds/dynamic_array/dynamic_array.hpp).
Erased slots are reused. With an active snapshot, erasing a range also
saves its values so that `rollback` can reinsert them. Inserting a range
only records its position and length, even for `a.append(a)`.

$N$ is the sequence length, $M$ the number of inserted values, and $K$
the number of erased or returned values. $V$ counts node slots including
those awaiting reuse. Bounds include amortized storage growth.

## Methods

Indices are zero-based and ranges are half-open.

| Method | Description | Complexity |
| --- | --- | --- |
| `RollbackDynamicArray()` | Builds an empty sequence. | $O(1)$ |
| `explicit RollbackDynamicArray(int n)`, `RollbackDynamicArray(int n, const T& value)` | Builds $N$ copies of a value-initialized element or the given value. | $O(N)$ |
| `explicit RollbackDynamicArray(const std::vector<T>& values)`, `explicit RollbackDynamicArray(std::vector<T>&& values)`, `RollbackDynamicArray(std::initializer_list<T> init)` | Builds from a sequence. | $O(N)$ |
| `int size() const`, `bool empty() const`, `std::size_t node_count() const` | Returns the length, emptiness, or live node count equal to $N$. | $O(1)$ |
| `T get(int pos) const` | Returns a copy of one value. | Expected $O(\log N)$ |
| `const T& at(int pos) const`, `const T& operator[](int pos) const`, `const T& front() const`, `const T& back() const` | Returns a read-only reference. | Expected $O(\log N)$ |
| `std::vector<T> to_vector() const` | Copies the sequence. | $O(N)$ |
| `std::vector<T> to_vector(int left, int right) const` | Copies only the requested range. | Expected $O(K + \log N)$ |
| `std::pair<DynamicArray<T>, DynamicArray<T>> split(int pos) const` | Copies the prefix and suffix into ordinary arrays, leaving the original intact. | $O(N)$ |
| `DynamicArray<T> split_off(int pos) const` | Copies `[pos, size())` into an ordinary array, leaving the original intact. | Expected $O(K + \log N)$ |
| `void clear()` | Clears the sequence and saves its contents if a snapshot is active. | $O(V)$ |
| `void insert(int pos, T value)` | Inserts one value. | Expected $O(\log N)$ |
| `void insert(int pos, const std::vector<T>& values)`, `void insert(int pos, std::vector<T>&& values)`, `void insert(int pos, std::initializer_list<T> values)` | Inserts $M$ values. | Expected $O(M + \log N)$ |
| `void insert(int pos, const RollbackDynamicArray& other)`, `void insert(int pos, const DynamicArray<T>& other)` | Inserts another sequence. | Expected $O(M + \log N)$ |
| `void push_back(T value)`, `void push_front(T value)` | Inserts at one end. | Expected $O(\log N)$ |
| `void append(const std::vector<T>& values)`, `void append(std::vector<T>&& values)`, `void append(const RollbackDynamicArray& other)`, `void append(const DynamicArray<T>& other)` | Appends a vector, rollback array, or ordinary array. | Same as `insert` |
| `void erase(int pos)`, `void pop_back()`, `void pop_front()` | Erases one value. | Expected $O(\log N)$ |
| `void erase(int left, int right)` | Erases `[left, right)`. | Expected $O(\log N)$ without snapshots, $O(K + \log N)$ with snapshots |
| `void set(int pos, T value)`, `void set_inplace(int pos, T value)` | Replaces one value. | Expected $O(\log N)$ |
| `void reverse(int left, int right)` | Reverses `[left, right)`. | Expected $O(\log N)$ |
| `void reverse()` | Reverses the entire sequence. | $O(1)$ |
| `void rotate(int left, int middle, int right)` | Applies `std::rotate` semantics to the range. | Expected $O(\log N)$ |
| `int snapshot()` | Registers the current state and returns its token. | $O(1)$ |
| `int snapshot_count() const` | Returns the number of active snapshots. | $O(1)$ |
| `void reserve_snapshots(int count)` | Reserves snapshot tokens. | $O(H)$ |
| `void rollback(int state)` | Undoes updates back to the given snapshot. | Expected $O(U \log N + D + S)$ |
| `void clear_history()` | Keeps the sequence and discards all history. | $O(U + D + S)$ |
| `void release()` | Clears both sequence and history. | $O(V + U + D + S)$ |

$H$ is the number of active snapshots. For the last three methods,
$U$ counts discarded update records, $D$ counts values saved by erasures
and clears in those records, and $S$ counts discarded snapshots.
For `rollback`, use the maximum $N$ reached during restoration.
The history needs $O(U + D + H)$ space for all retained records.

## Snapshot Semantics

Updates made before the first `snapshot()` retain no rollback data. A snapshot token is positive and valid only on the current path. `rollback(state)` restores that registered state, keeps it active, and invalidates newer snapshots. `clear_history()` commits the current state and invalidates every token. No per-update reversal operation is provided.

## Example

<!-- verify-run -->
```cpp
#include <cassert>
#include <vector>
#include "ds/dynamic_array/rollback_dynamic_array.hpp"

int main() {
    m1une::ds::RollbackDynamicArray<int> a({1, 2, 3});
    int state = a.snapshot();
    a.insert(1, 7);
    a.reverse();
    a.rollback(state);
    assert(a.to_vector() == std::vector<int>({1, 2, 3}));
}
```
