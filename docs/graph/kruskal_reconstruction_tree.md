---
title: Kruskal Reconstruction Tree
documentation_of: ../../graph/kruskal_reconstruction_tree.hpp
---

## Overview

`m1une::graph::KruskalReconstructionTree<T>` answers two questions about
a fixed undirected graph. What is the smallest edge weight threshold that
connects two vertices? Which vertices are reachable from `v` if only edges
of weight at most `limit` may be used?

For an insertion history, use insertion times as edge weights. For ordinary
minimum spanning forests, [Kruskal](https://m1une.github.io/m1une_library/graph/kruskal.hpp)
returns the cost and selected edges directly.

## Requirements and behavior

`T` defaults to `int` and needs a strict weak ordering via `<`. Negative and
repeated weights, parallel edges, self-loops, isolated vertices and disconnected
graphs are allowed. Only active edges participate. The index is a snapshot.

Leaves `0` through `N-1` are the original vertices. Each successful union
creates node `N+i` with record `merges()[i]`. Its fields are `int left` and
`int right` (child node IDs), `int edge_id` (original edge ID) and `T weight`.
Equal-weight unions may appear in any order. Threshold queries include **all**
edges of weight equal to the limit.

## Methods

Let $N$ be the vertex count and $M$ the number of input edges. Construction
uses $O(N+M)$ temporary space and the index stores $O(N)$ values.

| Method | Result | Time |
| --- | --- | --- |
| `explicit KruskalReconstructionTree(const Graph<T>& graph)` | Builds the reconstruction forest and its query index. | $O(N+M\log(M+1))$ |
| `int size() const` | Original vertex count. | $O(1)$ |
| `const std::vector<Merge>& merges() const` | Merge records in construction order. | $O(1)$ |
| `const std::vector<int>& order() const` | Original vertices in leaf order. | $O(1)$ |
| `int position(int v) const` | Index of `v` in `order()`. | $O(1)$ |
| `int connection_node(int u, int v) const` | Lowest common ancestor, `u` if equal, or `-1` if disconnected. | $O(1)$ |
| `std::optional<T> connection_weight(int u, int v) const` | Minimum threshold. Returns `std::nullopt` for disconnected or identical vertices. | $O(1)$ |
| `bool connected(int u, int v, const T& limit) const` | Connectivity at this threshold. A vertex always reaches itself. | $O(1)$ |
| `std::pair<int, int> component_range(int v, const T& limit) const` | Half-open interval in `order()` containing exactly the component of `v`. | $O(\log N)$ |
| `int component_size(int v, const T& limit) const` | Number of original vertices in the component. | $O(\log N)$ |

The split between consecutive leaves is labelled with the ID of their merge.
The largest such ID between two leaves is their lowest common ancestor.
A [linear RMQ](https://m1une.github.io/m1une_library/ds/range_query/linear_rmq.hpp)
on negated IDs finds this merge. Binary search finds both ends of a component.

## Example

<!-- verify-run -->
```cpp
#include "graph/kruskal_reconstruction_tree.hpp"
#include "ds/segtree/segtree.hpp"
#include "monoid/add.hpp"
#include <cassert>

int main() {
    m1une::graph::Graph<> graph(4);
    graph.add_edge(0, 1, 2);
    graph.add_edge(1, 2, 5);
    graph.add_edge(0, 2, 8);
    m1une::graph::KruskalReconstructionTree tree(graph);
    assert(tree.connection_weight(0, 2) == 5);
    assert(!tree.connection_weight(0, 3));
    m1une::ds::Segtree<m1une::monoid::Add<int>> sums(4);
    for (int v = 0; v < 4; ++v) sums.set(tree.position(v), v + 1);
    auto [l, r] = tree.component_range(0, 2);
    assert(sums.prod(l, r) == 3);
    assert(tree.component_size(0, 5) == 3);
}
```
