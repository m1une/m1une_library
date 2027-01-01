---
title: DAG Reachability and Transitive Reduction
documentation_of: ../../graph/dag_reachability.hpp
---

## Overview

All functions respect edge direction, ignore inactive edges and return
`std::nullopt` on a cyclic graph. Each vertex is reachable from itself.

Use `offline_dag_reachability(g, queries)` when the pairs are known in advance.
Each pair is `(from, to)`. The returned vector contains one `0` or `1` per
query in input order, including repeated pairs. Both endpoints must be valid
zero-based vertex indices. The query count must fit in `int`. An empty query
list still checks for cycles in $O(N+M)$ time.

The algorithm groups queries by distinct source or distinct target, whichever
has fewer groups. Each pass handles up to $w$ endpoints using one word of
$w=64$ bits per vertex. Bits propagate forward in topological order for
sources or backward for targets.

`dag_reachability` includes every zero-edge path, so `reachable(v, v)` is true.
The table is most appropriate when many reachability queries justify quadratic
memory.

`dag_transitive_reduction` removes every edge whose endpoints remain connected
by another directed path. It also reduces parallel edges to one representative.
The returned graph has the same reachability relation as the active input graph;
inactive edges are omitted. Costs do not affect reduction.

## Types

| Type | Member / method | Meaning | Complexity |
| --- | --- | --- | --- |
| `DagReachability` | `reachable_vertices` | Bitset of vertices reachable from each vertex. | Access to a bitset: $O(1)$ |
| `DagReachability` | `topological_order` | Topological order used to build the table. | Access: $O(1)$ |
| `DagReachability` | `int size() const` | Number of vertices. | $O(1)$ |
| `DagReachability` | `bool reachable(int from, int to) const` | Tests directed reachability, including `from == to`. | $O(1)$ |
| `DagTransitiveReductionResult<T>` | `graph` | Reduced graph. Its edge ids are newly assigned. | Access: $O(1)$ |
| `DagTransitiveReductionResult<T>` | `original_edge_ids` | Maps each new edge id to the retained input edge id. | Access: $O(1)$ |

## Functions

Let $N$ be the vertex count, $M$ the number of stored adjacency entries,
$Q$ the query count and $D$ the smaller of the distinct source and target counts.
Count at least one pass for $D/w$, including the initial cycle check.

| Function | Signature | Complexity |
| --- | --- | --- |
| `offline_dag_reachability` | `template<class T> std::optional<std::vector<char>> offline_dag_reachability(const Graph<T>& g, const std::vector<std::pair<int, int>>& queries)` | $O((N+M)D/w+Q)$ time and $O(N+Q)$ auxiliary memory |
| `dag_reachability` | `template <class T> std::optional<DagReachability> dag_reachability(const Graph<T>& g)` | $O((N+M)N/w)$ time and $O(N^2/w)$ memory |
| `dag_transitive_reduction` | `template <class T> std::optional<DagTransitiveReductionResult<T>> dag_transitive_reduction(const Graph<T>& g)` | $O((N+M)N/w + M\log M)$ time and $O(N^2/w + M)$ memory |

The sorting term is the sum of sorting outgoing edges at each vertex and is at
most $O(M\log M)$.

**Choosing between the two query methods.** At $N=32768$, the full
reachability bitsets alone take 128 MiB. The offline method reuses a
256 KiB array of vertex masks across batches, in addition to its graph
and query bookkeeping. Even a million queries need only one propagation
pass after topological sorting if they share at most 64 sources or at most
64 targets.

## Example

<!-- verify-run -->
```cpp
#include <cassert>
#include <utility>
#include <vector>
#include "graph/dag_reachability.hpp"
#include "graph/graph.hpp"
#include <iostream>

int main() {
    m1une::graph::Graph<> g(3);
    g.add_directed_edge(0, 1);
    g.add_directed_edge(1, 2);
    g.add_directed_edge(0, 2);  // Redundant.

    std::vector<std::pair<int, int>> queries;
    queries.emplace_back(0, 2);
    queries.emplace_back(2, 0);
    queries.emplace_back(1, 1);
    auto answers = m1une::graph::offline_dag_reachability(g, queries);
    assert(answers && *answers == std::vector<char>({1, 0, 1}));

    auto reach = m1une::graph::dag_reachability(g);
    if (reach) std::cout << reach->reachable(0, 2) << '\n';

    auto reduction = m1une::graph::dag_transitive_reduction(g);
    if (reduction) std::cout << reduction->graph.edge_count() << '\n';  // 2
}
```
