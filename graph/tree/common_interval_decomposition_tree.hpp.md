---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: ds/range_query/linear_rmq.hpp
    title: Linear RMQ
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
    path: verify/graph/tree/common_interval_decomposition_tree.test.cpp
    title: verify/graph/tree/common_interval_decomposition_tree.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/tree/tree_algorithms.test.cpp
    title: verify/graph/tree/tree_algorithms.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 1 \"graph/tree/common_interval_decomposition_tree.hpp\"\n\n\n\
    \n#include <algorithm>\n#include <cassert>\n#include <utility>\n#include <vector>\n\
    \n#line 1 \"ds/range_query/linear_rmq.hpp\"\n\n\n\n#include <bit>\n#line 6 \"\
    ds/range_query/linear_rmq.hpp\"\n#include <limits>\n#line 9 \"ds/range_query/linear_rmq.hpp\"\
    \n\nnamespace m1une::ds {\n\ntemplate <class T>\nclass LinearRMQ {\n    std::vector<T>\
    \ _values;\n    std::vector<unsigned> _mask;\n    std::vector<std::vector<int>>\
    \ _table;\n    int _width = 1;\n\n    // Candidates are passed in interval order.\
    \ Keep the first on ties.\n    int better(int a, int b) const {\n        return\
    \ _values[b] < _values[a] ? b : a;\n    }\n\n    // The stack at r contains exactly\
    \ the suffix minima of its block up to r.\n    int within(int base, int l, int\
    \ r) const {\n        return base + std::countr_zero(_mask[r] & (~0u << (l - base)));\n\
    \    }\n\n   public:\n    LinearRMQ() = default;\n\n    explicit LinearRMQ(std::vector<T>\
    \ values) : _values(std::move(values)) {\n        assert(_values.size() <= std::numeric_limits<int>::max());\n\
    \        if (empty()) return;\n        const int n = size();\n        _width =\
    \ std::bit_width(unsigned(n));\n        _mask.resize(n);\n        const int blocks\
    \ = (n - 1) / _width + 1;\n        const int levels = std::bit_width(unsigned(blocks));\n\
    \        _table.reserve(levels);\n        auto& minima = _table.emplace_back();\n\
    \        minima.reserve(blocks);\n        for (int base = 0; base < n; ) {\n \
    \           unsigned stack = 0;\n            int i = base;\n            for (;\
    \ i < n && i - base < _width; ++i) {\n                while (stack) {\n      \
    \              const int top = int(std::bit_width(stack)) - 1;\n             \
    \       if (!(_values[i] < _values[base + top])) break;\n                    stack\
    \ ^= 1u << top;\n                }\n                stack |= 1u << (i - base);\n\
    \                _mask[i] = stack;\n            }\n            minima.push_back(base\
    \ + std::countr_zero(stack));\n            base = i;\n        }\n        // A\
    \ sparse table over O(n / log n) block minima takes O(n) words.\n        for (int\
    \ k = 1; k < levels; ++k) {\n            const int half = 1 << (k - 1);\n    \
    \        const int count = blocks - (1 << k) + 1;\n            const auto& prev\
    \ = _table[k - 1];\n            auto& row = _table.emplace_back();\n         \
    \   row.reserve(count);\n            for (int i = 0; i < count; ++i) {\n     \
    \           row.push_back(better(prev[i], prev[i + half]));\n            }\n \
    \       }\n    }\n\n    int size() const { return int(_values.size()); }\n   \
    \ bool empty() const { return _values.empty(); }\n\n    const std::vector<T>&\
    \ values() const { return _values; }\n\n    int argmin(int l, int r) const {\n\
    \        assert(0 <= l && l < r && r <= size());\n        const int a = l / _width,\
    \ b = (r - 1) / _width;\n        if (a == b) return within(a * _width, l, r -\
    \ 1);\n        int best = within(a * _width, l, (a + 1) * _width - 1);\n     \
    \   if (a + 1 < b) {\n            const int k = int(std::bit_width(unsigned(b\
    \ - a - 1))) - 1;\n            const auto& row = _table[k];\n            best\
    \ = better(best, better(row[a + 1], row[b - (1 << k)]));\n        }\n        return\
    \ better(best, within(b * _width, b * _width, r - 1));\n    }\n\n    T prod(int\
    \ l, int r) const { return _values[argmin(l, r)]; }\n};\n\n}  // namespace m1une::ds\n\
    \n\n#line 10 \"graph/tree/common_interval_decomposition_tree.hpp\"\n\nnamespace\
    \ m1une::tree {\n\n// Strong intervals of a permutation, ordered by inclusion.\n\
    struct CommonIntervalDecompositionTree {\n    enum class Kind { Leaf, Increasing,\
    \ Decreasing, Prime };\n\n    struct Node {\n        int l, r;    // Positions\
    \ [l, r).\n        int lo, hi;  // Values [lo, hi).\n        Kind kind;\n    \
    \    int parent = -1;\n        std::vector<int> children = {};\n\n        bool\
    \ is_linear() const { return kind != Kind::Prime; }\n    };\n\n    int root =\
    \ -1;\n    std::vector<Node> nodes;\n    std::vector<int> leaf;\n\n    CommonIntervalDecompositionTree()\
    \ = default;\n    explicit CommonIntervalDecompositionTree(const std::vector<int>&\
    \ p) {\n        build(p);\n    }\n\n    int size() const { return int(nodes.size());\
    \ }\n    bool empty() const { return nodes.empty(); }\n\n    long long count_common_intervals()\
    \ const {\n        long long total = 0;\n        for (const auto& node : nodes)\
    \ {\n            const long long k = node.children.size();\n            total\
    \ += k && node.is_linear() ? k * (k - 1) / 2 : 1;\n        }\n        return total;\n\
    \    }\n\n    // Emit an interval at its smallest enclosing strong node.\n   \
    \ template <class F>\n    void for_each_common_interval(F f) const {\n       \
    \ for (const auto& node : nodes) {\n            const auto& children = node.children;\n\
    \            if (children.empty() || !node.is_linear()) {\n                f(node.l,\
    \ node.r);\n                continue;\n            }\n            const int k\
    \ = int(children.size());\n            for (int i = 0; i < k; ++i) {\n       \
    \         for (int j = i + 1; j < k; ++j) {\n                    f(nodes[children[i]].l,\
    \ nodes[children[j]].r);\n                }\n            }\n        }\n    }\n\
    \n    void build(const std::vector<int>& p) {\n        assert(p.size() <= (1u\
    \ << 29));\n        const int n = int(p.size());\n        root = -1;\n       \
    \ nodes.clear();\n        leaf.resize(n);\n        if (n == 0) return;\n     \
    \   nodes.reserve(2 * n - 1);\n        std::vector<int> inverse(n, -1);\n    \
    \    for (int i = 0; i < n; ++i) {\n            assert(0 <= p[i] && p[i] < n &&\
    \ inverse[p[i]] == -1);\n            inverse[p[i]] = i;\n        }\n        ds::LinearRMQ<int>\
    \ first_pos(inverse);\n        for (int& x : inverse) x = -x;\n        ds::LinearRMQ<int>\
    \ last_pos(std::move(inverse));\n\n        // Crossing a gap between two adjacent\
    \ values forces every value\n        // between them to occur inside the interval.\
    \ Their union over the\n        // gaps is exactly the value span of the interval.\n\
    \        struct Candidate {\n            int start;\n            int required;\
    \  // Rightmost position forced up to the next start.\n        };\n        std::vector<Candidate>\
    \ candidates;\n        std::vector<int> forest;\n        for (int i = 0; i < n;\
    \ ++i) {\n            if (i) {\n                auto [lo, hi] = std::minmax(p[i\
    \ - 1], p[i]);\n                int first = first_pos.prod(lo, hi + 1);\n    \
    \            int required = -last_pos.prod(lo, hi + 1);\n                // A\
    \ start after first can never work again. Carry its\n                // pending\
    \ right boundary into the preceding group.\n                while (!candidates.empty()\
    \ && candidates.back().start > first) {\n                    required = std::max(required,\
    \ candidates.back().required);\n                    candidates.pop_back();\n \
    \               }\n                assert(!candidates.empty());\n            \
    \    auto& top = candidates.back();\n                top.required = std::max(top.required,\
    \ required);\n            }\n            int cur = leaf[i] = size();\n       \
    \     nodes.push_back({i, i + 1, p[i], p[i] + 1, Kind::Leaf});\n            while\
    \ (!forest.empty()) {\n                const int prev = forest.back();\n     \
    \           Node& a = nodes[prev];\n                const Node& b = nodes[cur];\n\
    \                if (a.hi == b.lo || b.hi == a.lo) {\n                    // Flatten\
    \ consecutive joins of the same direction.\n                    const Kind kind\
    \ = a.hi == b.lo ? Kind::Increasing : Kind::Decreasing;\n                    forest.pop_back();\n\
    \                    const int lo = std::min(a.lo, b.lo), hi = std::max(a.hi,\
    \ b.hi);\n                    if (a.kind == kind) {\n                        a.r\
    \ = b.r;\n                        a.lo = lo;\n                        a.hi = hi;\n\
    \                        a.children.push_back(cur);\n                        nodes[cur].parent\
    \ = prev;\n                        cur = prev;\n                    } else {\n\
    \                        const int id = size();\n                        nodes.push_back({a.l,\
    \ b.r, lo, hi, kind, -1, {prev, cur}});\n                        nodes[prev].parent\
    \ = nodes[cur].parent = id;\n                        cur = id;\n             \
    \       }\n                    continue;\n                }\n\n              \
    \  // The shortest longer common suffix must take whole blocks.\n            \
    \    // A cut inside a block would give a shorter common suffix.\n           \
    \     // Starts swallowed by a completed block have no pending\n             \
    \   // requirements. If the latest start needs a future point,\n             \
    \   // every earlier start needs that point as well.\n                while (!candidates.empty()\
    \ && candidates.back().start >= b.l) {\n                    candidates.pop_back();\n\
    \                }\n                if (candidates.empty() || candidates.back().required\
    \ > i) break;\n                const int l = candidates.back().start;\n      \
    \          int first = int(forest.size());\n                int lo = b.lo, hi\
    \ = b.hi;\n                while (first > 0 && nodes[forest[first - 1]].l >= l)\
    \ {\n                    const auto& child = nodes[forest[--first]];\n       \
    \             lo = std::min(lo, child.lo);\n                    hi = std::max(hi,\
    \ child.hi);\n                }\n                assert(first < int(forest.size())\
    \ && nodes[forest[first]].l == l);\n                const int id = size();\n \
    \               nodes.push_back({l, i + 1, lo, hi, Kind::Prime});\n          \
    \      auto& children = nodes[id].children;\n                children.reserve(forest.size()\
    \ - first + 1);\n                children.insert(children.end(), forest.begin()\
    \ + first, forest.end());\n                children.push_back(cur);\n        \
    \        for (int x : children) nodes[x].parent = id;\n                forest.resize(first);\n\
    \                cur = id;\n            }\n            int start = nodes[cur].l;\n\
    \            while (!candidates.empty() && candidates.back().start >= start) {\n\
    \                candidates.pop_back();\n            }\n            candidates.push_back({start,\
    \ i});\n            forest.push_back(cur);\n        }\n        assert(forest.size()\
    \ == 1);\n        root = forest.front();\n    }\n};\n\n// Independent snapshot.\
    \ Gap i separates positions i and i + 1.\n// The widest node owning a gap in [l,\
    \ r - 1) is the LCA of the endpoint\n// leaves. First and last ties identify the\
    \ two outermost children touched.\nclass CommonIntervalIndex {\n    int _n;\n\
    \    std::vector<std::pair<int, int>> _bounds;\n    m1une::ds::LinearRMQ<int>\
    \ _first, _last;\n\n   public:\n    explicit CommonIntervalIndex(const CommonIntervalDecompositionTree&\
    \ tree)\n        : _n(int(tree.leaf.size())), _bounds(_n ? _n - 1 : 0) {\n   \
    \     std::vector<int> score(_bounds.size());\n        for (const auto& node :\
    \ tree.nodes) {\n            const auto& ch = node.children;\n            for\
    \ (int i = 1; i < int(ch.size()); ++i) {\n                const auto& a = tree.nodes[ch[i\
    \ - 1]];\n                const auto& b = tree.nodes[ch[i]];\n               \
    \ const int gap = a.r - 1;\n                score[gap] = node.l - node.r;\n  \
    \              _bounds[gap] = node.is_linear() ? std::pair{a.l, b.r} : std::pair{node.l,\
    \ node.r};\n            }\n        }\n        _first = m1une::ds::LinearRMQ<int>(score);\n\
    \        std::reverse(score.begin(), score.end());\n        _last = m1une::ds::LinearRMQ<int>(std::move(score));\n\
    \    }\n\n    int size() const { return _n; }\n\n    std::pair<int, int> min_common_interval(int\
    \ l, int r) const {\n        assert(0 <= l && l < r && r <= _n);\n        if (r\
    \ == l + 1) return {l, r};\n        const int a = _first.argmin(l, r - 1);\n \
    \       const int b = _n - 2 - _last.argmin(_n - r, _n - 1 - l);\n        return\
    \ {_bounds[a].first, _bounds[b].second};\n    }\n\n    bool is_common_interval(int\
    \ l, int r) const {\n        assert(0 <= l && l <= r && r <= _n);\n        return\
    \ l < r && min_common_interval(l, r) == std::pair{l, r};\n    }\n};\n\n}  // namespace\
    \ m1une::tree\n\n\n"
  code: "#ifndef M1UNE_TREE_COMMON_INTERVAL_DECOMPOSITION_TREE_HPP\n#define M1UNE_TREE_COMMON_INTERVAL_DECOMPOSITION_TREE_HPP\
    \ 1\n\n#include <algorithm>\n#include <cassert>\n#include <utility>\n#include\
    \ <vector>\n\n#include \"../../ds/range_query/linear_rmq.hpp\"\n\nnamespace m1une::tree\
    \ {\n\n// Strong intervals of a permutation, ordered by inclusion.\nstruct CommonIntervalDecompositionTree\
    \ {\n    enum class Kind { Leaf, Increasing, Decreasing, Prime };\n\n    struct\
    \ Node {\n        int l, r;    // Positions [l, r).\n        int lo, hi;  // Values\
    \ [lo, hi).\n        Kind kind;\n        int parent = -1;\n        std::vector<int>\
    \ children = {};\n\n        bool is_linear() const { return kind != Kind::Prime;\
    \ }\n    };\n\n    int root = -1;\n    std::vector<Node> nodes;\n    std::vector<int>\
    \ leaf;\n\n    CommonIntervalDecompositionTree() = default;\n    explicit CommonIntervalDecompositionTree(const\
    \ std::vector<int>& p) {\n        build(p);\n    }\n\n    int size() const { return\
    \ int(nodes.size()); }\n    bool empty() const { return nodes.empty(); }\n\n \
    \   long long count_common_intervals() const {\n        long long total = 0;\n\
    \        for (const auto& node : nodes) {\n            const long long k = node.children.size();\n\
    \            total += k && node.is_linear() ? k * (k - 1) / 2 : 1;\n        }\n\
    \        return total;\n    }\n\n    // Emit an interval at its smallest enclosing\
    \ strong node.\n    template <class F>\n    void for_each_common_interval(F f)\
    \ const {\n        for (const auto& node : nodes) {\n            const auto& children\
    \ = node.children;\n            if (children.empty() || !node.is_linear()) {\n\
    \                f(node.l, node.r);\n                continue;\n            }\n\
    \            const int k = int(children.size());\n            for (int i = 0;\
    \ i < k; ++i) {\n                for (int j = i + 1; j < k; ++j) {\n         \
    \           f(nodes[children[i]].l, nodes[children[j]].r);\n                }\n\
    \            }\n        }\n    }\n\n    void build(const std::vector<int>& p)\
    \ {\n        assert(p.size() <= (1u << 29));\n        const int n = int(p.size());\n\
    \        root = -1;\n        nodes.clear();\n        leaf.resize(n);\n       \
    \ if (n == 0) return;\n        nodes.reserve(2 * n - 1);\n        std::vector<int>\
    \ inverse(n, -1);\n        for (int i = 0; i < n; ++i) {\n            assert(0\
    \ <= p[i] && p[i] < n && inverse[p[i]] == -1);\n            inverse[p[i]] = i;\n\
    \        }\n        ds::LinearRMQ<int> first_pos(inverse);\n        for (int&\
    \ x : inverse) x = -x;\n        ds::LinearRMQ<int> last_pos(std::move(inverse));\n\
    \n        // Crossing a gap between two adjacent values forces every value\n \
    \       // between them to occur inside the interval. Their union over the\n \
    \       // gaps is exactly the value span of the interval.\n        struct Candidate\
    \ {\n            int start;\n            int required;  // Rightmost position\
    \ forced up to the next start.\n        };\n        std::vector<Candidate> candidates;\n\
    \        std::vector<int> forest;\n        for (int i = 0; i < n; ++i) {\n   \
    \         if (i) {\n                auto [lo, hi] = std::minmax(p[i - 1], p[i]);\n\
    \                int first = first_pos.prod(lo, hi + 1);\n                int\
    \ required = -last_pos.prod(lo, hi + 1);\n                // A start after first\
    \ can never work again. Carry its\n                // pending right boundary into\
    \ the preceding group.\n                while (!candidates.empty() && candidates.back().start\
    \ > first) {\n                    required = std::max(required, candidates.back().required);\n\
    \                    candidates.pop_back();\n                }\n             \
    \   assert(!candidates.empty());\n                auto& top = candidates.back();\n\
    \                top.required = std::max(top.required, required);\n          \
    \  }\n            int cur = leaf[i] = size();\n            nodes.push_back({i,\
    \ i + 1, p[i], p[i] + 1, Kind::Leaf});\n            while (!forest.empty()) {\n\
    \                const int prev = forest.back();\n                Node& a = nodes[prev];\n\
    \                const Node& b = nodes[cur];\n                if (a.hi == b.lo\
    \ || b.hi == a.lo) {\n                    // Flatten consecutive joins of the\
    \ same direction.\n                    const Kind kind = a.hi == b.lo ? Kind::Increasing\
    \ : Kind::Decreasing;\n                    forest.pop_back();\n              \
    \      const int lo = std::min(a.lo, b.lo), hi = std::max(a.hi, b.hi);\n     \
    \               if (a.kind == kind) {\n                        a.r = b.r;\n  \
    \                      a.lo = lo;\n                        a.hi = hi;\n      \
    \                  a.children.push_back(cur);\n                        nodes[cur].parent\
    \ = prev;\n                        cur = prev;\n                    } else {\n\
    \                        const int id = size();\n                        nodes.push_back({a.l,\
    \ b.r, lo, hi, kind, -1, {prev, cur}});\n                        nodes[prev].parent\
    \ = nodes[cur].parent = id;\n                        cur = id;\n             \
    \       }\n                    continue;\n                }\n\n              \
    \  // The shortest longer common suffix must take whole blocks.\n            \
    \    // A cut inside a block would give a shorter common suffix.\n           \
    \     // Starts swallowed by a completed block have no pending\n             \
    \   // requirements. If the latest start needs a future point,\n             \
    \   // every earlier start needs that point as well.\n                while (!candidates.empty()\
    \ && candidates.back().start >= b.l) {\n                    candidates.pop_back();\n\
    \                }\n                if (candidates.empty() || candidates.back().required\
    \ > i) break;\n                const int l = candidates.back().start;\n      \
    \          int first = int(forest.size());\n                int lo = b.lo, hi\
    \ = b.hi;\n                while (first > 0 && nodes[forest[first - 1]].l >= l)\
    \ {\n                    const auto& child = nodes[forest[--first]];\n       \
    \             lo = std::min(lo, child.lo);\n                    hi = std::max(hi,\
    \ child.hi);\n                }\n                assert(first < int(forest.size())\
    \ && nodes[forest[first]].l == l);\n                const int id = size();\n \
    \               nodes.push_back({l, i + 1, lo, hi, Kind::Prime});\n          \
    \      auto& children = nodes[id].children;\n                children.reserve(forest.size()\
    \ - first + 1);\n                children.insert(children.end(), forest.begin()\
    \ + first, forest.end());\n                children.push_back(cur);\n        \
    \        for (int x : children) nodes[x].parent = id;\n                forest.resize(first);\n\
    \                cur = id;\n            }\n            int start = nodes[cur].l;\n\
    \            while (!candidates.empty() && candidates.back().start >= start) {\n\
    \                candidates.pop_back();\n            }\n            candidates.push_back({start,\
    \ i});\n            forest.push_back(cur);\n        }\n        assert(forest.size()\
    \ == 1);\n        root = forest.front();\n    }\n};\n\n// Independent snapshot.\
    \ Gap i separates positions i and i + 1.\n// The widest node owning a gap in [l,\
    \ r - 1) is the LCA of the endpoint\n// leaves. First and last ties identify the\
    \ two outermost children touched.\nclass CommonIntervalIndex {\n    int _n;\n\
    \    std::vector<std::pair<int, int>> _bounds;\n    m1une::ds::LinearRMQ<int>\
    \ _first, _last;\n\n   public:\n    explicit CommonIntervalIndex(const CommonIntervalDecompositionTree&\
    \ tree)\n        : _n(int(tree.leaf.size())), _bounds(_n ? _n - 1 : 0) {\n   \
    \     std::vector<int> score(_bounds.size());\n        for (const auto& node :\
    \ tree.nodes) {\n            const auto& ch = node.children;\n            for\
    \ (int i = 1; i < int(ch.size()); ++i) {\n                const auto& a = tree.nodes[ch[i\
    \ - 1]];\n                const auto& b = tree.nodes[ch[i]];\n               \
    \ const int gap = a.r - 1;\n                score[gap] = node.l - node.r;\n  \
    \              _bounds[gap] = node.is_linear() ? std::pair{a.l, b.r} : std::pair{node.l,\
    \ node.r};\n            }\n        }\n        _first = m1une::ds::LinearRMQ<int>(score);\n\
    \        std::reverse(score.begin(), score.end());\n        _last = m1une::ds::LinearRMQ<int>(std::move(score));\n\
    \    }\n\n    int size() const { return _n; }\n\n    std::pair<int, int> min_common_interval(int\
    \ l, int r) const {\n        assert(0 <= l && l < r && r <= _n);\n        if (r\
    \ == l + 1) return {l, r};\n        const int a = _first.argmin(l, r - 1);\n \
    \       const int b = _n - 2 - _last.argmin(_n - r, _n - 1 - l);\n        return\
    \ {_bounds[a].first, _bounds[b].second};\n    }\n\n    bool is_common_interval(int\
    \ l, int r) const {\n        assert(0 <= l && l <= r && r <= _n);\n        return\
    \ l < r && min_common_interval(l, r) == std::pair{l, r};\n    }\n};\n\n}  // namespace\
    \ m1une::tree\n\n#endif  // M1UNE_TREE_COMMON_INTERVAL_DECOMPOSITION_TREE_HPP\n"
  dependsOn:
  - ds/range_query/linear_rmq.hpp
  isVerificationFile: false
  path: graph/tree/common_interval_decomposition_tree.hpp
  requiredBy:
  - graph/tree/all.hpp
  - graph/all.hpp
  timestamp: '2026-12-25 01:10:31+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/graph/range_edge_graph.test.cpp
  - verify/graph/tree/tree_algorithms.test.cpp
  - verify/graph/tree/common_interval_decomposition_tree.test.cpp
  - verify/graph/graph_algorithms.test.cpp
documentation_of: graph/tree/common_interval_decomposition_tree.hpp
layout: document
title: Common Interval Decomposition Tree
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
