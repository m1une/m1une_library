---
title: Graph All
documentation_of: ../../graph/all.hpp
---

## Overview

`graph/all.hpp` includes the general graph bundle plus the tree and flow
subcategories. It is convenient when writing quickly during a contest and you do
not want to manage individual graph includes.

Public namespaces stay flat and short: general graph helpers use
`m1une::graph`, tree helpers use `m1une::tree`, and flow helpers use
`m1une::flow`.

Choose a [shortest path algorithm](https://m1une.github.io/m1une_library/graph/shortest_path.hpp#choosing-a-shortest-path-algorithm)
by edge costs and source count, or a
[tree algorithm](https://m1une.github.io/m1une_library/graph/tree/all.hpp#choosing-a-tree-algorithm)
by the queries and updates you need.
For independent single vertex or edge deletions, use
[removal connectivity](https://m1une.github.io/m1une_library/graph/removal_connectivity.hpp).
For changing edge sets, check the
[connectivity guide](https://m1une.github.io/m1une_library/ds/dynamic_connectivity/all.hpp#choosing-a-connectivity-algorithm).
For capacities, costs and cuts, see the
[flow guide](https://m1une.github.io/m1une_library/graph/flow/flow.hpp#choosing-a-flow-algorithm).

## Choosing a Matching Algorithm

Let $N$ count vertices and $M$ count edges. For bipartite graphs let $L$
and $R$ be the side sizes. Decide whether the objective is the number of
pairs, their total weight, or a required assignment.

| Problem | Use | Time or construction |
| --- | --- | --- |
| Most pairs, two known sides | [`BipartiteMatching`](https://m1une.github.io/m1une_library/graph/bipartite.hpp) | $O((N+M)\sqrt N)$ |
| Most pairs, odd cycles allowed | [`GeneralMatching`](https://m1une.github.io/m1une_library/graph/general_matching.hpp) | $O((N+M)\sqrt N)$ |
| Maximum total integer weight, vertices may stay unmatched | [`GeneralWeightedMatching`](https://m1une.github.io/m1une_library/graph/general_weighted_matching.hpp) | $O(N+NM\log N)$ |
| Rectangular cost matrix, match every vertex on the smaller side | [`hungarian_min` or `hungarian_max`](https://m1une.github.io/m1une_library/optimization/hungarian.hpp) | $O(\min(L,R)^2\max(L,R))$ |
| Bipartite graph with forbidden pairs, quotas or a prescribed number of pairs | [Minimum-cost flow](https://m1une.github.io/m1une_library/graph/flow/flow.hpp#choosing-a-flow-algorithm) | Add only allowed pairs, each with unit capacity. Put quotas on the terminal edges. |

If the sides are unknown, `make_bipartite_matching(g)` returns `std::nullopt`
when two-coloring fails. On a bipartite graph, the same solver also provides
a minimum vertex cover and a maximum independent set.

For a matrix of all negative weights, `hungarian_max` still fills the smaller
side, while `GeneralWeightedMatching` selects no edges. The latter ignores
nonpositive weights and does not break ties by cardinality. Include
`optimization/hungarian.hpp` separately for assignment.

## Included Headers

| Header | Graph orientation | Contents |
| --- | --- | --- |
| [`graph/graph.hpp`](https://m1une.github.io/m1une_library/graph/graph.hpp) | Container | `Graph<T>` and `Edge<T>` adjacency-list container. |
| [`graph/dag.hpp`](https://m1une.github.io/m1une_library/graph/dag.hpp) | Directed DAG only | Ordering, shortest and longest paths, path counts, reachability, transitive reduction, and minimum path cover. |
| [`graph/tree/all.hpp`](https://m1une.github.io/m1une_library/graph/tree/all.hpp) | Tree algorithms | Euler tours, rooted-tree metadata, LCA, HLD, Mo path queries, distance frequencies, Cartesian trees, virtual trees, tree hashing, rerooting DP, static top trees, vertex ranking, and centroid decomposition. |
| [`graph/flow/flow.hpp`](https://m1une.github.io/m1une_library/graph/flow/flow.hpp) | Flow networks | Max flow, min-cost flow, bounded flow, bounded min-cost flow, and Gomory-Hu trees. |
| [`graph/counting.hpp`](https://m1une.github.io/m1une_library/graph/counting.hpp) | Counting formulas | Counts common labeled graph classes, tournaments, DAGs, and unlabeled trees by vertex number. |
| [`graph/matrix_tree_theorem.hpp`](https://m1une.github.io/m1une_library/graph/matrix_tree_theorem.hpp) | Undirected or directed | Counts weighted spanning trees and rooted arborescences by determinant. |
| [`graph/range_edge_graph.hpp`](https://m1une.github.io/m1une_library/graph/range_edge_graph.hpp) | Directed graph builder | Compact point-to-range, range-to-point, and range-to-range edges using segment trees. |
| [`graph/shortest_path.hpp`](https://m1une.github.io/m1une_library/graph/shortest_path.hpp) | Direction-respecting / DAG-specific | Cow game difference constraints, BFS, 0-1 BFS, DAG shortest path, Dijkstra, k-shortest walk, Bellman-Ford, and Warshall-Floyd. |
| [`graph/directed.hpp`](https://m1une.github.io/m1une_library/graph/directed.hpp) | Directed-oriented bundle | Directed algorithms plus shortest paths. |
| [`graph/undirected.hpp`](https://m1une.github.io/m1une_library/graph/undirected.hpp) | Undirected-oriented bundle | Undirected algorithms plus shortest paths and grid helpers. |
| [`graph/implicit_shortest_path.hpp`](https://m1une.github.io/m1une_library/graph/implicit_shortest_path.hpp) | Generated directed edges | Distance-only BFS, 0-1 BFS and Dijkstra for integer IDs or sparse states, with early exit for target queries. |
| [`graph/bfs.hpp`](https://m1une.github.io/m1une_library/graph/bfs.hpp) | Direction-respecting | Unweighted shortest paths. |
| [`graph/dfs.hpp`](https://m1une.github.io/m1une_library/graph/dfs.hpp) | Direction-respecting | Iterative DFS forests with parent paths, timestamps, and traversal orders. |
| [`graph/colored_dijkstra.hpp`](https://m1une.github.io/m1une_library/graph/colored_dijkstra.hpp) | Direction-respecting | Nearest source with one forbidden source color. |
| [`graph/labeled_bfs.hpp`](https://m1une.github.io/m1une_library/graph/labeled_bfs.hpp) | Direction-respecting | Lexicographic minimum-hop paths and alternating edge colors. |
| [`graph/zero_one_bfs.hpp`](https://m1une.github.io/m1une_library/graph/zero_one_bfs.hpp) | Direction-respecting | Shortest paths with edge costs `0` or `1`. |
| [`graph/dag_shortest_path.hpp`](https://m1une.github.io/m1une_library/graph/dag_shortest_path.hpp) | Directed DAG only | Shortest paths in a DAG, including negative edge costs. |
| [`graph/dijkstra.hpp`](https://m1une.github.io/m1une_library/graph/dijkstra.hpp) | Direction-respecting | Nonnegative edge weights and optional per-source starting costs. |
| [`graph/k_shortest_walk.hpp`](https://m1une.github.io/m1une_library/graph/k_shortest_walk.hpp) | Direction-respecting | The first `k` walk lengths with non-negative edge costs. |
| [`graph/bellman_ford.hpp`](https://m1une.github.io/m1une_library/graph/bellman_ford.hpp) | Direction-respecting | Shortest paths with negative edges and negative-cycle marking. |
| [`graph/cow_game.hpp`](https://m1une.github.io/m1une_library/graph/cow_game.hpp) | Difference constraints | Feasibility, assignments, and tight bounds for systems of difference inequalities. |
| [`graph/warshall_floyd.hpp`](https://m1une.github.io/m1une_library/graph/warshall_floyd.hpp) | Direction-respecting | All-pairs shortest paths. |
| [`graph/grid.hpp`](https://m1une.github.io/m1une_library/graph/grid.hpp) | Directed moves or undirected graph builder | Four- and eight-way BFS, 0-1 BFS, Dijkstra, path recovery and component labels without storing edges. |
| [`graph/topological_sort.hpp`](https://m1une.github.io/m1une_library/graph/topological_sort.hpp) | Directed only | DAG ordering and cycle check. |
| [`graph/dag_longest_path.hpp`](https://m1une.github.io/m1une_library/graph/dag_longest_path.hpp) | Directed DAG only | Maximum-cost paths from one or more sources with reconstruction. |
| [`graph/dag_path_count.hpp`](https://m1une.github.io/m1une_library/graph/dag_path_count.hpp) | Directed DAG only | Path counts from one or more sources. |
| [`graph/dag_reachability.hpp`](https://m1une.github.io/m1une_library/graph/dag_reachability.hpp) | Directed DAG only | Linear-space offline reachability, full reachability tables and transitive reduction. |
| [`graph/dag_path_cover.hpp`](https://m1une.github.io/m1une_library/graph/dag_path_cover.hpp) | Directed DAG only | Minimum vertex-disjoint path cover. |
| [`graph/dominator_tree.hpp`](https://m1une.github.io/m1une_library/graph/dominator_tree.hpp) | Directed rooted graph | Lengauer-Tarjan immediate dominators and dominator tree. |
| [`graph/directed_mst.hpp`](https://m1une.github.io/m1une_library/graph/directed_mst.hpp) | Directed rooted graph | Minimum-cost spanning arborescence with edge reconstruction. |
| [`graph/scc.hpp`](https://m1une.github.io/m1une_library/graph/scc.hpp) | Directed only | Strongly connected components and condensation DAG. |
| [`graph/incremental_scc.hpp`](https://m1une.github.io/m1une_library/graph/incremental_scc.hpp) | Directed only | Offline SCC merge times under edge insertions. |
| [`graph/functional_graph.hpp`](https://m1une.github.io/m1une_library/graph/functional_graph.hpp) | One successor per vertex | Linear-time cycles and meeting classes, optional binary lifting for jumps and exact meeting times. |
| [`graph/doubling.hpp`](https://m1une.github.io/m1une_library/graph/doubling.hpp) | Fixed successor transitions | Binary lifting with ordered monoid aggregates, optional stop state, and 64-bit step counts. |
| [`graph/two_sat.hpp`](https://m1une.github.io/m1une_library/graph/two_sat.hpp) | Implication graph | 2-SAT clauses, satisfiability, and one assignment. |
| [`graph/lowlink.hpp`](https://m1une.github.io/m1une_library/graph/lowlink.hpp) | Undirected only | Articulation points and bridges. |
| [`graph/biconnected_components.hpp`](https://m1une.github.io/m1une_library/graph/biconnected_components.hpp) | Undirected only | Vertex-biconnected blocks, articulation points, and block incidence. |
| [`graph/block_cut_tree.hpp`](https://m1une.github.io/m1une_library/graph/block_cut_tree.hpp) | Undirected only | Block-cut forest and original-vertex-to-node mappings. |
| [`graph/removal_connectivity.hpp`](https://m1une.github.io/m1une_library/graph/removal_connectivity.hpp) | Undirected only | Connectivity after one vertex or edge deletion. |
| [`graph/two_edge_connected_components.hpp`](https://m1une.github.io/m1une_library/graph/two_edge_connected_components.hpp) | Undirected only | Two-edge-connected components, bridges, and the contracted bridge forest. |
| [`graph/three_edge_connected_components.hpp`](https://m1une.github.io/m1une_library/graph/three_edge_connected_components.hpp) | Undirected only | Linear-time three-edge-connected vertex decomposition. |
| [`graph/st_numbering.hpp`](https://m1une.github.io/m1une_library/graph/st_numbering.hpp) | Undirected only | Bipolar numbering between specified source and sink vertices. |
| [`graph/tree_decomposition_width_2.hpp`](https://m1une.github.io/m1une_library/graph/tree_decomposition_width_2.hpp) | Undirected only | Treewidth at most two, with optimal bags, a decomposition tree and an elimination order. |
| [`graph/chordal_graph_recognition.hpp`](https://m1une.github.io/m1une_library/graph/chordal_graph_recognition.hpp) | Direction ignored | Linear-time recognition with a perfect elimination ordering or induced-cycle certificate. |
| [`graph/complement_connected_components.hpp`](https://m1une.github.io/m1une_library/graph/complement_connected_components.hpp) | Direction ignored | Linear-time connected components of the complement graph without constructing it. |
| [`graph/bipartite.hpp`](https://m1une.github.io/m1une_library/graph/bipartite.hpp) | Direction ignored / explicit bipartite sides | Two-colorability, matching, vertex/edge covers, independent sets, and optimal bipartite edge coloring. |
| [`graph/general_matching.hpp`](https://m1une.github.io/m1une_library/graph/general_matching.hpp) | Undirected only | Maximum-cardinality matching and minimum edge cover in general undirected graphs. |
| [`graph/general_weighted_matching.hpp`](https://m1une.github.io/m1une_library/graph/general_weighted_matching.hpp) | Undirected only | Maximum-total-weight matching in general undirected graphs. |
| [`graph/maximum_clique.hpp`](https://m1une.github.io/m1une_library/graph/maximum_clique.hpp) | Direction ignored | Exact maximum clique, maximum independent set, and minimum vertex cover with bitset branch-and-bound. |
| [`graph/chromatic_number.hpp`](https://m1une.github.io/m1une_library/graph/chromatic_number.hpp) | Direction ignored | Exact chromatic number for graphs with at most 20 vertices. |
| [`graph/minimum_steiner_tree.hpp`](https://m1une.github.io/m1une_library/graph/minimum_steiner_tree.hpp) | Undirected only | Exact edge- and vertex-weighted minimum Steiner-tree costs and reconstruction for a small terminal set. |
| [`graph/replacement_paths.hpp`](https://m1une.github.io/m1une_library/graph/replacement_paths.hpp) | Undirected positive-weight graphs | Edge- and vertex-failure replacement distances along one fixed shortest path. |
| [`graph/namori.hpp`](https://m1une.github.io/m1une_library/graph/namori.hpp) | Undirected Namori graph | Decomposes each unicyclic component into its cycle and attached rooted trees. |
| [`graph/connected_components.hpp`](https://m1une.github.io/m1une_library/graph/connected_components.hpp) | Direction ignored | Weak/ordinary connected components. |
| [`graph/count_four_cycles.hpp`](https://m1une.github.io/m1une_library/graph/count_four_cycles.hpp) | Direction ignored | Counts four-cycles globally and for every edge, including parallel-edge choices. |
| [`graph/cycle_detection.hpp`](https://m1une.github.io/m1une_library/graph/cycle_detection.hpp) | Directed and undirected variants | Finds one cycle with the matching function. |
| [`graph/enumerate_cliques.hpp`](https://m1une.github.io/m1une_library/graph/enumerate_cliques.hpp) | Direction ignored | Enumerates every nonempty clique through a callback. |
| [`graph/enumerate_triangles.hpp`](https://m1une.github.io/m1une_library/graph/enumerate_triangles.hpp) | Direction ignored | Enumerates every triangle through a callback. |
| [`graph/counting_eulerian_circuits.hpp`](https://m1une.github.io/m1une_library/graph/counting_eulerian_circuits.hpp) | Directed only | Counts directed Eulerian circuits up to rotation using the BEST theorem. |
| [`graph/eulerian_trail.hpp`](https://m1une.github.io/m1une_library/graph/eulerian_trail.hpp) | Directed and undirected variants | Hierholzer Eulerian trails with original edge IDs. |
| [`graph/incremental_minimum_spanning_forest.hpp`](https://m1une.github.io/m1une_library/graph/incremental_minimum_spanning_forest.hpp) | Undirected only | Maintains a minimum spanning forest under edge insertions. |
| [`graph/kruskal.hpp`](https://m1une.github.io/m1une_library/graph/kruskal.hpp) | Undirected only | Minimum spanning forest. |
| [`graph/kruskal_reconstruction_tree.hpp`](https://m1une.github.io/m1une_library/graph/kruskal_reconstruction_tree.hpp) | Undirected only | First connection weights and component intervals at a threshold. |

## Example

```cpp
#include "graph/all.hpp"
#include <iostream>

int main() {
    m1une::graph::Graph<long long> g(3);
    g.add_directed_edge(0, 1, 10);
    auto dist = m1une::graph::dijkstra(g, 0).dist;
    std::cout << dist[1] << "\n";
}
```
