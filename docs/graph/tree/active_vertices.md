---
title: Active Vertices on a Tree
documentation_of: ../../../graph/tree/active_vertices.hpp
---

## Overview

Mark or unmark vertices on a fixed connected undirected tree using
four independent indexes in `m1une::tree`. All start empty. Supply a tree
with no disabled edges, or an empty graph. Use nonnegative integer weights
of type `T` (default `int`) with every path cost and requested total in range.

`ActiveTreeDiameter` merges endpoint pairs in a segment tree. A farthest
vertex is always among those endpoints. `NearestActiveVertex` and
`ActiveTreeDistanceSum` build a [vertex ranking](https://m1une.github.io/m1une_library/graph/tree/vertex_ranking.hpp)
from the existing LCA traversal in linear time. The first common ancestor of
a query and its nearest active vertex in the decomposition lies on their
original path. Checking the nearest candidate at each ancestor therefore
suffices.
`ActiveTreeDistanceSum<T, Sum = long long>` keeps both counts and sums of
distances at each separator. A query excludes the child branch containing
the query vertex to count every marked vertex exactly once. Choose `Sum`
large enough for the sum from any vertex and the total over all unordered
pairs, for example `__int128_t` on a large weighted tree.
`ActiveSteinerTree` tracks Euler-order neighbors and adds or removes just
the branch from the changed vertex to their connecting path.

For $N$ vertices the diameter, distance sum and Steiner indexes each use
$O(N)$ space. The nearest index stores a min-heap at each separator. Each
active vertex keeps its positions in the ancestor heaps so erasing a vertex
removes its entries immediately. Vector capacities are reused. If $K$ distinct
vertices have ever been inserted, space is $O(N+K\log(N+1))$. Repeated
updates to the same set of vertices cannot grow storage without bound.
Queries never mutate the indexes.

## Methods

| Signature | Behavior | Time |
| --- | --- | --- |
| `explicit ActiveTreeDiameter(const m1une::graph::Graph<T>& g)` | Build the diameter index. | $O(N)$ |
| `explicit NearestActiveVertex(const m1une::graph::Graph<T>& g)` | Build the nearest index. | $O(N)$ |
| `explicit ActiveTreeDistanceSum(const m1une::graph::Graph<T>& g)` | Build the distance sum index. | $O(N)$ |
| `explicit ActiveSteinerTree(const m1une::graph::Graph<T>& g)` | Build the subtree weight index. | $O(N)$ |
| `int size() const` | Active count in any index. | $O(1)$ |
| `bool contains(int v) const` | Is v active? | $O(\log N)$ for Steiner, $O(1)$ otherwise |
| `bool insert(int v)` | Activate v. Return true exactly when the set changed. | Amortized $O(\log^2 N)$ for nearest, $O(\log N)$ otherwise |
| `bool erase(int v)` | Deactivate v with the same return convention. | $O(\log^2 N)$ for nearest, $O(\log N)$ otherwise |
| `std::optional<Diameter> diameter() const` | Diameter index. Fields `int from, to` and `T cost`. Equal endpoints for a singleton. | $O(1)$ |
| `std::optional<std::pair<T, int>> farthest(int v) const` | Diameter index. Distance and any maximizing active vertex. | $O(1)$ |
| `std::optional<std::pair<T, int>> nearest(int v) const` | Nearest index. Distance and smallest minimizing vertex ID. | $O(\log N)$ |
| `Sum sum(int v) const` | Sum of distances from v to the active set. | $O(\log N)$ |
| `Sum pair_sum() const` | Sum over unordered pairs in the active set. | $O(1)$ |
| `T weight() const` | Steiner index. Weight of the minimal connecting subtree. Zero for at most one vertex. | $O(1)$ |

The three optional queries return `std::nullopt` when the active set is empty.

## Example

<!-- verify-run -->
```cpp
#include "graph/tree/active_vertices.hpp"
#include <cassert>
int main() {
    m1une::graph::Graph<> g(4);
    for (int v = 1; v < 4; ++v) g.add_edge(0, v);
    m1une::tree::ActiveTreeDiameter d(g);
    m1une::tree::NearestActiveVertex q(g);
    m1une::tree::ActiveSteinerTree s(g);
    m1une::tree::ActiveTreeDistanceSum sums(g);
    for (int v : {1, 2, 3}) {
        d.insert(v);
        q.insert(v);
        s.insert(v);
        sums.insert(v);
    }
    assert(d.diameter()->cost == 2 && d.farthest(1)->first == 2);
    assert(sums.sum(0) == 3 && sums.pair_sum() == 6);
    q.erase(1);
    assert(q.nearest(1)->second == 2 && s.weight() == 3);
}
```
