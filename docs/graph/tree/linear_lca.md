---
title: Linear LCA
documentation_of: ../../../graph/tree/linear_lca.hpp
---

## Overview

`m1une::tree::LinearLca<T>` answers lowest common ancestor and distance
queries on a fixed rooted tree. An iterative DFS records an Euler tour.
[Linear RMQ](https://m1une.github.io/m1une_library/ds/range_query/linear_rmq.hpp)
selects the position of the shallowest vertex between two first occurrences.
Construction takes linear time and space. All queries take constant time.

## Requirements and behavior

`T` defaults to `int`. Use an undirected tree with `N` vertices built with
`add_edge`. Inactive edges are ignored. Only vertices reachable from the root
can be queried. For a graph with inactive edges, add the cost of scanning
their adjacency entries to construction time. The tour length must fit in
`int`. Choose `T` so all root distances and requested path costs fit.

The public arrays and their meanings match
[SparseTableLca](https://m1une.github.io/m1une_library/graph/tree/sparse_table_lca.hpp#public-members).
In particular, `order` is preorder, `tin` and `tout` describe subtree ranges,
and `first` indexes `euler`. Treat the arrays as read-only. An empty graph
has `root == -1`. Queries leave the index unchanged.

## Methods

| Method | Description | Complexity |
| --- | --- | --- |
| `LinearLca()` | Creates an empty index. | $O(1)$ |
| `explicit LinearLca(const m1une::graph::Graph<T>& g, int root_ = 0)` | Builds from the chosen root. | $O(N)$ |
| `void build(const m1une::graph::Graph<T>& g, int root_ = 0)` | Replaces the tour and index. | $O(N)$ |
| `int size() const` | Returns the original vertex count. | $O(1)$ |
| `bool empty() const` | Tests whether the graph has no vertices. | $O(1)$ |
| `bool is_ancestor(int u, int v) const` | Tests whether `u` is an ancestor of `v`, including equality. | $O(1)$ |
| `bool in_subtree(int v, int u) const` | Equivalent to `is_ancestor(u, v)`. | $O(1)$ |
| `int lca(int u, int v) const` | Returns the lowest common ancestor. | $O(1)$ |
| `int dist_edges(int u, int v) const` | Counts edges on the path. | $O(1)$ |
| `T dist_cost(int u, int v) const` | Sums edge costs on the path. | $O(1)$ |
| `std::pair<int, int> subtree_range(int v) const` | Returns `[tin[v], tout[v])` in preorder. | $O(1)$ |

## Example

<!-- verify-run -->
```cpp
#include "graph/tree/linear_lca.hpp"
#include "graph/tree/virtual_tree.hpp"
#include <cassert>

int main() {
    m1une::graph::Graph<> g(4);
    g.add_edge(0, 1, 3);
    g.add_edge(1, 2, 5);
    g.add_edge(1, 3, 7);
    using Lca = m1une::tree::LinearLca<>;
    Lca index(g);
    assert(index.lca(2, 3) == 1);
    assert(index.dist_cost(2, 3) == 12);
    m1une::tree::VirtualTree<int, Lca> builder(g);
    assert(builder.build({2, 3}).root_vertex() == 1);
}
```
