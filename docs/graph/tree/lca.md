---
title: Lowest Common Ancestor (LCA)
documentation_of: ../../../graph/tree/lca.hpp
---

## Overview

`m1une::tree::Lca<T>` answers lowest common ancestor and distance
queries on a fixed tree. Each query may choose its own root.
An iterative DFS records an Euler tour.
[Linear RMQ](https://m1une.github.io/m1une_library/ds/range_query/linear_rmq.hpp)
selects the position of the shallowest vertex between two first occurrences.
Preprocessing takes $O(N)$ time and space. All queries take $O(1)$ time.

For `kth_ancestor` or `jump`, see the
[tree algorithm guide](https://m1une.github.io/m1une_library/graph/tree/all.hpp#choosing-a-tree-algorithm).

## Requirements and behavior

`T` defaults to `int`. Use an undirected tree with `N` vertices built with
`add_edge`. Inactive edges are ignored. Only vertices reachable from the root
can be queried. For a graph with inactive edges, add the cost of scanning
their adjacency entries to construction time. The vertex count must be at
most `INT_MAX / 2`.

`T` must support construction from zero and addition. For `dist_cost` it
must also support subtraction. Choose `T` so all root distances and requested
path costs fit. For integer types up to 64 bits, `dist_cost` uses widened
arithmetic for intermediate results.

Queries leave the index unchanged. Treat the public arrays as read-only.
Use `build` after changing the tree or to recompute the public arrays for
a different root. Passing a query root `r` leaves those arrays unchanged.

## Public Members

| Member | Type | What is stored |
| --- | --- | --- |
| `root` | `int` | The root used for the DFS, or `-1` for an empty graph. |
| `parent[v]` | `int` | Parent of `v` in the rooted tree. `parent[root] == -1`. |
| `parent_edge[v]` | `int` | Edge id connecting `parent[v]` to `v`, or `-1` at the root. |
| `depth[v]` | `int` | Number of edges from `root` to `v`. |
| `dist[v]` | `T` | Sum of edge costs from `root` to `v`. |
| `subtree_size[v]` | `int` | Number of vertices in the rooted subtree of `v`. |
| `tin[v]`, `tout[v]` | `int` | DFS preorder subtree interval `[tin[v], tout[v])`. |
| `order[i]` | `int` | Vertex at preorder index `i`. |
| `first[v]` | `int` | First position of `v` in the Euler tour used for RMQ. |
| `euler[i]` | `int` | Vertex recorded at Euler-tour position `i`. |

The interval `[tin[v], tout[v])` in `order` contains the subtree of `v`.
Each reachable vertex appears once in `order` and can appear several times
in `euler`. Both `tin[v]` and `first[v]` are `-1` for unreachable vertices.

## Methods

| Method | Description | Complexity |
| --- | --- | --- |
| `Lca()` | Creates an empty index. | $O(1)$ |
| `explicit Lca(const m1une::graph::Graph<T>& g, int root_ = 0)` | Builds from the chosen root. | $O(N)$ |
| `void build(const m1une::graph::Graph<T>& g, int root_ = 0)` | Replaces the tour and index. | $O(N)$ |
| `int size() const` | Returns the original vertex count. | $O(1)$ |
| `bool empty() const` | Tests whether the graph has no vertices. | $O(1)$ |
| `bool is_ancestor(int u, int v) const` | Tests whether `u` is an ancestor of `v`, including equality. | $O(1)$ |
| `bool in_subtree(int v, int u) const` | Equivalent to `is_ancestor(u, v)`. | $O(1)$ |
| `int lca(int u, int v) const` | Returns the lowest common ancestor. | $O(1)$ |
| `int dist_edges(int u, int v) const` | Counts edges on the path. | $O(1)$ |
| `T dist_cost(int u, int v) const` | Sums edge costs on the path. | $O(1)$ |
| `std::pair<int, int> subtree_range(int v) const` | Returns `[tin[v], tout[v])` in preorder. | $O(1)$ |
| `int lca(int u, int v, int r) const` | Returns the LCA when rooted at `r`. | $O(1)$ |
| `bool is_ancestor(int u, int v, int r) const` | Tests whether `u` lies on the path from `r` to `v`. | $O(1)$ |
| `bool in_subtree(int v, int u, int r) const` | Equivalent to `is_ancestor(u, v, r)`. | $O(1)$ |
| `int parent_with_root(int v, int r) const` | Returns the neighbor of `v` toward `r`, or `-1` if `v == r`. | $O(1)$ |
| `int subtree_size_with_root(int v, int r) const` | Counts vertices in the subtree of `v` under root `r`. | $O(1)$ |
| `std::array<std::pair<int, int>, 2> subtree_ranges(int v, int r) const` | Returns two disjoint half-open intervals in the original `order`, sorted by position. Either may be empty. | $O(1)$ |

## Path queries

Every method below uses the original undirected paths, independent of the
root. Distances for projection count edges even if the tree has edge costs.

| Method | Description | Time |
| --- | --- | --- |
| `bool on_path(int u, int v, int x) const` | Tests membership of `x` on the path from `u` to `v`, including both endpoints. | $O(1)$ |
| `int median(int u, int v, int w) const` | Unique vertex common to all three pairwise paths. | $O(1)$ |
| `int project(int u, int v, int x) const` | Closest vertex on the path from `u` to `v` to `x`. Equivalent to `median(u, v, x)`. | $O(1)$ |
| `int dist_to_path(int u, int v, int x) const` | Number of edges from `x` to its projection. | $O(1)$ |
| `std::optional<std::pair<int, int>> path_intersection(int a, int b, int c, int d) const` | Endpoints of the common path, in order from `a` to `b`. Returns `std::nullopt` if disjoint. | $O(1)$ |

Projecting `a` and `b` onto the second path gives the entry and exit
vertices if the paths meet. If both projections equal `x`, the intersection
is the single vertex `(x, x)` precisely when `x` lies on the first path.

## Changing the root

The LCA under `r` is the common intersection of the three paths connecting
`u`, `v` and `r`. It is the deepest of their three pairwise LCAs under the
original root. The new depth of `v` is `dist_edges(r, v)`.

Use both intervals from `subtree_ranges(v, r)` with a segment tree or
Fenwick tree built over `order`. If `v == r`, the subtree contains every
reachable vertex. If `r` is outside the original subtree, the interval stays
the same. Otherwise exclude the subtree of the child toward `r`. The Euler
tour enters `v` from that child on its first return to `v` after visiting
`r`, which a single leftmost-minimum query finds.

## Example

<!-- verify-run -->
```cpp
#include "graph/tree/lca.hpp"
#include <cassert>

int main() {
    m1une::graph::Graph<> g(4);
    g.add_edge(0, 1, 3);
    g.add_edge(1, 2, 5);
    g.add_edge(1, 3, 7);

    m1une::tree::Lca index(g);
    assert(index.lca(2, 3) == 1);
    assert(index.dist_cost(2, 3) == 12);
    assert(index.project(0, 2, 3) == 1 && index.dist_to_path(0, 2, 3) == 1);
    auto segment = index.path_intersection(2, 0, 3, 2);
    assert(segment && segment->first == 2 && segment->second == 1);
    auto [l, r] = index.subtree_range(1);
    assert(r - l == 3);

    assert(index.lca(0, 3, 2) == 1);
    assert(index.parent_with_root(1, 2) == 2);
    // Rooting at 2 puts vertices 0, 1 and 3 below or at 1.
    int sum = 0;
    for (auto [begin, end] : index.subtree_ranges(1, 2)) {
        for (int i = begin; i < end; ++i) sum += index.order[i];
    }
    assert(sum == 4 && index.subtree_size_with_root(1, 2) == 3);
    assert(index.lca(0, 3) == 0);
}
```
