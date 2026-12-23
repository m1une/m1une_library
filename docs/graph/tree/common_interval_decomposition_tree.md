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
| `explicit CommonIntervalDecompositionTree(const std::vector<int>& p)` | Builds from a permutation. | $O(N\log N)$ |
| `void build(const std::vector<int>& p)` | Replaces the tree, invalidating earlier IDs and references. | $O(N_{old}+N\log N)$ |
| `int size() const` | Returns the number of nodes, at most `2*N-1` for nonempty input. | $O(1)$ |
| `bool empty() const` | Tests whether the tree has no nodes. | $O(1)$ |
| `bool Node::is_linear() const` | True for leaves and both monotone kinds. | $O(1)$ |

Construction uses $O(N)$ space. During a sweep ending at position `i`,
two monotone stacks maintain changes to the maximum and minimum for each
possible start `l`. A lazy segment tree stores `l + max - min`. The value
equals `i` exactly for a common interval. Searching for the rightmost such
start before the current block finds the shortest larger common suffix.
The implementation merges blocks iteratively, including on deep trees.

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
}
```
