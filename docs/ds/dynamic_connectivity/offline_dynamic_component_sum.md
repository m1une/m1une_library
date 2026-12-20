---
title: Offline Dynamic Graph Vertex Add Component Sum
documentation_of: ../../../ds/dynamic_connectivity/offline_dynamic_component_sum.hpp
---

## Overview

`m1une::ds::OfflineDynamicComponentSum<T>` records edge insertions, deletions,
vertex additions and component sum queries in an undirected multigraph.
Each query refers to the graph **at the time it was recorded**. Call `solve()`
to get the answers in order. A vertex keeps its updated value after a split.

Use zero-based vertices. `T{}` must be zero, and `+=` and `-=` must implement
an additive commutative group. All intermediate sums and differences must fit
in `T`. For integer weights, `long long` is a common choice.

## Methods

Let $N$ be the number of vertices, $Q$ the number of recorded operations
and $L$ the total number of edge insertions. Each successful insertion,
deletion, addition or query advances time by one. Accessors, reservations
and `solve()` leave time unchanged.

| Method | Behavior | Time |
| --- | --- | --- |
| `OfflineDynamicComponentSum()` | Creates an empty graph. | $O(1)$ |
| `explicit OfflineDynamicComponentSum(int n)` | Creates $n\ge 0$ isolated vertices of weight zero. | $O(N)$ |
| `explicit OfflineDynamicComponentSum(std::vector<T> values)` | Creates one isolated vertex per initial value. | $O(N)$ |
| `int size() const` | Number of vertices. | $O(1)$ |
| `int edge_count() const` | Number of edges inserted, including erased ones. | $O(1)$ |
| `int query_count() const` | Number of recorded queries. | $O(1)$ |
| `int operation_count() const` | Current time $Q$. | $O(1)$ |
| `void reserve_edges(int count)` | Reserves capacity for a nonnegative number of edges. | $O(L)$ if reallocated |
| `void reserve_queries(int count)` | Reserves capacity for a nonnegative number of queries. | $O(Q)$ if reallocated |
| `int add_edge(int u, int v)` | Records an edge and returns its new zero-based ID. Parallel edges and self-loops are allowed. | Amortized $O(1)$ |
| `bool edge_alive(int edge_id) const` | Whether this insertion is still active. | $O(1)$ |
| `bool erase_edge(int edge_id)` | Removes one insertion. Returns `false` without advancing time if already erased. | $O(1)$ |
| `void add_value(int v, const T& delta)` | Records an addition to vertex $v$ only. | Amortized $O(1)$ |
| `int add_query(int v)` | Records a component sum query for $v$ and returns its zero-based answer index. | Amortized $O(1)$ |
| `std::vector<T> solve() const` | Returns all answers. May be repeated, including after more operations. | $O(N+(Q+L\log Q)\log N)$ |

Edge IDs must come from earlier insertions. The log uses $O(N+Q)$ storage.
Solving needs $O(N+Q+L\log Q)$ additional space. With no queries it returns
an empty vector immediately.

## Example

<!-- verify-run -->
```cpp
#include "ds/dynamic_connectivity/offline_dynamic_component_sum.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<long long> weights{2, 5, 7};
    m1une::ds::OfflineDynamicComponentSum<long long> graph(weights);
    int edge = graph.add_edge(0, 1);
    graph.add_value(1, 3);
    int joined = graph.add_query(0);
    graph.erase_edge(edge);
    int left = graph.add_query(0);
    int right = graph.add_query(1);
    auto sums = graph.solve();
    assert(sums[joined] == 10 && sums[left] == 2 && sums[right] == 8);
}
```

## How it works

The algorithm visits the leaves of a segment tree over time from left to right,
as in [offline dynamic connectivity](https://m1une.github.io/m1une_library/ds/dynamic_connectivity/offline_dynamic_connectivity.hpp).
It merges active edges by component size. Each vertex addition updates every
ancestor in the union forest. Undoing a merge subtracts the child's **current**
sum from the parent, so each side retains its own additions.
