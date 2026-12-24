---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: algo/sequence/mex.hpp
    title: Mex
  - icon: ':heavy_check_mark:'
    path: game/grundy.hpp
    title: Grundy Numbers
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://yukicoder.me/problems/no/153
    links:
    - https://yukicoder.me/problems/no/153
  bundledCode: "#line 1 \"verify/game/split_grundy.test.cpp\"\n#define PROBLEM \"\
    https://yukicoder.me/problems/no/153\"\n\n#line 1 \"game/grundy.hpp\"\n\n\n\n\
    #include <bit>\n#include <cassert>\n#include <cstdint>\n#include <initializer_list>\n\
    #include <map>\n#include <queue>\n#include <utility>\n#include <vector>\n\n#line\
    \ 1 \"algo/sequence/mex.hpp\"\n\n\n\n#line 6 \"algo/sequence/mex.hpp\"\n#include\
    \ <limits>\n#include <type_traits>\n#line 9 \"algo/sequence/mex.hpp\"\n\nnamespace\
    \ m1une {\nnamespace algo {\n\n// Returns the smallest nonnegative integer absent\
    \ from values.\ntemplate <class T>\nint mex(const std::vector<T>& values) {\n\
    \    static_assert(\n        std::is_integral_v<T> && sizeof(T) <= sizeof(std::uintmax_t),\n\
    \        \"mex requires standard integral values\"\n    );\n    assert(values.size()\
    \ <= static_cast<std::size_t>(std::numeric_limits<int>::max()));\n    const int\
    \ n = int(values.size());\n    std::vector<unsigned char> present(n, 0);\n   \
    \ for (T value : values) {\n        if constexpr (std::is_signed_v<T>) {\n   \
    \         if (value < 0) continue;\n        }\n        if (static_cast<std::uintmax_t>(value)\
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
    \ m1une\n\n\n#line 4 \"verify/game/split_grundy.test.cpp\"\n\n#line 6 \"verify/game/split_grundy.test.cpp\"\
    \n#include <iostream>\n#include <random>\n#include <set>\n#line 11 \"verify/game/split_grundy.test.cpp\"\
    \n\nnamespace {\n\nusing m1une::game::make_grundy;\n\nvoid test_split_options()\
    \ {\n    using State = std::pair<int, int>;\n    auto g = make_grundy<State>([](auto\
    \ state, auto add) {\n        switch (state.first) {\n            case 1: add.sum({});\
    \ break;\n            case 2: add({1, 0}, {1, 0}, {0, 0}); break;\n          \
    \  case 3: add({1, 0}, {0, 0}, {0, 0}, {0, 0}); break;\n            case 4: add.sum({State{1,\
    \ 0}, State{1, 0}}); break;\n        }\n    });\n    assert(g({0, 0}) == 0);\n\
    \    assert(g({1, 0}) == 1);\n    assert(g({2, 0}) == 1);\n    assert(g({3, 0})\
    \ == 0);\n    assert(g({4, 0}) == 1);\n}\n\nvoid test_random_splits() {\n    std::mt19937\
    \ random(153);\n    for (int trial = 0; trial < 100; ++trial) {\n        constexpr\
    \ int n = 20;\n        std::vector<std::vector<std::vector<int>>> moves(n);\n\
    \        std::vector<int> expected(n);\n        for (int i = 1; i < n; ++i) {\n\
    \            std::set<int> options;\n            int count = random() % 10;\n\
    \            for (int j = 0; j < count; ++j) {\n                auto& parts =\
    \ moves[i].emplace_back(random() % 9);\n                int value = 0;\n     \
    \           for (int& x : parts) {\n                    x = random() % i;\n  \
    \                  value ^= expected[x];\n                }\n                options.insert(value);\n\
    \            }\n            while (options.count(expected[i])) ++expected[i];\n\
    \        }\n\n        auto g = make_grundy<int>([&](int i, auto add) {\n     \
    \       for (const auto& p : moves[i]) {\n                switch (p.size()) {\n\
    \                    case 3: add(p[0], p[1], p[2]); break;\n                 \
    \   case 4: add(p[0], p[1], p[2], p[3]); break;\n                    case 6: add(p[0],\
    \ p[1], p[2], p[3], p[4], p[5]); break;\n                    default: add.sum(p);\n\
    \                }\n            }\n        });\n        for (int i = n - 1; i\
    \ >= 0; --i) assert(g(i) == expected[i]);\n    }\n}\n\n}  // namespace\n\nint\
    \ main() {\n    test_split_options();\n    test_random_splits();\n\n    int n;\n\
    \    std::cin >> n;\n    auto g = make_grundy<int>([](int x, auto add) {\n   \
    \     if (x >= 2) add(x / 2, (x + 1) / 2);\n        if (x >= 3) add(x / 3, (x\
    \ + 1) / 3, (x + 2) / 3);\n    });\n    std::cout << (g(n) ? 'A' : 'B') << '\\\
    n';\n}\n"
  code: "#define PROBLEM \"https://yukicoder.me/problems/no/153\"\n\n#include \"../../game/grundy.hpp\"\
    \n\n#include <cassert>\n#include <iostream>\n#include <random>\n#include <set>\n\
    #include <utility>\n#include <vector>\n\nnamespace {\n\nusing m1une::game::make_grundy;\n\
    \nvoid test_split_options() {\n    using State = std::pair<int, int>;\n    auto\
    \ g = make_grundy<State>([](auto state, auto add) {\n        switch (state.first)\
    \ {\n            case 1: add.sum({}); break;\n            case 2: add({1, 0},\
    \ {1, 0}, {0, 0}); break;\n            case 3: add({1, 0}, {0, 0}, {0, 0}, {0,\
    \ 0}); break;\n            case 4: add.sum({State{1, 0}, State{1, 0}}); break;\n\
    \        }\n    });\n    assert(g({0, 0}) == 0);\n    assert(g({1, 0}) == 1);\n\
    \    assert(g({2, 0}) == 1);\n    assert(g({3, 0}) == 0);\n    assert(g({4, 0})\
    \ == 1);\n}\n\nvoid test_random_splits() {\n    std::mt19937 random(153);\n  \
    \  for (int trial = 0; trial < 100; ++trial) {\n        constexpr int n = 20;\n\
    \        std::vector<std::vector<std::vector<int>>> moves(n);\n        std::vector<int>\
    \ expected(n);\n        for (int i = 1; i < n; ++i) {\n            std::set<int>\
    \ options;\n            int count = random() % 10;\n            for (int j = 0;\
    \ j < count; ++j) {\n                auto& parts = moves[i].emplace_back(random()\
    \ % 9);\n                int value = 0;\n                for (int& x : parts)\
    \ {\n                    x = random() % i;\n                    value ^= expected[x];\n\
    \                }\n                options.insert(value);\n            }\n  \
    \          while (options.count(expected[i])) ++expected[i];\n        }\n\n  \
    \      auto g = make_grundy<int>([&](int i, auto add) {\n            for (const\
    \ auto& p : moves[i]) {\n                switch (p.size()) {\n               \
    \     case 3: add(p[0], p[1], p[2]); break;\n                    case 4: add(p[0],\
    \ p[1], p[2], p[3]); break;\n                    case 6: add(p[0], p[1], p[2],\
    \ p[3], p[4], p[5]); break;\n                    default: add.sum(p);\n      \
    \          }\n            }\n        });\n        for (int i = n - 1; i >= 0;\
    \ --i) assert(g(i) == expected[i]);\n    }\n}\n\n}  // namespace\n\nint main()\
    \ {\n    test_split_options();\n    test_random_splits();\n\n    int n;\n    std::cin\
    \ >> n;\n    auto g = make_grundy<int>([](int x, auto add) {\n        if (x >=\
    \ 2) add(x / 2, (x + 1) / 2);\n        if (x >= 3) add(x / 3, (x + 1) / 3, (x\
    \ + 2) / 3);\n    });\n    std::cout << (g(n) ? 'A' : 'B') << '\\n';\n}\n"
  dependsOn:
  - game/grundy.hpp
  - algo/sequence/mex.hpp
  isVerificationFile: true
  path: verify/game/split_grundy.test.cpp
  requiredBy: []
  timestamp: '2026-12-24 23:21:54+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/game/split_grundy.test.cpp
layout: document
redirect_from:
- /verify/verify/game/split_grundy.test.cpp
- /verify/verify/game/split_grundy.test.cpp.html
title: verify/game/split_grundy.test.cpp
---
