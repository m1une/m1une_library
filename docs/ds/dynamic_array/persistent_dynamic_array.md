---
title: Persistent Dynamic Array
documentation_of: ../../../ds/dynamic_array/persistent_dynamic_array.hpp
---

## Overview

`PersistentDynamicArray` is a path-copying randomized binary search tree indexed by position. It acts like a persistent version of `DynamicArray`: update operations return a new array and leave the old version available.

Nodes are stored in a shared stable-slot pool and refer to children by integer index. Reference counts reclaim a node once no version or parent node depends on it, and reclaimed slots are reused by later updates. References returned by `at`, `front`, and `back` remain valid only while a live version depends on their node.

The structure supports index-based insertion, deletion, point assignment, reversal, rotation, splitting, and concatenation. Untouched subtrees are shared between versions.

`set` returns a new persistent version. `set_inplace` mutates this handle with
copy-on-write: it clones shared nodes on the search path and reuses unique ones,
while every other live version remains unchanged. Structural updates
continue to use the persistent-returning interface.

For a single working version, use `set_inplace` to reuse unique nodes.
Keeping every version alive retains all nodes reachable from those versions.
Released slots are reused within the same pool. The pool keeps its blocks
until the last handle to that pool is gone.

Joining two sequences chooses the root with probability proportional to
each side's length. This keeps self-concatenation efficient even when both
operands share the same nodes. For example, `auto b = a.append(a);` leaves
`a` unchanged and allocates an expected $O(\log N)$ new nodes. The resulting
length must fit in `int`.

## Complexity Notation

* $N$ is the current number of elements in the array.
* $M$ is the number of inserted or appended elements.
* $K$ is the number of elements returned by `to_vector`.

## Template Parameters

* `T`: The underlying data type of the elements.

## Construction

* `PersistentDynamicArray()`
  Constructs an empty array. ($O(1)$)

* `PersistentDynamicArray(int n)`
  Constructs an array with `n` value-initialized elements. ($O(N)$)

* `PersistentDynamicArray(int n, const T& value)`
  Constructs an array with `n` copies of `value`. ($O(N)$)

* `PersistentDynamicArray(const std::vector<T>& v)`
  Constructs an array initialized with elements from `v`. ($O(N)$)

* `PersistentDynamicArray(std::vector<T>&& v)`
  Constructs an array by moving elements from `v`. ($O(N)$)

* `PersistentDynamicArray(std::initializer_list<T> init)`
  Constructs an array initialized with an initializer list. ($O(N)$)

## Methods

| Method | Description | Complexity |
| --- | --- | --- |
| `int size() const` | Returns the number of elements. | $O(1)$ |
| `bool empty() const` | Returns whether the array is empty. | $O(1)$ |
| `void release()` | Releases this version immediately and makes this handle empty. | $O(F)$ |
| `std::size_t node_count() const` | Returns live nodes in the shared version family. | $O(1)$ |
| `PersistentDynamicArray clear() const` | Returns an empty version. | $O(1)$ |
| `PersistentDynamicArray insert(int pos, T val) const` | Returns a version with `val` inserted before index `pos`. | Expected $O(\log N)$ |
| `PersistentDynamicArray insert(int pos, const std::vector<T>& v) const` | Returns a version with all elements of `v` inserted before index `pos`. | Expected $O(M + \log N)$ |
| `PersistentDynamicArray insert(int pos, const PersistentDynamicArray& other) const` | Returns a version with `other` inserted before index `pos`. Versions sharing a pool reuse its nodes; an independently constructed array is copied into this pool. | Expected $O(\log N)$ with a shared pool; $O(M + \log N)$ otherwise |
| `PersistentDynamicArray push_back(T val) const`, `push_front(T val) const` | Returns a version with one element added. | Expected $O(\log N)$ |
| `PersistentDynamicArray append(...) const` | Appends a vector or another persistent dynamic array. | Expected $O(M + \log N)$ for a vector or independent array; $O(\log N)$ for a version sharing the pool |
| `PersistentDynamicArray erase(int pos) const` | Returns a version with the element at `pos` removed. | Expected $O(\log N)$ |
| `PersistentDynamicArray erase(int l, int r) const` | Returns a version with `[l, r)` removed. | Expected $O(\log N)$ |
| `PersistentDynamicArray pop_back() const`, `pop_front() const` | Returns a version with one element removed. | Expected $O(\log N)$ |
| `const T& at(int pos) const`, `operator[]` | Returns the element at `pos`. | Expected $O(\log N)$ |
| `T get(int pos) const` | Returns a copy of the element at `pos`. | Expected $O(\log N)$ |
| `const T& front() const`, `back() const` | Returns the first or last element. | Expected $O(\log N)$ |
| `PersistentDynamicArray set(int pos, T val) const` | Returns a version where index `pos` is overwritten by `val`. | Expected $O(\log N)$ |
| `void set_inplace(int pos, T val)` | Overwrites index `pos` in this version using copy-on-write. | Expected $O(\log N)$ |
| `PersistentDynamicArray reverse(int l, int r) const` | Returns a version with `[l, r)` reversed. | Expected $O(\log N)$ |
| `PersistentDynamicArray reverse() const` | Returns a version with the whole array reversed. | $O(1)$ |
| `PersistentDynamicArray rotate(int l, int m, int r) const` | Returns a version where `[m, r)` is moved before `[l, m)`, like `std::rotate`. | Expected $O(\log N)$ |
| `std::pair<PersistentDynamicArray, PersistentDynamicArray> split(int pos) const` | Returns `{prefix, suffix}` split at `pos`. | Expected $O(\log N)$ |
| `PersistentDynamicArray split_off(int pos) const` | Returns the suffix `[pos, N)` while leaving the current version unchanged. | Expected $O(\log N)$ |
| `std::vector<T> to_vector() const` | Dumps the entire array. | $O(N)$ |
| `std::vector<T> to_vector(int l, int r) const` | Dumps `[l, r)`, where $K = r - l$. | $O(K + \log N)$ |

Here $F$ is the number of nodes that become unreachable. Destruction and
assignment release roots automatically.

## Example

<!-- verify-run -->
```cpp
#include <cassert>
#include "ds/dynamic_array/persistent_dynamic_array.hpp"

#include <vector>

using namespace m1une::ds;

int main() {
    PersistentDynamicArray<int> a = {1, 2, 3, 4, 5};
    auto b = a.insert(2, 10);      // {1, 2, 10, 3, 4, 5}
    auto c = b.reverse(1, 5);      // {1, 4, 3, 10, 2, 5}
    auto d = c.erase(2).set(0, 7); // {7, 4, 10, 2, 5}

    assert(a.to_vector() == std::vector<int>({1, 2, 3, 4, 5}));
    assert(d.to_vector() == std::vector<int>({7, 4, 10, 2, 5}));
    auto doubled = d.append(d);
    assert(doubled.size() == 10 && d.size() == 5);
}
```
