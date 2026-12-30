---
title: Tree Distance Frequency
documentation_of: ../../../graph/tree/distance_frequency.hpp
---

## Overview

`tree_distance_frequency` counts unordered pairs of vertices at every distance
in an unweighted tree. It is useful when a problem asks for the complete
distribution of path lengths.

```cpp
#include "graph/tree/distance_frequency.hpp"
```

The function is in `m1une::tree` and accepts `m1une::graph::Graph<T>`.

## Interface

```cpp
template <class T>
std::vector<long long> tree_distance_frequency(
    const m1une::graph::Graph<T>& tree
);
```

| Function | Description | Complexity |
| --- | --- | --- |
| `template <class T> std::vector<long long> tree_distance_frequency(const m1une::graph::Graph<T>& tree)` | Returns the number of unordered vertex pairs at each edge distance. | $O(N \log^2 N)$ time and $O(N)$ additional memory |

The result has one entry per possible distance from zero to $N-1$.

* `result[0]` is $N$, counting each vertex paired with itself.
* For `distance > 0`, `result[distance]` is the number of pairs `(u, v)` with
  `u < v` whose path contains exactly `distance` edges.

The empty tree produces an empty vector. Otherwise, the graph must be a
connected undirected tree with $N - 1$ active edges. Edge costs are ignored.
The time bound assumes $O(N)$ stored edges. Scanning disabled edges adds
$O(\log(N+1))$ time per such edge.
The result contains exact counts.

## Algorithm

The [subtree XOR labels](https://m1une.github.io/m1une_library/graph/tree/vertex_ranking.hpp)
assign each path to its unique highest-labeled vertex. From a center `c`,
collect distance histograms in branches reachable through smaller labels.
The square of the total histogram minus the sum of the branch squares counts
ordered pairs whose path goes through `c`.

Keep a deepest branch $B$ separate and let $T$ include the center and all
other branches. Computing $(T+B)^2-B^2=T(T+2B)$ avoids squaring the longest
histogram. Subtract the squares of the other branches as usual.

The polynomial products use NTT convolution under two prime moduli. Chinese
remaindering reconstructs the exact ordered-pair counts, which are then divided
by two for positive distances.

## Example

```cpp
#include "graph/graph.hpp"
#include "graph/tree/distance_frequency.hpp"

#include <iostream>
#include <vector>

int main() {
    m1une::graph::Graph<int> tree(4);
    tree.add_edge(0, 1);
    tree.add_edge(1, 2);
    tree.add_edge(2, 3);

    std::vector<long long> frequency =
        m1une::tree::tree_distance_frequency(tree);
    // frequency is {4, 3, 2, 1}.
    std::cout << frequency[2] << '\n';
}
```
