---
title: Shortest Path
documentation_of: ../../graph/shortest_path.hpp
---

## Overview

`graph/shortest_path.hpp` includes shortest-path algorithms for `Graph<T>`
and a solver for systems of difference constraints.

Most of these algorithms are direction-respecting and can be used on directed
graphs as written or on undirected graphs built with `add_edge`. The exception
is `dag_shortest_path`, which is specifically for directed acyclic graphs.

## Choosing a Shortest Path Algorithm

Let $N$ count vertices and $M$ count stored edges, including inactive ones.
For distances from one source or the nearest of several sources, use the
first matching row. The bounds assume at most $N$ source entries.

| What do you know? | Call | Time |
| --- | --- | --- |
| The answer is the number of edges. | [`bfs`](https://m1une.github.io/m1une_library/graph/bfs.hpp) | $O(N+M)$ |
| Every active edge costs $0$ or $1$. | [`zero_one_bfs`](https://m1une.github.io/m1une_library/graph/zero_one_bfs.hpp) | $O(N+M)$ |
| The graph is a directed acyclic graph. Costs may be negative. | [`dag_shortest_path`](https://m1une.github.io/m1une_library/graph/dag_shortest_path.hpp) | $O(N+M)$ |
| Each start has its own initial distance and edges are nonnegative. | [`dijkstra_with_initial_distances`](https://m1une.github.io/m1une_library/graph/dijkstra.hpp#different-starting-costs) | $O((N+M)\log N)$ |
| All active edge costs are nonnegative. | [`dijkstra`](https://m1une.github.io/m1une_library/graph/dijkstra.hpp) | $O((N+M)\log N)$ |
| Negative edges are possible and cycles are allowed. | [`bellman_ford`](https://m1une.github.io/m1une_library/graph/bellman_ford.hpp) | $O(N(N+M))$ |

All the calls in this table accept a vector of sources. One call gives the minimum distance
over the sources at each vertex. To keep separate distances for each source,
run once per distinct source.

### Many source-target queries

For $S$ distinct sources and nonnegative costs, compare $S$ Dijkstra runs
with [`warshall_floyd(g)`](https://m1une.github.io/m1une_library/graph/warshall_floyd.hpp).
The latter takes $O(N^3+M)$ time and $O(N^2)$ space, then answers each pair
in $O(1)$. It also accepts negative edges. If all queries are known in advance,
grouping by source lets you discard each Dijkstra result after answering its
queries.

### Generating moves during a search

Use [implicit shortest paths](https://m1une.github.io/m1une_library/graph/implicit_shortest_path.hpp) for transitions computed on demand.
With integer IDs, call `implicit_bfs(n, sources, expand)`. For states like
`std::pair<int, int>`, `sparse_bfs<State>(sources, expand)` returns a map of
visited positions. The `_to` variants stop at one target. For a board,
[Grid](https://m1une.github.io/m1une_library/graph/grid.hpp) handles four or eight directions directly.

### Reading the result

* Use `reachable(v)` before reading `dist[v]`. The default Dijkstra overload
  leaves unreachable distances at `T()`, which can also be a valid distance.
* `dag_shortest_path` returns `std::nullopt` for a cycle anywhere in the
  active graph, even outside the source component.
* For Bellman-Ford, also check `affected_by_negative_cycle(v)` before using
  the distance or restoring a path. A reachable negative cycle affects only
  vertices reachable from it. For an all-pairs matrix, `has_negative_cycle(dist)`
  detects a negative cycle anywhere in the graph.

### Special queries

* For the nearest source after excluding one source color at each destination,
  use [`dijkstra_by_color`](https://m1une.github.io/m1une_library/graph/colored_dijkstra.hpp).
* For the smallest label sequence among minimum-hop paths or a ban on
  consecutive equal edge colors, use [labeled BFS](https://m1une.github.io/m1une_library/graph/labeled_bfs.hpp).
* [`k_shortest_walk`](https://m1une.github.io/m1une_library/graph/k_shortest_walk.hpp) lists walk lengths with
  nonnegative costs. Vertices and edges may repeat, and ties count separately.
* [`CowGame`](https://m1une.github.io/m1une_library/graph/cow_game.hpp) solves difference constraints such as
  $x_a-x_b\le c$ and checks feasibility across all components.
* For a fixed shortest path in an undirected graph with strictly positive
  costs, use [replacement paths](https://m1une.github.io/m1une_library/graph/replacement_paths.hpp) to evaluate
  one failed path edge or vertex at a time. Include
  `graph/replacement_paths.hpp` separately.

## Included Headers

| Header | Graph orientation | Contents |
| --- | --- | --- |
| [`graph/implicit_shortest_path.hpp`](https://m1une.github.io/m1une_library/graph/implicit_shortest_path.hpp) | Generated directed edges | Distance-only BFS, 0-1 BFS and Dijkstra for integer IDs or sparse states, with early exit for target queries. |
| [`graph/bfs.hpp`](https://m1une.github.io/m1une_library/graph/bfs.hpp) | Direction-respecting | Shortest paths by number of edges. |
| [`graph/zero_one_bfs.hpp`](https://m1une.github.io/m1une_library/graph/zero_one_bfs.hpp) | Direction-respecting | Shortest paths with edge costs `0` or `1`. |
| [`graph/dag_shortest_path.hpp`](https://m1une.github.io/m1une_library/graph/dag_shortest_path.hpp) | Directed DAG only | Shortest paths in a DAG, including negative edge costs. |
| [`graph/dijkstra.hpp`](https://m1une.github.io/m1une_library/graph/dijkstra.hpp) | Direction-respecting | Non-negative weighted shortest paths. |
| [`graph/k_shortest_walk.hpp`](https://m1une.github.io/m1une_library/graph/k_shortest_walk.hpp) | Direction-respecting | The first `k` walk lengths with non-negative edge costs. |
| [`graph/bellman_ford.hpp`](https://m1une.github.io/m1une_library/graph/bellman_ford.hpp) | Direction-respecting | Shortest paths with negative edges. |
| [`graph/colored_dijkstra.hpp`](https://m1une.github.io/m1une_library/graph/colored_dijkstra.hpp) | Direction-respecting | Nearest source with one forbidden source color. |
| [`graph/cow_game.hpp`](https://m1une.github.io/m1une_library/graph/cow_game.hpp) | Difference constraints | Feasibility, assignments, and tight bounds for difference inequalities. |
| [`graph/labeled_bfs.hpp`](https://m1une.github.io/m1une_library/graph/labeled_bfs.hpp) | Direction-respecting | Minimum hops with lexicographic labels or different consecutive colors. |
| [`graph/warshall_floyd.hpp`](https://m1une.github.io/m1une_library/graph/warshall_floyd.hpp) | Direction-respecting | All-pairs shortest paths. |

## Complexity

This header is an include bundle and provides no runtime operation by itself.
See the included algorithm pages for public interfaces and complexities.
