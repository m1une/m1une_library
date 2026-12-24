---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: algo/offline/cdq_divide_and_conquer.hpp
    title: CDQ Divide And Conquer
  - icon: ':heavy_check_mark:'
    path: algo/offline/mo.hpp
    title: Mo's Algorithm
  - icon: ':heavy_check_mark:'
    path: algo/offline/mo_with_updates.hpp
    title: Mo's Algorithm with Updates
  - icon: ':heavy_check_mark:'
    path: algo/offline/parallel_binary_search.hpp
    title: Parallel Binary Search
  - icon: ':heavy_check_mark:'
    path: algo/offline/stride_additions.hpp
    title: Offline Stride Additions
  _extendedRequiredBy:
  - icon: ':warning:'
    path: algo/all.hpp
    title: Algorithms All
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 1 \"algo/offline/all.hpp\"\n\n\n\n#line 1 \"algo/offline/cdq_divide_and_conquer.hpp\"\
    \n\n\n\n#include <cassert>\n\nnamespace m1une {\nnamespace algo {\n\ntemplate\
    \ <class SolveCross>\nvoid cdq_divide_and_conquer(int left, int right, SolveCross\
    \ solve_cross) {\n    assert(left <= right);\n\n    auto dfs = [&](auto& self,\
    \ int l, int r) -> void {\n        if (r - l <= 1) return;\n        const int\
    \ middle = l + (r - l) / 2;\n        self(self, l, middle);\n        self(self,\
    \ middle, r);\n        solve_cross(l, middle, r);\n    };\n    dfs(dfs, left,\
    \ right);\n}\n\ntemplate <class SolveCross>\nvoid cdq_divide_and_conquer(int n,\
    \ SolveCross solve_cross) {\n    assert(0 <= n);\n    cdq_divide_and_conquer(0,\
    \ n, solve_cross);\n}\n\n}  // namespace algo\n}  // namespace m1une\n\n\n#line\
    \ 1 \"algo/offline/mo.hpp\"\n\n\n\n#include <algorithm>\n#line 6 \"algo/offline/mo.hpp\"\
    \n#include <cmath>\n#include <numeric>\n#include <vector>\n\nnamespace m1une {\n\
    namespace algo {\n\n// Offline Mo's algorithm for half-open array ranges.\nstruct\
    \ Mo {\n    struct Query {\n        int left;\n        int right;\n        int\
    \ id;\n    };\n\n   private:\n    int _n;\n    std::vector<Query> _queries;\n\n\
    \   public:\n    Mo() : _n(0) {}\n\n    explicit Mo(int n) : _n(n) {\n       \
    \ assert(0 <= n);\n    }\n\n    int size() const {\n        return _n;\n    }\n\
    \n    int query_count() const {\n        return int(_queries.size());\n    }\n\
    \n    bool empty() const {\n        return _queries.empty();\n    }\n\n    const\
    \ std::vector<Query>& queries() const {\n        return _queries;\n    }\n\n \
    \   void reserve(int query_capacity) {\n        assert(0 <= query_capacity);\n\
    \        _queries.reserve(query_capacity);\n    }\n\n    void clear() {\n    \
    \    _queries.clear();\n    }\n\n    // Adds [left, right) and returns its insertion-order\
    \ ID.\n    int add_query(int left, int right) {\n        assert(0 <= left && left\
    \ <= right && right <= _n);\n        int id = query_count();\n        _queries.push_back(Query{left,\
    \ right, id});\n        return id;\n    }\n\n    // Returns query IDs in Mo order.\
    \ A non-positive block size selects one\n    // automatically.\n    std::vector<int>\
    \ order(int block_size = 0) const {\n        int query_size = query_count();\n\
    \        std::vector<int> result(query_size);\n        std::iota(result.begin(),\
    \ result.end(), 0);\n        if (query_size == 0) return result;\n\n        if\
    \ (block_size <= 0) {\n            block_size = std::max(1, int(_n / std::sqrt(static_cast<double>(query_size))));\n\
    \        }\n\n        std::sort(result.begin(), result.end(), [&](int first, int\
    \ second) {\n            const Query& a = _queries[first];\n            const\
    \ Query& b = _queries[second];\n            int first_block = a.left / block_size;\n\
    \            int second_block = b.left / block_size;\n            if (first_block\
    \ != second_block) {\n                return first_block < second_block;\n   \
    \         }\n            if (first_block & 1) return a.right > b.right;\n    \
    \        return a.right < b.right;\n        });\n        return result;\n    }\n\
    \n    // Maintains [left, right). Each movement callback receives the array index\n\
    \    // being inserted or erased. `answer(query_id)` stores or reports a result.\n\
    \    template <class AddLeft, class AddRight, class RemoveLeft, class RemoveRight,\
    \ class Answer>\n    void run(AddLeft add_left, AddRight add_right, RemoveLeft\
    \ remove_left, RemoveRight remove_right, Answer answer,\n             int block_size\
    \ = 0) const {\n        int left = 0;\n        int right = 0;\n        for (int\
    \ query_index : order(block_size)) {\n            const Query& query = _queries[query_index];\n\
    \            while (query.left < left) add_left(--left);\n            while (right\
    \ < query.right) add_right(right++);\n            while (left < query.left) remove_left(left++);\n\
    \            while (query.right < right) remove_right(--right);\n            answer(query.id);\n\
    \        }\n    }\n\n    // Convenience overload for statistics whose update is\
    \ independent of\n    // which side moves.\n    template <class Add, class Remove,\
    \ class Answer>\n    void run(Add add, Remove remove, Answer answer, int block_size\
    \ = 0) const {\n        run(add, add, remove, remove, answer, block_size);\n \
    \   }\n};\n\n}  // namespace algo\n}  // namespace m1une\n\n\n#line 1 \"algo/offline/mo_with_updates.hpp\"\
    \n\n\n\n#line 7 \"algo/offline/mo_with_updates.hpp\"\n#include <cstddef>\n#include\
    \ <limits>\n#line 10 \"algo/offline/mo_with_updates.hpp\"\n\nnamespace m1une {\n\
    namespace algo {\n\n// Offline Mo ordering in (left, right, update time). Array\
    \ values and the\n// before/after values of each point update are owned by the\
    \ caller.\nstruct MoWithUpdates {\n    struct Query {\n        int left;\n   \
    \     int right;\n        int time;\n        int id;\n    };\n\n   private:\n\
    \    int _n;\n    int _update_count = 0;\n    std::vector<Query> _queries;\n\n\
    \   public:\n    MoWithUpdates() : _n(0) {}\n\n    explicit MoWithUpdates(int\
    \ n) : _n(n) { assert(0 <= n); }\n\n    int size() const { return _n; }\n\n  \
    \  int query_count() const { return int(_queries.size()); }\n\n    int update_count()\
    \ const { return _update_count; }\n\n    bool empty() const { return _queries.empty();\
    \ }\n\n    const std::vector<Query>& queries() const { return _queries; }\n\n\
    \    void reserve(int query_capacity) {\n        assert(0 <= query_capacity);\n\
    \        _queries.reserve(query_capacity);\n    }\n\n    void clear() {\n    \
    \    _queries.clear();\n        _update_count = 0;\n    }\n\n    // Registers\
    \ one update and returns its zero-based ID. Time t means that\n    // updates\
    \ [0, t) have been applied, including any no-op assignments.\n    int add_update()\
    \ {\n        assert(_update_count < std::numeric_limits<int>::max());\n      \
    \  return _update_count++;\n    }\n\n    int add_query(int left, int right) {\
    \ return add_query(left, right, _update_count); }\n\n    // Historical times are\
    \ allowed, but the updates must already be registered.\n    int add_query(int\
    \ left, int right, int time) {\n        assert(0 <= left && left <= right && right\
    \ <= _n);\n        assert(0 <= time && time <= _update_count);\n        assert(_queries.size()\
    \ < std::size_t(std::numeric_limits<int>::max()));\n        const int id = query_count();\n\
    \        _queries.push_back(Query{left, right, time, id});\n        return id;\n\
    \    }\n\n    std::vector<int> order(int block_size = 0) const {\n        const\
    \ int q = query_count();\n        if (q == 0) return {};\n        auto times =\
    \ std::minmax_element(_queries.begin(), _queries.end(),\n            [](const\
    \ Query& a, const Query& b) { return a.time < b.time; });\n        const int time_span\
    \ = times.second->time - times.first->time;\n        if (block_size <= 0) {\n\
    \            const double n = _n;\n            const double static_size = n /\
    \ std::sqrt(double(q));\n            const double dynamic_size = std::cbrt(n *\
    \ n * double(time_span) / double(q));\n            const double estimate = std::max(static_size,\
    \ dynamic_size);\n            block_size = int(std::clamp(estimate, 1.0, double(std::max(1,\
    \ _n))));\n        }\n\n        struct Entry {\n            int left_block;\n\
    \            int right_block;\n            int time;\n            int id;\n  \
    \      };\n        std::vector<Entry> entries;\n        entries.reserve(q);\n\
    \        for (const Query& query : _queries) {\n            entries.push_back(Entry{\n\
    \                query.left / block_size, query.right / block_size, query.time,\
    \ query.id});\n        }\n        std::sort(entries.begin(), entries.end(), [&](const\
    \ Entry& a, const Entry& b) {\n            if (a.left_block != b.left_block) return\
    \ a.left_block < b.left_block;\n            const bool reverse_right = (a.left_block\
    \ & 1) != 0;\n            if (time_span != 0) {\n                if (a.right_block\
    \ != b.right_block) {\n                    return reverse_right ? a.right_block\
    \ > b.right_block : a.right_block < b.right_block;\n                }\n      \
    \          if (a.time != b.time) {\n                    return ((a.left_block\
    \ ^ a.right_block) & 1) ? a.time > b.time : a.time < b.time;\n               \
    \ }\n            }\n            const int a_right = _queries[a.id].right;\n  \
    \          const int b_right = _queries[b.id].right;\n            if (a_right\
    \ != b_right) return reverse_right ? a_right > b_right : a_right < b_right;\n\
    \            return a.id < b.id;\n        });\n        std::vector<int> result;\n\
    \        result.reserve(q);\n        for (const Entry& entry : entries) result.push_back(entry.id);\n\
    \        return result;\n    }\n\n    // apply(id, left, right) moves time id\
    \ -> id + 1; undo(id, left, right)\n    // reverses that update. Both must update\
    \ the array even outside the active\n    // range, and must repair the maintained\
    \ answer when necessary inside it.\n    template <class AddLeft, class AddRight,\
    \ class RemoveLeft, class RemoveRight,\n              class Apply, class Undo,\
    \ class Answer>\n    void run(AddLeft add_left, AddRight add_right, RemoveLeft\
    \ remove_left, RemoveRight remove_right,\n             Apply apply, Undo undo,\
    \ Answer answer, int block_size = 0) const {\n        int left = 0;\n        int\
    \ right = 0;\n        int time = 0;\n        for (int query_index : order(block_size))\
    \ {\n            const Query& query = _queries[query_index];\n            while\
    \ (time < query.time) {\n                apply(time, left, right);\n         \
    \       ++time;\n            }\n            while (query.time < time) {\n    \
    \            --time;\n                undo(time, left, right);\n            }\n\
    \            while (query.left < left) add_left(--left);\n            while (right\
    \ < query.right) add_right(right++);\n            while (left < query.left) remove_left(left++);\n\
    \            while (query.right < right) remove_right(--right);\n            answer(query.id);\n\
    \        }\n    }\n\n    template <class Add, class Remove, class Apply, class\
    \ Undo, class Answer>\n    void run(Add add, Remove remove, Apply apply, Undo\
    \ undo, Answer answer,\n             int block_size = 0) const {\n        run(add,\
    \ add, remove, remove, apply, undo, answer, block_size);\n    }\n};\n\n}  // namespace\
    \ algo\n}  // namespace m1une\n\n\n#line 1 \"algo/offline/parallel_binary_search.hpp\"\
    \n\n\n\n#line 9 \"algo/offline/parallel_binary_search.hpp\"\n\nnamespace m1une\
    \ {\nnamespace algo {\n\ntemplate <class Apply, class Check, class Reset>\nstd::vector<int>\
    \ parallel_binary_search(\n    int query_count,\n    int event_count,\n    Apply\
    \ apply,\n    Check check,\n    Reset reset\n) {\n    assert(0 <= query_count);\n\
    \    assert(0 <= event_count && event_count < std::numeric_limits<int>::max());\n\
    \    if (query_count == 0) return {};\n\n    std::vector<int> low(query_count,\
    \ -1);\n    std::vector<int> high(query_count, event_count + 1);\n    std::vector<int>\
    \ head(event_count + 1, -1), next(query_count);\n\n    while (true) {\n      \
    \  int last = -1;\n        // Link in reverse so checks at the same prefix keep\
    \ query order.\n        for (int query = query_count - 1; query >= 0; --query)\
    \ {\n            if (low[query] + 1 == high[query]) continue;\n            const\
    \ int middle = std::midpoint(low[query], high[query]);\n            next[query]\
    \ = head[middle];\n            head[middle] = query;\n            last = std::max(last,\
    \ middle);\n        }\n        if (last < 0) break;\n\n        reset();\n    \
    \    for (int middle = 0; middle <= last; ++middle) {\n            if (middle\
    \ > 0) apply(middle - 1);\n            for (int query = head[middle]; query !=\
    \ -1; query = next[query]) {\n                if (check(query)) high[query] =\
    \ middle;\n                else low[query] = middle;\n            }\n        \
    \    head[middle] = -1;\n        }\n    }\n\n    return high;\n}\n\n}  // namespace\
    \ algo\n}  // namespace m1une\n\n\n#line 1 \"algo/offline/stride_additions.hpp\"\
    \n\n\n\n#line 8 \"algo/offline/stride_additions.hpp\"\n#include <type_traits>\n\
    #line 10 \"algo/offline/stride_additions.hpp\"\n\nnamespace m1une::algo {\n\n\
    template <class T>\nstruct StrideAddition {\n    int left, right, step;\n    T\
    \ value;\n};\n\n// Add value at left, left + step, ... strictly before right.\n\
    template <class T>\nstd::vector<T> stride_additions(int n, const std::vector<StrideAddition<T>>&\
    \ updates) {\n    assert(n >= 0 && updates.size() <= std::size_t(std::numeric_limits<int>::max()));\n\
    \    int limit = std::min(n, int(std::ceil(std::sqrt(updates.size()))));\n   \
    \ std::vector<std::vector<int>> groups(limit + 1);\n    std::vector<long long>\
    \ visits(limit + 1);\n    // A cancellation can negate the minimum signed value.\
    \ Accumulate modulo\n    // the word size for built-in integers, including at\
    \ the last update.\n    using Cell = typename std::conditional_t<std::is_integral_v<T>\
    \ && std::is_signed_v<T>,\n                                              std::make_unsigned<T>,\
    \ std::type_identity<T>>::type;\n    std::vector<T> result(n);\n    std::vector<Cell>\
    \ diff;\n    auto direct = [&](const StrideAddition<T>& u) {\n        for (long\
    \ long i = u.left; i < u.right; i += u.step) result[i] += Cell(u.value);\n   \
    \ };\n    for (int i = 0; i < int(updates.size()); ++i) {\n        const auto&\
    \ u = updates[i];\n        assert(0 <= u.left && u.left <= u.right && u.right\
    \ <= n && u.step > 0);\n        if (u.left == u.right) continue;\n        if (u.step\
    \ > limit) {\n            direct(u);\n        } else {\n            groups[u.step].push_back(i);\n\
    \            visits[u.step] += 1 + (u.right - u.left - 1) / u.step;\n        }\n\
    \    }\n    for (int d = 1; d <= limit; ++d) {\n        if (visits[d] <= n) {\n\
    \            for (int i : groups[d]) direct(updates[i]);\n            continue;\n\
    \        }\n        diff.assign(n, Cell{});\n        for (int i : groups[d]) {\n\
    \            const auto& u = updates[i];\n            diff[u.left] += u.value;\n\
    \            // Cancel at the first index in this progression outside the range.\n\
    \            long long stop = u.left + (1LL + (u.right - u.left - 1) / d) * d;\n\
    \            if (stop < n) diff[stop] -= u.value;\n        }\n        for (int\
    \ i = 0; i < d; ++i) result[i] += diff[i];\n        for (int i = d; i < n; ++i)\
    \ {\n            diff[i] += diff[i - d];\n            result[i] += diff[i];\n\
    \        }\n    }\n    return result;\n}\n\n}  // namespace m1une::algo\n\n\n\
    #line 9 \"algo/offline/all.hpp\"\n\n\n"
  code: '#ifndef M1UNE_ALGO_OFFLINE_ALL_HPP

    #define M1UNE_ALGO_OFFLINE_ALL_HPP 1


    #include "cdq_divide_and_conquer.hpp"

    #include "mo.hpp"

    #include "mo_with_updates.hpp"

    #include "parallel_binary_search.hpp"

    #include "stride_additions.hpp"


    #endif  // M1UNE_ALGO_OFFLINE_ALL_HPP

    '
  dependsOn:
  - algo/offline/cdq_divide_and_conquer.hpp
  - algo/offline/mo.hpp
  - algo/offline/mo_with_updates.hpp
  - algo/offline/parallel_binary_search.hpp
  - algo/offline/stride_additions.hpp
  isVerificationFile: false
  path: algo/offline/all.hpp
  requiredBy:
  - algo/all.hpp
  timestamp: '2026-12-24 23:54:53+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: algo/offline/all.hpp
layout: document
title: Offline Algorithms All
---

## Overview

`algo/offline/all.hpp` includes offline query-processing techniques. The public
namespace is `m1une::algo`.

## Included Headers

| Header | Contents |
| --- | --- |
| [`algo/offline/mo.hpp`](https://m1une.github.io/m1une_library/algo/offline/mo.hpp) | Mo's algorithm for reordering static range queries. |
| [`algo/offline/mo_with_updates.hpp`](https://m1une.github.io/m1une_library/algo/offline/mo_with_updates.hpp) | Mo's algorithm for range queries interleaved with point updates, including historical times and apply/undo callbacks. |
| [`algo/offline/parallel_binary_search.hpp`](https://m1une.github.io/m1une_library/algo/offline/parallel_binary_search.hpp) | Parallel binary search for batched monotone prefix decisions. |
| [`algo/offline/stride_additions.hpp`](https://m1une.github.io/m1une_library/algo/offline/stride_additions.hpp) | Apply a batch of additions at regularly spaced positions and return the final array. |
| [`algo/offline/cdq_divide_and_conquer.hpp`](https://m1une.github.io/m1une_library/algo/offline/cdq_divide_and_conquer.hpp) | Generic CDQ divide-and-conquer recursion helper. |
