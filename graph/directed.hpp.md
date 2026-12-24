---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: algo/sequence/two_best_by_color.hpp
    title: Two best candidates of distinct colors
  - icon: ':heavy_check_mark:'
    path: graph/bellman_ford.hpp
    title: Bellman-Ford
  - icon: ':heavy_check_mark:'
    path: graph/bfs.hpp
    title: BFS
  - icon: ':heavy_check_mark:'
    path: graph/bipartite.hpp
    title: Bipartite Graph
  - icon: ':heavy_check_mark:'
    path: graph/colored_dijkstra.hpp
    title: Multi-source Dijkstra by source color
  - icon: ':heavy_check_mark:'
    path: graph/counting_eulerian_circuits.hpp
    title: Counting Eulerian Circuits
  - icon: ':heavy_check_mark:'
    path: graph/cow_game.hpp
    title: Cow Game (Difference Constraints)
  - icon: ':heavy_check_mark:'
    path: graph/cycle_detection.hpp
    title: Cycle Detection
  - icon: ':heavy_check_mark:'
    path: graph/dag.hpp
    title: DAG Algorithms
  - icon: ':heavy_check_mark:'
    path: graph/dag_longest_path.hpp
    title: DAG Longest Path
  - icon: ':heavy_check_mark:'
    path: graph/dag_path_count.hpp
    title: DAG Path Count
  - icon: ':heavy_check_mark:'
    path: graph/dag_path_cover.hpp
    title: Minimum DAG Path Cover
  - icon: ':heavy_check_mark:'
    path: graph/dag_reachability.hpp
    title: DAG Reachability and Transitive Reduction
  - icon: ':heavy_check_mark:'
    path: graph/dag_shortest_path.hpp
    title: DAG Shortest Path
  - icon: ':heavy_check_mark:'
    path: graph/dfs.hpp
    title: DFS
  - icon: ':heavy_check_mark:'
    path: graph/dijkstra.hpp
    title: Dijkstra
  - icon: ':heavy_check_mark:'
    path: graph/directed_mst.hpp
    title: Directed Minimum Spanning Tree
  - icon: ':heavy_check_mark:'
    path: graph/eulerian_trail.hpp
    title: Eulerian Trail
  - icon: ':heavy_check_mark:'
    path: graph/functional_graph.hpp
    title: Functional Graph
  - icon: ':heavy_check_mark:'
    path: graph/graph.hpp
    title: Graph
  - icon: ':heavy_check_mark:'
    path: graph/implicit_shortest_path.hpp
    title: Implicit Shortest Paths
  - icon: ':heavy_check_mark:'
    path: graph/incremental_scc.hpp
    title: Incremental Strongly Connected Components
  - icon: ':heavy_check_mark:'
    path: graph/k_shortest_walk.hpp
    title: K-Shortest Walk
  - icon: ':heavy_check_mark:'
    path: graph/labeled_bfs.hpp
    title: Labeled BFS
  - icon: ':heavy_check_mark:'
    path: graph/matrix_tree_theorem.hpp
    title: Matrix-Tree Theorem
  - icon: ':heavy_check_mark:'
    path: graph/order_constraints.hpp
    title: Strict and Non-strict Order Constraints
  - icon: ':heavy_check_mark:'
    path: graph/scc.hpp
    title: Strongly Connected Components
  - icon: ':heavy_check_mark:'
    path: graph/shortest_path.hpp
    title: Shortest Path
  - icon: ':heavy_check_mark:'
    path: graph/topological_sort.hpp
    title: Topological Sort
  - icon: ':heavy_check_mark:'
    path: graph/tree/detail/level_ancestor.hpp
    title: graph/tree/detail/level_ancestor.hpp
  - icon: ':heavy_check_mark:'
    path: graph/two_sat.hpp
    title: Two-Satisfiability
  - icon: ':heavy_check_mark:'
    path: graph/warshall_floyd.hpp
    title: Warshall-Floyd
  - icon: ':heavy_check_mark:'
    path: graph/zero_one_bfs.hpp
    title: 0-1 BFS
  - icon: ':heavy_check_mark:'
    path: math/matrix/linear_algebra.hpp
    title: Matrix Linear Algebra
  - icon: ':heavy_check_mark:'
    path: math/matrix/matrix.hpp
    title: Dense Matrix
  - icon: ':heavy_check_mark:'
    path: utilities/detail/bit_shift.hpp
    title: utilities/detail/bit_shift.hpp
  - icon: ':heavy_check_mark:'
    path: utilities/dynamic_bitset.hpp
    title: Dynamic Bitset
  _extendedRequiredBy:
  - icon: ':heavy_check_mark:'
    path: graph/all.hpp
    title: Graph All
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/graph/graph_algorithms.test.cpp
    title: verify/graph/graph_algorithms.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/range_edge_graph.test.cpp
    title: verify/graph/range_edge_graph.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 1 \"graph/directed.hpp\"\n\n\n\n#line 1 \"graph/counting_eulerian_circuits.hpp\"\
    \n\n\n\n#include <utility>\n#include <vector>\n\n#line 1 \"graph/matrix_tree_theorem.hpp\"\
    \n\n\n\n#include <cassert>\n#line 7 \"graph/matrix_tree_theorem.hpp\"\n\n#line\
    \ 1 \"math/matrix/linear_algebra.hpp\"\n\n\n\n#include <optional>\n#include <type_traits>\n\
    #line 7 \"math/matrix/linear_algebra.hpp\"\n\n#line 1 \"math/matrix/matrix.hpp\"\
    \n\n\n\n#line 5 \"math/matrix/matrix.hpp\"\n#include <cstddef>\n#include <cstdint>\n\
    #line 10 \"math/matrix/matrix.hpp\"\n\nnamespace m1une {\nnamespace matrix {\n\
    \ntemplate <class T>\nclass Matrix {\n   private:\n    static_assert(!std::is_same_v<T,\
    \ bool>, \"Use BitMatrix for matrices over GF(2)\");\n    int _rows;\n    int\
    \ _cols;\n    std::vector<T> _data;\n\n    static std::size_t storage_size(int\
    \ rows, int cols) {\n        assert(rows >= 0);\n        assert(cols >= 0);\n\
    \        return std::size_t(rows) * std::size_t(cols);\n    }\n\n   public:\n\
    \    using value_type = T;\n\n    Matrix() : _rows(0), _cols(0) {}\n\n    Matrix(int\
    \ rows, int cols, const T& value = T())\n        : _rows(rows), _cols(cols), _data(storage_size(rows,\
    \ cols), value) {}\n\n    Matrix(int rows, int cols, std::vector<T> values)\n\
    \        : _rows(rows), _cols(cols), _data(std::move(values)) {\n        assert(rows\
    \ >= 0);\n        assert(cols >= 0);\n        assert(_data.size() == std::size_t(rows)\
    \ * std::size_t(cols));\n    }\n\n    explicit Matrix(const std::vector<std::vector<T>>&\
    \ values)\n        : _rows(int(values.size())), _cols(values.empty() ? 0 : int(values[0].size())),\n\
    \          _data(storage_size(_rows, _cols)) {\n        for (int row = 0; row\
    \ < _rows; row++) {\n            assert(int(values[std::size_t(row)].size()) ==\
    \ _cols);\n            for (int col = 0; col < _cols; col++) {\n             \
    \   (*this)[row][col] = values[std::size_t(row)][std::size_t(col)];\n        \
    \    }\n        }\n    }\n\n    int rows() const {\n        return _rows;\n  \
    \  }\n\n    int cols() const {\n        return _cols;\n    }\n\n    bool empty()\
    \ const {\n        return _rows == 0 || _cols == 0;\n    }\n\n    std::vector<T>&\
    \ data() {\n        return _data;\n    }\n\n    const std::vector<T>& data() const\
    \ {\n        return _data;\n    }\n\n    T* operator[](int row) {\n        assert(0\
    \ <= row && row < _rows);\n        return _data.data() + std::size_t(row) * std::size_t(_cols);\n\
    \    }\n\n    const T* operator[](int row) const {\n        assert(0 <= row &&\
    \ row < _rows);\n        return _data.data() + std::size_t(row) * std::size_t(_cols);\n\
    \    }\n\n    T& operator()(int row, int col) {\n        assert(0 <= col && col\
    \ < _cols);\n        return (*this)[row][col];\n    }\n\n    const T& operator()(int\
    \ row, int col) const {\n        assert(0 <= col && col < _cols);\n        return\
    \ (*this)[row][col];\n    }\n\n    static Matrix identity(int size) {\n      \
    \  assert(size >= 0);\n        Matrix result(size, size);\n        for (int i\
    \ = 0; i < size; i++) result[i][i] = T(1);\n        return result;\n    }\n\n\
    \    Matrix transposed() const {\n        Matrix result(_cols, _rows);\n     \
    \   for (int row = 0; row < _rows; row++) {\n            for (int col = 0; col\
    \ < _cols; col++) {\n                result[col][row] = (*this)[row][col];\n \
    \           }\n        }\n        return result;\n    }\n\n    void swap_rows(int\
    \ first, int second) {\n        assert(0 <= first && first < _rows);\n       \
    \ assert(0 <= second && second < _rows);\n        if (first == second) return;\n\
    \        for (int col = 0; col < _cols; col++) {\n            std::swap((*this)[first][col],\
    \ (*this)[second][col]);\n        }\n    }\n\n    Matrix& operator+=(const Matrix&\
    \ rhs) {\n        assert(_rows == rhs._rows && _cols == rhs._cols);\n        for\
    \ (std::size_t i = 0; i < _data.size(); i++) _data[i] += rhs._data[i];\n     \
    \   return *this;\n    }\n\n    Matrix& operator-=(const Matrix& rhs) {\n    \
    \    assert(_rows == rhs._rows && _cols == rhs._cols);\n        for (std::size_t\
    \ i = 0; i < _data.size(); i++) _data[i] -= rhs._data[i];\n        return *this;\n\
    \    }\n\n    Matrix& operator*=(const T& scalar) {\n        for (T& value : _data)\
    \ value *= scalar;\n        return *this;\n    }\n\n    Matrix& operator/=(const\
    \ T& scalar) {\n        for (T& value : _data) value /= scalar;\n        return\
    \ *this;\n    }\n\n    Matrix& operator*=(const Matrix& rhs) {\n        return\
    \ *this = *this * rhs;\n    }\n\n    Matrix operator+() const {\n        return\
    \ *this;\n    }\n\n    Matrix operator-() const {\n        Matrix result = *this;\n\
    \        for (T& value : result._data) value = T() - value;\n        return result;\n\
    \    }\n\n    friend Matrix operator+(Matrix lhs, const Matrix& rhs) {\n     \
    \   return lhs += rhs;\n    }\n\n    friend Matrix operator-(Matrix lhs, const\
    \ Matrix& rhs) {\n        return lhs -= rhs;\n    }\n\n    friend Matrix operator*(Matrix\
    \ lhs, const T& rhs) {\n        return lhs *= rhs;\n    }\n\n    friend Matrix\
    \ operator*(const T& lhs, Matrix rhs) {\n        return rhs *= lhs;\n    }\n\n\
    \    friend Matrix operator/(Matrix lhs, const T& rhs) {\n        return lhs /=\
    \ rhs;\n    }\n\n    friend Matrix operator*(const Matrix& lhs, const Matrix&\
    \ rhs) {\n        assert(lhs._cols == rhs._rows);\n        Matrix result(lhs._rows,\
    \ rhs._cols);\n        for (int row = 0; row < lhs._rows; row++) {\n         \
    \   T* output = result[row];\n            for (int middle = 0; middle < lhs._cols;\
    \ middle++) {\n                const T coefficient = lhs[row][middle];\n     \
    \           if (coefficient == T()) continue;\n                const T* input\
    \ = rhs[middle];\n                for (int col = 0; col < rhs._cols; col++) {\n\
    \                    output[col] += coefficient * input[col];\n              \
    \  }\n            }\n        }\n        return result;\n    }\n\n    friend std::vector<T>\
    \ operator*(const Matrix& lhs, const std::vector<T>& rhs) {\n        assert(lhs._cols\
    \ == int(rhs.size()));\n        std::vector<T> result(std::size_t(lhs._rows));\n\
    \        for (int row = 0; row < lhs._rows; row++) {\n            T value = T();\n\
    \            for (int col = 0; col < lhs._cols; col++) {\n                value\
    \ += lhs[row][col] * rhs[std::size_t(col)];\n            }\n            result[std::size_t(row)]\
    \ = value;\n        }\n        return result;\n    }\n\n    friend std::vector<T>\
    \ operator*(const std::vector<T>& lhs, const Matrix& rhs) {\n        assert(int(lhs.size())\
    \ == rhs._rows);\n        std::vector<T> result(std::size_t(rhs._cols));\n   \
    \     for (int row = 0; row < rhs._rows; row++) {\n            if (lhs[std::size_t(row)]\
    \ == T()) continue;\n            for (int col = 0; col < rhs._cols; col++) {\n\
    \                result[std::size_t(col)] += lhs[std::size_t(row)] * rhs[row][col];\n\
    \            }\n        }\n        return result;\n    }\n\n    bool operator==(const\
    \ Matrix& rhs) const {\n        return _rows == rhs._rows && _cols == rhs._cols\
    \ && _data == rhs._data;\n    }\n\n    bool operator!=(const Matrix& rhs) const\
    \ {\n        return !(*this == rhs);\n    }\n\n    Matrix pow(std::uint64_t exponent)\
    \ const {\n        assert(_rows == _cols);\n        Matrix result = identity(_rows);\n\
    \        Matrix base = *this;\n        while (exponent > 0) {\n            if\
    \ (exponent & 1) result *= base;\n            exponent >>= 1;\n            if\
    \ (exponent > 0) base *= base;\n        }\n        return result;\n    }\n};\n\
    \n}  // namespace matrix\n}  // namespace m1une\n\n\n#line 9 \"math/matrix/linear_algebra.hpp\"\
    \n\nnamespace m1une {\nnamespace matrix {\n\ntemplate <class T>\nconstexpr T default_epsilon()\
    \ {\n    if constexpr (std::is_floating_point_v<T>) {\n        return T(1e-10);\n\
    \    } else {\n        return T();\n    }\n}\n\nnamespace detail {\n\ntemplate\
    \ <class T>\nT matrix_abs(T value) {\n    return value < T() ? T() - value : value;\n\
    }\n\ntemplate <class T>\nbool is_zero(const T& value, const T& eps) {\n    if\
    \ constexpr (std::is_floating_point_v<T>) {\n        return matrix_abs(value)\
    \ <= eps;\n    } else {\n        (void)eps;\n        return value == T();\n  \
    \  }\n}\n\ntemplate <class T>\nint choose_pivot(const Matrix<T>& matrix, int first_row,\
    \ int col, const T& eps) {\n    int pivot = -1;\n    if constexpr (std::is_floating_point_v<T>)\
    \ {\n        for (int row = first_row; row < matrix.rows(); row++) {\n       \
    \     if (is_zero(matrix[row][col], eps)) continue;\n            if (pivot ==\
    \ -1 || matrix_abs(matrix[pivot][col]) < matrix_abs(matrix[row][col])) {\n   \
    \             pivot = row;\n            }\n        }\n    } else {\n        for\
    \ (int row = first_row; row < matrix.rows(); row++) {\n            if (!is_zero(matrix[row][col],\
    \ eps)) {\n                pivot = row;\n                break;\n            }\n\
    \        }\n    }\n    return pivot;\n}\n\ntemplate <class T>\nstd::vector<int>\
    \ row_reduce(Matrix<T>& matrix, int pivot_col_limit, const T& eps,\n         \
    \                   bool reduced) {\n    std::vector<int> pivot_columns;\n   \
    \ int pivot_row = 0;\n    for (int col = 0; col < pivot_col_limit && pivot_row\
    \ < matrix.rows(); col++) {\n        int pivot = choose_pivot(matrix, pivot_row,\
    \ col, eps);\n        if (pivot == -1) continue;\n        matrix.swap_rows(pivot_row,\
    \ pivot);\n\n        const T pivot_value = matrix[pivot_row][col];\n        if\
    \ (reduced) {\n            for (int j = col; j < matrix.cols(); j++) matrix[pivot_row][j]\
    \ /= pivot_value;\n        }\n\n        const int first_row = reduced ? 0 : pivot_row\
    \ + 1;\n        for (int row = first_row; row < matrix.rows(); row++) {\n    \
    \        if (row == pivot_row || is_zero(matrix[row][col], eps)) continue;\n \
    \           T factor = matrix[row][col];\n            if (!reduced) factor /=\
    \ pivot_value;\n            matrix[row][col] = T();\n            for (int j =\
    \ col + 1; j < matrix.cols(); j++) {\n                matrix[row][j] -= factor\
    \ * matrix[pivot_row][j];\n            }\n        }\n\n        pivot_columns.push_back(col);\n\
    \        pivot_row++;\n    }\n\n    if constexpr (std::is_floating_point_v<T>)\
    \ {\n        for (T& value : matrix.data()) {\n            if (is_zero(value,\
    \ eps)) value = T();\n        }\n    }\n    return pivot_columns;\n}\n\n}  //\
    \ namespace detail\n\ntemplate <class T>\nstruct RowReduction {\n    Matrix<T>\
    \ matrix;\n    std::vector<int> pivot_columns;\n\n    int rank() const {\n   \
    \     return int(pivot_columns.size());\n    }\n};\n\ntemplate <class T>\nRowReduction<T>\
    \ reduced_row_echelon_form(Matrix<T> matrix,\n                               \
    \          T eps = default_epsilon<T>()) {\n    RowReduction<T> result;\n    result.pivot_columns\
    \ = detail::row_reduce(matrix, matrix.cols(), eps, true);\n    result.matrix =\
    \ std::move(matrix);\n    return result;\n}\n\ntemplate <class T>\nint matrix_rank(Matrix<T>\
    \ matrix, T eps = default_epsilon<T>()) {\n    return int(detail::row_reduce(matrix,\
    \ matrix.cols(), eps, false).size());\n}\n\ntemplate <class T>\nT determinant(Matrix<T>\
    \ matrix, T eps = default_epsilon<T>()) {\n    assert(matrix.rows() == matrix.cols());\n\
    \    const int size = matrix.rows();\n    T result = T(1);\n    bool negate =\
    \ false;\n\n    for (int col = 0; col < size; col++) {\n        int pivot = detail::choose_pivot(matrix,\
    \ col, col, eps);\n        if (pivot == -1) return T();\n        if (pivot !=\
    \ col) {\n            matrix.swap_rows(pivot, col);\n            negate = !negate;\n\
    \        }\n\n        const T pivot_value = matrix[col][col];\n        result\
    \ *= pivot_value;\n        for (int row = col + 1; row < size; row++) {\n    \
    \        if (detail::is_zero(matrix[row][col], eps)) continue;\n            const\
    \ T factor = matrix[row][col] / pivot_value;\n            matrix[row][col] = T();\n\
    \            for (int j = col + 1; j < size; j++) {\n                matrix[row][j]\
    \ -= factor * matrix[col][j];\n            }\n        }\n    }\n    return negate\
    \ ? T() - result : result;\n}\n\ntemplate <class T>\nstd::optional<Matrix<T>>\
    \ inverse(const Matrix<T>& matrix,\n                                 T eps = default_epsilon<T>())\
    \ {\n    assert(matrix.rows() == matrix.cols());\n    const int size = matrix.rows();\n\
    \    Matrix<T> augmented(size, size * 2);\n    for (int row = 0; row < size; row++)\
    \ {\n        for (int col = 0; col < size; col++) {\n            augmented[row][col]\
    \ = matrix[row][col];\n        }\n        augmented[row][size + row] = T(1);\n\
    \    }\n\n    const std::vector<int> pivots = detail::row_reduce(augmented, size,\
    \ eps, true);\n    if (int(pivots.size()) != size) return std::nullopt;\n\n  \
    \  Matrix<T> result(size, size);\n    for (int row = 0; row < size; row++) {\n\
    \        for (int col = 0; col < size; col++) {\n            result[row][col]\
    \ = augmented[row][size + col];\n        }\n    }\n    return result;\n}\n\ntemplate\
    \ <class T>\nstruct LinearSystemResult {\n    bool consistent = false;\n    std::vector<T>\
    \ particular_solution;\n    std::vector<std::vector<T>> nullspace_basis;\n   \
    \ std::vector<int> pivot_columns;\n\n    int rank() const {\n        return int(pivot_columns.size());\n\
    \    }\n\n    int nullity() const {\n        return consistent ? int(nullspace_basis.size())\
    \ : 0;\n    }\n\n    bool has_unique_solution() const {\n        return consistent\
    \ && nullspace_basis.empty();\n    }\n};\n\ntemplate <class T>\nLinearSystemResult<T>\
    \ solve_linear_system(const Matrix<T>& coefficients,\n                       \
    \                   const std::vector<T>& constants,\n                       \
    \                   T eps = default_epsilon<T>()) {\n    assert(coefficients.rows()\
    \ == int(constants.size()));\n    const int equation_count = coefficients.rows();\n\
    \    const int variable_count = coefficients.cols();\n    Matrix<T> augmented(equation_count,\
    \ variable_count + 1);\n    for (int row = 0; row < equation_count; row++) {\n\
    \        for (int col = 0; col < variable_count; col++) {\n            augmented[row][col]\
    \ = coefficients[row][col];\n        }\n        augmented[row][variable_count]\
    \ = constants[std::size_t(row)];\n    }\n\n    LinearSystemResult<T> result;\n\
    \    result.pivot_columns =\n        detail::row_reduce(augmented, variable_count,\
    \ eps, true);\n\n    for (int row = result.rank(); row < equation_count; row++)\
    \ {\n        bool zero_left = true;\n        for (int col = 0; col < variable_count;\
    \ col++) {\n            if (!detail::is_zero(augmented[row][col], eps)) {\n  \
    \              zero_left = false;\n                break;\n            }\n   \
    \     }\n        if (zero_left && !detail::is_zero(augmented[row][variable_count],\
    \ eps)) {\n            return result;\n        }\n    }\n\n    result.consistent\
    \ = true;\n    result.particular_solution.assign(std::size_t(variable_count),\
    \ T());\n    std::vector<bool> is_pivot(std::size_t(variable_count), false);\n\
    \    for (int row = 0; row < result.rank(); row++) {\n        const int col =\
    \ result.pivot_columns[std::size_t(row)];\n        is_pivot[std::size_t(col)]\
    \ = true;\n        result.particular_solution[std::size_t(col)] = augmented[row][variable_count];\n\
    \    }\n\n    for (int free_col = 0; free_col < variable_count; free_col++) {\n\
    \        if (is_pivot[std::size_t(free_col)]) continue;\n        std::vector<T>\
    \ direction(static_cast<std::size_t>(variable_count));\n        direction[std::size_t(free_col)]\
    \ = T(1);\n        for (int row = 0; row < result.rank(); row++) {\n         \
    \   const int pivot_col = result.pivot_columns[std::size_t(row)];\n          \
    \  direction[std::size_t(pivot_col)] = T() - augmented[row][free_col];\n     \
    \   }\n        result.nullspace_basis.push_back(std::move(direction));\n    }\n\
    \    return result;\n}\n\n}  // namespace matrix\n}  // namespace m1une\n\n\n\
    #line 1 \"graph/graph.hpp\"\n\n\n\n#include <algorithm>\n#include <array>\n#line\
    \ 7 \"graph/graph.hpp\"\n#include <limits>\n#line 10 \"graph/graph.hpp\"\n\nnamespace\
    \ m1une {\nnamespace graph {\n\ntemplate <class T = int>\nstruct Edge {\n    using\
    \ cost_type = T;\n\n    int from;\n    int to;\n    T cost;\n    int id;\n   \
    \ bool alive;\n\n    Edge() : from(-1), to(-1), cost(T()), id(-1), alive(true)\
    \ {}\n    Edge(int from_, int to_, T cost_ = T(1), int id_ = -1, bool alive_ =\
    \ true)\n        : from(from_), to(to_), cost(cost_), id(id_), alive(alive_) {}\n\
    \n    int other(int v) const {\n        assert(v == from || v == to);\n      \
    \  return from ^ to ^ v;\n    }\n};\n\ntemplate <class T = int>\nstruct Graph\
    \ {\n    using edge_type = Edge<T>;\n    using cost_type = T;\n\n   private:\n\
    \    struct EdgePositions {\n        std::array<std::pair<int, int>, 2> value{};\n\
    \        int size = 0;\n\n        void push_back(std::pair<int, int> position)\
    \ {\n            assert(size < 2);\n            value[size++] = position;\n  \
    \      }\n    };\n\n    int _n;\n    int _edge_count;\n    std::vector<std::vector<edge_type>>\
    \ _g;\n    std::vector<EdgePositions> _edge_positions;\n\n   public:\n    Graph()\
    \ : _n(0), _edge_count(0) {}\n    explicit Graph(int n) : _n(n), _edge_count(0),\
    \ _g(n) {\n        assert(0 <= n);\n    }\n\n    int size() const {\n        return\
    \ _n;\n    }\n\n    bool empty() const {\n        return _n == 0;\n    }\n\n \
    \   int edge_count() const {\n        return _edge_count;\n    }\n\n    int add_vertex()\
    \ {\n        _g.emplace_back();\n        return _n++;\n    }\n\n    int add_directed_edge(int\
    \ from, int to, T cost = T(1)) {\n        assert(0 <= from && from < _n);\n  \
    \      assert(0 <= to && to < _n);\n        assert(_edge_count < std::numeric_limits<int>::max());\n\
    \        int id = _edge_count++;\n        int idx = int(_g[from].size());\n  \
    \      _g[from].push_back(edge_type(from, to, cost, id));\n        _edge_positions.emplace_back();\n\
    \        _edge_positions.back().push_back({from, idx});\n        return id;\n\
    \    }\n\n    int add_edge(int u, int v, T cost = T(1)) {\n        assert(0 <=\
    \ u && u < _n);\n        assert(0 <= v && v < _n);\n        assert(_edge_count\
    \ < std::numeric_limits<int>::max());\n        int id = _edge_count++;\n     \
    \   int u_idx = int(_g[u].size());\n        _g[u].push_back(edge_type(u, v, cost,\
    \ id));\n        int v_idx = int(_g[v].size());\n        _g[v].push_back(edge_type(v,\
    \ u, cost, id));\n        _edge_positions.emplace_back();\n        _edge_positions.back().push_back({u,\
    \ u_idx});\n        _edge_positions.back().push_back({v, v_idx});\n        return\
    \ id;\n    }\n\n    // Rebuild the edge-id index after sorting, including both\
    \ arcs of a loop.\n    template <class Compare>\n    void sort_adjacency(Compare\
    \ comp) {\n        for (auto& arcs : _g) std::sort(arcs.begin(), arcs.end(), comp);\n\
    \        for (auto& positions : _edge_positions) positions.size = 0;\n       \
    \ for (int v = 0; v < _n; ++v) {\n            for (int i = 0; i < int(_g[v].size());\
    \ ++i) {\n                _edge_positions[_g[v][i].id].push_back({v, i});\n  \
    \          }\n        }\n    }\n\n    void set_edge_alive(int id, bool alive)\
    \ {\n        assert(0 <= id && id < _edge_count);\n        for (int i = 0; i <\
    \ _edge_positions[id].size; ++i) {\n            auto [v, idx] = _edge_positions[id].value[i];\n\
    \            _g[v][idx].alive = alive;\n        }\n    }\n\n    void erase_edge(int\
    \ id) {\n        set_edge_alive(id, false);\n    }\n\n    void revive_edge(int\
    \ id) {\n        set_edge_alive(id, true);\n    }\n\n    bool is_edge_alive(int\
    \ id) const {\n        assert(0 <= id && id < _edge_count);\n        assert(_edge_positions[id].size\
    \ != 0);\n        auto [v, idx] = _edge_positions[id].value[0];\n        return\
    \ _g[v][idx].alive;\n    }\n\n    const std::vector<edge_type>& operator[](int\
    \ v) const {\n        assert(0 <= v && v < _n);\n        return _g[v];\n    }\n\
    \n    std::vector<edge_type>& operator[](int v) {\n        assert(0 <= v && v\
    \ < _n);\n        return _g[v];\n    }\n\n    const std::vector<std::vector<edge_type>>&\
    \ adjacency() const {\n        return _g;\n    }\n\n    std::vector<std::vector<edge_type>>&\
    \ adjacency() {\n        return _g;\n    }\n\n    std::vector<edge_type> edges(bool\
    \ include_inactive = false) const {\n        std::vector<edge_type> result;\n\
    \        result.reserve(_edge_count);\n        std::vector<char> used(_edge_count,\
    \ false);\n        for (int v = 0; v < _n; v++) {\n            for (const auto&\
    \ e : _g[v]) {\n                if (!include_inactive && !e.alive) continue;\n\
    \                if (0 <= e.id && e.id < _edge_count) {\n                    if\
    \ (used[e.id]) continue;\n                    used[e.id] = true;\n           \
    \     }\n                result.push_back(e);\n            }\n        }\n    \
    \    return result;\n    }\n\n    Graph reversed() const {\n        Graph result(_n);\n\
    \        result._edge_count = _edge_count;\n        result._edge_positions.assign(_edge_count,\
    \ {});\n        for (int v = 0; v < _n; v++) {\n            for (const auto& e\
    \ : _g[v]) {\n                int idx = int(result._g[e.to].size());\n       \
    \         result._g[e.to].push_back(edge_type(e.to, e.from, e.cost, e.id, e.alive));\n\
    \                if (0 <= e.id && e.id < _edge_count) result._edge_positions[e.id].push_back({e.to,\
    \ idx});\n            }\n        }\n        return result;\n    }\n};\n\n}  //\
    \ namespace graph\n}  // namespace m1une\n\n\n#line 10 \"graph/matrix_tree_theorem.hpp\"\
    \n\nnamespace m1une {\nnamespace graph {\n\nnamespace matrix_tree_detail {\n\n\
    inline int minor_index(int vertex, int removed) {\n    assert(vertex != removed);\n\
    \    return vertex < removed ? vertex : vertex - 1;\n}\n\ntemplate <class Weight>\n\
    void assert_edge_incidence(const Graph<Weight>& graph, int expected) {\n#ifndef\
    \ NDEBUG\n    std::vector<int> incidence(graph.edge_count(), 0);\n    for (int\
    \ vertex = 0; vertex < graph.size(); vertex++) {\n        for (const Edge<Weight>&\
    \ edge : graph[vertex]) {\n            if (!edge.alive) continue;\n          \
    \  assert(0 <= edge.id && edge.id < graph.edge_count());\n            incidence[edge.id]++;\n\
    \        }\n    }\n    for (int count : incidence) {\n        if (count != 0)\
    \ assert(count == expected);\n    }\n#else\n    (void)graph;\n    (void)expected;\n\
    #endif\n}\n\ntemplate <class Field>\nvoid add_arc(matrix::Matrix<Field>& minor,\
    \ int row, int col, int root, const Field& weight) {\n    if (row == root || row\
    \ == col) return;\n    const int index = minor_index(row, root);\n    minor[index][index]\
    \ += weight;\n    if (col != root) minor[index][minor_index(col, root)] -= weight;\n\
    }\n\ntemplate <class Field, class Weight>\nField count_arborescences(\n    const\
    \ Graph<Weight>& graph,\n    int root,\n    bool outward\n) {\n    const int n\
    \ = graph.size();\n    assert(0 <= root && root < n);\n    assert_edge_incidence(graph,\
    \ 1);\n\n    matrix::Matrix<Field> minor(n - 1, n - 1);\n    for (int vertex =\
    \ 0; vertex < n; vertex++) {\n        for (const Edge<Weight>& edge : graph[vertex])\
    \ {\n            if (!edge.alive || edge.from == edge.to) continue;\n        \
    \    const int row = outward ? edge.to : edge.from;\n            const int col\
    \ = outward ? edge.from : edge.to;\n            add_arc(minor, row, col, root,\
    \ Field(edge.cost));\n        }\n    }\n    return matrix::determinant(std::move(minor));\n\
    }\n\n}  // namespace matrix_tree_detail\n\n// Returns the total weight of all\
    \ undirected spanning trees. The weight of a\n// tree is the product of its edge\
    \ costs.\ntemplate <class Field, class Weight>\nField count_spanning_trees(const\
    \ Graph<Weight>& graph) {\n    const int n = graph.size();\n    assert(n > 0);\n\
    \    matrix_tree_detail::assert_edge_incidence(graph, 2);\n\n    const int removed\
    \ = n - 1;\n    matrix::Matrix<Field> minor(n - 1, n - 1);\n    for (int vertex\
    \ = 0; vertex < n; vertex++) {\n        for (const Edge<Weight>& edge : graph[vertex])\
    \ {\n            if (!edge.alive || edge.from >= edge.to) continue;\n        \
    \    const int from = edge.from;\n            const int to = edge.to;\n      \
    \      const Field weight(edge.cost);\n\n            if (from != removed) {\n\
    \                const int reduced_from = matrix_tree_detail::minor_index(from,\
    \ removed);\n                minor[reduced_from][reduced_from] += weight;\n  \
    \          }\n            if (to != removed) {\n                const int reduced_to\
    \ = matrix_tree_detail::minor_index(to, removed);\n                minor[reduced_to][reduced_to]\
    \ += weight;\n            }\n            if (from != removed && to != removed)\
    \ {\n                const int reduced_from = matrix_tree_detail::minor_index(from,\
    \ removed);\n                const int reduced_to = matrix_tree_detail::minor_index(to,\
    \ removed);\n                minor[reduced_from][reduced_to] -= weight;\n    \
    \            minor[reduced_to][reduced_from] -= weight;\n            }\n     \
    \   }\n    }\n    return matrix::determinant(std::move(minor));\n}\n\n// Counts\
    \ directed spanning trees whose edges point away from root, so every\n// vertex\
    \ is reachable from root.\ntemplate <class Field, class Weight>\nField count_out_arborescences(const\
    \ Graph<Weight>& graph, int root) {\n    return matrix_tree_detail::count_arborescences<Field>(graph,\
    \ root, true);\n}\n\n// Counts directed spanning trees whose edges point toward\
    \ root, so root is\n// reachable from every vertex.\ntemplate <class Field, class\
    \ Weight>\nField count_in_arborescences(const Graph<Weight>& graph, int root)\
    \ {\n    return matrix_tree_detail::count_arborescences<Field>(graph, root, false);\n\
    }\n\n}  // namespace graph\n}  // namespace m1une\n\n\n#line 8 \"graph/counting_eulerian_circuits.hpp\"\
    \n\nnamespace m1une {\nnamespace graph {\n\n// Directed, edge-labelled circuits\
    \ up to cyclic shift. Edge costs are ignored.\ntemplate <class Field, class Weight>\n\
    Field count_eulerian_circuits(const Graph<Weight>& graph) {\n    matrix_tree_detail::assert_edge_incidence(graph,\
    \ 1);\n    const int n = graph.size();\n    std::vector<int> in(n), out(n), index(n,\
    \ -1);\n    for (int v = 0; v < n; v++) {\n        for (const auto& edge : graph[v])\
    \ {\n            if (!edge.alive) continue;\n            out[v]++;\n         \
    \   in[edge.to]++;\n        }\n    }\n\n    // BEST theorem. Only vertices incident\
    \ to live edges belong in the minor.\n    int size = 0;\n    Field ways(1);\n\
    \    for (int v = 0; v < n; v++) {\n        if (in[v] != out[v]) return Field(0);\n\
    \        if (out[v] == 0) continue;\n        index[v] = size++;\n        for (int\
    \ i = 2; i < out[v]; i++) ways *= Field(i);\n    }\n    if (size <= 1) return\
    \ ways;\n\n    matrix::Matrix<Field> minor(size - 1, size - 1);\n    for (int\
    \ v = 0; v < n; v++) {\n        for (const auto& edge : graph[v]) {\n        \
    \    if (!edge.alive) continue;\n            matrix_tree_detail::add_arc(minor,\
    \ index[v], index[edge.to], 0, Field(1));\n        }\n    }\n    return ways *\
    \ matrix::determinant(std::move(minor));\n}\n\n}  // namespace graph\n}  // namespace\
    \ m1une\n\n\n#line 1 \"graph/cycle_detection.hpp\"\n\n\n\n#line 7 \"graph/cycle_detection.hpp\"\
    \n\n#line 9 \"graph/cycle_detection.hpp\"\n\nnamespace m1une {\nnamespace graph\
    \ {\n\nstruct Cycle {\n    std::vector<int> vertices;\n    std::vector<int> edge_ids;\n\
    \n    bool empty() const {\n        return vertices.empty();\n    }\n};\n\ninline\
    \ Cycle restore_cycle(int from, int to, int closing_edge, const std::vector<int>&\
    \ parent,\n                           const std::vector<int>& parent_edge) {\n\
    \    Cycle result;\n    result.vertices.push_back(to);\n\n    std::vector<int>\
    \ middle_vertices;\n    std::vector<int> middle_edges;\n    for (int v = from;\
    \ v != to; v = parent[v]) {\n        middle_vertices.push_back(v);\n        middle_edges.push_back(parent_edge[v]);\n\
    \    }\n    std::reverse(middle_vertices.begin(), middle_vertices.end());\n  \
    \  std::reverse(middle_edges.begin(), middle_edges.end());\n\n    result.vertices.insert(result.vertices.end(),\
    \ middle_vertices.begin(), middle_vertices.end());\n    result.vertices.push_back(to);\n\
    \    result.edge_ids.insert(result.edge_ids.end(), middle_edges.begin(), middle_edges.end());\n\
    \    result.edge_ids.push_back(closing_edge);\n    return result;\n}\n\ntemplate\
    \ <class T>\nCycle find_directed_cycle(const Graph<T>& g) {\n    int n = g.size();\n\
    \    std::vector<int> color(n, 0), parent(n, -1), parent_edge(n, -1);\n    struct\
    \ Frame {\n        int vertex;\n        std::size_t next_edge;\n    };\n\n   \
    \ std::vector<Frame> stack;\n    stack.reserve(n);\n    for (int start = 0; start\
    \ < n; start++) {\n        if (color[start] != 0) continue;\n        color[start]\
    \ = 1;\n        stack.push_back(Frame{start, 0});\n        while (!stack.empty())\
    \ {\n            Frame& frame = stack.back();\n            const int vertex =\
    \ frame.vertex;\n            const auto& adjacency = g[vertex];\n            while\
    \ (\n                frame.next_edge < adjacency.size() &&\n                !adjacency[frame.next_edge].alive\n\
    \            ) {\n                frame.next_edge++;\n            }\n        \
    \    if (frame.next_edge == adjacency.size()) {\n                color[vertex]\
    \ = 2;\n                stack.pop_back();\n                continue;\n       \
    \     }\n\n            const auto& edge = adjacency[frame.next_edge++];\n    \
    \        const int to = edge.to;\n            const int edge_id = edge.id;\n \
    \           if (color[to] == 0) {\n                parent[to] = vertex;\n    \
    \            parent_edge[to] = edge_id;\n                color[to] = 1;\n    \
    \            stack.push_back(Frame{to, 0});\n            } else if (color[to]\
    \ == 1) {\n                return restore_cycle(vertex, to, edge_id, parent, parent_edge);\n\
    \            }\n        }\n    }\n    return Cycle();\n}\n\ntemplate <class T>\n\
    Cycle find_undirected_cycle(const Graph<T>& g) {\n    int n = g.size();\n    std::vector<int>\
    \ color(n, 0), parent(n, -1), parent_edge(n, -1);\n    struct Frame {\n      \
    \  int vertex;\n        std::size_t next_edge;\n    };\n\n    std::vector<Frame>\
    \ stack;\n    stack.reserve(n);\n    for (int start = 0; start < n; start++) {\n\
    \        if (color[start] != 0) continue;\n        color[start] = 1;\n       \
    \ stack.push_back(Frame{start, 0});\n        while (!stack.empty()) {\n      \
    \      Frame& frame = stack.back();\n            const int vertex = frame.vertex;\n\
    \            const auto& adjacency = g[vertex];\n            while (\n       \
    \         frame.next_edge < adjacency.size() &&\n                (\n         \
    \           !adjacency[frame.next_edge].alive ||\n                    adjacency[frame.next_edge].id\
    \ == parent_edge[vertex]\n                )\n            ) {\n               \
    \ frame.next_edge++;\n            }\n            if (frame.next_edge == adjacency.size())\
    \ {\n                color[vertex] = 2;\n                stack.pop_back();\n \
    \               continue;\n            }\n\n            const auto& edge = adjacency[frame.next_edge++];\n\
    \            const int to = edge.to;\n            const int edge_id = edge.id;\n\
    \            if (color[to] == 0) {\n                parent[to] = vertex;\n   \
    \             parent_edge[to] = edge_id;\n                color[to] = 1;\n   \
    \             stack.push_back(Frame{to, 0});\n            } else if (color[to]\
    \ == 1) {\n                return restore_cycle(vertex, to, edge_id, parent, parent_edge);\n\
    \            }\n        }\n    }\n    return Cycle();\n}\n\n}  // namespace graph\n\
    }  // namespace m1une\n\n\n#line 1 \"graph/dag.hpp\"\n\n\n\n#line 1 \"graph/dag_longest_path.hpp\"\
    \n\n\n\n#line 9 \"graph/dag_longest_path.hpp\"\n\n#line 1 \"graph/topological_sort.hpp\"\
    \n\n\n\n#line 5 \"graph/topological_sort.hpp\"\n#include <queue>\n#line 7 \"graph/topological_sort.hpp\"\
    \n\n#line 9 \"graph/topological_sort.hpp\"\n\nnamespace m1une {\nnamespace graph\
    \ {\n\ntemplate <class T>\nstd::optional<std::vector<int>> topological_sort(const\
    \ Graph<T>& g) {\n    int n = g.size();\n    std::vector<int> indeg(n, 0);\n \
    \   for (int v = 0; v < n; v++) {\n        for (const auto& e : g[v]) {\n    \
    \        if (!e.alive) continue;\n            indeg[e.to]++;\n        }\n    }\n\
    \n    std::queue<int> que;\n    for (int v = 0; v < n; v++) {\n        if (indeg[v]\
    \ == 0) que.push(v);\n    }\n\n    std::vector<int> order;\n    order.reserve(n);\n\
    \    while (!que.empty()) {\n        int v = que.front();\n        que.pop();\n\
    \        order.push_back(v);\n        for (const auto& e : g[v]) {\n         \
    \   if (!e.alive) continue;\n            indeg[e.to]--;\n            if (indeg[e.to]\
    \ == 0) que.push(e.to);\n        }\n    }\n\n    if (int(order.size()) != n) return\
    \ std::nullopt;\n    return order;\n}\n\ntemplate <class T>\nbool is_dag(const\
    \ Graph<T>& g) {\n    return topological_sort(g).has_value();\n}\n\n}  // namespace\
    \ graph\n}  // namespace m1une\n\n\n#line 12 \"graph/dag_longest_path.hpp\"\n\n\
    namespace m1une {\nnamespace graph {\n\ntemplate <class T>\nstruct DagLongestPathResult\
    \ {\n    std::vector<T> dist;\n    std::vector<int> parent;\n    std::vector<int>\
    \ parent_edge;\n    std::vector<int> topological_order;\n    T neg_inf;\n\n  \
    \  std::vector<bool> reached;\n\n    bool reachable(int v) const {\n        assert(0\
    \ <= v && v < int(dist.size()));\n        return reached[v];\n    }\n\n    std::vector<int>\
    \ path(int t) const {\n        assert(reachable(t));\n        std::vector<int>\
    \ result;\n        for (int v = t; v != -1; v = parent[v]) result.push_back(v);\n\
    \        std::reverse(result.begin(), result.end());\n        return result;\n\
    \    }\n};\n\ntemplate <class T>\nstd::optional<DagLongestPathResult<T>> dag_longest_path(\n\
    \    const Graph<T>& g,\n    const std::vector<int>& sources,\n    T neg_inf =\
    \ std::numeric_limits<T>::lowest() / T(4)\n) {\n    const int n = g.size();\n\
    \    auto order = topological_sort(g);\n    if (!order) return std::nullopt;\n\
    \n    DagLongestPathResult<T> result;\n    result.dist.assign(n, neg_inf);\n \
    \   result.reached.assign(n, false);\n    result.parent.assign(n, -1);\n    result.parent_edge.assign(n,\
    \ -1);\n    result.topological_order = *order;\n    result.neg_inf = neg_inf;\n\
    \n    for (int s : sources) {\n        assert(0 <= s && s < n);\n        result.reached[s]\
    \ = true;\n        result.dist[s] = T(0);\n    }\n\n    for (int v : *order) {\n\
    \        if (!result.reached[v]) continue;\n        for (const auto& e : g[v])\
    \ {\n            if (!e.alive) continue;\n            T nd = result.dist[v] +\
    \ e.cost;\n            if (result.reached[e.to] && result.dist[e.to] >= nd) continue;\n\
    \            result.reached[e.to] = true;\n            result.dist[e.to] = nd;\n\
    \            result.parent[e.to] = v;\n            result.parent_edge[e.to] =\
    \ e.id;\n        }\n    }\n\n    return result;\n}\n\ntemplate <class T>\nstd::optional<DagLongestPathResult<T>>\
    \ dag_longest_path(\n    const Graph<T>& g,\n    int s,\n    T neg_inf = std::numeric_limits<T>::lowest()\
    \ / T(4)\n) {\n    return dag_longest_path(g, std::vector<int>{s}, neg_inf);\n\
    }\n\n}  // namespace graph\n}  // namespace m1une\n\n\n#line 1 \"graph/dag_path_count.hpp\"\
    \n\n\n\n#line 7 \"graph/dag_path_count.hpp\"\n\n#line 10 \"graph/dag_path_count.hpp\"\
    \n\nnamespace m1une {\nnamespace graph {\n\ntemplate <class Count = long long,\
    \ class T>\nstd::optional<std::vector<Count>> dag_path_count(\n    const Graph<T>&\
    \ g,\n    const std::vector<int>& sources\n) {\n    const int n = g.size();\n\
    \    auto order = topological_sort(g);\n    if (!order) return std::nullopt;\n\
    \n    std::vector<Count> ways(n, Count(0));\n    std::vector<char> used_source(n,\
    \ false);\n    for (int s : sources) {\n        assert(0 <= s && s < n);\n   \
    \     if (used_source[s]) continue;\n        used_source[s] = true;\n        ways[s]\
    \ += Count(1);\n    }\n\n    for (int v : *order) {\n        for (const auto&\
    \ e : g[v]) {\n            if (e.alive) ways[e.to] += ways[v];\n        }\n  \
    \  }\n    return ways;\n}\n\ntemplate <class Count = long long, class T>\nstd::optional<std::vector<Count>>\
    \ dag_path_count(const Graph<T>& g, int s) {\n    return dag_path_count<Count>(g,\
    \ std::vector<int>{s});\n}\n\n}  // namespace graph\n}  // namespace m1une\n\n\
    \n#line 1 \"graph/dag_path_cover.hpp\"\n\n\n\n#line 7 \"graph/dag_path_cover.hpp\"\
    \n\n#line 1 \"graph/bipartite.hpp\"\n\n\n\n#line 13 \"graph/bipartite.hpp\"\n\n\
    #line 15 \"graph/bipartite.hpp\"\n\nnamespace m1une {\nnamespace graph {\n\nstruct\
    \ BipartiteResult {\n    bool is_bipartite;\n    std::vector<int> color;\n   \
    \ std::vector<int> left_vertices;\n    std::vector<int> right_vertices;\n    std::vector<int>\
    \ left_id;\n    std::vector<int> right_id;\n};\n\ntemplate <class T>\nBipartiteResult\
    \ bipartite(const Graph<T>& g) {\n    int n = g.size();\n    BipartiteResult result;\n\
    \    result.is_bipartite = true;\n    result.color.assign(n, -1);\n    result.left_id.assign(n,\
    \ -1);\n    result.right_id.assign(n, -1);\n\n    std::vector<std::vector<int>>\
    \ adjacency(n);\n    for (const auto& e : g.edges()) {\n        adjacency[e.from].push_back(e.to);\n\
    \        adjacency[e.to].push_back(e.from);\n    }\n\n    std::queue<int> que;\n\
    \    for (int s = 0; s < n; s++) {\n        if (result.color[s] != -1) continue;\n\
    \        result.color[s] = 0;\n        que.push(s);\n        while (!que.empty())\
    \ {\n            int v = que.front();\n            que.pop();\n            for\
    \ (int to : adjacency[v]) {\n                if (result.color[to] == -1) {\n \
    \                   result.color[to] = result.color[v] ^ 1;\n                \
    \    que.push(to);\n                } else if (result.color[to] == result.color[v])\
    \ {\n                    result.is_bipartite = false;\n                    return\
    \ result;\n                }\n            }\n        }\n    }\n\n    for (int\
    \ v = 0; v < n; v++) {\n        if (result.color[v] == 0) {\n            result.left_id[v]\
    \ = int(result.left_vertices.size());\n            result.left_vertices.push_back(v);\n\
    \        } else {\n            result.right_id[v] = int(result.right_vertices.size());\n\
    \            result.right_vertices.push_back(v);\n        }\n    }\n\n    return\
    \ result;\n}\n\ntemplate <class T>\nbool is_bipartite(const Graph<T>& g) {\n \
    \   return bipartite(g).is_bipartite;\n}\n\nstruct BipartiteVertexSet {\n    std::vector<int>\
    \ left;\n    std::vector<int> right;\n\n    int size() const {\n        return\
    \ int(left.size() + right.size());\n    }\n};\n\nstruct BipartiteMatching {\n\
    \    struct Edge {\n        int left;\n        int right;\n        int id;\n \
    \       bool alive;\n    };\n\n    struct Pair {\n        int left;\n        int\
    \ right;\n        int edge_id;\n    };\n\n   private:\n    int _left_size;\n \
    \   int _right_size;\n    std::vector<Edge> _edges;\n    std::vector<std::vector<int>>\
    \ _adj;\n    std::vector<std::vector<int>> _radj;\n    std::vector<int> _left_match;\n\
    \    std::vector<int> _right_match;\n    std::vector<int> _left_match_edge;\n\
    \    std::vector<int> _right_match_edge;\n    bool _calculated;\n\n    void invalidate()\
    \ {\n        _calculated = false;\n    }\n\n    void ensure_matching() {\n   \
    \     if (!_calculated) max_matching();\n    }\n\n   public:\n    BipartiteMatching()\
    \ : BipartiteMatching(0, 0) {}\n\n    BipartiteMatching(int left_size, int right_size)\n\
    \        : _left_size(left_size),\n          _right_size(right_size),\n      \
    \    _adj(left_size),\n          _radj(right_size),\n          _left_match(left_size,\
    \ -1),\n          _right_match(right_size, -1),\n          _left_match_edge(left_size,\
    \ -1),\n          _right_match_edge(right_size, -1),\n          _calculated(false)\
    \ {\n        assert(0 <= left_size);\n        assert(0 <= right_size);\n    }\n\
    \n    int left_size() const {\n        return _left_size;\n    }\n\n    int right_size()\
    \ const {\n        return _right_size;\n    }\n\n    int edge_count() const {\n\
    \        return int(_edges.size());\n    }\n\n    int add_edge(int left, int right)\
    \ {\n        assert(0 <= left && left < _left_size);\n        assert(0 <= right\
    \ && right < _right_size);\n        int id = int(_edges.size());\n        _edges.push_back(Edge{left,\
    \ right, id, true});\n        _adj[left].push_back(id);\n        _radj[right].push_back(id);\n\
    \        invalidate();\n        return id;\n    }\n\n    Edge get_edge(int i)\
    \ const {\n        assert(0 <= i && i < int(_edges.size()));\n        return _edges[i];\n\
    \    }\n\n    std::vector<Edge> edges(bool include_inactive = false) const {\n\
    \        std::vector<Edge> result;\n        result.reserve(_edges.size());\n \
    \       for (const auto& e : _edges) {\n            if (include_inactive || e.alive)\
    \ result.push_back(e);\n        }\n        return result;\n    }\n\n    void set_edge_alive(int\
    \ id, bool alive) {\n        assert(0 <= id && id < int(_edges.size()));\n   \
    \     _edges[id].alive = alive;\n        invalidate();\n    }\n\n    void erase_edge(int\
    \ id) {\n        set_edge_alive(id, false);\n    }\n\n    void revive_edge(int\
    \ id) {\n        set_edge_alive(id, true);\n    }\n\n    bool is_edge_alive(int\
    \ id) const {\n        assert(0 <= id && id < int(_edges.size()));\n        return\
    \ _edges[id].alive;\n    }\n\n    int max_matching() {\n        _left_match.assign(_left_size,\
    \ -1);\n        _right_match.assign(_right_size, -1);\n        _left_match_edge.assign(_left_size,\
    \ -1);\n        _right_match_edge.assign(_right_size, -1);\n\n        std::vector<int>\
    \ dist(_left_size);\n        auto bfs = [&]() -> bool {\n            std::queue<int>\
    \ que;\n            bool found = false;\n            for (int l = 0; l < _left_size;\
    \ l++) {\n                if (_left_match[l] == -1) {\n                    dist[l]\
    \ = 0;\n                    que.push(l);\n                } else {\n         \
    \           dist[l] = -1;\n                }\n            }\n\n            while\
    \ (!que.empty()) {\n                int l = que.front();\n                que.pop();\n\
    \                for (int id : _adj[l]) {\n                    const auto& e =\
    \ _edges[id];\n                    if (!e.alive) continue;\n                 \
    \   int next_left = _right_match[e.right];\n                    if (next_left\
    \ == -1) {\n                        found = true;\n                    } else\
    \ if (dist[next_left] == -1) {\n                        dist[next_left] = dist[l]\
    \ + 1;\n                        que.push(next_left);\n                    }\n\
    \                }\n            }\n            return found;\n        };\n\n \
    \       struct Frame {\n            int left, next;\n        };\n        std::vector<Frame>\
    \ path;\n        auto augment = [&](int root) {\n            path.clear();\n \
    \           path.push_back({root, 0});\n            while (!path.empty()) {\n\
    \                auto& frame = path.back();\n                const int l = frame.left;\n\
    \                if (frame.next == int(_adj[l].size())) {\n                  \
    \  dist[l] = -1;\n                    path.pop_back();\n                    continue;\n\
    \                }\n                const auto& e = _edges[_adj[l][frame.next++]];\n\
    \                if (!e.alive) continue;\n                const int next_left\
    \ = _right_match[e.right];\n                if (next_left != -1) {\n         \
    \           if (dist[next_left] == dist[l] + 1) path.push_back({next_left, 0});\n\
    \                    continue;\n                }\n                // Each frame's\
    \ last inspected edge belongs to this augmenting path.\n                for (const\
    \ auto& step : path) {\n                    const int id = _adj[step.left][step.next\
    \ - 1];\n                    const int r = _edges[id].right;\n               \
    \     _left_match[step.left] = r;\n                    _right_match[r] = step.left;\n\
    \                    _left_match_edge[step.left] = _right_match_edge[r] = id;\n\
    \                }\n                return true;\n            }\n            return\
    \ false;\n        };\n\n        int result = 0;\n        while (bfs()) {\n   \
    \         for (int l = 0; l < _left_size; l++) {\n                if (_left_match[l]\
    \ == -1 && augment(l)) result++;\n            }\n        }\n\n        _calculated\
    \ = true;\n        return result;\n    }\n\n    int matching_size() {\n      \
    \  ensure_matching();\n        int result = 0;\n        for (int right : _left_match)\
    \ {\n            if (right != -1) result++;\n        }\n        return result;\n\
    \    }\n\n    std::vector<int> left_match() {\n        ensure_matching();\n  \
    \      return _left_match;\n    }\n\n    std::vector<int> right_match() {\n  \
    \      ensure_matching();\n        return _right_match;\n    }\n\n    std::vector<Pair>\
    \ matching() {\n        ensure_matching();\n        std::vector<Pair> result;\n\
    \        for (int l = 0; l < _left_size; l++) {\n            if (_left_match[l]\
    \ != -1) result.push_back(Pair{l, _left_match[l], _left_match_edge[l]});\n   \
    \     }\n        return result;\n    }\n\n    BipartiteVertexSet minimum_vertex_cover()\
    \ {\n        ensure_matching();\n\n        std::vector<char> visited_left(_left_size,\
    \ false), visited_right(_right_size, false);\n        std::queue<int> que;\n \
    \       for (int l = 0; l < _left_size; l++) {\n            if (_left_match[l]\
    \ == -1) {\n                visited_left[l] = true;\n                que.push(l);\n\
    \            }\n        }\n\n        while (!que.empty()) {\n            int l\
    \ = que.front();\n            que.pop();\n            for (int id : _adj[l]) {\n\
    \                const auto& e = _edges[id];\n                if (!e.alive ||\
    \ _left_match_edge[l] == id || visited_right[e.right]) continue;\n           \
    \     visited_right[e.right] = true;\n                int next_left = _right_match[e.right];\n\
    \                if (next_left != -1 && !visited_left[next_left]) {\n        \
    \            visited_left[next_left] = true;\n                    que.push(next_left);\n\
    \                }\n            }\n        }\n\n        BipartiteVertexSet result;\n\
    \        for (int l = 0; l < _left_size; l++) {\n            if (!visited_left[l])\
    \ result.left.push_back(l);\n        }\n        for (int r = 0; r < _right_size;\
    \ r++) {\n            if (visited_right[r]) result.right.push_back(r);\n     \
    \   }\n        return result;\n    }\n\n    BipartiteVertexSet maximum_independent_set()\
    \ {\n        auto cover = minimum_vertex_cover();\n        std::vector<char> in_left_cover(_left_size,\
    \ false), in_right_cover(_right_size, false);\n        for (int l : cover.left)\
    \ in_left_cover[l] = true;\n        for (int r : cover.right) in_right_cover[r]\
    \ = true;\n\n        BipartiteVertexSet result;\n        for (int l = 0; l < _left_size;\
    \ l++) {\n            if (!in_left_cover[l]) result.left.push_back(l);\n     \
    \   }\n        for (int r = 0; r < _right_size; r++) {\n            if (!in_right_cover[r])\
    \ result.right.push_back(r);\n        }\n        return result;\n    }\n\n   \
    \ std::optional<std::vector<int>> minimum_edge_cover() {\n        ensure_matching();\n\
    \n        std::vector<int> result;\n        std::vector<char> covered_left(_left_size,\
    \ false), covered_right(_right_size, false);\n        std::vector<char> used_edge(_edges.size(),\
    \ false);\n\n        auto use_edge = [&](int id) {\n            if (used_edge[id])\
    \ return;\n            used_edge[id] = true;\n            result.push_back(id);\n\
    \            covered_left[_edges[id].left] = true;\n            covered_right[_edges[id].right]\
    \ = true;\n        };\n\n        for (int l = 0; l < _left_size; l++) {\n    \
    \        if (_left_match_edge[l] != -1) use_edge(_left_match_edge[l]);\n     \
    \   }\n\n        for (int l = 0; l < _left_size; l++) {\n            if (covered_left[l])\
    \ continue;\n            int id = -1;\n            for (int edge_id : _adj[l])\
    \ {\n                if (_edges[edge_id].alive) {\n                    id = edge_id;\n\
    \                    break;\n                }\n            }\n            if\
    \ (id == -1) return std::nullopt;\n            use_edge(id);\n        }\n\n  \
    \      for (int r = 0; r < _right_size; r++) {\n            if (covered_right[r])\
    \ continue;\n            int id = -1;\n            for (int edge_id : _radj[r])\
    \ {\n                if (_edges[edge_id].alive) {\n                    id = edge_id;\n\
    \                    break;\n                }\n            }\n            if\
    \ (id == -1) return std::nullopt;\n            use_edge(id);\n        }\n\n  \
    \      return result;\n    }\n};\n\nstruct BipartiteMatchingGraph {\n    BipartiteResult\
    \ parts;\n    BipartiteMatching matching;\n    std::vector<int> original_edge_id;\n\
    \n    int left_vertex(int left) const {\n        assert(0 <= left && left < int(parts.left_vertices.size()));\n\
    \        return parts.left_vertices[left];\n    }\n\n    int right_vertex(int\
    \ right) const {\n        assert(0 <= right && right < int(parts.right_vertices.size()));\n\
    \        return parts.right_vertices[right];\n    }\n\n    int original_edge(int\
    \ edge_id) const {\n        assert(0 <= edge_id && edge_id < int(original_edge_id.size()));\n\
    \        return original_edge_id[edge_id];\n    }\n};\n\ntemplate <class T>\n\
    std::optional<BipartiteMatchingGraph> make_bipartite_matching(const Graph<T>&\
    \ g) {\n    auto parts = bipartite(g);\n    if (!parts.is_bipartite) return std::nullopt;\n\
    \n    BipartiteMatchingGraph result;\n    result.parts = parts;\n    result.matching\
    \ = BipartiteMatching(int(parts.left_vertices.size()), int(parts.right_vertices.size()));\n\
    \n    for (const auto& e : g.edges()) {\n        int left, right;\n        if\
    \ (parts.color[e.from] == 0) {\n            left = parts.left_id[e.from];\n  \
    \          right = parts.right_id[e.to];\n        } else {\n            left =\
    \ parts.left_id[e.to];\n            right = parts.right_id[e.from];\n        }\n\
    \        int id = result.matching.add_edge(left, right);\n        if (int(result.original_edge_id.size())\
    \ <= id) result.original_edge_id.resize(id + 1);\n        result.original_edge_id[id]\
    \ = e.id;\n    }\n\n    return result;\n}\n\nstruct BipartiteEdgeColoringResult\
    \ {\n    int color_count;\n    std::vector<int> color;\n};\n\nnamespace detail\
    \ {\n\nstruct BipartiteEdgeColoringGroups {\n    int count;\n    std::vector<int>\
    \ group;\n};\n\ninline BipartiteEdgeColoringGroups group_vertices(\n    const\
    \ std::vector<int>& degree,\n    int maximum_degree\n) {\n    BipartiteEdgeColoringGroups\
    \ result;\n    result.count = 0;\n    result.group.assign(degree.size(), -1);\n\
    \    int current_degree = 0;\n    for (int vertex = 0; vertex < int(degree.size());\
    \ vertex++) {\n        if (degree[vertex] == 0) continue;\n        if (result.count\
    \ == 0 || current_degree + degree[vertex] > maximum_degree) {\n            result.count++;\n\
    \            current_degree = 0;\n        }\n        result.group[vertex] = result.count\
    \ - 1;\n        current_degree += degree[vertex];\n    }\n    return result;\n\
    }\n\nclass BipartiteEdgeColoringSolver {\n   private:\n    int _side_size;\n \
    \   int _original_edge_count;\n    std::vector<int> _left;\n    std::vector<int>\
    \ _right;\n    std::vector<int> _color;\n    std::vector<int> _used_stamp;\n \
    \   int _stamp;\n\n    int other_endpoint(int vertex, int edge) const {\n    \
    \    if (vertex < _side_size) return _side_size + _right[edge];\n        return\
    \ _left[edge];\n    }\n\n    std::vector<int> perfect_matching(const std::vector<int>&\
    \ edge_ids) const {\n        std::vector<std::vector<int>> adjacency(_side_size);\n\
    \        for (int edge : edge_ids) adjacency[_left[edge]].push_back(edge);\n\n\
    \        std::vector<int> right_match(_side_size, -1);\n        std::vector<int>\
    \ left_match_edge(_side_size, -1);\n        int matching_size = 0;\n        for\
    \ (int left = 0; left < _side_size; left++) {\n            for (int edge : adjacency[left])\
    \ {\n                int right = _right[edge];\n                if (right_match[right]\
    \ != -1) continue;\n                right_match[right] = left;\n             \
    \   left_match_edge[left] = edge;\n                matching_size++;\n        \
    \        break;\n            }\n        }\n\n        std::vector<int> distance(_side_size);\n\
    \        std::vector<int> next_edge(_side_size);\n        std::vector<int> left_stack;\n\
    \        std::vector<int> path_edges;\n        left_stack.reserve(_side_size);\n\
    \        path_edges.reserve(_side_size);\n\n        while (matching_size < _side_size)\
    \ {\n            std::queue<int> queue;\n            std::fill(distance.begin(),\
    \ distance.end(), -1);\n            for (int left = 0; left < _side_size; left++)\
    \ {\n                if (left_match_edge[left] != -1) continue;\n            \
    \    distance[left] = 0;\n                queue.push(left);\n            }\n\n\
    \            bool reachable_free_right = false;\n            while (!queue.empty())\
    \ {\n                int left = queue.front();\n                queue.pop();\n\
    \                for (int edge : adjacency[left]) {\n                    int next_left\
    \ = right_match[_right[edge]];\n                    if (next_left == -1) {\n \
    \                       reachable_free_right = true;\n                    } else\
    \ if (distance[next_left] == -1) {\n                        distance[next_left]\
    \ = distance[left] + 1;\n                        queue.push(next_left);\n    \
    \                }\n                }\n            }\n            assert(reachable_free_right);\n\
    \n            std::fill(next_edge.begin(), next_edge.end(), 0);\n            int\
    \ augmented = 0;\n            for (int root = 0; root < _side_size; root++) {\n\
    \                if (left_match_edge[root] != -1 || distance[root] == -1) continue;\n\
    \                left_stack.clear();\n                path_edges.clear();\n  \
    \              left_stack.push_back(root);\n                bool found = false;\n\
    \n                while (!left_stack.empty() && !found) {\n                  \
    \  int left = left_stack.back();\n                    bool advanced = false;\n\
    \                    while (next_edge[left] < int(adjacency[left].size())) {\n\
    \                        int edge = adjacency[left][next_edge[left]++];\n    \
    \                    int right = _right[edge];\n                        int next_left\
    \ = right_match[right];\n                        if (next_left == -1) {\n    \
    \                        left_match_edge[left] = edge;\n                     \
    \       right_match[right] = left;\n                            for (int index\
    \ = int(path_edges.size()) - 1; index >= 0; index--) {\n                     \
    \           int path_edge = path_edges[index];\n                             \
    \   int path_left = left_stack[index];\n                                left_match_edge[path_left]\
    \ = path_edge;\n                                right_match[_right[path_edge]]\
    \ = path_left;\n                            }\n                            found\
    \ = true;\n                            break;\n                        }\n   \
    \                     if (distance[next_left] != distance[left] + 1) continue;\n\
    \                        path_edges.push_back(edge);\n                       \
    \ left_stack.push_back(next_left);\n                        advanced = true;\n\
    \                        break;\n                    }\n                    if\
    \ (found || advanced) continue;\n                    distance[left] = -1;\n  \
    \                  left_stack.pop_back();\n                    if (path_edges.size()\
    \ == left_stack.size() && !path_edges.empty()) {\n                        path_edges.pop_back();\n\
    \                    }\n                }\n                if (found) augmented++;\n\
    \            }\n            assert(augmented > 0);\n            matching_size\
    \ += augmented;\n        }\n\n        return left_match_edge;\n    }\n\n    std::pair<std::vector<int>,\
    \ std::vector<int>> split_even(\n        const std::vector<int>& edge_ids\n  \
    \  ) {\n        std::vector<std::vector<int>> incidence(std::size_t(2) * _side_size);\n\
    \        for (int edge : edge_ids) {\n            incidence[_left[edge]].push_back(edge);\n\
    \            incidence[_side_size + _right[edge]].push_back(edge);\n        }\n\
    \n        _stamp++;\n        assert(_stamp > 0);\n        std::vector<int> next_edge(std::size_t(2)\
    \ * _side_size, 0);\n        std::vector<int> first;\n        std::vector<int>\
    \ second;\n        first.reserve(edge_ids.size() / 2);\n        second.reserve(edge_ids.size()\
    \ / 2);\n\n        for (int start = 0; start < 2 * _side_size; start++) {\n  \
    \          while (true) {\n                while (next_edge[start] < int(incidence[start].size())\
    \ &&\n                       _used_stamp[incidence[start][next_edge[start]]] ==\
    \ _stamp) {\n                    next_edge[start]++;\n                }\n    \
    \            if (next_edge[start] == int(incidence[start].size())) break;\n\n\
    \                int vertex = start;\n                bool parity = false;\n \
    \               do {\n                    while (next_edge[vertex] < int(incidence[vertex].size())\
    \ &&\n                           _used_stamp[incidence[vertex][next_edge[vertex]]]\
    \ == _stamp) {\n                        next_edge[vertex]++;\n               \
    \     }\n                    assert(next_edge[vertex] < int(incidence[vertex].size()));\n\
    \                    int edge = incidence[vertex][next_edge[vertex]++];\n    \
    \                _used_stamp[edge] = _stamp;\n                    if (!parity)\
    \ {\n                        first.push_back(edge);\n                    } else\
    \ {\n                        second.push_back(edge);\n                    }\n\
    \                    parity = !parity;\n                    vertex = other_endpoint(vertex,\
    \ edge);\n                } while (vertex != start);\n                assert(!parity);\n\
    \            }\n        }\n        assert(first.size() == second.size());\n  \
    \      return {std::move(first), std::move(second)};\n    }\n\n    void color_regular(const\
    \ std::vector<int>& edge_ids, int degree, int offset) {\n        assert(std::size_t(_side_size)\
    \ * std::size_t(degree) == edge_ids.size());\n        if (degree == 0) return;\n\
    \        if (degree == 1) {\n            for (int edge : edge_ids) {\n       \
    \         if (edge < _original_edge_count) _color[edge] = offset;\n          \
    \  }\n            return;\n        }\n\n        if (degree % 2 == 1) {\n     \
    \       std::vector<int> matching = perfect_matching(edge_ids);\n            _stamp++;\n\
    \            assert(_stamp > 0);\n            for (int edge : matching) {\n  \
    \              _used_stamp[edge] = _stamp;\n                if (edge < _original_edge_count)\
    \ _color[edge] = offset;\n            }\n            std::vector<int> remaining;\n\
    \            remaining.reserve(edge_ids.size() - matching.size());\n         \
    \   for (int edge : edge_ids) {\n                if (_used_stamp[edge] != _stamp)\
    \ remaining.push_back(edge);\n            }\n            color_regular(remaining,\
    \ degree - 1, offset + 1);\n            return;\n        }\n\n        auto [first,\
    \ second] = split_even(edge_ids);\n        color_regular(first, degree / 2, offset);\n\
    \        color_regular(second, degree / 2, offset + degree / 2);\n    }\n\n  \
    \ public:\n    BipartiteEdgeColoringSolver(\n        int side_size,\n        int\
    \ original_edge_count,\n        std::vector<int> left,\n        std::vector<int>\
    \ right\n    )\n        : _side_size(side_size),\n          _original_edge_count(original_edge_count),\n\
    \          _left(std::move(left)),\n          _right(std::move(right)),\n    \
    \      _color(original_edge_count, -1),\n          _used_stamp(_left.size(), 0),\n\
    \          _stamp(0) {}\n\n    std::vector<int> solve(int degree) {\n        std::vector<int>\
    \ edge_ids(_left.size());\n        for (int edge = 0; edge < int(edge_ids.size());\
    \ edge++) edge_ids[edge] = edge;\n        color_regular(edge_ids, degree, 0);\n\
    \        for (int color : _color) assert(0 <= color && color < degree);\n    \
    \    return _color;\n    }\n};\n\n}  // namespace detail\n\n// Returns an optimal\
    \ edge coloring of a bipartite multigraph.\ninline BipartiteEdgeColoringResult\
    \ bipartite_edge_coloring(\n    int left_size,\n    int right_size,\n    const\
    \ std::vector<std::pair<int, int>>& edges\n) {\n    assert(left_size >= 0);\n\
    \    assert(right_size >= 0);\n    assert(edges.size() <= std::size_t(std::numeric_limits<int>::max()));\n\
    \n    std::vector<int> left_degree(left_size, 0);\n    std::vector<int> right_degree(right_size,\
    \ 0);\n    int maximum_degree = 0;\n    for (auto [left, right] : edges) {\n \
    \       assert(0 <= left && left < left_size);\n        assert(0 <= right && right\
    \ < right_size);\n        left_degree[left]++;\n        right_degree[right]++;\n\
    \        maximum_degree = std::max(maximum_degree, left_degree[left]);\n     \
    \   maximum_degree = std::max(maximum_degree, right_degree[right]);\n    }\n\n\
    \    BipartiteEdgeColoringResult result;\n    result.color_count = maximum_degree;\n\
    \    if (edges.empty()) return result;\n\n    detail::BipartiteEdgeColoringGroups\
    \ left_groups =\n        detail::group_vertices(left_degree, maximum_degree);\n\
    \    detail::BipartiteEdgeColoringGroups right_groups =\n        detail::group_vertices(right_degree,\
    \ maximum_degree);\n    int side_size = std::max(left_groups.count, right_groups.count);\n\
    \n    std::vector<int> contracted_left;\n    std::vector<int> contracted_right;\n\
    \    contracted_left.reserve(std::size_t(3) * edges.size());\n    contracted_right.reserve(std::size_t(3)\
    \ * edges.size());\n    std::vector<int> contracted_left_degree(side_size, 0);\n\
    \    std::vector<int> contracted_right_degree(side_size, 0);\n    for (auto [left,\
    \ right] : edges) {\n        int contracted_left_vertex = left_groups.group[left];\n\
    \        int contracted_right_vertex = right_groups.group[right];\n        contracted_left.push_back(contracted_left_vertex);\n\
    \        contracted_right.push_back(contracted_right_vertex);\n        contracted_left_degree[contracted_left_vertex]++;\n\
    \        contracted_right_degree[contracted_right_vertex]++;\n    }\n\n    int\
    \ left = 0;\n    int right = 0;\n    while (true) {\n        while (left < side_size\
    \ && contracted_left_degree[left] == maximum_degree) left++;\n        while (right\
    \ < side_size && contracted_right_degree[right] == maximum_degree) right++;\n\
    \        if (left == side_size || right == side_size) break;\n        contracted_left.push_back(left);\n\
    \        contracted_right.push_back(right);\n        contracted_left_degree[left]++;\n\
    \        contracted_right_degree[right]++;\n    }\n    assert(left == side_size\
    \ && right == side_size);\n    assert(contracted_left.size() == std::size_t(side_size)\
    \ * std::size_t(maximum_degree));\n\n    detail::BipartiteEdgeColoringSolver solver(\n\
    \        side_size,\n        int(edges.size()),\n        std::move(contracted_left),\n\
    \        std::move(contracted_right)\n    );\n    result.color = solver.solve(maximum_degree);\n\
    \    return result;\n}\n\n}  // namespace graph\n}  // namespace m1une\n\n\n#line\
    \ 11 \"graph/dag_path_cover.hpp\"\n\nnamespace m1une {\nnamespace graph {\n\n\
    struct DagPathCoverResult {\n    std::vector<std::vector<int>> paths;\n    std::vector<std::vector<int>>\
    \ path_edge_ids;\n    std::vector<int> predecessor;\n    std::vector<int> successor;\n\
    \    std::vector<int> predecessor_edge;\n    std::vector<int> successor_edge;\n\
    \n    int size() const {\n        return int(paths.size());\n    }\n};\n\ntemplate\
    \ <class T>\nstd::optional<DagPathCoverResult> minimum_dag_path_cover(const Graph<T>&\
    \ g) {\n    const int n = g.size();\n    if (!topological_sort(g)) return std::nullopt;\n\
    \n    BipartiteMatching matching(n, n);\n    std::vector<int> original_edge_id;\n\
    \    for (int v = 0; v < n; v++) {\n        for (const auto& e : g[v]) {\n   \
    \         if (!e.alive) continue;\n            matching.add_edge(v, e.to);\n \
    \           original_edge_id.push_back(e.id);\n        }\n    }\n\n    DagPathCoverResult\
    \ result;\n    result.predecessor.assign(n, -1);\n    result.successor.assign(n,\
    \ -1);\n    result.predecessor_edge.assign(n, -1);\n    result.successor_edge.assign(n,\
    \ -1);\n    for (const auto& pair : matching.matching()) {\n        const int\
    \ edge_id = original_edge_id[pair.edge_id];\n        result.successor[pair.left]\
    \ = pair.right;\n        result.successor_edge[pair.left] = edge_id;\n       \
    \ result.predecessor[pair.right] = pair.left;\n        result.predecessor_edge[pair.right]\
    \ = edge_id;\n    }\n\n    int covered = 0;\n    for (int s = 0; s < n; s++) {\n\
    \        if (result.predecessor[s] != -1) continue;\n        result.paths.emplace_back();\n\
    \        result.path_edge_ids.emplace_back();\n        for (int v = s; v != -1;\
    \ v = result.successor[v]) {\n            result.paths.back().push_back(v);\n\
    \            covered++;\n            if (result.successor_edge[v] != -1) {\n \
    \               result.path_edge_ids.back().push_back(result.successor_edge[v]);\n\
    \            }\n        }\n    }\n    assert(covered == n);\n    return result;\n\
    }\n\n}  // namespace graph\n}  // namespace m1une\n\n\n#line 1 \"graph/dag_reachability.hpp\"\
    \n\n\n\n#line 11 \"graph/dag_reachability.hpp\"\n\n#line 1 \"utilities/dynamic_bitset.hpp\"\
    \n\n\n\n#line 9 \"utilities/dynamic_bitset.hpp\"\n\n#line 1 \"utilities/detail/bit_shift.hpp\"\
    \n\n\n\n#line 10 \"utilities/detail/bit_shift.hpp\"\n\nnamespace m1une {\nnamespace\
    \ utilities {\nnamespace detail {\n\n// Shift packed unsigned words in place.\
    \ The caller masks the last word.\n// An optional callback observes only newly\
    \ set bits of an OR shift.\ntemplate <bool Merge, class Word, class OnNew = std::nullptr_t>\n\
    void shift_left_blocks(std::vector<Word>& blocks, int k, OnNew on_new = nullptr)\
    \ {\n    constexpr int width = std::numeric_limits<Word>::digits;\n    assert(k\
    \ >= 0);\n    const std::size_t offset = k / width;\n    const int shift = k %\
    \ width;\n    assert(offset <= blocks.size());\n    // Descending writes preserve\
    \ every source, including when offset == 0.\n    for (std::size_t i = blocks.size();\
    \ i > offset;) {\n        const std::size_t src = --i - offset;\n        Word\
    \ value = blocks[src] << shift;\n        if (shift && src) value |= blocks[src\
    \ - 1] >> (width - shift);\n        if constexpr (Merge) {\n            if constexpr\
    \ (!std::is_same_v<OnNew, std::nullptr_t>) {\n                const Word fresh\
    \ = value & ~blocks[i];\n                if (fresh) on_new(i, fresh);\n      \
    \      }\n            blocks[i] |= value;\n        } else {\n            blocks[i]\
    \ = value;\n        }\n    }\n    if constexpr (!Merge) std::fill_n(blocks.begin(),\
    \ offset, Word(0));\n}\n\n}  // namespace detail\n}  // namespace utilities\n\
    }  // namespace m1une\n\n\n#line 11 \"utilities/dynamic_bitset.hpp\"\n\nnamespace\
    \ m1une {\nnamespace utilities {\n\nstruct DynamicBitset {\n   private:\n    static\
    \ constexpr int BITS_PER_BLOCK = 64;\n    static constexpr uint64_t FULL_BLOCK\
    \ = ~uint64_t{0};\n\n    int _n;\n    std::vector<uint64_t> blocks;\n\n    static\
    \ int block_count(int n) {\n        assert(n >= 0);\n        return n / BITS_PER_BLOCK\
    \ + (n % BITS_PER_BLOCK != 0);\n    }\n\n    uint64_t tail_mask() const {\n  \
    \      const int rem = _n & (BITS_PER_BLOCK - 1);\n        return rem == 0 ? FULL_BLOCK\
    \ : ((uint64_t{1} << rem) - 1);\n    }\n\n    // Keep unused bits in the last\
    \ block equal to zero.\n    void clean() {\n        if (!blocks.empty()) blocks.back()\
    \ &= tail_mask();\n    }\n\n   public:\n    DynamicBitset() : _n(0), blocks()\
    \ {}\n\n    explicit DynamicBitset(int n, bool val = false) : _n(n), blocks(block_count(n),\
    \ val ? FULL_BLOCK : 0) {\n        if (val) clean();\n    }\n\n    // Returns\
    \ the logical number of bits.\n    int size() const {\n        return _n;\n  \
    \  }\n\n    // Preserve the common prefix and initialize only newly added bits.\n\
    \    void resize(int n, bool val = false) {\n        const std::size_t old_blocks\
    \ = blocks.size();\n        blocks.resize(block_count(n), val ? FULL_BLOCK : 0);\n\
    \        if (_n < n && val && old_blocks != 0) blocks[old_blocks - 1] |= ~tail_mask();\n\
    \        _n = n;\n        clean();\n    }\n\n    // Returns whether the bit at\
    \ index i is set.\n    bool test(int i) const {\n        assert(0 <= i && i <\
    \ _n);\n        return (blocks[i >> 6] >> (i & (BITS_PER_BLOCK - 1))) & 1;\n \
    \   }\n\n    // Sets the bit at index i to true.\n    void set(int i) {\n    \
    \    assert(0 <= i && i < _n);\n        blocks[i >> 6] |= uint64_t{1} << (i &\
    \ (BITS_PER_BLOCK - 1));\n    }\n\n    // Sets all bits to true.\n    void set()\
    \ {\n        std::fill(blocks.begin(), blocks.end(), FULL_BLOCK);\n        clean();\n\
    \    }\n\n    // Sets the bit at index i to false.\n    void reset(int i) {\n\
    \        assert(0 <= i && i < _n);\n        blocks[i >> 6] &= ~(uint64_t{1} <<\
    \ (i & (BITS_PER_BLOCK - 1)));\n    }\n\n    // Sets all bits to false.\n    void\
    \ reset() {\n        std::fill(blocks.begin(), blocks.end(), uint64_t{0});\n \
    \   }\n\n    // Flips the bit at index i.\n    void flip(int i) {\n        assert(0\
    \ <= i && i < _n);\n        blocks[i >> 6] ^= uint64_t{1} << (i & (BITS_PER_BLOCK\
    \ - 1));\n    }\n\n    // Flips all bits.\n    void flip() {\n        for (uint64_t&\
    \ block : blocks) block = ~block;\n        clean();\n    }\n\n    // Returns the\
    \ number of set bits.\n    int popcount() const {\n        int res = 0;\n    \
    \    for (uint64_t block : blocks) res += __builtin_popcountll(block);\n     \
    \   return res;\n    }\n\n    // Number of set bits in [l, r).\n    int count(int\
    \ l, int r) const {\n        assert(0 <= l && l <= r && r <= _n);\n        if\
    \ (l == r) return 0;\n        const int first = l >> 6, last = (r - 1) >> 6;\n\
    \        const uint64_t left = FULL_BLOCK << (l & 63);\n        const uint64_t\
    \ right = FULL_BLOCK >> (63 - ((r - 1) & 63));\n        if (first == last) return\
    \ __builtin_popcountll(blocks[first] & left & right);\n        int result = __builtin_popcountll(blocks[first]\
    \ & left)\n                   + __builtin_popcountll(blocks[last] & right);\n\
    \        for (int i = first + 1; i < last; ++i) result += __builtin_popcountll(blocks[i]);\n\
    \        return result;\n    }\n\n    // Find the next set bit strictly after\
    \ i, or -1 when exhausted.\n    int find_next(int i) const {\n        assert(-1\
    \ <= i && i < _n);\n        if (++i == _n) return -1;\n        int block = i >>\
    \ 6;\n        uint64_t word = blocks[block] & (FULL_BLOCK << (i & 63));\n    \
    \    while (!word) {\n            if (++block == int(blocks.size())) return -1;\n\
    \            word = blocks[block];\n        }\n        return (block << 6) + __builtin_ctzll(word);\n\
    \    }\n\n    int find_first() const {\n        return find_next(-1);\n    }\n\
    \n    int lowbit() const {\n        return find_first();\n    }\n\n    // Returns\
    \ the index of the most significant set bit, or -1 if no bit is set.\n    int\
    \ topbit() const {\n        for (int i = static_cast<int>(blocks.size()) - 1;\
    \ i >= 0; --i) {\n            if (blocks[i] != 0) return (i << 6) + (BITS_PER_BLOCK\
    \ - 1 - __builtin_clzll(blocks[i]));\n        }\n        return -1;\n    }\n\n\
    \    // Returns whether at least one bit is set.\n    bool any() const {\n   \
    \     for (uint64_t block : blocks) {\n            if (block != 0) return true;\n\
    \        }\n        return false;\n    }\n\n    // Returns whether every logical\
    \ bit is set.\n    // Parentheses keep the contest template's function-like all\
    \ macro inactive.\n    bool (all)() const {\n        return all_set();\n    }\n\
    \n    bool all_set() const {\n        if (_n == 0) return true;\n\n        const\
    \ int m = static_cast<int>(blocks.size());\n        for (int i = 0; i + 1 < m;\
    \ ++i) {\n            if (blocks[i] != FULL_BLOCK) return false;\n        }\n\
    \        return blocks.back() == tail_mask();\n    }\n\n    // Returns whether\
    \ no bit is set.\n    bool none() const {\n        return !any();\n    }\n\n \
    \   DynamicBitset& operator<<=(int k) {\n        assert(k >= 0);\n        if (k\
    \ >= _n) reset();\n        else if (k) {\n            detail::shift_left_blocks<false>(blocks,\
    \ k);\n            clean();\n        }\n        return *this;\n    }\n\n    //\
    \ Equivalent to *this |= (*this << k), without allocating a copy.\n    DynamicBitset&\
    \ or_shift_left(int k) {\n        assert(k >= 0);\n        if (0 < k && k < _n)\
    \ {\n            detail::shift_left_blocks<true>(blocks, k);\n            clean();\n\
    \        }\n        return *this;\n    }\n\n    DynamicBitset& operator>>=(int\
    \ k) {\n        assert(k >= 0);\n        if (k >= _n) reset();\n        else if\
    \ (k) {\n            const int offset = k >> 6, shift = k & 63;\n            const\
    \ int end = int(blocks.size()) - offset;\n            for (int i = 0; i < end;\
    \ ++i) {\n                uint64_t value = blocks[i + offset] >> shift;\n    \
    \            if (shift && i + 1 < end) {\n                    value |= blocks[i\
    \ + offset + 1] << (BITS_PER_BLOCK - shift);\n                }\n            \
    \    blocks[i] = value;\n            }\n            std::fill(blocks.begin() +\
    \ end, blocks.end(), uint64_t{0});\n        }\n        return *this;\n    }\n\n\
    \    friend DynamicBitset operator<<(DynamicBitset bits, int k) {\n        bits\
    \ <<= k;\n        return bits;\n    }\n\n    friend DynamicBitset operator>>(DynamicBitset\
    \ bits, int k) {\n        bits >>= k;\n        return bits;\n    }\n\n    DynamicBitset&\
    \ operator&=(const DynamicBitset& other) {\n        assert(_n == other._n);\n\
    \        const std::size_t m = blocks.size();\n        for (std::size_t i = 0;\
    \ i < m; ++i) blocks[i] &= other.blocks[i];\n        return *this;\n    }\n\n\
    \    DynamicBitset& operator|=(const DynamicBitset& other) {\n        assert(_n\
    \ == other._n);\n        const std::size_t m = blocks.size();\n        for (std::size_t\
    \ i = 0; i < m; ++i) blocks[i] |= other.blocks[i];\n        return *this;\n  \
    \  }\n\n    DynamicBitset& operator^=(const DynamicBitset& other) {\n        assert(_n\
    \ == other._n);\n        const std::size_t m = blocks.size();\n        for (std::size_t\
    \ i = 0; i < m; ++i) blocks[i] ^= other.blocks[i];\n        return *this;\n  \
    \  }\n\n    DynamicBitset operator~() const {\n        DynamicBitset res = *this;\n\
    \        res.flip();\n        return res;\n    }\n\n    friend DynamicBitset operator&(DynamicBitset\
    \ lhs, const DynamicBitset& rhs) {\n        lhs &= rhs;\n        return lhs;\n\
    \    }\n\n    friend DynamicBitset operator|(DynamicBitset lhs, const DynamicBitset&\
    \ rhs) {\n        lhs |= rhs;\n        return lhs;\n    }\n\n    friend DynamicBitset\
    \ operator^(DynamicBitset lhs, const DynamicBitset& rhs) {\n        lhs ^= rhs;\n\
    \        return lhs;\n    }\n};\n\n}  // namespace utilities\n}  // namespace\
    \ m1une\n\n\n#line 15 \"graph/dag_reachability.hpp\"\n\nnamespace m1une {\nnamespace\
    \ graph {\n\nstruct DagReachability {\n    std::vector<utilities::DynamicBitset>\
    \ reachable_vertices;\n    std::vector<int> topological_order;\n\n    int size()\
    \ const {\n        return int(reachable_vertices.size());\n    }\n\n    bool reachable(int\
    \ from, int to) const {\n        assert(0 <= from && from < size());\n       \
    \ assert(0 <= to && to < size());\n        return reachable_vertices[from].test(to);\n\
    \    }\n};\n\ntemplate <class T>\nstd::optional<DagReachability> dag_reachability(const\
    \ Graph<T>& g) {\n    const int n = g.size();\n    auto order = topological_sort(g);\n\
    \    if (!order) return std::nullopt;\n\n    DagReachability result;\n    result.reachable_vertices.assign(n,\
    \ utilities::DynamicBitset(n));\n    result.topological_order = *order;\n    for\
    \ (int i = n - 1; i >= 0; i--) {\n        int v = (*order)[i];\n        result.reachable_vertices[v].set(v);\n\
    \        for (const auto& e : g[v]) {\n            if (e.alive) result.reachable_vertices[v]\
    \ |= result.reachable_vertices[e.to];\n        }\n    }\n    return result;\n\
    }\n\n// Answer only the requested pairs. Each bit represents one distinct\n//\
    \ endpoint, propagated forward from sources or backward from targets.\ntemplate\
    \ <class T>\nstd::optional<std::vector<char>> offline_dag_reachability(\n    const\
    \ Graph<T>& g, const std::vector<std::pair<int, int>>& queries\n) {\n    auto\
    \ order = topological_sort(g);\n    if (!order) return std::nullopt;\n    if (queries.empty())\
    \ return std::vector<char>{};\n\n    const int n = g.size();\n    assert(queries.size()\
    \ <= std::size_t(std::numeric_limits<int>::max()));\n    std::vector<int> head(n,\
    \ 0);\n    int sources = 0, targets = 0;\n    for (auto [from, to] : queries)\
    \ {\n        assert(0 <= from && from < n && 0 <= to && to < n);\n        if (!(head[from]\
    \ & 1)) ++sources;\n        if (!(head[to] & 2)) ++targets;\n        head[from]\
    \ |= 1;\n        head[to] |= 2;\n    }\n    const bool backward = targets < sources;\n\
    \    if (backward) std::reverse(order->begin(), order->end());\n\n    // Group\
    \ by the smaller endpoint set and visit each query just once.\n    std::fill(head.begin(),\
    \ head.end(), -1);\n    std::vector<int> next(queries.size()), endpoints;\n  \
    \  endpoints.reserve(std::min(sources, targets));\n    for (int id = 0; id < int(queries.size());\
    \ ++id) {\n        const int v = backward ? queries[id].second : queries[id].first;\n\
    \        if (head[v] == -1) endpoints.push_back(v);\n        next[id] = head[v];\n\
    \        head[v] = id;\n    }\n\n    std::vector<char> answers(queries.size());\n\
    \    std::vector<std::uint64_t> bits(n);\n    for (std::size_t start = 0; start\
    \ < endpoints.size(); start += 64) {\n        const std::size_t count = std::min<std::size_t>(64,\
    \ endpoints.size() - start);\n        std::fill(bits.begin(), bits.end(), 0);\n\
    \        for (std::size_t i = 0; i < count; ++i) {\n            bits[endpoints[start\
    \ + i]] = std::uint64_t(1) << i;\n        }\n        for (int v : *order) {\n\
    \            if (!backward && !bits[v]) continue;\n            for (const auto&\
    \ e : g[v]) {\n                if (!e.alive) continue;\n                if (backward)\
    \ bits[v] |= bits[e.to];\n                else bits[e.to] |= bits[v];\n      \
    \      }\n        }\n        for (std::size_t i = 0; i < count; ++i) {\n     \
    \       for (int id = head[endpoints[start + i]]; id != -1; id = next[id]) {\n\
    \                const int v = backward ? queries[id].first : queries[id].second;\n\
    \                answers[id] = char((bits[v] >> i) & 1);\n            }\n    \
    \    }\n    }\n    return answers;\n}\n\ntemplate <class T>\nstruct DagTransitiveReductionResult\
    \ {\n    Graph<T> graph;\n    std::vector<int> original_edge_ids;\n};\n\ntemplate\
    \ <class T>\nstd::optional<DagTransitiveReductionResult<T>> dag_transitive_reduction(const\
    \ Graph<T>& g) {\n    auto reachability = dag_reachability(g);\n    if (!reachability)\
    \ return std::nullopt;\n\n    const int n = g.size();\n    std::vector<int> position(n);\n\
    \    for (int i = 0; i < n; i++) position[reachability->topological_order[i]]\
    \ = i;\n\n    std::vector<char> kept(g.edge_count(), false);\n    for (int v =\
    \ 0; v < n; v++) {\n        std::vector<const Edge<T>*> outgoing;\n        outgoing.reserve(g[v].size());\n\
    \        for (const auto& e : g[v]) {\n            if (e.alive) outgoing.push_back(&e);\n\
    \        }\n        std::stable_sort(outgoing.begin(), outgoing.end(), [&](const\
    \ auto* lhs, const auto* rhs) {\n            return position[lhs->to] < position[rhs->to];\n\
    \        });\n\n        utilities::DynamicBitset covered(n);\n        for (const\
    \ auto* e : outgoing) {\n            if (covered.test(e->to)) continue;\n    \
    \        kept[e->id] = true;\n            covered |= reachability->reachable_vertices[e->to];\n\
    \        }\n    }\n\n    DagTransitiveReductionResult<T> result;\n    result.graph\
    \ = Graph<T>(n);\n    for (int v = 0; v < n; v++) {\n        for (const auto&\
    \ e : g[v]) {\n            if (!e.alive || !kept[e.id]) continue;\n          \
    \  result.graph.add_directed_edge(e.from, e.to, e.cost);\n            result.original_edge_ids.push_back(e.id);\n\
    \        }\n    }\n    return result;\n}\n\n}  // namespace graph\n}  // namespace\
    \ m1une\n\n\n#line 1 \"graph/dag_shortest_path.hpp\"\n\n\n\n#line 9 \"graph/dag_shortest_path.hpp\"\
    \n\n#line 12 \"graph/dag_shortest_path.hpp\"\n\nnamespace m1une {\nnamespace graph\
    \ {\n\ntemplate <class T>\nstruct DagShortestPathResult {\n    std::vector<T>\
    \ dist;\n    std::vector<int> parent;\n    std::vector<int> parent_edge;\n   \
    \ std::vector<int> topological_order;\n    T inf;\n\n    std::vector<bool> reached;\n\
    \n    bool reachable(int v) const {\n        assert(0 <= v && v < int(dist.size()));\n\
    \        return reached[v];\n    }\n\n    std::vector<int> path(int t) const {\n\
    \        assert(reachable(t));\n        std::vector<int> result;\n        for\
    \ (int v = t; v != -1; v = parent[v]) result.push_back(v);\n        std::reverse(result.begin(),\
    \ result.end());\n        return result;\n    }\n};\n\ntemplate <class T>\nstd::optional<DagShortestPathResult<T>>\
    \ dag_shortest_path(\n    const Graph<T>& g, const std::vector<int>& sources,\
    \ T inf = std::numeric_limits<T>::max() / T(4)) {\n    int n = g.size();\n   \
    \ auto order = topological_sort(g);\n    if (!order) return std::nullopt;\n\n\
    \    DagShortestPathResult<T> result;\n    result.dist.assign(n, inf);\n    result.reached.assign(n,\
    \ false);\n    result.parent.assign(n, -1);\n    result.parent_edge.assign(n,\
    \ -1);\n    result.topological_order = *order;\n    result.inf = inf;\n\n    for\
    \ (int s : sources) {\n        assert(0 <= s && s < n);\n        result.reached[s]\
    \ = true;\n        result.dist[s] = T(0);\n    }\n\n    for (int v : *order) {\n\
    \        if (!result.reached[v]) continue;\n        for (const auto& e : g[v])\
    \ {\n            if (!e.alive) continue;\n            T nd = result.dist[v] +\
    \ e.cost;\n            if (result.reached[e.to] && result.dist[e.to] <= nd) continue;\n\
    \            result.reached[e.to] = true;\n            result.dist[e.to] = nd;\n\
    \            result.parent[e.to] = v;\n            result.parent_edge[e.to] =\
    \ e.id;\n        }\n    }\n\n    return result;\n}\n\ntemplate <class T>\nstd::optional<DagShortestPathResult<T>>\
    \ dag_shortest_path(\n    const Graph<T>& g, int s, T inf = std::numeric_limits<T>::max()\
    \ / T(4)) {\n    return dag_shortest_path(g, std::vector<int>{s}, inf);\n}\n\n\
    }  // namespace graph\n}  // namespace m1une\n\n\n#line 10 \"graph/dag.hpp\"\n\
    \n\n#line 1 \"graph/dfs.hpp\"\n\n\n\n#line 6 \"graph/dfs.hpp\"\n#include <concepts>\n\
    #include <functional>\n#line 10 \"graph/dfs.hpp\"\n\n#line 12 \"graph/dfs.hpp\"\
    \n\nnamespace m1une {\nnamespace graph {\n\nstruct DfsResult {\n    std::vector<int>\
    \ depth;\n    std::vector<int> parent;\n    std::vector<int> parent_edge;\n  \
    \  std::vector<int> root;\n    std::vector<int> tin;\n    std::vector<int> tout;\n\
    \    std::vector<int> preorder;\n    std::vector<int> postorder;\n    std::vector<int>\
    \ roots;\n\n    bool reachable(int vertex) const {\n        assert(0 <= vertex\
    \ && vertex < int(depth.size()));\n        return depth[vertex] != -1;\n    }\n\
    \n    int component_count() const {\n        return int(roots.size());\n    }\n\
    \n    std::vector<int> path(int target) const {\n        assert(reachable(target));\n\
    \        std::vector<int> result;\n        for (int vertex = target; vertex !=\
    \ -1; vertex = parent[vertex]) {\n            result.push_back(vertex);\n    \
    \    }\n        std::reverse(result.begin(), result.end());\n        return result;\n\
    \    }\n\n    bool is_ancestor(int ancestor, int vertex) const {\n        assert(0\
    \ <= ancestor && ancestor < int(depth.size()));\n        assert(0 <= vertex &&\
    \ vertex < int(depth.size()));\n        if (!reachable(ancestor) || !reachable(vertex))\
    \ return false;\n        return tin[ancestor] <= tin[vertex] && tout[vertex] <=\
    \ tout[ancestor];\n    }\n};\n\nnamespace dfs_detail {\n\ntemplate <class Callback>\n\
    concept DfsCallback =\n    std::invocable<Callback&, int, int> ||\n    std::invocable<Callback&,\
    \ int>;\n\ntemplate <DfsCallback Callback>\nvoid invoke_callback(Callback& callback,\
    \ int vertex, int parent) {\n    if constexpr (std::invocable<Callback&, int,\
    \ int>) {\n        std::invoke(callback, vertex, parent);\n    } else {\n    \
    \    std::invoke(callback, vertex);\n    }\n}\n\ntemplate <class T, class Callback>\n\
    DfsResult run_dfs(\n    const Graph<T>& graph,\n    const std::vector<int>& sources,\n\
    \    bool complete_forest,\n    Callback& callback\n) {\n    const int n = graph.size();\n\
    \    DfsResult result;\n    result.depth.assign(n, -1);\n    result.parent.assign(n,\
    \ -1);\n    result.parent_edge.assign(n, -1);\n    result.root.assign(n, -1);\n\
    \    result.tin.assign(n, -1);\n    result.tout.assign(n, -1);\n    result.preorder.reserve(n);\n\
    \    result.postorder.reserve(n);\n    result.roots.reserve(n);\n\n    struct\
    \ Frame {\n        int vertex;\n        int next_edge;\n    };\n    std::vector<Frame>\
    \ stack;\n    stack.reserve(n);\n    int timer = 0;\n\n    auto traverse = [&](int\
    \ source) {\n        assert(0 <= source && source < n);\n        if (result.reachable(source))\
    \ return;\n\n        result.depth[source] = 0;\n        result.root[source] =\
    \ source;\n        result.tin[source] = ++timer;\n        result.preorder.push_back(source);\n\
    \        result.roots.push_back(source);\n        invoke_callback(callback, source,\
    \ -1);\n        stack.push_back(Frame{source, 0});\n\n        while (!stack.empty())\
    \ {\n            Frame& frame = stack.back();\n            int vertex = frame.vertex;\n\
    \            if (frame.next_edge == int(graph[vertex].size())) {\n           \
    \     result.tout[vertex] = ++timer;\n                result.postorder.push_back(vertex);\n\
    \                stack.pop_back();\n                continue;\n            }\n\
    \n            const Edge<T>& edge = graph[vertex][frame.next_edge++];\n      \
    \      if (!edge.alive || result.reachable(edge.to)) continue;\n            result.depth[edge.to]\
    \ = result.depth[vertex] + 1;\n            result.parent[edge.to] = vertex;\n\
    \            result.parent_edge[edge.to] = edge.id;\n            result.root[edge.to]\
    \ = result.root[vertex];\n            result.tin[edge.to] = ++timer;\n       \
    \     result.preorder.push_back(edge.to);\n            invoke_callback(callback,\
    \ edge.to, vertex);\n            stack.push_back(Frame{edge.to, 0});\n       \
    \ }\n    };\n\n    for (int source : sources) traverse(source);\n    if (complete_forest)\
    \ {\n        for (int vertex = 0; vertex < n; vertex++) traverse(vertex);\n  \
    \  }\n    return result;\n}\n\n}  // namespace dfs_detail\n\ntemplate <class T>\n\
    DfsResult dfs(const Graph<T>& graph, const std::vector<int>& sources) {\n    auto\
    \ callback = [](int) {};\n    return dfs_detail::run_dfs(graph, sources, false,\
    \ callback);\n}\n\ntemplate <class T>\nDfsResult dfs(const Graph<T>& graph, int\
    \ source) {\n    return dfs(graph, std::vector<int>{source});\n}\n\ntemplate <class\
    \ T>\nDfsResult dfs(const Graph<T>& graph) {\n    auto callback = [](int) {};\n\
    \    return dfs_detail::run_dfs(\n        graph,\n        std::vector<int>(),\n\
    \        true,\n        callback\n    );\n}\n\ntemplate <class T, class Callback>\n\
    requires dfs_detail::DfsCallback<Callback>\nDfsResult dfs(\n    const Graph<T>&\
    \ graph,\n    const std::vector<int>& sources,\n    Callback&& callback\n) {\n\
    \    return dfs_detail::run_dfs(graph, sources, false, callback);\n}\n\ntemplate\
    \ <class T, class Callback>\nrequires dfs_detail::DfsCallback<Callback>\nDfsResult\
    \ dfs(const Graph<T>& graph, int source, Callback&& callback) {\n    return dfs(\n\
    \        graph,\n        std::vector<int>{source},\n        std::forward<Callback>(callback)\n\
    \    );\n}\n\ntemplate <class T, class Callback>\nrequires dfs_detail::DfsCallback<Callback>\n\
    DfsResult dfs(const Graph<T>& graph, Callback&& callback) {\n    return dfs_detail::run_dfs(\n\
    \        graph,\n        std::vector<int>(),\n        true,\n        callback\n\
    \    );\n}\n\n}  // namespace graph\n}  // namespace m1une\n\n\n#line 1 \"graph/directed_mst.hpp\"\
    \n\n\n\n#line 8 \"graph/directed_mst.hpp\"\n\n#line 10 \"graph/directed_mst.hpp\"\
    \n\nnamespace m1une {\nnamespace graph {\n\ntemplate <class T>\nstruct DirectedMinimumSpanningTree\
    \ {\n    T cost;\n    std::vector<int> parent;\n    std::vector<int> parent_edge;\n\
    \    std::vector<Edge<T>> edges;\n    int root;\n};\n\nnamespace internal {\n\n\
    template <class T>\nstruct DirectedMstEdge {\n    int from = -1;\n    int to =\
    \ -1;\n    T cost = T(0);\n    int id = -1;\n};\n\ntemplate <class T>\nstruct\
    \ DirectedMstHeapPool {\n    using StoredEdge = DirectedMstEdge<T>;\n\n    struct\
    \ Node {\n        StoredEdge edge;\n        T offset = T(0);\n        int child\
    \ = -1;\n        int sibling = -1;\n    };\n\n    struct Heap {\n        int root\
    \ = -1;\n        int size = 0;\n    };\n\n    std::vector<Node> nodes;\n\n   \
    \ explicit DirectedMstHeapPool(int capacity = 0) {\n        nodes.reserve(capacity);\n\
    \    }\n\n    T key(int node) const {\n        return nodes[node].edge.cost +\
    \ nodes[node].offset;\n    }\n\n    int meld_roots(int first, int second) {\n\
    \        if (first == -1) return second;\n        if (second == -1) return first;\n\
    \        if (key(second) < key(first)) std::swap(first, second);\n        nodes[second].offset\
    \ -= nodes[first].offset;\n        nodes[second].sibling = nodes[first].child;\n\
    \        nodes[first].child = second;\n        return first;\n    }\n\n    void\
    \ push(Heap& heap, const StoredEdge& edge) {\n        const int node = int(nodes.size());\n\
    \        nodes.push_back(Node{edge, T(0), -1, -1});\n        heap.root = meld_roots(heap.root,\
    \ node);\n        heap.size++;\n    }\n\n    void meld(Heap& destination, Heap&\
    \ source) {\n        destination.root = meld_roots(destination.root, source.root);\n\
    \        destination.size += source.size;\n        source.root = -1;\n       \
    \ source.size = 0;\n    }\n\n    const StoredEdge& top(const Heap& heap) const\
    \ {\n        assert(heap.root != -1);\n        return nodes[heap.root].edge;\n\
    \    }\n\n    T top_key(const Heap& heap) const {\n        assert(heap.root !=\
    \ -1);\n        return key(heap.root);\n    }\n\n    void add_all(Heap& heap,\
    \ const T& delta) {\n        assert(heap.root != -1);\n        nodes[heap.root].offset\
    \ += delta;\n    }\n\n    void pop(Heap& heap) {\n        assert(heap.root !=\
    \ -1 && heap.size > 0);\n        const int old_root = heap.root;\n        int\
    \ child = nodes[old_root].child;\n        std::vector<int> pairs;\n        while\
    \ (child != -1) {\n            int first = child;\n            child = nodes[first].sibling;\n\
    \            nodes[first].sibling = -1;\n            nodes[first].offset += nodes[old_root].offset;\n\
    \n            if (child != -1) {\n                int second = child;\n      \
    \          child = nodes[second].sibling;\n                nodes[second].sibling\
    \ = -1;\n                nodes[second].offset += nodes[old_root].offset;\n   \
    \             first = meld_roots(first, second);\n            }\n            pairs.push_back(first);\n\
    \        }\n\n        heap.root = -1;\n        for (auto it = pairs.rbegin();\
    \ it != pairs.rend(); ++it) {\n            heap.root = meld_roots(*it, heap.root);\n\
    \        }\n        heap.size--;\n    }\n};\n\nstruct DirectedMstDsu {\n    std::vector<int>\
    \ parent;\n\n    explicit DirectedMstDsu(int n) : parent(n, -1) {}\n\n    int\
    \ leader(int vertex) {\n        int root = vertex;\n        while (parent[root]\
    \ != -1) root = parent[root];\n        while (vertex != root) {\n            int\
    \ next = parent[vertex];\n            parent[vertex] = root;\n            vertex\
    \ = next;\n        }\n        return root;\n    }\n};\n\ntemplate <class T>\n\
    struct DirectedMstRootlessCost {\n    int artificial_edges;\n    T original_cost;\n\
    \n    DirectedMstRootlessCost() : artificial_edges(0), original_cost(T(0)) {}\n\
    \    explicit DirectedMstRootlessCost(int zero)\n        : artificial_edges(zero),\
    \ original_cost(T(0)) {\n        assert(zero == 0);\n    }\n    DirectedMstRootlessCost(int\
    \ artificial_edges_, const T& original_cost_)\n        : artificial_edges(artificial_edges_),\
    \ original_cost(original_cost_) {}\n\n    DirectedMstRootlessCost& operator+=(const\
    \ DirectedMstRootlessCost& other) {\n        artificial_edges += other.artificial_edges;\n\
    \        original_cost += other.original_cost;\n        return *this;\n    }\n\
    \n    DirectedMstRootlessCost& operator-=(const DirectedMstRootlessCost& other)\
    \ {\n        artificial_edges -= other.artificial_edges;\n        original_cost\
    \ -= other.original_cost;\n        return *this;\n    }\n\n    friend DirectedMstRootlessCost\
    \ operator+(\n        DirectedMstRootlessCost first,\n        const DirectedMstRootlessCost&\
    \ second\n    ) {\n        return first += second;\n    }\n\n    friend DirectedMstRootlessCost\
    \ operator-(\n        DirectedMstRootlessCost first,\n        const DirectedMstRootlessCost&\
    \ second\n    ) {\n        return first -= second;\n    }\n\n    friend bool operator<(\n\
    \        const DirectedMstRootlessCost& first,\n        const DirectedMstRootlessCost&\
    \ second\n    ) {\n        if (first.artificial_edges != second.artificial_edges)\
    \ {\n            return first.artificial_edges < second.artificial_edges;\n  \
    \      }\n        return first.original_cost < second.original_cost;\n    }\n\
    };\n\n}  // namespace internal\n\n// Returns a minimum-cost spanning arborescence\
    \ rooted at root, or nullopt when\n// some vertex is unreachable from the root\
    \ using active directed edges.\ntemplate <class T>\nstd::optional<DirectedMinimumSpanningTree<T>>\
    \ directed_mst(\n    const Graph<T>& graph,\n    int root\n) {\n    const int\
    \ n = graph.size();\n    assert(0 <= root && root < n);\n    const int maximum_node_count\
    \ = 2 * n;\n\n    int active_edge_count = 0;\n#ifndef NDEBUG\n    std::vector<int>\
    \ incidence(graph.edge_count(), 0);\n#endif\n    for (int vertex = 0; vertex <\
    \ n; vertex++) {\n        for (const Edge<T>& edge : graph[vertex]) {\n      \
    \      if (!edge.alive) continue;\n            assert(0 <= edge.id && edge.id\
    \ < graph.edge_count());\n#ifndef NDEBUG\n            incidence[edge.id]++;\n\
    #endif\n            active_edge_count++;\n        }\n    }\n#ifndef NDEBUG\n \
    \   for (int count : incidence) {\n        if (count != 0) assert(count == 1);\n\
    \    }\n#endif\n\n    using StoredEdge = internal::DirectedMstEdge<T>;\n    using\
    \ HeapPool = internal::DirectedMstHeapPool<T>;\n    HeapPool pool(active_edge_count);\n\
    \    std::vector<typename HeapPool::Heap> heaps(maximum_node_count);\n    for\
    \ (int vertex = 0; vertex < n; vertex++) {\n        for (const Edge<T>& edge :\
    \ graph[vertex]) {\n            if (!edge.alive) continue;\n            pool.push(heaps[edge.to],\
    \ StoredEdge{edge.from, edge.to, edge.cost, edge.id});\n        }\n    }\n\n \
    \   internal::DirectedMstDsu dsu(maximum_node_count);\n    std::vector<int> contraction_parent(maximum_node_count,\
    \ -1);\n    std::vector<int> visited(maximum_node_count, 0);\n    std::vector<StoredEdge>\
    \ selected(maximum_node_count);\n    int node_count = n;\n    int visit_token\
    \ = 1;\n    visited[root] = 1;\n\n    for (int start = 0; start < n; start++)\
    \ {\n        if (visited[start] != 0) continue;\n        visit_token++;\n    \
    \    int component = start;\n        while (visited[component] == 0 || visited[component]\
    \ == visit_token) {\n            if (visited[component] == visit_token) {\n  \
    \              if (node_count == maximum_node_count) return std::nullopt;\n  \
    \              const int contracted = node_count++;\n                int current\
    \ = component;\n                do {\n                    const T reduction =\
    \ T(0) - pool.top_key(heaps[current]);\n                    pool.add_all(heaps[current],\
    \ reduction);\n                    pool.meld(heaps[contracted], heaps[current]);\n\
    \                    contraction_parent[current] = contracted;\n             \
    \       dsu.parent[current] = contracted;\n                    current = dsu.leader(selected[current].from);\n\
    \                } while (current != contracted);\n                component =\
    \ contracted;\n            }\n\n            assert(visited[component] == 0);\n\
    \            visited[component] = visit_token;\n            while (heaps[component].size\
    \ > 0 &&\n                   dsu.leader(pool.top(heaps[component]).from) == component)\
    \ {\n                pool.pop(heaps[component]);\n            }\n            if\
    \ (heaps[component].size == 0) return std::nullopt;\n            selected[component]\
    \ = pool.top(heaps[component]);\n            component = dsu.leader(selected[component].from);\n\
    \        }\n    }\n\n    DirectedMinimumSpanningTree<T> result;\n    result.cost\
    \ = T(0);\n    result.parent.assign(n, -1);\n    result.parent_edge.assign(n,\
    \ -1);\n    result.root = root;\n    result.parent[root] = root;\n\n    std::vector<char>\
    \ expanded(node_count, false);\n    std::vector<StoredEdge> chosen(n);\n    for\
    \ (int component = node_count - 1; component >= 0; component--) {\n        if\
    \ (component == root || expanded[component]) continue;\n        const StoredEdge&\
    \ edge = selected[component];\n        if (edge.id == -1) return std::nullopt;\n\
    \        int vertex = edge.to;\n        while (vertex != -1 && !expanded[vertex])\
    \ {\n            expanded[vertex] = true;\n            vertex = contraction_parent[vertex];\n\
    \        }\n        result.cost += edge.cost;\n        result.parent[edge.to]\
    \ = edge.from;\n        result.parent_edge[edge.to] = edge.id;\n        chosen[edge.to]\
    \ = edge;\n    }\n\n    result.edges.reserve(n - 1);\n    for (int vertex = 0;\
    \ vertex < n; vertex++) {\n        if (vertex == root) continue;\n        if (result.parent[vertex]\
    \ == -1) return std::nullopt;\n        const StoredEdge& edge = chosen[vertex];\n\
    \        result.edges.emplace_back(edge.from, edge.to, edge.cost, edge.id, true);\n\
    \    }\n    return result;\n}\n\n// Chooses the root that gives a minimum-cost\
    \ spanning arborescence.\ntemplate <class T>\nstd::optional<DirectedMinimumSpanningTree<T>>\
    \ directed_mst(\n    const Graph<T>& graph\n) {\n    const int n = graph.size();\n\
    \    if (n == 0) return std::nullopt;\n\n    using Cost = internal::DirectedMstRootlessCost<T>;\n\
    \    Graph<Cost> augmented(n + 1);\n    std::vector<int> original_edge_id;\n \
    \   original_edge_id.reserve(graph.edge_count() + n);\n\n#ifndef NDEBUG\n    std::vector<int>\
    \ incidence(graph.edge_count(), 0);\n#endif\n    for (int vertex = 0; vertex <\
    \ n; vertex++) {\n        for (const Edge<T>& edge : graph[vertex]) {\n      \
    \      if (!edge.alive) continue;\n#ifndef NDEBUG\n            assert(0 <= edge.id\
    \ && edge.id < graph.edge_count());\n            incidence[edge.id]++;\n#endif\n\
    \            augmented.add_directed_edge(\n                edge.from,\n      \
    \          edge.to,\n                Cost(0, edge.cost)\n            );\n    \
    \        original_edge_id.push_back(edge.id);\n        }\n    }\n#ifndef NDEBUG\n\
    \    for (int count : incidence) {\n        if (count != 0) assert(count == 1);\n\
    \    }\n#endif\n\n    const int artificial_root = n;\n    for (int vertex = 0;\
    \ vertex < n; vertex++) {\n        augmented.add_directed_edge(\n            artificial_root,\n\
    \            vertex,\n            Cost(1, T(0))\n        );\n        original_edge_id.push_back(-1);\n\
    \    }\n\n    auto augmented_result = directed_mst(augmented, artificial_root);\n\
    \    if (!augmented_result || augmented_result->cost.artificial_edges != 1) {\n\
    \        return std::nullopt;\n    }\n\n    DirectedMinimumSpanningTree<T> result;\n\
    \    result.cost = augmented_result->cost.original_cost;\n    result.parent.assign(n,\
    \ -1);\n    result.parent_edge.assign(n, -1);\n    result.root = -1;\n    result.edges.reserve(n\
    \ - 1);\n\n    for (int vertex = 0; vertex < n; vertex++) {\n        int augmented_edge_id\
    \ = augmented_result->parent_edge[vertex];\n        assert(0 <= augmented_edge_id\
    \ &&\n               augmented_edge_id < int(original_edge_id.size()));\n    \
    \    int edge_id = original_edge_id[augmented_edge_id];\n        if (edge_id ==\
    \ -1) {\n            assert(result.root == -1);\n            result.root = vertex;\n\
    \            result.parent[vertex] = vertex;\n            continue;\n        }\n\
    \n        result.parent[vertex] = augmented_result->parent[vertex];\n        result.parent_edge[vertex]\
    \ = edge_id;\n        result.edges.emplace_back(\n            result.parent[vertex],\n\
    \            vertex,\n            augmented_result->edges[vertex].cost.original_cost,\n\
    \            edge_id,\n            true\n        );\n    }\n    assert(result.root\
    \ != -1);\n    return result;\n}\n\n}  // namespace graph\n}  // namespace m1une\n\
    \n\n#line 1 \"graph/eulerian_trail.hpp\"\n\n\n\n#line 9 \"graph/eulerian_trail.hpp\"\
    \n\n#line 11 \"graph/eulerian_trail.hpp\"\n\nnamespace m1une {\nnamespace graph\
    \ {\n\nstruct EulerianTrail {\n    std::vector<int> vertices;\n    std::vector<int>\
    \ edge_ids;\n\n    int edge_count() const {\n        return int(edge_ids.size());\n\
    \    }\n\n    bool is_circuit() const {\n        return vertices.empty() || vertices.front()\
    \ == vertices.back();\n    }\n};\n\nnamespace internal {\n\ntemplate <class T>\n\
    std::optional<EulerianTrail> hierholzer(\n    const Graph<T>& graph,\n    int\
    \ start,\n    int active_edge_count\n) {\n    EulerianTrail result;\n    if (active_edge_count\
    \ == 0) {\n        if (start != -1) result.vertices.push_back(start);\n      \
    \  return result;\n    }\n\n    assert(0 <= start && start < graph.size());\n\
    \    std::vector<char> used(graph.edge_count(), false);\n    std::vector<int>\
    \ cursor(graph.size(), 0);\n    std::vector<int> vertex_stack(1, start);\n   \
    \ std::vector<int> incoming_edge_stack(1, -1);\n    std::vector<int> reversed_vertices;\n\
    \    std::vector<int> reversed_edges;\n    reversed_vertices.reserve(active_edge_count\
    \ + 1);\n    reversed_edges.reserve(active_edge_count);\n\n    while (!vertex_stack.empty())\
    \ {\n        const int vertex = vertex_stack.back();\n        while (cursor[vertex]\
    \ < int(graph[vertex].size())) {\n            const Edge<T>& edge = graph[vertex][cursor[vertex]];\n\
    \            if (edge.alive && !used[edge.id]) break;\n            cursor[vertex]++;\n\
    \        }\n\n        if (cursor[vertex] < int(graph[vertex].size())) {\n    \
    \        const Edge<T>& edge = graph[vertex][cursor[vertex]++];\n            used[edge.id]\
    \ = true;\n            vertex_stack.push_back(edge.to);\n            incoming_edge_stack.push_back(edge.id);\n\
    \            continue;\n        }\n\n        reversed_vertices.push_back(vertex);\n\
    \        const int incoming_edge = incoming_edge_stack.back();\n        if (incoming_edge\
    \ != -1) reversed_edges.push_back(incoming_edge);\n        vertex_stack.pop_back();\n\
    \        incoming_edge_stack.pop_back();\n    }\n\n    if (int(reversed_edges.size())\
    \ != active_edge_count) return std::nullopt;\n    std::reverse(reversed_vertices.begin(),\
    \ reversed_vertices.end());\n    std::reverse(reversed_edges.begin(), reversed_edges.end());\n\
    \    result.vertices = std::move(reversed_vertices);\n    result.edge_ids = std::move(reversed_edges);\n\
    \    return result;\n}\n\ntemplate <class T>\nstd::vector<int> edge_incidence_count(const\
    \ Graph<T>& graph) {\n    std::vector<int> count(graph.edge_count(), 0);\n   \
    \ for (int vertex = 0; vertex < graph.size(); vertex++) {\n        for (const\
    \ Edge<T>& edge : graph[vertex]) {\n            if (!edge.alive) continue;\n \
    \           assert(0 <= edge.id && edge.id < graph.edge_count());\n          \
    \  count[edge.id]++;\n        }\n    }\n    return count;\n}\n\n}  // namespace\
    \ internal\n\ntemplate <class T>\nstd::optional<EulerianTrail> directed_eulerian_trail(\n\
    \    const Graph<T>& graph,\n    int start = -1\n) {\n    assert(start == -1 ||\
    \ (0 <= start && start < graph.size()));\n    const int n = graph.size();\n  \
    \  std::vector<int> incidence = internal::edge_incidence_count(graph);\n    std::vector<int>\
    \ in_degree(n, 0);\n    std::vector<int> out_degree(n, 0);\n    int active_edge_count\
    \ = 0;\n    for (int vertex = 0; vertex < n; vertex++) {\n        for (const Edge<T>&\
    \ edge : graph[vertex]) {\n            if (!edge.alive) continue;\n          \
    \  out_degree[vertex]++;\n            in_degree[edge.to]++;\n        }\n    }\n\
    \    for (int count : incidence) {\n        if (count == 0) continue;\n      \
    \  assert(count == 1);\n        active_edge_count++;\n    }\n\n    int required_start\
    \ = -1;\n    int required_end = -1;\n    for (int vertex = 0; vertex < n; vertex++)\
    \ {\n        const int difference = out_degree[vertex] - in_degree[vertex];\n\
    \        if (difference == 1) {\n            if (required_start != -1) return\
    \ std::nullopt;\n            required_start = vertex;\n        } else if (difference\
    \ == -1) {\n            if (required_end != -1) return std::nullopt;\n       \
    \     required_end = vertex;\n        } else if (difference != 0) {\n        \
    \    return std::nullopt;\n        }\n    }\n    if ((required_start == -1) !=\
    \ (required_end == -1)) return std::nullopt;\n\n    int chosen_start = start;\n\
    \    if (active_edge_count == 0) {\n        if (chosen_start == -1 && n > 0) chosen_start\
    \ = 0;\n        return internal::hierholzer(graph, chosen_start, 0);\n    }\n\
    \    if (required_start != -1) {\n        if (chosen_start != -1 && chosen_start\
    \ != required_start) return std::nullopt;\n        chosen_start = required_start;\n\
    \    } else if (chosen_start == -1) {\n        for (int vertex = 0; vertex < n;\
    \ vertex++) {\n            if (out_degree[vertex] > 0) {\n                chosen_start\
    \ = vertex;\n                break;\n            }\n        }\n    } else if (out_degree[chosen_start]\
    \ == 0) {\n        return std::nullopt;\n    }\n    return internal::hierholzer(graph,\
    \ chosen_start, active_edge_count);\n}\n\ntemplate <class T>\nstd::optional<EulerianTrail>\
    \ undirected_eulerian_trail(\n    const Graph<T>& graph,\n    int start = -1\n\
    ) {\n    assert(start == -1 || (0 <= start && start < graph.size()));\n    const\
    \ int n = graph.size();\n    std::vector<int> incidence = internal::edge_incidence_count(graph);\n\
    \    std::vector<int> degree(n, 0);\n    int active_edge_count = 0;\n    for (int\
    \ vertex = 0; vertex < n; vertex++) {\n        for (const Edge<T>& edge : graph[vertex])\
    \ {\n            if (edge.alive) degree[vertex]++;\n        }\n    }\n    for\
    \ (int count : incidence) {\n        if (count == 0) continue;\n        assert(count\
    \ == 2);\n        active_edge_count++;\n    }\n\n    std::vector<int> odd;\n \
    \   for (int vertex = 0; vertex < n; vertex++) {\n        if (degree[vertex] &\
    \ 1) odd.push_back(vertex);\n    }\n    if (!odd.empty() && odd.size() != 2) return\
    \ std::nullopt;\n\n    int chosen_start = start;\n    if (active_edge_count ==\
    \ 0) {\n        if (chosen_start == -1 && n > 0) chosen_start = 0;\n        return\
    \ internal::hierholzer(graph, chosen_start, 0);\n    }\n    if (odd.size() ==\
    \ 2) {\n        if (chosen_start != -1 && chosen_start != odd[0] && chosen_start\
    \ != odd[1]) {\n            return std::nullopt;\n        }\n        if (chosen_start\
    \ == -1) chosen_start = odd[0];\n    } else if (chosen_start == -1) {\n      \
    \  for (int vertex = 0; vertex < n; vertex++) {\n            if (degree[vertex]\
    \ > 0) {\n                chosen_start = vertex;\n                break;\n   \
    \         }\n        }\n    } else if (degree[chosen_start] == 0) {\n        return\
    \ std::nullopt;\n    }\n    return internal::hierholzer(graph, chosen_start, active_edge_count);\n\
    }\n\n}  // namespace graph\n}  // namespace m1une\n\n\n#line 1 \"graph/functional_graph.hpp\"\
    \n\n\n\n#line 10 \"graph/functional_graph.hpp\"\n\n#line 1 \"graph/tree/detail/level_ancestor.hpp\"\
    \n\n\n\n#include <bit>\n#line 6 \"graph/tree/detail/level_ancestor.hpp\"\n\nnamespace\
    \ m1une::tree::internal {\n\n// A longest-child decomposition with each chain\
    \ extended upward by its\n// own length. Roots have depth zero, even when their\
    \ parent is on a cycle.\nclass AncestorLadders {\n    std::vector<int> position,\
    \ ladder;\n\n   public:\n    // Parents precede their children in order.\n   \
    \ void build(const std::vector<int>& order, const std::vector<int>& parent,\n\
    \               const std::vector<int>& depth) {\n        position.assign(parent.size(),\
    \ 0);\n        ladder.clear();\n        ladder.reserve(2 * order.size());\n  \
    \      std::vector<int> child(parent.size(), -1);\n        // Reuse position for\
    \ the height until all longest children are known.\n        for (auto it = order.rbegin();\
    \ it != order.rend(); ++it) {\n            int v = *it;\n            if (depth[v]\
    \ == 0) continue;\n            int p = parent[v];\n            if (position[p]\
    \ <= position[v]) {\n                position[p] = position[v] + 1;\n        \
    \        child[p] = v;\n            }\n        }\n        for (int leaf : order)\
    \ {\n            if (child[leaf] != -1) continue;\n            int v = leaf;\n\
    \            while (true) {\n                position[v] = int(ladder.size());\n\
    \                ladder.push_back(v);\n                if (!depth[v] || child[parent[v]]\
    \ != v) break;\n                v = parent[v];\n            }\n            int\
    \ length = depth[leaf] - depth[v] + 1;\n            while (length-- && depth[v])\
    \ {\n                v = parent[v];\n                ladder.push_back(v);\n  \
    \          }\n        }\n    }\n\n    // Requires 0 <= k <= depth[v]. The first\
    \ jump lands at a vertex\n    // of height >= 2^bit, so its ladder covers the\
    \ whole remainder.\n    int ancestor(const std::vector<std::vector<int>>& up,\
    \ int v, int k) const {\n        if (!k) return v;\n        int bit = std::bit_width(unsigned(k))\
    \ - 1;\n        int u = up[bit][v];\n        return ladder[position[u] + (k -\
    \ (1 << bit))];\n    }\n};\n\n}  // namespace m1une::tree::internal\n\n\n#line\
    \ 12 \"graph/functional_graph.hpp\"\n\nnamespace m1une {\nnamespace graph {\n\n\
    struct FunctionalGraphDecomposition {\n    int component_count = 0;\n    std::vector<int>\
    \ successor;\n    std::vector<std::vector<int>> predecessors;\n    std::vector<std::vector<int>>\
    \ cycles;\n    std::vector<int> component;\n    std::vector<int> component_size;\n\
    \    std::vector<int> cycle_entry;\n    std::vector<int> cycle_position;\n   \
    \ std::vector<int> distance_to_cycle;\n\n   protected:\n    void check_vertex(int\
    \ vertex) const {\n        assert(0 <= vertex && vertex < size());\n    }\n\n\
    \    void decompose(const std::vector<int>& successor_) {\n        successor =\
    \ successor_;\n        const int n = size();\n        for (int to : successor)\
    \ assert(0 <= to && to < n);\n\n        component_count = 0;\n        predecessors.assign(n,\
    \ {});\n        cycles.clear();\n        component.assign(n, -1);\n        cycle_entry.assign(n,\
    \ -1);\n        cycle_position.assign(n, -1);\n        distance_to_cycle.assign(n,\
    \ -1);\n\n        std::vector<int> indegree(n, 0);\n        for (int vertex =\
    \ 0; vertex < n; vertex++) {\n            predecessors[successor[vertex]].push_back(vertex);\n\
    \            indegree[successor[vertex]]++;\n        }\n\n        std::queue<int>\
    \ queue;\n        std::vector<char> removed(n, false);\n        for (int vertex\
    \ = 0; vertex < n; vertex++) {\n            if (indegree[vertex] == 0) queue.push(vertex);\n\
    \        }\n        while (!queue.empty()) {\n            const int vertex = queue.front();\n\
    \            queue.pop();\n            removed[vertex] = true;\n            const\
    \ int to = successor[vertex];\n            indegree[to]--;\n            if (indegree[to]\
    \ == 0) queue.push(to);\n        }\n\n        for (int start = 0; start < n; start++)\
    \ {\n            if (removed[start] || component[start] != -1) continue;\n   \
    \         const int component_id = int(cycles.size());\n            std::vector<int>\
    \ cycle;\n            int vertex = start;\n            do {\n                const\
    \ int position = int(cycle.size());\n                cycle.push_back(vertex);\n\
    \                component[vertex] = component_id;\n                cycle_entry[vertex]\
    \ = vertex;\n                cycle_position[vertex] = position;\n            \
    \    distance_to_cycle[vertex] = 0;\n                vertex = successor[vertex];\n\
    \            } while (vertex != start);\n            cycles.push_back(std::move(cycle));\n\
    \        }\n        component_count = int(cycles.size());\n\n        for (const\
    \ std::vector<int>& cycle : cycles) {\n            for (int vertex : cycle) queue.push(vertex);\n\
    \        }\n        while (!queue.empty()) {\n            const int vertex = queue.front();\n\
    \            queue.pop();\n            for (int from : predecessors[vertex]) {\n\
    \                if (component[from] != -1) continue;\n                component[from]\
    \ = component[vertex];\n                cycle_entry[from] = cycle_entry[vertex];\n\
    \                cycle_position[from] = cycle_position[vertex];\n            \
    \    distance_to_cycle[from] = distance_to_cycle[vertex] + 1;\n              \
    \  queue.push(from);\n            }\n        }\n\n        component_size.assign(component_count,\
    \ 0);\n        for (int component_id : component) component_size[component_id]++;\n\
    \    }\n\n   public:\n    FunctionalGraphDecomposition() = default;\n\n    explicit\
    \ FunctionalGraphDecomposition(const std::vector<int>& successor_) {\n       \
    \ decompose(successor_);\n    }\n\n    int size() const {\n        return int(successor.size());\n\
    \    }\n\n    bool empty() const {\n        return successor.empty();\n    }\n\
    \n    bool same_component(int first, int second) const {\n        check_vertex(first);\n\
    \        check_vertex(second);\n        return component[first] == component[second];\n\
    \    }\n\n    bool on_cycle(int vertex) const {\n        check_vertex(vertex);\n\
    \        return distance_to_cycle[vertex] == 0;\n    }\n\n    int cycle_size(int\
    \ vertex) const {\n        check_vertex(vertex);\n        return cycle_size_by_component(component[vertex]);\n\
    \    }\n\n    int cycle_size_by_component(int component_id) const {\n        return\
    \ int(cycle_by_component(component_id).size());\n    }\n\n    const std::vector<int>&\
    \ cycle_by_component(int component_id) const {\n        assert(0 <= component_id\
    \ && component_id < component_count);\n        return cycles[component_id];\n\
    \    }\n\n    int orbit_size(int vertex) const {\n        check_vertex(vertex);\n\
    \        return distance_to_cycle[vertex] + cycle_size(vertex);\n    }\n\n   \
    \ // Rewind the cycle entry to time zero. Its vertex id identifies\n    // the\
    \ entire class, including the component.\n    int meeting_class(int vertex) const\
    \ {\n        check_vertex(vertex);\n        const auto& cycle = cycles[component[vertex]];\n\
    \        int phase = cycle_position[vertex] - distance_to_cycle[vertex] % int(cycle.size());\n\
    \        if (phase < 0) phase += int(cycle.size());\n        return cycle[phase];\n\
    \    }\n};\n\nstruct FunctionalGraph : FunctionalGraphDecomposition {\n   private:\n\
    \    std::vector<std::vector<int>> _up;\n    tree::internal::AncestorLadders _ladders;\n\
    \n    int advance_before_cycle(int vertex, int steps) const {\n        assert(0\
    \ <= steps && steps <= distance_to_cycle[vertex]);\n        return _ladders.ancestor(_up,\
    \ vertex, steps);\n    }\n\n   public:\n    FunctionalGraph() = default;\n\n \
    \   explicit FunctionalGraph(const std::vector<int>& successor_) {\n        build(successor_);\n\
    \    }\n\n    void build(const std::vector<int>& successor_) {\n        decompose(successor_);\n\
    \        const int n = size();\n        int log = 1;\n        while ((std::uint64_t(1)\
    \ << log) <= std::uint64_t(n)) log++;\n        _up.assign(log, successor);\n \
    \       for (int bit = 1; bit < log; bit++) {\n            for (int vertex = 0;\
    \ vertex < n; vertex++) {\n                _up[bit][vertex] = _up[bit - 1][_up[bit\
    \ - 1][vertex]];\n            }\n        }\n        // Ignore cycle edges when\
    \ ordering the reverse forest.\n        std::vector<int> order;\n        order.reserve(n);\n\
    \        for (const auto& cycle : cycles) {\n            order.insert(order.end(),\
    \ cycle.begin(), cycle.end());\n        }\n        if (int(order.size()) == n)\
    \ {\n            _ladders = {};\n            return;\n        }\n        for (int\
    \ i = 0; i < n; ++i) {\n            for (int v : predecessors[order[i]]) {\n \
    \               if (distance_to_cycle[v]) order.push_back(v);\n            }\n\
    \        }\n        _ladders.build(order, successor, distance_to_cycle);\n   \
    \ }\n\n    // Row k contains the successor after 2^k steps.\n    const std::vector<std::vector<int>>&\
    \ jump_table() const {\n        return _up;\n    }\n\n    int jump(int vertex,\
    \ std::uint64_t steps) const {\n        check_vertex(vertex);\n        const int\
    \ tail_length = distance_to_cycle[vertex];\n        if (steps < std::uint64_t(tail_length))\
    \ {\n            return advance_before_cycle(vertex, int(steps));\n        }\n\
    \n        steps -= std::uint64_t(tail_length);\n        const int entry = cycle_entry[vertex];\n\
    \        const int length = cycle_size(entry);\n        const int offset = int(steps\
    \ % std::uint64_t(length));\n        const int position = (cycle_position[entry]\
    \ + offset) % length;\n        return cycles[component[vertex]][position];\n \
    \   }\n\n    long long distance(int from, int to) const {\n        check_vertex(from);\n\
    \        check_vertex(to);\n        if (!same_component(from, to)) return -1;\n\
    \n        if (!on_cycle(to)) {\n            if (distance_to_cycle[from] < distance_to_cycle[to])\
    \ return -1;\n            const int difference = distance_to_cycle[from] - distance_to_cycle[to];\n\
    \            return advance_before_cycle(from, difference) == to ? difference\
    \ : -1;\n        }\n\n        const int entry = cycle_entry[from];\n        const\
    \ int length = cycle_size(from);\n        int cycle_distance = cycle_position[to]\
    \ - cycle_position[entry];\n        if (cycle_distance < 0) cycle_distance +=\
    \ length;\n        return static_cast<long long>(distance_to_cycle[from]) + cycle_distance;\n\
    \    }\n\n    bool reachable(int from, int to) const {\n        return distance(from,\
    \ to) != -1;\n    }\n\n    std::vector<int> path(int from, int to) const {\n \
    \       const long long path_length = distance(from, to);\n        if (path_length\
    \ == -1) return {};\n\n        std::vector<int> result;\n        result.reserve(path_length\
    \ + 1);\n        for (long long step = 0; step <= path_length; step++) {\n   \
    \         result.push_back(from);\n            from = successor[from];\n     \
    \   }\n        return result;\n    }\n\n    std::vector<int> orbit(int vertex)\
    \ const {\n        check_vertex(vertex);\n        const int length = orbit_size(vertex);\n\
    \        std::vector<int> result;\n        result.reserve(length);\n        for\
    \ (int step = 0; step < length; step++) {\n            result.push_back(vertex);\n\
    \            vertex = successor[vertex];\n        }\n        return result;\n\
    \    }\n\n    std::uint64_t visit_count(\n        int from,\n        int to,\n\
    \        std::uint64_t step_count\n    ) const {\n        const long long first_visit\
    \ = distance(from, to);\n        if (first_visit == -1 ||\n            std::uint64_t(first_visit)\
    \ >= step_count) {\n            return 0;\n        }\n        if (!on_cycle(to))\
    \ return 1;\n\n        const std::uint64_t remaining =\n            step_count\
    \ - 1 - std::uint64_t(first_visit);\n        return 1 + remaining / std::uint64_t(cycle_size(to));\n\
    \    }\n\n    long long first_meeting_time(int first, int second) const {\n  \
    \      check_vertex(first);\n        check_vertex(second);\n        if (!same_component(first,\
    \ second)) return -1;\n        if (first == second) return 0;\n\n        const\
    \ int first_depth = distance_to_cycle[first];\n        const int second_depth\
    \ = distance_to_cycle[second];\n        if (first_depth == second_depth &&\n \
    \           cycle_entry[first] == cycle_entry[second]) {\n            int elapsed\
    \ = 0;\n            for (int bit = int(_up.size()) - 1; bit >= 0; bit--) {\n \
    \               const int steps = 1 << bit;\n                if (first_depth -\
    \ elapsed < steps) continue;\n                const int next_first = _up[bit][first];\n\
    \                const int next_second = _up[bit][second];\n                if\
    \ (next_first == next_second) continue;\n                first = next_first;\n\
    \                second = next_second;\n                elapsed += steps;\n  \
    \          }\n            return elapsed + 1;\n        }\n\n        if (meeting_class(first)\
    \ != meeting_class(second)) return -1;\n        return std::max(first_depth, second_depth);\n\
    \    }\n\n    int first_meeting_vertex(int first, int second) const {\n      \
    \  const long long time = first_meeting_time(first, second);\n        if (time\
    \ == -1) return -1;\n        return jump(first, std::uint64_t(time));\n    }\n\
    };\n\n}  // namespace graph\n}  // namespace m1une\n\n\n#line 1 \"graph/incremental_scc.hpp\"\
    \n\n\n\n#line 9 \"graph/incremental_scc.hpp\"\n\n#line 11 \"graph/incremental_scc.hpp\"\
    \n\nnamespace m1une {\nnamespace graph {\n\nnamespace incremental_scc_detail {\n\
    \nstruct EdgeEvent {\n    int id;\n    int from;\n    int to;\n};\n\ninline std::vector<int>\
    \ component_ids(\n    int vertex_count,\n    const std::vector<EdgeEvent>& edges,\n\
    \    int time\n) {\n    std::vector<int> begin(vertex_count + 1, 0);\n    std::vector<int>\
    \ reverse_begin(vertex_count + 1, 0);\n    int edge_count = 0;\n    for (const\
    \ EdgeEvent& edge : edges) {\n        if (edge.id >= time) continue;\n       \
    \ begin[edge.from + 1]++;\n        reverse_begin[edge.to + 1]++;\n        edge_count++;\n\
    \    }\n    for (int vertex = 0; vertex < vertex_count; vertex++) {\n        begin[vertex\
    \ + 1] += begin[vertex];\n        reverse_begin[vertex + 1] += reverse_begin[vertex];\n\
    \    }\n\n    std::vector<int> adjacency(edge_count);\n    std::vector<int> reverse_adjacency(edge_count);\n\
    \    std::vector<int> cursor = begin;\n    std::vector<int> reverse_cursor = reverse_begin;\n\
    \    for (const EdgeEvent& edge : edges) {\n        if (edge.id >= time) continue;\n\
    \        adjacency[cursor[edge.from]++] = edge.to;\n        reverse_adjacency[reverse_cursor[edge.to]++]\
    \ = edge.from;\n    }\n    std::vector<int>().swap(cursor);\n    std::vector<int>().swap(reverse_cursor);\n\
    \n    std::vector<char> visited(vertex_count, false);\n    std::vector<int> next_position(begin.begin(),\
    \ begin.end() - 1);\n    std::vector<int> order;\n    order.reserve(vertex_count);\n\
    \    std::vector<int> stack;\n    for (int start = 0; start < vertex_count; start++)\
    \ {\n        if (visited[start]) continue;\n        visited[start] = true;\n \
    \       stack.push_back(start);\n        while (!stack.empty()) {\n          \
    \  const int vertex = stack.back();\n            int& position = next_position[vertex];\n\
    \            if (position < begin[vertex + 1]) {\n                const int to\
    \ = adjacency[position++];\n                if (!visited[to]) {\n            \
    \        visited[to] = true;\n                    stack.push_back(to);\n     \
    \           }\n            } else {\n                order.push_back(vertex);\n\
    \                stack.pop_back();\n            }\n        }\n    }\n\n    std::vector<int>\
    \ component(vertex_count, -1);\n    int component_count = 0;\n    for (auto iterator\
    \ = order.rbegin(); iterator != order.rend(); ++iterator) {\n        const int\
    \ start = *iterator;\n        if (component[start] != -1) continue;\n        component[start]\
    \ = component_count;\n        stack.push_back(start);\n        while (!stack.empty())\
    \ {\n            const int vertex = stack.back();\n            stack.pop_back();\n\
    \            for (int position = reverse_begin[vertex];\n                 position\
    \ < reverse_begin[vertex + 1]; position++) {\n                const int to = reverse_adjacency[position];\n\
    \                if (component[to] != -1) continue;\n                component[to]\
    \ = component_count;\n                stack.push_back(to);\n            }\n  \
    \      }\n        component_count++;\n    }\n    return component;\n}\n\n}  //\
    \ namespace incremental_scc_detail\n\n// For every directed edge e, returns the\
    \ first time t after e is inserted such\n// that its endpoints are in the same\
    \ SCC. At time t, edges with IDs less than\n// t have been inserted. edge_count()\
    \ + 1 means this never happens.\ntemplate <class T>\nstd::vector<int> incremental_scc(const\
    \ Graph<T>& graph) {\n    using incremental_scc_detail::EdgeEvent;\n    using\
    \ incremental_scc_detail::component_ids;\n\n    const int vertex_count = graph.size();\n\
    \    const int edge_count = graph.edge_count();\n    const int never = edge_count\
    \ + 1;\n    std::vector<int> merge_time(edge_count, never);\n    if (edge_count\
    \ == 0) return merge_time;\n\n    std::vector<EdgeEvent> edges_by_id(edge_count);\n\
    \    std::vector<char> initialized(edge_count, false);\n    for (int vertex =\
    \ 0; vertex < vertex_count; vertex++) {\n        for (const Edge<T>& edge : graph[vertex])\
    \ {\n            assert(0 <= edge.id && edge.id < edge_count);\n            assert(!initialized[edge.id]);\n\
    \            if (initialized[edge.id]) continue;\n            initialized[edge.id]\
    \ = true;\n            edges_by_id[edge.id] = EdgeEvent{edge.id, edge.from, edge.to};\n\
    \        }\n    }\n\n    std::vector<EdgeEvent> events;\n    events.reserve(edge_count);\n\
    \    for (int edge_id = 0; edge_id < edge_count; edge_id++) {\n        assert(initialized[edge_id]);\n\
    \        if (graph.is_edge_alive(edge_id)) {\n            events.push_back(edges_by_id[edge_id]);\n\
    \        }\n    }\n    std::vector<EdgeEvent>().swap(edges_by_id);\n    std::vector<char>().swap(initialized);\n\
    \n    std::vector<int> new_index(vertex_count, -1);\n    auto divide = [&](\n\
    \        auto&& self,\n        std::vector<EdgeEvent> current,\n        int left,\n\
    \        int right\n    ) -> void {\n        if (current.empty() || right == left\
    \ + 1) return;\n        const int middle = left + (right - left) / 2;\n\n    \
    \    std::vector<int> touched;\n        touched.reserve(std::min(\n          \
    \  std::size_t(vertex_count),\n            current.size() * 2\n        ));\n \
    \       int compressed_count = 0;\n        for (const EdgeEvent& edge : current)\
    \ {\n            if (new_index[edge.from] == -1) {\n                new_index[edge.from]\
    \ = compressed_count++;\n                touched.push_back(edge.from);\n     \
    \       }\n            if (new_index[edge.to] == -1) {\n                new_index[edge.to]\
    \ = compressed_count++;\n                touched.push_back(edge.to);\n       \
    \     }\n        }\n        for (EdgeEvent& edge : current) {\n            edge.from\
    \ = new_index[edge.from];\n            edge.to = new_index[edge.to];\n       \
    \ }\n        for (int vertex : touched) new_index[vertex] = -1;\n\n        std::vector<EdgeEvent>\
    \ earlier;\n        std::vector<EdgeEvent> later;\n        earlier.reserve(current.size()\
    \ / 2);\n        later.reserve(current.size() / 2);\n        {\n            std::vector<int>\
    \ component =\n                component_ids(compressed_count, current, middle);\n\
    \            for (const EdgeEvent& edge : current) {\n                const int\
    \ from_component = component[edge.from];\n                const int to_component\
    \ = component[edge.to];\n                if (edge.id < middle &&\n           \
    \         from_component == to_component) {\n                    merge_time[edge.id]\
    \ =\n                        std::min(merge_time[edge.id], middle);\n        \
    \            earlier.push_back(edge);\n                } else {\n            \
    \        later.push_back(EdgeEvent{\n                        edge.id,\n      \
    \                  from_component,\n                        to_component\n   \
    \                 });\n                }\n            }\n        }\n\n       \
    \ std::vector<EdgeEvent>().swap(current);\n        self(self, std::move(earlier),\
    \ left, middle);\n        self(self, std::move(later), middle, right);\n    };\n\
    \    divide(divide, std::move(events), 0, edge_count + 1);\n    return merge_time;\n\
    }\n\n}  // namespace graph\n}  // namespace m1une\n\n\n#line 1 \"graph/order_constraints.hpp\"\
    \n\n\n\n#line 8 \"graph/order_constraints.hpp\"\n\n#line 1 \"graph/scc.hpp\"\n\
    \n\n\n#line 9 \"graph/scc.hpp\"\n\n#line 11 \"graph/scc.hpp\"\n\nnamespace m1une\
    \ {\nnamespace graph {\n\nstruct SccResult {\n    int count;\n    std::vector<int>\
    \ comp;\n    std::vector<std::vector<int>> groups;\n\n    bool same(int u, int\
    \ v) const {\n        assert(0 <= u && u < int(comp.size()));\n        assert(0\
    \ <= v && v < int(comp.size()));\n        return comp[u] == comp[v];\n    }\n\n\
    \    template <class T>\n    Graph<int> dag(const Graph<T>& g) const {\n     \
    \   assert(int(comp.size()) == g.size());\n        // Deduplicate while scanning\
    \ each component. Store only distinct edges.\n        std::vector<int> last(count,\
    \ -1), offset(count + 1), to;\n        bool sorted = true;\n        for (int a\
    \ = 0; a < count; ++a) {\n            int previous = -1;\n            for (int\
    \ v : groups[a]) {\n                for (const auto& e : g[v]) {\n           \
    \         if (!e.alive) continue;\n                    int b = comp[e.to];\n \
    \                   if (a == b || last[b] == a) continue;\n                  \
    \  last[b] = a;\n                    if (previous > b) sorted = false;\n     \
    \               previous = b;\n                    to.push_back(b);\n        \
    \        }\n            }\n            offset[a + 1] = int(to.size());\n     \
    \   }\n\n        if (!sorted) {\n            // Group sources by destination,\
    \ then scatter in increasing\n            // destination order to retain lexicographic\
    \ edge IDs.\n            std::fill(last.begin(), last.end(), 0);\n           \
    \ for (int b : to) ++last[b];\n            for (int b = 1; b < count; ++b) last[b]\
    \ += last[b - 1];\n            std::vector<int> from(to.size());\n           \
    \ for (int a = 0; a < count; ++a) {\n                for (int i = offset[a]; i\
    \ < offset[a + 1]; ++i) from[--last[to[i]]] = a;\n            }\n            auto\
    \ cursor = offset;\n            for (int b = 0; b < count; ++b) {\n          \
    \      int end = b + 1 < count ? last[b + 1] : int(to.size());\n             \
    \   for (int i = last[b]; i < end; ++i) to[cursor[from[i]]++] = b;\n         \
    \   }\n        }\n        Graph<int> result(count);\n        for (int a = 0; a\
    \ < count; ++a) {\n            for (int i = offset[a]; i < offset[a + 1]; ++i)\
    \ result.add_directed_edge(a, to[i]);\n        }\n        return result;\n   \
    \ }\n};\n\ntemplate <class T>\nSccResult strongly_connected_components(const Graph<T>&\
    \ g) {\n    const int n = g.size();\n    std::vector<std::vector<int>> reverse_graph(n);\n\
    \    for (int vertex = 0; vertex < n; vertex++) {\n        for (const auto& edge\
    \ : g[vertex]) {\n            if (edge.alive) reverse_graph[edge.to].push_back(vertex);\n\
    \        }\n    }\n\n    std::vector<char> seen(n, false);\n    std::vector<int>\
    \ order;\n    order.reserve(n);\n    std::vector<std::pair<int, std::size_t>>\
    \ dfs_stack;\n    for (int start = 0; start < n; start++) {\n        if (seen[start])\
    \ continue;\n        seen[start] = true;\n        dfs_stack.emplace_back(start,\
    \ 0);\n        while (!dfs_stack.empty()) {\n            int vertex = dfs_stack.back().first;\n\
    \            std::size_t& edge_index = dfs_stack.back().second;\n            while\
    \ (edge_index < g[vertex].size() &&\n                   !g[vertex][edge_index].alive)\
    \ {\n                edge_index++;\n            }\n            if (edge_index\
    \ == g[vertex].size()) {\n                order.push_back(vertex);\n         \
    \       dfs_stack.pop_back();\n                continue;\n            }\n    \
    \        const int to = g[vertex][edge_index++].to;\n            if (!seen[to])\
    \ {\n                seen[to] = true;\n                dfs_stack.emplace_back(to,\
    \ 0);\n            }\n        }\n    }\n\n    std::vector<int> comp(n, -1);\n\
    \    std::vector<std::vector<int>> groups;\n    std::vector<int> stack;\n    for\
    \ (auto iterator = order.rbegin(); iterator != order.rend(); ++iterator) {\n \
    \       const int start = *iterator;\n        if (comp[start] != -1) continue;\n\
    \        const int component = int(groups.size());\n        groups.emplace_back();\n\
    \        comp[start] = component;\n        stack.push_back(start);\n        while\
    \ (!stack.empty()) {\n            const int vertex = stack.back();\n         \
    \   stack.pop_back();\n            groups.back().push_back(vertex);\n        \
    \    for (int to : reverse_graph[vertex]) {\n                if (comp[to] != -1)\
    \ continue;\n                comp[to] = component;\n                stack.push_back(to);\n\
    \            }\n        }\n    }\n\n    return SccResult{int(groups.size()), std::move(comp),\
    \ std::move(groups)};\n}\n\n}  // namespace graph\n}  // namespace m1une\n\n\n\
    #line 10 \"graph/order_constraints.hpp\"\n\nnamespace m1une::graph {\n\n// Each\
    \ active edge u -> v encodes x[u] + cost <= x[v], with cost 0 or 1.\n// Return\
    \ the componentwise least nonnegative integer solution, if it exists.\ninline\
    \ std::optional<std::vector<int>> solve_order_constraints(const Graph<int>& g)\
    \ {\n    const auto scc = strongly_connected_components(g);\n    std::vector<int>\
    \ lower(scc.count), answer(g.size());\n    // Components are already topologically\
    \ ordered. No condensed graph needed.\n    for (int c = 0; c < scc.count; ++c)\
    \ {\n        for (int u : scc.groups[c]) {\n            answer[u] = lower[c];\n\
    \            for (const auto& e : g[u]) {\n                if (!e.alive) continue;\n\
    \                assert(e.cost == 0 || e.cost == 1);\n                const int\
    \ d = scc.comp[e.to];\n                if (c == d) {\n                    if (e.cost\
    \ == 1) return std::nullopt;\n                } else {\n                    lower[d]\
    \ = std::max(lower[d], lower[c] + e.cost);\n                }\n            }\n\
    \        }\n    }\n    return answer;\n}\n\n}  // namespace m1une::graph\n\n\n\
    #line 1 \"graph/shortest_path.hpp\"\n\n\n\n#line 1 \"graph/bellman_ford.hpp\"\n\
    \n\n\n#line 9 \"graph/bellman_ford.hpp\"\n\n#line 11 \"graph/bellman_ford.hpp\"\
    \n\nnamespace m1une {\nnamespace graph {\n\ntemplate <class T>\nstruct BellmanFordResult\
    \ {\n    std::vector<T> dist;\n    std::vector<int> parent;\n    std::vector<int>\
    \ parent_edge;\n    std::vector<bool> negative;\n    T inf;\n    bool has_negative_cycle;\n\
    \n    std::vector<bool> reached;\n\n    bool reachable(int v) const {\n      \
    \  assert(0 <= v && v < int(dist.size()));\n        return reached[v];\n    }\n\
    \n    bool affected_by_negative_cycle(int v) const {\n        assert(0 <= v &&\
    \ v < int(negative.size()));\n        return negative[v];\n    }\n\n    std::vector<int>\
    \ path(int t) const {\n        assert(reachable(t));\n        assert(!affected_by_negative_cycle(t));\n\
    \        std::vector<int> result;\n        for (int v = t; v != -1; v = parent[v])\
    \ result.push_back(v);\n        std::reverse(result.begin(), result.end());\n\
    \        return result;\n    }\n};\n\ntemplate <class T>\nBellmanFordResult<T>\
    \ bellman_ford(const Graph<T>& g, const std::vector<int>& sources,\n         \
    \                         T inf = std::numeric_limits<T>::max() / T(4)) {\n  \
    \  int n = g.size();\n    BellmanFordResult<T> result;\n    result.dist.assign(n,\
    \ inf);\n    result.reached.assign(n, false);\n    result.parent.assign(n, -1);\n\
    \    result.parent_edge.assign(n, -1);\n    result.negative.assign(n, false);\n\
    \    result.inf = inf;\n    result.has_negative_cycle = false;\n\n    for (int\
    \ s : sources) {\n        assert(0 <= s && s < n);\n        result.reached[s]\
    \ = true;\n        result.dist[s] = T(0);\n    }\n\n    std::vector<int> relaxed_vertices;\n\
    \    for (int iter = 0; iter < n; iter++) {\n        bool updated = false;\n \
    \       for (int v = 0; v < n; v++) {\n            if (!result.reached[v]) continue;\n\
    \            for (const auto& e : g[v]) {\n                if (!e.alive) continue;\n\
    \                T nd = result.dist[v] + e.cost;\n                if (result.reached[e.to]\
    \ && result.dist[e.to] <= nd) continue;\n                result.reached[e.to]\
    \ = true;\n                result.dist[e.to] = nd;\n                result.parent[e.to]\
    \ = v;\n                result.parent_edge[e.to] = e.id;\n                updated\
    \ = true;\n                if (iter == n - 1) relaxed_vertices.push_back(e.to);\n\
    \            }\n        }\n        if (!updated) break;\n    }\n\n    std::queue<int>\
    \ que;\n    for (int v : relaxed_vertices) {\n        if (result.negative[v])\
    \ continue;\n        result.negative[v] = true;\n        que.push(v);\n    }\n\
    \    while (!que.empty()) {\n        int v = que.front();\n        que.pop();\n\
    \        for (const auto& e : g[v]) {\n            if (!e.alive) continue;\n \
    \           if (result.negative[e.to]) continue;\n            result.negative[e.to]\
    \ = true;\n            que.push(e.to);\n        }\n    }\n\n    for (bool x :\
    \ result.negative) result.has_negative_cycle = result.has_negative_cycle || x;\n\
    \    return result;\n}\n\ntemplate <class T>\nBellmanFordResult<T> bellman_ford(const\
    \ Graph<T>& g, int s, T inf = std::numeric_limits<T>::max() / T(4)) {\n    return\
    \ bellman_ford(g, std::vector<int>{s}, inf);\n}\n\n}  // namespace graph\n}  //\
    \ namespace m1une\n\n\n#line 1 \"graph/bfs.hpp\"\n\n\n\n#line 11 \"graph/bfs.hpp\"\
    \n\n#line 13 \"graph/bfs.hpp\"\n\nnamespace m1une {\nnamespace graph {\n\nstruct\
    \ BfsResult {\n    std::vector<int> dist;\n    std::vector<int> parent;\n    std::vector<int>\
    \ parent_edge;\n\n    bool reachable(int v) const {\n        assert(0 <= v &&\
    \ v < int(dist.size()));\n        return dist[v] != -1;\n    }\n\n    std::vector<int>\
    \ path(int t) const {\n        assert(reachable(t));\n        std::vector<int>\
    \ result;\n        for (int v = t; v != -1; v = parent[v]) result.push_back(v);\n\
    \        std::reverse(result.begin(), result.end());\n        return result;\n\
    \    }\n};\n\nnamespace bfs_detail {\n\ntemplate <class Callback>\nconcept BfsCallback\
    \ =\n    std::invocable<Callback&, int, int> ||\n    std::invocable<Callback&,\
    \ int>;\n\ntemplate <BfsCallback Callback>\nvoid invoke_callback(Callback& callback,\
    \ int vertex, int parent) {\n    if constexpr (std::invocable<Callback&, int,\
    \ int>) {\n        std::invoke(callback, vertex, parent);\n    } else {\n    \
    \    std::invoke(callback, vertex);\n    }\n}\n\ntemplate <class T, class Callback>\n\
    BfsResult run_bfs(\n    const Graph<T>& g,\n    const std::vector<int>& sources,\n\
    \    Callback& callback\n) {\n    int n = g.size();\n    BfsResult result;\n \
    \   result.dist.assign(n, -1);\n    result.parent.assign(n, -1);\n    result.parent_edge.assign(n,\
    \ -1);\n\n    std::queue<int> que;\n    for (int s : sources) {\n        assert(0\
    \ <= s && s < n);\n        if (result.dist[s] != -1) continue;\n        result.dist[s]\
    \ = 0;\n        invoke_callback(callback, s, -1);\n        que.push(s);\n    }\n\
    \n    while (!que.empty()) {\n        int v = que.front();\n        que.pop();\n\
    \        for (const auto& e : g[v]) {\n            if (!e.alive) continue;\n \
    \           if (result.dist[e.to] != -1) continue;\n            result.dist[e.to]\
    \ = result.dist[v] + 1;\n            result.parent[e.to] = v;\n            result.parent_edge[e.to]\
    \ = e.id;\n            invoke_callback(callback, e.to, v);\n            que.push(e.to);\n\
    \        }\n    }\n\n    return result;\n}\n\n}  // namespace bfs_detail\n\ntemplate\
    \ <class T>\nBfsResult bfs(const Graph<T>& g, const std::vector<int>& sources)\
    \ {\n    auto callback = [](int) {};\n    return bfs_detail::run_bfs(g, sources,\
    \ callback);\n}\n\ntemplate <class T>\nBfsResult bfs(const Graph<T>& g, int s)\
    \ {\n    return bfs(g, std::vector<int>{s});\n}\n\ntemplate <class T, class Callback>\n\
    requires bfs_detail::BfsCallback<Callback>\nBfsResult bfs(\n    const Graph<T>&\
    \ g,\n    const std::vector<int>& sources,\n    Callback&& callback\n) {\n   \
    \ return bfs_detail::run_bfs(g, sources, callback);\n}\n\ntemplate <class T, class\
    \ Callback>\nrequires bfs_detail::BfsCallback<Callback>\nBfsResult bfs(const Graph<T>&\
    \ g, int source, Callback&& callback) {\n    return bfs(\n        g,\n       \
    \ std::vector<int>{source},\n        std::forward<Callback>(callback)\n    );\n\
    }\n\n}  // namespace graph\n}  // namespace m1une\n\n\n#line 1 \"graph/colored_dijkstra.hpp\"\
    \n\n\n\n#line 8 \"graph/colored_dijkstra.hpp\"\n\n#line 1 \"algo/sequence/two_best_by_color.hpp\"\
    \n\n\n\n#line 7 \"algo/sequence/two_best_by_color.hpp\"\n\nnamespace m1une::algo\
    \ {\n\ntemplate <class T, class Compare = std::less<T>>\nclass TwoBestByColor\
    \ {\n   public:\n    struct Entry {\n        int color;\n        T value;\n  \
    \  };\n\n   private:\n    [[no_unique_address]] Compare better;\n    std::optional<Entry>\
    \ first, other;\n\n   public:\n    TwoBestByColor() = default;\n    explicit TwoBestByColor(Compare\
    \ compare) : better(std::move(compare)) {}\n\n    bool offer(int color, const\
    \ T& value) {\n        if (!first || color == first->color) {\n            if\
    \ (first && !better(value, first->value)) return false;\n            first = Entry{color,\
    \ value};\n            return true;\n        }\n        if (other && !better(value,\
    \ other->value)) return false;\n        other = Entry{color, value};\n       \
    \ if (better(other->value, first->value)) std::swap(first, other);\n        return\
    \ true;\n    }\n\n    void merge(const TwoBestByColor& rhs) {\n        if (rhs.first)\
    \ offer(rhs.first->color, rhs.first->value);\n        if (rhs.other) offer(rhs.other->color,\
    \ rhs.other->value);\n    }\n\n    std::optional<Entry> best() const { return\
    \ first; }\n    std::optional<Entry> second() const { return other; }\n    std::optional<Entry>\
    \ excluding(int color) const {\n        return first && first->color == color\
    \ ? other : first;\n    }\n};\n\n}  // namespace m1une::algo\n\n\n#line 1 \"graph/dijkstra.hpp\"\
    \n\n\n\n#line 8 \"graph/dijkstra.hpp\"\n\n#line 10 \"graph/dijkstra.hpp\"\n\n\
    namespace m1une {\nnamespace graph {\n\ntemplate <class T>\nstruct DijkstraResult\
    \ {\n    std::vector<T> dist;\n    std::vector<char> reached;\n    std::vector<int>\
    \ parent;\n    std::vector<int> parent_edge;\n    T inf = T();\n\n    bool reachable(int\
    \ v) const {\n        assert(0 <= v && v < int(dist.size()));\n        return\
    \ reached[v];\n    }\n\n    std::vector<int> path(int t) const {\n        assert(reachable(t));\n\
    \        std::vector<int> result;\n        for (int v = t; v != -1; v = parent[v])\
    \ result.push_back(v);\n        std::reverse(result.begin(), result.end());\n\
    \        return result;\n    }\n};\n\nnamespace internal {\n\ntemplate <class\
    \ T>\nclass DijkstraHeap {\n   private:\n    const std::vector<T>& dist_;\n  \
    \  std::vector<int> heap_;\n    std::vector<int> position_;\n\n    bool less(int\
    \ first, int second) const {\n        return dist_[heap_[first]] < dist_[heap_[second]];\n\
    \    }\n\n    void swap_nodes(int first, int second) {\n        std::swap(heap_[first],\
    \ heap_[second]);\n        position_[heap_[first]] = first;\n        position_[heap_[second]]\
    \ = second;\n    }\n\n    void sift_up(int index) {\n        while (index != 0)\
    \ {\n            const int parent = (index - 1) / 2;\n            if (!less(index,\
    \ parent)) break;\n            swap_nodes(index, parent);\n            index =\
    \ parent;\n        }\n    }\n\n    void sift_down(int index) {\n        while\
    \ (2 * index + 1 < int(heap_.size())) {\n            int child = 2 * index + 1;\n\
    \            if (child + 1 < int(heap_.size()) && less(child + 1, child)) {\n\
    \                ++child;\n            }\n            if (!less(child, index))\
    \ break;\n            swap_nodes(index, child);\n            index = child;\n\
    \        }\n    }\n\n   public:\n    DijkstraHeap(const std::vector<T>& dist,\
    \ int size)\n        : dist_(dist), position_(size, -1) {\n        heap_.reserve(size);\n\
    \    }\n\n    bool empty() const {\n        return heap_.empty();\n    }\n\n \
    \   void push_or_decrease(int vertex) {\n        int& position = position_[vertex];\n\
    \        if (position == -1) {\n            position = int(heap_.size());\n  \
    \          heap_.push_back(vertex);\n        }\n        sift_up(position);\n \
    \   }\n\n    int pop_min() {\n        const int result = heap_.front();\n    \
    \    position_[result] = -1;\n        if (heap_.size() == 1) {\n            heap_.pop_back();\n\
    \            return result;\n        }\n        heap_.front() = heap_.back();\n\
    \        position_[heap_.front()] = 0;\n        heap_.pop_back();\n        sift_down(0);\n\
    \        return result;\n    }\n};\n\ntemplate <class T, class Initialize>\nDijkstraResult<T>\
    \ run_dijkstra(const Graph<T>& g, Initialize initialize) {\n    int n = g.size();\n\
    \    DijkstraResult<T> result;\n    result.dist.resize(n);\n    result.reached.assign(n,\
    \ false);\n    result.parent.assign(n, -1);\n    result.parent_edge.assign(n,\
    \ -1);\n\n    DijkstraHeap<T> que(result.dist, n);\n    initialize([&](int s,\
    \ const T& distance) {\n        assert(0 <= s && s < n);\n        if (result.reached[s]\
    \ && !(distance < result.dist[s])) return;\n        result.reached[s] = true;\n\
    \        result.dist[s] = distance;\n        que.push_or_decrease(s);\n    });\n\
    \n    while (!que.empty()) {\n        const int current = que.pop_min();\n   \
    \     for (const auto& e : g[current]) {\n            if (!e.alive) continue;\n\
    \            T nd = result.dist[current] + e.cost;\n            if (result.reached[e.to]\
    \ && !(nd < result.dist[e.to])) continue;\n            result.reached[e.to] =\
    \ true;\n            result.dist[e.to] = std::move(nd);\n            result.parent[e.to]\
    \ = current;\n            result.parent_edge[e.to] = e.id;\n            que.push_or_decrease(e.to);\n\
    \        }\n    }\n\n    return result;\n}\n\n}  // namespace internal\n\n// Minimize\
    \ initial_distance + path cost. Only edge costs must be nonnegative.\ntemplate\
    \ <class T>\nDijkstraResult<T> dijkstra_with_initial_distances(\n    const Graph<T>&\
    \ g, const std::vector<std::pair<int, T>>& sources) {\n    return internal::run_dijkstra(g,\
    \ [&](auto start) {\n        for (const auto& [s, distance] : sources) start(s,\
    \ distance);\n    });\n}\n\ntemplate <class T>\nDijkstraResult<T> dijkstra(const\
    \ Graph<T>& g, const std::vector<int>& sources) {\n    return internal::run_dijkstra(g,\
    \ [&](auto start) {\n        for (int s : sources) start(s, T());\n    });\n}\n\
    \ntemplate <class T>\nDijkstraResult<T> dijkstra(const Graph<T>& g, int s) {\n\
    \    return internal::run_dijkstra(g, [&](auto start) { start(s, T()); });\n}\n\
    \n// Compatibility overload: unreachable distances are replaced by inf after the\n\
    // search. Reachability itself never depends on this sentinel.\ntemplate <class\
    \ T>\nDijkstraResult<T> dijkstra(const Graph<T>& g,\n                        \
    \   const std::vector<int>& sources, const T& inf) {\n    DijkstraResult<T> result\
    \ = dijkstra(g, sources);\n    result.inf = inf;\n    for (int v = 0; v < int(result.dist.size());\
    \ v++) {\n        if (!result.reachable(v)) result.dist[v] = inf;\n    }\n   \
    \ return result;\n}\n\ntemplate <class T>\nDijkstraResult<T> dijkstra(const Graph<T>&\
    \ g, int s, const T& inf) {\n    return dijkstra(g, std::vector<int>{s}, inf);\n\
    }\n\n}  // namespace graph\n}  // namespace m1une\n\n\n#line 11 \"graph/colored_dijkstra.hpp\"\
    \n\nnamespace m1une::graph {\n\n// Retain the two best distinct source colors\
    \ at each vertex. A third\n// candidate is dominated for every possible single-color\
    \ exclusion, even\n// after extending all three by the same path.\ntemplate <class\
    \ T>\nstd::vector<algo::TwoBestByColor<std::pair<T, int>>> dijkstra_by_color(\n\
    \    const Graph<T>& g, const std::vector<int>& sources, const std::vector<int>&\
    \ color\n) {\n    using Key = std::pair<T, int>;\n    const int n = g.size();\n\
    \    assert(int(color.size()) == n && n <= std::numeric_limits<int>::max() / 2);\n\
    \    std::vector<Key> key(2 * n, Key{T{}, -1});\n    {\n        internal::DijkstraHeap<Key>\
    \ heap(key, 2 * n);\n        auto offer = [&](int v, const T& d, int s) {\n  \
    \          int a = 2 * v, b = a + 1;\n            auto matches = [&](int i) {\n\
    \                return key[i].second != -1 && color[key[i].second] == color[s];\n\
    \            };\n            // Keep each heap slot stable when its key decreases.\n\
    \            int i;\n            if (matches(a)) i = a;\n            else if (matches(b))\
    \ i = b;\n            else if (key[a].second == -1) i = a;\n            else if\
    \ (key[b].second == -1) i = b;\n            else i = key[a] < key[b] ? b : a;\n\
    \            Key next{d, s};\n            if (key[i].second != -1 && !(next <\
    \ key[i])) return;\n            key[i] = std::move(next);\n            heap.push_or_decrease(i);\n\
    \        };\n        for (int s : sources) {\n            assert(0 <= s && s <\
    \ n);\n            offer(s, T{}, s);\n        }\n        while (!heap.empty())\
    \ {\n            int i = heap.pop_min();\n            const auto& [d, s] = key[i];\n\
    \            for (const auto& e : g[i / 2]) if (e.alive) offer(e.to, d + e.cost,\
    \ s);\n        }\n    }\n    std::vector<algo::TwoBestByColor<Key>> result(n);\n\
    \    for (int i = 0; i < 2 * n; ++i) {\n        int s = key[i].second;\n     \
    \   if (s != -1) result[i / 2].offer(color[s], key[i]);\n    }\n    return result;\n\
    }\n\n}  // namespace m1une::graph\n\n\n#line 1 \"graph/cow_game.hpp\"\n\n\n\n\
    #line 10 \"graph/cow_game.hpp\"\n\nnamespace m1une {\nnamespace graph {\n\ntemplate\
    \ <class T>\nstruct CowGameConstraint {\n    int a;\n    int b;\n    T upper_bound;\n\
    };\n\ntemplate <class T>\nstruct CowGameSolution {\n    bool feasible = false;\n\
    \    std::vector<T> value;\n\n    bool is_feasible() const {\n        return feasible;\n\
    \    }\n};\n\ntemplate <class T>\nstruct CowGameUpperBounds {\n    bool feasible;\n\
    \    std::vector<T> upper_bound;\n    T inf;\n    std::vector<char> reached;\n\
    \n    bool is_feasible() const {\n        return feasible;\n    }\n\n    bool\
    \ bounded(int variable) const {\n        assert(0 <= variable && variable < int(upper_bound.size()));\n\
    \        return feasible && reached[variable];\n    }\n};\n\ntemplate <class T>\n\
    struct CowGameDifferenceBounds {\n    bool feasible;\n    std::optional<T> lower_bound;\n\
    \    std::optional<T> upper_bound;\n\n    bool is_feasible() const {\n       \
    \ return feasible;\n    }\n\n    bool bounded_below() const {\n        return\
    \ feasible && lower_bound.has_value();\n    }\n\n    bool bounded_above() const\
    \ {\n        return feasible && upper_bound.has_value();\n    }\n};\n\ntemplate\
    \ <class T>\nclass CowGame {\n    static_assert(std::is_arithmetic_v<T> && std::is_signed_v<T>);\n\
    \n    // Johnson's reduced distances can be wider than any original bound.\n \
    \   using Wide = std::conditional_t<\n        std::is_integral_v<T> && sizeof(T)\
    \ <= 8,\n        std::conditional_t<(sizeof(T) <= 4), long long, __int128_t>,\
    \ T>;\n\n    static T checked_bound(Wide value) {\n        assert(std::numeric_limits<T>::lowest()\
    \ <= value && value <= std::numeric_limits<T>::max());\n        return static_cast<T>(value);\n\
    \    }\n\n    struct RelaxationResult {\n        bool has_negative_cycle;\n  \
    \      std::vector<Wide> dist;\n    };\n\n    int _n;\n    std::vector<CowGameConstraint<T>>\
    \ _constraints;\n    std::vector<std::vector<int>> _outgoing_constraints;\n  \
    \  bool _has_negative_upper_bound = false;\n    mutable bool _solution_cached\
    \ = false;\n    mutable CowGameSolution<T> _cached_solution;\n\n    void assert_variable(int\
    \ variable) const {\n        (void)variable;\n        assert(0 <= variable &&\
    \ variable < _n);\n    }\n\n    T negate(T value) const {\n        assert(value\
    \ != std::numeric_limits<T>::lowest());\n        return -value;\n    }\n\n   \
    \ RelaxationResult check_feasibility() const {\n        std::vector<Wide> dist(_n);\n\
    \        for (int iteration = 0; iteration < _n; iteration++) {\n            bool\
    \ updated = false;\n            for (const auto& constraint : _constraints) {\n\
    \                Wide candidate = dist[constraint.b] + constraint.upper_bound;\n\
    \                if (dist[constraint.a] <= candidate) continue;\n            \
    \    dist[constraint.a] = candidate;\n                updated = true;\n      \
    \          if (iteration == _n - 1) return RelaxationResult{true, std::move(dist)};\n\
    \            }\n            if (!updated) break;\n        }\n        return RelaxationResult{false,\
    \ std::move(dist)};\n    }\n\n    void shortest_paths(int source, CowGameUpperBounds<T>&\
    \ result) const {\n        const auto& potential = _cached_solution.value;\n \
    \       std::vector<Wide> dist(_n);\n        std::vector<int> heap;\n        //\
    \ -1 is unseen, -2 is fixed, and every other value is a heap index.\n        std::vector<int>\
    \ position(_n, -1);\n        heap.reserve(_n);\n\n        auto swap_heap = [&](int\
    \ i, int j) {\n            std::swap(heap[i], heap[j]);\n            position[heap[i]]\
    \ = i;\n            position[heap[j]] = j;\n        };\n        auto sift_up =\
    \ [&](int i) {\n            while (i > 0) {\n                int parent = (i -\
    \ 1) / 2;\n                if (dist[heap[parent]] <= dist[heap[i]]) break;\n \
    \               swap_heap(parent, i);\n                i = parent;\n         \
    \   }\n        };\n        auto sift_down = [&](int i) {\n            while (i\
    \ < int(heap.size()) / 2) {\n                int child = 2 * i + 1;\n        \
    \        if (child + 1 < int(heap.size()) &&\n                    dist[heap[child\
    \ + 1]] < dist[heap[child]]) {\n                    child++;\n               \
    \ }\n                if (dist[heap[i]] <= dist[heap[child]]) break;\n        \
    \        swap_heap(i, child);\n                i = child;\n            }\n   \
    \     };\n\n        dist[source] = T();\n        position[source] = 0;\n     \
    \   heap.push_back(source);\n\n        while (!heap.empty()) {\n            int\
    \ b = heap[0];\n            position[b] = -2;\n            int last = heap.back();\n\
    \            heap.pop_back();\n            if (!heap.empty()) {\n            \
    \    heap[0] = last;\n                position[last] = 0;\n                sift_down(0);\n\
    \            }\n\n            for (int id : _outgoing_constraints[b]) {\n    \
    \            const auto& constraint = _constraints[id];\n                const\
    \ Wide cost = Wide(constraint.upper_bound) + potential[b] -\n                \
    \                  potential[constraint.a];\n                assert(cost >= Wide());\n\
    \                const Wide candidate = dist[b] + cost;\n                if (position[constraint.a]\
    \ != -1 && dist[constraint.a] <= candidate) continue;\n                dist[constraint.a]\
    \ = candidate;\n                assert(position[constraint.a] != -2);\n      \
    \          if (position[constraint.a] == -1) {\n                    position[constraint.a]\
    \ = int(heap.size());\n                    heap.push_back(constraint.a);\n   \
    \             }\n                sift_up(position[constraint.a]);\n          \
    \  }\n        }\n\n        for (int v = 0; v < _n; v++) {\n            if (position[v]\
    \ == -1) continue;\n            result.reached[v] = true;\n            result.upper_bound[v]\
    \ = checked_bound(dist[v] - potential[source] + potential[v]);\n        }\n  \
    \  }\n\n   public:\n    CowGame() : CowGame(0) {}\n\n    explicit CowGame(int\
    \ variable_count)\n        : _n(variable_count),\n          _outgoing_constraints(variable_count\
    \ < 0 ? 0 : variable_count) {\n        assert(variable_count >= 0);\n    }\n\n\
    \    int size() const {\n        return _n;\n    }\n\n    int constraint_count()\
    \ const {\n        return int(_constraints.size());\n    }\n\n    const CowGameConstraint<T>&\
    \ get_constraint(int id) const {\n        assert(0 <= id && id < int(_constraints.size()));\n\
    \        return _constraints[id];\n    }\n\n    const std::vector<CowGameConstraint<T>>&\
    \ constraints() const {\n        return _constraints;\n    }\n\n    bool can_use_dijkstra()\
    \ const {\n        return !_has_negative_upper_bound ||\n               (_solution_cached\
    \ && _cached_solution.feasible);\n    }\n\n    int add_upper_bound(int a, int\
    \ b, T upper_bound) {\n        assert_variable(a);\n        assert_variable(b);\n\
    \        int id = int(_constraints.size());\n        _constraints.push_back(CowGameConstraint<T>{a,\
    \ b, upper_bound});\n        _outgoing_constraints[b].push_back(id);\n       \
    \ _has_negative_upper_bound = _has_negative_upper_bound || upper_bound < T();\n\
    \        _solution_cached = false;\n        return id;\n    }\n\n    int add_constraint(int\
    \ a, int b, T upper_bound) {\n        return add_upper_bound(a, b, upper_bound);\n\
    \    }\n\n    int add_lower_bound(int a, int b, T lower_bound) {\n        return\
    \ add_upper_bound(b, a, negate(lower_bound));\n    }\n\n    void add_bounds(int\
    \ a, int b, T lower_bound, T upper_bound) {\n        assert(lower_bound <= upper_bound);\n\
    \        add_lower_bound(a, b, lower_bound);\n        add_upper_bound(a, b, upper_bound);\n\
    \    }\n\n    void add_equality(int a, int b, T difference) {\n        add_bounds(a,\
    \ b, difference, difference);\n    }\n\n    CowGameSolution<T> solve() const {\n\
    \        if (_solution_cached) return _cached_solution;\n\n        _cached_solution.feasible\
    \ = true;\n        _cached_solution.value.assign(_n, T());\n        if (_has_negative_upper_bound)\
    \ {\n            auto result = check_feasibility();\n            _cached_solution.feasible\
    \ = !result.has_negative_cycle;\n            if (!_cached_solution.feasible) {\n\
    \                _cached_solution.value.clear();\n            } else {\n     \
    \           for (int v = 0; v < _n; ++v) {\n                    _cached_solution.value[v]\
    \ = checked_bound(result.dist[v]);\n                }\n            }\n       \
    \ }\n        _solution_cached = true;\n        return _cached_solution;\n    }\n\
    \n    bool is_feasible() const {\n        if (!_solution_cached) (void)solve();\n\
    \        return _cached_solution.feasible;\n    }\n\n    CowGameUpperBounds<T>\
    \ tightest_upper_bounds(int source) const {\n        assert_variable(source);\n\
    \        T inf = std::numeric_limits<T>::max() / T(4);\n        CowGameUpperBounds<T>\
    \ result;\n        result.feasible = is_feasible();\n        result.inf = inf;\n\
    \        result.upper_bound.assign(_n, inf);\n        result.reached.assign(_n,\
    \ false);\n        if (result.feasible) shortest_paths(source, result);\n    \
    \    return result;\n    }\n\n    CowGameDifferenceBounds<T> difference_bounds(int\
    \ a, int b) const {\n        assert_variable(a);\n        assert_variable(b);\n\
    \        CowGameDifferenceBounds<T> result;\n        result.feasible = is_feasible();\n\
    \        if (!result.feasible) return result;\n\n        const auto upper = tightest_upper_bounds(b);\n\
    \        if (upper.bounded(a)) result.upper_bound = upper.upper_bound[a];\n\n\
    \        const auto lower = tightest_upper_bounds(a);\n        if (lower.bounded(b))\
    \ result.lower_bound = negate(lower.upper_bound[b]);\n        return result;\n\
    \    }\n};\n\ntemplate <class T>\nusing DifferenceConstraints = CowGame<T>;\n\n\
    }  // namespace graph\n}  // namespace m1une\n\n\n#line 1 \"graph/implicit_shortest_path.hpp\"\
    \n\n\n\n#line 7 \"graph/implicit_shortest_path.hpp\"\n#include <deque>\n#line\
    \ 9 \"graph/implicit_shortest_path.hpp\"\n#include <map>\n#line 14 \"graph/implicit_shortest_path.hpp\"\
    \n\n#line 16 \"graph/implicit_shortest_path.hpp\"\n\nnamespace m1une::graph {\n\
    \nnamespace implicit_detail {\n\n// Only the current and next layer are needed.\
    \ A target query never allocates\n// an all-vertices distance table.\ntemplate\
    \ <bool Target, class Expand, class Start>\nauto layers(int n, const std::vector<int>&\
    \ sources, int target, Expand& expand,\n            int limit, Start allowed)\
    \ {\n    assert(n >= 0 && limit >= 0);\n    if constexpr (Target) assert(0 <=\
    \ target && target < n);\n    std::vector<int> dist, current, next;\n    std::vector<std::uint64_t>\
    \ seen;\n    if constexpr (Target) seen.resize((std::size_t(n) + 63) / 64);\n\
    \    else dist.assign(n, -1);\n\n    auto visit = [&](int v, int d) {\n      \
    \  assert(0 <= v && v < n);\n        if constexpr (Target) {\n            auto&\
    \ word = seen[v / 64];\n            auto mask = std::uint64_t(1) << (v % 64);\n\
    \            if (word & mask) return;\n            word |= mask;\n        } else\
    \ {\n            if (dist[v] != -1) return;\n            dist[v] = d;\n      \
    \  }\n        if (d < limit) next.push_back(v);\n    };\n    for (int s : sources)\
    \ {\n        assert(0 <= s && s < n);\n        if (!allowed(s)) continue;\n  \
    \      visit(s, 0);\n        if constexpr (Target) if (s == target) return 0;\n\
    \    }\n    for (int d = 0; !next.empty(); ++d) {\n        next.swap(current);\n\
    \        next.clear();\n        for (int v : current) {\n            bool found\
    \ = false;\n            expand(v, [&](int to) {\n                if constexpr\
    \ (Target) if (to == target) found = true;\n                visit(to, d + 1);\n\
    \            });\n            if constexpr (Target) if (found) return d + 1;\n\
    \        }\n    }\n    if constexpr (Target) return -1;\n    else return dist;\n\
    }\n\ntemplate <class T>\nbool can_add(T distance, T cost) {\n    static_assert(std::numeric_limits<T>::is_signed,\
    \ \"use a signed distance type\");\n    assert(cost >= T(0));\n    return cost\
    \ <= std::numeric_limits<T>::max() - distance;\n}\n\n// The deque can contain\
    \ a vertex at two consecutive distances. Keep the\n// queued distance to discard\
    \ the older entry without a separate settled bit.\ntemplate <bool Binary, bool\
    \ Target, class T, class Expand>\nauto weighted(int n, const std::vector<int>&\
    \ sources, int target, Expand& expand,\n              std::vector<int>* path)\
    \ {\n    assert(n >= 0);\n    if constexpr (Target) assert(0 <= target && target\
    \ < n);\n    std::vector<T> dist(n, T(-1));\n    std::vector<int> parent;\n  \
    \  if (path) parent.assign(n, -1);\n    using Queue = std::conditional_t<Binary,\
    \ std::deque<std::pair<int, int>>,\n                                     internal::DijkstraHeap<T>>;\n\
    \    Queue queue = [&]() -> Queue {\n        if constexpr (Binary) return {};\n\
    \        else return Queue(dist, n);\n    }();\n    for (int s : sources) {\n\
    \        assert(0 <= s && s < n);\n        if (dist[s] == 0) continue;\n     \
    \   dist[s] = 0;\n        if constexpr (Binary) queue.emplace_back(s, 0);\n  \
    \      else queue.push_or_decrease(s);\n    }\n    if (path) path->clear();\n\
    \    while (!queue.empty()) {\n        int v;\n        if constexpr (Binary) {\n\
    \            auto [u, d] = queue.front();\n            queue.pop_front();\n  \
    \          if (dist[u] != d) continue;\n            v = u;\n        } else {\n\
    \            v = queue.pop_min();\n        }\n        if constexpr (Target) {\n\
    \            if (v == target) {\n                if (path) {\n               \
    \     for (int u = v; u != -1; u = parent[u]) path->push_back(u);\n          \
    \          std::reverse(path->begin(), path->end());\n                }\n    \
    \            return dist[v];\n            }\n        }\n        expand(v, [&](int\
    \ to, T cost) {\n            assert(0 <= to && to < n);\n            if constexpr\
    \ (Binary) assert(cost == 0 || cost == 1);\n            if (!can_add(dist[v],\
    \ cost)) return;\n            T nd = dist[v] + cost;\n            if (dist[to]\
    \ >= 0 && dist[to] <= nd) return;\n            dist[to] = nd;\n            if\
    \ (path) parent[to] = v;\n            if constexpr (Binary) {\n              \
    \  if (cost == 0) queue.emplace_front(to, nd);\n                else queue.emplace_back(to,\
    \ nd);\n            } else {\n                queue.push_or_decrease(to);\n  \
    \          }\n        });\n    }\n    if constexpr (Target) return T(-1);\n  \
    \  else return dist;\n}\n\nenum class Mode { Unit, Binary, Weighted };\n\n// Keep\
    \ each state only in the ordered map. Iterators remain stable as new\n// states\
    \ are discovered, including during the expansion of the current one.\ntemplate\
    \ <Mode Kind, bool Target, class T, class State, class Expand>\nauto sparse(const\
    \ std::vector<State>& sources, const State* target, Expand& expand) {\n    using\
    \ Table = std::map<State, T>;\n    using Entry = std::pair<T, typename Table::iterator>;\n\
    \    auto later = [](const Entry& a, const Entry& b) { return a.first > b.first;\
    \ };\n    using Heap = std::priority_queue<Entry, std::vector<Entry>, decltype(later)>;\n\
    \    std::conditional_t<Kind == Mode::Weighted, Heap, std::deque<Entry>> queue;\n\
    \    Table dist;\n    auto relax = [&](const State& to, T nd, T cost) {\n    \
    \    auto [it, inserted] = dist.try_emplace(to, nd);\n        if (!inserted &&\
    \ it->second <= nd) return;\n        it->second = nd;\n        if constexpr (Kind\
    \ == Mode::Weighted) queue.emplace(nd, it);\n        else if (cost == 0) queue.emplace_front(nd,\
    \ it);\n        else queue.emplace_back(nd, it);\n    };\n    for (const auto&\
    \ s : sources) relax(s, T(0), T(1));\n    while (!queue.empty()) {\n        auto\
    \ [d, it] = [&]() -> Entry {\n            if constexpr (Kind == Mode::Weighted)\
    \ {\n                Entry e = queue.top();\n                queue.pop();\n  \
    \              return e;\n            } else {\n                Entry e = queue.front();\n\
    \                queue.pop_front();\n                return e;\n            }\n\
    \        }();\n        if (it->second != d) continue;\n        const State& v\
    \ = it->first;\n        if constexpr (Target) {\n            auto less = dist.key_comp();\n\
    \            if (!less(v, *target) && !less(*target, v)) return d;\n        }\n\
    \        if constexpr (Kind == Mode::Unit) {\n            expand(v, [&](const\
    \ State& to) {\n                if (d < std::numeric_limits<T>::max()) relax(to,\
    \ d + 1, 1);\n            });\n        } else {\n            expand(v, [&](const\
    \ State& to, T cost) {\n                if constexpr (Kind == Mode::Binary) assert(cost\
    \ == 0 || cost == 1);\n                if (can_add(d, cost)) relax(to, d + cost,\
    \ cost);\n            });\n        }\n    }\n    if constexpr (Target) return\
    \ T(-1);\n    else return dist;\n}\n\n}  // namespace implicit_detail\n\ntemplate\
    \ <class Expand>\nstd::vector<int> implicit_bfs(int n, const std::vector<int>&\
    \ sources, Expand expand,\n                              int max_distance = std::numeric_limits<int>::max())\
    \ {\n    return implicit_detail::layers<false>(n, sources, -1, expand, max_distance,\n\
    \                                           [](int) { return true; });\n}\n\n\
    template <class Expand>\nint implicit_bfs_to(int n, const std::vector<int>& sources,\
    \ int target, Expand expand,\n                    int max_distance = std::numeric_limits<int>::max())\
    \ {\n    return implicit_detail::layers<true>(n, sources, target, expand, max_distance,\n\
    \                                           [](int) { return true; });\n}\n\n\
    template <class Expand>\nstd::vector<int> implicit_zero_one_bfs(int n, const std::vector<int>&\
    \ sources, Expand expand) {\n    return implicit_detail::weighted<true, false,\
    \ int>(n, sources, -1, expand, nullptr);\n}\n\ntemplate <class Expand>\nint implicit_zero_one_bfs_to(int\
    \ n, const std::vector<int>& sources, int target,\n                          \
    \   Expand expand, std::vector<int>* path = nullptr) {\n    return implicit_detail::weighted<true,\
    \ true, int>(n, sources, target, expand, path);\n}\n\ntemplate <class T = long\
    \ long, class Expand>\nstd::vector<T> implicit_dijkstra(int n, const std::vector<int>&\
    \ sources, Expand expand) {\n    return implicit_detail::weighted<false, false,\
    \ T>(n, sources, -1, expand, nullptr);\n}\n\ntemplate <class T = long long, class\
    \ Expand>\nT implicit_dijkstra_to(int n, const std::vector<int>& sources, int\
    \ target,\n                       Expand expand, std::vector<int>* path = nullptr)\
    \ {\n    return implicit_detail::weighted<false, true, T>(n, sources, target,\
    \ expand, path);\n}\n\ntemplate <class State, class Expand>\nstd::map<State, int>\
    \ sparse_bfs(const std::vector<State>& sources, Expand expand) {\n    return implicit_detail::sparse<implicit_detail::Mode::Unit,\
    \ false, int, State>(\n        sources, nullptr, expand);\n}\n\ntemplate <class\
    \ State, class Expand>\nint sparse_bfs_to(const std::vector<State>& sources, const\
    \ State& target, Expand expand) {\n    return implicit_detail::sparse<implicit_detail::Mode::Unit,\
    \ true, int>(\n        sources, &target, expand);\n}\n\ntemplate <class State,\
    \ class Expand>\nstd::map<State, int> sparse_zero_one_bfs(const std::vector<State>&\
    \ sources, Expand expand) {\n    return implicit_detail::sparse<implicit_detail::Mode::Binary,\
    \ false, int, State>(\n        sources, nullptr, expand);\n}\n\ntemplate <class\
    \ State, class Expand>\nint sparse_zero_one_bfs_to(const std::vector<State>& sources,\
    \ const State& target, Expand expand) {\n    return implicit_detail::sparse<implicit_detail::Mode::Binary,\
    \ true, int>(\n        sources, &target, expand);\n}\n\ntemplate <class State,\
    \ class T = long long, class Expand>\nstd::map<State, T> sparse_dijkstra(const\
    \ std::vector<State>& sources, Expand expand) {\n    return implicit_detail::sparse<implicit_detail::Mode::Weighted,\
    \ false, T, State>(\n        sources, nullptr, expand);\n}\n\ntemplate <class\
    \ State, class T = long long, class Expand>\nT sparse_dijkstra_to(const std::vector<State>&\
    \ sources, const State& target, Expand expand) {\n    return implicit_detail::sparse<implicit_detail::Mode::Weighted,\
    \ true, T>(\n        sources, &target, expand);\n}\n\n}  // namespace m1une::graph\n\
    \n\n#line 1 \"graph/k_shortest_walk.hpp\"\n\n\n\n#line 10 \"graph/k_shortest_walk.hpp\"\
    \n\n#line 12 \"graph/k_shortest_walk.hpp\"\n\nnamespace m1une {\nnamespace graph\
    \ {\n\nnamespace internal {\n\ntemplate <class T>\nclass KShortestWalkHeap {\n\
    \    struct Node {\n        T key;\n        int to;\n        int left;\n     \
    \   int right;\n        int rank;\n    };\n\n    std::vector<Node> _nodes;\n\n\
    \    int rank(int root) const {\n        return root == -1 ? 0 : _nodes[root].rank;\n\
    \    }\n\n   public:\n    int make_node(T key, int to) {\n        int result =\
    \ int(_nodes.size());\n        _nodes.push_back(Node{key, to, -1, -1, 1});\n \
    \       return result;\n    }\n\n    int meld_mutable(int first, int second) {\n\
    \        if (first == -1) return second;\n        if (second == -1) return first;\n\
    \        if (_nodes[second].key < _nodes[first].key) std::swap(first, second);\n\
    \        _nodes[first].right = meld_mutable(_nodes[first].right, second);\n  \
    \      if (rank(_nodes[first].left) < rank(_nodes[first].right)) {\n         \
    \   std::swap(_nodes[first].left, _nodes[first].right);\n        }\n        _nodes[first].rank\
    \ = rank(_nodes[first].right) + 1;\n        return first;\n    }\n\n    int meld_persistent(int\
    \ first, int second) {\n        if (first == -1) return second;\n        if (second\
    \ == -1) return first;\n        if (_nodes[second].key < _nodes[first].key) std::swap(first,\
    \ second);\n        int result = int(_nodes.size());\n        _nodes.push_back(_nodes[first]);\n\
    \        _nodes[result].right = meld_persistent(_nodes[result].right, second);\n\
    \        if (rank(_nodes[result].left) < rank(_nodes[result].right)) {\n     \
    \       std::swap(_nodes[result].left, _nodes[result].right);\n        }\n   \
    \     _nodes[result].rank = rank(_nodes[result].right) + 1;\n        return result;\n\
    \    }\n\n    const Node& operator[](int index) const {\n        return _nodes[index];\n\
    \    }\n};\n\n}  // namespace internal\n\ntemplate <class T>\nstd::vector<T> k_shortest_walk(\n\
    \    const Graph<T>& g,\n    int s,\n    int t,\n    int k,\n    T inf = std::numeric_limits<T>::max()\
    \ / T(4)\n) {\n    int n = g.size();\n    assert(0 <= s && s < n);\n    assert(0\
    \ <= t && t < n);\n    assert(0 <= k);\n    if (k == 0) return {};\n\n    struct\
    \ ReverseEdge {\n        int from;\n        int index;\n        T cost;\n    };\n\
    \    std::vector<std::vector<ReverseEdge>> reverse_graph(n);\n    for (int from\
    \ = 0; from < n; from++) {\n        for (int index = 0; index < int(g[from].size());\
    \ index++) {\n            const auto& edge = g[from][index];\n            if (!edge.alive)\
    \ continue;\n            assert(T(0) <= edge.cost);\n            reverse_graph[edge.to].push_back(ReverseEdge{from,\
    \ index, edge.cost});\n        }\n    }\n\n    std::vector<T> dist(n, inf);\n\
    \    std::vector<int> tree_edge(n, -1);\n    std::vector<int> order;\n    order.reserve(n);\n\
    \    using QueueEntry = std::pair<T, int>;\n    std::priority_queue<QueueEntry,\
    \ std::vector<QueueEntry>, std::greater<QueueEntry>> queue;\n    dist[t] = T(0);\n\
    \    queue.emplace(T(0), t);\n    while (!queue.empty()) {\n        auto [current_dist,\
    \ vertex] = queue.top();\n        queue.pop();\n        if (dist[vertex] != current_dist)\
    \ continue;\n        order.push_back(vertex);\n        for (const auto& edge :\
    \ reverse_graph[vertex]) {\n            T next_dist = current_dist + edge.cost;\n\
    \            if (dist[edge.from] <= next_dist) continue;\n            dist[edge.from]\
    \ = next_dist;\n            tree_edge[edge.from] = edge.index;\n            queue.emplace(next_dist,\
    \ edge.from);\n        }\n    }\n    if (dist[s] == inf) return {};\n\n    internal::KShortestWalkHeap<T>\
    \ heap_pool;\n    std::vector<int> local_heap(n, -1);\n    for (int vertex : order)\
    \ {\n        for (int index = 0; index < int(g[vertex].size()); index++) {\n \
    \           const auto& edge = g[vertex][index];\n            if (!edge.alive\
    \ || dist[edge.to] == inf || index == tree_edge[vertex]) continue;\n         \
    \   T extra = edge.cost + dist[edge.to] - dist[vertex];\n            assert(T(0)\
    \ <= extra);\n            int node = heap_pool.make_node(extra, edge.to);\n  \
    \          local_heap[vertex] = heap_pool.meld_mutable(local_heap[vertex], node);\n\
    \        }\n    }\n\n    std::vector<int> path_heap(n, -1);\n    for (int vertex\
    \ : order) {\n        int inherited = -1;\n        if (tree_edge[vertex] != -1)\
    \ inherited = path_heap[g[vertex][tree_edge[vertex]].to];\n        path_heap[vertex]\
    \ = heap_pool.meld_persistent(inherited, local_heap[vertex]);\n    }\n\n    std::vector<T>\
    \ result;\n    result.reserve(k);\n    result.push_back(dist[s]);\n    std::priority_queue<QueueEntry,\
    \ std::vector<QueueEntry>, std::greater<QueueEntry>> candidates;\n    if (path_heap[s]\
    \ != -1) {\n        candidates.emplace(dist[s] + heap_pool[path_heap[s]].key,\
    \ path_heap[s]);\n    }\n    while (int(result.size()) < k && !candidates.empty())\
    \ {\n        auto [cost, node_index] = candidates.top();\n        candidates.pop();\n\
    \        result.push_back(cost);\n        const auto& node = heap_pool[node_index];\n\
    \        if (node.left != -1) {\n            candidates.emplace(cost - node.key\
    \ + heap_pool[node.left].key, node.left);\n        }\n        if (node.right !=\
    \ -1) {\n            candidates.emplace(cost - node.key + heap_pool[node.right].key,\
    \ node.right);\n        }\n        int next_heap = path_heap[node.to];\n     \
    \   if (next_heap != -1) {\n            candidates.emplace(cost + heap_pool[next_heap].key,\
    \ next_heap);\n        }\n    }\n    return result;\n}\n\n}  // namespace graph\n\
    }  // namespace m1une\n\n\n#line 1 \"graph/labeled_bfs.hpp\"\n\n\n\n#line 8 \"\
    graph/labeled_bfs.hpp\"\n\n#line 10 \"graph/labeled_bfs.hpp\"\n\nnamespace m1une::graph\
    \ {\n\ntemplate <class T>\nstruct LexicographicBfsResult : BfsResult {\n    std::vector<int>\
    \ order, rank;\n    std::vector<T> last_label;\n};\n\ntemplate <class T>\nLexicographicBfsResult<T>\
    \ lexicographic_bfs(const Graph<T>& g, int s) {\n    const int n = g.size();\n\
    \    assert(0 <= s && s < n);\n    LexicographicBfsResult<T> res;\n    res.dist.assign(n,\
    \ -1);\n    res.parent.assign(n, -1);\n    res.parent_edge.assign(n, -1);\n  \
    \  res.last_label.resize(n);\n    res.rank.assign(n, -1);\n    res.dist[s] = res.rank[s]\
    \ = 0;\n    auto& order = res.order;\n    order.reserve(n);\n    order.push_back(s);\n\
    \    auto less = [&](int a, const T& x, int b, const T& y) {\n        if (res.rank[a]\
    \ != res.rank[b]) return res.rank[a] < res.rank[b];\n        return x < y;\n \
    \   };\n    auto before = [&](int a, int b) {\n        return less(res.parent[a],\
    \ res.last_label[a], res.parent[b], res.last_label[b]);\n    };\n    for (int\
    \ l = 0, r = 1; l < r;) {\n        // Finish choosing the whole next layer before\
    \ assigning any new ranks.\n        for (int i = l; i < r; ++i) {\n          \
    \  int u = order[i];\n            for (const auto& e : g[u]) {\n             \
    \   int v = e.to;\n                if (!e.alive || res.dist[v] != -1) continue;\n\
    \                if (res.parent[v] == -1) order.push_back(v);\n              \
    \  else if (!less(u, e.cost, res.parent[v], res.last_label[v])) continue;\n  \
    \              res.parent[v] = u;\n                res.parent_edge[v] = e.id;\n\
    \                res.last_label[v] = e.cost;\n            }\n        }\n     \
    \   l = r;\n        r = int(order.size());\n        std::sort(order.begin() +\
    \ l, order.end(), before);\n        int rank = 0;\n        for (int i = l; i <\
    \ r; ++i) {\n            int v = order[i];\n            if (i != l && before(order[i\
    \ - 1], v)) ++rank;\n            res.dist[v] = res.dist[res.parent[v]] + 1;\n\
    \            res.rank[v] = rank;\n        }\n    }\n    return res;\n}\n\nstruct\
    \ AlternatingColorBfsResult {\n    std::vector<int> dist;\n    // States 2*v and\
    \ 2*v+1 are arrivals with different last colors.\n    std::vector<int> parent_state,\
    \ parent_edge;\n\n    bool reachable(int v) const {\n        assert(0 <= v &&\
    \ v < int(dist.size()));\n        return dist[v] != -1;\n    }\n\n    std::vector<int>\
    \ path(int v) const {\n        assert(reachable(v));\n        std::vector<int>\
    \ result;\n        for (int i = 2 * v; i != -1; i = parent_state[i]) result.push_back(i\
    \ / 2);\n        std::reverse(result.begin(), result.end());\n        return result;\n\
    \    }\n\n    std::vector<int> edge_path(int v) const {\n        assert(reachable(v));\n\
    \        std::vector<int> result;\n        for (int i = 2 * v; parent_state[i]\
    \ != -1; i = parent_state[i]) {\n            result.push_back(parent_edge[i]);\n\
    \        }\n        std::reverse(result.begin(), result.end());\n        return\
    \ result;\n    }\n};\n\nnamespace bfs_detail {\n\ntemplate <bool Restore, class\
    \ T>\nAlternatingColorBfsResult alternating(const Graph<T>& g, int s) {\n    const\
    \ int n = g.size();\n    assert(0 <= s && s < n);\n    AlternatingColorBfsResult\
    \ res;\n    res.dist.assign(n, -1);\n    if constexpr (Restore) {\n        res.parent_state.assign(2\
    \ * n, -1);\n        res.parent_edge.assign(2 * n, -1);\n    }\n    std::vector<const\
    \ T*> first(n);\n    std::vector<char> second(n);\n    std::vector<int> queue\
    \ = {2 * s};\n    res.dist[s] = 0;\n    for (int i = 0, d = 0; i < int(queue.size());\
    \ ++d) {\n        int end = int(queue.size());\n        while (i < end) {\n  \
    \          int state = queue[i++], u = state / 2;\n            for (const auto&\
    \ e : g[u]) {\n                int v = e.to;\n                if (!e.alive ||\
    \ v == s || second[v]) continue;\n                // Only edges blocked on the\
    \ first visit need a second visit.\n                if (u != s && (e.cost == *first[u])\
    \ != bool(state & 1)) continue;\n                if (!first[v]) {\n          \
    \          first[v] = &e.cost;\n                    res.dist[v] = d + 1;\n   \
    \             } else {\n                    if (e.cost == *first[v]) continue;\n\
    \                    second[v] = true;\n                }\n                int\
    \ to = 2 * v + second[v];\n                queue.push_back(to);\n            \
    \    if constexpr (Restore) {\n                    res.parent_state[to] = state;\n\
    \                    res.parent_edge[to] = e.id;\n                }\n        \
    \    }\n        }\n    }\n    return res;\n}\n\n}  // namespace bfs_detail\n\n\
    template <class T>\nAlternatingColorBfsResult alternating_color_bfs(const Graph<T>&\
    \ g, int s) {\n    return bfs_detail::alternating<true>(g, s);\n}\n\ntemplate\
    \ <class T>\nstd::vector<int> alternating_color_distances(const Graph<T>& g, int\
    \ s) {\n    return bfs_detail::alternating<false>(g, s).dist;\n}\n\n}  // namespace\
    \ m1une::graph\n\n\n#line 1 \"graph/warshall_floyd.hpp\"\n\n\n\n#line 8 \"graph/warshall_floyd.hpp\"\
    \n\n#line 10 \"graph/warshall_floyd.hpp\"\n\nnamespace m1une {\nnamespace graph\
    \ {\n\ntemplate <class T>\nstd::vector<std::vector<T>> warshall_floyd(std::vector<std::vector<T>>\
    \ dist,\n                                           T inf = std::numeric_limits<T>::max()\
    \ / T(4)) {\n    int n = int(dist.size());\n    for (int k = 0; k < n; k++) {\n\
    \        for (int i = 0; i < n; i++) {\n            if (dist[i][k] == inf) continue;\n\
    \            for (int j = 0; j < n; j++) {\n                if (dist[k][j] ==\
    \ inf) continue;\n                T nd = dist[i][k] + dist[k][j];\n          \
    \      if (dist[i][j] == inf || nd < dist[i][j]) dist[i][j] = nd;\n          \
    \  }\n        }\n    }\n    return dist;\n}\n\ntemplate <class T>\nstd::vector<std::vector<T>>\
    \ warshall_floyd(const Graph<T>& g, T inf = std::numeric_limits<T>::max() / T(4))\
    \ {\n    int n = g.size();\n    std::vector<std::vector<T>> dist(n, std::vector<T>(n,\
    \ inf));\n    for (int i = 0; i < n; i++) dist[i][i] = T(0);\n    for (int v =\
    \ 0; v < n; v++) {\n        for (const auto& e : g[v]) {\n            if (!e.alive)\
    \ continue;\n            if (dist[e.from][e.to] == inf || e.cost < dist[e.from][e.to])\
    \ {\n                dist[e.from][e.to] = e.cost;\n            }\n        }\n\
    \    }\n    return warshall_floyd(std::move(dist), inf);\n}\n\ntemplate <class\
    \ T>\nbool warshall_floyd_add_directed_edge(std::vector<std::vector<T>>& dist,\
    \ int from, int to, T cost,\n                                      T inf = std::numeric_limits<T>::max()\
    \ / T(4)) {\n    int n = int(dist.size());\n    assert(0 <= from && from < n);\n\
    \    assert(0 <= to && to < n);\n\n    std::vector<T> to_from(n), from_to(n);\n\
    \    for (int i = 0; i < n; i++) {\n        to_from[i] = dist[i][from];\n    \
    \    from_to[i] = dist[to][i];\n    }\n\n    bool updated = false;\n    for (int\
    \ i = 0; i < n; i++) {\n        if (to_from[i] == inf) continue;\n        for\
    \ (int j = 0; j < n; j++) {\n            if (from_to[j] == inf) continue;\n  \
    \          T nd = to_from[i] + cost + from_to[j];\n            if (dist[i][j]\
    \ == inf || nd < dist[i][j]) {\n                dist[i][j] = nd;\n           \
    \     updated = true;\n            }\n        }\n    }\n    return updated;\n\
    }\n\ntemplate <class T>\nbool warshall_floyd_add_undirected_edge(std::vector<std::vector<T>>&\
    \ dist, int u, int v, T cost,\n                                        T inf =\
    \ std::numeric_limits<T>::max() / T(4)) {\n    int n = int(dist.size());\n   \
    \ assert(0 <= u && u < n);\n    assert(0 <= v && v < n);\n\n    std::vector<T>\
    \ to_u(n), from_u(n), to_v(n), from_v(n);\n    for (int i = 0; i < n; i++) {\n\
    \        to_u[i] = dist[i][u];\n        from_u[i] = dist[u][i];\n        to_v[i]\
    \ = dist[i][v];\n        from_v[i] = dist[v][i];\n    }\n\n    bool updated =\
    \ false;\n    for (int i = 0; i < n; i++) {\n        for (int j = 0; j < n; j++)\
    \ {\n            if (to_u[i] != inf && from_v[j] != inf) {\n                T\
    \ nd = to_u[i] + cost + from_v[j];\n                if (dist[i][j] == inf || nd\
    \ < dist[i][j]) {\n                    dist[i][j] = nd;\n                    updated\
    \ = true;\n                }\n            }\n            if (to_v[i] != inf &&\
    \ from_u[j] != inf) {\n                T nd = to_v[i] + cost + from_u[j];\n  \
    \              if (dist[i][j] == inf || nd < dist[i][j]) {\n                 \
    \   dist[i][j] = nd;\n                    updated = true;\n                }\n\
    \            }\n        }\n    }\n    return updated;\n}\n\ntemplate <class T>\n\
    bool has_negative_cycle(const std::vector<std::vector<T>>& dist) {\n    int n\
    \ = int(dist.size());\n    for (int i = 0; i < n; i++) {\n        if (dist[i][i]\
    \ < T(0)) return true;\n    }\n    return false;\n}\n\n}  // namespace graph\n\
    }  // namespace m1une\n\n\n#line 1 \"graph/zero_one_bfs.hpp\"\n\n\n\n#line 9 \"\
    graph/zero_one_bfs.hpp\"\n\n#line 11 \"graph/zero_one_bfs.hpp\"\n\nnamespace m1une\
    \ {\nnamespace graph {\n\nstruct ZeroOneBfsResult {\n    std::vector<int> dist;\n\
    \    std::vector<int> parent;\n    std::vector<int> parent_edge;\n    int inf;\n\
    \    std::vector<char> reached;\n\n    bool reachable(int v) const {\n       \
    \ assert(0 <= v && v < int(dist.size()));\n        return reached[v];\n    }\n\
    \n    std::vector<int> path(int t) const {\n        assert(reachable(t));\n  \
    \      std::vector<int> result;\n        for (int v = t; v != -1; v = parent[v])\
    \ result.push_back(v);\n        std::reverse(result.begin(), result.end());\n\
    \        return result;\n    }\n};\n\ntemplate <class T>\nZeroOneBfsResult zero_one_bfs(const\
    \ Graph<T>& g, const std::vector<int>& sources,\n                            \
    \  int inf = std::numeric_limits<int>::max() / 2) {\n    int n = g.size();\n \
    \   ZeroOneBfsResult result;\n    result.dist.assign(n, inf);\n    result.parent.assign(n,\
    \ -1);\n    result.parent_edge.assign(n, -1);\n    result.inf = inf;\n    result.reached.assign(n,\
    \ false);\n\n    std::deque<int> deq;\n    for (int s : sources) {\n        assert(0\
    \ <= s && s < n);\n        if (result.reached[s]) continue;\n        result.reached[s]\
    \ = true;\n        result.dist[s] = 0;\n        deq.push_back(s);\n    }\n\n \
    \   while (!deq.empty()) {\n        int v = deq.front();\n        deq.pop_front();\n\
    \        for (const auto& e : g[v]) {\n            if (!e.alive) continue;\n \
    \           int w;\n            if (e.cost == T(0)) {\n                w = 0;\n\
    \            } else {\n                assert(e.cost == T(1));\n             \
    \   w = 1;\n            }\n            int nd = result.dist[v] + w;\n        \
    \    if (result.reached[e.to] && result.dist[e.to] <= nd) continue;\n        \
    \    result.reached[e.to] = true;\n            result.dist[e.to] = nd;\n     \
    \       result.parent[e.to] = v;\n            result.parent_edge[e.to] = e.id;\n\
    \            if (w == 0) {\n                deq.push_front(e.to);\n          \
    \  } else {\n                deq.push_back(e.to);\n            }\n        }\n\
    \    }\n\n    return result;\n}\n\ntemplate <class T>\nZeroOneBfsResult zero_one_bfs(const\
    \ Graph<T>& g, int s, int inf = std::numeric_limits<int>::max() / 2) {\n    return\
    \ zero_one_bfs(g, std::vector<int>{s}, inf);\n}\n\n}  // namespace graph\n}  //\
    \ namespace m1une\n\n\n#line 15 \"graph/shortest_path.hpp\"\n\n\n#line 1 \"graph/two_sat.hpp\"\
    \n\n\n\n#line 9 \"graph/two_sat.hpp\"\n\nnamespace m1une {\nnamespace graph {\n\
    \n// A 2-SAT solver using iterative strongly connected components.\nstruct TwoSat\
    \ {\n   private:\n    struct Csr {\n        std::vector<int> start;\n        std::vector<int>\
    \ to;\n    };\n\n    int _n;\n    std::vector<std::pair<int, int>> _edges;\n \
    \   bool _solved;\n    bool _satisfiable;\n    std::vector<bool> _answer;\n\n\
    \    int node(int variable, bool value) const {\n        assert(0 <= variable\
    \ && variable < _n);\n        return 2 * variable + int(value);\n    }\n\n   \
    \ void add_edge(int from, int to) {\n        _edges.emplace_back(from, to);\n\
    \        _solved = false;\n        _answer.clear();\n    }\n\n    Csr build_csr(bool\
    \ reverse) const {\n        int vertices = 2 * _n;\n        Csr graph;\n     \
    \   graph.start.assign(vertices + 1, 0);\n        graph.to.resize(_edges.size());\n\
    \n        for (auto [from, to] : _edges) {\n            int source = reverse ?\
    \ to : from;\n            graph.start[source + 1]++;\n        }\n        for (int\
    \ v = 0; v < vertices; v++) {\n            graph.start[v + 1] += graph.start[v];\n\
    \        }\n\n        std::vector<int> cursor = graph.start;\n        for (auto\
    \ [from, to] : _edges) {\n            int source = reverse ? to : from;\n    \
    \        int target = reverse ? from : to;\n            graph.to[cursor[source]++]\
    \ = target;\n        }\n        return graph;\n    }\n\n   public:\n    TwoSat()\
    \ : TwoSat(0) {}\n\n    explicit TwoSat(int n)\n        : _n(n), _solved(false),\
    \ _satisfiable(false) {\n        assert(0 <= n);\n        assert(n <= std::numeric_limits<int>::max()\
    \ / 2);\n    }\n\n    int size() const {\n        return _n;\n    }\n\n    bool\
    \ empty() const {\n        return _n == 0;\n    }\n\n    // Reserves space for\
    \ approximately `clause_count` two-literal clauses.\n    void reserve(std::size_t\
    \ clause_count) {\n        assert(clause_count <= std::size_t(std::numeric_limits<int>::max())\
    \ / 2);\n        _edges.reserve(2 * clause_count);\n    }\n\n    // Adds (variable\
    \ i == f) OR (variable j == g).\n    void add_clause(int i, bool f, int j, bool\
    \ g) {\n        int a = node(i, f);\n        int b = node(j, g);\n        add_edge(a\
    \ ^ 1, b);\n        add_edge(b ^ 1, a);\n    }\n\n    // Adds (variable i == f)\
    \ => (variable j == g).\n    void add_implication(int i, bool f, int j, bool g)\
    \ {\n        add_clause(i, !f, j, g);\n    }\n\n    // Forces variable i to equal\
    \ value.\n    void set_value(int i, bool value) {\n        add_clause(i, value,\
    \ i, value);\n    }\n\n    // Forces variables i and j to have equal values.\n\
    \    void add_equal(int i, int j) {\n        add_clause(i, false, j, true);\n\
    \        add_clause(i, true, j, false);\n    }\n\n    // Forces variables i and\
    \ j to have different values.\n    void add_not_equal(int i, int j) {\n      \
    \  add_clause(i, true, j, true);\n        add_clause(i, false, j, false);\n  \
    \  }\n\n    bool satisfiable() {\n        if (_solved) return _satisfiable;\n\
    \        assert(_edges.size() <= std::size_t(std::numeric_limits<int>::max()));\n\
    \n        int vertices = 2 * _n;\n        Csr graph = build_csr(false);\n    \
    \    Csr reverse_graph = build_csr(true);\n\n        std::vector<char> seen(vertices,\
    \ false);\n        std::vector<int> order;\n        order.reserve(vertices);\n\
    \        std::vector<std::pair<int, int>> stack;\n        stack.reserve(vertices);\n\
    \n        for (int start = 0; start < vertices; start++) {\n            if (seen[start])\
    \ continue;\n            seen[start] = true;\n            stack.emplace_back(start,\
    \ graph.start[start]);\n\n            while (!stack.empty()) {\n             \
    \   int v = stack.back().first;\n                int& edge = stack.back().second;\n\
    \                if (edge == graph.start[v + 1]) {\n                    order.push_back(v);\n\
    \                    stack.pop_back();\n                    continue;\n      \
    \          }\n\n                int to = graph.to[edge++];\n                if\
    \ (!seen[to]) {\n                    seen[to] = true;\n                    stack.emplace_back(to,\
    \ graph.start[to]);\n                }\n            }\n        }\n\n        std::vector<int>\
    \ component(vertices, -1);\n        std::vector<int> vertices_stack;\n       \
    \ vertices_stack.reserve(vertices);\n        int component_count = 0;\n      \
    \  for (int index = vertices - 1; index >= 0; index--) {\n            int start\
    \ = order[index];\n            if (component[start] != -1) continue;\n\n     \
    \       component[start] = component_count;\n            vertices_stack.push_back(start);\n\
    \            while (!vertices_stack.empty()) {\n                int v = vertices_stack.back();\n\
    \                vertices_stack.pop_back();\n                for (int edge = reverse_graph.start[v];\n\
    \                     edge < reverse_graph.start[v + 1];\n                   \
    \  edge++) {\n                    int to = reverse_graph.to[edge];\n         \
    \           if (component[to] == -1) {\n                        component[to]\
    \ = component_count;\n                        vertices_stack.push_back(to);\n\
    \                    }\n                }\n            }\n            component_count++;\n\
    \        }\n\n        _answer.assign(_n, false);\n        _satisfiable = true;\n\
    \        for (int i = 0; i < _n; i++) {\n            if (component[2 * i] == component[2\
    \ * i + 1]) {\n                _satisfiable = false;\n                _answer.clear();\n\
    \                break;\n            }\n            _answer[i] = component[2 *\
    \ i] < component[2 * i + 1];\n        }\n        _solved = true;\n        return\
    \ _satisfiable;\n    }\n\n    const std::vector<bool>& answer() const {\n    \
    \    assert(_solved && _satisfiable);\n        return _answer;\n    }\n\n    bool\
    \ value(int variable) const {\n        assert(_solved && _satisfiable);\n    \
    \    assert(0 <= variable && variable < _n);\n        return _answer[variable];\n\
    \    }\n};\n\n}  // namespace graph\n}  // namespace m1une\n\n\n#line 18 \"graph/directed.hpp\"\
    \n\n\n"
  code: '#ifndef M1UNE_GRAPH_DIRECTED_HPP

    #define M1UNE_GRAPH_DIRECTED_HPP 1


    #include "counting_eulerian_circuits.hpp"

    #include "cycle_detection.hpp"

    #include "dag.hpp"

    #include "dfs.hpp"

    #include "directed_mst.hpp"

    #include "eulerian_trail.hpp"

    #include "functional_graph.hpp"

    #include "graph.hpp"

    #include "incremental_scc.hpp"

    #include "matrix_tree_theorem.hpp"

    #include "order_constraints.hpp"

    #include "scc.hpp"

    #include "shortest_path.hpp"

    #include "two_sat.hpp"


    #endif  // M1UNE_GRAPH_DIRECTED_HPP

    '
  dependsOn:
  - graph/counting_eulerian_circuits.hpp
  - graph/matrix_tree_theorem.hpp
  - math/matrix/linear_algebra.hpp
  - math/matrix/matrix.hpp
  - graph/graph.hpp
  - graph/cycle_detection.hpp
  - graph/dag.hpp
  - graph/dag_longest_path.hpp
  - graph/topological_sort.hpp
  - graph/dag_path_count.hpp
  - graph/dag_path_cover.hpp
  - graph/bipartite.hpp
  - graph/dag_reachability.hpp
  - utilities/dynamic_bitset.hpp
  - utilities/detail/bit_shift.hpp
  - graph/dag_shortest_path.hpp
  - graph/dfs.hpp
  - graph/directed_mst.hpp
  - graph/eulerian_trail.hpp
  - graph/functional_graph.hpp
  - graph/tree/detail/level_ancestor.hpp
  - graph/incremental_scc.hpp
  - graph/order_constraints.hpp
  - graph/scc.hpp
  - graph/shortest_path.hpp
  - graph/bellman_ford.hpp
  - graph/bfs.hpp
  - graph/colored_dijkstra.hpp
  - algo/sequence/two_best_by_color.hpp
  - graph/dijkstra.hpp
  - graph/cow_game.hpp
  - graph/implicit_shortest_path.hpp
  - graph/k_shortest_walk.hpp
  - graph/labeled_bfs.hpp
  - graph/warshall_floyd.hpp
  - graph/zero_one_bfs.hpp
  - graph/two_sat.hpp
  isVerificationFile: false
  path: graph/directed.hpp
  requiredBy:
  - graph/all.hpp
  timestamp: '2026-12-25 01:10:31+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/graph/range_edge_graph.test.cpp
  - verify/graph/graph_algorithms.test.cpp
documentation_of: graph/directed.hpp
layout: document
title: Directed Graph Algorithms
---

## Overview

`graph/directed.hpp` includes algorithms whose main interpretation is directed,
plus direction-respecting shortest paths.

Use this header when the input edges are one-way, or when reachability/order
depends on edge direction.

## Included Headers

| Header | Graph orientation | Contents |
| --- | --- | --- |
| [`graph/graph.hpp`](https://m1une.github.io/m1une_library/graph/graph.hpp) | Container | `Graph<T>` and `Edge<T>` for adjacency lists. |
| [`graph/dag.hpp`](https://m1une.github.io/m1une_library/graph/dag.hpp) | Directed DAG only | Ordering, shortest and longest paths, path counts, reachability, transitive reduction, and minimum path cover. |
| [`graph/shortest_path.hpp`](https://m1une.github.io/m1une_library/graph/shortest_path.hpp) | Direction-respecting / DAG-specific | BFS, 0-1 BFS, DAG shortest path, Dijkstra, Bellman-Ford, and Warshall-Floyd. |
| [`graph/dfs.hpp`](https://m1une.github.io/m1une_library/graph/dfs.hpp) | Direction-respecting | Iterative DFS forests with parent paths, timestamps, and traversal orders. |
| [`graph/directed_mst.hpp`](https://m1une.github.io/m1une_library/graph/directed_mst.hpp) | Directed rooted graph | Minimum-cost spanning arborescence with edge reconstruction. |
| [`graph/matrix_tree_theorem.hpp`](https://m1une.github.io/m1une_library/graph/matrix_tree_theorem.hpp) | Directed rooted graph | Counts weighted inward and outward spanning arborescences. |
| [`graph/scc.hpp`](https://m1une.github.io/m1une_library/graph/scc.hpp) | Directed only | Strongly connected components and condensation DAG. |
| [`graph/order_constraints.hpp`](https://m1une.github.io/m1une_library/graph/order_constraints.hpp) | Directed only | Least nonnegative integer solution for strict and non-strict order constraints. |
| [`graph/incremental_scc.hpp`](https://m1une.github.io/m1une_library/graph/incremental_scc.hpp) | Directed only | Offline SCC merge times under edge insertions. |
| [`graph/functional_graph.hpp`](https://m1une.github.io/m1une_library/graph/functional_graph.hpp) | One successor per vertex | Linear-time cycles and meeting classes, optional binary lifting for jumps and exact meeting times. |
| [`graph/two_sat.hpp`](https://m1une.github.io/m1une_library/graph/two_sat.hpp) | Implication graph | 2-SAT clauses, satisfiability, and one assignment. |
| [`graph/cycle_detection.hpp`](https://m1une.github.io/m1une_library/graph/cycle_detection.hpp) | Directed and undirected variants | Use `find_directed_cycle(g)` for directed graphs. |
| [`graph/counting_eulerian_circuits.hpp`](https://m1une.github.io/m1une_library/graph/counting_eulerian_circuits.hpp) | Directed only | Counts directed Eulerian circuits up to rotation using the BEST theorem. |
| [`graph/eulerian_trail.hpp`](https://m1une.github.io/m1une_library/graph/eulerian_trail.hpp) | Directed and undirected variants | Use `directed_eulerian_trail(g)` for directed graphs. |

## Complexity

This header is an include bundle and provides no runtime operation by itself.
See the included algorithm pages for public interfaces and complexities.
