---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: algo/sequence/mex.hpp
    title: Mex
  - icon: ':heavy_check_mark:'
    path: game/all.hpp
    title: Game Library
  - icon: ':heavy_check_mark:'
    path: game/green_hackenbush.hpp
    title: Green Hackenbush
  - icon: ':heavy_check_mark:'
    path: game/grundy.hpp
    title: Grundy Numbers
  - icon: ':heavy_check_mark:'
    path: game/minimax.hpp
    title: DAG Minimax
  - icon: ':heavy_check_mark:'
    path: game/nim.hpp
    title: Nim
  - icon: ':heavy_check_mark:'
    path: game/nim_product.hpp
    title: Nim Product
  - icon: ':heavy_check_mark:'
    path: game/partisan_game.hpp
    title: Partisan Game Outcomes
  - icon: ':heavy_check_mark:'
    path: game/retrograde_analysis.hpp
    title: Game Retrograde Analysis
  - icon: ':heavy_check_mark:'
    path: game/silver_dollar_game.hpp
    title: Silver Dollar Game
  - icon: ':heavy_check_mark:'
    path: game/subtraction_game.hpp
    title: Subtraction Game
  - icon: ':heavy_check_mark:'
    path: utilities/fast_io.hpp
    title: Fast IO
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/aplusb
    links:
    - https://judge.yosupo.jp/problem/aplusb
  bundledCode: "#line 1 \"verify/game/game_algorithms.test.cpp\"\n#define PROBLEM\
    \ \"https://judge.yosupo.jp/problem/aplusb\"\n\n#line 1 \"game/all.hpp\"\n\n\n\
    \n#line 1 \"game/green_hackenbush.hpp\"\n\n\n\n#include <cassert>\n#include <cstdint>\n\
    #include <vector>\n\nnamespace m1une {\nnamespace game {\n\n// Every vertex represents\
    \ one green edge. parent[v] == -1 attaches that edge\n// to the ground; otherwise\
    \ it attaches it above the edge parent[v].\ninline uint64_t green_hackenbush_grundy(const\
    \ std::vector<int>& parent) {\n    const int size = int(parent.size());\n    std::vector<std::vector<int>>\
    \ children(size);\n    std::vector<int> roots;\n    for (int edge = 0; edge <\
    \ size; ++edge) {\n        assert(-1 <= parent[edge] && parent[edge] < size);\n\
    \        assert(parent[edge] != edge);\n        if (parent[edge] == -1) {\n  \
    \          roots.push_back(edge);\n        } else {\n            children[parent[edge]].push_back(edge);\n\
    \        }\n    }\n\n    std::vector<int> order = roots;\n    order.reserve(size);\n\
    \    for (int position = 0; position < int(order.size()); ++position) {\n    \
    \    const int edge = order[position];\n        for (int child : children[edge])\
    \ order.push_back(child);\n    }\n    assert(int(order.size()) == size);\n\n \
    \   std::vector<uint64_t> branch(size);\n    for (int position = size - 1; position\
    \ >= 0; --position) {\n        const int edge = order[position];\n        uint64_t\
    \ children_grundy = 0;\n        for (int child : children[edge]) children_grundy\
    \ ^= branch[child];\n        branch[edge] = children_grundy + 1;\n    }\n\n  \
    \  uint64_t result = 0;\n    for (int root : roots) result ^= branch[root];\n\
    \    return result;\n}\n\ninline bool green_hackenbush_first_player_wins(\n  \
    \  const std::vector<int>& parent\n) {\n    return green_hackenbush_grundy(parent)\
    \ != 0;\n}\n\n}  // namespace game\n}  // namespace m1une\n\n\n#line 1 \"game/grundy.hpp\"\
    \n\n\n\n#include <bit>\n#line 7 \"game/grundy.hpp\"\n#include <initializer_list>\n\
    #include <map>\n#include <queue>\n#include <utility>\n#line 12 \"game/grundy.hpp\"\
    \n\n#line 1 \"algo/sequence/mex.hpp\"\n\n\n\n#line 6 \"algo/sequence/mex.hpp\"\
    \n#include <limits>\n#include <type_traits>\n#line 9 \"algo/sequence/mex.hpp\"\
    \n\nnamespace m1une {\nnamespace algo {\n\n// Returns the smallest nonnegative\
    \ integer absent from values.\ntemplate <class T>\nint mex(const std::vector<T>&\
    \ values) {\n    static_assert(\n        std::is_integral_v<T> && sizeof(T) <=\
    \ sizeof(std::uintmax_t),\n        \"mex requires standard integral values\"\n\
    \    );\n    assert(values.size() <= static_cast<std::size_t>(std::numeric_limits<int>::max()));\n\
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
    \ m1une\n\n\n#line 1 \"game/minimax.hpp\"\n\n\n\n#line 8 \"game/minimax.hpp\"\n\
    \nnamespace m1une {\nnamespace game {\n\ntemplate <typename T>\nstruct MinimaxResult\
    \ {\n    std::vector<T> value;\n    std::vector<int> move;\n};\n\ntemplate <typename\
    \ T>\nMinimaxResult<T> dag_minimax(\n    const std::vector<std::vector<int>>&\
    \ graph,\n    const std::vector<T>& terminal_value,\n    const std::vector<bool>&\
    \ maximize\n) {\n    const int size = int(graph.size());\n    assert(int(terminal_value.size())\
    \ == size);\n    assert(int(maximize.size()) == size);\n\n    std::vector<int>\
    \ indegree(size);\n    for (int vertex = 0; vertex < size; ++vertex) {\n     \
    \   for (int next : graph[vertex]) {\n            assert(0 <= next && next < size);\n\
    \            indegree[next]++;\n        }\n    }\n\n    std::queue<int> queue;\n\
    \    for (int vertex = 0; vertex < size; ++vertex) {\n        if (indegree[vertex]\
    \ == 0) queue.push(vertex);\n    }\n    std::vector<int> order;\n    order.reserve(size);\n\
    \    while (!queue.empty()) {\n        const int vertex = queue.front();\n   \
    \     queue.pop();\n        order.push_back(vertex);\n        for (int next :\
    \ graph[vertex]) {\n            if (--indegree[next] == 0) queue.push(next);\n\
    \        }\n    }\n    assert(int(order.size()) == size);\n\n    std::vector<T>\
    \ value = terminal_value;\n    std::vector<int> move(size, -1);\n    for (int\
    \ position = size - 1; position >= 0; --position) {\n        const int vertex\
    \ = order[position];\n        if (graph[vertex].empty()) {\n            value[vertex]\
    \ = terminal_value[vertex];\n            continue;\n        }\n\n        move[vertex]\
    \ = graph[vertex][0];\n        value[vertex] = value[move[vertex]];\n        for\
    \ (int next : graph[vertex]) {\n            const bool improves = maximize[vertex]\n\
    \                                      ? value[vertex] < value[next]\n       \
    \                               : value[next] < value[vertex];\n            if\
    \ (improves) {\n                value[vertex] = value[next];\n               \
    \ move[vertex] = next;\n            }\n        }\n    }\n    return {std::move(value),\
    \ std::move(move)};\n}\n\n}  // namespace game\n}  // namespace m1une\n\n\n#line\
    \ 1 \"game/nim.hpp\"\n\n\n\n#include <iterator>\n#include <optional>\n#line 8\
    \ \"game/nim.hpp\"\n\nnamespace m1une {\nnamespace game {\n\ntemplate <typename\
    \ T>\nstruct NimMove {\n    int heap;\n    T new_size;\n};\n\ntemplate <typename\
    \ Iterator>\nauto nim_sum(Iterator first, Iterator last) {\n    using T = typename\
    \ std::iterator_traits<Iterator>::value_type;\n    T result{};\n    while (first\
    \ != last) {\n        result ^= *first;\n        ++first;\n    }\n    return result;\n\
    }\n\ntemplate <typename Range>\nauto nim_sum(const Range& heaps) {\n    using\
    \ std::begin;\n    using std::end;\n    return nim_sum(begin(heaps), end(heaps));\n\
    }\n\ntemplate <typename Range>\nbool nim_first_player_wins(const Range& heaps)\
    \ {\n    return nim_sum(heaps) != 0;\n}\n\ntemplate <typename Range>\nauto nim_winning_move(const\
    \ Range& heaps) {\n    using std::begin;\n    using std::end;\n    using T = std::decay_t<decltype(*begin(heaps))>;\n\
    \n    const T sum = nim_sum(heaps);\n    if (sum == 0) return std::optional<NimMove<T>>{};\n\
    \    int index = 0;\n    for (\n        auto iterator = begin(heaps);\n      \
    \  iterator != end(heaps);\n        ++iterator, ++index\n    ) {\n        const\
    \ T new_size = *iterator ^ sum;\n        if (new_size < *iterator) return std::optional(NimMove<T>{index,\
    \ new_size});\n    }\n    return std::optional<NimMove<T>>{};\n}\n\ntemplate <typename\
    \ Range>\nbool misere_nim_first_player_wins(const Range& heaps) {\n    using std::begin;\n\
    \    using std::end;\n\n    auto first = begin(heaps);\n    const auto last =\
    \ end(heaps);\n    bool odd_nonzero_heaps = false;\n    bool has_large_heap =\
    \ false;\n    using T = typename std::iterator_traits<decltype(first)>::value_type;\n\
    \    T sum{};\n    for (; first != last; ++first) {\n        sum ^= *first;\n\
    \        if (*first != 0) {\n            odd_nonzero_heaps = !odd_nonzero_heaps;\n\
    \        }\n        if (*first > 1) has_large_heap = true;\n    }\n    return\
    \ has_large_heap ? sum != 0 : !odd_nonzero_heaps;\n}\n\ntemplate <typename Range>\n\
    auto misere_nim_winning_move(const Range& heaps) {\n    using std::begin;\n  \
    \  using std::end;\n    using T = std::decay_t<decltype(*begin(heaps))>;\n\n \
    \   T sum{};\n    int ones = 0;\n    int large_heaps = 0;\n    int only_large_heap\
    \ = -1;\n    int index = 0;\n    for (\n        auto iterator = begin(heaps);\n\
    \        iterator != end(heaps);\n        ++iterator, ++index\n    ) {\n     \
    \   sum ^= *iterator;\n        if (*iterator == 1) ones++;\n        if (*iterator\
    \ > 1) {\n            large_heaps++;\n            only_large_heap = index;\n \
    \       }\n    }\n\n    if (large_heaps == 0) {\n        if (ones == 0 || ones\
    \ % 2 == 1) return std::optional<NimMove<T>>{};\n        index = 0;\n        for\
    \ (\n            auto iterator = begin(heaps);\n            iterator != end(heaps);\n\
    \            ++iterator, ++index\n        ) {\n            if (*iterator == 1)\
    \ return std::optional(NimMove<T>{index, T(0)});\n        }\n    }\n    if (large_heaps\
    \ == 1) {\n        const T new_size = ones % 2 == 0 ? T(1) : T(0);\n        return\
    \ std::optional(NimMove<T>{only_large_heap, new_size});\n    }\n    if (sum ==\
    \ 0) return std::optional<NimMove<T>>{};\n\n    index = 0;\n    for (auto iterator\
    \ = begin(heaps); iterator != end(heaps); ++iterator, ++index) {\n        const\
    \ T new_size = *iterator ^ sum;\n        if (new_size < *iterator) return std::optional(NimMove<T>{index,\
    \ new_size});\n    }\n    return std::optional<NimMove<T>>{};\n}\n\n}  // namespace\
    \ game\n}  // namespace m1une\n\n\n#line 1 \"game/nim_product.hpp\"\n\n\n\n#include\
    \ <array>\n#line 8 \"game/nim_product.hpp\"\n\nnamespace m1une {\nnamespace game\
    \ {\nnamespace internal {\n\ninline uint64_t nim_product_small(uint64_t x, uint64_t\
    \ y) {\n    if (x < 2 || y < 2) return x * y;\n\n    int shift = 1;\n    const\
    \ uint64_t largest = x | y;\n    while ((uint64_t(1) << (shift * 2)) <= largest)\
    \ shift *= 2;\n    const uint64_t mask = (uint64_t(1) << shift) - 1;\n    const\
    \ uint64_t x_high = x >> shift;\n    const uint64_t x_low = x & mask;\n    const\
    \ uint64_t y_high = y >> shift;\n    const uint64_t y_low = y & mask;\n\n    const\
    \ uint64_t high_product = nim_product_small(x_high, y_high);\n    const uint64_t\
    \ low_product = nim_product_small(x_low, y_low);\n    const uint64_t mixed_product\
    \ =\n        nim_product_small(x_high ^ x_low, y_high ^ y_low);\n    return ((mixed_product\
    \ ^ low_product) << shift) ^ low_product\n           ^ nim_product_small(high_product,\
    \ uint64_t(1) << (shift - 1));\n}\n\ninline const std::array<uint8_t, 1 << 16>&\
    \ nim_product_8_table() {\n    static const auto table = [] {\n        std::array<uint8_t,\
    \ 1 << 16> result{};\n        for (int x = 0; x < 256; ++x) {\n            for\
    \ (int y = 0; y < 256; ++y) {\n                result[(x << 8) | y] = uint8_t(nim_product_small(x,\
    \ y));\n            }\n        }\n        return result;\n    }();\n    return\
    \ table;\n}\n\ninline uint64_t nim_product_8(uint64_t x, uint64_t y) {\n    return\
    \ nim_product_8_table()[(x << 8) | y];\n}\n\ntemplate <int Bits>\ninline uint64_t\
    \ nim_product_fixed(uint64_t x, uint64_t y) {\n    if constexpr (Bits == 8) {\n\
    \        return nim_product_8(x, y);\n    } else {\n        constexpr int shift\
    \ = Bits / 2;\n        constexpr uint64_t mask = (uint64_t(1) << shift) - 1;\n\
    \        const uint64_t x_high = x >> shift;\n        const uint64_t x_low = x\
    \ & mask;\n        const uint64_t y_high = y >> shift;\n        const uint64_t\
    \ y_low = y & mask;\n\n        const uint64_t high_product =\n            nim_product_fixed<shift>(x_high,\
    \ y_high);\n        const uint64_t low_product = nim_product_fixed<shift>(x_low,\
    \ y_low);\n        const uint64_t mixed_product = nim_product_fixed<shift>(\n\
    \            x_high ^ x_low,\n            y_high ^ y_low\n        );\n       \
    \ return ((mixed_product ^ low_product) << shift) ^ low_product\n            \
    \   ^ nim_product_fixed<shift>(\n                   high_product,\n          \
    \         uint64_t(1) << (shift - 1)\n               );\n    }\n}\n\n}  // namespace\
    \ internal\n\ninline uint64_t nim_product(uint64_t x, uint64_t y) {\n    return\
    \ internal::nim_product_fixed<64>(x, y);\n}\n\ninline uint64_t nim_power(uint64_t\
    \ base, uint64_t exponent) {\n    uint64_t result = 1;\n    while (exponent !=\
    \ 0) {\n        if (exponent & 1) result = nim_product(result, base);\n      \
    \  base = nim_product(base, base);\n        exponent >>= 1;\n    }\n    return\
    \ result;\n}\n\ninline uint64_t nim_inverse(uint64_t value) {\n    assert(value\
    \ != 0);\n    return nim_power(value, std::numeric_limits<uint64_t>::max() - 1);\n\
    }\n\ninline uint64_t nim_quotient(uint64_t numerator, uint64_t denominator) {\n\
    \    assert(denominator != 0);\n    return nim_product(numerator, nim_inverse(denominator));\n\
    }\n\n}  // namespace game\n}  // namespace m1une\n\n\n#line 1 \"game/partisan_game.hpp\"\
    \n\n\n\n#line 7 \"game/partisan_game.hpp\"\n\nnamespace m1une {\nnamespace game\
    \ {\n\nenum class PartisanOutcome { Left, Right, Next, Previous };\n\ninline std::vector<PartisanOutcome>\
    \ partisan_outcomes(\n    const std::vector<std::vector<int>>& left_moves,\n \
    \   const std::vector<std::vector<int>>& right_moves\n) {\n    const int size\
    \ = int(left_moves.size());\n    assert(int(right_moves.size()) == size);\n\n\
    \    std::vector<int> indegree(size);\n    for (int vertex = 0; vertex < size;\
    \ ++vertex) {\n        for (int next : left_moves[vertex]) {\n            assert(0\
    \ <= next && next < size);\n            indegree[next]++;\n        }\n       \
    \ for (int next : right_moves[vertex]) {\n            assert(0 <= next && next\
    \ < size);\n            indegree[next]++;\n        }\n    }\n\n    std::queue<int>\
    \ queue;\n    for (int vertex = 0; vertex < size; ++vertex) {\n        if (indegree[vertex]\
    \ == 0) queue.push(vertex);\n    }\n    std::vector<int> order;\n    order.reserve(size);\n\
    \    while (!queue.empty()) {\n        const int vertex = queue.front();\n   \
    \     queue.pop();\n        order.push_back(vertex);\n        for (int next :\
    \ left_moves[vertex]) {\n            if (--indegree[next] == 0) queue.push(next);\n\
    \        }\n        for (int next : right_moves[vertex]) {\n            if (--indegree[next]\
    \ == 0) queue.push(next);\n        }\n    }\n    assert(int(order.size()) == size);\n\
    \n    std::vector<bool> left_wins_moving(size);\n    std::vector<bool> left_wins_waiting(size);\n\
    \    std::vector<PartisanOutcome> outcome(size);\n    for (int position = size\
    \ - 1; position >= 0; --position) {\n        const int vertex = order[position];\n\
    \        for (int next : left_moves[vertex]) {\n            if (left_wins_waiting[next])\
    \ left_wins_moving[vertex] = true;\n        }\n        left_wins_waiting[vertex]\
    \ = true;\n        for (int next : right_moves[vertex]) {\n            if (!left_wins_moving[next])\
    \ left_wins_waiting[vertex] = false;\n        }\n\n        if (left_wins_moving[vertex]\
    \ && left_wins_waiting[vertex]) {\n            outcome[vertex] = PartisanOutcome::Left;\n\
    \        } else if (!left_wins_moving[vertex] && !left_wins_waiting[vertex]) {\n\
    \            outcome[vertex] = PartisanOutcome::Right;\n        } else if (left_wins_moving[vertex])\
    \ {\n            outcome[vertex] = PartisanOutcome::Next;\n        } else {\n\
    \            outcome[vertex] = PartisanOutcome::Previous;\n        }\n    }\n\
    \    return outcome;\n}\n\n}  // namespace game\n}  // namespace m1une\n\n\n#line\
    \ 1 \"game/retrograde_analysis.hpp\"\n\n\n\n#line 8 \"game/retrograde_analysis.hpp\"\
    \n\nnamespace m1une {\nnamespace game {\n\nenum class GameOutcome { Win, Lose,\
    \ Draw };\n\nstruct RetrogradeResult {\n    std::vector<GameOutcome> outcome;\n\
    \    std::vector<int> distance;\n    std::vector<int> move;\n};\n\n// graph[v]\
    \ contains the states reachable from v in one move.\ninline RetrogradeResult retrograde_analysis(\n\
    \    const std::vector<std::vector<int>>& graph\n) {\n    const int size = int(graph.size());\n\
    \    std::vector<std::vector<int>> reverse_graph(size);\n    std::vector<int>\
    \ remaining(size);\n    for (int vertex = 0; vertex < size; ++vertex) {\n    \
    \    remaining[vertex] = int(graph[vertex].size());\n        for (int next : graph[vertex])\
    \ {\n            assert(0 <= next && next < size);\n            reverse_graph[next].push_back(vertex);\n\
    \        }\n    }\n\n    std::vector<GameOutcome> outcome(size, GameOutcome::Draw);\n\
    \    std::vector<int> distance(size, -1);\n    std::vector<int> move(size, -1);\n\
    \    std::vector<int> longest_win_successor(size);\n    std::vector<int> longest_win_move(size,\
    \ -1);\n    std::vector<bool> decided(size);\n    std::queue<int> queue;\n   \
    \ for (int vertex = 0; vertex < size; ++vertex) {\n        if (remaining[vertex]\
    \ == 0) {\n            outcome[vertex] = GameOutcome::Lose;\n            distance[vertex]\
    \ = 0;\n            decided[vertex] = true;\n            queue.push(vertex);\n\
    \        }\n    }\n\n    while (!queue.empty()) {\n        const int vertex =\
    \ queue.front();\n        queue.pop();\n        for (int previous : reverse_graph[vertex])\
    \ {\n            if (decided[previous]) continue;\n            if (outcome[vertex]\
    \ == GameOutcome::Lose) {\n                outcome[previous] = GameOutcome::Win;\n\
    \                distance[previous] = distance[vertex] + 1;\n                move[previous]\
    \ = vertex;\n                decided[previous] = true;\n                queue.push(previous);\n\
    \            } else {\n                if (longest_win_move[previous] == -1\n\
    \                    || longest_win_successor[previous] < distance[vertex]) {\n\
    \                    longest_win_successor[previous] = distance[vertex];\n   \
    \                 longest_win_move[previous] = vertex;\n                }\n  \
    \              if (--remaining[previous] == 0) {\n                    outcome[previous]\
    \ = GameOutcome::Lose;\n                    distance[previous] = longest_win_successor[previous]\
    \ + 1;\n                    move[previous] = longest_win_move[previous];\n   \
    \                 decided[previous] = true;\n                    queue.push(previous);\n\
    \                }\n            }\n        }\n    }\n    for (int vertex = 0;\
    \ vertex < size; ++vertex) {\n        if (outcome[vertex] != GameOutcome::Draw)\
    \ continue;\n        for (int next : graph[vertex]) {\n            if (outcome[next]\
    \ == GameOutcome::Draw) {\n                move[vertex] = next;\n            \
    \    break;\n            }\n        }\n    }\n    return {std::move(outcome),\
    \ std::move(distance), std::move(move)};\n}\n\n}  // namespace game\n}  // namespace\
    \ m1une\n\n\n#line 1 \"game/silver_dollar_game.hpp\"\n\n\n\n#line 7 \"game/silver_dollar_game.hpp\"\
    \n\nnamespace m1une {\nnamespace game {\n\ntemplate <typename T>\nT silver_dollar_grundy(const\
    \ std::vector<T>& coins) {\n    for (int index = 0; index < int(coins.size());\
    \ ++index) {\n        if constexpr (std::is_signed_v<T>) assert(coins[index] >=\
    \ 0);\n        if (index != 0) assert(coins[index - 1] < coins[index]);\n    }\n\
    \n    T result{};\n    int index = int(coins.size()) % 2;\n    if (index == 1)\
    \ result ^= coins[0];\n    for (; index + 1 < int(coins.size()); index += 2) {\n\
    \        result ^= coins[index + 1] - coins[index] - 1;\n    }\n    return result;\n\
    }\n\ntemplate <typename T>\nbool silver_dollar_first_player_wins(const std::vector<T>&\
    \ coins) {\n    return silver_dollar_grundy(coins) != 0;\n}\n\n}  // namespace\
    \ game\n}  // namespace m1une\n\n\n#line 1 \"game/subtraction_game.hpp\"\n\n\n\
    \n#include <algorithm>\n#line 7 \"game/subtraction_game.hpp\"\n\nnamespace m1une\
    \ {\nnamespace game {\n\ninline std::vector<int> subtraction_game_grundy(\n  \
    \  int max_heap,\n    const std::vector<int>& moves\n) {\n    assert(max_heap\
    \ >= 0);\n    for (int move : moves) assert(move > 0);\n\n    std::vector<int>\
    \ grundy(max_heap + 1);\n    std::vector<int> seen(moves.size() + 1, -1);\n  \
    \  for (int heap = 1; heap <= max_heap; ++heap) {\n        for (int move : moves)\
    \ {\n            if (move > heap) continue;\n            const int value = grundy[heap\
    \ - move];\n            if (value < int(seen.size())) seen[value] = heap;\n  \
    \      }\n        while (\n            grundy[heap] < int(seen.size())\n     \
    \       && seen[grundy[heap]] == heap\n        ) {\n            grundy[heap]++;\n\
    \        }\n    }\n    return grundy;\n}\n\ninline int subtraction_game_nim_sum(\n\
    \    const std::vector<int>& heaps,\n    const std::vector<int>& moves\n) {\n\
    \    int max_heap = 0;\n    for (int heap : heaps) {\n        assert(heap >= 0);\n\
    \        max_heap = std::max(max_heap, heap);\n    }\n    const std::vector<int>\
    \ grundy = subtraction_game_grundy(max_heap, moves);\n    int result = 0;\n  \
    \  for (int heap : heaps) result ^= grundy[heap];\n    return result;\n}\n\ninline\
    \ bool subtraction_game_first_player_wins(\n    const std::vector<int>& heaps,\n\
    \    const std::vector<int>& moves\n) {\n    return subtraction_game_nim_sum(heaps,\
    \ moves) != 0;\n}\n\n}  // namespace game\n}  // namespace m1une\n\n\n#line 13\
    \ \"game/all.hpp\"\n\n\n#line 4 \"verify/game/game_algorithms.test.cpp\"\n\n#line\
    \ 1 \"utilities/fast_io.hpp\"\n\n\n\n#line 6 \"utilities/fast_io.hpp\"\n#include\
    \ <cerrno>\n#include <charconv>\n#include <cstddef>\n#include <cstdio>\n#include\
    \ <cstdlib>\n#line 12 \"utilities/fast_io.hpp\"\n#include <cstring>\n#line 14\
    \ \"utilities/fast_io.hpp\"\n#include <string>\n#include <sys/stat.h>\n#line 18\
    \ \"utilities/fast_io.hpp\"\n#include <unistd.h>\n#line 20 \"utilities/fast_io.hpp\"\
    \n\nnamespace m1une {\nnamespace utilities {\n\nstruct FastOutput;\n\nnamespace\
    \ internal {\n\n// Shared with the convenience helpers in template.hpp.\ninline\
    \ FastOutput* standard_output_instance = nullptr;\n\n// Detect std::begin(x),\
    \ std::end(x).\ntemplate <class T, class = void>\nstruct is_range : std::false_type\
    \ {};\n\ntemplate <class T>\nstruct is_range<T, std::void_t<\n    decltype(std::begin(std::declval<T&>())),\n\
    \    decltype(std::end(std::declval<T&>()))\n>> : std::true_type {};\n\ntemplate\
    \ <class T>\ninline constexpr bool is_range_v = is_range<T>::value;\n\ntemplate\
    \ <class T>\nusing range_reference_t = decltype(*std::begin(std::declval<T&>()));\n\
    \ntemplate <class T>\nusing range_value_t = std::remove_cv_t<std::remove_reference_t<range_reference_t<T>>>;\n\
    \ntemplate <class T, class = void>\nstruct range_stored_value {\n    using type\
    \ = range_value_t<T>;\n};\n\ntemplate <class T>\nstruct range_stored_value<T,\
    \ std::void_t<typename std::remove_cv_t<std::remove_reference_t<T>>::value_type>>\
    \ {\n    using type = typename std::remove_cv_t<std::remove_reference_t<T>>::value_type;\n\
    };\n\ntemplate <class T>\nusing range_stored_value_t = typename range_stored_value<T>::type;\n\
    \n// Treat strings and C strings as scalar output objects, not as ranges.\ntemplate\
    \ <class T>\nstruct is_char_array : std::false_type {};\n\ntemplate <class T,\
    \ std::size_t N>\nstruct is_char_array<T[N]>\n    : std::bool_constant<std::is_same_v<std::remove_cv_t<T>,\
    \ char>> {};\n\ntemplate <class T>\nstruct is_string_like\n    : std::bool_constant<\n\
    \          std::is_same_v<std::decay_t<T>, std::string>\n          || std::is_same_v<std::decay_t<T>,\
    \ const char*>\n          || std::is_same_v<std::decay_t<T>, char*>\n        \
    \  || is_char_array<std::remove_reference_t<T>>::value\n      > {};\n\ntemplate\
    \ <class T>\ninline constexpr bool is_string_like_v = is_string_like<T>::value;\n\
    \n// ModInt-like type: x.val() is printable, and x can be assigned from long long.\n\
    template <class T, class = void>\nstruct has_val_method : std::false_type {};\n\
    \ntemplate <class T>\nstruct has_val_method<T, std::void_t<decltype(std::declval<const\
    \ T&>().val())>>\n    : std::true_type {};\n\ntemplate <class T>\ninline constexpr\
    \ bool has_val_method_v = has_val_method<T>::value;\n\ntemplate <class T, class\
    \ = void>\nstruct has_static_mod_raw : std::false_type {};\n\ntemplate <class\
    \ T>\nstruct has_static_mod_raw<\n    T, std::void_t<decltype(T::mod()), decltype(T::raw(std::declval<uint32_t>()))>>\n\
    \    : std::true_type {};\n\ntemplate <class T>\ninline constexpr bool has_static_mod_raw_v\
    \ = has_static_mod_raw<T>::value;\n\n// libstdc++ before GCC 16 does not classify\
    \ __int128 as an integral type in\n// strict ISO modes such as -std=c++23. Keep\
    \ the fast-I/O interface independent\n// of that implementation detail.\ntemplate\
    \ <class T>\ninline constexpr bool is_integral_v =\n    std::is_integral_v<T>\n\
    \    || std::is_same_v<std::remove_cv_t<T>, __int128_t>\n    || std::is_same_v<std::remove_cv_t<T>,\
    \ __uint128_t>;\n\ntemplate <class T>\ninline constexpr bool is_signed_v =\n \
    \   std::is_signed_v<T>\n    || std::is_same_v<std::remove_cv_t<T>, __int128_t>;\n\
    \ntemplate <class T>\nstruct make_unsigned {\n    using type = std::make_unsigned_t<T>;\n\
    };\n\ntemplate <>\nstruct make_unsigned<__int128_t> {\n    using type = __uint128_t;\n\
    };\n\ntemplate <>\nstruct make_unsigned<__uint128_t> {\n    using type = __uint128_t;\n\
    };\n\ntemplate <class T>\nusing make_unsigned_t = typename make_unsigned<std::remove_cv_t<T>>::type;\n\
    \n}  // namespace internal\n\nstruct FastInput {\n    static constexpr int buffer_size\
    \ = 1 << 20;\n\n   private:\n    std::FILE* _stream;\n    char _buffer[buffer_size];\n\
    \    int _position;\n    int _length;\n    int _file_descriptor;\n    bool _streaming;\n\
    \n    bool refill() {\n        _position = 0;\n        if (_streaming) {\n   \
    \         ssize_t length;\n            do {\n                length = ::read(_file_descriptor,\
    \ _buffer, buffer_size);\n            } while (length < 0 && errno == EINTR);\n\
    \            if (length <= 0) {\n                _length = 0;\n              \
    \  return false;\n            }\n            _length = int(length);\n        }\
    \ else {\n            _length = int(std::fread(_buffer, 1, buffer_size, _stream));\n\
    \        }\n        return _length != 0;\n    }\n\n   public:\n    explicit FastInput(std::FILE*\
    \ stream = stdin)\n        : _stream(stream),\n          _position(0),\n     \
    \     _length(0),\n          _file_descriptor(::fileno(stream)),\n          _streaming([&]\
    \ {\n              struct stat status;\n              return _file_descriptor\
    \ >= 0\n                     && ::fstat(_file_descriptor, &status) == 0\n    \
    \                 && !S_ISREG(status.st_mode);\n          }()) {}\n\n    FastInput(const\
    \ FastInput&) = delete;\n    FastInput& operator=(const FastInput&) = delete;\n\
    \n    int read_char_raw() {\n        if (_position == _length && !refill()) return\
    \ EOF;\n        return static_cast<unsigned char>(_buffer[_position++]);\n   \
    \ }\n\n    bool skip_spaces() {\n        int c = read_char_raw();\n        while\
    \ (c != EOF && c <= ' ') c = read_char_raw();\n        if (c == EOF) return false;\n\
    \        --_position;\n        return true;\n    }\n\n    bool read(char& value)\
    \ {\n        if (!skip_spaces()) return false;\n        value = char(read_char_raw());\n\
    \        return true;\n    }\n\n    bool read(std::string& value) {\n        if\
    \ (!skip_spaces()) return false;\n        value.clear();\n        while (true)\
    \ {\n            const int begin = _position;\n            while (_position <\
    \ _length &&\n                   static_cast<unsigned char>(_buffer[_position])\
    \ > ' ') {\n                ++_position;\n            }\n            value.append(_buffer\
    \ + begin, _position - begin);\n            if (_position < _length) {\n     \
    \           ++_position;\n                return true;\n            }\n      \
    \      if (!refill()) return true;\n        }\n    }\n\n    bool read(bool& value)\
    \ {\n        int x;\n        if (!read(x)) return false;\n        value = x !=\
    \ 0;\n        return true;\n    }\n\n    template <class T>\n    std::enable_if_t<\n\
    \        internal::is_integral_v<T>\n            && !std::is_same_v<std::remove_cv_t<T>,\
    \ bool>\n            && !std::is_same_v<std::remove_cv_t<T>, char>,\n        bool\n\
    \    >\n    read(T& value) {\n        if (!skip_spaces()) return false;\n    \
    \    int c = read_char_raw();\n        const bool negative = c == '-';\n     \
    \   if (negative || c == '+') c = read_char_raw();\n\n        // Accumulate the\
    \ magnitude unsigned so the signed minimum fits too.\n        using U = internal::make_unsigned_t<T>;\n\
    \        U result = 0;\n        const bool has_digits = '0' <= c && c <= '9';\n\
    \        while ('0' <= c && c <= '9') {\n            const int first = c - '0';\n\
    \            if (_position < _length && '0' <= _buffer[_position] && _buffer[_position]\
    \ <= '9') {\n                const int second = _buffer[_position++] - '0';\n\
    \                result = result * 100 + (first * 10 + second);\n            }\
    \ else {\n                result = result * 10 + first;\n            }\n     \
    \       c = read_char_raw();\n        }\n        if (!has_digits || c > ' ') {\n\
    \            while (c > ' ') c = read_char_raw();\n            return false;\n\
    \        }\n        value = static_cast<T>(negative ? U(0) - result : result);\n\
    \        return true;\n    }\n\n    template <class T>\n    std::enable_if_t<std::is_floating_point_v<T>,\
    \ bool>\n    read(T& value) {\n        if (!skip_spaces()) return false;\n   \
    \     // Parse in place for ordinary tokens. Only a split token needs copying.\n\
    \        const int begin = _position;\n        while (_position < _length && static_cast<unsigned\
    \ char>(_buffer[_position]) > ' ') {\n            ++_position;\n        }\n  \
    \      std::string token;\n        const char* first = _buffer + begin;\n    \
    \    const char* last = _buffer + _position;\n        if (_position == _length)\
    \ {\n            _position = begin;\n            if (!read(token)) return false;\n\
    \            first = token.data();\n            last = first + token.size();\n\
    \        } else {\n            ++_position;\n        }\n        if (*first ==\
    \ '+') {\n            if (++first == last || *first == '-' || *first == '+') return\
    \ false;\n        }\n\n        T parsed;\n        if constexpr (requires { std::from_chars(first,\
    \ last, parsed, std::chars_format::general); }) {\n            const auto [end,\
    \ ec] = std::from_chars(first, last, parsed, std::chars_format::general);\n  \
    \          if (end != last || ec == std::errc::invalid_argument) return false;\n\
    \            if (ec == std::errc()) {\n                value = parsed;\n     \
    \           return true;\n            }\n        }\n        // Preserve signed\
    \ underflow and overflow on range errors. Some\n        // standard libraries\
    \ also lack floating-point from_chars overloads.\n        const std::string terminated(first,\
    \ last);\n        char* end;\n        if constexpr (std::is_same_v<T, float>)\
    \ parsed = std::strtof(terminated.c_str(), &end);\n        else if constexpr (std::is_same_v<T,\
    \ double>) parsed = std::strtod(terminated.c_str(), &end);\n        else parsed\
    \ = std::strtold(terminated.c_str(), &end);\n        if (end != terminated.data()\
    \ + terminated.size()) return false;\n        value = parsed;\n        return\
    \ true;\n    }\n\n    template <class T>\n    std::enable_if_t<\n        internal::has_val_method_v<T>\n\
    \            && !internal::is_integral_v<T>\n            && !internal::is_range_v<T>,\n\
    \        bool\n    >\n    read(T& value) {\n        long long x;\n        if (!read(x))\
    \ return false;\n        if constexpr (internal::has_static_mod_raw_v<T>) {\n\
    \            if (x >= 0 && uint64_t(x) < uint64_t(T::mod())) {\n             \
    \   value = T::raw(uint32_t(x));\n            } else {\n                value\
    \ = T(x);\n            }\n        } else {\n            value = T(x);\n      \
    \  }\n        return true;\n    }\n\n    template <class First, class Second>\n\
    \    bool read(std::pair<First, Second>& value) {\n        if (!read(value.first))\
    \ return false;\n        return read(value.second);\n    }\n\n    template <class\
    \ Range>\n    std::enable_if_t<\n        internal::is_range_v<Range>\n       \
    \     && !internal::is_string_like_v<Range>,\n        bool\n    >\n    read(Range&\
    \ range) {\n        using StoredValue = internal::range_stored_value_t<Range>;\n\
    \        constexpr bool nested = internal::is_range_v<StoredValue>\n         \
    \                       && !internal::is_string_like_v<StoredValue>;\n\n     \
    \   for (auto&& value : range) {\n            if constexpr (std::is_same_v<StoredValue,\
    \ bool> && !nested) {\n                bool x;\n                if (!read(x))\
    \ return false;\n                value = x;\n            } else {\n          \
    \      if (!read(value)) return false;\n            }\n        }\n        return\
    \ true;\n    }\n\n    template <class First, class Second, class... Rest>\n  \
    \  bool read(First& first, Second& second, Rest&... rest) {\n        if (!read(first))\
    \ return false;\n        return read(second, rest...);\n    }\n\n    template\
    \ <class T>\n    FastInput& operator>>(T& value) {\n        if (!read(value))\
    \ std::abort();\n        return *this;\n    }\n};\n\nstruct FastOutput {\n   \
    \ static constexpr int buffer_size = 1 << 20;\n\n   private:\n    inline static\
    \ const auto digit_quads = [] {\n        std::array<char, 40000> result{};\n \
    \       for (int i = 0; i < 10000; i++) {\n            int value = i;\n      \
    \      for (int j = 3; j >= 0; j--) {\n                result[4 * i + j] = char('0'\
    \ + value % 10);\n                value /= 10;\n            }\n        }\n   \
    \     return result;\n    }();\n\n    std::FILE* _stream;\n    char _buffer[buffer_size];\n\
    \    int _position;\n    int _precision;\n    std::chars_format _float_format;\n\
    \    char _range_separator;\n    std::string* _capture = nullptr;\n\n    template\
    \ <class T>\n    std::string format_cell(const T& value) {\n        std::string\
    \ result;\n        struct CaptureGuard {\n            std::string*& target;\n\
    \            std::string* previous;\n            ~CaptureGuard() { target = previous;\
    \ }\n        } guard{_capture, _capture};\n        _capture = &result;\n     \
    \   write(value);\n        return result;\n    }\n\n    template <class Matrix>\n\
    \    void write_aligned_matrix(const Matrix& matrix) {\n        std::vector<std::vector<std::string>>\
    \ rows;\n        std::vector<std::size_t> widths;\n        for (const auto& row\
    \ : matrix) {\n            auto& cells = rows.emplace_back();\n            std::size_t\
    \ column = 0;\n            for (const auto& value : row) {\n                cells.push_back(format_cell(value));\n\
    \                if (column == widths.size()) widths.push_back(0);\n         \
    \       widths[column] = std::max(widths[column], cells.back().size());\n    \
    \            ++column;\n            }\n        }\n        bool first = true;\n\
    \        for (const auto& row : rows) {\n            if (!first) write_char('\\\
    n');\n            first = false;\n            for (std::size_t column = 0; column\
    \ < row.size(); ++column) {\n                if (column != 0) write_char(_range_separator);\n\
    \                for (std::size_t padding = row[column].size();\n            \
    \         padding < widths[column]; ++padding) {\n                    write_char('\
    \ ');\n                }\n                write(row[column]);\n            }\n\
    \        }\n    }\n\n   public:\n    explicit FastOutput(std::FILE* stream = stdout)\n\
    \        : _stream(stream),\n          _position(0),\n          _precision(6),\n\
    \          _float_format(std::chars_format::general),\n          _range_separator('\
    \ ') {\n        if (_stream == stdout\n            && internal::standard_output_instance\
    \ == nullptr) {\n            internal::standard_output_instance = this;\n    \
    \    }\n    }\n\n    FastOutput(const FastOutput&) = delete;\n    FastOutput&\
    \ operator=(const FastOutput&) = delete;\n\n    ~FastOutput() {\n        flush();\n\
    \        if (internal::standard_output_instance == this) {\n            internal::standard_output_instance\
    \ = nullptr;\n        }\n    }\n\n    void flush() {\n        if (_position !=\
    \ 0) {\n            std::fwrite(_buffer, 1, _position, _stream);\n           \
    \ _position = 0;\n        }\n        std::fflush(_stream);\n    }\n\n    void\
    \ write_char(char c) {\n        if (_capture != nullptr) {\n            _capture->push_back(c);\n\
    \            return;\n        }\n        if (_position == buffer_size) flush();\n\
    \        _buffer[_position++] = c;\n    }\n\n    void write(const char* s) {\n\
    \        while (*s != '\\0') write_char(*s++);\n    }\n\n    void write(const\
    \ std::string& s) {\n        if (_capture != nullptr) {\n            _capture->append(s);\n\
    \            return;\n        }\n        std::size_t position = 0;\n        while\
    \ (position < s.size()) {\n            if (_position == buffer_size) flush();\n\
    \            const std::size_t copied =\n                std::min<std::size_t>(buffer_size\
    \ - _position, s.size() - position);\n            std::memcpy(_buffer + _position,\
    \ s.data() + position, copied);\n            _position += int(copied);\n     \
    \       position += copied;\n        }\n    }\n\n    void write(char c) {\n  \
    \      write_char(c);\n    }\n\n    void write(bool value) {\n        write_char(value\
    \ ? '1' : '0');\n    }\n\n    template <class T>\n    std::enable_if_t<std::is_floating_point_v<T>>\n\
    \    write(T value) {\n        char digits[128];\n        auto [end, error] =\
    \ std::to_chars(\n            digits,\n            digits + sizeof(digits),\n\
    \            value,\n            _float_format,\n            _precision\n    \
    \    );\n        if (error == std::errc::value_too_large) {\n            std::string\
    \ large(2 * sizeof(digits), '\\0');\n            for (;;) {\n                auto\
    \ [ptr, ec] = std::to_chars(large.data(), large.data() + large.size(),\n     \
    \                                          value, _float_format, _precision);\n\
    \                if (ec == std::errc()) {\n                    large.resize(ptr\
    \ - large.data());\n                    write(large);\n                    return;\n\
    \                }\n                if (ec != std::errc::value_too_large) std::abort();\n\
    \                large.resize(large.size() * 2);\n            }\n        }\n \
    \       if (error != std::errc()) std::abort();\n        for (const char* pointer\
    \ = digits; pointer != end; pointer++) {\n            write_char(*pointer);\n\
    \        }\n    }\n\n    template <class T>\n    std::enable_if_t<\n        internal::is_integral_v<T>\n\
    \            && !std::is_same_v<std::remove_cv_t<T>, bool>\n            && !std::is_same_v<std::remove_cv_t<T>,\
    \ char>\n    >\n    write(T value) {\n        using Raw = std::remove_cv_t<T>;\n\
    \        using Unsigned = internal::make_unsigned_t<Raw>;\n\n        Unsigned\
    \ magnitude;\n        if constexpr (internal::is_signed_v<Raw>) {\n          \
    \  if (value < 0) {\n                write_char('-');\n                magnitude\
    \ = Unsigned(0) - Unsigned(value);\n            } else {\n                magnitude\
    \ = Unsigned(value);\n            }\n        } else {\n            magnitude =\
    \ value;\n        }\n\n        if (magnitude == 0) {\n            write_char('0');\n\
    \            return;\n        }\n\n        unsigned chunks[16];\n        int count\
    \ = 0;\n        while (magnitude >= 10000) {\n            const Unsigned quotient\
    \ = magnitude / 10000;\n            chunks[count++] = unsigned(magnitude - quotient\
    \ * 10000);\n            magnitude = quotient;\n        }\n        if (_capture\
    \ == nullptr && _position > buffer_size - 64) flush();\n        char captured[64];\n\
    \        char* const begin = _capture != nullptr ? captured : _buffer + _position;\n\
    \        char* destination = begin;\n        const unsigned leading = unsigned(magnitude);\n\
    \        const char* first = digit_quads.data() + 4 * leading;\n        int skip\
    \ = leading < 10 ? 3 : leading < 100 ? 2 : leading < 1000 ? 1 : 0;\n        for\
    \ (; skip < 4; skip++) *destination++ = first[skip];\n        while (count--)\
    \ {\n            const char* digits = digit_quads.data() + 4 * chunks[count];\n\
    \            std::memcpy(destination, digits, 4);\n            destination +=\
    \ 4;\n        }\n        if (_capture != nullptr) {\n            _capture->append(begin,\
    \ destination - begin);\n        } else {\n            _position += int(destination\
    \ - begin);\n        }\n    }\n\n    template <class T>\n    std::enable_if_t<\n\
    \        internal::has_val_method_v<T>\n            && !internal::is_integral_v<T>\n\
    \            && !internal::is_range_v<T>\n    >\n    write(const T& value) {\n\
    \        write(value.val());\n    }\n\n    template <class First, class Second>\n\
    \    void write(const std::pair<First, Second>& value) {\n        write(value.first);\n\
    \        write_char(' ');\n        write(value.second);\n    }\n\n    template\
    \ <class Range>\n    std::enable_if_t<\n        internal::is_range_v<Range>\n\
    \            && !internal::is_string_like_v<Range>\n    >\n    write(const Range&\
    \ range) {\n        using StoredValue = internal::range_stored_value_t<const Range>;\n\
    \        constexpr bool nested = internal::is_range_v<StoredValue>\n         \
    \                       && !internal::is_string_like_v<StoredValue>;\n\n     \
    \   bool first = true;\n        for (const auto& value : range) {\n          \
    \  if (!first) write_char(nested ? '\\n' : _range_separator);\n            first\
    \ = false;\n            if constexpr (std::is_same_v<StoredValue, bool> && !nested)\
    \ {\n                write(static_cast<bool>(value));\n            } else {\n\
    \                write(value);\n            }\n        }\n    }\n\n    template\
    \ <class First, class... Rest>\n    void print(const First& first, const Rest&...\
    \ rest) {\n        write(first);\n        ((write_char(' '), write(rest)), ...);\n\
    \    }\n\n    void println() {\n        write_char('\\n');\n    }\n\n    void\
    \ set_precision(int precision) {\n        _precision = precision;\n    }\n\n \
    \   void set_fixed(int precision = 6) {\n        _float_format = std::chars_format::fixed;\n\
    \        _precision = precision;\n    }\n\n    void set_general(int precision\
    \ = 6) {\n        _float_format = std::chars_format::general;\n        _precision\
    \ = precision;\n    }\n\n    void set_range_separator(char separator) {\n    \
    \    _range_separator = separator;\n    }\n\n    template <class Matrix>\n   \
    \ void write_aligned(const Matrix& matrix) {\n        using Row = internal::range_stored_value_t<const\
    \ Matrix>;\n        using Cell = internal::range_stored_value_t<const Row>;\n\
    \        static_assert(internal::is_range_v<Row> && !internal::is_string_like_v<Row>,\n\
    \                      \"write_aligned requires a two-dimensional range\");\n\
    \        static_assert(!internal::is_range_v<Cell> || internal::is_string_like_v<Cell>,\n\
    \                      \"write_aligned requires scalar cells\");\n        write_aligned_matrix(matrix);\n\
    \    }\n\n    template <class Matrix>\n    void println_aligned(const Matrix&\
    \ matrix) {\n        write_aligned(matrix);\n        write_char('\\n');\n    }\n\
    \n    template <class... Args>\n    void println(const Args&... args) {\n    \
    \    print(args...);\n        write_char('\\n');\n    }\n\n    template <class\
    \ T>\n    FastOutput& operator<<(const T& value) {\n        write(value);\n  \
    \      return *this;\n    }\n};\n\n}  // namespace utilities\n}  // namespace\
    \ m1une\n\n\n#line 9 \"verify/game/game_algorithms.test.cpp\"\n#include <random>\n\
    #line 11 \"verify/game/game_algorithms.test.cpp\"\n\nnamespace {\n\nusing m1une::game::GameOutcome;\n\
    \nvoid test_nim() {\n    std::vector<int> empty;\n    assert(m1une::game::nim_sum(empty)\
    \ == 0);\n    assert(!m1une::game::nim_first_player_wins(empty));\n    assert(m1une::game::misere_nim_first_player_wins(empty));\n\
    \n    std::vector<int> ordinary = {1, 4, 5};\n    assert(m1une::game::nim_sum(ordinary)\
    \ == 0);\n    assert(!m1une::game::nim_first_player_wins(ordinary));\n\n    std::vector<int>\
    \ one_one = {1, 1};\n    std::vector<int> one_one_one = {1, 1, 1};\n    assert(m1une::game::misere_nim_first_player_wins(one_one));\n\
    \    assert(!m1une::game::misere_nim_first_player_wins(one_one_one));\n\n    std::vector<int>\
    \ general = {1, 2, 3};\n    assert(!m1une::game::misere_nim_first_player_wins(general));\n\
    \n    for (int code = 0; code < 625; ++code) {\n        int remaining = code;\n\
    \        std::vector<int> heaps(4);\n        for (int& heap : heaps) {\n     \
    \       heap = remaining % 5;\n            remaining /= 5;\n        }\n\n    \
    \    auto ordinary_move = m1une::game::nim_winning_move(heaps);\n        assert(bool(ordinary_move)\
    \ == m1une::game::nim_first_player_wins(heaps));\n        if (ordinary_move) {\n\
    \            assert(0 <= ordinary_move->heap && ordinary_move->heap < 4);\n  \
    \          assert(ordinary_move->new_size < heaps[ordinary_move->heap]);\n   \
    \         heaps[ordinary_move->heap] = ordinary_move->new_size;\n            assert(!m1une::game::nim_first_player_wins(heaps));\n\
    \        }\n\n        remaining = code;\n        for (int& heap : heaps) {\n \
    \           heap = remaining % 5;\n            remaining /= 5;\n        }\n  \
    \      const bool has_stone = std::any_of(\n            heaps.begin(),\n     \
    \       heaps.end(),\n            [](int heap) { return heap != 0; }\n       \
    \ );\n        auto misere_move = m1une::game::misere_nim_winning_move(heaps);\n\
    \        assert(\n            bool(misere_move)\n            == (has_stone &&\
    \ m1une::game::misere_nim_first_player_wins(heaps))\n        );\n        if (misere_move)\
    \ {\n            assert(0 <= misere_move->heap && misere_move->heap < 4);\n  \
    \          assert(misere_move->new_size < heaps[misere_move->heap]);\n       \
    \     heaps[misere_move->heap] = misere_move->new_size;\n            assert(!m1une::game::misere_nim_first_player_wins(heaps));\n\
    \        }\n    }\n}\n\nstd::vector<int> naive_grundy(const std::vector<std::vector<int>>&\
    \ graph) {\n    const int size = int(graph.size());\n    std::vector<int> result(size);\n\
    \    for (int vertex = size - 1; vertex >= 0; --vertex) {\n        std::vector<bool>\
    \ appears(size + 1);\n        for (int next : graph[vertex]) appears[result[next]]\
    \ = true;\n        while (appears[result[vertex]]) result[vertex]++;\n    }\n\
    \    return result;\n}\n\nvoid test_grundy_random() {\n    std::mt19937 random(123456789);\n\
    \    for (int size = 0; size <= 40; ++size) {\n        for (int trial = 0; trial\
    \ < 100; ++trial) {\n            std::vector<std::vector<int>> graph(size);\n\
    \            for (int from = 0; from < size; ++from) {\n                for (int\
    \ to = from + 1; to < size; ++to) {\n                    if (random() % 5 == 0)\
    \ graph[from].push_back(to);\n                }\n            }\n            assert(m1une::game::grundy_numbers(graph)\
    \ == naive_grundy(graph));\n        }\n    }\n}\n\nstd::vector<GameOutcome> naive_outcomes(\n\
    \    const std::vector<std::vector<int>>& graph\n) {\n    const int size = int(graph.size());\n\
    \    std::vector<GameOutcome> result(size, GameOutcome::Draw);\n    std::vector<bool>\
    \ decided(size);\n    for (int vertex = 0; vertex < size; ++vertex) {\n      \
    \  if (graph[vertex].empty()) {\n            result[vertex] = GameOutcome::Lose;\n\
    \            decided[vertex] = true;\n        }\n    }\n\n    bool changed = true;\n\
    \    while (changed) {\n        changed = false;\n        for (int vertex = 0;\
    \ vertex < size; ++vertex) {\n            if (decided[vertex]) continue;\n   \
    \         bool has_losing_move = false;\n            bool all_moves_win = true;\n\
    \            for (int next : graph[vertex]) {\n                has_losing_move\
    \ |= decided[next] && result[next] == GameOutcome::Lose;\n                all_moves_win\
    \ &= decided[next] && result[next] == GameOutcome::Win;\n            }\n     \
    \       if (has_losing_move || all_moves_win) {\n                result[vertex]\
    \ = has_losing_move ? GameOutcome::Win : GameOutcome::Lose;\n                decided[vertex]\
    \ = true;\n                changed = true;\n            }\n        }\n    }\n\
    \    return result;\n}\n\nvoid test_retrograde_random() {\n    std::mt19937 random(987654321);\n\
    \    for (int size = 0; size <= 30; ++size) {\n        for (int trial = 0; trial\
    \ < 100; ++trial) {\n            std::vector<std::vector<int>> graph(size);\n\
    \            for (int from = 0; from < size; ++from) {\n                for (int\
    \ to = 0; to < size; ++to) {\n                    if (random() % 8 == 0) graph[from].push_back(to);\n\
    \                }\n            }\n            auto actual = m1une::game::retrograde_analysis(graph);\n\
    \            assert(actual.outcome == naive_outcomes(graph));\n            for\
    \ (int vertex = 0; vertex < size; ++vertex) {\n                assert((actual.distance[vertex]\
    \ == -1)\n                       == (actual.outcome[vertex] == GameOutcome::Draw));\n\
    \                if (actual.outcome[vertex] == GameOutcome::Draw) {\n        \
    \            assert(actual.move[vertex] != -1);\n                    assert(actual.outcome[actual.move[vertex]]\
    \ == GameOutcome::Draw);\n                } else if (graph[vertex].empty()) {\n\
    \                    assert(actual.outcome[vertex] == GameOutcome::Lose);\n  \
    \                  assert(actual.distance[vertex] == 0);\n                   \
    \ assert(actual.move[vertex] == -1);\n                } else {\n             \
    \       assert(\n                        std::find(\n                        \
    \    graph[vertex].begin(),\n                            graph[vertex].end(),\n\
    \                            actual.move[vertex]\n                        ) !=\
    \ graph[vertex].end()\n                    );\n                    if (actual.outcome[vertex]\
    \ == GameOutcome::Win) {\n                        assert(\n                  \
    \          actual.outcome[actual.move[vertex]]\n                            ==\
    \ GameOutcome::Lose\n                        );\n                        int best\
    \ = size + 1;\n                        for (int next : graph[vertex]) {\n    \
    \                        if (actual.outcome[next] == GameOutcome::Lose) {\n  \
    \                              best = std::min(best, actual.distance[next] + 1);\n\
    \                            }\n                        }\n                  \
    \      assert(actual.distance[vertex] == best);\n                    } else {\n\
    \                        assert(\n                            actual.outcome[actual.move[vertex]]\n\
    \                            == GameOutcome::Win\n                        );\n\
    \                        int best = 0;\n                        for (int next\
    \ : graph[vertex]) {\n                            best = std::max(best, actual.distance[next]\
    \ + 1);\n                        }\n                        assert(actual.distance[vertex]\
    \ == best);\n                    }\n                    assert(\n            \
    \            actual.distance[vertex]\n                        == actual.distance[actual.move[vertex]]\
    \ + 1\n                    );\n                }\n            }\n        }\n \
    \   }\n\n    std::vector<std::vector<int>> chain(5);\n    chain[0].push_back(1);\n\
    \    chain[1].push_back(2);\n    chain[2].push_back(3);\n    chain[3].push_back(4);\n\
    \    auto result = m1une::game::retrograde_analysis(chain);\n    for (int vertex\
    \ = 0; vertex < 5; ++vertex) {\n        assert(result.distance[vertex] == 4 -\
    \ vertex);\n    }\n}\n\n}  // namespace\n\nint main() {\n    m1une::utilities::FastInput\
    \ fast_input;\n    m1une::utilities::FastOutput fast_output;\n\n    test_nim();\n\
    \    test_grundy_random();\n    test_retrograde_random();\n\n    long long first,\
    \ second;\n    fast_input >> first >> second;\n    fast_output << first + second\
    \ << '\\n';\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/aplusb\"\n\n#include \"\
    ../../game/all.hpp\"\n\n#include <algorithm>\n#include <cassert>\n#include <cstdint>\n\
    #include \"../../utilities/fast_io.hpp\"\n#include <random>\n#include <vector>\n\
    \nnamespace {\n\nusing m1une::game::GameOutcome;\n\nvoid test_nim() {\n    std::vector<int>\
    \ empty;\n    assert(m1une::game::nim_sum(empty) == 0);\n    assert(!m1une::game::nim_first_player_wins(empty));\n\
    \    assert(m1une::game::misere_nim_first_player_wins(empty));\n\n    std::vector<int>\
    \ ordinary = {1, 4, 5};\n    assert(m1une::game::nim_sum(ordinary) == 0);\n  \
    \  assert(!m1une::game::nim_first_player_wins(ordinary));\n\n    std::vector<int>\
    \ one_one = {1, 1};\n    std::vector<int> one_one_one = {1, 1, 1};\n    assert(m1une::game::misere_nim_first_player_wins(one_one));\n\
    \    assert(!m1une::game::misere_nim_first_player_wins(one_one_one));\n\n    std::vector<int>\
    \ general = {1, 2, 3};\n    assert(!m1une::game::misere_nim_first_player_wins(general));\n\
    \n    for (int code = 0; code < 625; ++code) {\n        int remaining = code;\n\
    \        std::vector<int> heaps(4);\n        for (int& heap : heaps) {\n     \
    \       heap = remaining % 5;\n            remaining /= 5;\n        }\n\n    \
    \    auto ordinary_move = m1une::game::nim_winning_move(heaps);\n        assert(bool(ordinary_move)\
    \ == m1une::game::nim_first_player_wins(heaps));\n        if (ordinary_move) {\n\
    \            assert(0 <= ordinary_move->heap && ordinary_move->heap < 4);\n  \
    \          assert(ordinary_move->new_size < heaps[ordinary_move->heap]);\n   \
    \         heaps[ordinary_move->heap] = ordinary_move->new_size;\n            assert(!m1une::game::nim_first_player_wins(heaps));\n\
    \        }\n\n        remaining = code;\n        for (int& heap : heaps) {\n \
    \           heap = remaining % 5;\n            remaining /= 5;\n        }\n  \
    \      const bool has_stone = std::any_of(\n            heaps.begin(),\n     \
    \       heaps.end(),\n            [](int heap) { return heap != 0; }\n       \
    \ );\n        auto misere_move = m1une::game::misere_nim_winning_move(heaps);\n\
    \        assert(\n            bool(misere_move)\n            == (has_stone &&\
    \ m1une::game::misere_nim_first_player_wins(heaps))\n        );\n        if (misere_move)\
    \ {\n            assert(0 <= misere_move->heap && misere_move->heap < 4);\n  \
    \          assert(misere_move->new_size < heaps[misere_move->heap]);\n       \
    \     heaps[misere_move->heap] = misere_move->new_size;\n            assert(!m1une::game::misere_nim_first_player_wins(heaps));\n\
    \        }\n    }\n}\n\nstd::vector<int> naive_grundy(const std::vector<std::vector<int>>&\
    \ graph) {\n    const int size = int(graph.size());\n    std::vector<int> result(size);\n\
    \    for (int vertex = size - 1; vertex >= 0; --vertex) {\n        std::vector<bool>\
    \ appears(size + 1);\n        for (int next : graph[vertex]) appears[result[next]]\
    \ = true;\n        while (appears[result[vertex]]) result[vertex]++;\n    }\n\
    \    return result;\n}\n\nvoid test_grundy_random() {\n    std::mt19937 random(123456789);\n\
    \    for (int size = 0; size <= 40; ++size) {\n        for (int trial = 0; trial\
    \ < 100; ++trial) {\n            std::vector<std::vector<int>> graph(size);\n\
    \            for (int from = 0; from < size; ++from) {\n                for (int\
    \ to = from + 1; to < size; ++to) {\n                    if (random() % 5 == 0)\
    \ graph[from].push_back(to);\n                }\n            }\n            assert(m1une::game::grundy_numbers(graph)\
    \ == naive_grundy(graph));\n        }\n    }\n}\n\nstd::vector<GameOutcome> naive_outcomes(\n\
    \    const std::vector<std::vector<int>>& graph\n) {\n    const int size = int(graph.size());\n\
    \    std::vector<GameOutcome> result(size, GameOutcome::Draw);\n    std::vector<bool>\
    \ decided(size);\n    for (int vertex = 0; vertex < size; ++vertex) {\n      \
    \  if (graph[vertex].empty()) {\n            result[vertex] = GameOutcome::Lose;\n\
    \            decided[vertex] = true;\n        }\n    }\n\n    bool changed = true;\n\
    \    while (changed) {\n        changed = false;\n        for (int vertex = 0;\
    \ vertex < size; ++vertex) {\n            if (decided[vertex]) continue;\n   \
    \         bool has_losing_move = false;\n            bool all_moves_win = true;\n\
    \            for (int next : graph[vertex]) {\n                has_losing_move\
    \ |= decided[next] && result[next] == GameOutcome::Lose;\n                all_moves_win\
    \ &= decided[next] && result[next] == GameOutcome::Win;\n            }\n     \
    \       if (has_losing_move || all_moves_win) {\n                result[vertex]\
    \ = has_losing_move ? GameOutcome::Win : GameOutcome::Lose;\n                decided[vertex]\
    \ = true;\n                changed = true;\n            }\n        }\n    }\n\
    \    return result;\n}\n\nvoid test_retrograde_random() {\n    std::mt19937 random(987654321);\n\
    \    for (int size = 0; size <= 30; ++size) {\n        for (int trial = 0; trial\
    \ < 100; ++trial) {\n            std::vector<std::vector<int>> graph(size);\n\
    \            for (int from = 0; from < size; ++from) {\n                for (int\
    \ to = 0; to < size; ++to) {\n                    if (random() % 8 == 0) graph[from].push_back(to);\n\
    \                }\n            }\n            auto actual = m1une::game::retrograde_analysis(graph);\n\
    \            assert(actual.outcome == naive_outcomes(graph));\n            for\
    \ (int vertex = 0; vertex < size; ++vertex) {\n                assert((actual.distance[vertex]\
    \ == -1)\n                       == (actual.outcome[vertex] == GameOutcome::Draw));\n\
    \                if (actual.outcome[vertex] == GameOutcome::Draw) {\n        \
    \            assert(actual.move[vertex] != -1);\n                    assert(actual.outcome[actual.move[vertex]]\
    \ == GameOutcome::Draw);\n                } else if (graph[vertex].empty()) {\n\
    \                    assert(actual.outcome[vertex] == GameOutcome::Lose);\n  \
    \                  assert(actual.distance[vertex] == 0);\n                   \
    \ assert(actual.move[vertex] == -1);\n                } else {\n             \
    \       assert(\n                        std::find(\n                        \
    \    graph[vertex].begin(),\n                            graph[vertex].end(),\n\
    \                            actual.move[vertex]\n                        ) !=\
    \ graph[vertex].end()\n                    );\n                    if (actual.outcome[vertex]\
    \ == GameOutcome::Win) {\n                        assert(\n                  \
    \          actual.outcome[actual.move[vertex]]\n                            ==\
    \ GameOutcome::Lose\n                        );\n                        int best\
    \ = size + 1;\n                        for (int next : graph[vertex]) {\n    \
    \                        if (actual.outcome[next] == GameOutcome::Lose) {\n  \
    \                              best = std::min(best, actual.distance[next] + 1);\n\
    \                            }\n                        }\n                  \
    \      assert(actual.distance[vertex] == best);\n                    } else {\n\
    \                        assert(\n                            actual.outcome[actual.move[vertex]]\n\
    \                            == GameOutcome::Win\n                        );\n\
    \                        int best = 0;\n                        for (int next\
    \ : graph[vertex]) {\n                            best = std::max(best, actual.distance[next]\
    \ + 1);\n                        }\n                        assert(actual.distance[vertex]\
    \ == best);\n                    }\n                    assert(\n            \
    \            actual.distance[vertex]\n                        == actual.distance[actual.move[vertex]]\
    \ + 1\n                    );\n                }\n            }\n        }\n \
    \   }\n\n    std::vector<std::vector<int>> chain(5);\n    chain[0].push_back(1);\n\
    \    chain[1].push_back(2);\n    chain[2].push_back(3);\n    chain[3].push_back(4);\n\
    \    auto result = m1une::game::retrograde_analysis(chain);\n    for (int vertex\
    \ = 0; vertex < 5; ++vertex) {\n        assert(result.distance[vertex] == 4 -\
    \ vertex);\n    }\n}\n\n}  // namespace\n\nint main() {\n    m1une::utilities::FastInput\
    \ fast_input;\n    m1une::utilities::FastOutput fast_output;\n\n    test_nim();\n\
    \    test_grundy_random();\n    test_retrograde_random();\n\n    long long first,\
    \ second;\n    fast_input >> first >> second;\n    fast_output << first + second\
    \ << '\\n';\n}\n"
  dependsOn:
  - game/all.hpp
  - game/green_hackenbush.hpp
  - game/grundy.hpp
  - algo/sequence/mex.hpp
  - game/minimax.hpp
  - game/nim.hpp
  - game/nim_product.hpp
  - game/partisan_game.hpp
  - game/retrograde_analysis.hpp
  - game/silver_dollar_game.hpp
  - game/subtraction_game.hpp
  - utilities/fast_io.hpp
  isVerificationFile: true
  path: verify/game/game_algorithms.test.cpp
  requiredBy: []
  timestamp: '2026-12-24 23:21:54+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/game/game_algorithms.test.cpp
layout: document
redirect_from:
- /verify/verify/game/game_algorithms.test.cpp
- /verify/verify/game/game_algorithms.test.cpp.html
title: verify/game/game_algorithms.test.cpp
---
