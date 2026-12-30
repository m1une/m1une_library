---
title: Vertex Ranking and Linear-Time Tree Decomposition
documentation_of: ../../../graph/tree/vertex_ranking.hpp
---

## Overview

`m1une::tree::VertexRanking` assigns each vertex an integer rank. Every
nonempty connected set has exactly one vertex of maximum rank. Choose that
vertex as the root, remove it, and recursively attach the remaining components.
The resulting decomposition has at most $\lfloor\log_2 N\rfloor+1$ levels for
$N>0$. The LCA of two vertices in this decomposition is the unique maximum
on their original path.

* Use `subtree_xor_labels(g)` alone to count paths independently at each center.
* Use `VertexRanking(g)` for parent chains, for example in
  [active vertex queries](https://m1une.github.io/m1une_library/graph/tree/active_vertices.hpp).
* Use `VertexRanking(g, VertexRanking::Mode::MinimumHeight)` to minimize the
  number of levels over all recursive choices of a single vertex to remove.
* Use [CentroidDecomposition](https://m1une.github.io/m1une_library/graph/tree/centroid_decomposition.hpp)
  when every remaining piece must have at most half the current size. Either
  ranking mode can leave a larger piece.

## Methods

Supply an undirected forest built with `add_edge`. Edge costs and disabled
edges are ignored. The input traversal starts at the smallest vertex of each
component. Let $N$ be the vertex count and $M$ the number of stored edges,
including disabled edges. Construction uses $O(N)$ working space.

| Function in `m1une::tree` | Behavior | Time |
| --- | --- | --- |
| `template <class T> std::vector<int> subtree_xor_labels(const graph::Graph<T>& g)` | Return the positive XOR labels in vertex order. | $O(N+M)$ |

| Method | Behavior | Time |
| --- | --- | --- |
| `VertexRanking()` | Start with an empty forest. | $O(1)$ |
| `template <class T> explicit VertexRanking(const graph::Graph<T>& g, Mode mode = Mode::SubtreeXor)` | Build the ranks and decomposition. | $O(N+M)$ |
| `template <class T> explicit VertexRanking(const Lca<T>& tree)` | Reuse a complete [Lca](https://m1une.github.io/m1une_library/graph/tree/lca.hpp) traversal and its root for XOR ranking. | $O(N)$ |
| `template <class T> void build(const graph::Graph<T>& g, Mode mode = Mode::SubtreeXor)` | Replace the ranks and decomposition. | $O(N+M)$ |
| `int size() const` | Number of vertices. | $O(1)$ |
| `bool empty() const` | Whether the forest is empty. | $O(1)$ |
| `int root() const` | First decomposition root, or `-1` if empty. | $O(1)$ |
| `int height() const` | Maximum number of vertices on a decomposition root path, or zero if empty. | $O(1)$ |

The public arrays have type `std::vector<int>`. Treat them as read-only.

| Member | Meaning |
| --- | --- |
| `rank[v]` | Zero-based rank. It increases strictly toward a decomposition root and can skip levels. |
| `parent[v]` | Decomposition parent, or `-1` for a root. |
| `depth[v]` | Number of decomposition edges to the root. |
| `order` | Vertices in nonincreasing rank, with parents before children. Subtrees can be interleaved. |
| `roots` | One root per component, in the order they appear in `order`. |

## Example

For a center `c`, traverse the original tree while skipping the previous vertex
and only entering vertices with `rank[v] < rank[c]`. Compare with the **same
center** at every step. Each vertex is visited once per decomposition ancestor,
including itself. For path counting, combine endpoints in different branches
or pair one endpoint with `c`. This assigns each path to its unique maximum.
The raw XOR labels work with the same comparison.

<!-- verify-run -->
```cpp
#include "graph/tree/vertex_ranking.hpp"
#include <cassert>

int main() {
    using m1une::tree::VertexRanking;
    m1une::graph::Graph<> g(8);
    for (int v = 1; v < 8; ++v) g.add_edge(v - 1, v);

    VertexRanking d(g);
    assert(d.root() == 0 && d.parent[4] == 0);
    int levels = 0;
    for (int c = 7; c != -1; c = d.parent[c]) ++levels;
    assert(levels == d.depth[7] + 1);

    d.build(g, VertexRanking::Mode::MinimumHeight);
    assert(d.height() == 4);
}
```

## Construction

For subtree sizes $s_v$, the XOR label is
$a_v=s_v\oplus\bigoplus_{u\text{ child of }v}s_u$. The rank is the highest
set bit of $a_v$. On the example path the labels are `15, 1, 3, 1, 7, 1, 3, 1`.
The [original derivation](https://www.luogu.com.cn/article/2mnmg3kj) and
[5ab's discussion](https://qoj.ac/blog/5ab/blog/9431) explain the carry
argument for uniqueness.

The minimum-height mode implements [Schäffer's vertex ranking algorithm](https://www.sciencedirect.com/science/article/pii/0020019089901610).
A child reports the ranks visible on paths from above, stopping visibility of
a rank at any higher vertex. Pick the smallest unused rank strictly above
every rank reported by two or more children. Hide smaller ranks and report
the chosen rank along with the remaining higher ranks. One bit mask holds
each set.

To build parents, add original edges bottom up. Each edge merges the two
endpoint-to-root chains in increasing rank order. A merge costs at most a
constant times one plus the smaller of the two maximum ranks. This is the
drop in the sum of `1 + maximum rank` over current components, so total work
is bounded by the sum of `1 + rank[v]` over vertices. This sum is linear.
For XOR ranking, at most $\lfloor N/2^i\rfloor$ vertices have rank $i$.
For minimum-height ranking, give each visible bit $i$ weight $i+2$. Creating
a rank $h\ge 2$ consumes two copies of rank $h-1$ or at least one copy of
each of $h-1$ and $h-2$, decreasing total weight by at least $h-1$.
Smaller ranks increase it by at most two per vertex. Only the chain merge
recurses, with $O(\log(N+1))$ stack depth.
