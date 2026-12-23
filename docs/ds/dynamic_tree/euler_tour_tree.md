---
title: Euler Tour Tree
documentation_of: ../../../ds/dynamic_tree/euler_tour_tree.hpp
---

## Overview

`m1une::ds::EulerTourTree<ActedMonoid>` maintains a forest with vertex
values under edge insertions and deletions. Query or update a whole
connected component or one side of an edge in amortized $O(\log N)$ time.

**Subtree arguments are `(parent, v)`.** The vertices must be adjacent.
Imagine removing the edge between them and taking the component containing
`v`, including `v` itself. Swapping the arguments selects the other side.
The edge stays in the forest. There is no stored root.

If only the root changes, [Lca](https://m1une.github.io/m1une_library/graph/tree/lca.hpp#changing-the-root)
gives constant-time subtree ranges. For path updates in a changing forest,
see [LazyPathLinkCutTree](https://m1une.github.io/m1une_library/ds/dynamic_tree/lazy_path_link_cut_tree.hpp).

## Requirements

- `ActedMonoid` must satisfy [IsActedMonoid](https://m1une.github.io/m1une_library/acted_monoid/concept.hpp).
  Write `T` for `ActedMonoid::value_type` and `F` for `ActedMonoid::operator_type`.
- The value operation must be commutative. Inverses are optional, so
  [range add and minimum](https://m1une.github.io/m1une_library/acted_monoid/range_add_range_min.hpp)
  works as well as [range add and sum](https://m1une.github.io/m1une_library/acted_monoid/range_add_range_sum.hpp).
- Actions must distribute over the value operation and be independent of
  tour position. `op_comp(f, g)` applies `g` first, then `f`. Action
  composition may be noncommutative.
- Use vertices in `[0, N)` with `0 <= N <= INT_MAX / 3`. All values, products
  and composed actions must fit their types.

## Construction

For `RangeAddRangeSum<long long>`, initialize zero-valued vertices with
`EulerTourTree<Sum> tree(n, Sum::make(0))`. Each such vertex contributes
length one. The identity has length zero and stays unchanged under addition.

The vector constructor and `set` take `T` directly. Other inputs use
`ActedMonoid::make(value)`, then `ActedMonoid::make(value, v)` if only
the indexed form exists, or a conversion to `T`.

## Methods

Times assume constant-time monoid and action operations. Logarithmic bounds
are amortized. All updates mutate the forest in place. Non-`const` queries
can rearrange the internal splay trees while preserving the forest and values.

| Method | Description | Complexity |
| --- | --- | --- |
| `explicit EulerTourTree(int n, const T& value = ActedMonoid::id())` | Creates `n` isolated vertices with a common value. | $O(N)$ |
| `template <class U> explicit EulerTourTree(const std::vector<U>& values)` | Creates one isolated vertex per input element. | $O(N)$ |
| `int size() const` | Returns the vertex count. | $O(1)$ |
| `bool empty() const` | Tests if there are zero vertices. | $O(1)$ |
| `int edge_count() const` | Counts current edges. | $O(1)$ |
| `bool connected(int u, int v)` | Tests whether `u` and `v` are in the same tree. | $O(\log N)$ |
| `bool same(int u, int v)` | Equivalent to `connected(u, v)`. | $O(\log N)$ |
| `bool link(int u, int v)` | Inserts the edge and returns `true`. Returns `false` without changing the forest if already connected. | $O(\log N)$ |
| `bool cut(int u, int v)` | Removes the edge and returns `true`. Returns `false` without changing the forest if absent. | $O(\log N)$ |
| `T get(int v)` | Returns the current vertex value. | $O(\log N)$ |
| `void set(int v, const T& value)` | Replaces the vertex value. | $O(\log N)$ |
| `template <class U> requires (!std::same_as<U, T>) void set(int v, const U& value)` | Converts the input as in vector construction and replaces the value. | $O(\log N)$ |
| `void apply(int v, const F& f)` | Applies `f` to one vertex. | $O(\log N)$ |
| `int component_size(int v)` | Counts vertices in the tree containing `v`. | $O(\log N)$ |
| `T component_prod(int v)` | Aggregates that tree. | $O(\log N)$ |
| `void component_apply(int v, const F& f)` | Applies `f` to that tree. | $O(\log N)$ |
| `int subtree_size(int parent, int v)` | Counts vertices on the `v` side. | $O(\log N)$ |
| `T subtree_prod(int parent, int v)` | Aggregates the `v` side. | $O(\log N)$ |
| `void subtree_apply(int parent, int v, const F& f)` | Applies `f` to the `v` side. | $O(\log N)$ |

## Example

<!-- verify-run -->
```cpp
#include "acted_monoid/range_add_range_sum.hpp"
#include "ds/dynamic_tree/euler_tour_tree.hpp"
#include <cassert>
#include <vector>

int main() {
    using Sum = m1une::acted_monoid::RangeAddRangeSum<long long>;
    m1une::ds::EulerTourTree<Sum> tree(std::vector<int>{1, 2, 3, 4});
    tree.link(0, 1);
    tree.link(1, 2);
    tree.link(1, 3);
    tree.subtree_apply(0, 1, 10);  // Vertices 1, 2 and 3.
    assert(tree.subtree_prod(0, 1).sum == 39);
    assert(tree.subtree_prod(1, 0).sum == 1);

    tree.cut(1, 2);
    assert(tree.component_prod(0).sum == 27);
    tree.link(0, 2);
    assert(tree.subtree_prod(0, 2).sum == 13);
}
```

## Representation and space

Each tree has a cyclic Euler tour stored in a splay tree. A vertex contributes
its value once. Each edge contributes two directed markers with zero vertex
count. Rotating the tour to start at `parent -> v` makes the `v` side a
contiguous interval ending just before `v -> parent`. Lazy propagation can
therefore update all its vertices together.

A map locates both markers by the unordered pair of endpoints. Cuts release
marker pairs for reuse, so space stays $O(N)$ regardless of the number of
operations.
