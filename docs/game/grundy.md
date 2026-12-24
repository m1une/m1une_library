---
title: Grundy Numbers
documentation_of: ../../game/grundy.hpp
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
