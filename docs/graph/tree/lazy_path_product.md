---
title: Lazy Tree Path Product
documentation_of: ../../../graph/tree/lazy_path_product.hpp
---

## Overview

`m1une::tree::LazyTreePathProduct<AM, EdgeCost>` applies updates to a path
or a subtree of a fixed tree and returns its ordered product. Use
`LazyTreeEdgePathProduct<AM, EdgeCost>` for edge values in edge ID order.
Both variants accept a different root for each subtree operation.

[Heavy-light decomposition](https://m1une.github.io/m1une_library/graph/tree/heavy_light_decomposition.hpp)
splits a path into directed intervals of a
[lazy segment tree](https://m1une.github.io/m1une_library/ds/segtree/lazy_segtree.hpp).
For point assignments alone see
[TreePathProduct](https://m1une.github.io/m1une_library/graph/tree/path_product.hpp).

## Requirements

- `AM` must satisfy [IsActedMonoid](https://m1une.github.io/m1une_library/acted_monoid/concept.hpp).
  Write `value_type` for `AM::value_type` and `F` for `AM::operator_type`.
  The action distributes over concatenation and `op_comp(f, g)` applies `g` first.
  When `AM::commutative` is true the tree stores one product per node.
  Otherwise it stores both directions.
- `EdgeCost` defaults to `int` and must hold all original root distances.
  Use a connected undirected tree built with `add_edge` and no deleted edges,
  or an empty tree. Set the third template argument `EdgeValues` to `true`
  via the edge alias. Give one value per vertex or edge in original ID order.
- Inputs of type `value_type` are stored directly. For other types the
  constructor and `set` try `AM::make(x)`, `AM::make(x, i)` with original
  ID `i`, then conversion to `value_type`.
- For position-dependent actions, provide `AM::op_shift(f, offset)` to
  start the action at the given offset and `AM::op_reverse(f, length)` to
  reverse a segment of the action. For bidirectional storage, the aggregate
  must also provide its length through `AM::size(x)` or `x.size`.
  [Arithmetic progression addition](https://m1une.github.io/m1une_library/acted_monoid/range_linear_add_range_sum.hpp)
  supports these operations.

## Order and roots

Paths run from `u` to `v`. A vertex path includes both endpoints.
An edge path uses the same value in either direction and is empty when
`u == v`. Products of empty paths return the identity.

Subtrees always use increasing positions in the **original** HLD order.
A different query root selects up to two intervals in this order. Edge
mode includes only edges with both endpoints inside the subtree. Action
offsets start at zero and continue across interval boundaries, including
when a path crosses several chains. Query roots leave the stored root unchanged.

## Methods

The structure uses $O(N)$ space assuming constant-size values and operators.
Times assume constant-time monoid operations. Updates mutate the object.
The non-`const` queries may push pending actions to child nodes.

| Method | Description | Time |
| --- | --- | --- |
| `template <class U = value_type> explicit LazyTreePathProduct(const m1une::graph::Graph<EdgeCost>& graph, const std::vector<U>& values, int root = 0)` | Builds from a tree and its initial values. | $O(N)$ |
| `int size() const` | Returns the number of values. | $O(1)$ |
| `const HeavyLightDecomposition<EdgeCost>& hld() const` | Returns the original decomposition. | $O(1)$ |
| `template <class U = value_type> void set(int i, const U& value)` | Replaces the value with ID `i`. | $O(\log N)$ |
| `value_type get(int i)` | Returns the current value with ID `i`. | $O(\log N)$ |
| `void apply(int i, const F& f)` | Applies `f` to a single value. | $O(\log N)$ |
| `void apply(int u, int v, const F& f)` | Applies `f` along the path. | $O(\log^2 N)$ |
| `value_type prod(int u, int v)` | Folds the path in traversal order. | $O(\log^2 N)$ |
| `void subtree_apply(int v, const F& f)` | Updates the original subtree of `v`. | $O(\log N)$ |
| `void subtree_apply(int v, int root, const F& f)` | Updates the subtree of `v` under `root`. | $O(\log N)$ |
| `value_type subtree_prod(int v)` | Folds the original subtree of `v`. | $O(\log N)$ |
| `value_type subtree_prod(int v, int root)` | Folds the subtree of `v` under `root`. | $O(\log N)$ |
| `template <class Pred> int max_prefix(int u, int v, Pred f)` | Returns the length of the longest accepted prefix starting at `u`. | $O(\log^2 N)$ |
| `template <class Pred> int first_false(int u, int v, Pred f)` | Returns the first failing vertex or edge ID, or `-1` if all prefixes pass. | $O(\log^2 N)$ |

## Searching after updates

The predicate must accept `AM::id()` and stay false once it fails along
the requested path. For instance, `sum <= limit` works when the values and
limit are nonnegative. The search tests only prefixes in traversal order,
even when a chain runs backward. In edge mode the result of `first_false`
is the original edge ID. For an empty edge path, the two methods return
`0` and `-1` respectively.

## Example

<!-- verify-run -->
```cpp
#include "graph/tree/lazy_path_product.hpp"
#include "acted_monoid/range_add_range_sum.hpp"
#include <cassert>
#include <vector>

int main() {
    m1une::graph::Graph<> g(4);
    g.add_edge(0, 1);
    g.add_edge(1, 2);
    g.add_edge(1, 3);
    using Sum = m1une::acted_monoid::RangeAddRangeSum<long long>;
    m1une::tree::LazyTreePathProduct<Sum> t(g, std::vector<int>{1, 2, 3, 4});
    t.apply(2, 3, 10);
    assert(t.prod(2, 3).sum == 39);
    auto fits = [](const auto& x) { return x.sum <= 25; };
    assert(t.max_prefix(2, 3, fits) == 2);   // 13 + 12 fits.
    assert(t.first_false(2, 3, fits) == 3);  // Adding vertex 3 exceeds 25.
    t.subtree_apply(1, 2, 5);  // Root 2 selects vertices 0, 1 and 3.
    assert(t.subtree_prod(1, 2).sum == 42);
    assert(t.get(2).sum == 13);

    m1une::tree::LazyTreeEdgePathProduct<Sum> edges(g, std::vector<int>{2, 3, 4});
    edges.apply(2, 3, 1);
    assert(edges.subtree_prod(1, 2).sum == 7);
}
```
