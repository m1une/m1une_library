---
title: Common Interval Decomposition Tree
documentation_of: ../../../graph/tree/common_interval_decomposition_tree.hpp
---

## Overview

`m1une::tree::CommonIntervalDecompositionTree` represents a permutation
by the inclusion tree of its strong common intervals. Use it to process
all consecutive-position segments whose values also form a consecutive
set, even when there are quadratically many such segments.

A common interval is **strong** if every other common interval is disjoint
from it, contains it, or is contained in it. Every singleton is strong.
For example, in `[0, 2, 1, 3]` the segment `[1, 3)` is strong. The common
interval `[0, 3)` overlaps `[1, 4)` and is represented by joining children
of the root.

## Requirements and output

The input must be a permutation of `[0, N)` with `N <= 2^29`. The empty
permutation is allowed. Treat the following public members as read-only.

| Member | Meaning |
| --- | --- |
| `int root` | Root node ID, or `-1` for an empty tree. |
| `std::vector<Node> nodes` | Nodes indexed by ID. Use child links to traverse the tree. |
| `std::vector<int> leaf` | `leaf[i]` is the ID for position `i`. |
| `int Node::l`, `int Node::r` | Half-open position interval `[l, r)`. |
| `int Node::lo`, `int Node::hi` | Half-open value interval `[lo, hi)`. |
| `int Node::parent` | Parent ID, or `-1` at the root. |
| `std::vector<int> Node::children` | Child IDs in increasing position order. |
| `Kind Node::kind` | `Kind::Leaf`, `Kind::Increasing`, `Kind::Decreasing` or `Kind::Prime`. |

At increasing and decreasing nodes the value intervals of consecutive
children touch in the indicated direction. Any nonempty run of children
forms a common interval. At a prime node only a single child or all
children together can form a common interval. These rules also describe
all common intervals recursively.

## Methods

| Method | Description | Time |
| --- | --- | --- |
| `CommonIntervalDecompositionTree()` | Creates an empty tree. | $O(1)$ |
| `explicit CommonIntervalDecompositionTree(const std::vector<int>& p)` | Builds from a permutation. | $O(N)$ |
| `void build(const std::vector<int>& p)` | Replaces the tree, invalidating earlier IDs and references. | $O(N_{old}+N)$ |
| `int size() const` | Returns the number of nodes, at most `2*N-1` for nonempty input. | $O(1)$ |
| `bool empty() const` | Tests whether the tree has no nodes. | $O(1)$ |
| `long long count_common_intervals() const` | Counts all nonempty common intervals, including singletons. | $O(N)$ |
| `template <class F> void for_each_common_interval(F f) const` | Calls `f(l, r)` exactly once per nonempty common interval `[l, r)`. | $O(M)$ for $M$ intervals and constant-time callbacks |
| `bool Node::is_linear() const` | True for leaves and both monotone kinds. | $O(1)$ |

Construction uses $O(N)$ space. Each gap between adjacent positions
forces every value between their two values to belong to any common
interval crossing the gap. The union of these requirements spans all
values from the interval minimum to its maximum.

Two range minima on the inverse permutation and its negation give the
leftmost and rightmost required positions for each gap. A stack discards
starts that have missed a required position on the left. If its latest
start still needs a future position, all earlier starts need it too.
Otherwise the latest start gives the shortest larger common suffix.
Each step pushes once and each stack entry is popped at most once. The implementation
merges blocks iteratively, including on deep trees.

## Counting and querying intervals

Each leaf contributes one interval. A prime node contributes only its full
interval. A monotone node with $k$ children contributes $k(k-1)/2$ runs
of at least two children. Each interval appears at its smallest enclosing
strong node. Enumeration uses constant extra space. The order is unspecified
and the output can be quadratic.

Construct `m1une::tree::CommonIntervalIndex` only for repeated queries.
It owns an independent snapshot that stays valid after rebuilding or
destroying the source tree. Its indices refer to positions in the input
permutation, and `size()` gives the permutation length.

| Method | Description | Time |
| --- | --- | --- |
| `explicit CommonIntervalIndex(const CommonIntervalDecompositionTree& tree)` | Builds the index using $O(N)$ extra space. | $O(N)$ |
| `int size() const` | Returns the number of original positions. | $O(1)$ |
| `bool is_common_interval(int l, int r) const` | Tests `[l, r)`. Empty intervals return `false`. | $O(1)$ |
| `std::pair<int, int> min_common_interval(int l, int r) const` | Returns the unique smallest common interval containing `[l, r)`. Requires `0 <= l < r <= size()`. | $O(1)$ |

For each gap between adjacent leaves, store the length of their lowest
common ancestor. The largest such length inside the query identifies the
smallest enclosing strong node. Two [linear RMQs](https://m1une.github.io/m1une_library/ds/range_query/linear_rmq.hpp)
on negated lengths, one in each direction, find the first and last gaps
with that length. For a monotone node take the run of children between
the two outer boundaries. For a prime node take the entire node.

## Example

<!-- verify-run -->
```cpp
#include "graph/tree/common_interval_decomposition_tree.hpp"
#include <cassert>

int main() {
    using Tree = m1une::tree::CommonIntervalDecompositionTree;
    Tree t({0, 2, 1, 3});
    const auto& root = t.nodes[t.root];
    assert(root.kind == Tree::Kind::Increasing && root.children.size() == 3);
    const auto& mid = t.nodes[root.children[1]];
    assert(mid.l == 1 && mid.r == 3 && mid.kind == Tree::Kind::Decreasing);
    assert(mid.children[0] == t.leaf[1]);
    assert(t.count_common_intervals() == 8);
    int count = 0;
    t.for_each_common_interval([&](int l, int r) { count += r - l >= 2; });
    assert(count == 4);
    m1une::tree::CommonIntervalIndex index(t);
    assert(index.is_common_interval(0, 3));
    assert(!index.is_common_interval(0, 2));
    auto [l, r] = index.min_common_interval(0, 2);
    assert(l == 0 && r == 3);
}
```
