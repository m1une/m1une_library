---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':heavy_check_mark:'
    path: acted_monoid/range_chmax_range_max.hpp
    title: Range Chmax Range Max
  - icon: ':heavy_check_mark:'
    path: acted_monoid/range_chmax_range_min.hpp
    title: Range Chmax Range Min
  - icon: ':heavy_check_mark:'
    path: acted_monoid/range_chmin_range_max.hpp
    title: Range Chmin Range Max
  - icon: ':heavy_check_mark:'
    path: acted_monoid/range_chmin_range_min.hpp
    title: Range Chmin Range Min
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/acted_monoid/range_chmin_chmax.test.cpp
    title: verify/acted_monoid/range_chmin_chmax.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 1 \"acted_monoid/internal/range_extremum.hpp\"\n\n\n\nnamespace\
    \ m1une::acted_monoid::internal {\n\n// Both chmin and chmax are monotone, so\
    \ applying either to an extremum\n// gives the extremum after the update. No second\
    \ extremum is needed.\ntemplate <class Aggregate, class Update>\nstruct RangeExtremum\
    \ : Aggregate {\n    using value_type = typename Aggregate::value_type;\n    using\
    \ operator_type = typename Update::value_type;\n    static constexpr bool operator_commutative\
    \ = true;\n\n    static constexpr operator_type op_id() {\n        return Update::id();\n\
    \    }\n\n    static constexpr operator_type op_comp(const operator_type& f, const\
    \ operator_type& g) {\n        return Update::op(f, g);\n    }\n\n    static constexpr\
    \ value_type mapping(const operator_type& f, const value_type& x) {\n        if\
    \ (x == Aggregate::id()) return x;\n        return Update::op(f, x);\n    }\n\
    };\n\n}  // namespace m1une::acted_monoid::internal\n\n\n"
  code: "#ifndef M1UNE_ACTED_MONOID_INTERNAL_RANGE_EXTREMUM_HPP\n#define M1UNE_ACTED_MONOID_INTERNAL_RANGE_EXTREMUM_HPP\
    \ 1\n\nnamespace m1une::acted_monoid::internal {\n\n// Both chmin and chmax are\
    \ monotone, so applying either to an extremum\n// gives the extremum after the\
    \ update. No second extremum is needed.\ntemplate <class Aggregate, class Update>\n\
    struct RangeExtremum : Aggregate {\n    using value_type = typename Aggregate::value_type;\n\
    \    using operator_type = typename Update::value_type;\n    static constexpr\
    \ bool operator_commutative = true;\n\n    static constexpr operator_type op_id()\
    \ {\n        return Update::id();\n    }\n\n    static constexpr operator_type\
    \ op_comp(const operator_type& f, const operator_type& g) {\n        return Update::op(f,\
    \ g);\n    }\n\n    static constexpr value_type mapping(const operator_type& f,\
    \ const value_type& x) {\n        if (x == Aggregate::id()) return x;\n      \
    \  return Update::op(f, x);\n    }\n};\n\n}  // namespace m1une::acted_monoid::internal\n\
    \n#endif  // M1UNE_ACTED_MONOID_INTERNAL_RANGE_EXTREMUM_HPP\n"
  dependsOn: []
  isVerificationFile: false
  path: acted_monoid/internal/range_extremum.hpp
  requiredBy:
  - acted_monoid/range_chmin_range_min.hpp
  - acted_monoid/range_chmin_range_max.hpp
  - acted_monoid/range_chmax_range_max.hpp
  - acted_monoid/range_chmax_range_min.hpp
  timestamp: '2026-12-30 22:30:14+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/acted_monoid/range_chmin_chmax.test.cpp
documentation_of: acted_monoid/internal/range_extremum.hpp
layout: document
redirect_from:
- /library/acted_monoid/internal/range_extremum.hpp
- /library/acted_monoid/internal/range_extremum.hpp.html
title: acted_monoid/internal/range_extremum.hpp
---
