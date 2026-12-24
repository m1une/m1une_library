---
title: Grid
documentation_of: ../../graph/grid.hpp
---

## Overview

`Grid` is a helper for treating an `H x W` grid as a graph with `H * W`
vertices. It centralizes the standard conversion:

```cpp
id(i, j) = i * W + j
pos(v) = {v / W, v % W}
```

Use it when a problem gives cells as `(i, j)` but graph algorithms expect a
single vertex id.

Blocked cells are not compressed away by the graph builders. The generated
graph always has `H * W` vertices, so `grid.id(i, j)` remains valid and stable
for every cell. Blocked cells simply become isolated if you use a passable
predicate.

Both dimensions must be nonnegative. The cell count and the number of
edges in a generated graph must each fit in `int`.

## Direct grid BFS

Use `bfs4` or `bfs8` for distances without building edges or parent arrays.
Supply cell IDs and a predicate `passable(row, col)`. Duplicate and blocked
starts are ignored. Index the result by `id(i,j)`. A distance of -1 means
blocked, unreachable or farther than the inclusive nonnegative limit.
Both searches use O(HW) space. K denotes the number of supplied starts.

<!-- verify-run -->
```cpp
#include "graph/grid.hpp"
#include <cassert>
int main() {
    m1une::graph::Grid g(3, 4);
    auto open = [](int i, int j) { return i != 1 || j != 1; };
    auto d = g.bfs4({g.id(0, 0), g.id(2, 3)}, open, 1);
    assert(d[g.id(2, 2)] == 1 && d[g.id(0, 2)] == -1);
}
```

## Choosing a search

Use `bfs4_if` or `bfs8_if` when a step depends on **both** cells.
The callback `can_move(i,j,x,y)` receives the current row and column and
the destination row and column. The starting IDs are accepted as given.
For `bfs4_to` and `bfs8_to` pass either this four-argument rule or a
two-argument passability predicate. The latter filters the starts as well.
These target searches store one visited bit per cell and two BFS layers.

For BFS, `restore_path4` and `restore_path8` walk backwards through distances
that decrease by one. Use the same movement rule for directed searches.
For ordinary passability the distance vector already identifies blocked cells.
The returned IDs run from one of the sources to the target, inclusive.
An unreachable target or missing predecessor yields an empty path.

<!-- verify-run -->
```cpp
#include "graph/grid.hpp"
#include <cassert>

int main() {
    m1une::graph::Grid g(2, 3);
    auto east = [](int, int j, int, int y) { return y > j; };
    auto d = g.bfs4_if({0}, east);
    auto path = g.restore_path4(d, 2, east);
    assert(path == std::vector<int>({0, 1, 2}));
    assert(g.bfs4_to({2}, 0, east) == -1);
    auto [count, id] = g.components4([](int, int j) { return j != 1; });
    assert(count == 2 && id[1] == -1 && id[2] == id[5]);
}
```

## Weighted moves

Use `cost(i,j,x,y)` to return the cost of a directed move. Return a number
when all moves are allowed, or a `std::optional<T>` with `std::nullopt` for
forbidden moves. Starts are accepted as given. Use 0 or 1 for 0-1 BFS and
finite nonnegative weights for Dijkstra. Choose a signed numeric distance
type that can represent all required distances.

All searches generate only in-bounds neighbors. Full searches return a flat
distance vector with -1 for unreachable cells. Target searches stop when
the distance is final and return -1 if unreachable. Weighted target searches
allocate parents only when a path pointer is supplied. This also handles
zero-cost cycles. The output path includes both endpoints and is empty on
failure.

<!-- verify-run -->
```cpp
#include "graph/grid.hpp"
#include <cassert>
#include <optional>

int main() {
    m1une::graph::Grid g(2, 3);
    auto cost = [](int, int, int x, int y) -> std::optional<int> {
        if (x == 0 && y == 1) return std::nullopt;
        return y == 2 ? 1 : 0;
    };
    std::vector<int> path;
    assert(g.zero_one_bfs4_to({0}, 2, cost, &path) == 2);
    assert(path.front() == 0 && path.back() == 2);
    auto dist = g.dijkstra4<long long>({0}, cost);
    assert(dist[1] == -1 && dist[2] == 2);
}
```

## Components

`components4` and `components8` flood-fill passable cells and return
`GridComponents` with fields `int count` and `std::vector<int> id`. Labels
are zero-based in order of the first row-major cell of each component.
Blocked cells have ID -1. No adjacency lists are stored.

## Graph Orientation

The graph builders create undirected grid graphs. Use `graph4` for four-way
movement and `graph8` for eight-way movement.

## How to Use It

Create `Grid grid(H, W)`, then use `id(i, j)` before calling graph algorithms
and `pos(v)` when you need to convert an answer back to grid coordinates.

For local movement without constructing a graph, use `adj4(i, j)` or
`adj8(i, j)`. These return only cells inside the grid.

For graph construction:

* `graph4()` builds an undirected 4-neighbor graph with every cell passable.
* `graph8()` builds an undirected 8-neighbor graph with every cell passable.
* `graph4(passable)` and `graph8(passable)` skip edges incident to blocked
  cells.

The passable predicate must be callable as `bool passable(int i, int j)`.

Use `for_each_adj4` and `for_each_adj8` to visit neighbors without
allocating a temporary vector. They skip out-of-bounds cells and preserve
the offset-array order. The ID variants use the same order.

<!-- verify-run -->
```cpp
#include "graph/grid.hpp"
#include <cassert>

int main() {
    m1une::graph::Grid g(3, 4);
    int count = 0;
    g.for_each_adj4(0, 0, [&](int, int) { ++count; });
    assert(count == 2);
}
```

## Fields and Methods

| Member | Type / Signature | Meaning | Complexity |
| --- | --- | --- | --- |
| `di4` | `static constexpr std::array<int, 4>` | Row offsets for 4-neighbor movement. | $O(1)$ |
| `dj4` | `static constexpr std::array<int, 4>` | Column offsets for 4-neighbor movement. | $O(1)$ |
| `di8` | `static constexpr std::array<int, 8>` | Row offsets for 8-neighbor movement. | $O(1)$ |
| `dj8` | `static constexpr std::array<int, 8>` | Column offsets for 8-neighbor movement. | $O(1)$ |
| Constructor | `Grid()` | Creates an empty grid. | $O(1)$ |
| Constructor | `Grid(int h, int w)` | Creates an `h x w` grid. | $O(1)$ |
| `height` | `int height() const` | Returns `h`. | $O(1)$ |
| `width` | `int width() const` | Returns `w`. | $O(1)$ |
| `size` | `int size() const` | Returns `h * w`. | $O(1)$ |
| `empty` | `bool empty() const` | Returns whether the grid has no cells. | $O(1)$ |
| `inside` | `bool inside(int i, int j) const` | Returns whether `(i, j)` is inside the grid. | $O(1)$ |
| `id` | `int id(int i, int j) const` | Converts cell `(i, j)` to vertex id. | $O(1)$ |
| `pos` | `std::pair<int, int> pos(int v) const` | Converts vertex id `v` to `(i, j)`. | $O(1)$ |
| `for_each_adj4` | `template <class F> void for_each_adj4(int i, int j, F&& f) const` | Calls `f(ni, nj)` for each neighbor. | At most 4 calls |
| `for_each_adj4_id` | `template <class F> void for_each_adj4_id(int v, F&& f) const` | Calls `f(to)` for each neighbor ID. | At most 4 calls |
| `for_each_adj8` | `template <class F> void for_each_adj8(int i, int j, F&& f) const` | Calls `f(ni, nj)` for each neighbor. | At most 8 calls |
| `for_each_adj8_id` | `template <class F> void for_each_adj8_id(int v, F&& f) const` | Calls `f(to)` for each neighbor ID. | At most 8 calls |
| `adj4` | `std::vector<std::pair<int, int>> adj4(int i, int j) const` | Returns inside 4-neighbor cells of `(i, j)`. | $O(1)$ |
| `adj8` | `std::vector<std::pair<int, int>> adj8(int i, int j) const` | Returns inside 8-neighbor cells of `(i, j)`. | $O(1)$ |
| `adj4_ids` | `std::vector<int> adj4_ids(int v) const` | Returns inside 4-neighbor vertex ids of `v`. | $O(1)$ |
| `adj8_ids` | `std::vector<int> adj8_ids(int v) const` | Returns inside 8-neighbor vertex ids of `v`. | $O(1)$ |
| `bfs4` | `template <class Passable> std::vector<int> bfs4(const std::vector<int>& sources, Passable passable, int max_distance = std::numeric_limits<int>::max()) const` | Minimum four-way distances. | $O(HW+K)$ |
| `bfs8` | `template <class Passable> std::vector<int> bfs8(const std::vector<int>& sources, Passable passable, int max_distance = std::numeric_limits<int>::max()) const` | Minimum eight-way distances. | $O(HW+K)$ |
| `bfs4_if` | `template <class CanMove> std::vector<int> bfs4_if(const std::vector<int>& sources, CanMove can_move, int max_distance = std::numeric_limits<int>::max()) const` | Distances with directed moves. | $O(HW+K)$ |
| `bfs4_to` | `template <class Rule> int bfs4_to(const std::vector<int>& sources, int target, Rule rule, int max_distance = std::numeric_limits<int>::max()) const` | Target distance. | $O(HW+K)$ |
| `restore_path4` | `template <class CanMove = AllowAll> std::vector<int> restore_path4(const std::vector<int>& dist, int target, CanMove can_move = {}) const` | Restore a BFS path of length $D$. | $O(D+1)$ |
| `components4` | `template <class Passable> GridComponents components4(Passable passable) const` | Label passable regions. | $O(HW+1)$ |
| `zero_one_bfs4` | `template <class Cost> std::vector<int> zero_one_bfs4(const std::vector<int>& sources, Cost cost) const` | All distances. | $O(HW+K)$ |
| `zero_one_bfs4_to` | `template <class Cost> int zero_one_bfs4_to(const std::vector<int>& sources, int target, Cost cost, std::vector<int>* path = nullptr) const` | Target distance and optional path. | $O(HW+K)$ |
| `dijkstra4` | `template <class T = long long, class Cost> std::vector<T> dijkstra4(const std::vector<int>& sources, Cost cost) const` | All distances. | $O(HW\log(HW+2)+K)$ |
| `dijkstra4_to` | `template <class T = long long, class Cost> T dijkstra4_to(const std::vector<int>& sources, int target, Cost cost, std::vector<int>* path = nullptr) const` | Target distance and optional path. | $O(HW\log(HW+2)+K)$ |
| `bfs8_if` | `template <class CanMove> std::vector<int> bfs8_if(const std::vector<int>& sources, CanMove can_move, int max_distance = std::numeric_limits<int>::max()) const` | Distances with directed moves. | $O(HW+K)$ |
| `bfs8_to` | `template <class Rule> int bfs8_to(const std::vector<int>& sources, int target, Rule rule, int max_distance = std::numeric_limits<int>::max()) const` | Target distance. | $O(HW+K)$ |
| `restore_path8` | `template <class CanMove = AllowAll> std::vector<int> restore_path8(const std::vector<int>& dist, int target, CanMove can_move = {}) const` | Restore a BFS path of length $D$. | $O(D+1)$ |
| `components8` | `template <class Passable> GridComponents components8(Passable passable) const` | Label passable regions. | $O(HW+1)$ |
| `zero_one_bfs8` | `template <class Cost> std::vector<int> zero_one_bfs8(const std::vector<int>& sources, Cost cost) const` | All distances. | $O(HW+K)$ |
| `zero_one_bfs8_to` | `template <class Cost> int zero_one_bfs8_to(const std::vector<int>& sources, int target, Cost cost, std::vector<int>* path = nullptr) const` | Target distance and optional path. | $O(HW+K)$ |
| `dijkstra8` | `template <class T = long long, class Cost> std::vector<T> dijkstra8(const std::vector<int>& sources, Cost cost) const` | All distances. | $O(HW\log(HW+2)+K)$ |
| `dijkstra8_to` | `template <class T = long long, class Cost> T dijkstra8_to(const std::vector<int>& sources, int target, Cost cost, std::vector<int>* path = nullptr) const` | Target distance and optional path. | $O(HW\log(HW+2)+K)$ |
| `graph4` | `Graph<int> graph4() const` | Builds an undirected 4-neighbor graph with all cells passable. | $O(H \cdot W)$ |
| `graph8` | `Graph<int> graph8() const` | Builds an undirected 8-neighbor graph with all cells passable. | $O(H \cdot W)$ |
| `graph4` | `template <class Passable> Graph<int> graph4(Passable passable) const` | Builds an undirected 4-neighbor graph using a passable predicate. | $O(H \cdot W)$ |
| `graph8` | `template <class Passable> Graph<int> graph8(Passable passable) const` | Builds an undirected 8-neighbor graph using a passable predicate. | $O(H \cdot W)$ |

## Example

```cpp
#include "graph/bfs.hpp"
#include "graph/grid.hpp"
#include <iostream>
#include <string>
#include <vector>

int main() {
    int H = 3, W = 4;
    std::vector<std::string> S = {
        "....",
        ".##.",
        "....",
    };

    m1une::graph::Grid grid(H, W);
    auto passable = [&](int i, int j) {
        return S[i][j] != '#';
    };

    auto g = grid.graph4(passable);
    int s = grid.id(0, 0);
    int t = grid.id(2, 3);

    auto res = m1une::graph::bfs(g, s);
    std::cout << res.dist[t] << "\n";

    for (int v : res.path(t)) {
        auto [i, j] = grid.pos(v);
        std::cout << "(" << i << "," << j << ") ";
    }
    std::cout << "\n";
}
```
