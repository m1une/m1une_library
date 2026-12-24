---
title: Labeled BFS
documentation_of: ../../graph/labeled_bfs.hpp
---

## Overview

Use edge costs as labels on directed or undirected graphs. Each active edge takes one step. Both searches start at `s`, use `dist[v] == -1` for unreachable vertices and ignore disabled edges.

`lexicographic_bfs` minimizes the number of edges, breaking ties by the full sequence of labels. `T` must be default constructible, copyable and strictly weakly ordered by `<`. `order` lists reached vertices by distance and then by label sequence. Within a layer, `rank[v]` is a dense zero-based rank, equal for equal sequences. Read `parent[v]`, `parent_edge[v]` and `last_label[v]` for reached vertices other than the source.

`alternating_color_bfs` forbids equal consecutive labels (`T` needs equality). A shortest walk can repeat vertices. Each vertex needs just two arrivals with different final colors since the second can take every edge blocked on the first visit. The distances-only version omits predecessor storage. All versions use $O(N)$ auxiliary space. In the restoration result, state
`2*v` is the first arrival and `2*v+1` is the alternative. Index `parent_state`
and `parent_edge` by state. The path helpers return the first arrival's walk
of length $d_v$ without requiring state arithmetic.

## Methods

| Signature | Behavior | Time |
| --- | --- | --- |
| `LexicographicBfsResult<T> lexicographic_bfs(const Graph<T>& g, int s)` | Rank paths layer by layer. | $O(M+N\log(N+1))$ |
| `AlternatingColorBfsResult alternating_color_bfs(const Graph<T>& g, int s)` | Find shortest valid walks with restoration. | $O(N+M)$ |
| `std::vector<int> alternating_color_distances(const Graph<T>& g, int s)` | Return only the minimum hop counts. | $O(N+M)$ |
| `bool reachable(int v) const` | Both results. Test reachability. | $O(1)$ |
| `std::vector<int> path(int v) const` | Both results. Return vertices to a reachable target, including endpoints. | $O(1+d_v)$ |
| `std::vector<int> edge_path(int v) const` | Alternating colors only. Return edge IDs to a reachable target. | $O(1+d_v)$ |

## Example

<!-- verify-run -->
```cpp
#include "graph/labeled_bfs.hpp"
#include <cassert>
int main() {
    using namespace m1une::graph;
    Graph<> g(4);
    g.add_directed_edge(0, 1, 1);
    g.add_directed_edge(0, 2, 2);
    g.add_directed_edge(1, 3, 1);
    g.add_directed_edge(2, 3, 1);
    auto a = lexicographic_bfs(g, 0);
    std::vector<int> value(4);
    for (int v : a.order) {
        if (v != 0) value[v] = value[a.parent[v]] * 10 + a.last_label[v];
    }
    assert(value[3] == 11);
    auto b = alternating_color_bfs(g, 0);
    assert(b.path(3) == std::vector<int>({0, 2, 3}));
}
```
