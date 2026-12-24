---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':heavy_check_mark:'
    path: string/all.hpp
    title: String Algorithms Bundle
  - icon: ':heavy_check_mark:'
    path: string/levenshtein_distance.hpp
    title: Levenshtein Distance
  - icon: ':heavy_check_mark:'
    path: string/longest_common_subsequence.hpp
    title: Longest Common Subsequence
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/string/levenshtein_distance.test.cpp
    title: verify/string/levenshtein_distance.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/string/longest_common_subsequence.test.cpp
    title: verify/string/longest_common_subsequence.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/string/prefix_substring_lcs.test.cpp
    title: verify/string/prefix_substring_lcs.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/string/string_algorithms.test.cpp
    title: verify/string/string_algorithms.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 1 \"string/detail/hirschberg.hpp\"\n\n\n\n#include <algorithm>\n\
    #include <cstddef>\n#include <type_traits>\n#include <vector>\n\nnamespace m1une::string::detail\
    \ {\n\n// Compute just the final row, overwriting a reusable buffer.\ntemplate\
    \ <bool Edit, class Equal>\nvoid alignment_row(std::vector<int>& dp, int h, int\
    \ w, Equal equal) {\n    for (int j = 0; j <= w; ++j) dp[j] = Edit ? j : 0;\n\
    \    for (int i = 0; i < h; ++i) {\n        int diag = dp[0];\n        if constexpr\
    \ (Edit) ++dp[0];\n        for (int j = 0; j < w; ++j) {\n            int up =\
    \ dp[j + 1];\n            if (equal(i, j)) dp[j + 1] = diag + !Edit;\n       \
    \     else if constexpr (Edit) dp[j + 1] = 1 + std::min({diag, up, dp[j]});\n\
    \            else dp[j + 1] = std::max(up, dp[j]);\n            diag = up;\n \
    \       }\n    }\n}\n\n// Enumerate diagonal steps of one optimal alignment in\
    \ increasing order.\n// Reuse both rows throughout the recursion, including on\
    \ unbalanced splits.\ntemplate <bool Edit, class Equal, class Emit, class FastRow\
    \ = std::nullptr_t>\nvoid hirschberg(int n, int m, Equal equal, Emit emit, FastRow\
    \ fast_row = nullptr) {\n    const bool flip = n < m;\n    if (flip) std::swap(n,\
    \ m);\n    if (!m) return;\n    auto same = [&](int i, int j) { return flip ?\
    \ equal(j, i) : equal(i, j); };\n    auto diagonal = [&](int i, int j) {\n   \
    \     if (flip) emit(j, i);\n        else emit(i, j);\n    };\n    std::vector<int>\
    \ front(m + 1), back(m + 1);\n    auto row = [&](std::vector<int>& dp, int i0,\
    \ int j0, int h, int w, int step) {\n        if constexpr (!std::is_same_v<FastRow,\
    \ std::nullptr_t>) {\n            if (fast_row(dp, i0, j0, h, w, step)) return;\n\
    \        }\n        alignment_row<Edit>(dp, h, w, [&](int i, int j) {\n      \
    \      return same(i0 + i * step, j0 + j * step);\n        });\n    };\n    auto\
    \ solve = [&](auto& self, int i, int r, int j, int t) -> void {\n        while\
    \ (i < r && j < t && same(i, j)) diagonal(i++, j++);\n        if (i == r || j\
    \ == t) return;\n        if (r - i == 1 || t - j == 1) {\n            for (int\
    \ x = i; x < r; ++x) {\n                for (int y = j; y < t; ++y) if (same(x,\
    \ y)) {\n                    diagonal(x, y);\n                    return;\n  \
    \              }\n            }\n            if constexpr (Edit) diagonal(i, j);\n\
    \            return;\n        }\n        int mid = i + (r - i) / 2, w = t - j;\n\
    \        row(front, i, j, mid - i, w, 1);\n        row(back, r - 1, t - 1, r -\
    \ mid, w, -1);\n        int cut = 0;\n        for (int k = 1; k <= w; ++k) {\n\
    \            int a = front[k] + back[w - k], b = front[cut] + back[w - cut];\n\
    \            if (Edit ? a < b : a > b) cut = k;\n        }\n        self(self,\
    \ i, mid, j, j + cut);\n        self(self, mid, r, j + cut, t);\n    };\n    solve(solve,\
    \ 0, n, 0, m);\n}\n\n}  // namespace m1une::string::detail\n\n\n"
  code: "#ifndef M1UNE_STRING_DETAIL_HIRSCHBERG_HPP\n#define M1UNE_STRING_DETAIL_HIRSCHBERG_HPP\
    \ 1\n\n#include <algorithm>\n#include <cstddef>\n#include <type_traits>\n#include\
    \ <vector>\n\nnamespace m1une::string::detail {\n\n// Compute just the final row,\
    \ overwriting a reusable buffer.\ntemplate <bool Edit, class Equal>\nvoid alignment_row(std::vector<int>&\
    \ dp, int h, int w, Equal equal) {\n    for (int j = 0; j <= w; ++j) dp[j] = Edit\
    \ ? j : 0;\n    for (int i = 0; i < h; ++i) {\n        int diag = dp[0];\n   \
    \     if constexpr (Edit) ++dp[0];\n        for (int j = 0; j < w; ++j) {\n  \
    \          int up = dp[j + 1];\n            if (equal(i, j)) dp[j + 1] = diag\
    \ + !Edit;\n            else if constexpr (Edit) dp[j + 1] = 1 + std::min({diag,\
    \ up, dp[j]});\n            else dp[j + 1] = std::max(up, dp[j]);\n          \
    \  diag = up;\n        }\n    }\n}\n\n// Enumerate diagonal steps of one optimal\
    \ alignment in increasing order.\n// Reuse both rows throughout the recursion,\
    \ including on unbalanced splits.\ntemplate <bool Edit, class Equal, class Emit,\
    \ class FastRow = std::nullptr_t>\nvoid hirschberg(int n, int m, Equal equal,\
    \ Emit emit, FastRow fast_row = nullptr) {\n    const bool flip = n < m;\n   \
    \ if (flip) std::swap(n, m);\n    if (!m) return;\n    auto same = [&](int i,\
    \ int j) { return flip ? equal(j, i) : equal(i, j); };\n    auto diagonal = [&](int\
    \ i, int j) {\n        if (flip) emit(j, i);\n        else emit(i, j);\n    };\n\
    \    std::vector<int> front(m + 1), back(m + 1);\n    auto row = [&](std::vector<int>&\
    \ dp, int i0, int j0, int h, int w, int step) {\n        if constexpr (!std::is_same_v<FastRow,\
    \ std::nullptr_t>) {\n            if (fast_row(dp, i0, j0, h, w, step)) return;\n\
    \        }\n        alignment_row<Edit>(dp, h, w, [&](int i, int j) {\n      \
    \      return same(i0 + i * step, j0 + j * step);\n        });\n    };\n    auto\
    \ solve = [&](auto& self, int i, int r, int j, int t) -> void {\n        while\
    \ (i < r && j < t && same(i, j)) diagonal(i++, j++);\n        if (i == r || j\
    \ == t) return;\n        if (r - i == 1 || t - j == 1) {\n            for (int\
    \ x = i; x < r; ++x) {\n                for (int y = j; y < t; ++y) if (same(x,\
    \ y)) {\n                    diagonal(x, y);\n                    return;\n  \
    \              }\n            }\n            if constexpr (Edit) diagonal(i, j);\n\
    \            return;\n        }\n        int mid = i + (r - i) / 2, w = t - j;\n\
    \        row(front, i, j, mid - i, w, 1);\n        row(back, r - 1, t - 1, r -\
    \ mid, w, -1);\n        int cut = 0;\n        for (int k = 1; k <= w; ++k) {\n\
    \            int a = front[k] + back[w - k], b = front[cut] + back[w - cut];\n\
    \            if (Edit ? a < b : a > b) cut = k;\n        }\n        self(self,\
    \ i, mid, j, j + cut);\n        self(self, mid, r, j + cut, t);\n    };\n    solve(solve,\
    \ 0, n, 0, m);\n}\n\n}  // namespace m1une::string::detail\n\n#endif  // M1UNE_STRING_DETAIL_HIRSCHBERG_HPP\n"
  dependsOn: []
  isVerificationFile: false
  path: string/detail/hirschberg.hpp
  requiredBy:
  - string/longest_common_subsequence.hpp
  - string/all.hpp
  - string/levenshtein_distance.hpp
  timestamp: '2026-12-24 16:05:29+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/string/prefix_substring_lcs.test.cpp
  - verify/string/levenshtein_distance.test.cpp
  - verify/string/string_algorithms.test.cpp
  - verify/string/longest_common_subsequence.test.cpp
documentation_of: string/detail/hirschberg.hpp
layout: document
redirect_from:
- /library/string/detail/hirschberg.hpp
- /library/string/detail/hirschberg.hpp.html
title: string/detail/hirschberg.hpp
---
