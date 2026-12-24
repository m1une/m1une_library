---
title: Tree Path Order Statistics
documentation_of: ../../../graph/tree/path_order_statistics.hpp
---

## Overview

`m1une::tree::TreePathOrderStatistics<T, EdgeCost>` indexes a static
vertex array on a connected undirected tree. Include both endpoints.
Ranks are zero-based and duplicates count separately. For each vertex v a
persistent frequency tree stores the root path R(v). If w is the LCA, use
`R(u) + R(v) - R(w) - R(parent(w))` with an empty version above the root.

The input has no inactive edges. Empty construction is allowed. Keys must
be copyable and sortable by `<`. `EdgeCost` defaults to `int` and must
hold root distances. For D distinct keys the index uses $O(N\log(D+1))$
space. Node IDs must fit in `int`. Queries allocate no new nodes.

## Methods

| Signature | Behavior | Time |
| --- | --- | --- |
| `explicit TreePathOrderStatistics(const m1une::graph::Graph<EdgeCost>& graph, const std::vector<T>& values, int root = 0)` | Compress keys and build the index. | $O(N\log N)$ |
| `int size() const` | Number of vertices. | $O(1)$ |
| `const Lca<EdgeCost>& lca_data() const` | Borrow the rooted metadata. | $O(1)$ |
| `T kth_smallest(int u, int v, int k) const` | Element at rank k in ascending order. Requires a valid rank. | $O(\log(D+1))$ |
| `T kth_largest(int u, int v, int k) const` | Element at rank k in descending order. Requires a valid rank. | $O(\log(D+1))$ |
| `int range_freq(int u, int v, const T& upper) const` | Count values below upper. | $O(\log(D+1))$ |
| `int range_freq(int u, int v, const T& lower, const T& upper) const` | Count values in `[lower, upper)`. | $O(\log(D+1))$ |
| `std::optional<T> prev_value(int u, int v, const T& upper) const` | Largest value below upper, or `std::nullopt`. | $O(\log(D+1))$ |
| `std::optional<T> next_value(int u, int v, const T& lower) const` | Smallest value at least lower, or `std::nullopt`. | $O(\log(D+1))$ |

## Example

<!-- verify-run -->
```cpp
#include "graph/tree/path_order_statistics.hpp"
#include <cassert>
int main() {
    m1une::graph::Graph<> g(4);
    g.add_edge(0, 1);
    g.add_edge(0, 2);
    g.add_edge(2, 3);
    m1une::tree::TreePathOrderStatistics<int> t(g, {3, -1, 3, 9});
    assert(t.kth_smallest(1, 3, 1) == 3);
    assert(t.range_freq(1, 3, 3, 9) == 2);
    assert(!t.prev_value(1, 2, -1));
}
```
