---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: algo/sequence/subarray_sum_count.hpp
    title: Count Subarray Sums
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://onlinejudge.u-aizu.ac.jp/problems/DSL_3_C
    links:
    - https://onlinejudge.u-aizu.ac.jp/problems/DSL_3_C
  bundledCode: "#line 1 \"verify/algo/sequence/subarray_sum_count.test.cpp\"\n#define\
    \ PROBLEM \"https://onlinejudge.u-aizu.ac.jp/problems/DSL_3_C\"\n\n#line 1 \"\
    algo/sequence/subarray_sum_count.hpp\"\n\n\n\n#include <algorithm>\n#include <cassert>\n\
    #include <cstdint>\n#include <limits>\n#include <type_traits>\n#include <vector>\n\
    \nnamespace m1une::algo {\n\n// Count nonempty subarrays whose sums are in [lower,\
    \ upper).\ntemplate <class T>\nlong long count_subarray_sums(const std::vector<T>&\
    \ a, __int128_t lower, __int128_t upper) {\n    static_assert(std::is_integral_v<T>\
    \ && sizeof(T) <= 8);\n    assert(lower <= upper && a.size() < std::numeric_limits<int>::max());\n\
    \    if (lower == upper || a.empty()) return 0;\n    const int n = int(a.size());\n\
    \    using Wide = __int128_t;\n    if (std::all_of(a.begin(), a.end(), [](T x)\
    \ { return x >= 0; })) {\n        auto below = [&](Wide bound) -> long long {\n\
    \            if (bound <= 0) return 0;\n            long long count = 0;\n   \
    \         Wide sum = 0;\n            for (int l = 0, r = 0; r < n; ++r) {\n  \
    \              sum += a[r];\n                while (sum >= bound) sum -= a[l++];\n\
    \                count += r + 1 - l;\n            }\n            return count;\n\
    \        };\n        return below(upper) - below(lower);\n    }\n\n    std::vector<Wide>\
    \ prefix(n + 1), tmp(n + 1);\n    for (int i = 0; i < n; ++i) prefix[i + 1] =\
    \ prefix[i] + a[i];\n    auto solve = [&](auto& self, int l, int r) -> long long\
    \ {\n        if (r - l <= 1) return 0;\n        int m = l + (r - l) / 2;\n   \
    \     long long result = self(self, l, m) + self(self, m, r);\n        // Both\
    \ windows move right as the left prefix increases.\n        for (int i = l, lo\
    \ = m, hi = m; i < m; ++i) {\n            while (lo < r && prefix[lo] - prefix[i]\
    \ < lower) ++lo;\n            while (hi < r && prefix[hi] - prefix[i] < upper)\
    \ ++hi;\n            result += hi - lo;\n        }\n        auto p = prefix.begin();\n\
    \        std::merge(p + l, p + m, p + m, p + r, tmp.begin() + l);\n        std::copy(tmp.begin()\
    \ + l, tmp.begin() + r, p + l);\n        return result;\n    };\n    return solve(solve,\
    \ 0, n + 1);\n}\n\n}  // namespace m1une::algo\n\n\n#line 4 \"verify/algo/sequence/subarray_sum_count.test.cpp\"\
    \n#include <climits>\n#include <iostream>\n#include <random>\n\nusing m1une::algo::count_subarray_sums;\n\
    \nint main() {\n    std::mt19937 rng(484);\n    for (int t = 0; t < 800; ++t)\
    \ {\n        std::vector<int> a(rng() % 30);\n        for (int& x : a) x = int(rng()\
    \ % 10) - (t % 2 ? 5 : 0);\n        int l = int(rng() % 60) - 30, r = l + rng()\
    \ % 35;\n        long long count = 0;\n        for (int i = 0; i < int(a.size());\
    \ ++i) {\n            int sum = 0;\n            for (int j = i; j < int(a.size());\
    \ ++j) {\n                sum += a[j];\n                count += l <= sum && sum\
    \ < r;\n            }\n        }\n        assert(count_subarray_sums(a, l, r)\
    \ == count);\n    }\n    std::vector<long long> a = {LLONG_MAX, LLONG_MAX, LLONG_MIN};\n\
    \    assert(count_subarray_sums(a, LLONG_MAX, __int128_t(LLONG_MAX) + 1) == 2);\n\
    \    assert(count_subarray_sums(a, -1, 0) == 1);\n    assert(count_subarray_sums(std::vector<int>(100000),\
    \ 0, 1) == 5000050000LL);\n    std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n\
    \    int n, q;\n    std::cin >> n >> q;\n    a.resize(n);\n    for (auto& x :\
    \ a) std::cin >> x;\n    while (q--) {\n        long long x;\n        std::cin\
    \ >> x;\n        std::cout << count_subarray_sums(a, 0, x + 1) << '\\n';\n   \
    \ }\n}\n"
  code: "#define PROBLEM \"https://onlinejudge.u-aizu.ac.jp/problems/DSL_3_C\"\n\n\
    #include \"../../../algo/sequence/subarray_sum_count.hpp\"\n#include <climits>\n\
    #include <iostream>\n#include <random>\n\nusing m1une::algo::count_subarray_sums;\n\
    \nint main() {\n    std::mt19937 rng(484);\n    for (int t = 0; t < 800; ++t)\
    \ {\n        std::vector<int> a(rng() % 30);\n        for (int& x : a) x = int(rng()\
    \ % 10) - (t % 2 ? 5 : 0);\n        int l = int(rng() % 60) - 30, r = l + rng()\
    \ % 35;\n        long long count = 0;\n        for (int i = 0; i < int(a.size());\
    \ ++i) {\n            int sum = 0;\n            for (int j = i; j < int(a.size());\
    \ ++j) {\n                sum += a[j];\n                count += l <= sum && sum\
    \ < r;\n            }\n        }\n        assert(count_subarray_sums(a, l, r)\
    \ == count);\n    }\n    std::vector<long long> a = {LLONG_MAX, LLONG_MAX, LLONG_MIN};\n\
    \    assert(count_subarray_sums(a, LLONG_MAX, __int128_t(LLONG_MAX) + 1) == 2);\n\
    \    assert(count_subarray_sums(a, -1, 0) == 1);\n    assert(count_subarray_sums(std::vector<int>(100000),\
    \ 0, 1) == 5000050000LL);\n    std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n\
    \    int n, q;\n    std::cin >> n >> q;\n    a.resize(n);\n    for (auto& x :\
    \ a) std::cin >> x;\n    while (q--) {\n        long long x;\n        std::cin\
    \ >> x;\n        std::cout << count_subarray_sums(a, 0, x + 1) << '\\n';\n   \
    \ }\n}\n"
  dependsOn:
  - algo/sequence/subarray_sum_count.hpp
  isVerificationFile: true
  path: verify/algo/sequence/subarray_sum_count.test.cpp
  requiredBy: []
  timestamp: '2026-12-24 15:15:53+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/algo/sequence/subarray_sum_count.test.cpp
layout: document
redirect_from:
- /verify/verify/algo/sequence/subarray_sum_count.test.cpp
- /verify/verify/algo/sequence/subarray_sum_count.test.cpp.html
title: verify/algo/sequence/subarray_sum_count.test.cpp
---
