---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: algo/sequence/mex.hpp
    title: Mex
  _extendedRequiredBy:
  - icon: ':heavy_check_mark:'
    path: game/all.hpp
    title: Game Library
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/game/game_algorithms.test.cpp
    title: verify/game/game_algorithms.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/game/memoized_grundy.test.cpp
    title: verify/game/memoized_grundy.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/game/split_grundy.test.cpp
    title: verify/game/split_grundy.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 1 \"game/grundy.hpp\"\n\n\n\n#include <bit>\n#include <cassert>\n\
    #include <cstdint>\n#include <initializer_list>\n#include <map>\n#include <queue>\n\
    #include <utility>\n#include <vector>\n\n#line 1 \"algo/sequence/mex.hpp\"\n\n\
    \n\n#line 6 \"algo/sequence/mex.hpp\"\n#include <limits>\n#include <type_traits>\n\
    #line 9 \"algo/sequence/mex.hpp\"\n\nnamespace m1une {\nnamespace algo {\n\n//\
    \ Returns the smallest nonnegative integer absent from values.\ntemplate <class\
    \ T>\nint mex(const std::vector<T>& values) {\n    static_assert(\n        std::is_integral_v<T>\
    \ && sizeof(T) <= sizeof(std::uintmax_t),\n        \"mex requires standard integral\
    \ values\"\n    );\n    assert(values.size() <= static_cast<std::size_t>(std::numeric_limits<int>::max()));\n\
    \    const int n = int(values.size());\n    std::vector<unsigned char> present(n,\
    \ 0);\n    for (T value : values) {\n        if constexpr (std::is_signed_v<T>)\
    \ {\n            if (value < 0) continue;\n        }\n        if (static_cast<std::uintmax_t>(value)\
    \ < static_cast<std::uintmax_t>(n)) {\n            present[int(value)] = 1;\n\
    \        }\n    }\n    int answer = 0;\n    while (answer < n && present[answer])\
    \ ++answer;\n    return answer;\n}\n\n}  // namespace algo\n}  // namespace m1une\n\
    \n\n#line 14 \"game/grundy.hpp\"\n\nnamespace m1une {\nnamespace game {\n\n//\
    \ graph[v] contains the states reachable from v in one move.\n// The graph must\
    \ be a DAG.\ntemplate <typename Graph>\nstd::vector<int> grundy_numbers(const\
    \ Graph& graph) {\n    const int size = int(graph.size());\n    std::vector<int>\
    \ indegree(size);\n    for (int vertex = 0; vertex < size; ++vertex) {\n     \
    \   for (int next : graph[vertex]) {\n            assert(0 <= next && next < size);\n\
    \            indegree[next]++;\n        }\n    }\n\n    std::queue<int> queue;\n\
    \    for (int vertex = 0; vertex < size; ++vertex) {\n        if (indegree[vertex]\
    \ == 0) queue.push(vertex);\n    }\n    std::vector<int> order;\n    order.reserve(size);\n\
    \    while (!queue.empty()) {\n        const int vertex = queue.front();\n   \
    \     queue.pop();\n        order.push_back(vertex);\n        for (int next :\
    \ graph[vertex]) {\n            if (--indegree[next] == 0) queue.push(next);\n\
    \        }\n    }\n    assert(int(order.size()) == size);\n\n    std::vector<int>\
    \ grundy(size);\n    std::vector<int> seen(size + 1, -1);\n    for (int position\
    \ = size - 1; position >= 0; --position) {\n        const int vertex = order[position];\n\
    \        for (int next : graph[vertex]) {\n            const int value = grundy[next];\n\
    \            if (value <= size) seen[value] = vertex;\n        }\n        while\
    \ (grundy[vertex] <= size && seen[grundy[vertex]] == vertex) {\n            grundy[vertex]++;\n\
    \        }\n    }\n    return grundy;\n}\n\n// Generate moves on demand for a\
    \ finite acyclic game with ordered states.\ntemplate <class State, class Generate>\n\
    class MemoizedGrundy {\n    Generate _generate;\n    std::map<State, int> _table;\n\
    \n    // Each active state has its own mex. Copies of add share that state.\n\
    \    struct Add {\n        MemoizedGrundy& game;\n        std::uint64_t& seen;\n\
    \        std::vector<int>& large;\n\n        void mark(int value) const {\n  \
    \          if (value < 64) seen |= std::uint64_t(1) << value;\n            else\
    \ large.push_back(value - 64);\n        }\n\n        void operator()(const State&\
    \ next) const {\n            mark(game(next));\n        }\n\n        // One move\
    \ leaves independent games. Explicit State parameters let\n        // callers\
    \ use braced positions such as add({l, i}, {j, k}, {m, r}).\n        void operator()(const\
    \ State& a, const State& b) const {\n            mark(game(a) ^ game(b));\n  \
    \      }\n\n        void operator()(const State& a, const State& b, const State&\
    \ c) const {\n            mark(game(a) ^ game(b) ^ game(c));\n        }\n\n  \
    \      template <class... Rest>\n        void operator()(const State& a, const\
    \ State& b, const State& c,\n                        const State& d, const Rest&...\
    \ rest) const {\n            mark(game(a) ^ game(b) ^ game(c) ^ (game(d) ^ ...\
    \ ^ game(rest)));\n        }\n\n        template <class Range = std::initializer_list<State>>\n\
    \        void sum(Range&& states) const {\n            int value = 0;\n      \
    \      for (const auto& state : states) value ^= game(state);\n            mark(value);\n\
    \        }\n    };\n\n   public:\n    explicit MemoizedGrundy(Generate generate)\
    \ : _generate(std::move(generate)) {}\n\n    int operator()(const State& state)\
    \ {\n        // Map entries stay valid while recursive calls insert more states.\n\
    \        auto [it, inserted] = _table.try_emplace(state, -1);\n        if (!inserted)\
    \ {\n            assert(it->second >= 0 && \"cyclic Grundy transition\");\n  \
    \          return it->second;\n        }\n        std::uint64_t seen = 0;\n  \
    \      std::vector<int> large;\n        _generate(it->first, Add{*this, seen,\
    \ large});\n        int value = std::countr_one(seen);\n        if (value == 64)\
    \ value += m1une::algo::mex(large);\n        it->second = value;\n        return\
    \ value;\n    }\n\n    const std::map<State, int>& table() const {\n        return\
    \ _table;\n    }\n};\n\ntemplate <class State, class Generate>\nMemoizedGrundy<State,\
    \ Generate> make_grundy(Generate generate) {\n    return MemoizedGrundy<State,\
    \ Generate>(std::move(generate));\n}\n\n}  // namespace game\n}  // namespace\
    \ m1une\n\n\n"
  code: "#ifndef M1UNE_GAME_GRUNDY_HPP\n#define M1UNE_GAME_GRUNDY_HPP 1\n\n#include\
    \ <bit>\n#include <cassert>\n#include <cstdint>\n#include <initializer_list>\n\
    #include <map>\n#include <queue>\n#include <utility>\n#include <vector>\n\n#include\
    \ \"../algo/sequence/mex.hpp\"\n\nnamespace m1une {\nnamespace game {\n\n// graph[v]\
    \ contains the states reachable from v in one move.\n// The graph must be a DAG.\n\
    template <typename Graph>\nstd::vector<int> grundy_numbers(const Graph& graph)\
    \ {\n    const int size = int(graph.size());\n    std::vector<int> indegree(size);\n\
    \    for (int vertex = 0; vertex < size; ++vertex) {\n        for (int next :\
    \ graph[vertex]) {\n            assert(0 <= next && next < size);\n          \
    \  indegree[next]++;\n        }\n    }\n\n    std::queue<int> queue;\n    for\
    \ (int vertex = 0; vertex < size; ++vertex) {\n        if (indegree[vertex] ==\
    \ 0) queue.push(vertex);\n    }\n    std::vector<int> order;\n    order.reserve(size);\n\
    \    while (!queue.empty()) {\n        const int vertex = queue.front();\n   \
    \     queue.pop();\n        order.push_back(vertex);\n        for (int next :\
    \ graph[vertex]) {\n            if (--indegree[next] == 0) queue.push(next);\n\
    \        }\n    }\n    assert(int(order.size()) == size);\n\n    std::vector<int>\
    \ grundy(size);\n    std::vector<int> seen(size + 1, -1);\n    for (int position\
    \ = size - 1; position >= 0; --position) {\n        const int vertex = order[position];\n\
    \        for (int next : graph[vertex]) {\n            const int value = grundy[next];\n\
    \            if (value <= size) seen[value] = vertex;\n        }\n        while\
    \ (grundy[vertex] <= size && seen[grundy[vertex]] == vertex) {\n            grundy[vertex]++;\n\
    \        }\n    }\n    return grundy;\n}\n\n// Generate moves on demand for a\
    \ finite acyclic game with ordered states.\ntemplate <class State, class Generate>\n\
    class MemoizedGrundy {\n    Generate _generate;\n    std::map<State, int> _table;\n\
    \n    // Each active state has its own mex. Copies of add share that state.\n\
    \    struct Add {\n        MemoizedGrundy& game;\n        std::uint64_t& seen;\n\
    \        std::vector<int>& large;\n\n        void mark(int value) const {\n  \
    \          if (value < 64) seen |= std::uint64_t(1) << value;\n            else\
    \ large.push_back(value - 64);\n        }\n\n        void operator()(const State&\
    \ next) const {\n            mark(game(next));\n        }\n\n        // One move\
    \ leaves independent games. Explicit State parameters let\n        // callers\
    \ use braced positions such as add({l, i}, {j, k}, {m, r}).\n        void operator()(const\
    \ State& a, const State& b) const {\n            mark(game(a) ^ game(b));\n  \
    \      }\n\n        void operator()(const State& a, const State& b, const State&\
    \ c) const {\n            mark(game(a) ^ game(b) ^ game(c));\n        }\n\n  \
    \      template <class... Rest>\n        void operator()(const State& a, const\
    \ State& b, const State& c,\n                        const State& d, const Rest&...\
    \ rest) const {\n            mark(game(a) ^ game(b) ^ game(c) ^ (game(d) ^ ...\
    \ ^ game(rest)));\n        }\n\n        template <class Range = std::initializer_list<State>>\n\
    \        void sum(Range&& states) const {\n            int value = 0;\n      \
    \      for (const auto& state : states) value ^= game(state);\n            mark(value);\n\
    \        }\n    };\n\n   public:\n    explicit MemoizedGrundy(Generate generate)\
    \ : _generate(std::move(generate)) {}\n\n    int operator()(const State& state)\
    \ {\n        // Map entries stay valid while recursive calls insert more states.\n\
    \        auto [it, inserted] = _table.try_emplace(state, -1);\n        if (!inserted)\
    \ {\n            assert(it->second >= 0 && \"cyclic Grundy transition\");\n  \
    \          return it->second;\n        }\n        std::uint64_t seen = 0;\n  \
    \      std::vector<int> large;\n        _generate(it->first, Add{*this, seen,\
    \ large});\n        int value = std::countr_one(seen);\n        if (value == 64)\
    \ value += m1une::algo::mex(large);\n        it->second = value;\n        return\
    \ value;\n    }\n\n    const std::map<State, int>& table() const {\n        return\
    \ _table;\n    }\n};\n\ntemplate <class State, class Generate>\nMemoizedGrundy<State,\
    \ Generate> make_grundy(Generate generate) {\n    return MemoizedGrundy<State,\
    \ Generate>(std::move(generate));\n}\n\n}  // namespace game\n}  // namespace\
    \ m1une\n\n#endif  // M1UNE_GAME_GRUNDY_HPP\n"
  dependsOn:
  - algo/sequence/mex.hpp
  isVerificationFile: false
  path: game/grundy.hpp
  requiredBy:
  - game/all.hpp
  timestamp: '2026-12-24 23:21:54+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/game/split_grundy.test.cpp
  - verify/game/memoized_grundy.test.cpp
  - verify/game/game_algorithms.test.cpp
documentation_of: game/grundy.hpp
layout: document
title: Grundy Numbers
---

## Overview

Use `make_grundy<State>` to explore a game directly from a position such as a
tuple, vector, or interval. If you already have a DAG with integer vertex IDs,
`grundy_numbers(graph)` computes the entire table in linear time.

Both APIs are in `m1une::game` and assume a finite acyclic impartial game under
normal play. A terminal position has value zero. Every other position has the
smallest nonnegative value missing from the options available in one move.
Independent games combine by xor. The player to move wins exactly when the
combined value is nonzero.

## Exploring a game from a position

Pass a generator `generate(state, add)` to `make_grundy<State>`. Call
`add(next)` for each legal move. A state with no calls to `add` is terminal.
Duplicate moves are harmless. The solver caches only states it visits and
reuses their values across calls.

For example, decrease one entry of a nondecreasing sequence while keeping it
nondecreasing. Starting at the maximum position lets you inspect all 5,005
legal positions without indexing a six-dimensional array.

<!-- verify-run -->
```cpp
#include "game/grundy.hpp"
#include <array>
#include <cassert>

int main() {
    using State = std::array<int, 6>;
    auto g = m1une::game::make_grundy<State>([](State a, auto add) {
        for (int i = 0; i < 6; ++i) {
            int lower = i == 0 ? 0 : a[i - 1];
            for (int x = lower; x < a[i]; ++x) {
                auto b = a;
                b[i] = x;
                add(b);
            }
        }
    });

    g({9, 9, 9, 9, 9, 9});
    assert(g.table().size() == 5005);
    for (const auto& [a, value] : g.table()) {
        int guess = (a[1] - a[0]) ^ (a[3] - a[2]) ^ (a[5] - a[4]);
        assert(value == guess);
    }
}
```

## Moves that split a game

Each call contributes **one option** to the mex. For independent games left
by a single move, the value of that option is the xor of their Grundy numbers.

| Generator call | Value of the option |
| --- | --- |
| `add(a)` | `g(a)` |
| `add(a, b)` | `g(a) ^ g(b)` |
| `add(a, b, c)` | `g(a) ^ g(b) ^ g(c)` |
| `add(a, b, c, d, ...)` | Xor over all arguments |
| `add.sum(states)` | Xor over a range of states, including repeated states |
| `add.sum({})` | Zero, for a legal move that ends the game |

Calling `add(a)` and `add(b)` separately gives the player two alternative
moves. A position with no legal moves makes no calls and has value zero.
If a position has exactly one move and it ends the game, its value is one.

For example, suppose you can split a heap into any number of equal, nonempty
heaps. The three-way split below uses separate arguments. All other splits
use a vector whose length depends on the move.

<!-- verify-run -->
```cpp
#include "game/grundy.hpp"
#include <cassert>
#include <vector>

int main() {
    auto g = m1une::game::make_grundy<int>([](int n, auto add) {
        for (int k = 2; k <= n; ++k) {
            if (n % k != 0) continue;
            int size = n / k;
            if (k == 3) {
                add(size, size, size);
            } else {
                std::vector<int> parts(k, size);
                add.sum(parts);
            }
        }
    });
    assert(g(1) == 0);
    assert(g(6) == 2);
}
```

The first four arguments to `add` accept braced states directly. For more
arguments, use typed values such as `Interval{l, r}` from the fifth argument
onward, or pass the whole range to `add.sum`. The range is read once during
the call and is never stored.

### Interval example

In this example a move removes an allowed subinterval `[i,j)` of `[l,r)`.
The two remaining intervals can then be played independently.

<!-- verify-run -->
```cpp
#include "game/grundy.hpp"
#include <cassert>
#include <utility>
#include <vector>

int main() {
    using Interval = std::pair<int, int>;
    std::vector<Interval> moves = {Interval{0, 1}, Interval{1, 2}, Interval{0, 2}};
    auto g = m1une::game::make_grundy<Interval>([&](auto state, auto add) {
        auto [l, r] = state;
        for (auto [i, j] : moves) {
            if (l <= i && j <= r) add({l, i}, {j, r});
        }
    });
    assert(g({0, 2}) == 2);
    assert(g({1, 1}) == 0);
}
```

## Memoized API

`State` must be copyable and ordered by `std::less<State>` with a strict weak
ordering. Equivalent keys must describe the same game. The solver owns the
generator. Keep any captured references valid and the rules fixed for the
lifetime of the solver. Use `add` only during its generator call.

| Function signature | Description | Complexity |
| --- | --- | --- |
| `template<class State, class Generate> MemoizedGrundy<State, Generate> make_grundy(Generate generate)` | Creates a solver with an empty table. | $O(1)$ plus storing the generator |
| `explicit MemoizedGrundy(Generate generate)` | Constructs the solver directly. | $O(1)$ plus storing the generator |
| `int operator()(const State& state)` | Returns the value, computing and caching missing states. | $O(\log(V+2))$ for a cache hit, total bound below |
| `const std::map<State, int>& table() const` | Returns a read-only reference to the table in key order. Later queries extend the same table. | $O(1)$ |

Each move with $k$ components performs $k$ state lookups and $O(k+1)$
additional work. Neither form of `add` builds a list of components internally.
For $Q$ queries visiting $V$ distinct states, let $M$ be the number of moves
and $C$ the total number of components across those moves. The solver takes
$O((Q+C)\log(V+2)+M)$ time plus the generator's own work.
This assumes constant-time state copies and comparisons. Account for the
length of strings or vectors when evaluating those costs. The table stores
$V$ keys and values. Each active call uses a 64-bit mask for values 0 through
63 and buffers one integer per larger option until its mex is known.

The solver uses recursion with stack depth up to the longest chain of
dependencies. A transition to a state still being evaluated triggers a debug
assertion. Prefer the iterative DAG API for very deep games.

## Explicit DAG

| Function signature | Description | Complexity |
| --- | --- | --- |
| `template<class Graph>`<br>`std::vector<int> grundy_numbers(const Graph& graph)` | Returns one Grundy number per state. `graph[v]` lists states reachable from `v`. | $O(V + E)$ time, $O(V)$ extra space |

States and edges are zero-based. Every endpoint must be in `[0, V)`, and the
graph must be acyclic; both conditions are asserted in debug builds. Parallel
edges are allowed and do not affect the result.

### Example

```cpp
#include "game/grundy.hpp"
#include <iostream>
#include <vector>

int main() {
    std::vector<std::vector<int>> moves(4);
    moves[0] = {1, 2};
    moves[1] = {3};
    moves[2] = {3};

    auto grundy = m1une::game::grundy_numbers(moves);
    std::cout << grundy[0] << '\n';  // 0
}
```
