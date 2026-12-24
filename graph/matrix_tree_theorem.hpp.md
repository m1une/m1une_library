---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: graph/graph.hpp
    title: Graph
  - icon: ':heavy_check_mark:'
    path: math/matrix/linear_algebra.hpp
    title: Matrix Linear Algebra
  - icon: ':heavy_check_mark:'
    path: math/matrix/matrix.hpp
    title: Dense Matrix
  _extendedRequiredBy:
  - icon: ':heavy_check_mark:'
    path: graph/all.hpp
    title: Graph All
  - icon: ':heavy_check_mark:'
    path: graph/counting_eulerian_circuits.hpp
    title: Counting Eulerian Circuits
  - icon: ':heavy_check_mark:'
    path: graph/directed.hpp
    title: Directed Graph Algorithms
  - icon: ':heavy_check_mark:'
    path: graph/undirected.hpp
    title: Undirected Graph Algorithms
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/graph/counting_eulerian_circuits.test.cpp
    title: verify/graph/counting_eulerian_circuits.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/counting_spanning_tree_directed.test.cpp
    title: verify/graph/counting_spanning_tree_directed.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/counting_spanning_tree_undirected.test.cpp
    title: verify/graph/counting_spanning_tree_undirected.test.cpp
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
  bundledCode: "#line 1 \"graph/matrix_tree_theorem.hpp\"\n\n\n\n#include <cassert>\n\
    #include <utility>\n#include <vector>\n\n#line 1 \"math/matrix/linear_algebra.hpp\"\
    \n\n\n\n#include <optional>\n#include <type_traits>\n#line 7 \"math/matrix/linear_algebra.hpp\"\
    \n\n#line 1 \"math/matrix/matrix.hpp\"\n\n\n\n#line 5 \"math/matrix/matrix.hpp\"\
    \n#include <cstddef>\n#include <cstdint>\n#line 10 \"math/matrix/matrix.hpp\"\n\
    \nnamespace m1une {\nnamespace matrix {\n\ntemplate <class T>\nclass Matrix {\n\
    \   private:\n    static_assert(!std::is_same_v<T, bool>, \"Use BitMatrix for\
    \ matrices over GF(2)\");\n    int _rows;\n    int _cols;\n    std::vector<T>\
    \ _data;\n\n    static std::size_t storage_size(int rows, int cols) {\n      \
    \  assert(rows >= 0);\n        assert(cols >= 0);\n        return std::size_t(rows)\
    \ * std::size_t(cols);\n    }\n\n   public:\n    using value_type = T;\n\n   \
    \ Matrix() : _rows(0), _cols(0) {}\n\n    Matrix(int rows, int cols, const T&\
    \ value = T())\n        : _rows(rows), _cols(cols), _data(storage_size(rows, cols),\
    \ value) {}\n\n    Matrix(int rows, int cols, std::vector<T> values)\n       \
    \ : _rows(rows), _cols(cols), _data(std::move(values)) {\n        assert(rows\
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
    }\n\n}  // namespace graph\n}  // namespace m1une\n\n\n"
  code: "#ifndef M1UNE_GRAPH_MATRIX_TREE_THEOREM_HPP\n#define M1UNE_GRAPH_MATRIX_TREE_THEOREM_HPP\
    \ 1\n\n#include <cassert>\n#include <utility>\n#include <vector>\n\n#include \"\
    ../math/matrix/linear_algebra.hpp\"\n#include \"graph.hpp\"\n\nnamespace m1une\
    \ {\nnamespace graph {\n\nnamespace matrix_tree_detail {\n\ninline int minor_index(int\
    \ vertex, int removed) {\n    assert(vertex != removed);\n    return vertex <\
    \ removed ? vertex : vertex - 1;\n}\n\ntemplate <class Weight>\nvoid assert_edge_incidence(const\
    \ Graph<Weight>& graph, int expected) {\n#ifndef NDEBUG\n    std::vector<int>\
    \ incidence(graph.edge_count(), 0);\n    for (int vertex = 0; vertex < graph.size();\
    \ vertex++) {\n        for (const Edge<Weight>& edge : graph[vertex]) {\n    \
    \        if (!edge.alive) continue;\n            assert(0 <= edge.id && edge.id\
    \ < graph.edge_count());\n            incidence[edge.id]++;\n        }\n    }\n\
    \    for (int count : incidence) {\n        if (count != 0) assert(count == expected);\n\
    \    }\n#else\n    (void)graph;\n    (void)expected;\n#endif\n}\n\ntemplate <class\
    \ Field>\nvoid add_arc(matrix::Matrix<Field>& minor, int row, int col, int root,\
    \ const Field& weight) {\n    if (row == root || row == col) return;\n    const\
    \ int index = minor_index(row, root);\n    minor[index][index] += weight;\n  \
    \  if (col != root) minor[index][minor_index(col, root)] -= weight;\n}\n\ntemplate\
    \ <class Field, class Weight>\nField count_arborescences(\n    const Graph<Weight>&\
    \ graph,\n    int root,\n    bool outward\n) {\n    const int n = graph.size();\n\
    \    assert(0 <= root && root < n);\n    assert_edge_incidence(graph, 1);\n\n\
    \    matrix::Matrix<Field> minor(n - 1, n - 1);\n    for (int vertex = 0; vertex\
    \ < n; vertex++) {\n        for (const Edge<Weight>& edge : graph[vertex]) {\n\
    \            if (!edge.alive || edge.from == edge.to) continue;\n            const\
    \ int row = outward ? edge.to : edge.from;\n            const int col = outward\
    \ ? edge.from : edge.to;\n            add_arc(minor, row, col, root, Field(edge.cost));\n\
    \        }\n    }\n    return matrix::determinant(std::move(minor));\n}\n\n} \
    \ // namespace matrix_tree_detail\n\n// Returns the total weight of all undirected\
    \ spanning trees. The weight of a\n// tree is the product of its edge costs.\n\
    template <class Field, class Weight>\nField count_spanning_trees(const Graph<Weight>&\
    \ graph) {\n    const int n = graph.size();\n    assert(n > 0);\n    matrix_tree_detail::assert_edge_incidence(graph,\
    \ 2);\n\n    const int removed = n - 1;\n    matrix::Matrix<Field> minor(n - 1,\
    \ n - 1);\n    for (int vertex = 0; vertex < n; vertex++) {\n        for (const\
    \ Edge<Weight>& edge : graph[vertex]) {\n            if (!edge.alive || edge.from\
    \ >= edge.to) continue;\n            const int from = edge.from;\n           \
    \ const int to = edge.to;\n            const Field weight(edge.cost);\n\n    \
    \        if (from != removed) {\n                const int reduced_from = matrix_tree_detail::minor_index(from,\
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
    }\n\n}  // namespace graph\n}  // namespace m1une\n\n#endif  // M1UNE_GRAPH_MATRIX_TREE_THEOREM_HPP\n"
  dependsOn:
  - math/matrix/linear_algebra.hpp
  - math/matrix/matrix.hpp
  - graph/graph.hpp
  isVerificationFile: false
  path: graph/matrix_tree_theorem.hpp
  requiredBy:
  - graph/directed.hpp
  - graph/undirected.hpp
  - graph/all.hpp
  - graph/counting_eulerian_circuits.hpp
  timestamp: '2026-12-23 13:57:33+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/graph/counting_spanning_tree_undirected.test.cpp
  - verify/graph/range_edge_graph.test.cpp
  - verify/graph/graph_algorithms.test.cpp
  - verify/graph/counting_eulerian_circuits.test.cpp
  - verify/graph/counting_spanning_tree_directed.test.cpp
documentation_of: graph/matrix_tree_theorem.hpp
layout: document
title: Matrix-Tree Theorem
---

## Overview

`matrix_tree_theorem.hpp` counts spanning trees with a determinant of a
Laplacian cofactor. It supports undirected spanning trees and both orientations
of rooted directed spanning trees.

The functions are weighted. The weight of one tree is the product of its edge
weights, and the answer is the sum of those products over every valid tree.
Using the default graph edge weight `1` gives the ordinary number of trees.

Parallel edges are distinct choices and are supported. Self-loops never belong
to a spanning tree and are ignored. Inactive edges are also ignored. A
disconnected graph, or a directed graph with no valid rooted arborescence,
returns `0`.

## Requirements

`Field` must provide exact field arithmetic: construction from an edge weight,
addition, subtraction, multiplication, division by a nonzero value, and exact
comparison with zero. A modular integer with a prime modulus, such as
`m1une::math::modint998244353`, is the usual choice. Plain integer types are not
suitable because Gaussian elimination divides by pivot values.

The graph must contain at least one vertex. `count_spanning_trees` expects edges
created with `Graph::add_edge`. The directed functions expect edges created with
`Graph::add_directed_edge`. Debug builds assert these storage conventions and
the validity of `root`.

All intermediate field values and the result must be representable by `Field`.

## Directed Orientation

`count_out_arborescences(graph, root)` counts directed spanning trees whose
edges point away from `root`. Every vertex is reachable from `root`, and every
non-root vertex has exactly one selected incoming edge.

`count_in_arborescences(graph, root)` counts directed spanning trees whose edges
point toward `root`. The root is reachable from every vertex, and every non-root
vertex has exactly one selected outgoing edge.

Reversing every edge swaps these two answers.

## Interface

All functions are in namespace `m1une::graph`.

| Function | Exact signature | Description | Complexity |
| --- | --- | --- | --- |
| `count_spanning_trees` | `template <class Field, class Weight> Field count_spanning_trees(const Graph<Weight>& graph)` | Returns the total weight of all undirected spanning trees. | $O(N^3 + M)$ time, $O(N^2 + M)$ auxiliary memory in debug builds and $O(N^2)$ in release builds. |
| `count_out_arborescences` | `template <class Field, class Weight> Field count_out_arborescences(const Graph<Weight>& graph, int root)` | Returns the total weight of all directed spanning trees rooted outward at `root`. | $O(N^3 + M)$ time, $O(N^2 + M)$ auxiliary memory in debug builds and $O(N^2)$ in release builds. |
| `count_in_arborescences` | `template <class Field, class Weight> Field count_in_arborescences(const Graph<Weight>& graph, int root)` | Returns the total weight of all directed spanning trees rooted inward at `root`. | $O(N^3 + M)$ time, $O(N^2 + M)$ auxiliary memory in debug builds and $O(N^2)$ in release builds. |

The functions do not mutate the graph. For a one-vertex graph, each function
returns `1`: the empty edge set is the unique spanning tree.

## Example

```cpp
#include "graph/graph.hpp"
#include "graph/matrix_tree_theorem.hpp"
#include "math/modint.hpp"

#include <iostream>

int main() {
    using mint = m1une::math::modint998244353;

    m1une::graph::Graph<int> graph(3);
    graph.add_edge(0, 1);
    graph.add_edge(1, 2);
    graph.add_edge(2, 0);

    mint answer = m1une::graph::count_spanning_trees<mint>(graph);
    std::cout << answer << '\n';  // 3
}
```
