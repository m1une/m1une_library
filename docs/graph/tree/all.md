---
title: Tree All
documentation_of: ../../../graph/tree/all.hpp
---

## Overview

`graph/tree/all.hpp` includes every tree header in this directory. Most
algorithms use `m1une::graph::Graph<T>` as their input container, and
sequence-derived helpers such as Cartesian tree can convert their result to the
same graph container.

## Choosing a Tree Algorithm

Assume a fixed undirected tree with $N$ vertices and $N-1$ stored edges.
The bounds assume constant-time operations on values and updates.

### Counting paths through a separator

Use [`VertexRanking`](https://m1une.github.io/m1une_library/graph/tree/vertex_ranking.hpp) for a logarithmic-height decomposition in
$O(N)$ time. `subtree_xor_labels` alone suffices to count paths at each center
independently. Use [`CentroidDecomposition`](https://m1une.github.io/m1une_library/graph/tree/centroid_decomposition.hpp)
when the proof requires each child component to have at most half the size.

### Marked vertices

For a changing subset of vertices on a fixed nonnegative tree, use
[`ActiveTreeDiameter`, `NearestActiveVertex`, `ActiveTreeDistanceSum` or `ActiveSteinerTree`](https://m1une.github.io/m1une_library/graph/tree/active_vertices.hpp).
They maintain the farthest pair, closest active vertex, distance sums, or total weight
of the minimal subtree connecting the marked vertices.

### Navigation and subtree ranges

| What do you need? | Structure | Build and space | Query |
| --- | --- | --- | --- |
| Parent, depth, ancestor tests or a subtree as one interval | [`EulerTour`](https://m1une.github.io/m1une_library/graph/tree/euler_tour.hpp) | $O(N)$ | $O(1)$ |
| Path intersection, projection, LCA and subtree ranges with a per-query root | [`Lca`](https://m1une.github.io/m1une_library/graph/tree/lca.hpp) | $O(N)$ | $O(1)$ |
| Rerooted subtree ranges in HLD order, `kth_ancestor` or `jump` | [`HeavyLightDecomposition`](https://m1une.github.io/m1une_library/graph/tree/heavy_light_decomposition.hpp) | $O(N)$ | $O(\log N)$ |
| Direct access to the binary lifting table `up` | [`RootedTree`](https://m1une.github.io/m1une_library/graph/tree/rooted_tree.hpp) | $O(N\log N)$ | $O(1)$ for ancestors, $O(\log N)$ for LCA and path jumps |

For subtree queries alone, place each vertex value at `tin[v]` and query
`subtree_range(v)` with a range data structure. When the root changes to `r`,
`Lca::subtree_ranges(v, r)` covers the subtree in at most two intervals of
the same array. Heavy-light decomposition (HLD) supports both subtree and
path queries. For edge insertions and deletions, see the
[dynamic forest options](https://m1une.github.io/m1une_library/data-structures.html#tree-queries).

For **values** on a fixed path, [`TreePathOrderStatistics`](https://m1une.github.io/m1une_library/graph/tree/path_order_statistics.hpp)
selects by rank or counts values in a range. For a **vertex** a fixed number
of steps along a path, use `jump` instead.

### Path aggregates

If you need the final value at every vertex or edge after many path additions,
use [`TreePathAdd` or `TreeEdgePathAdd`](https://m1une.github.io/m1une_library/graph/tree/path_add.hpp).
The entire batch costs $O(N+Q)$.


All rows below take $O(N)$ time and space to build. The update costs refer
to changes in values on a fixed tree.

| Workload | Structure | Update | Path query |
| --- | --- | --- | --- |
| Static vertex or edge sums | [`TreeCumulativeSum` or `TreeEdgeCumulativeSum`](https://m1une.github.io/m1une_library/graph/tree/cumulative_sum.hpp) | Static | $O(\log N)$ |
| Static product in a commutative group, such as XOR | [`TreeCumulativeProduct` or `TreeEdgeCumulativeProduct`](https://m1une.github.io/m1une_library/graph/tree/cumulative_sum.hpp) | Static | $O(\log N)$ |
| Point addition or assignment and vertex or edge path sum | [`TreePathSum` or `TreeEdgePathSum`](https://m1une.github.io/m1une_library/graph/tree/path_sum.hpp) | $O(\log N)$ | $O(\log N)$ |
| Point assignment and an ordered vertex or edge product | [`TreePathProduct` or `TreeEdgePathProduct`](https://m1une.github.io/m1une_library/graph/tree/path_product.hpp) | $O(\log N)$ | $O(\log^2 N)$ |
| Path updates compatible with the aggregate | [`LazyTreePathProduct` or `LazyTreeEdgePathProduct`](https://m1une.github.io/m1une_library/graph/tree/lazy_path_product.hpp) | $O(\log^2 N)$ | $O(\log^2 N)$ |

The cumulative structures answer root-to-vertex queries in $O(1)$.
`TreePathSum` maintains root paths using a Fenwick tree and LCA.
`TreePathProduct` splits a path into HLD intervals and keeps both directions
when order matters. Its lazy variant handles subtree updates and products
in $O(\log N)$ even with a per-query root. Both edge variants accept values
in the original edge ID order.

## Included Headers

| Header | Contents |
| --- | --- |
| [`graph/tree/common_interval_decomposition_tree.hpp`](https://m1une.github.io/m1une_library/graph/tree/common_interval_decomposition_tree.hpp) | Common intervals of a permutation, enumeration and constant-time containment queries. |
| [`graph/tree/active_vertices.hpp`](https://m1une.github.io/m1une_library/graph/tree/active_vertices.hpp) | Diameter, nearest and farthest vertices, distance sums and Steiner weight of a changing subset. |
| [`graph/tree/cartesian_tree.hpp`](https://m1une.github.io/m1une_library/graph/tree/cartesian_tree.hpp) | Cartesian tree construction from an array. |
| [`graph/tree/tree.hpp`](https://m1une.github.io/m1une_library/graph/tree/tree.hpp) | Core rooted tree and diameter bundle. |
| [`graph/tree/cumulative_sum.hpp`](https://m1une.github.io/m1une_library/graph/tree/cumulative_sum.hpp) | Static commutative-group products and additive sums on vertex- or edge-weighted tree paths. |
| [`graph/tree/euler_tour.hpp`](https://m1une.github.io/m1une_library/graph/tree/euler_tour.hpp) | Lightweight rooted-tree preorder, subtree ranges, and parent/depth metadata. |
| [`graph/tree/rooted_tree.hpp`](https://m1une.github.io/m1une_library/graph/tree/rooted_tree.hpp) | Rooted metadata, Euler intervals, LCA, jumps, paths, and distances. |
| [`graph/tree/lca.hpp`](https://m1une.github.io/m1une_library/graph/tree/lca.hpp) | Euler-tour LCA with linear construction and constant-time queries. |
| [`graph/tree/heavy_light_decomposition.hpp`](https://m1une.github.io/m1une_library/graph/tree/heavy_light_decomposition.hpp) | HLD order, path segments, subtree ranges, LCA, and jumps. |
| [`graph/tree/lazy_path_product.hpp`](https://m1une.github.io/m1une_library/graph/tree/lazy_path_product.hpp) | Lazy path updates, prefix searches and rerooted subtree queries on vertices or edges. |
| [`graph/tree/path_add.hpp`](https://m1une.github.io/m1une_library/graph/tree/path_add.hpp) | Constant-time vertex or edge path additions with a final linear pass. |
| [`graph/tree/path_order_statistics.hpp`](https://m1une.github.io/m1une_library/graph/tree/path_order_statistics.hpp) | Static vertex-path selection, frequency, predecessor and successor. |
| [`graph/tree/path_product.hpp`](https://m1une.github.io/m1une_library/graph/tree/path_product.hpp) | Ordered vertex or edge products, point assignments and prefix searches. |
| [`graph/tree/path_sum.hpp`](https://m1une.github.io/m1une_library/graph/tree/path_sum.hpp) | Vertex additions, assignments and path sums in logarithmic time. |
| [`graph/tree/mo_on_tree.hpp`](https://m1une.github.io/m1une_library/graph/tree/mo_on_tree.hpp) | Offline Mo ordering for static vertex-path or edge-path queries. |
| [`graph/tree/range_contour_query.hpp`](https://m1une.github.io/m1une_library/graph/tree/range_contour_query.hpp) | Commutative-group contour products and applications by unweighted tree distance, with additive wrappers. |
| [`graph/tree/diameter.hpp`](https://m1une.github.io/m1une_library/graph/tree/diameter.hpp) | Weighted diameter path and groups of possible endpoints on a tree. |
| [`graph/tree/distance_frequency.hpp`](https://m1une.github.io/m1une_library/graph/tree/distance_frequency.hpp) | Counts unordered vertex pairs at every unweighted tree distance. |
| [`graph/tree/tree_hash.hpp`](https://m1une.github.io/m1une_library/graph/tree/tree_hash.hpp) | Probabilistic rooted-subtree and unrooted-tree isomorphism hashes. |
| [`graph/tree/dsu_on_tree.hpp`](https://m1une.github.io/m1une_library/graph/tree/dsu_on_tree.hpp) | Iterative small-to-large subtree processing with user callbacks. |
| [`graph/tree/rerooting_dp.hpp`](https://m1une.github.io/m1une_library/graph/tree/rerooting_dp.hpp) | Generic rerooting DP helper. |
| [`graph/tree/static_top_tree.hpp`](https://m1une.github.io/m1une_library/graph/tree/static_top_tree.hpp) | Dynamic one-root tree DP on a fixed tree using static top-tree clusters. |
| [`graph/tree/rerooting_static_top_tree.hpp`](https://m1une.github.io/m1une_library/graph/tree/rerooting_static_top_tree.hpp) | Bidirectional static top-tree clusters for dynamic rerooting-DP solutions. |
| [`graph/tree/centroid_decomposition.hpp`](https://m1une.github.io/m1une_library/graph/tree/centroid_decomposition.hpp) | Centroid decomposition for trees and forests. |
| [`graph/tree/vertex_ranking.hpp`](https://m1une.github.io/m1une_library/graph/tree/vertex_ranking.hpp) | Linear-time XOR or minimum-height vertex ranking for forests. |
| [`graph/tree/virtual_tree.hpp`](https://m1une.github.io/m1une_library/graph/tree/virtual_tree.hpp) | Virtual-tree compression for a selected vertex set. |
| [`graph/tree/minimum_inversion_order.hpp`](https://m1une.github.io/m1une_library/graph/tree/minimum_inversion_order.hpp) | Minimum weighted inversion cost and a parent-before-child order. |
| [`graph/tree/zero_one_on_tree.hpp`](https://m1une.github.io/m1une_library/graph/tree/zero_one_on_tree.hpp) | Minimum inversions in an ancestor-respecting order of binary-labeled vertices. |

## Example

```cpp
#include "graph/graph.hpp"
#include "graph/tree/all.hpp"
#include <iostream>

int main() {
    m1une::graph::Graph<int> g(3);
    g.add_edge(0, 1);
    g.add_edge(1, 2);

    auto diameter = m1une::tree::tree_diameter(g);
    std::cout << diameter.edge_count << "\n";
}
```
