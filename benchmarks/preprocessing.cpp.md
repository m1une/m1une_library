---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: ds/range_query/disjoint_sparse_table.hpp
    title: Disjoint Sparse Table
  - icon: ':heavy_check_mark:'
    path: ds/range_query/linear_rmq.hpp
    title: Linear RMQ
  - icon: ':heavy_check_mark:'
    path: ds/range_query/linear_rmq.hpp
    title: Linear RMQ
  - icon: ':heavy_check_mark:'
    path: ds/range_query/sparse_table.hpp
    title: Sparse Table
  - icon: ':heavy_check_mark:'
    path: graph/graph.hpp
    title: Graph
  - icon: ':heavy_check_mark:'
    path: graph/tree/detail/euler_lca.hpp
    title: graph/tree/detail/euler_lca.hpp
  - icon: ':heavy_check_mark:'
    path: graph/tree/detail/path_sum.hpp
    title: graph/tree/detail/path_sum.hpp
  - icon: ':heavy_check_mark:'
    path: graph/tree/linear_lca.hpp
    title: Linear LCA
  - icon: ':heavy_check_mark:'
    path: graph/tree/sparse_table_lca.hpp
    title: Sparse Table LCA
  - icon: ':heavy_check_mark:'
    path: monoid/add.hpp
    title: Add Monoid
  - icon: ':heavy_check_mark:'
    path: monoid/concept.hpp
    title: Monoid Concept
  - icon: ':heavy_check_mark:'
    path: monoid/concept.hpp
    title: Monoid Concept
  - icon: ':heavy_check_mark:'
    path: string/detail/symbols.hpp
    title: string/detail/symbols.hpp
  - icon: ':heavy_check_mark:'
    path: string/longest_common_extension.hpp
    title: Longest Common Extension
  - icon: ':heavy_check_mark:'
    path: string/suffix_array.hpp
    title: Suffix Array and LCP Array
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 400, in update\n    raise BundleErrorAt(path, i + 1, \"unable to process\
    \ #include in #if / #ifdef / #ifndef other than include guards\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ benchmarks/preprocessing.cpp: line 18: unable to process #include in #if / #ifdef\
    \ / #ifndef other than include guards\n"
  code: "// Compile with -I pointing to the revision under test. Run one mode per\
    \ process.\n#include <algorithm>\n#include <chrono>\n#include <cstdio>\n#include\
    \ <random>\n#include <string>\n#include <string_view>\n#include <utility>\n#include\
    \ <vector>\n\n#if defined(__APPLE__) || defined(__linux__)\n#include <sys/resource.h>\n\
    #endif\n\n#include \"ds/range_query/disjoint_sparse_table.hpp\"\n#include \"graph/tree/sparse_table_lca.hpp\"\
    \n#if __has_include(\"graph/tree/linear_lca.hpp\")\n#include \"graph/tree/linear_lca.hpp\"\
    \n#endif\n#include \"monoid/add.hpp\"\n#include \"string/longest_common_extension.hpp\"\
    \n\nusing Clock = std::chrono::steady_clock;\nusing Time = Clock::time_point;\n\
    using Hash = unsigned long long;\n\nvoid report(Time start, Time built, Hash checksum)\
    \ {\n    auto end = Clock::now();\n    double peak = -1;\n#if defined(__APPLE__)\
    \ || defined(__linux__)\n    rusage usage{};\n    if (getrusage(RUSAGE_SELF, &usage)\
    \ == 0) {\n        peak = usage.ru_maxrss / 1024.0;\n#ifdef __APPLE__\n      \
    \  peak /= 1024;\n#endif\n    }\n#endif\n    std::printf(\"build=%.2f queries=%.2f\
    \ peak_MiB=%.2f checksum=%llu\\n\",\n                std::chrono::duration<double,\
    \ std::milli>(built - start).count(),\n                std::chrono::duration<double,\
    \ std::milli>(end - built).count(), peak, checksum);\n}\n\nint main(int argc,\
    \ char** argv) {\n    if (argc != 2) return 1;\n    std::string_view mode = argv[1];\n\
    \    const int n = mode == \"dst\" ? 1 << 19 : 500000;\n    std::mt19937 rng(42);\n\
    \    std::vector<std::pair<int, int>> queries(500000);\n    for (auto& [l, r]\
    \ : queries) {\n        l = rng() % n;\n        r = rng() % n;\n    }\n    Hash\
    \ hash = 0;\n    auto take = [&](int x) { hash = hash * 1000003 + x; };\n    if\
    \ (mode == \"lca\" || mode == \"linear\") {\n        m1une::graph::Graph<> graph(n);\n\
    \        for (int i = 1; i < n; ++i) graph.add_edge(i, rng() % i);\n        auto\
    \ start = Clock::now();\n        auto run = [&](const auto& index) {\n       \
    \     auto built = Clock::now();\n            for (auto [u, v] : queries) take(index.lca(u,\
    \ v));\n            report(start, built, hash);\n        };\n        if (mode\
    \ == \"lca\") run(m1une::tree::SparseTableLca<>(graph));\n#if __has_include(\"\
    graph/tree/linear_lca.hpp\")\n        else run(m1une::tree::LinearLca<>(graph));\n\
    #else\n        else return 1;\n#endif\n    } else if (mode == \"dst\") {\n   \
    \     std::vector<int> a(n);\n        for (int& x : a) x = rng() % 100;\n    \
    \    auto start = Clock::now();\n        m1une::ds::DisjointSparseTable<m1une::monoid::Add<int>>\
    \ index(a);\n        auto built = Clock::now();\n        for (auto [l, r] : queries)\
    \ take(index.prod(std::min(l, r), std::max(l, r) + 1));\n        report(start,\
    \ built, hash);\n    } else if (mode == \"sa\" || mode == \"lce\") {\n       \
    \ std::string s(n, 'a');\n        for (char& c : s) c += rng() % 4;\n        auto\
    \ start = Clock::now();\n        if (mode == \"sa\") {\n            auto sa =\
    \ m1une::string::suffix_array(s);\n            auto built = Clock::now();\n  \
    \          for (int x : sa) take(x);\n            report(start, built, hash);\n\
    \        } else {\n            m1une::string::LongestCommonExtension<> index(s);\n\
    \            auto built = Clock::now();\n            for (auto [l, r] : queries)\
    \ take(index.lcp(l, r));\n            report(start, built, hash);\n        }\n\
    \    } else return 1;\n}\n"
  dependsOn:
  - ds/range_query/disjoint_sparse_table.hpp
  - monoid/concept.hpp
  - graph/tree/sparse_table_lca.hpp
  - ds/range_query/sparse_table.hpp
  - monoid/concept.hpp
  - graph/tree/detail/euler_lca.hpp
  - graph/graph.hpp
  - graph/tree/detail/path_sum.hpp
  - graph/tree/linear_lca.hpp
  - ds/range_query/linear_rmq.hpp
  - monoid/add.hpp
  - string/longest_common_extension.hpp
  - ds/range_query/linear_rmq.hpp
  - string/suffix_array.hpp
  - string/detail/symbols.hpp
  isVerificationFile: false
  path: benchmarks/preprocessing.cpp
  requiredBy: []
  timestamp: '2026-12-22 22:26:03+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: benchmarks/preprocessing.cpp
layout: document
redirect_from:
- /library/benchmarks/preprocessing.cpp
- /library/benchmarks/preprocessing.cpp.html
title: benchmarks/preprocessing.cpp
---
