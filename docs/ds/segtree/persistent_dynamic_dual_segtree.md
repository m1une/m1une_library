---
title: Persistent Dynamic Dual Segment Tree
documentation_of: ../../../ds/segtree/persistent_dynamic_dual_segtree.hpp
---

## Overview

`m1une::ds::PersistentDynamicDualSegtree` is a persistent sparse dual segment
tree for range monoid updates and point queries. Each assignment or update
returns a new version while preserving every earlier version.

`apply(l, r, x)` changes each point value `v` in `[l, r)` to
`Monoid::op(x, v)`. This order is preserved for non-commutative monoids.
Untouched coordinates have one uniform `initial_value`.

Versions derived from the same root share a block pool. Queries do
not push tags, mutate versions, or allocate nodes. Unreferenced nodes are
recycled after version destruction, assignment, or `release()`.

The `_inplace` updates mutate only the current handle with copy-on-write,
cloning shared nodes before a write and reusing unique nodes. Ordinary `set` and
`apply` continue to return new persistent versions.

The pool grows one block at a time. Each block holds a power of two
nodes, chosen to target at most 128 KiB of node data. The first block starts
small. Once it fills, adding a block leaves existing nodes in place.
`reserve(n)` is optional and reserves space for $n$ nodes in advance.
The pool retains its peak capacity until its last owner is destroyed.

## Template Parameters

* `Monoid`: A type satisfying `m1une::monoid::IsMonoid`.
* `Index`: A non-`bool` integral coordinate type. The default is `long long`.

## Construction

* `PersistentDynamicDualSegtree()`: creates an empty domain `[0, 0)`.
* `PersistentDynamicDualSegtree(Index n)`: creates `[0, n)` with identity
  values.
* `PersistentDynamicDualSegtree(Index left, Index right)`: creates
  `[left, right)` with identity values.
* `PersistentDynamicDualSegtree(Index left, Index right, T initial_value)`:
  creates a domain with the specified uniform initial point value.

Construction takes $O(1)$ time and storage.

## Methods

Let $U$ be the domain length and $K$ the number of live nodes in the shared
version family.

| Method | Description | Complexity |
| --- | --- | --- |
| `size_type size()` | Returns the unsigned domain length. | $O(1)$ |
| `bool empty()` | Returns whether the domain is empty. | $O(1)$ |
| `Index left_bound()` | Returns the left endpoint. | $O(1)$ |
| `Index right_bound()` | Returns the right endpoint. | $O(1)$ |
| `const T& initial_value()` | Returns the uniform initial point value. | $O(1)$ |
| `void reserve(size_t n)` | Reserves shared-pool space for `n` nodes. | $O(n)$ |
| `size_t node_count()` | Returns live nodes across shared versions. | $O(1)$ |
| `void release()` | Releases this root and resets the handle to the uniform initial version. | $O(F)$ |
| `PersistentDynamicDualSegtree set(Index p, T x)` | Returns a version assigning `x` at `p`. | $O(\log U)$ |
| `void set_inplace(Index p, T x)` | Assigns `x` in this version using copy-on-write. | $O(\log U)$ |
| `T get(Index p)` | Returns the current value at `p`. | $O(\log U)$ |
| `T operator[](Index p)` | Equivalent to `get(p)`. | $O(\log U)$ |
| `PersistentDynamicDualSegtree apply(Index p, T x)` | Returns a version applying `x` at `p`. | $O(\log U)$ |
| `PersistentDynamicDualSegtree apply(Index l, Index r, T x)` | Returns a version applying `x` over `[l, r)`. | $O(\log U)$ |
| `void apply_inplace(Index p, const T& x)` | Applies `x` at `p` in this version using copy-on-write. | $O(\log U)$ |
| `void apply_inplace(Index l, Index r, const T& x)` | Applies `x` over `[l, r)` in this version using copy-on-write. | $O(\log U)$ |

Each new update allocates $O(\log U)$ nodes in the worst case. Copying a
version is $O(1)$. Here $F$ is the number of nodes freed by a release. Released
slots are reused by later updates.

## Example

<!-- verify-run -->
```cpp
#include "ds/segtree/persistent_dynamic_dual_segtree.hpp"
#include "monoid/add.hpp"

#include <cassert>

int main() {
    using Add = m1une::monoid::Add<long long>;
    using Seg = m1une::ds::PersistentDynamicDualSegtree<Add>;

    Seg base(-1'000'000'000LL, 1'000'000'001LL, 0);
    Seg first = base.apply(-100, 200, 7);
    Seg second = first.apply(50, 60, 3);

    assert(base.get(55) == 0);
    assert(first.get(55) == 7);
    assert(second.get(55) == 10);
}
```
