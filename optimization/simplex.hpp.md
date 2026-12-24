---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':heavy_check_mark:'
    path: optimization/all.hpp
    title: Optimization All
  - icon: ':heavy_check_mark:'
    path: optimization/integer_lp.hpp
    title: Integer Linear Programming
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/optimization/integer_lp.test.cpp
    title: verify/optimization/integer_lp.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/optimization/project_selection.test.cpp
    title: verify/optimization/project_selection.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/optimization/simplex.test.cpp
    title: verify/optimization/simplex.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 1 \"optimization/simplex.hpp\"\n\n\n\n#include <cassert>\n#include\
    \ <limits>\n#include <type_traits>\n#include <utility>\n#include <vector>\n\n\
    namespace m1une {\nnamespace opt {\n\nenum class SimplexStatus {\n    Optimal,\n\
    \    Infeasible,\n    Unbounded,\n};\n\ntemplate <class T>\nstruct SimplexResult\
    \ {\n    SimplexStatus status;\n    T objective_value;\n    std::vector<T> variables;\n\
    \n    bool is_optimal() const { return status == SimplexStatus::Optimal; }\n \
    \   bool is_infeasible() const { return status == SimplexStatus::Infeasible; }\n\
    \    bool is_unbounded() const { return status == SimplexStatus::Unbounded; }\n\
    };\n\nnamespace detail {\n\ntemplate <class T>\nT simplex_abs(T x) {\n    return\
    \ x < T() ? -x : x;\n}\n\ntemplate <class T>\nstruct SimplexTableau {\n    int\
    \ constraint_count;\n    int variable_count;\n    T eps;\n    std::vector<int>\
    \ basis;\n    std::vector<int> nonbasis;\n    std::vector<std::vector<T>> table;\n\
    \n    SimplexTableau(const std::vector<std::vector<T>>& a, const std::vector<T>&\
    \ b,\n                   const std::vector<T>& c, T epsilon)\n        : constraint_count(int(b.size())),\n\
    \          variable_count(int(c.size())),\n          eps(epsilon),\n         \
    \ basis(constraint_count),\n          nonbasis(variable_count + 1),\n        \
    \  table(constraint_count + 2, std::vector<T>(variable_count + 2, T())) {\n  \
    \      for (int i = 0; i < constraint_count; i++) {\n            for (int j =\
    \ 0; j < variable_count; j++) table[i][j] = a[i][j];\n        }\n        for (int\
    \ i = 0; i < constraint_count; i++) {\n            basis[i] = variable_count +\
    \ i;\n            table[i][artificial_col()] = T(-1);\n            table[i][rhs_col()]\
    \ = b[i];\n        }\n        for (int j = 0; j < variable_count; j++) {\n   \
    \         nonbasis[j] = j;\n            table[objective_row()][j] = -c[j];\n \
    \       }\n        nonbasis[artificial_col()] = artificial_id();\n        table[auxiliary_row()][artificial_col()]\
    \ = T(1);\n    }\n\n    int objective_row() const { return constraint_count; }\n\
    \    int auxiliary_row() const { return constraint_count + 1; }\n    int artificial_col()\
    \ const { return variable_count; }\n    int rhs_col() const { return variable_count\
    \ + 1; }\n    int artificial_id() const { return -1; }\n\n    T normalize(T x)\
    \ const {\n        return simplex_abs(x) <= eps ? T() : x;\n    }\n\n    bool\
    \ less_with_tie(int row, int lhs, int rhs) const {\n        if (table[row][lhs]\
    \ < table[row][rhs] - eps) return true;\n        if (table[row][rhs] < table[row][lhs]\
    \ - eps) return false;\n        return nonbasis[lhs] < nonbasis[rhs];\n    }\n\
    \n    bool better_leaving_row(int lhs, int rhs, int entering_col) const {\n  \
    \      T lhs_ratio = table[lhs][rhs_col()] / table[lhs][entering_col];\n     \
    \   T rhs_ratio = table[rhs][rhs_col()] / table[rhs][entering_col];\n        if\
    \ (lhs_ratio < rhs_ratio - eps) return true;\n        if (rhs_ratio < lhs_ratio\
    \ - eps) return false;\n        return basis[lhs] < basis[rhs];\n    }\n\n   \
    \ void pivot(int leaving_row, int entering_col) {\n        T inverse = T(1) /\
    \ table[leaving_row][entering_col];\n        for (int i = 0; i < constraint_count\
    \ + 2; i++) {\n            if (i == leaving_row) continue;\n            for (int\
    \ j = 0; j < variable_count + 2; j++) {\n                if (j == entering_col)\
    \ continue;\n                table[i][j] -= table[leaving_row][j] * table[i][entering_col]\
    \ * inverse;\n            }\n        }\n        for (int j = 0; j < variable_count\
    \ + 2; j++) {\n            if (j != entering_col) table[leaving_row][j] *= inverse;\n\
    \        }\n        for (int i = 0; i < constraint_count + 2; i++) {\n       \
    \     if (i != leaving_row) table[i][entering_col] *= -inverse;\n        }\n \
    \       table[leaving_row][entering_col] = inverse;\n        std::swap(basis[leaving_row],\
    \ nonbasis[entering_col]);\n    }\n\n    bool run_simplex(int row) {\n       \
    \ while (true) {\n            int entering_col = -1;\n            for (int j =\
    \ 0; j <= variable_count; j++) {\n                if (nonbasis[j] == artificial_id())\
    \ continue;\n                if (entering_col == -1 || less_with_tie(row, j, entering_col))\
    \ entering_col = j;\n            }\n            if (entering_col == -1 || table[row][entering_col]\
    \ >= -eps) return true;\n\n            int leaving_row = -1;\n            for\
    \ (int i = 0; i < constraint_count; i++) {\n                if (table[i][entering_col]\
    \ <= eps) continue;\n                if (leaving_row == -1 || better_leaving_row(i,\
    \ leaving_row, entering_col)) {\n                    leaving_row = i;\n      \
    \          }\n            }\n            if (leaving_row == -1) return false;\n\
    \            pivot(leaving_row, entering_col);\n        }\n    }\n\n    bool make_feasible()\
    \ {\n        int leaving_row = 0;\n        for (int i = 1; i < constraint_count;\
    \ i++) {\n            if (table[i][rhs_col()] < table[leaving_row][rhs_col()])\
    \ leaving_row = i;\n        }\n        if (constraint_count == 0 || table[leaving_row][rhs_col()]\
    \ >= -eps) return true;\n\n        pivot(leaving_row, artificial_col());\n   \
    \     if (!run_simplex(auxiliary_row())) return false;\n        if (table[auxiliary_row()][rhs_col()]\
    \ < -eps) return false;\n\n        for (int i = 0; i < constraint_count; i++)\
    \ {\n            if (basis[i] != artificial_id()) continue;\n            int entering_col\
    \ = -1;\n            for (int j = 0; j <= variable_count; j++) {\n           \
    \     if (nonbasis[j] == artificial_id()) continue;\n                if (simplex_abs(table[i][j])\
    \ <= eps) continue;\n                if (entering_col == -1 || nonbasis[j] < nonbasis[entering_col])\
    \ entering_col = j;\n            }\n            if (entering_col != -1) pivot(i,\
    \ entering_col);\n        }\n        return true;\n    }\n\n    SimplexStatus\
    \ solve(std::vector<T>& variables, T& objective_value) {\n        if (!make_feasible())\
    \ return SimplexStatus::Infeasible;\n        if (!run_simplex(objective_row()))\
    \ return SimplexStatus::Unbounded;\n\n        variables.assign(variable_count,\
    \ T());\n        for (int i = 0; i < constraint_count; i++) {\n            if\
    \ (0 <= basis[i] && basis[i] < variable_count) {\n                variables[basis[i]]\
    \ = normalize(table[i][rhs_col()]);\n            }\n        }\n        objective_value\
    \ = normalize(table[objective_row()][rhs_col()]);\n        return SimplexStatus::Optimal;\n\
    \    }\n};\n\n}  // namespace detail\n\ntemplate <class T>\nSimplexResult<T> simplex_maximize(const\
    \ std::vector<std::vector<T>>& a, const std::vector<T>& b,\n                 \
    \                 const std::vector<T>& c, T eps = T(1e-10)) {\n    static_assert(std::is_floating_point_v<T>,\
    \ \"simplex requires a floating-point type\");\n    assert(int(a.size()) == int(b.size()));\n\
    \    for (const auto& row : a) assert(int(row.size()) == int(c.size()));\n   \
    \ assert(eps > T());\n\n    SimplexResult<T> result;\n    result.status = SimplexStatus::Infeasible;\n\
    \    result.objective_value = std::numeric_limits<T>::quiet_NaN();\n    result.variables.assign(c.size(),\
    \ T());\n\n    detail::SimplexTableau<T> solver(a, b, c, eps);\n    result.status\
    \ = solver.solve(result.variables, result.objective_value);\n    if (result.status\
    \ == SimplexStatus::Infeasible) {\n        result.objective_value = std::numeric_limits<T>::quiet_NaN();\n\
    \    } else if (result.status == SimplexStatus::Unbounded) {\n        result.objective_value\
    \ = std::numeric_limits<T>::infinity();\n    }\n    return result;\n}\n\ntemplate\
    \ <class T>\nSimplexResult<T> simplex_minimize(const std::vector<std::vector<T>>&\
    \ a, const std::vector<T>& b,\n                                  const std::vector<T>&\
    \ c, T eps = T(1e-10)) {\n    std::vector<T> negated = c;\n    for (T& x : negated)\
    \ x = -x;\n    auto result = simplex_maximize(a, b, negated, eps);\n    if (result.status\
    \ == SimplexStatus::Optimal) {\n        result.objective_value = -result.objective_value;\n\
    \    } else if (result.status == SimplexStatus::Unbounded) {\n        result.objective_value\
    \ = -std::numeric_limits<T>::infinity();\n    }\n    return result;\n}\n\ntemplate\
    \ <class T>\nSimplexResult<T> simplex(const std::vector<std::vector<T>>& a, const\
    \ std::vector<T>& b,\n                         const std::vector<T>& c, T eps\
    \ = T(1e-10)) {\n    return simplex_maximize(a, b, c, eps);\n}\n\n}  // namespace\
    \ opt\n}  // namespace m1une\n\n\n"
  code: "#ifndef M1UNE_OPTIMIZATION_SIMPLEX_HPP\n#define M1UNE_OPTIMIZATION_SIMPLEX_HPP\
    \ 1\n\n#include <cassert>\n#include <limits>\n#include <type_traits>\n#include\
    \ <utility>\n#include <vector>\n\nnamespace m1une {\nnamespace opt {\n\nenum class\
    \ SimplexStatus {\n    Optimal,\n    Infeasible,\n    Unbounded,\n};\n\ntemplate\
    \ <class T>\nstruct SimplexResult {\n    SimplexStatus status;\n    T objective_value;\n\
    \    std::vector<T> variables;\n\n    bool is_optimal() const { return status\
    \ == SimplexStatus::Optimal; }\n    bool is_infeasible() const { return status\
    \ == SimplexStatus::Infeasible; }\n    bool is_unbounded() const { return status\
    \ == SimplexStatus::Unbounded; }\n};\n\nnamespace detail {\n\ntemplate <class\
    \ T>\nT simplex_abs(T x) {\n    return x < T() ? -x : x;\n}\n\ntemplate <class\
    \ T>\nstruct SimplexTableau {\n    int constraint_count;\n    int variable_count;\n\
    \    T eps;\n    std::vector<int> basis;\n    std::vector<int> nonbasis;\n   \
    \ std::vector<std::vector<T>> table;\n\n    SimplexTableau(const std::vector<std::vector<T>>&\
    \ a, const std::vector<T>& b,\n                   const std::vector<T>& c, T epsilon)\n\
    \        : constraint_count(int(b.size())),\n          variable_count(int(c.size())),\n\
    \          eps(epsilon),\n          basis(constraint_count),\n          nonbasis(variable_count\
    \ + 1),\n          table(constraint_count + 2, std::vector<T>(variable_count +\
    \ 2, T())) {\n        for (int i = 0; i < constraint_count; i++) {\n         \
    \   for (int j = 0; j < variable_count; j++) table[i][j] = a[i][j];\n        }\n\
    \        for (int i = 0; i < constraint_count; i++) {\n            basis[i] =\
    \ variable_count + i;\n            table[i][artificial_col()] = T(-1);\n     \
    \       table[i][rhs_col()] = b[i];\n        }\n        for (int j = 0; j < variable_count;\
    \ j++) {\n            nonbasis[j] = j;\n            table[objective_row()][j]\
    \ = -c[j];\n        }\n        nonbasis[artificial_col()] = artificial_id();\n\
    \        table[auxiliary_row()][artificial_col()] = T(1);\n    }\n\n    int objective_row()\
    \ const { return constraint_count; }\n    int auxiliary_row() const { return constraint_count\
    \ + 1; }\n    int artificial_col() const { return variable_count; }\n    int rhs_col()\
    \ const { return variable_count + 1; }\n    int artificial_id() const { return\
    \ -1; }\n\n    T normalize(T x) const {\n        return simplex_abs(x) <= eps\
    \ ? T() : x;\n    }\n\n    bool less_with_tie(int row, int lhs, int rhs) const\
    \ {\n        if (table[row][lhs] < table[row][rhs] - eps) return true;\n     \
    \   if (table[row][rhs] < table[row][lhs] - eps) return false;\n        return\
    \ nonbasis[lhs] < nonbasis[rhs];\n    }\n\n    bool better_leaving_row(int lhs,\
    \ int rhs, int entering_col) const {\n        T lhs_ratio = table[lhs][rhs_col()]\
    \ / table[lhs][entering_col];\n        T rhs_ratio = table[rhs][rhs_col()] / table[rhs][entering_col];\n\
    \        if (lhs_ratio < rhs_ratio - eps) return true;\n        if (rhs_ratio\
    \ < lhs_ratio - eps) return false;\n        return basis[lhs] < basis[rhs];\n\
    \    }\n\n    void pivot(int leaving_row, int entering_col) {\n        T inverse\
    \ = T(1) / table[leaving_row][entering_col];\n        for (int i = 0; i < constraint_count\
    \ + 2; i++) {\n            if (i == leaving_row) continue;\n            for (int\
    \ j = 0; j < variable_count + 2; j++) {\n                if (j == entering_col)\
    \ continue;\n                table[i][j] -= table[leaving_row][j] * table[i][entering_col]\
    \ * inverse;\n            }\n        }\n        for (int j = 0; j < variable_count\
    \ + 2; j++) {\n            if (j != entering_col) table[leaving_row][j] *= inverse;\n\
    \        }\n        for (int i = 0; i < constraint_count + 2; i++) {\n       \
    \     if (i != leaving_row) table[i][entering_col] *= -inverse;\n        }\n \
    \       table[leaving_row][entering_col] = inverse;\n        std::swap(basis[leaving_row],\
    \ nonbasis[entering_col]);\n    }\n\n    bool run_simplex(int row) {\n       \
    \ while (true) {\n            int entering_col = -1;\n            for (int j =\
    \ 0; j <= variable_count; j++) {\n                if (nonbasis[j] == artificial_id())\
    \ continue;\n                if (entering_col == -1 || less_with_tie(row, j, entering_col))\
    \ entering_col = j;\n            }\n            if (entering_col == -1 || table[row][entering_col]\
    \ >= -eps) return true;\n\n            int leaving_row = -1;\n            for\
    \ (int i = 0; i < constraint_count; i++) {\n                if (table[i][entering_col]\
    \ <= eps) continue;\n                if (leaving_row == -1 || better_leaving_row(i,\
    \ leaving_row, entering_col)) {\n                    leaving_row = i;\n      \
    \          }\n            }\n            if (leaving_row == -1) return false;\n\
    \            pivot(leaving_row, entering_col);\n        }\n    }\n\n    bool make_feasible()\
    \ {\n        int leaving_row = 0;\n        for (int i = 1; i < constraint_count;\
    \ i++) {\n            if (table[i][rhs_col()] < table[leaving_row][rhs_col()])\
    \ leaving_row = i;\n        }\n        if (constraint_count == 0 || table[leaving_row][rhs_col()]\
    \ >= -eps) return true;\n\n        pivot(leaving_row, artificial_col());\n   \
    \     if (!run_simplex(auxiliary_row())) return false;\n        if (table[auxiliary_row()][rhs_col()]\
    \ < -eps) return false;\n\n        for (int i = 0; i < constraint_count; i++)\
    \ {\n            if (basis[i] != artificial_id()) continue;\n            int entering_col\
    \ = -1;\n            for (int j = 0; j <= variable_count; j++) {\n           \
    \     if (nonbasis[j] == artificial_id()) continue;\n                if (simplex_abs(table[i][j])\
    \ <= eps) continue;\n                if (entering_col == -1 || nonbasis[j] < nonbasis[entering_col])\
    \ entering_col = j;\n            }\n            if (entering_col != -1) pivot(i,\
    \ entering_col);\n        }\n        return true;\n    }\n\n    SimplexStatus\
    \ solve(std::vector<T>& variables, T& objective_value) {\n        if (!make_feasible())\
    \ return SimplexStatus::Infeasible;\n        if (!run_simplex(objective_row()))\
    \ return SimplexStatus::Unbounded;\n\n        variables.assign(variable_count,\
    \ T());\n        for (int i = 0; i < constraint_count; i++) {\n            if\
    \ (0 <= basis[i] && basis[i] < variable_count) {\n                variables[basis[i]]\
    \ = normalize(table[i][rhs_col()]);\n            }\n        }\n        objective_value\
    \ = normalize(table[objective_row()][rhs_col()]);\n        return SimplexStatus::Optimal;\n\
    \    }\n};\n\n}  // namespace detail\n\ntemplate <class T>\nSimplexResult<T> simplex_maximize(const\
    \ std::vector<std::vector<T>>& a, const std::vector<T>& b,\n                 \
    \                 const std::vector<T>& c, T eps = T(1e-10)) {\n    static_assert(std::is_floating_point_v<T>,\
    \ \"simplex requires a floating-point type\");\n    assert(int(a.size()) == int(b.size()));\n\
    \    for (const auto& row : a) assert(int(row.size()) == int(c.size()));\n   \
    \ assert(eps > T());\n\n    SimplexResult<T> result;\n    result.status = SimplexStatus::Infeasible;\n\
    \    result.objective_value = std::numeric_limits<T>::quiet_NaN();\n    result.variables.assign(c.size(),\
    \ T());\n\n    detail::SimplexTableau<T> solver(a, b, c, eps);\n    result.status\
    \ = solver.solve(result.variables, result.objective_value);\n    if (result.status\
    \ == SimplexStatus::Infeasible) {\n        result.objective_value = std::numeric_limits<T>::quiet_NaN();\n\
    \    } else if (result.status == SimplexStatus::Unbounded) {\n        result.objective_value\
    \ = std::numeric_limits<T>::infinity();\n    }\n    return result;\n}\n\ntemplate\
    \ <class T>\nSimplexResult<T> simplex_minimize(const std::vector<std::vector<T>>&\
    \ a, const std::vector<T>& b,\n                                  const std::vector<T>&\
    \ c, T eps = T(1e-10)) {\n    std::vector<T> negated = c;\n    for (T& x : negated)\
    \ x = -x;\n    auto result = simplex_maximize(a, b, negated, eps);\n    if (result.status\
    \ == SimplexStatus::Optimal) {\n        result.objective_value = -result.objective_value;\n\
    \    } else if (result.status == SimplexStatus::Unbounded) {\n        result.objective_value\
    \ = -std::numeric_limits<T>::infinity();\n    }\n    return result;\n}\n\ntemplate\
    \ <class T>\nSimplexResult<T> simplex(const std::vector<std::vector<T>>& a, const\
    \ std::vector<T>& b,\n                         const std::vector<T>& c, T eps\
    \ = T(1e-10)) {\n    return simplex_maximize(a, b, c, eps);\n}\n\n}  // namespace\
    \ opt\n}  // namespace m1une\n\n#endif  // M1UNE_OPTIMIZATION_SIMPLEX_HPP\n"
  dependsOn: []
  isVerificationFile: false
  path: optimization/simplex.hpp
  requiredBy:
  - optimization/integer_lp.hpp
  - optimization/all.hpp
  timestamp: '2026-07-07 14:26:59+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/optimization/integer_lp.test.cpp
  - verify/optimization/project_selection.test.cpp
  - verify/optimization/simplex.test.cpp
documentation_of: optimization/simplex.hpp
layout: document
title: Simplex Algorithm
---

## Overview

`simplex_maximize(a, b, c)` solves a linear programming problem in standard
inequality form:

$$
\begin{array}{ll}
\text{maximize} & c^T x \\
\text{subject to} & A x \le b \\
& x \ge 0
\end{array}
$$

The implementation uses two-phase simplex, so constraints with negative
right-hand sides are allowed and infeasible problems are detected.

`simplex_minimize(a, b, c)` solves the corresponding minimization problem with
the same constraints by maximizing the negated objective. `simplex(a, b, c)` is
an alias of `simplex_maximize(a, b, c)`.

## Interface

The inputs are:

| Argument | Type | Meaning |
| --- | --- | --- |
| `a` | `std::vector<std::vector<T>>` | Constraint matrix `A`. |
| `b` | `std::vector<T>` | Right-hand side vector. Constraint `i` is `a[i] * x <= b[i]`. |
| `c` | `std::vector<T>` | Objective coefficients. |
| `eps` | `T` | Optional tolerance. The default is `1e-10`. |

`a.size()` must equal `b.size()`, and every row of `a` must have
`c.size()` entries. `T` must be a floating-point type, such as `double` or
`long double`.

`SimplexStatus` has these values:

| Value | Meaning |
| --- | --- |
| `SimplexStatus::Optimal` | A finite optimum was found. |
| `SimplexStatus::Infeasible` | No vector satisfies all constraints. |
| `SimplexStatus::Unbounded` | The objective is unbounded in the requested direction. |

`SimplexResult<T>` contains these members:

| Member / Method | Type / Signature | Meaning |
| --- | --- | --- |
| `status` | `SimplexStatus` | Solver status. |
| `objective_value` | `T` | Optimal objective value when `status` is `Optimal`. |
| `variables` | `std::vector<T>` | Optimal variable values when `status` is `Optimal`. |
| `is_optimal` | `bool is_optimal() const` | Returns whether the status is `Optimal`. |
| `is_infeasible` | `bool is_infeasible() const` | Returns whether the status is `Infeasible`. |
| `is_unbounded` | `bool is_unbounded() const` | Returns whether the status is `Unbounded`. |

## Functions

| Function | Signature | Description | Complexity |
| --- | --- | --- | --- |
| `simplex_maximize` | `template <class T> SimplexResult<T> simplex_maximize(const std::vector<std::vector<T>>& a, const std::vector<T>& b, const std::vector<T>& c, T eps = T(1e-10))` | Maximizes `c^T x` subject to `A x <= b` and `x >= 0`. | $O(P \cdot H \cdot W)$ where $P$ is the number of pivots, $H$ = `b.size()`, and $W$ = `c.size()`. Simplex has exponential worst-case behavior. |
| `simplex_minimize` | `template <class T> SimplexResult<T> simplex_minimize(const std::vector<std::vector<T>>& a, const std::vector<T>& b, const std::vector<T>& c, T eps = T(1e-10))` | Minimizes `c^T x` under the same constraints. | Same as above. |
| `simplex` | `template <class T> SimplexResult<T> simplex(const std::vector<std::vector<T>>& a, const std::vector<T>& b, const std::vector<T>& c, T eps = T(1e-10))` | Alias of `simplex_maximize`. | Same as above. |

## Example

```cpp
#include "optimization/simplex.hpp"
#include <iostream>
#include <vector>

int main() {
    std::vector<std::vector<long double>> a = {
        {1, 1},
        {1, 0},
        {0, 1},
    };
    std::vector<long double> b = {4, 2, 3};
    std::vector<long double> c = {3, 2};

    auto result = m1une::opt::simplex_maximize(a, b, c);
    if (result.is_optimal()) {
        std::cout << result.objective_value << "\n";  // 10
        std::cout << result.variables[0] << " " << result.variables[1] << "\n";
    }
}
```
