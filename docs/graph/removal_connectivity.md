---
title: Connectivity after a single deletion
documentation_of: ../../graph/removal_connectivity.hpp
---

## Overview

Build either index for an undirected graph with `add_edge`. Every query deletes one item independently in the original graph. The indices own a snapshot and ignore disabled edges. Disconnected graphs, parallel edges and loops are allowed. Construction uses $O(N+M)$ space.

The vertex index locates cut vertices on paths of a [block-cut forest](https://m1une.github.io/m1une_library/graph/block_cut_tree.hpp). The graph constructor removes self-loops before decomposition. The edge index uses subtree intervals of the [bridge forest](https://m1une.github.io/m1une_library/graph/two_edge_connected_components.hpp).

## Methods

| Signature | Behavior | Time |
| --- | --- | --- |
| `explicit VertexRemovalConnectivity(const Graph<T>& g)` | Build the vertex index. | $O(N+M)$ |
| `explicit VertexRemovalConnectivity(BlockCutTreeResult blocks)` | Reuse a block-cut forest. Move it to avoid copying. | $O(N)$ |
| `bool connected_without_vertex(int u, int v, int x) const` | Test connectivity after deleting `x`. False if either endpoint equals `x`. | $O(1)$ |
| `explicit EdgeRemovalConnectivity(const Graph<T>& g)` | Build the edge index. | $O(N+M)$ |
| `explicit EdgeRemovalConnectivity(const TwoEdgeConnectedComponentsResult& blocks)` | Reuse an existing decomposition. | $O(N+M)$ |
| `bool connected_without_edge(int u, int v, int id) const` | Delete exactly the given original edge ID. An inactive edge has no effect. | $O(1)$ |

## Example

<!-- verify-run -->
```cpp
#include "graph/removal_connectivity.hpp"
#include <cassert>
int main() {
    using namespace m1une::graph;
    Graph<> g(4);
    int a = g.add_edge(0, 1);
    g.add_edge(0, 1);
    int b = g.add_edge(1, 2);
    VertexRemovalConnectivity vertices(g);
    EdgeRemovalConnectivity edges(g);
    assert(!vertices.connected_without_vertex(0, 2, 1));
    assert(vertices.connected_without_vertex(0, 2, 3));
    assert(edges.connected_without_edge(0, 2, a));
    assert(!edges.connected_without_edge(0, 2, b));
}
```
