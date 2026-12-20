---
title: DSU on Tree
documentation_of: ../../../graph/tree/dsu_on_tree.hpp
---

## Overview

`DsuOnTree<T>` implements the small-to-large subtree technique also known as
sack. It answers one query for every rooted subtree while maintaining a
user-defined data structure.

Use `run(add, clear, answer)` when you can reset the entire state. For
example, a running maximum only needs one variable. If you already know how
to undo one insertion, use `run(add, remove, answer)` instead.

The traversal uses an explicit stack and works on long paths.

## Construction

The graph must be a connected undirected tree built with `add_edge`. Inactive
edges are ignored. The chosen root determines every queried subtree.
Let $N$ be the number of vertices and $M$ the number of stored edges.

| Method | Description | Time |
| --- | --- | --- |
| `DsuOnTree()` | Creates an empty structure. | $O(1)$ |
| `explicit DsuOnTree(const Graph<T>& graph, int root_vertex = 0)` | Builds the rooted tree and its traversal order. | $O(N+M)$ |
| `void build(const Graph<T>& graph, int root_vertex = 0)` | Replaces the rooted tree and its metadata. | $O(N+M)$ |
| `int size() const` | Returns the number of vertices. | $O(1)$ |
| `bool empty() const` | Returns whether the tree is empty. | $O(1)$ |
| `std::pair<int, int> subtree_range(int vertex) const` | Returns `[tin[vertex], tout[vertex])` in `order`. | $O(1)$ |
| `template <class Add, class Reset, class Answer> void run(Add add, Reset reset, Answer answer) const` | Visits every subtree using the callbacks below. | $O(N\log N)$ for constant-time callbacks |

The structure and traversal stack each use $O(N)$ space.

## Metadata

| Member | Description |
| --- | --- |
| `n`, `root` | Number of vertices and chosen root. |
| `parent`, `parent_edge`, `depth` | Rooted-tree metadata. |
| `subtree_size` | Number of vertices in each subtree. |
| `heavy_child` | Largest child, or `-1` for a leaf. |
| `children` | Children in the rooted tree. |
| `tin`, `tout`, `order` | Preorder Euler intervals; subtree `v` is `order[tin[v]..tout[v])`. |

## Running the Algorithm

Start with an empty state. `add(v)` inserts one vertex. `answer(v)` runs
exactly once for each vertex, with precisely the vertices of its subtree
in the state. Store answers separately so they survive a reset.

The largest child of each parent is heavy. All other children are light.
The traversal processes the light children first and
discards each child's state immediately after answering that child. It then
keeps the heavy child's state, adds back the light subtrees and inserts the
parent. At each discard, the light subtree is the entire active state.

| Call | What happens at each discard |
| --- | --- |
| `dsu.run(add, clear, answer)` | Calls `clear()` once to reset the state. No per-vertex removal is needed. |
| `dsu.run(add, remove, answer)` | Calls `remove(v)` for each active vertex in Euler order. |

The second callback's signature selects the behavior at compile time. If
both calls are valid, `remove(v)` takes precedence. Use `[&]() { clear(); }`
to explicitly select the no-argument form.

For a nonempty tree, the root's state is retained after `run`. Reset it
yourself before another run. An empty tree invokes no callbacks.

### Callback costs

The traversal makes $O(N\log N)$ insertions and at most as many individual
removals. It calls `clear()` once per light edge, at most $O(N)$ times.
Clearing only the active entries keeps the total reset work within
$O(N\log N)$ if each entry takes constant time. Resetting a full length-$N$
array every time can take $O(N^2)$ on a star.

## Example

### Subtree maximum with `clear()`

A maximum cannot be undone from its value alone. Resetting it takes constant
time even when the discarded subtree is large.

```cpp
#include "graph/graph.hpp"
#include "graph/tree/dsu_on_tree.hpp"

#include <algorithm>
#include <limits>
#include <vector>

int main() {
    m1une::graph::Graph<int> graph(4);
    graph.add_edge(0, 1);
    graph.add_edge(0, 2);
    graph.add_edge(1, 3);

    std::vector<int> value = {-4, -3, 7, -1};
    std::vector<int> answer(4);
    int best = std::numeric_limits<int>::lowest();
    m1une::tree::DsuOnTree dsu(graph);
    dsu.run(
        [&](int v) { best = std::max(best, value[v]); },
        [&]() { best = std::numeric_limits<int>::lowest(); },
        [&](int v) { answer[v] = best; }
    );
    // answer = {7, -1, 7, -1}
}
```

### Distinct colors with `remove(v)`

```cpp
#include "graph/graph.hpp"
#include "graph/tree/dsu_on_tree.hpp"

#include <vector>

int main() {
    m1une::graph::Graph<int> graph(4);
    graph.add_edge(0, 1);
    graph.add_edge(0, 2);
    graph.add_edge(1, 3);

    std::vector<int> color = {0, 1, 0, 2};
    std::vector<int> frequency(3);
    std::vector<int> answer(4);
    int distinct = 0;

    m1une::tree::DsuOnTree dsu(graph, 0);
    dsu.run(
        [&](int vertex) {
            if (frequency[color[vertex]]++ == 0) distinct++;
        },
        [&](int vertex) {
            if (--frequency[color[vertex]] == 0) distinct--;
        },
        [&](int vertex) {
            answer[vertex] = distinct;
        }
    );
}
```
