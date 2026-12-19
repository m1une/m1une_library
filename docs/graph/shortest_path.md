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

## Included Headers

| Header | Graph orientation | Contents |
| --- | --- | --- |
| [`graph/bfs.hpp`](https://m1une.github.io/m1une_library/graph/bfs.hpp) | Direction-respecting | Shortest paths by number of edges. |
| [`graph/zero_one_bfs.hpp`](https://m1une.github.io/m1une_library/graph/zero_one_bfs.hpp) | Direction-respecting | Shortest paths with edge costs `0` or `1`. |
| [`graph/dag_shortest_path.hpp`](https://m1une.github.io/m1une_library/graph/dag_shortest_path.hpp) | Directed DAG only | Shortest paths in a DAG, including negative edge costs. |
| [`graph/dijkstra.hpp`](https://m1une.github.io/m1une_library/graph/dijkstra.hpp) | Direction-respecting | Non-negative weighted shortest paths. |
| [`graph/k_shortest_walk.hpp`](https://m1une.github.io/m1une_library/graph/k_shortest_walk.hpp) | Direction-respecting | The first `k` walk lengths with non-negative edge costs. |
| [`graph/bellman_ford.hpp`](https://m1une.github.io/m1une_library/graph/bellman_ford.hpp) | Direction-respecting | Shortest paths with negative edges. |
| [`graph/cow_game.hpp`](https://m1une.github.io/m1une_library/graph/cow_game.hpp) | Difference constraints | Feasibility, assignments, and tight bounds for difference inequalities. |
| [`graph/warshall_floyd.hpp`](https://m1une.github.io/m1une_library/graph/warshall_floyd.hpp) | Direction-respecting | All-pairs shortest paths. |

## Complexity

This header is an include bundle and provides no runtime operation by itself.
See the included algorithm pages for public interfaces and complexities.
