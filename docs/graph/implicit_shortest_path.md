---
title: Implicit Shortest Paths
documentation_of: ../../graph/implicit_shortest_path.hpp
---

## Overview

Generate outgoing edges as the search visits each state. Use the
`implicit_*` functions for integer IDs in `[0,n)` and the `sparse_*`
functions for ordered keys such as pairs or tuples. For regular grids the
[Grid helpers](https://m1une.github.io/m1une_library/graph/grid.hpp)
also handle boundaries, obstacles and path recovery.

All functions are in `m1une::graph`. Each calls `expand(v, add)`. Call
`add(to)` for unit edges or `add(to, cost)` for weighted edges. Use `add`
only inside this callback. Parallel edges, self-loops and duplicate starts
are supported. All sources start at distance zero.

* BFS minimizes the number of edges. The optional dense limit is inclusive
  and must be nonnegative.
* 0-1 BFS accepts costs 0 and 1. Dijkstra accepts finite nonnegative costs
  representable in a signed numeric type `T` with a specialized
  `std::numeric_limits`. Choose `T` wide enough for the distances you need.
  Relaxations that exceed its maximum are skipped.
* Dense searches return a distance vector with -1 for unreachable vertices.
  Sparse searches return a map containing only reached states. Keys must be
  copyable with a strict weak ordering under `std::less<State>`.
* A `_to` call stops when the target distance is final and returns that distance,
  or -1 if unreachable. The search must terminate. In particular, unrestricted
  searches require a finite reachable set.

## Generating transitions

Find the minimum number of increments or doublings. The target query uses
a visited bit per ID and two BFS layers.

<!-- verify-run -->
```cpp
#include "graph/implicit_shortest_path.hpp"
#include <cassert>

int main() {
    int n = 30;
    auto step = [&](int v, auto add) {
        if (v + 1 < n) add(v + 1);
        if (v * 2 < n) add(v * 2);
    };
    assert(m1une::graph::implicit_bfs_to(n, {1}, 10, step) == 4);
    auto dist = m1une::graph::implicit_bfs(n, {1}, step, 2);
    assert(dist[4] == 2 && dist[10] == -1);
}
```

With a pair as state, there is no need to encode positions and remaining
coupons into integer IDs. Each step costs five unless a coupon is spent.

<!-- verify-run -->
```cpp
#include "graph/implicit_shortest_path.hpp"
#include <cassert>
#include <utility>

int main() {
    using State = std::pair<int, int>;
    auto move = [](State s, auto add) {
        auto [x, coupons] = s;
        if (x == 3) return;
        add({x + 1, coupons}, 5);
        if (coupons) add({x + 1, coupons - 1}, 0);
    };
    auto d = m1une::graph::sparse_dijkstra<State>({State{0, 1}}, move);
    assert(d.at({3, 0}) == 10);
}
```

## Dense IDs

Let $K$ count source entries and $M$ count generated edges. The bounds assume
constant work per vertex and edge in the callback. All searches use $O(n)$
extra space. Dijkstra keeps at most one heap entry per vertex. Only a non-null
`path` argument allocates a parent array. It receives one shortest vertex path
including both endpoints, or an empty vector if no path exists.

| Signature | Result | Time |
| --- | --- | --- |
| `template <class Expand> std::vector<int> implicit_bfs(int n, const std::vector<int>& sources, Expand expand, int max_distance = std::numeric_limits<int>::max())` | Distance vector. | $O(n+M+K)$ |
| `template <class Expand> int implicit_bfs_to(int n, const std::vector<int>& sources, int target, Expand expand, int max_distance = std::numeric_limits<int>::max())` | Target distance. | $O(n+M+K)$ |
| `template <class Expand> std::vector<int> implicit_zero_one_bfs(int n, const std::vector<int>& sources, Expand expand)` | Distance vector. | $O(n+M+K)$ |
| `template <class Expand> int implicit_zero_one_bfs_to(int n, const std::vector<int>& sources, int target, Expand expand, std::vector<int>* path = nullptr)` | Target distance and optional path. | $O(n+M+K)$ |
| `template <class T = long long, class Expand> std::vector<T> implicit_dijkstra(int n, const std::vector<int>& sources, Expand expand)` | Distance vector. | $O((n+M)\log(n+2)+K)$ |
| `template <class T = long long, class Expand> T implicit_dijkstra_to(int n, const std::vector<int>& sources, int target, Expand expand, std::vector<int>* path = nullptr)` | Target distance and optional path. | $O((n+M)\log(n+2)+K)$ |

## Sparse states

Let $V$ be the number of discovered states, $L=\log(V+2)$ and
$P=\log(M+K+2)$. The times assume constant-cost key comparisons and copies.
BFS and 0-1 BFS use $O(V)$ extra space. Dijkstra stores the keys once in
the map and may queue multiple tentative distances, using $O(V+M)$ space.

| Signature | Result | Time |
| --- | --- | --- |
| `template <class State, class Expand> std::map<State, int> sparse_bfs(const std::vector<State>& sources, Expand expand)` | Reached states. | $O((K+M)L)$ |
| `template <class State, class Expand> int sparse_bfs_to(const std::vector<State>& sources, const State& target, Expand expand)` | Target distance. | $O((K+M)L)$ |
| `template <class State, class Expand> std::map<State, int> sparse_zero_one_bfs(const std::vector<State>& sources, Expand expand)` | Reached states. | $O((K+M)L)$ |
| `template <class State, class Expand> int sparse_zero_one_bfs_to(const std::vector<State>& sources, const State& target, Expand expand)` | Target distance. | $O((K+M)L)$ |
| `template <class State, class T = long long, class Expand> std::map<State, T> sparse_dijkstra(const std::vector<State>& sources, Expand expand)` | Reached states. | $O((K+M)P)$ |
| `template <class State, class T = long long, class Expand> T sparse_dijkstra_to(const std::vector<State>& sources, const State& target, Expand expand)` | Target distance. | $O((K+M)P)$ |
