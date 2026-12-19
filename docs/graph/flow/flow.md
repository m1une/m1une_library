---
title: Flow
documentation_of: ../../../graph/flow/flow.hpp
---

## Overview

`graph/flow/flow.hpp` includes flow-network algorithms. Flow networks are
directed: an edge `u -> v` only sends flow from `u` to `v`.

For an undirected capacity between `u` and `v`, `MaxFlow` provides
`add_undirected_edge(u, v, cap)`, which stores one shared-capacity residual
pair. Other directed-flow classes represent it with two directed edges.

## Choosing a Flow Algorithm

Let $N$ be the vertex count and $M$ the edge count. First decide whether
you want to maximize the amount sent or require an exact amount $F$.

| Goal | Use | Cost or behavior |
| --- | --- | --- |
| Maximum flow or one minimum cut | [`MaxFlow`](https://m1une.github.io/m1une_library/graph/flow/max_flow.hpp) | Unrestricted `max_flow(s, t)` takes $O(N^2\sqrt M)$ on a nonempty network. Then `min_cut(s)` takes $O(N+M)$. |
| Minimum cost for as much flow as possible, up to $F$ | [`MinCostFlow`](https://m1une.github.io/m1une_library/graph/flow/min_cost_flow.hpp) | `flow(s, t, F)` returns the amount actually sent and its cost. Use `slope` for cost breakpoints. |
| Feasibility with edge lower bounds or vertex balances | [`BoundedFlow`](https://m1une.github.io/m1une_library/graph/flow/bounded_flow.hpp) | `feasible_flow()` reduces the problem to one max-flow instance with two extra vertices. |
| Minimum cost with lower bounds, balances or an exact amount | [`BoundedMinCostFlow`](https://m1une.github.io/m1une_library/graph/flow/bounded_min_cost_flow.hpp) | `min_cost_flow()` minimizes cost at the given balances. An infeasible instance returns `std::nullopt`. |
| Many pairwise minimum-cut values on one undirected graph | [`GomoryHu`](https://m1une.github.io/m1une_library/graph/flow/gomory_hu.hpp) | Build with $N-1$ max-flow runs and $O(N\log N)$ extra preprocessing, then $O(\log N)$ per pair. |

* **Exact amount.** Use `feasible_st_flow(s, t, F)` or
  `min_cost_st_flow(s, t, F)` on the bounded solvers. With ordinary
  `MinCostFlow`, check that the returned amount equals $F$.
* **Balances.** Both bounded solvers use outflow minus inflow. Supply is
  positive and demand is negative.
* **Residual state.** Repeated calls to `MaxFlow::max_flow` or
  `MinCostFlow::flow` send additional flow. A flow limit can stop the search
  before a minimum cut is available.
* **Negative costs.** `MinCostFlow` requires no reachable negative-cost
  residual cycle. For bounded circulations that may profit from cycles,
  use `BoundedMinCostFlow`.

## Included Headers

| Header | Graph orientation | Contents |
| --- | --- | --- |
| [`graph/flow/bounded_flow.hpp`](https://m1une.github.io/m1une_library/graph/flow/bounded_flow.hpp) | Directed flow network | Feasible flow with lower/upper bounds, balances, and negative flow intervals. |
| [`graph/flow/bounded_min_cost_flow.hpp`](https://m1une.github.io/m1une_library/graph/flow/bounded_min_cost_flow.hpp) | Directed flow network | Minimum-cost feasible flow with lower/upper bounds, balances, and negative flow intervals. |
| [`graph/flow/gomory_hu.hpp`](https://m1une.github.io/m1une_library/graph/flow/gomory_hu.hpp) | Undirected capacitated graph | Gomory-Hu cut tree and pairwise minimum-cut queries. |
| [`graph/flow/max_flow.hpp`](https://m1une.github.io/m1une_library/graph/flow/max_flow.hpp) | Directed or shared-capacity undirected network | $O(N^2 \sqrt M)$ highest-label preflow-push, flow-limited Dinic, and minimum cut. |
| [`graph/flow/min_cost_flow.hpp`](https://m1une.github.io/m1une_library/graph/flow/min_cost_flow.hpp) | Directed flow network | Minimum-cost flow with potentials. |

## Complexity

This header is an include bundle and provides no runtime operation by itself.
See the included algorithm pages for public interfaces and complexities.
