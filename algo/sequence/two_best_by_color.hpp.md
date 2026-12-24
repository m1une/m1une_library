---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: algo/all.hpp
    title: Algorithms All
  - icon: ':warning:'
    path: algo/sequence/all.hpp
    title: Sequence Algorithms All
  - icon: ':heavy_check_mark:'
    path: graph/all.hpp
    title: Graph All
  - icon: ':heavy_check_mark:'
    path: graph/colored_dijkstra.hpp
    title: Multi-source Dijkstra by source color
  - icon: ':heavy_check_mark:'
    path: graph/directed.hpp
    title: Directed Graph Algorithms
  - icon: ':heavy_check_mark:'
    path: graph/shortest_path.hpp
    title: Shortest Path
  - icon: ':heavy_check_mark:'
    path: graph/undirected.hpp
    title: Undirected Graph Algorithms
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/graph/graph_algorithms.test.cpp
    title: verify/graph/graph_algorithms.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/range_edge_graph.test.cpp
    title: verify/graph/range_edge_graph.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/shortest_path.test.cpp
    title: verify/graph/shortest_path.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 1 \"algo/sequence/two_best_by_color.hpp\"\n\n\n\n#include <functional>\n\
    #include <optional>\n#include <utility>\n\nnamespace m1une::algo {\n\ntemplate\
    \ <class T, class Compare = std::less<T>>\nclass TwoBestByColor {\n   public:\n\
    \    struct Entry {\n        int color;\n        T value;\n    };\n\n   private:\n\
    \    [[no_unique_address]] Compare better;\n    std::optional<Entry> first, other;\n\
    \n   public:\n    TwoBestByColor() = default;\n    explicit TwoBestByColor(Compare\
    \ compare) : better(std::move(compare)) {}\n\n    bool offer(int color, const\
    \ T& value) {\n        if (!first || color == first->color) {\n            if\
    \ (first && !better(value, first->value)) return false;\n            first = Entry{color,\
    \ value};\n            return true;\n        }\n        if (other && !better(value,\
    \ other->value)) return false;\n        other = Entry{color, value};\n       \
    \ if (better(other->value, first->value)) std::swap(first, other);\n        return\
    \ true;\n    }\n\n    void merge(const TwoBestByColor& rhs) {\n        if (rhs.first)\
    \ offer(rhs.first->color, rhs.first->value);\n        if (rhs.other) offer(rhs.other->color,\
    \ rhs.other->value);\n    }\n\n    std::optional<Entry> best() const { return\
    \ first; }\n    std::optional<Entry> second() const { return other; }\n    std::optional<Entry>\
    \ excluding(int color) const {\n        return first && first->color == color\
    \ ? other : first;\n    }\n};\n\n}  // namespace m1une::algo\n\n\n"
  code: "#ifndef M1UNE_ALGO_SEQUENCE_TWO_BEST_BY_COLOR_HPP\n#define M1UNE_ALGO_SEQUENCE_TWO_BEST_BY_COLOR_HPP\
    \ 1\n\n#include <functional>\n#include <optional>\n#include <utility>\n\nnamespace\
    \ m1une::algo {\n\ntemplate <class T, class Compare = std::less<T>>\nclass TwoBestByColor\
    \ {\n   public:\n    struct Entry {\n        int color;\n        T value;\n  \
    \  };\n\n   private:\n    [[no_unique_address]] Compare better;\n    std::optional<Entry>\
    \ first, other;\n\n   public:\n    TwoBestByColor() = default;\n    explicit TwoBestByColor(Compare\
    \ compare) : better(std::move(compare)) {}\n\n    bool offer(int color, const\
    \ T& value) {\n        if (!first || color == first->color) {\n            if\
    \ (first && !better(value, first->value)) return false;\n            first = Entry{color,\
    \ value};\n            return true;\n        }\n        if (other && !better(value,\
    \ other->value)) return false;\n        other = Entry{color, value};\n       \
    \ if (better(other->value, first->value)) std::swap(first, other);\n        return\
    \ true;\n    }\n\n    void merge(const TwoBestByColor& rhs) {\n        if (rhs.first)\
    \ offer(rhs.first->color, rhs.first->value);\n        if (rhs.other) offer(rhs.other->color,\
    \ rhs.other->value);\n    }\n\n    std::optional<Entry> best() const { return\
    \ first; }\n    std::optional<Entry> second() const { return other; }\n    std::optional<Entry>\
    \ excluding(int color) const {\n        return first && first->color == color\
    \ ? other : first;\n    }\n};\n\n}  // namespace m1une::algo\n\n#endif  // M1UNE_ALGO_SEQUENCE_TWO_BEST_BY_COLOR_HPP\n"
  dependsOn: []
  isVerificationFile: false
  path: algo/sequence/two_best_by_color.hpp
  requiredBy:
  - algo/all.hpp
  - algo/sequence/all.hpp
  - graph/undirected.hpp
  - graph/shortest_path.hpp
  - graph/all.hpp
  - graph/colored_dijkstra.hpp
  - graph/directed.hpp
  timestamp: '2026-12-24 15:15:53+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/graph/range_edge_graph.test.cpp
  - verify/graph/graph_algorithms.test.cpp
  - verify/graph/shortest_path.test.cpp
documentation_of: algo/sequence/two_best_by_color.hpp
layout: document
title: Two best candidates of distinct colors
---

## Overview

Maintain the best candidate after excluding any one integer color. For example, in a DP where neighboring choices must have different labels, collect the current layer with `offer` and look up each transition with `excluding`.

`TwoBestByColor<T, Compare = std::less<T>>` keeps minima by default. Use `std::greater<T>` for maxima. `T` must be copyable and swappable with a strict weak ordering. `Entry` stores `int color` and `T value`. Ties may choose any color. All operations use constant space and assume constant-time value operations. Offers accumulate candidates and cannot withdraw a previous offer.

## Methods

| Signature | Behavior | Time |
| --- | --- | --- |
| `TwoBestByColor()` | Empty with a default comparator. | $O(1)$ |
| `explicit TwoBestByColor(Compare compare)` | Empty with a supplied comparator. | $O(1)$ |
| `bool offer(int color, const T& value)` | Incorporate one candidate and report whether the retained entries changed. | $O(1)$ |
| `void merge(const TwoBestByColor& rhs)` | Incorporate all candidates represented by `rhs` under the same ordering. | $O(1)$ |
| `std::optional<Entry> best() const` | Best entry, or empty if none. | $O(1)$ |
| `std::optional<Entry> second() const` | Best entry of a color different from the best, or empty. | $O(1)$ |
| `std::optional<Entry> excluding(int color) const` | Best eligible entry, or empty if none. | $O(1)$ |

## Example

<!-- verify-run -->
```cpp
#include "algo/sequence/two_best_by_color.hpp"
#include <cassert>
int main() {
    m1une::algo::TwoBestByColor<int, std::greater<int>> dp;
    dp.offer(4, 10);
    dp.offer(4, 9);
    assert(!dp.excluding(4));
    dp.offer(7, 6);
    assert(dp.excluding(4)->value == 6);
    assert(dp.excluding(0)->value == 10);
}
```
