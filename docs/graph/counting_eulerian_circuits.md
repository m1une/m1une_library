---
title: Counting Eulerian Circuits
documentation_of: ../../graph/counting_eulerian_circuits.hpp
---

## Overview

`m1une::graph::count_eulerian_circuits<Field>(graph)` counts directed closed
walks that use every live edge exactly once. Rotating the sequence of edges
gives the same circuit. Parallel edges and loops have distinct edge IDs.

Build the graph with `add_directed_edge`. Costs, erased edges and isolated
vertices are ignored. The empty edge sequence counts once. A vertex with
unequal in-degree and out-degree gives zero, as do disconnected sets of edges.

## Interface

| Function | Description | Complexity |
| --- | --- | --- |
| `template <class Field, class Weight> Field count_eulerian_circuits(const Graph<Weight>& graph)` | Returns the count in `Field` and leaves the graph unchanged. | $O(N + M + V^3)$ |

Here $N$ counts all vertices, $M$ counts all inserted edges, and $V$ counts
vertices incident to live edges. Auxiliary space is $O(N + V^2)$ plus $O(M)$
for debug assertions. Field operations are assumed to take constant time.
Use a field with exact arithmetic such as `modint998244353`. Gaussian
elimination requires division by a nonzero pivot.

By the BEST theorem, a balanced graph with at least one edge contributes
the number of spanning arborescences directed toward any active root times
$\prod_{v:\,d_v>0}(d_v-1)!$, where $d_v$ is the out-degree. The
[directed matrix-tree theorem](https://m1une.github.io/m1une_library/graph/matrix_tree_theorem.hpp)
gives the first factor using unit weights. Loops contribute only to degrees.

## Example

<!-- verify-run -->
```cpp
#include "graph/counting_eulerian_circuits.hpp"
#include "math/modint.hpp"
#include <cassert>

int main() {
    using Mint = m1une::math::modint998244353;
    m1une::graph::Graph<> g(3);
    for (int i = 0; i < 2; i++) {
        g.add_directed_edge(0, 1);
        g.add_directed_edge(1, 0);
    }
    assert(m1une::graph::count_eulerian_circuits<Mint>(g) == 2);
}
```
