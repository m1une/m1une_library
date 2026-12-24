---
title: Strict and Non-strict Order Constraints
documentation_of: ../../graph/order_constraints.hpp
---

## Overview

Solve integer inequalities between pairs of variables. Use a directed
`m1une::graph::Graph<int>` on N variables. Each active edge from u to v
encodes one of two constraints.

| Edge cost | Constraint |
| --- | --- |
| 0 | `x[u] <= x[v]` |
| 1 (default) | `x[u] < x[v]` |

Other costs are invalid. A pair of cost-zero edges in opposite directions
enforces equality. Parallel edges and self-loops are supported. For general
difference bounds use [CowGame](https://m1une.github.io/m1une_library/graph/cow_game.hpp).

## Functions

In namespace `m1une::graph`, M counts all stored arcs including disabled arcs.

| Signature | Behavior | Time |
| --- | --- | --- |
| `std::optional<std::vector<int>> solve_order_constraints(const Graph<int>& g)` | Return the componentwise least nonnegative integer solution or `std::nullopt` if inconsistent. Ignore disabled edges and leave g unchanged. | $O(N+M)$ |

Every feasible value in the returned solution is at most N minus one. An
empty graph gives an engaged optional containing an empty vector. Adding
one to every coordinate gives the least positive solution.

Within a [strongly connected component](https://m1une.github.io/m1une_library/graph/scc.hpp)
all variables must be equal. An internal strict inequality is therefore a
contradiction. Otherwise process components in topological order, propagating
each lower bound plus its edge cost. The maximum incoming bound, or zero
when none exists, is both necessary and sufficient. The algorithm uses
$O(N+M)$ extra space.

## Example

<!-- verify-run -->
```cpp
#include "graph/order_constraints.hpp"
#include <cassert>
#include <vector>

int main() {
    using namespace m1une::graph;
    Graph<> g(3);
    g.add_directed_edge(0, 1, 1);
    g.add_directed_edge(1, 2, 0);
    g.add_directed_edge(2, 1, 0);
    auto x = solve_order_constraints(g);
    std::vector<int> expected{0, 1, 1};
    assert(x && *x == expected);
    g.add_directed_edge(2, 0, 0);
    assert(!solve_order_constraints(g));
}
```
