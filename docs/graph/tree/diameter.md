---
title: Tree Diameter
documentation_of: ../../../graph/tree/diameter.hpp
---

## Overview

`tree_diameter(g)` returns a longest path in an undirected tree. It also works
on a forest and returns the longest diameter among its connected components.

The input uses `m1une::graph::Graph<T>` and should be built with `add_edge`.
Inactive edges are ignored.

For weighted trees, edge costs should be non-negative. The algorithm uses
two iterative traversals per component and reuses its arrays across the
forest. With $N$ vertices and $M$ stored edges, including inactive edges,
it takes $O(N+M)$ time and $O(N)$ extra space. For a forest with no inactive
edges, the time is $O(N)$ even if every vertex is isolated.

## Result

`TreeDiameter<T>` contains:

| Member | Description |
| --- | --- |
| `cost` | Sum of edge costs on the diameter path. |
| `edge_count` | Number of edges on the restored path. |
| `from`, `to` | Endpoints of the path, or `-1` for an empty graph. |
| `vertices` | Vertices on the path from `from` to `to`. |
| `edge_ids` | Edge ids on the path from `from` to `to`. |
| `empty()` | Returns whether no path vertices exist. |

## Function

| Function | Description | Complexity |
| --- | --- | --- |
| `template <class T> TreeDiameter<T> tree_diameter(const m1une::graph::Graph<T>& g)` | Finds a diameter path. | $O(N+M)$ |
| `template <class T> std::vector<std::vector<int>> tree_diameter_groups(const m1une::graph::Graph<T>& g)` | Groups all possible endpoints in a connected tree. | $O(N+M)$ |

## Counting diameter pairs

For a connected tree with nonnegative integral weights, two different
vertices form a diameter exactly when both appear in the output and belong
to different groups. Each group contains the farthest vertices of one
branch at the midpoint, treating zero-length edges there as one center.
A midpoint inside an edge gives two groups. Diameter zero gives one
singleton per vertex. Empty input gives no groups. Extra space is $O(N)$.

<!-- verify-run -->
```cpp
#include "graph/tree/diameter.hpp"
#include <cassert>
int main() {
    m1une::graph::Graph<> g(4);
    for (int v = 1; v < 4; ++v) g.add_edge(0, v);
    std::vector<int> color = {0, 1, 1, 2}, seen(3);
    long long pairs = 0;
    for (const auto& group : m1une::tree::tree_diameter_groups(g)) {
        for (int v : group) pairs += seen[color[v]];
        for (int v : group) ++seen[color[v]];
    }
    assert(pairs == 1);
}
```

## Example

```cpp
#include "graph/graph.hpp"
#include "graph/tree/diameter.hpp"
#include <iostream>

int main() {
    m1une::graph::Graph<int> g(4);
    g.add_edge(0, 1, 2);
    g.add_edge(1, 2, 3);
    g.add_edge(1, 3, 4);

    auto diameter = m1une::tree::tree_diameter(g);
    std::cout << diameter.cost << "\n"; // 7
}
```
