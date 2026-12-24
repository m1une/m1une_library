---
title: Undirected Graph Algorithms
documentation_of: ../../graph/undirected.hpp
---

## Overview

`graph/undirected.hpp` includes algorithms whose main interpretation is
undirected, plus the shortest-path bundle. In that bundle, use the
direction-respecting algorithms on graphs built with `add_edge`; the DAG
shortest-path helper is directed-only.

Use this header when edges represent two-way movement or an endpoint constraint
where direction should not matter.

## Included Headers

| Header | Graph orientation | Contents |
| --- | --- | --- |
| [`graph/graph.hpp`](https://m1une.github.io/m1une_library/graph/graph.hpp) | Container | `Graph<T>` and `Edge<T>` for adjacency lists. |
| [`graph/shortest_path.hpp`](https://m1une.github.io/m1une_library/graph/shortest_path.hpp) | Mixed shortest-path bundle | Use BFS, 0-1 BFS, Dijkstra, Bellman-Ford, and Warshall-Floyd on undirected graphs built with `add_edge`; DAG shortest path is directed-only. |
| [`graph/dfs.hpp`](https://m1une.github.io/m1une_library/graph/dfs.hpp) | Direction-respecting | Iterative DFS forests with parent paths, timestamps, and traversal orders. |
| [`graph/lowlink.hpp`](https://m1une.github.io/m1une_library/graph/lowlink.hpp) | Undirected only | Articulation points and bridges. |
| [`graph/biconnected_components.hpp`](https://m1une.github.io/m1une_library/graph/biconnected_components.hpp) | Undirected only | Vertex-biconnected blocks, articulation points, and block incidence. |
| [`graph/block_cut_tree.hpp`](https://m1une.github.io/m1une_library/graph/block_cut_tree.hpp) | Undirected only | Block-cut forest and original-vertex-to-node mappings. |
| [`graph/two_edge_connected_components.hpp`](https://m1une.github.io/m1une_library/graph/two_edge_connected_components.hpp) | Undirected only | Two-edge-connected components, bridges, and the contracted bridge forest. |
| [`graph/three_edge_connected_components.hpp`](https://m1une.github.io/m1une_library/graph/three_edge_connected_components.hpp) | Undirected only | Linear-time three-edge-connected vertex decomposition. |
| [`graph/st_numbering.hpp`](https://m1une.github.io/m1une_library/graph/st_numbering.hpp) | Undirected only | Bipolar numbering between specified source and sink vertices. |
| [`graph/tree_decomposition_width_2.hpp`](https://m1une.github.io/m1une_library/graph/tree_decomposition_width_2.hpp) | Undirected only | Treewidth at most two, with optimal bags, a decomposition tree and an elimination order. |
| [`graph/chordal_graph_recognition.hpp`](https://m1une.github.io/m1une_library/graph/chordal_graph_recognition.hpp) | Direction ignored | Chordality test with a perfect elimination ordering or an induced cycle as a certificate. |
| [`graph/complement_connected_components.hpp`](https://m1une.github.io/m1une_library/graph/complement_connected_components.hpp) | Direction ignored | Connected components of the complement without constructing its edges. |
| [`graph/incremental_minimum_spanning_forest.hpp`](https://m1une.github.io/m1une_library/graph/incremental_minimum_spanning_forest.hpp) | Undirected only | Maintains a minimum spanning forest under edge insertions. |
| [`graph/kruskal.hpp`](https://m1une.github.io/m1une_library/graph/kruskal.hpp) | Undirected only | Minimum spanning forest. |
| [`graph/kruskal_reconstruction_tree.hpp`](https://m1une.github.io/m1une_library/graph/kruskal_reconstruction_tree.hpp) | Undirected only | First connection weights and component intervals at a threshold. |
| [`graph/matrix_tree_theorem.hpp`](https://m1une.github.io/m1une_library/graph/matrix_tree_theorem.hpp) | Undirected or directed | Counts weighted spanning trees with a Laplacian cofactor. |
| [`graph/bipartite.hpp`](https://m1une.github.io/m1une_library/graph/bipartite.hpp) | Direction ignored / explicit bipartite sides | Two-colorability, maximum matching, minimum vertex cover, maximum independent set, and minimum edge cover. |
| [`graph/general_matching.hpp`](https://m1une.github.io/m1une_library/graph/general_matching.hpp) | Undirected only | Maximum-cardinality matching and minimum edge cover in general undirected graphs. |
| [`graph/general_weighted_matching.hpp`](https://m1une.github.io/m1une_library/graph/general_weighted_matching.hpp) | Undirected only | Maximum-total-weight matching in general undirected graphs. |
| [`graph/maximum_clique.hpp`](https://m1une.github.io/m1une_library/graph/maximum_clique.hpp) | Direction ignored | Exact maximum clique, maximum independent set, and minimum vertex cover with bitset branch-and-bound. |
| [`graph/chromatic_number.hpp`](https://m1une.github.io/m1une_library/graph/chromatic_number.hpp) | Direction ignored | Exact chromatic number for graphs with at most 20 vertices. |
| [`graph/minimum_steiner_tree.hpp`](https://m1une.github.io/m1une_library/graph/minimum_steiner_tree.hpp) | Undirected only | Exact edge- and vertex-weighted minimum Steiner-tree costs and reconstruction for a small terminal set. |
| [`graph/removal_connectivity.hpp`](https://m1une.github.io/m1une_library/graph/removal_connectivity.hpp) | Undirected only | Connectivity after deleting one vertex or one edge. |
| [`graph/replacement_paths.hpp`](https://m1une.github.io/m1une_library/graph/replacement_paths.hpp) | Undirected positive-weight graphs | Edge- and vertex-failure replacement distances along one fixed shortest path. |
| [`graph/namori.hpp`](https://m1une.github.io/m1une_library/graph/namori.hpp) | Undirected Namori graph | Ordered cycles and the trees attached to them. |
| [`graph/connected_components.hpp`](https://m1une.github.io/m1une_library/graph/connected_components.hpp) | Direction ignored | Weak/ordinary connected components. |
| [`graph/count_four_cycles.hpp`](https://m1une.github.io/m1une_library/graph/count_four_cycles.hpp) | Direction ignored | Counts four-cycles globally and for every edge, including parallel-edge choices. |
| [`graph/cycle_detection.hpp`](https://m1une.github.io/m1une_library/graph/cycle_detection.hpp) | Directed and undirected variants | Use `find_undirected_cycle(g)` for undirected graphs. |
| [`graph/enumerate_cliques.hpp`](https://m1une.github.io/m1une_library/graph/enumerate_cliques.hpp) | Direction ignored | Enumerates every nonempty clique through a callback. |
| [`graph/enumerate_triangles.hpp`](https://m1une.github.io/m1une_library/graph/enumerate_triangles.hpp) | Direction ignored | Enumerates every triangle through a callback. |
| [`graph/eulerian_trail.hpp`](https://m1une.github.io/m1une_library/graph/eulerian_trail.hpp) | Directed and undirected variants | Use `undirected_eulerian_trail(g)` for undirected graphs. |
| [`graph/grid.hpp`](https://m1une.github.io/m1une_library/graph/grid.hpp) | Undirected graph builder | Builds 4/8-neighbor grid graphs. |

## Complexity

This header is an include bundle and provides no runtime operation by itself.
See the included algorithm pages for public interfaces and complexities.
