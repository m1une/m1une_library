---
title: Offline Tree Path Additions
documentation_of: ../../../graph/tree/path_add.hpp
---

## Overview

`m1une::tree::TreePathAdd<T, EdgeCost>` adds to both endpoints and every
vertex between them. `TreeEdgePathAdd<T, EdgeCost>` adds only to the
traversed edges. A batch of Q additions and one call to `values()` takes
$O(N+Q)$ time and $O(N)$ space. No list of updates is stored.

Use a connected undirected tree with no inactive edges, or an empty graph.
`EdgeCost` defaults to `int` and must hold root distances. `T` is an
additive group with `T{}`, `+=` and `-=`. For signed integers up to 64 bits,
only the final totals must fit. The differences are accumulated in reverse
preorder. The LCA is subtracted twice in edge mode. In vertex mode subtract
once at the LCA and once at its parent if present.

## Methods

| Signature | Behavior | Time |
| --- | --- | --- |
| `explicit TreePathAdd(const m1une::graph::Graph<EdgeCost>& graph, int root = 0)` | Initialize all vertex totals to zero. | $O(N)$ |
| `explicit TreeEdgePathAdd(const m1une::graph::Graph<EdgeCost>& graph, int root = 0)` | Initialize all edge totals to zero. | $O(N)$ |
| `int size() const` | Number of vertices in either mode. | $O(1)$ |
| `const Lca<EdgeCost>& lca_data() const` | Borrow the tree metadata. | $O(1)$ |
| `void add_path(int u, int v, const T& delta)` | Add in place. For `u == v` the edge path is empty. | $O(1)$ |
| `std::vector<T> values() const` | Return a fresh snapshot in vertex or edge ID order. More updates can follow. | $O(N)$ |
| `void clear()` | Reset totals while keeping the rooted tree. | $O(N)$ |

## Example

<!-- verify-run -->
```cpp
#include "graph/tree/path_add.hpp"
#include <cassert>
int main() {
    m1une::graph::Graph<> g(3);
    g.add_edge(0, 1);
    g.add_edge(0, 2);
    m1une::tree::TreePathAdd<int> add(g);
    add.add_path(1, 2, 3);
    add.add_path(0, 1, -1);
    assert((add.values() == std::vector<int>{2, 2, 3}));
}
```
