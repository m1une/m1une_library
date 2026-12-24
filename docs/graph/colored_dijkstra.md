---
title: Multi-source Dijkstra by source color
documentation_of: ../../graph/colored_dijkstra.hpp
---

## Overview

For each destination find the nearest source whose color is allowed. Forbid a different color at each destination, or make multiple queries after one run. Set `color[v] = v` to exclude a particular source. Only the color of the source matters. Edge costs must be nonnegative. Use directed or undirected edges. Disabled edges are ignored.

Give one integer color per vertex. The result at `v` is a [TwoBestByColor](https://m1une.github.io/m1une_library/algo/sequence/two_best_by_color.hpp) with `value` equal to `(distance, source vertex)`. Smaller source IDs win ties. `excluding(c)` takes $O(1)$ and returns `std::nullopt` if no eligible source can reach the destination.

`T` needs zero initialization, addition and ordering, and every evaluated sum must fit. Two indexed heap slots per vertex give $O(N)$ auxiliary space. $S$ counts source entries, including duplicates.

## Methods

| Signature | Behavior | Time |
| --- | --- | --- |
| `std::vector<algo::TwoBestByColor<std::pair<T, int>>> dijkstra_by_color(const Graph<T>& g, const std::vector<int>& sources, const std::vector<int>& color)` | Compute the best two distinct source colors at each vertex. | $O(S+(N+M)\log(N+1))$ |

## Example

<!-- verify-run -->
```cpp
#include "graph/colored_dijkstra.hpp"
#include <cassert>
int main() {
    m1une::graph::Graph<> g(4);
    g.add_edge(0, 1, 2);
    g.add_edge(1, 2, 3);
    std::vector<int> color = {8, 8, 4, 4};
    auto near = m1une::graph::dijkstra_by_color(g, {0, 2}, color);
    auto candidate = near[1].excluding(color[1]);
    assert(candidate && candidate->value == std::pair(3, 2));
    assert(!near[3].best());
}
```
