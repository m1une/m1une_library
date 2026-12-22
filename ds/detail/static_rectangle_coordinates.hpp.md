---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: benchmarks/library.cpp
    title: benchmarks/library.cpp
  - icon: ':heavy_check_mark:'
    path: ds/range_query/static_rectangle_count.hpp
    title: Static Rectangle Count
  - icon: ':heavy_check_mark:'
    path: ds/range_query/static_rectangle_sum.hpp
    title: Static Rectangle Sum
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/ds/range_query/static_rectangle_count.test.cpp
    title: verify/ds/range_query/static_rectangle_count.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/ds/range_query/static_rectangle_sum.test.cpp
    title: verify/ds/range_query/static_rectangle_sum.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 1 \"ds/detail/static_rectangle_coordinates.hpp\"\n\n\n\n#include\
    \ <algorithm>\n#include <cassert>\n#include <tuple>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace m1une::ds::detail {\n\ntemplate <class X, class Y>\nclass\
    \ StaticRectangleCoordinates {\n    std::vector<X> _xs;\n    std::vector<Y> _ys;\n\
    \n    template <class T>\n    static int rank(const std::vector<T>& values, const\
    \ T& value) {\n        return int(std::lower_bound(values.begin(), values.end(),\
    \ value) -\n                   values.begin());\n    }\n\n   public:\n    // Sort\
    \ the whole records so weights stay aligned with the returned ranks.\n    template\
    \ <class Point>\n    std::vector<int> build(std::vector<Point>& points) {\n  \
    \      std::sort(points.begin(), points.end(), [](const Point& a, const Point&\
    \ b) {\n            return std::get<0>(a) < std::get<0>(b);\n        });\n\n \
    \       _xs.clear();\n        _ys.clear();\n        _xs.reserve(points.size());\n\
    \        _ys.reserve(points.size());\n        for (const auto& point : points)\
    \ {\n            _xs.push_back(std::get<0>(point));\n            _ys.push_back(std::get<1>(point));\n\
    \        }\n        std::sort(_ys.begin(), _ys.end());\n        auto equal = [](const\
    \ Y& a, const Y& b) {\n            return !(a < b) && !(b < a);\n        };\n\
    \        _ys.erase(std::unique(_ys.begin(), _ys.end(), equal), _ys.end());\n\n\
    \        std::vector<int> ranks;\n        ranks.reserve(points.size());\n    \
    \    for (const auto& point : points) {\n            ranks.push_back(rank(_ys,\
    \ std::get<1>(point)));\n        }\n        return ranks;\n    }\n\n    std::tuple<int,\
    \ int, int, int> bounds(\n        const X& left,\n        const X& right,\n  \
    \      const Y& lower,\n        const Y& upper\n    ) const {\n        assert(!(right\
    \ < left));\n        assert(!(upper < lower));\n        // Keep repeated x values\
    \ so both bounds land on group boundaries.\n        return {rank(_xs, left), rank(_xs,\
    \ right), rank(_ys, lower), rank(_ys, upper)};\n    }\n};\n\n}  // namespace m1une::ds::detail\n\
    \n\n"
  code: "#ifndef M1UNE_DS_DETAIL_STATIC_RECTANGLE_COORDINATES_HPP\n#define M1UNE_DS_DETAIL_STATIC_RECTANGLE_COORDINATES_HPP\
    \ 1\n\n#include <algorithm>\n#include <cassert>\n#include <tuple>\n#include <utility>\n\
    #include <vector>\n\nnamespace m1une::ds::detail {\n\ntemplate <class X, class\
    \ Y>\nclass StaticRectangleCoordinates {\n    std::vector<X> _xs;\n    std::vector<Y>\
    \ _ys;\n\n    template <class T>\n    static int rank(const std::vector<T>& values,\
    \ const T& value) {\n        return int(std::lower_bound(values.begin(), values.end(),\
    \ value) -\n                   values.begin());\n    }\n\n   public:\n    // Sort\
    \ the whole records so weights stay aligned with the returned ranks.\n    template\
    \ <class Point>\n    std::vector<int> build(std::vector<Point>& points) {\n  \
    \      std::sort(points.begin(), points.end(), [](const Point& a, const Point&\
    \ b) {\n            return std::get<0>(a) < std::get<0>(b);\n        });\n\n \
    \       _xs.clear();\n        _ys.clear();\n        _xs.reserve(points.size());\n\
    \        _ys.reserve(points.size());\n        for (const auto& point : points)\
    \ {\n            _xs.push_back(std::get<0>(point));\n            _ys.push_back(std::get<1>(point));\n\
    \        }\n        std::sort(_ys.begin(), _ys.end());\n        auto equal = [](const\
    \ Y& a, const Y& b) {\n            return !(a < b) && !(b < a);\n        };\n\
    \        _ys.erase(std::unique(_ys.begin(), _ys.end(), equal), _ys.end());\n\n\
    \        std::vector<int> ranks;\n        ranks.reserve(points.size());\n    \
    \    for (const auto& point : points) {\n            ranks.push_back(rank(_ys,\
    \ std::get<1>(point)));\n        }\n        return ranks;\n    }\n\n    std::tuple<int,\
    \ int, int, int> bounds(\n        const X& left,\n        const X& right,\n  \
    \      const Y& lower,\n        const Y& upper\n    ) const {\n        assert(!(right\
    \ < left));\n        assert(!(upper < lower));\n        // Keep repeated x values\
    \ so both bounds land on group boundaries.\n        return {rank(_xs, left), rank(_xs,\
    \ right), rank(_ys, lower), rank(_ys, upper)};\n    }\n};\n\n}  // namespace m1une::ds::detail\n\
    \n#endif  // M1UNE_DS_DETAIL_STATIC_RECTANGLE_COORDINATES_HPP\n"
  dependsOn: []
  isVerificationFile: false
  path: ds/detail/static_rectangle_coordinates.hpp
  requiredBy:
  - ds/range_query/static_rectangle_sum.hpp
  - ds/range_query/static_rectangle_count.hpp
  - benchmarks/library.cpp
  timestamp: '2026-12-22 20:19:48+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/ds/range_query/static_rectangle_count.test.cpp
  - verify/ds/range_query/static_rectangle_sum.test.cpp
documentation_of: ds/detail/static_rectangle_coordinates.hpp
layout: document
redirect_from:
- /library/ds/detail/static_rectangle_coordinates.hpp
- /library/ds/detail/static_rectangle_coordinates.hpp.html
title: ds/detail/static_rectangle_coordinates.hpp
---
