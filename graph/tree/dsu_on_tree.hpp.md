---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: graph/graph.hpp
    title: Graph
  _extendedRequiredBy:
  - icon: ':heavy_check_mark:'
    path: graph/all.hpp
    title: Graph All
  - icon: ':heavy_check_mark:'
    path: graph/tree/all.hpp
    title: Tree All
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/graph/graph_algorithms.test.cpp
    title: verify/graph/graph_algorithms.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/range_edge_graph.test.cpp
    title: verify/graph/range_edge_graph.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/tree/dsu_on_tree.test.cpp
    title: verify/graph/tree/dsu_on_tree.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/tree/tree_algorithms.test.cpp
    title: verify/graph/tree/tree_algorithms.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 1 \"graph/tree/dsu_on_tree.hpp\"\n\n\n\n#include <cassert>\n\
    #include <concepts>\n#include <utility>\n#include <vector>\n\n#line 1 \"graph/graph.hpp\"\
    \n\n\n\n#include <algorithm>\n#include <array>\n#line 7 \"graph/graph.hpp\"\n\
    #include <limits>\n#line 10 \"graph/graph.hpp\"\n\nnamespace m1une {\nnamespace\
    \ graph {\n\ntemplate <class T = int>\nstruct Edge {\n    using cost_type = T;\n\
    \n    int from;\n    int to;\n    T cost;\n    int id;\n    bool alive;\n\n  \
    \  Edge() : from(-1), to(-1), cost(T()), id(-1), alive(true) {}\n    Edge(int\
    \ from_, int to_, T cost_ = T(1), int id_ = -1, bool alive_ = true)\n        :\
    \ from(from_), to(to_), cost(cost_), id(id_), alive(alive_) {}\n\n    int other(int\
    \ v) const {\n        assert(v == from || v == to);\n        return from ^ to\
    \ ^ v;\n    }\n};\n\ntemplate <class T = int>\nstruct Graph {\n    using edge_type\
    \ = Edge<T>;\n    using cost_type = T;\n\n   private:\n    struct EdgePositions\
    \ {\n        std::array<std::pair<int, int>, 2> value{};\n        int size = 0;\n\
    \n        void push_back(std::pair<int, int> position) {\n            assert(size\
    \ < 2);\n            value[size++] = position;\n        }\n    };\n\n    int _n;\n\
    \    int _edge_count;\n    std::vector<std::vector<edge_type>> _g;\n    std::vector<EdgePositions>\
    \ _edge_positions;\n\n   public:\n    Graph() : _n(0), _edge_count(0) {}\n   \
    \ explicit Graph(int n) : _n(n), _edge_count(0), _g(n) {\n        assert(0 <=\
    \ n);\n    }\n\n    int size() const {\n        return _n;\n    }\n\n    bool\
    \ empty() const {\n        return _n == 0;\n    }\n\n    int edge_count() const\
    \ {\n        return _edge_count;\n    }\n\n    int add_vertex() {\n        _g.emplace_back();\n\
    \        return _n++;\n    }\n\n    int add_directed_edge(int from, int to, T\
    \ cost = T(1)) {\n        assert(0 <= from && from < _n);\n        assert(0 <=\
    \ to && to < _n);\n        assert(_edge_count < std::numeric_limits<int>::max());\n\
    \        int id = _edge_count++;\n        int idx = int(_g[from].size());\n  \
    \      _g[from].push_back(edge_type(from, to, cost, id));\n        _edge_positions.emplace_back();\n\
    \        _edge_positions.back().push_back({from, idx});\n        return id;\n\
    \    }\n\n    int add_edge(int u, int v, T cost = T(1)) {\n        assert(0 <=\
    \ u && u < _n);\n        assert(0 <= v && v < _n);\n        assert(_edge_count\
    \ < std::numeric_limits<int>::max());\n        int id = _edge_count++;\n     \
    \   int u_idx = int(_g[u].size());\n        _g[u].push_back(edge_type(u, v, cost,\
    \ id));\n        int v_idx = int(_g[v].size());\n        _g[v].push_back(edge_type(v,\
    \ u, cost, id));\n        _edge_positions.emplace_back();\n        _edge_positions.back().push_back({u,\
    \ u_idx});\n        _edge_positions.back().push_back({v, v_idx});\n        return\
    \ id;\n    }\n\n    // Rebuild the edge-id index after sorting, including both\
    \ arcs of a loop.\n    template <class Compare>\n    void sort_adjacency(Compare\
    \ comp) {\n        for (auto& arcs : _g) std::sort(arcs.begin(), arcs.end(), comp);\n\
    \        for (auto& positions : _edge_positions) positions.size = 0;\n       \
    \ for (int v = 0; v < _n; ++v) {\n            for (int i = 0; i < int(_g[v].size());\
    \ ++i) {\n                _edge_positions[_g[v][i].id].push_back({v, i});\n  \
    \          }\n        }\n    }\n\n    void set_edge_alive(int id, bool alive)\
    \ {\n        assert(0 <= id && id < _edge_count);\n        for (int i = 0; i <\
    \ _edge_positions[id].size; ++i) {\n            auto [v, idx] = _edge_positions[id].value[i];\n\
    \            _g[v][idx].alive = alive;\n        }\n    }\n\n    void erase_edge(int\
    \ id) {\n        set_edge_alive(id, false);\n    }\n\n    void revive_edge(int\
    \ id) {\n        set_edge_alive(id, true);\n    }\n\n    bool is_edge_alive(int\
    \ id) const {\n        assert(0 <= id && id < _edge_count);\n        assert(_edge_positions[id].size\
    \ != 0);\n        auto [v, idx] = _edge_positions[id].value[0];\n        return\
    \ _g[v][idx].alive;\n    }\n\n    const std::vector<edge_type>& operator[](int\
    \ v) const {\n        assert(0 <= v && v < _n);\n        return _g[v];\n    }\n\
    \n    std::vector<edge_type>& operator[](int v) {\n        assert(0 <= v && v\
    \ < _n);\n        return _g[v];\n    }\n\n    const std::vector<std::vector<edge_type>>&\
    \ adjacency() const {\n        return _g;\n    }\n\n    std::vector<std::vector<edge_type>>&\
    \ adjacency() {\n        return _g;\n    }\n\n    std::vector<edge_type> edges(bool\
    \ include_inactive = false) const {\n        std::vector<edge_type> result;\n\
    \        result.reserve(_edge_count);\n        std::vector<char> used(_edge_count,\
    \ false);\n        for (int v = 0; v < _n; v++) {\n            for (const auto&\
    \ e : _g[v]) {\n                if (!include_inactive && !e.alive) continue;\n\
    \                if (0 <= e.id && e.id < _edge_count) {\n                    if\
    \ (used[e.id]) continue;\n                    used[e.id] = true;\n           \
    \     }\n                result.push_back(e);\n            }\n        }\n    \
    \    return result;\n    }\n\n    Graph reversed() const {\n        Graph result(_n);\n\
    \        result._edge_count = _edge_count;\n        result._edge_positions.assign(_edge_count,\
    \ {});\n        for (int v = 0; v < _n; v++) {\n            for (const auto& e\
    \ : _g[v]) {\n                int idx = int(result._g[e.to].size());\n       \
    \         result._g[e.to].push_back(edge_type(e.to, e.from, e.cost, e.id, e.alive));\n\
    \                if (0 <= e.id && e.id < _edge_count) result._edge_positions[e.id].push_back({e.to,\
    \ idx});\n            }\n        }\n        return result;\n    }\n};\n\n}  //\
    \ namespace graph\n}  // namespace m1une\n\n\n#line 10 \"graph/tree/dsu_on_tree.hpp\"\
    \n\nnamespace m1une {\nnamespace tree {\n\ntemplate <class T = int>\nstruct DsuOnTree\
    \ {\n    int n;\n    int root;\n    std::vector<int> parent;\n    std::vector<int>\
    \ parent_edge;\n    std::vector<int> depth;\n    std::vector<int> subtree_size;\n\
    \    std::vector<int> heavy_child;\n    std::vector<int> tin;\n    std::vector<int>\
    \ tout;\n    std::vector<int> order;\n    std::vector<std::vector<int>> children;\n\
    \n    DsuOnTree() : n(0), root(-1) {}\n\n    explicit DsuOnTree(\n        const\
    \ m1une::graph::Graph<T>& graph,\n        int root_vertex = 0\n    ) {\n     \
    \   build(graph, root_vertex);\n    }\n\n    void build(\n        const m1une::graph::Graph<T>&\
    \ graph,\n        int root_vertex = 0\n    ) {\n        n = graph.size();\n  \
    \      root = n == 0 ? -1 : root_vertex;\n        parent.assign(n, -2);\n    \
    \    parent_edge.assign(n, -1);\n        depth.assign(n, 0);\n        subtree_size.assign(n,\
    \ 1);\n        heavy_child.assign(n, -1);\n        tin.assign(n, -1);\n      \
    \  tout.assign(n, -1);\n        order.clear();\n        order.reserve(n);\n  \
    \      children.assign(n, {});\n        if (n == 0) return;\n\n        assert(0\
    \ <= root && root < n);\n        std::vector<int> stack;\n        stack.push_back(root);\n\
    \        parent[root] = -1;\n        while (!stack.empty()) {\n            int\
    \ vertex = stack.back();\n            stack.pop_back();\n            tin[vertex]\
    \ = int(order.size());\n            order.push_back(vertex);\n\n            for\
    \ (const auto& edge : graph[vertex]) {\n                if (!edge.alive || parent[edge.to]\
    \ != -2) continue;\n                parent[edge.to] = vertex;\n              \
    \  parent_edge[edge.to] = edge.id;\n                depth[edge.to] = depth[vertex]\
    \ + 1;\n                children[vertex].push_back(edge.to);\n               \
    \ stack.push_back(edge.to);\n            }\n        }\n        assert(int(order.size())\
    \ == n);\n\n        for (int index = n - 1; index >= 0; --index) {\n         \
    \   int vertex = order[index];\n            for (int child : children[vertex])\
    \ {\n                subtree_size[vertex] += subtree_size[child];\n          \
    \      if (\n                    heavy_child[vertex] == -1 ||\n              \
    \      subtree_size[heavy_child[vertex]] < subtree_size[child]\n             \
    \   ) {\n                    heavy_child[vertex] = child;\n                }\n\
    \            }\n            tout[vertex] = tin[vertex] + subtree_size[vertex];\n\
    \        }\n    }\n\n    int size() const {\n        return n;\n    }\n\n    bool\
    \ empty() const {\n        return n == 0;\n    }\n\n    std::pair<int, int> subtree_range(int\
    \ vertex) const {\n        assert(0 <= vertex && vertex < n);\n        return\
    \ {tin[vertex], tout[vertex]};\n    }\n\n    // Start empty. At answer(v) the\
    \ state is exactly subtree(v).\n    // Discard a light subtree with remove(v)\
    \ per vertex or one clear().\n    // Prefer the original per-vertex form if both\
    \ calls are valid.\n    template <class Add, class Reset, class Answer>\n    void\
    \ run(Add add, Reset reset, Answer answer) const {\n        if (n == 0) return;\n\
    \n        enum ActionType {\n            Process,\n            AddSubtree,\n \
    \           AddVertex,\n            AnswerVertex,\n            DiscardSubtree,\n\
    \        };\n        struct Action {\n            ActionType type;\n         \
    \   int vertex;\n            bool keep;\n        };\n\n        std::vector<Action>\
    \ actions;\n        actions.reserve(3 * std::size_t(n));\n        actions.push_back(Action{Process,\
    \ root, true});\n\n        while (!actions.empty()) {\n            Action action\
    \ = actions.back();\n            actions.pop_back();\n            int vertex =\
    \ action.vertex;\n\n            if (action.type == AddSubtree) {\n           \
    \     for (int index = tin[vertex]; index < tout[vertex]; ++index) {\n       \
    \             add(order[index]);\n                }\n            } else if (action.type\
    \ == AddVertex) {\n                add(vertex);\n            } else if (action.type\
    \ == AnswerVertex) {\n                answer(vertex);\n            } else if (action.type\
    \ == DiscardSubtree) {\n                if constexpr (std::invocable<Reset&, const\
    \ int&>) {\n                    for (int index = tin[vertex]; index < tout[vertex];\
    \ ++index) {\n                        reset(order[index]);\n                 \
    \   }\n                } else {\n                    reset();\n              \
    \  }\n            } else {\n                if (!action.keep) {\n            \
    \        actions.push_back(Action{\n                        DiscardSubtree,\n\
    \                        vertex,\n                        false,\n           \
    \         });\n                }\n                actions.push_back(Action{AnswerVertex,\
    \ vertex, false});\n                actions.push_back(Action{AddVertex, vertex,\
    \ false});\n\n                for (int child : children[vertex]) {\n         \
    \           if (child != heavy_child[vertex]) {\n                        actions.push_back(Action{\n\
    \                            AddSubtree,\n                            child,\n\
    \                            false,\n                        });\n           \
    \         }\n                }\n                if (heavy_child[vertex] != -1)\
    \ {\n                    actions.push_back(Action{\n                        Process,\n\
    \                        heavy_child[vertex],\n                        true,\n\
    \                    });\n                }\n                for (int child :\
    \ children[vertex]) {\n                    if (child != heavy_child[vertex]) {\n\
    \                        actions.push_back(Action{Process, child, false});\n \
    \                   }\n                }\n            }\n        }\n    }\n};\n\
    \n}  // namespace tree\n}  // namespace m1une\n\n\n"
  code: "#ifndef M1UNE_TREE_DSU_ON_TREE_HPP\n#define M1UNE_TREE_DSU_ON_TREE_HPP 1\n\
    \n#include <cassert>\n#include <concepts>\n#include <utility>\n#include <vector>\n\
    \n#include \"../graph.hpp\"\n\nnamespace m1une {\nnamespace tree {\n\ntemplate\
    \ <class T = int>\nstruct DsuOnTree {\n    int n;\n    int root;\n    std::vector<int>\
    \ parent;\n    std::vector<int> parent_edge;\n    std::vector<int> depth;\n  \
    \  std::vector<int> subtree_size;\n    std::vector<int> heavy_child;\n    std::vector<int>\
    \ tin;\n    std::vector<int> tout;\n    std::vector<int> order;\n    std::vector<std::vector<int>>\
    \ children;\n\n    DsuOnTree() : n(0), root(-1) {}\n\n    explicit DsuOnTree(\n\
    \        const m1une::graph::Graph<T>& graph,\n        int root_vertex = 0\n \
    \   ) {\n        build(graph, root_vertex);\n    }\n\n    void build(\n      \
    \  const m1une::graph::Graph<T>& graph,\n        int root_vertex = 0\n    ) {\n\
    \        n = graph.size();\n        root = n == 0 ? -1 : root_vertex;\n      \
    \  parent.assign(n, -2);\n        parent_edge.assign(n, -1);\n        depth.assign(n,\
    \ 0);\n        subtree_size.assign(n, 1);\n        heavy_child.assign(n, -1);\n\
    \        tin.assign(n, -1);\n        tout.assign(n, -1);\n        order.clear();\n\
    \        order.reserve(n);\n        children.assign(n, {});\n        if (n ==\
    \ 0) return;\n\n        assert(0 <= root && root < n);\n        std::vector<int>\
    \ stack;\n        stack.push_back(root);\n        parent[root] = -1;\n       \
    \ while (!stack.empty()) {\n            int vertex = stack.back();\n         \
    \   stack.pop_back();\n            tin[vertex] = int(order.size());\n        \
    \    order.push_back(vertex);\n\n            for (const auto& edge : graph[vertex])\
    \ {\n                if (!edge.alive || parent[edge.to] != -2) continue;\n   \
    \             parent[edge.to] = vertex;\n                parent_edge[edge.to]\
    \ = edge.id;\n                depth[edge.to] = depth[vertex] + 1;\n          \
    \      children[vertex].push_back(edge.to);\n                stack.push_back(edge.to);\n\
    \            }\n        }\n        assert(int(order.size()) == n);\n\n       \
    \ for (int index = n - 1; index >= 0; --index) {\n            int vertex = order[index];\n\
    \            for (int child : children[vertex]) {\n                subtree_size[vertex]\
    \ += subtree_size[child];\n                if (\n                    heavy_child[vertex]\
    \ == -1 ||\n                    subtree_size[heavy_child[vertex]] < subtree_size[child]\n\
    \                ) {\n                    heavy_child[vertex] = child;\n     \
    \           }\n            }\n            tout[vertex] = tin[vertex] + subtree_size[vertex];\n\
    \        }\n    }\n\n    int size() const {\n        return n;\n    }\n\n    bool\
    \ empty() const {\n        return n == 0;\n    }\n\n    std::pair<int, int> subtree_range(int\
    \ vertex) const {\n        assert(0 <= vertex && vertex < n);\n        return\
    \ {tin[vertex], tout[vertex]};\n    }\n\n    // Start empty. At answer(v) the\
    \ state is exactly subtree(v).\n    // Discard a light subtree with remove(v)\
    \ per vertex or one clear().\n    // Prefer the original per-vertex form if both\
    \ calls are valid.\n    template <class Add, class Reset, class Answer>\n    void\
    \ run(Add add, Reset reset, Answer answer) const {\n        if (n == 0) return;\n\
    \n        enum ActionType {\n            Process,\n            AddSubtree,\n \
    \           AddVertex,\n            AnswerVertex,\n            DiscardSubtree,\n\
    \        };\n        struct Action {\n            ActionType type;\n         \
    \   int vertex;\n            bool keep;\n        };\n\n        std::vector<Action>\
    \ actions;\n        actions.reserve(3 * std::size_t(n));\n        actions.push_back(Action{Process,\
    \ root, true});\n\n        while (!actions.empty()) {\n            Action action\
    \ = actions.back();\n            actions.pop_back();\n            int vertex =\
    \ action.vertex;\n\n            if (action.type == AddSubtree) {\n           \
    \     for (int index = tin[vertex]; index < tout[vertex]; ++index) {\n       \
    \             add(order[index]);\n                }\n            } else if (action.type\
    \ == AddVertex) {\n                add(vertex);\n            } else if (action.type\
    \ == AnswerVertex) {\n                answer(vertex);\n            } else if (action.type\
    \ == DiscardSubtree) {\n                if constexpr (std::invocable<Reset&, const\
    \ int&>) {\n                    for (int index = tin[vertex]; index < tout[vertex];\
    \ ++index) {\n                        reset(order[index]);\n                 \
    \   }\n                } else {\n                    reset();\n              \
    \  }\n            } else {\n                if (!action.keep) {\n            \
    \        actions.push_back(Action{\n                        DiscardSubtree,\n\
    \                        vertex,\n                        false,\n           \
    \         });\n                }\n                actions.push_back(Action{AnswerVertex,\
    \ vertex, false});\n                actions.push_back(Action{AddVertex, vertex,\
    \ false});\n\n                for (int child : children[vertex]) {\n         \
    \           if (child != heavy_child[vertex]) {\n                        actions.push_back(Action{\n\
    \                            AddSubtree,\n                            child,\n\
    \                            false,\n                        });\n           \
    \         }\n                }\n                if (heavy_child[vertex] != -1)\
    \ {\n                    actions.push_back(Action{\n                        Process,\n\
    \                        heavy_child[vertex],\n                        true,\n\
    \                    });\n                }\n                for (int child :\
    \ children[vertex]) {\n                    if (child != heavy_child[vertex]) {\n\
    \                        actions.push_back(Action{Process, child, false});\n \
    \                   }\n                }\n            }\n        }\n    }\n};\n\
    \n}  // namespace tree\n}  // namespace m1une\n\n#endif  // M1UNE_TREE_DSU_ON_TREE_HPP\n"
  dependsOn:
  - graph/graph.hpp
  isVerificationFile: false
  path: graph/tree/dsu_on_tree.hpp
  requiredBy:
  - graph/all.hpp
  - graph/tree/all.hpp
  timestamp: '2026-12-23 13:57:33+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/graph/range_edge_graph.test.cpp
  - verify/graph/tree/tree_algorithms.test.cpp
  - verify/graph/tree/dsu_on_tree.test.cpp
  - verify/graph/graph_algorithms.test.cpp
documentation_of: graph/tree/dsu_on_tree.hpp
layout: document
title: DSU on Tree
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
