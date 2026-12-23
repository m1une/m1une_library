---
title: Minimum Weighted Inversions on a Rooted Tree
documentation_of: ../../../graph/tree/minimum_inversion_order.hpp
---

## Overview

`m1une::tree::minimum_inversion_order` finds a vertex permutation $p$
in which each parent precedes its children and minimizes

$$
\sum_{0\le i<j<N} d_{p_i}\,c_{p_j}.
$$

Each earlier vertex contributes its `d` weight and each later vertex
contributes its `c` weight. For binary labels, set `c[v] = 1 - label[v]`
and `d[v] = label[v]`. Use [`zero_one_on_tree`](https://m1une.github.io/m1une_library/graph/tree/zero_one_on_tree.hpp)
if you only need the binary inversion count.

## Requirements and result

`Weight` is an integer type defaulting to `long long`. Both arrays have
length $N$ and contain nonnegative weights. Each array sum must fit in
signed 64 bits. The result type is `MinimumInversionOrder`.

| Member | Meaning |
| --- | --- |
| `__int128_t cost` | Exact minimum, using 128-bit products. |
| `std::vector<int> order` | One minimizing permutation of the zero-based vertex ids. |

For a nonempty parent array, exactly one vertex has parent `-1` and all
others must reach it. In the graph overload, the active edges must form
an undirected tree. Edge costs are ignored. Empty inputs give zero cost
and an empty order. Neither overload modifies the input.

## Functions

| Function | Description | Time |
| --- | --- | --- |
| `MinimumInversionOrder minimum_inversion_order(const std::vector<int>& parent, const std::vector<Weight>& c, const std::vector<Weight>& d)` | Uses the given parent relation. | $O(N\log N)$ |
| `MinimumInversionOrder minimum_inversion_order(const m1une::graph::Graph<T>& graph, const std::vector<Weight>& c, const std::vector<Weight>& d, int root = 0)` | Roots the tree at `root`. | $O(N\log N)$ |

Space is $O(N)$. Add the time to scan inactive edges if present.
Placing group $A$ before group $B$ incurs the cross cost $d_A c_B$.
A group with largest $c/d$ among the non-root groups can move left to
immediately follow its parent without increasing the objective. The
algorithm contracts this pair and maintains the vertex order by linking
the two lists. Groups with $d=0$, including $(0,0)$, take priority.

## Example

<!-- verify-run -->
```cpp
#include "graph/tree/minimum_inversion_order.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<int> parent = {-1, 0, 0};
    std::vector<int> c = {0, 1, 3}, d = {1, 2, 1};
    auto [cost, order] = m1une::tree::minimum_inversion_order(parent, c, d);
    assert(cost == 5);
    assert(order == std::vector<int>({0, 2, 1}));
}
```
