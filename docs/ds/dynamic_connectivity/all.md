---
title: Dynamic Connectivity
documentation_of: ../../../ds/dynamic_connectivity/all.hpp
---

## Choosing a Connectivity Algorithm

For undirected graphs, choose by the updates you must support and when you
need each answer. Let $N$ be the vertex count and $M$ the stored edge count.
Include the linked header separately for static graphs and DSU variants.

| Workload | Use | Cost |
| --- | --- | --- |
| List the components of a fixed graph | [`connected_components`](https://m1une.github.io/m1une_library/graph/connected_components.hpp) | $O(N+M)$ total |
| Insert edges and ask whether two vertices are connected | [`Dsu`](https://m1une.github.io/m1une_library/ds/dsu/dsu.hpp) | Amortized $O(\alpha(N))$ per operation |
| Undo recent merges or return to a snapshot | [`RollbackDsu`](https://m1une.github.io/m1une_library/ds/dsu/rollback_dsu.hpp) | $O(\log N)$ queries and amortized merges, $O(1)$ per merge undone |
| Check for odd cycles after insertions or deletions | [`OfflineDynamicBipartiteness`](https://m1une.github.io/m1une_library/ds/dynamic_connectivity/offline_dynamic_bipartiteness.hpp) | Record whole-graph queries and call `solve()`. |
| Arbitrary deletions, all operations known | [`OfflineDynamicConnectivity`](https://m1une.github.io/m1une_library/ds/dynamic_connectivity/offline_dynamic_connectivity.hpp) | Record queries with `add_query` and call `solve()` once. |
| Edge updates, vertex additions and component sums, all operations known | [`OfflineDynamicComponentSum<T>`](https://m1une.github.io/m1une_library/ds/dynamic_connectivity/offline_dynamic_component_sum.hpp) | Record additions with `add_value` and queries with `add_query`. Call `solve()` once. |
| Arbitrary deletions, the next operation depends on an answer | [`OnlineDynamicConnectivity`](https://m1une.github.io/m1une_library/ds/dynamic_connectivity/online_dynamic_connectivity.hpp) | Amortized $O(\log N)$ insertions and queries. Tree-edge deletions may scan a component. |

For $Q$ recorded operations including $L$ insertions, all three offline solvers
use $O(N+(Q+L\log Q)\log N)$ time. All four dynamic solvers return a
distinct ID for each insertion. Pass that ID to `erase_edge` to delete
one copy of a parallel edge.

For **directed** graphs, `connected_components` ignores orientation.
Use [`strongly_connected_components`](https://m1une.github.io/m1une_library/graph/scc.hpp) for mutual
reachability. For a known insertion order, [`incremental_scc`](https://m1une.github.io/m1une_library/graph/incremental_scc.hpp)
computes when each inserted edge's endpoints first belong to the same SCC
at or after its insertion.

## Included Headers

| Header | Use case |
| --- | --- |
| [`ds/dynamic_connectivity/online_dynamic_connectivity.hpp`](https://m1une.github.io/m1une_library/ds/dynamic_connectivity/online_dynamic_connectivity.hpp) | Operations must be answered immediately. |
| [`ds/dynamic_connectivity/offline_dynamic_bipartiteness.hpp`](https://m1une.github.io/m1une_library/ds/dynamic_connectivity/offline_dynamic_bipartiteness.hpp) | Test whether all active edges admit a two-coloring. |
| [`ds/dynamic_connectivity/offline_dynamic_component_sum.hpp`](https://m1une.github.io/m1une_library/ds/dynamic_connectivity/offline_dynamic_component_sum.hpp) | Add to individual vertices and query component sums offline. |
| [`ds/dynamic_connectivity/offline_dynamic_connectivity.hpp`](https://m1une.github.io/m1une_library/ds/dynamic_connectivity/offline_dynamic_connectivity.hpp) | The operation log may be processed together for faster deletion handling. |

All four structures maintain an undirected multigraph and erase edges by id.
