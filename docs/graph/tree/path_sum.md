---
title: Vertex or Edge Add Path Sum
documentation_of: ../../../graph/tree/path_sum.hpp
---

## Overview

`m1une::tree::TreePathSum<T, EdgeCost>` supports vertex additions and
assignments on a fixed tree. Path sums include **both endpoints**.
For static vertex or edge weights see [tree cumulative sums](https://m1une.github.io/m1une_library/graph/tree/cumulative_sum.hpp).
For general ordered products see [`TreePathProduct`](https://m1une.github.io/m1une_library/graph/tree/path_product.hpp).

## Requirements and behavior

Build a connected undirected tree with `add_edge` and no deleted edges,
or pass an empty graph. For `TreePathSum` provide one value per vertex in ID order.
`EdgeCost` defaults to `int` and must hold root distances. The values supplied separately from the graph determine the sums.

`T` must form an additive commutative group with `T{}` as zero, addition,
subtraction, `+=` and `-=`. For built-in signed integers, internal unsigned
arithmetic handles cancellation. The stored vertex values and requested
answers must fit in `T`. Space usage is $O(N)$.

## Methods

| Method | Description | Time |
| --- | --- | --- |
| `explicit TreePathSum(const m1une::graph::Graph<EdgeCost>& graph, const std::vector<T>& values, int root = 0)` | Builds the LCA data and the difference array. | $O(N)$ |
| `int size() const` | Returns the number of vertices. | $O(1)$ |
| `const Lca<EdgeCost>& lca_data() const` | Returns the original rooted-tree metadata by reference. | $O(1)$ |
| `T get(int v) const` | Returns the current vertex value. | $O(1)$ |
| `void add(int v, const T& delta)` | Increments vertex `v` in place. | $O(\log N)$ |
| `void set(int v, const T& value)` | Assigns the new value to vertex `v`. | $O(\log N)$ |
| `T sum(int v) const` | Sums the path from the root to `v`. | $O(\log N)$ |
| `T sum(int u, int v) const` | Sums the path from `u` to `v`. | $O(\log N)$ |

The value at `v` contributes to the root paths of all vertices in its
preorder interval `[tin[v], tout[v])`. A [Fenwick tree](https://m1une.github.io/m1une_library/ds/range_query/fenwick_tree.hpp)
stores the differences of these root sums. With $P(v)$ denoting a root
sum and $w$ the [LCA](https://m1une.github.io/m1une_library/graph/tree/lca.hpp),
the result is $P(u)+P(v)-2P(w)+a_w$.

## Example

<!-- verify-run -->
```cpp
#include "graph/tree/path_sum.hpp"
#include <cassert>

int main() {
    m1une::graph::Graph<> g(3);
    g.add_edge(0, 1);
    g.add_edge(0, 2);
    m1une::tree::TreePathSum<long long> tree(g, {3, 4, 5});
    tree.add(0, 2);
    assert(tree.sum(1, 2) == 14);
    tree.set(1, -1);
    assert(tree.sum(1) == 4);
}
```

## Edge updates

`m1une::tree::TreeEdgePathSum<T, EdgeCost>` takes one value per edge in
insertion order. The methods above have the same signatures and bounds.
The argument to `get`, `set` or `add` is an edge ID. Both arguments to
`sum` are vertices and `size()` still counts vertices. The sum from a
vertex to itself is zero. The edge-to-child index uses $O(N)$ space
only in edge mode.

| Signature | Behavior | Time |
| --- | --- | --- |
| `explicit TreeEdgePathSum(const m1une::graph::Graph<EdgeCost>& graph, const std::vector<T>& values, int root = 0)` | Build a Fenwick tree from edge values. | $O(N)$ |

<!-- verify-run -->
```cpp
#include "graph/tree/path_sum.hpp"
#include <cassert>
int main() {
    m1une::graph::Graph<> g(3);
    int e = g.add_edge(0, 1);
    g.add_edge(1, 2);
    m1une::tree::TreeEdgePathSum<long long> sums(g, {2, 5}, 2);
    sums.add(e, 3);
    assert(sums.sum(0, 2) == 10 && sums.sum(1, 1) == 0);
}
```
