---
title: Offline Dynamic Bipartiteness
documentation_of: ../../../ds/dynamic_connectivity/offline_dynamic_bipartiteness.hpp
---

## Overview

`m1une::ds::OfflineDynamicBipartiteness` records undirected edge updates and
answers whether the entire graph can be two-colored at each query. It uses
a [segment tree over time](https://m1une.github.io/m1une_library/ds/segtree/segment_tree_over_time.hpp)
and a [rollback DSU with potentials](https://m1une.github.io/m1une_library/ds/dsu/rollback_potentialized_dsu.hpp).
Each active edge requires its endpoints to have different colors.

## Requirements and behavior

Vertices are numbered `[0, n)`. Parallel copies have separate edge IDs.
A self-loop makes the graph non-bipartite until removed. An empty graph
is bipartite. Store all operations before requesting answers. Each insertion,
successful deletion or query advances time once. Counts must fit in `int`.
Calling `solve()` preserves the log, so further operations can be appended.

## Methods

Let $N$ be the vertex count, $Q$ the operation count, $L$ the number of
insertions and $K$ the number of queries. The solver uses
$O(N+Q+L\log(Q+2))$ space. Edge and query IDs start at zero.

| Method | Description | Complexity |
| --- | --- | --- |
| `OfflineDynamicBipartiteness()` | Starts with zero vertices. | $O(1)$ |
| `explicit OfflineDynamicBipartiteness(int n)` | Starts with `n >= 0` isolated vertices. | $O(1)$ |
| `int size() const` | Returns the vertex count. | $O(1)$ |
| `int edge_count() const` | Counts insertions, including erased edges. | $O(1)$ |
| `int query_count() const` | Counts recorded queries. | $O(1)$ |
| `int operation_count() const` | Returns elapsed time. | $O(1)$ |
| `void reserve_edges(int count)` | Reserves insertion records. | $O(1+L)$ |
| `void reserve_queries(int count)` | Reserves query records. | $O(1+K)$ |
| `bool edge_alive(int edge_id) const` | Tests whether an inserted edge is currently active. | $O(1)$ |
| `int add_edge(int u, int v)` | Inserts an edge and returns its ID. | Amortized $O(1)$ |
| `bool erase_edge(int edge_id)` | Removes one inserted edge. Returns false without advancing time if already erased. | $O(1)$ |
| `int add_query()` | Records a whole-graph query and returns its ID. | Amortized $O(1)$ |
| `std::vector<bool> solve() const` | Returns answers in query order. | $O(1+N+Q+L\log(Q+2)\log(N+2))$ |

## Example

<!-- verify-run -->
```cpp
#include "ds/dynamic_connectivity/offline_dynamic_bipartiteness.hpp"
#include <cassert>

int main() {
    m1une::ds::OfflineDynamicBipartiteness g(3);
    g.add_edge(0, 1);
    g.add_edge(1, 2);
    int path = g.add_query();
    int edge = g.add_edge(2, 0);
    int triangle = g.add_query();
    g.erase_edge(edge);
    int restored = g.add_query();
    auto answers = g.solve();
    assert(answers[path] && !answers[triangle] && answers[restored]);
}
```
