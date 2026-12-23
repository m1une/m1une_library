---
title: Tree Path Product
documentation_of: ../../../graph/tree/path_product.hpp
---

## Overview

`m1une::tree::TreePathProduct<Monoid, EdgeCost>` supports point assignments
and ordered products on paths of a fixed tree. Use
`TreeEdgePathProduct<Monoid, EdgeCost>` for values indexed by **edge id**.
Both variants also support subtree products in heavy-light order.

[Heavy-light decomposition](https://m1une.github.io/m1une_library/graph/tree/heavy_light_decomposition.hpp)
splits the path into ordered intervals. A segment tree stores
[bidirectional products](https://m1une.github.io/m1une_library/monoid/bidirectional.hpp)
for noncommutative operations. If `Monoid::commutative` is `true`, each
node stores just one product.

## Requirements

`Monoid` must satisfy [`IsMonoid`](https://m1une.github.io/m1une_library/monoid/concept.hpp).
`value_type` denotes `Monoid::value_type`. The bounds assume constant-time
monoid operations and copies. `EdgeCost` defaults to `int` and must hold
root distances. The graph must be a connected undirected tree built with
`add_edge`, with no deleted edges. An empty tree is also allowed.

In `TreePathProduct<Monoid, EdgeCost, EdgeValues>`, `EdgeValues` defaults
to `false`. With `true`, the edge alias stores each edge at the deeper
endpoint and uses the same value in either direction. Give one initial
value per vertex or per edge, in id order. The structure uses $O(N)$ space.

## Methods

| Method | Description | Time |
| --- | --- | --- |
| `explicit TreePathProduct(const m1une::graph::Graph<EdgeCost>& graph, const std::vector<value_type>& values, int root = 0)` | Builds the decomposition and segment tree. | $O(N)$ |
| `int size() const` | Number of stored values, counting edges in edge mode. | $O(1)$ |
| `const HeavyLightDecomposition<EdgeCost>& hld() const` | Returns the decomposition by reference. | $O(1)$ |
| `void set(int i, const value_type& value)` | Replaces the value of vertex or edge `i`. | $O(\log N)$ |
| `value_type get(int i) const` | Returns the value of vertex or edge `i`. | $O(1)$ |
| `value_type prod(int u, int v) const` | Folds in order from `u` to `v`. Vertex mode includes both endpoints. Edge mode returns the identity for `u == v`. | $O(\log^2 N)$ |
| `value_type subtree_prod(int v) const` | Folds in increasing HLD position. Edge mode includes only edges inside the subtree. | $O(\log N)$ |

## Example

[`Affine::op(f, g)`](https://m1une.github.io/m1une_library/monoid/affine.hpp)
means $f\circ g$. To **apply** maps while walking from `u` to `v`, request
`prod(v, u)`. For ordinary concatenation in walking order, use `prod(u, v)`.

<!-- verify-run -->
```cpp
#include "graph/tree/path_product.hpp"
#include "monoid/affine.hpp"
#include <cassert>
#include <vector>

int main() {
    using F = m1une::monoid::Affine<long long>;
    m1une::graph::Graph<> g(3);
    g.add_edge(0, 1);
    g.add_edge(0, 2);
    std::vector<F::value_type> f = {F::id(), F::make_add(1), F::make_mul(3)};
    m1une::tree::TreePathProduct<F> tree(g, f);
    auto [a, b] = tree.prod(2, 1);  // Apply 1 -> 0 -> 2.
    assert(a * 4 + b == 15);
    tree.set(0, F::make_add(2));
    assert(tree.prod(2, 1).second == 9);
}
```
