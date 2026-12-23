---
title: Incremental Minimum Spanning Forest
documentation_of: ../../graph/incremental_minimum_spanning_forest.hpp
---

## Overview

`m1une::graph::IncrementalMinimumSpanningForest<T, Sum>` maintains a
minimum spanning forest of an undirected graph as edges arrive. Use it when
the answer is needed after each insertion. For a single static graph, see
[Kruskal](https://m1une.github.io/m1une_library/graph/kruskal.hpp).

Vertices are numbered from zero. Each insertion receives the next zero-based
edge ID, including self-loops and discarded edges. Ties favor earlier IDs,
so the forest agrees with Kruskal ordered by `(cost, id)`. Negative costs
and parallel edges are supported.

## Requirements

`T` must be default constructible, copyable and ordered by `<`.
`Sum` defaults to `std::common_type_t<T, long long>`. It must represent
zero, each converted cost, and all intermediate sums including the result
of removing an edge before adding its replacement. Use a wider `Sum` if needed.
The insertion count and the vertex and edge node indices must fit in `int`.

## Methods

| Method | Description | Complexity |
| --- | --- | --- |
| `explicit IncrementalMinimumSpanningForest(int n)` | Creates `n >= 0` isolated vertices. | $O(N)$ |
| `int size() const` | Returns the vertex count. | $O(1)$ |
| `int edge_count() const` | Returns the number of edges inserted so far. | $O(1)$ |
| `int component_count() const` | Returns the number of components including isolated vertices. | $O(1)$ |
| `Sum cost() const` | Returns the sum of forest edge costs. | $O(1)$ |
| `int add_edge(int u, int v, const T& cost)` | Inserts an edge and returns the discarded ID, or `-1` when two components merge. | Amortized $O(\log(N+1))$ |

When an insertion closes a cycle, the largest `(cost, id)` on that cycle
is discarded. Returning the new ID means the forest stayed unchanged.
The [path link-cut tree](https://m1une.github.io/m1une_library/ds/dynamic_tree/path_link_cut_tree.hpp)
stores one node per vertex and one per current forest edge. Reusing nodes
on replacement keeps total memory at $O(N)$. Costs and their arithmetic
are assumed to use constant space and time.

## Example

<!-- verify-run -->
```cpp
#include "graph/incremental_minimum_spanning_forest.hpp"
#include <cassert>

int main() {
    m1une::graph::IncrementalMinimumSpanningForest<int> forest(3);
    forest.add_edge(0, 1, 5);
    forest.add_edge(1, 2, 2);
    int removed = forest.add_edge(0, 2, 1);
    assert(removed == 0 && forest.cost() == 3);
    int discarded = forest.add_edge(0, 2, 1);
    assert(discarded == 3 && forest.component_count() == 1);
}
```
