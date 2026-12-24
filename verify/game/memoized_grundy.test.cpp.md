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
    PROBLEM: https://onlinejudge.u-aizu.ac.jp/problems/0401
    links:
    - https://onlinejudge.u-aizu.ac.jp/problems/0401
  bundledCode: "#line 1 \"verify/game/memoized_grundy.test.cpp\"\n#define PROBLEM\
    \ \"https://onlinejudge.u-aizu.ac.jp/problems/0401\"\n\n#line 1 \"game/grundy.hpp\"\
    \n\n\n\n#include <bit>\n#include <cassert>\n#include <cstdint>\n#include <initializer_list>\n\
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
    \ m1une\n\n\n#line 4 \"verify/game/memoized_grundy.test.cpp\"\n\n#include <array>\n\
    #line 7 \"verify/game/memoized_grundy.test.cpp\"\n#include <iostream>\n#include\
    \ <random>\n#include <set>\n#include <string>\n#line 13 \"verify/game/memoized_grundy.test.cpp\"\
    \n\nnamespace {\n\nusing m1une::game::make_grundy;\n\nvoid test_memoization()\
    \ {\n    int calls = 0;\n    auto g = make_grundy<std::string>([&](std::string\
    \ s, auto add) {\n        ++calls;\n        if (s.empty()) return;\n        s.pop_back();\n\
    \        add(s);\n        add(s);\n    });\n    const auto& table = g.table();\n\
    \    assert(table.empty());\n    assert(g(\"abc\") == 1);\n    assert(table.size()\
    \ == 4 && calls == 4);\n    assert(table.at(\"\") == 0 && table.at(\"ab\") ==\
    \ 0);\n    assert(g(\"abc\") == 1 && g(\"ab\") == 0 && calls == 4);\n    assert(g(\"\
    abd\") == 1 && calls == 5);\n\n    auto heaps = make_grundy<std::vector<int>>([](auto\
    \ a, auto add) {\n        for (int& heap : a) {\n            int original = heap;\n\
    \            for (heap = 0; heap < original; ++heap) add(a);\n            heap\
    \ = original;\n        }\n    });\n    assert(heaps({2, 3, 4}) == (2 ^ 3 ^ 4));\n\
    \    assert(heaps.table().size() == 3 * 4 * 5);\n}\n\nvoid test_large_mex() {\n\
    \    auto g = make_grundy<int>([](int n, auto add) {\n        if (n == 200) {\n\
    \            add(128, 1);  // A large option alone leaves mex zero.\n        \
    \    return;\n        }\n        for (int i = n - 1; i >= 0; --i) add(i);\n  \
    \  });\n    assert(g(200) == 0);\n    for (int n = 0; n <= 128; ++n) assert(g(n)\
    \ == n);\n}\n\nvoid test_split_games() {\n    std::mt19937 random(206);\n    for\
    \ (int trial = 0; trial < 150; ++trial) {\n        int n = 1 + random() % 12;\n\
    \        std::vector<std::pair<int, int>> moves;\n        for (int i = 0; i <\
    \ n; ++i) {\n            for (int j = i + 1; j <= n; ++j) {\n                if\
    \ (random() % 3 == 0) moves.emplace_back(i, j);\n            }\n        }\n  \
    \      auto g = make_grundy<std::array<int, 2>>([&](auto state, auto add) {\n\
    \            auto [l, r] = state;\n            for (auto [i, j] : moves) {\n \
    \               if (l <= i && j <= r) add({l, i}, {j, r});\n            }\n  \
    \      });\n        int root = g({0, n});\n        std::vector<std::vector<int>>\
    \ dp(n + 1, std::vector<int>(n + 1));\n        for (int len = 0; len <= n; ++len)\
    \ {\n            for (int l = 0; l + len <= n; ++l) {\n                int r =\
    \ l + len;\n                std::set<int> options;\n                for (auto\
    \ [i, j] : moves) {\n                    if (l <= i && j <= r) options.insert(dp[l][i]\
    \ ^ dp[j][r]);\n                }\n                while (options.count(dp[l][r]))\
    \ ++dp[l][r];\n                assert(g({l, r}) == dp[l][r]);\n            }\n\
    \        }\n        assert(root == dp[0][n]);\n    }\n}\n\n}  // namespace\n\n\
    int main() {\n    test_memoization();\n    test_large_mex();\n    test_split_games();\n\
    \n    std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n    auto\
    \ g = make_grundy<std::pair<int, int>>([](auto state, auto add) {\n        auto\
    \ [w, b] = state;\n        if (w > 0) add({w - 1, b});\n        for (int k = 1;\
    \ k <= w && k <= b; ++k) add({w, b - k});\n        if (b > 0) add({w + 1, b -\
    \ 1});\n    });\n    int n;\n    std::cin >> n;\n    int sum = 0;\n    for (int\
    \ i = 0; i < n; ++i) {\n        int w, b;\n        std::cin >> w >> b;\n     \
    \   sum ^= g({w, b});\n    }\n    std::cout << (sum == 0 ? 1 : 0) << '\\n';\n\
    }\n"
  code: "#define PROBLEM \"https://onlinejudge.u-aizu.ac.jp/problems/0401\"\n\n#include\
    \ \"../../game/grundy.hpp\"\n\n#include <array>\n#include <cassert>\n#include\
    \ <iostream>\n#include <random>\n#include <set>\n#include <string>\n#include <utility>\n\
    #include <vector>\n\nnamespace {\n\nusing m1une::game::make_grundy;\n\nvoid test_memoization()\
    \ {\n    int calls = 0;\n    auto g = make_grundy<std::string>([&](std::string\
    \ s, auto add) {\n        ++calls;\n        if (s.empty()) return;\n        s.pop_back();\n\
    \        add(s);\n        add(s);\n    });\n    const auto& table = g.table();\n\
    \    assert(table.empty());\n    assert(g(\"abc\") == 1);\n    assert(table.size()\
    \ == 4 && calls == 4);\n    assert(table.at(\"\") == 0 && table.at(\"ab\") ==\
    \ 0);\n    assert(g(\"abc\") == 1 && g(\"ab\") == 0 && calls == 4);\n    assert(g(\"\
    abd\") == 1 && calls == 5);\n\n    auto heaps = make_grundy<std::vector<int>>([](auto\
    \ a, auto add) {\n        for (int& heap : a) {\n            int original = heap;\n\
    \            for (heap = 0; heap < original; ++heap) add(a);\n            heap\
    \ = original;\n        }\n    });\n    assert(heaps({2, 3, 4}) == (2 ^ 3 ^ 4));\n\
    \    assert(heaps.table().size() == 3 * 4 * 5);\n}\n\nvoid test_large_mex() {\n\
    \    auto g = make_grundy<int>([](int n, auto add) {\n        if (n == 200) {\n\
    \            add(128, 1);  // A large option alone leaves mex zero.\n        \
    \    return;\n        }\n        for (int i = n - 1; i >= 0; --i) add(i);\n  \
    \  });\n    assert(g(200) == 0);\n    for (int n = 0; n <= 128; ++n) assert(g(n)\
    \ == n);\n}\n\nvoid test_split_games() {\n    std::mt19937 random(206);\n    for\
    \ (int trial = 0; trial < 150; ++trial) {\n        int n = 1 + random() % 12;\n\
    \        std::vector<std::pair<int, int>> moves;\n        for (int i = 0; i <\
    \ n; ++i) {\n            for (int j = i + 1; j <= n; ++j) {\n                if\
    \ (random() % 3 == 0) moves.emplace_back(i, j);\n            }\n        }\n  \
    \      auto g = make_grundy<std::array<int, 2>>([&](auto state, auto add) {\n\
    \            auto [l, r] = state;\n            for (auto [i, j] : moves) {\n \
    \               if (l <= i && j <= r) add({l, i}, {j, r});\n            }\n  \
    \      });\n        int root = g({0, n});\n        std::vector<std::vector<int>>\
    \ dp(n + 1, std::vector<int>(n + 1));\n        for (int len = 0; len <= n; ++len)\
    \ {\n            for (int l = 0; l + len <= n; ++l) {\n                int r =\
    \ l + len;\n                std::set<int> options;\n                for (auto\
    \ [i, j] : moves) {\n                    if (l <= i && j <= r) options.insert(dp[l][i]\
    \ ^ dp[j][r]);\n                }\n                while (options.count(dp[l][r]))\
    \ ++dp[l][r];\n                assert(g({l, r}) == dp[l][r]);\n            }\n\
    \        }\n        assert(root == dp[0][n]);\n    }\n}\n\n}  // namespace\n\n\
    int main() {\n    test_memoization();\n    test_large_mex();\n    test_split_games();\n\
    \n    std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n    auto\
    \ g = make_grundy<std::pair<int, int>>([](auto state, auto add) {\n        auto\
    \ [w, b] = state;\n        if (w > 0) add({w - 1, b});\n        for (int k = 1;\
    \ k <= w && k <= b; ++k) add({w, b - k});\n        if (b > 0) add({w + 1, b -\
    \ 1});\n    });\n    int n;\n    std::cin >> n;\n    int sum = 0;\n    for (int\
    \ i = 0; i < n; ++i) {\n        int w, b;\n        std::cin >> w >> b;\n     \
    \   sum ^= g({w, b});\n    }\n    std::cout << (sum == 0 ? 1 : 0) << '\\n';\n\
    }\n"
  dependsOn:
  - game/grundy.hpp
  - algo/sequence/mex.hpp
  isVerificationFile: true
  path: verify/game/memoized_grundy.test.cpp
  requiredBy: []
  timestamp: '2026-12-24 23:21:54+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/game/memoized_grundy.test.cpp
layout: document
redirect_from:
- /verify/verify/game/memoized_grundy.test.cpp
- /verify/verify/game/memoized_grundy.test.cpp.html
title: verify/game/memoized_grundy.test.cpp
---
