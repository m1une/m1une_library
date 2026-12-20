---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':heavy_check_mark:'
    path: ds/dynamic_array/rollback_dynamic_array.hpp
    title: Rollback Dynamic Array
  - icon: ':heavy_check_mark:'
    path: ds/dynamic_array/rollback_dynamic_monoid_array.hpp
    title: Rollback Dynamic Monoid Array
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/ds/rollback_counterparts.test.cpp
    title: verify/ds/rollback_counterparts.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 1 \"ds/detail/rollback_array_history.hpp\"\n\n\n\n#include <cstddef>\n\
    #include <utility>\n#include <vector>\n\nnamespace m1une {\nnamespace ds {\nnamespace\
    \ detail {\n\n// Structural edits only need positions. Store values separately\
    \ so an\n// insertion, reversal or rotation never reserves space for a T or a\
    \ vector.\ntemplate <class T>\nclass RollbackArrayHistory {\n    enum class Kind\
    \ { insert, erase, erase_range, set, reverse, rotate };\n    struct Entry {\n\
    \        Kind kind;\n        int first, second, third;\n    };\n\n    std::vector<Entry>\
    \ entries;\n    std::vector<T> values;\n    std::vector<std::vector<T>> ranges;\n\
    \n   public:\n    std::size_t size() const { return entries.size(); }\n\n    void\
    \ clear() {\n        entries.clear();\n        values.clear();\n        ranges.clear();\n\
    \    }\n\n    void insert(int pos, int count) {\n        if (count) entries.push_back(Entry{Kind::insert,\
    \ pos, count, 0});\n    }\n\n    void erase(int pos, T value) {\n        values.push_back(std::move(value));\n\
    \        entries.push_back(Entry{Kind::erase, pos, 0, 0});\n    }\n\n    void\
    \ erase_range(int pos, std::vector<T> removed) {\n        if (removed.empty())\
    \ return;\n        ranges.push_back(std::move(removed));\n        entries.push_back(Entry{Kind::erase_range,\
    \ pos, 0, 0});\n    }\n\n    void set(int pos, T value) {\n        values.push_back(std::move(value));\n\
    \        entries.push_back(Entry{Kind::set, pos, 0, 0});\n    }\n\n    void reverse(int\
    \ left, int right) {\n        if (right - left > 1) entries.push_back(Entry{Kind::reverse,\
    \ left, right, 0});\n    }\n\n    void rotate(int left, int middle, int right)\
    \ {\n        if (left == middle || middle == right) return;\n        entries.push_back(Entry{Kind::rotate,\
    \ left, left + (right - middle), right});\n    }\n\n    template <class Array>\n\
    \    void restore(Array& data, std::size_t target) {\n        while (entries.size()\
    \ > target) {\n            auto [kind, a, b, c] = entries.back();\n          \
    \  entries.pop_back();\n            switch (kind) {\n                case Kind::insert:\n\
    \                    data.erase(a, a + b);\n                    break;\n     \
    \           case Kind::erase:\n                    data.insert(a, std::move(values.back()));\n\
    \                    values.pop_back();\n                    break;\n        \
    \        case Kind::erase_range:\n                    data.insert(a, std::move(ranges.back()));\n\
    \                    ranges.pop_back();\n                    break;\n        \
    \        case Kind::set:\n                    data.set(a, std::move(values.back()));\n\
    \                    values.pop_back();\n                    break;\n        \
    \        case Kind::reverse:\n                    data.reverse(a, b);\n      \
    \              break;\n                case Kind::rotate:\n                  \
    \  data.rotate(a, b, c);\n                    break;\n            }\n        }\n\
    \    }\n};\n\n}  // namespace detail\n}  // namespace ds\n}  // namespace m1une\n\
    \n\n"
  code: "#ifndef M1UNE_DS_DETAIL_ROLLBACK_ARRAY_HISTORY_HPP\n#define M1UNE_DS_DETAIL_ROLLBACK_ARRAY_HISTORY_HPP\
    \ 1\n\n#include <cstddef>\n#include <utility>\n#include <vector>\n\nnamespace\
    \ m1une {\nnamespace ds {\nnamespace detail {\n\n// Structural edits only need\
    \ positions. Store values separately so an\n// insertion, reversal or rotation\
    \ never reserves space for a T or a vector.\ntemplate <class T>\nclass RollbackArrayHistory\
    \ {\n    enum class Kind { insert, erase, erase_range, set, reverse, rotate };\n\
    \    struct Entry {\n        Kind kind;\n        int first, second, third;\n \
    \   };\n\n    std::vector<Entry> entries;\n    std::vector<T> values;\n    std::vector<std::vector<T>>\
    \ ranges;\n\n   public:\n    std::size_t size() const { return entries.size();\
    \ }\n\n    void clear() {\n        entries.clear();\n        values.clear();\n\
    \        ranges.clear();\n    }\n\n    void insert(int pos, int count) {\n   \
    \     if (count) entries.push_back(Entry{Kind::insert, pos, count, 0});\n    }\n\
    \n    void erase(int pos, T value) {\n        values.push_back(std::move(value));\n\
    \        entries.push_back(Entry{Kind::erase, pos, 0, 0});\n    }\n\n    void\
    \ erase_range(int pos, std::vector<T> removed) {\n        if (removed.empty())\
    \ return;\n        ranges.push_back(std::move(removed));\n        entries.push_back(Entry{Kind::erase_range,\
    \ pos, 0, 0});\n    }\n\n    void set(int pos, T value) {\n        values.push_back(std::move(value));\n\
    \        entries.push_back(Entry{Kind::set, pos, 0, 0});\n    }\n\n    void reverse(int\
    \ left, int right) {\n        if (right - left > 1) entries.push_back(Entry{Kind::reverse,\
    \ left, right, 0});\n    }\n\n    void rotate(int left, int middle, int right)\
    \ {\n        if (left == middle || middle == right) return;\n        entries.push_back(Entry{Kind::rotate,\
    \ left, left + (right - middle), right});\n    }\n\n    template <class Array>\n\
    \    void restore(Array& data, std::size_t target) {\n        while (entries.size()\
    \ > target) {\n            auto [kind, a, b, c] = entries.back();\n          \
    \  entries.pop_back();\n            switch (kind) {\n                case Kind::insert:\n\
    \                    data.erase(a, a + b);\n                    break;\n     \
    \           case Kind::erase:\n                    data.insert(a, std::move(values.back()));\n\
    \                    values.pop_back();\n                    break;\n        \
    \        case Kind::erase_range:\n                    data.insert(a, std::move(ranges.back()));\n\
    \                    ranges.pop_back();\n                    break;\n        \
    \        case Kind::set:\n                    data.set(a, std::move(values.back()));\n\
    \                    values.pop_back();\n                    break;\n        \
    \        case Kind::reverse:\n                    data.reverse(a, b);\n      \
    \              break;\n                case Kind::rotate:\n                  \
    \  data.rotate(a, b, c);\n                    break;\n            }\n        }\n\
    \    }\n};\n\n}  // namespace detail\n}  // namespace ds\n}  // namespace m1une\n\
    \n#endif  // M1UNE_DS_DETAIL_ROLLBACK_ARRAY_HISTORY_HPP\n"
  dependsOn: []
  isVerificationFile: false
  path: ds/detail/rollback_array_history.hpp
  requiredBy:
  - ds/dynamic_array/rollback_dynamic_array.hpp
  - ds/dynamic_array/rollback_dynamic_monoid_array.hpp
  timestamp: '2026-12-20 19:03:22+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/ds/rollback_counterparts.test.cpp
documentation_of: ds/detail/rollback_array_history.hpp
layout: document
redirect_from:
- /library/ds/detail/rollback_array_history.hpp
- /library/ds/detail/rollback_array_history.hpp.html
title: ds/detail/rollback_array_history.hpp
---
