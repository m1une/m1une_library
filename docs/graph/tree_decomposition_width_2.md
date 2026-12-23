---
title: Tree Decomposition of Width at Most Two
documentation_of: ../../graph/tree_decomposition_width_2.hpp
---

## Overview

`m1une::graph::tree_decomposition_width_2(g)` tests whether an undirected
graph has treewidth at most two. It returns a minimum-width decomposition
when successful and `std::nullopt` otherwise.

Each node of the decomposition tree holds a set of at most three original
vertices called a **bag**. Every vertex occurs in a bag, every edge has
both endpoints in some bag, and the bags containing a given vertex form
a connected subtree. These properties allow dynamic programming with
states indexed by the vertices in a bag.

## Requirements and output

Use [Graph<T>](https://m1une.github.io/m1une_library/graph/graph.hpp) with
undirected edges added by `add_edge`. Edge costs are ignored. The algorithm
skips inactive edges and loops, merges parallel edges, and leaves the graph
unchanged. Disconnected graphs are supported.

`TreeDecompositionWidth2` contains one bag per vertex. All IDs are zero-based.

| Member | Meaning |
| --- | --- |
| `int width` | Largest bag size minus one. The empty graph has width `-1`. |
| `int root` | Root bag ID, or `-1` for an empty graph. |
| `std::vector<std::vector<int>> bags` | `bags[v]` contains `v` followed by its remaining neighbors at elimination time. |
| `std::vector<int> parent` | Parent bag IDs, with `-1` at the root. Roots of other components attach to the last bag. |
| `std::vector<int> elimination_order` | Vertex and bag IDs in child-before-parent order, ready for bottom-up DP. |

## Functions and methods

Let $N$ be the vertex count and $M$ the number of stored edges. The
construction uses $O(N+M)$ extra space. The output occupies $O(N)$ space.

| Method | Description | Time |
| --- | --- | --- |
| `template <class T> std::optional<TreeDecompositionWidth2> tree_decomposition_width_2(const Graph<T>& g)` | Finds the decomposition or reports treewidth greater than two. | $O((N+M)\log(N+2))$ |
| `Graph<> TreeDecompositionWidth2::tree() const` | Builds a new undirected graph on the bag IDs from `parent`. | $O(N)$ |

## Construction

Remove isolated vertices and leaves first. When only vertices of degree
at least two remain, remove a degree-two vertex and join its neighbors.
This operation is equivalent to contracting an incident edge and simplifying
the graph. It preserves feasibility at width two. A nonempty graph of
minimum degree at least three cannot have treewidth at most two.

For reconstruction, attach each bag to the bag of its first subsequently
eliminated neighbor. That bag contains all remaining neighbors because
they form a clique. Eliminating leaves first also gives width one for
forests with edges and width zero for nonempty edgeless graphs.

## Example

<!-- verify-run -->
```cpp
#include "graph/tree_decomposition_width_2.hpp"
#include <cassert>

int main() {
    m1une::graph::Graph<> g(4);
    for (int i = 0; i < 4; ++i) g.add_edge(i, (i + 1) % 4);
    auto d = m1une::graph::tree_decomposition_width_2(g);
    assert(d && d->width == 2);
    for (int v : d->elimination_order) {
        assert(d->bags[v].front() == v);
    }
    assert(d->tree().edge_count() == 3);
    g.add_edge(0, 2);
    g.add_edge(1, 3);
    assert(!m1une::graph::tree_decomposition_width_2(g));
}
```
