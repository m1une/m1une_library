---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: convex/monge/smawk.hpp
    title: SMAWK
  - icon: ':heavy_check_mark:'
    path: ds/detail/fenwick_value.hpp
    title: ds/detail/fenwick_value.hpp
  - icon: ':heavy_check_mark:'
    path: ds/dsu/dsu.hpp
    title: DSU (Disjoint Set Union)
  - icon: ':heavy_check_mark:'
    path: ds/range_query/fenwick_tree.hpp
    title: Fenwick Tree (Binary Indexed Tree)
  - icon: ':heavy_check_mark:'
    path: geometry/all.hpp
    title: Geometry Bundle
  - icon: ':heavy_check_mark:'
    path: geometry/all_furthest_neighbors.hpp
    title: All Furthest Neighbors of a Convex Polygon
  - icon: ':heavy_check_mark:'
    path: geometry/angle_sort.hpp
    title: Angle Sort
  - icon: ':heavy_check_mark:'
    path: geometry/circle.hpp
    title: Circles
  - icon: ':heavy_check_mark:'
    path: geometry/circle_coverage_areas.hpp
    title: Circle Coverage Areas
  - icon: ':heavy_check_mark:'
    path: geometry/circle_union_area.hpp
    title: Area of Union of Circles
  - icon: ':heavy_check_mark:'
    path: geometry/closest_pair.hpp
    title: Closest Pair of Points
  - icon: ':heavy_check_mark:'
    path: geometry/convex_decomposition.hpp
    title: Convex Decomposition
  - icon: ':heavy_check_mark:'
    path: geometry/convex_hull.hpp
    title: Convex Hull
  - icon: ':heavy_check_mark:'
    path: geometry/convex_layers.hpp
    title: Convex Layers
  - icon: ':heavy_check_mark:'
    path: geometry/convex_polygon.hpp
    title: Convex Polygons
  - icon: ':heavy_check_mark:'
    path: geometry/count_points_in_triangle.hpp
    title: Count Points in Triangle
  - icon: ':heavy_check_mark:'
    path: geometry/delaunay_triangulation.hpp
    title: Delaunay Triangulation
  - icon: ':heavy_check_mark:'
    path: geometry/detail/convex_polygon_normalize.hpp
    title: geometry/detail/convex_polygon_normalize.hpp
  - icon: ':heavy_check_mark:'
    path: geometry/detail/floating_predicate.hpp
    title: geometry/detail/floating_predicate.hpp
  - icon: ':heavy_check_mark:'
    path: geometry/euclidean_mst.hpp
    title: Euclidean Minimum Spanning Tree
  - icon: ':heavy_check_mark:'
    path: geometry/farthest_pair.hpp
    title: Farthest Pair of Points
  - icon: ':heavy_check_mark:'
    path: geometry/half_plane_intersection.hpp
    title: Half-Plane Intersection
  - icon: ':heavy_check_mark:'
    path: geometry/lattice_point_count.hpp
    title: Lattice-Point Count
  - icon: ':heavy_check_mark:'
    path: geometry/linear.hpp
    title: Linear Objects
  - icon: ':heavy_check_mark:'
    path: geometry/manhattan_mst.hpp
    title: Manhattan Minimum Spanning Tree
  - icon: ':heavy_check_mark:'
    path: geometry/manhattan_segment_intersections.hpp
    title: Manhattan Segment Intersections
  - icon: ':heavy_check_mark:'
    path: geometry/minimum_enclosing_circle.hpp
    title: Minimum Enclosing Circle
  - icon: ':heavy_check_mark:'
    path: geometry/minkowski_sum.hpp
    title: Minkowski Sum
  - icon: ':heavy_check_mark:'
    path: geometry/perpendicular_bisector.hpp
    title: Perpendicular Bisector
  - icon: ':heavy_check_mark:'
    path: geometry/point.hpp
    title: 2D Point and Predicates
  - icon: ':heavy_check_mark:'
    path: geometry/point.hpp
    title: 2D Point and Predicates
  - icon: ':heavy_check_mark:'
    path: geometry/polygon.hpp
    title: Polygons
  - icon: ':heavy_check_mark:'
    path: geometry/rectangle_union_area.hpp
    title: Union of Axis-Aligned Rectangles
  - icon: ':heavy_check_mark:'
    path: geometry/steiner_convex_decomposition.hpp
    title: Steiner Convex Decomposition
  - icon: ':heavy_check_mark:'
    path: geometry/voronoi_diagram.hpp
    title: Voronoi Diagram
  - icon: ':heavy_check_mark:'
    path: math/fps/convolution.hpp
    title: Convolution
  - icon: ':heavy_check_mark:'
    path: math/fps/internal/ntt998_faster.hpp
    title: math/fps/internal/ntt998_faster.hpp
  - icon: ':heavy_check_mark:'
    path: math/matrix/linear_algebra.hpp
    title: Matrix Linear Algebra
  - icon: ':heavy_check_mark:'
    path: math/matrix/matrix.hpp
    title: Dense Matrix
  - icon: ':heavy_check_mark:'
    path: math/modint.hpp
    title: ModInt
  - icon: ':heavy_check_mark:'
    path: math/rational.hpp
    title: Rational Number
  - icon: ':heavy_check_mark:'
    path: utilities/bigint.hpp
    title: BigInt
  - icon: ':heavy_check_mark:'
    path: utilities/bigint.hpp
    title: BigInt
  - icon: ':heavy_check_mark:'
    path: utilities/detail/fixed_int.hpp
    title: utilities/detail/fixed_int.hpp
  - icon: ':heavy_check_mark:'
    path: utilities/fast_io.hpp
    title: Fast IO
  - icon: ':heavy_check_mark:'
    path: utilities/int256.hpp
    title: Int256
  - icon: ':heavy_check_mark:'
    path: utilities/int512.hpp
    title: Int512
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/static_convex_hull
    links:
    - https://judge.yosupo.jp/problem/static_convex_hull
  bundledCode: "#line 1 \"verify/geometry/rational.test.cpp\"\n#define PROBLEM \"\
    https://judge.yosupo.jp/problem/static_convex_hull\"\n\n// Include geometry first\
    \ to check that support does not depend on include order.\n#line 1 \"geometry/all.hpp\"\
    \n\n\n\n#line 1 \"geometry/all_furthest_neighbors.hpp\"\n\n\n\n#include <cassert>\n\
    #include <limits>\n#include <vector>\n\n#line 1 \"convex/monge/smawk.hpp\"\n\n\
    \n\n#line 5 \"convex/monge/smawk.hpp\"\n#include <functional>\n#include <numeric>\n\
    #include <span>\n#line 9 \"convex/monge/smawk.hpp\"\n\nnamespace m1une {\nnamespace\
    \ convex {\n\nnamespace smawk_detail {\n\ntemplate <class Select>\nvoid solve(const\
    \ std::vector<int>& rows, const std::vector<int>& columns,\n           const Select&\
    \ select, std::vector<int>& answer) {\n    if (rows.empty()) return;\n\n    std::vector<int>\
    \ reduced;\n    reduced.reserve(columns.size());\n    for (int column : columns)\
    \ {\n        while (!reduced.empty()) {\n            int row = rows[int(reduced.size())\
    \ - 1];\n            if (!select(row, reduced.back(), column)) break;\n      \
    \      reduced.pop_back();\n        }\n        if (reduced.size() < rows.size())\
    \ reduced.push_back(column);\n    }\n\n    std::vector<int> odd_rows;\n    odd_rows.reserve(rows.size()\
    \ / 2);\n    for (int i = 1; i < int(rows.size()); i += 2) odd_rows.push_back(rows[i]);\n\
    \    solve(odd_rows, reduced, select, answer);\n\n    int left = 0;\n    int right\
    \ = 0;\n    for (int i = 0; i < int(rows.size()); i += 2) {\n        if (i + 1\
    \ < int(rows.size())) {\n            while (reduced[right] != answer[rows[i +\
    \ 1]]) right++;\n        } else {\n            right = int(reduced.size()) - 1;\n\
    \        }\n\n        int best = left;\n        for (int j = left + 1; j <= right;\
    \ j++) {\n            if (select(rows[i], reduced[best], reduced[j])) {\n    \
    \            best = j;\n            }\n        }\n        answer[rows[i]] = reduced[best];\n\
    \        left = right;\n    }\n}\n\ntemplate <class Select>\nstd::vector<int>\
    \ row_optima(int row_count, int column_count, const Select& select) {\n    std::vector<int>\
    \ answer(row_count, -1);\n    if (row_count == 0 || column_count == 0) return\
    \ answer;\n\n    std::vector<int> rows(row_count), columns(column_count);\n  \
    \  std::iota(rows.begin(), rows.end(), 0);\n    std::iota(columns.begin(), columns.end(),\
    \ 0);\n    solve(rows, columns, select, answer);\n    return answer;\n}\n\n} \
    \ // namespace smawk_detail\n\n// Comparison-oracle SMAWK. prefer(row, current,\
    \ candidate) says whether to\n// replace current. The induced ordered matrix must\
    \ be totally monotone with\n// this tie rule. This also permits symbolic invalid\
    \ entries without sentinels.\n// O(H + W) oracle calls and memory. Entries must\
    \ be fixed (offline search).\ntemplate <class Prefer>\nstd::vector<int> smawk_row_select(int\
    \ row_count, int column_count, Prefer prefer) {\n    assert(row_count >= 0);\n\
    \    assert(column_count >= 0);\n    return smawk_detail::row_optima(row_count,\
    \ column_count, prefer);\n}\n\n// Search value(rows[r], columns[c]); answers are\
    \ original column IDs, in row\n// list order. Lists contain distinct nonnegative\
    \ IDs; prefer defines the tie\n// rule with respect to the supplied order.\ntemplate\
    \ <class Prefer>\nstd::vector<int> smawk_row_select(std::span<const int> rows,\n\
    \                                  std::span<const int> columns, Prefer prefer)\
    \ {\n    auto answer = smawk_row_select(int(rows.size()), int(columns.size()),\n\
    \        [&](int row, int current, int candidate) {\n            return prefer(rows[row],\
    \ columns[current], columns[candidate]);\n        });\n    for (int& column :\
    \ answer) if (column != -1) column = columns[column];\n    return answer;\n}\n\
    \n// Fixed rectangle, leftmost on ties. Requires total monotonicity for leftmost\n\
    // optima under Compare (Monge suffices for minima). O(H + W) time and memory.\n\
    // Callback evaluations may be out of row order; this is not an online DP.\ntemplate\
    \ <class Value, class Compare = std::less<>>\nstd::vector<int> smawk_row_optima(int\
    \ row_count, int column_count, Value value,\n                                \
    \  Compare compare = Compare()) {\n    assert(row_count >= 0);\n    assert(column_count\
    \ >= 0);\n    return smawk_row_select(\n        row_count, column_count,\n   \
    \     [&](int row, int current, int candidate) {\n            return compare(value(row,\
    \ candidate), value(row, current));\n        });\n}\n\ntemplate <class Value>\n\
    std::vector<int> smawk_row_argmin(int row_count, int column_count, Value value)\
    \ {\n    return smawk_row_optima(row_count, column_count, value, std::less<>());\n\
    }\n\ntemplate <class Value>\nstd::vector<int> smawk_row_argmax(int row_count,\
    \ int column_count, Value value) {\n    return smawk_row_optima(row_count, column_count,\
    \ value, std::greater<>());\n}\n\n// Ordered variants use supplied positions for\
    \ total monotonicity and ties.\ntemplate <class Value, class Compare = std::less<>>\n\
    std::vector<int> smawk_row_optima(std::span<const int> rows,\n               \
    \                   std::span<const int> columns, Value value,\n             \
    \                     Compare compare = Compare()) {\n    return smawk_row_select(rows,\
    \ columns,\n        [&](int row, int current, int candidate) {\n            return\
    \ compare(value(row, candidate), value(row, current));\n        });\n}\n\ntemplate\
    \ <class Value>\nstd::vector<int> smawk_row_argmin(std::span<const int> rows,\n\
    \                                  std::span<const int> columns, Value value)\
    \ {\n    return smawk_row_optima(rows, columns, value, std::less<>());\n}\n\n\
    template <class Value>\nstd::vector<int> smawk_row_argmax(std::span<const int>\
    \ rows,\n                                  std::span<const int> columns, Value\
    \ value) {\n    return smawk_row_optima(rows, columns, value, std::greater<>());\n\
    }\n\ntemplate <class T>\nstd::vector<int> smawk_row_argmin(const std::vector<std::vector<T>>&\
    \ matrix) {\n    int row_count = int(matrix.size());\n    int column_count = row_count\
    \ == 0 ? 0 : int(matrix[0].size());\n    for (const auto& row : matrix) assert(int(row.size())\
    \ == column_count);\n    return smawk_row_argmin(\n        row_count, column_count,\n\
    \        [&](int row, int column) -> const T& { return matrix[row][column]; });\n\
    }\n\ntemplate <class T>\nstd::vector<int> smawk_row_argmax(const std::vector<std::vector<T>>&\
    \ matrix) {\n    int row_count = int(matrix.size());\n    int column_count = row_count\
    \ == 0 ? 0 : int(matrix[0].size());\n    for (const auto& row : matrix) assert(int(row.size())\
    \ == column_count);\n    return smawk_row_argmax(\n        row_count, column_count,\n\
    \        [&](int row, int column) -> const T& { return matrix[row][column]; });\n\
    }\n\n}  // namespace convex\n}  // namespace m1une\n\n\n#line 1 \"geometry/point.hpp\"\
    \n\n\n\n#include <cmath>\n#include <concepts>\n#line 7 \"geometry/point.hpp\"\n\
    #include <type_traits>\n#include <utility>\n#line 10 \"geometry/point.hpp\"\n\n\
    #line 1 \"geometry/detail/floating_predicate.hpp\"\n\n\n\nnamespace m1une {\n\
    namespace geometry {\nnamespace predicate_detail {\n\ntemplate <typename T>\n\
    constexpr T absolute(T value) {\n    return value < T(0) ? -value : value;\n}\n\
    \ntemplate <typename T>\nconstexpr T max_value(T first, T second) {\n    return\
    \ first < second ? second : first;\n}\n\ntemplate <typename T>\nconstexpr T vector_scale(T\
    \ x, T y) {\n    return max_value(absolute(x), absolute(y));\n}\n\ntemplate <bool\
    \ Exact, typename T>\nconstexpr int scaled_sign(T value, T scale, long double\
    \ eps) {\n    if constexpr (Exact) {\n        return (value > T(0)) - (value <\
    \ T(0));\n    } else {\n        const T tolerance = T(eps) * scale;\n        return\
    \ (value > tolerance) - (value < -tolerance);\n    }\n}\n\ntemplate <bool Exact,\
    \ typename T>\nconstexpr T determinant_scale(T ax, T ay, T bx, T by) {\n    if\
    \ constexpr (Exact) {\n        return T(0);\n    } else {\n        return vector_scale(ax,\
    \ ay) * vector_scale(bx, by);\n    }\n}\n\ntemplate <bool Exact, typename T>\n\
    constexpr int determinant_sign(\n    T ax,\n    T ay,\n    T bx,\n    T by,\n\
    \    long double eps\n) {\n    const T determinant = ax * by - ay * bx;\n    return\
    \ scaled_sign<Exact>(\n        determinant,\n        determinant_scale<Exact>(ax,\
    \ ay, bx, by),\n        eps\n    );\n}\n\ntemplate <bool Exact, typename T>\n\
    constexpr int orientation_sign(\n    T direction_x,\n    T direction_y,\n    T\
    \ offset_x,\n    T offset_y,\n    long double eps\n) {\n    const T determinant\
    \ =\n        direction_x * offset_y - direction_y * offset_x;\n    T scale = T(0);\n\
    \    if constexpr (!Exact) {\n        const T direction_scale =\n            vector_scale(direction_x,\
    \ direction_y);\n        scale = direction_scale * max_value(\n            direction_scale,\n\
    \            vector_scale(offset_x, offset_y)\n        );\n    }\n    return scaled_sign<Exact>(determinant,\
    \ scale, eps);\n}\n\ntemplate <bool Exact, typename T>\nconstexpr int dot_sign(\n\
    \    T ax,\n    T ay,\n    T bx,\n    T by,\n    long double eps\n) {\n    const\
    \ T value = ax * bx + ay * by;\n    T scale = T(0);\n    if constexpr (!Exact)\
    \ {\n        scale = vector_scale(ax, ay) * vector_scale(bx, by);\n    }\n   \
    \ return scaled_sign<Exact>(value, scale, eps);\n}\n\n}  // namespace predicate_detail\n\
    }  // namespace geometry\n}  // namespace m1une\n\n\n#line 12 \"geometry/point.hpp\"\
    \n\nnamespace m1une {\nnamespace geometry {\n\ntemplate <typename T>\nconcept\
    \ Coordinate = !std::same_as<std::remove_cv_t<T>, bool> &&\n    (std::is_arithmetic_v<T>\
    \ ||\n     (std::copyable<T> && std::totally_ordered<T> && requires(T a, T b)\
    \ {\n         T(0);\n         T(1);\n         static_cast<long double>(a);\n \
    \        { +a } -> std::same_as<T>;\n         { -a } -> std::same_as<T>;\n   \
    \      { a + b } -> std::same_as<T>;\n         { a - b } -> std::same_as<T>;\n\
    \         { a * b } -> std::same_as<T>;\n         { a / b } -> std::same_as<T>;\n\
    \         { a += b } -> std::same_as<T&>;\n         { a -= b } -> std::same_as<T&>;\n\
    \     }));\n\n// Custom coordinate types keep their own exact arithmetic.\ntemplate\
    \ <typename T>\nconcept ExactCoordinate = Coordinate<T> && !std::floating_point<T>;\n\
    \ntemplate <Coordinate T>\nusing wide_type = std::conditional_t<std::integral<T>,\
    \ __int128_t,\n    std::conditional_t<std::floating_point<T>, long double, T>>;\n\
    \ntemplate <Coordinate T>\nstruct Point {\n    using coordinate_type = T;\n\n\
    \    T x;\n    T y;\n\n    constexpr Point() : x(0), y(0) {}\n    constexpr Point(T\
    \ x_value, T y_value) : x(x_value), y(y_value) {}\n\n    template <Coordinate\
    \ U>\n    explicit constexpr Point(const Point<U>& other)\n        : x(static_cast<T>(other.x)),\
    \ y(static_cast<T>(other.y)) {}\n\n    constexpr Point& operator+=(const Point&\
    \ other) {\n        x += other.x;\n        y += other.y;\n        return *this;\n\
    \    }\n\n    constexpr Point& operator-=(const Point& other) {\n        x -=\
    \ other.x;\n        y -= other.y;\n        return *this;\n    }\n\n    constexpr\
    \ Point operator+() const {\n        return *this;\n    }\n\n    constexpr Point\
    \ operator-() const {\n        return Point(-x, -y);\n    }\n\n    friend constexpr\
    \ Point operator+(Point left, const Point& right) {\n        return left += right;\n\
    \    }\n\n    friend constexpr Point operator-(Point left, const Point& right)\
    \ {\n        return left -= right;\n    }\n\n    friend constexpr bool operator==(const\
    \ Point&, const Point&) = default;\n\n    friend constexpr bool operator<(const\
    \ Point& left, const Point& right) {\n        if (left.x != right.x) return left.x\
    \ < right.x;\n        return left.y < right.y;\n    }\n};\n\n// Attach arbitrary\
    \ metadata without changing coordinate semantics.\n// Arithmetic and conversions\
    \ inherited from Point return ordinary points.\ntemplate <Coordinate T, typename\
    \ Data>\nstruct PointWithData : Point<T> {\n    Data data;\n\n    constexpr PointWithData()\
    \ requires std::default_initializable<Data>\n        : Point<T>(), data() {}\n\
    \n    constexpr PointWithData(T x, T y)\n        requires std::default_initializable<Data>\n\
    \        : Point<T>(x, y), data() {}\n\n    constexpr PointWithData(T x, T y,\
    \ Data value)\n        : Point<T>(x, y), data(std::move(value)) {}\n\n    constexpr\
    \ PointWithData(Point<T> point, Data value)\n        : Point<T>(std::move(point)),\
    \ data(std::move(value)) {}\n};\n\n// User-defined records may publicly derive\
    \ from Point<T> as well.\ntemplate <typename P>\nconcept PointRecord = requires\
    \ {\n    typename P::coordinate_type;\n    requires Coordinate<typename P::coordinate_type>;\n\
    \    requires std::derived_from<P, Point<typename P::coordinate_type>>;\n};\n\n\
    // Explicitly discard metadata for APIs that construct new geometric objects.\n\
    template <PointRecord P>\nstd::vector<Point<typename P::coordinate_type>> to_points(\n\
    \    const std::vector<P>& records\n) {\n    using T = typename P::coordinate_type;\n\
    \    std::vector<Point<T>> result;\n    result.reserve(records.size());\n    for\
    \ (const Point<T>& point : records) result.push_back(point);\n    return result;\n\
    }\n\ntemplate <Coordinate T>\nconstexpr Point<long double> centroid(const Point<T>&\
    \ point) {\n    return Point<long double>(point);\n}\n\ntemplate <Coordinate T,\
    \ typename Scalar>\nrequires (std::is_arithmetic_v<Scalar> || Coordinate<Scalar>)\n\
    constexpr auto operator*(const Point<T>& point, Scalar scalar) {\n    using Result\
    \ = std::common_type_t<T, Scalar>;\n    return Point<Result>(\n        Result(point.x)\
    \ * Result(scalar),\n        Result(point.y) * Result(scalar)\n    );\n}\n\ntemplate\
    \ <typename Scalar, Coordinate T>\nrequires (std::is_arithmetic_v<Scalar> || Coordinate<Scalar>)\n\
    constexpr auto operator*(Scalar scalar, const Point<T>& point) {\n    return point\
    \ * scalar;\n}\n\ntemplate <Coordinate T, typename Scalar>\nrequires (std::is_arithmetic_v<Scalar>\
    \ || Coordinate<Scalar>)\nconstexpr auto operator/(const Point<T>& point, Scalar\
    \ scalar) {\n    using Result = std::common_type_t<T, Scalar>;\n    return Point<Result>(\n\
    \        Result(point.x) / Result(scalar),\n        Result(point.y) / Result(scalar)\n\
    \    );\n}\n\ntemplate <Coordinate T>\nconstexpr wide_type<T> dot(const Point<T>&\
    \ a, const Point<T>& b) {\n    using W = wide_type<T>;\n    return W(a.x) * W(b.x)\
    \ + W(a.y) * W(b.y);\n}\n\ntemplate <Coordinate T>\nconstexpr wide_type<T> cross(const\
    \ Point<T>& a, const Point<T>& b) {\n    using W = wide_type<T>;\n    return W(a.x)\
    \ * W(b.y) - W(a.y) * W(b.x);\n}\n\ntemplate <Coordinate T>\nconstexpr wide_type<T>\
    \ cross(\n    const Point<T>& origin,\n    const Point<T>& a,\n    const Point<T>&\
    \ b\n) {\n    using W = wide_type<T>;\n    W ax = W(a.x) - W(origin.x);\n    W\
    \ ay = W(a.y) - W(origin.y);\n    W bx = W(b.x) - W(origin.x);\n    W by = W(b.y)\
    \ - W(origin.y);\n    return ax * by - ay * bx;\n}\n\ntemplate <Coordinate T>\n\
    constexpr wide_type<T> norm2(const Point<T>& point) {\n    return dot(point, point);\n\
    }\n\ntemplate <Coordinate T>\nconstexpr wide_type<T> distance2(const Point<T>&\
    \ a, const Point<T>& b) {\n    using W = wide_type<T>;\n    W dx = W(a.x) - W(b.x);\n\
    \    W dy = W(a.y) - W(b.y);\n    return dx * dx + dy * dy;\n}\n\ntemplate <Coordinate\
    \ T>\nlong double norm(const Point<T>& point) {\n    return std::hypot(\n    \
    \    static_cast<long double>(point.x),\n        static_cast<long double>(point.y)\n\
    \    );\n}\n\ntemplate <Coordinate T>\nlong double distance(const Point<T>& a,\
    \ const Point<T>& b) {\n    return std::hypot(\n        static_cast<long double>(a.x)\
    \ - static_cast<long double>(b.x),\n        static_cast<long double>(a.y) - static_cast<long\
    \ double>(b.y)\n    );\n}\n\ntemplate <Coordinate T, typename M, typename N>\n\
    requires (std::is_arithmetic_v<M> || Coordinate<M>) &&\n         (std::is_arithmetic_v<N>\
    \ || Coordinate<N>)\nconstexpr Point<long double> internal_division_point(\n \
    \   const Point<T>& a,\n    const Point<T>& b,\n    M m,\n    N n\n) {\n    long\
    \ double first_ratio = static_cast<long double>(m);\n    long double second_ratio\
    \ = static_cast<long double>(n);\n    long double denominator = first_ratio +\
    \ second_ratio;\n    assert(denominator != 0);\n    Point<long double> first(a);\n\
    \    Point<long double> direction = Point<long double>(b) - first;\n    return\
    \ first + direction * (first_ratio / denominator);\n}\n\ntemplate <Coordinate\
    \ T, typename M, typename N>\nrequires (std::is_arithmetic_v<M> || Coordinate<M>)\
    \ &&\n         (std::is_arithmetic_v<N> || Coordinate<N>)\nconstexpr Point<long\
    \ double> external_division_point(\n    const Point<T>& a,\n    const Point<T>&\
    \ b,\n    M m,\n    N n\n) {\n    long double first_ratio = static_cast<long double>(m);\n\
    \    long double second_ratio = static_cast<long double>(n);\n    long double\
    \ denominator = first_ratio - second_ratio;\n    assert(denominator != 0);\n \
    \   Point<long double> first(a);\n    Point<long double> direction = Point<long\
    \ double>(b) - first;\n    return first + direction * (first_ratio / denominator);\n\
    }\n\ntemplate <Coordinate T>\nconstexpr int sign(wide_type<T> value, long double\
    \ eps = 1e-12L) {\n    return predicate_detail::scaled_sign<ExactCoordinate<T>>(\n\
    \        value,\n        wide_type<T>(1),\n        eps\n    );\n}\n\ntemplate\
    \ <Coordinate T>\nconstexpr int orientation(\n    const Point<T>& a,\n    const\
    \ Point<T>& b,\n    const Point<T>& c,\n    long double eps = 1e-12L\n) {\n  \
    \  using W = wide_type<T>;\n    const W first_x = W(b.x) - W(a.x);\n    const\
    \ W first_y = W(b.y) - W(a.y);\n    const W second_x = W(c.x) - W(a.x);\n    const\
    \ W second_y = W(c.y) - W(a.y);\n    return predicate_detail::orientation_sign<ExactCoordinate<T>>(\n\
    \        first_x,\n        first_y,\n        second_x,\n        second_y,\n  \
    \      eps\n    );\n}\n\ntemplate <Coordinate T>\nconstexpr bool collinear(\n\
    \    const Point<T>& a,\n    const Point<T>& b,\n    const Point<T>& c,\n    long\
    \ double eps = 1e-12L\n) {\n    return orientation(a, b, c, eps) == 0;\n}\n\n\
    template <Coordinate T>\nPoint<long double> rotate(const Point<T>& point, long\
    \ double angle) {\n    long double cosine = std::cos(angle);\n    long double\
    \ sine = std::sin(angle);\n    return Point<long double>(\n        static_cast<long\
    \ double>(point.x) * cosine -\n            static_cast<long double>(point.y) *\
    \ sine,\n        static_cast<long double>(point.x) * sine +\n            static_cast<long\
    \ double>(point.y) * cosine\n    );\n}\n\ntemplate <Coordinate T>\nPoint<long\
    \ double> normalized(const Point<T>& point) {\n    long double length = norm(point);\n\
    \    assert(length != 0);\n    return Point<long double>(\n        static_cast<long\
    \ double>(point.x) / length,\n        static_cast<long double>(point.y) / length\n\
    \    );\n}\n\n}  // namespace geometry\n}  // namespace m1une\n\n\n#line 10 \"\
    geometry/all_furthest_neighbors.hpp\"\n\nnamespace m1une::geometry {\n\n// Strictly\
    \ convex polygon in cyclic order. Break ties by the first index\n// encountered\
    \ when walking forward from each vertex, wrapping around once.\ntemplate <PointRecord\
    \ P>\nstd::vector<int> all_furthest_neighbors(const std::vector<P>& polygon) {\n\
    \    assert(polygon.size() <= std::numeric_limits<int>::max() / 2);\n    const\
    \ int n = int(polygon.size());\n    if (n == 0) return {};\n    if (n == 1) return\
    \ {0};\n\n    // Unroll the polygon. Row i can choose only columns i < j < i+n.\n\
    \    // For common valid columns j < k and rows i < h, the diagonals\n    // (i,j),(h,k)\
    \ cross. Thus a preference for k persists in later rows.\n    auto prefer = [&](int\
    \ i, int j, int k) {\n        if (k >= i + n) return false;\n        if (j <=\
    \ i) return true;\n        return distance2(polygon[i], polygon[j < n ? j : j\
    \ - n]) <\n               distance2(polygon[i], polygon[k < n ? k : k - n]);\n\
    \    };\n    auto result = m1une::convex::smawk_row_select(n, 2 * n - 1, prefer);\n\
    \    for (int& j : result) if (j >= n) j -= n;\n    return result;\n}\n\ntemplate\
    \ <Coordinate T>\nstd::vector<int> all_furthest_neighbors(const std::vector<Point<T>>&\
    \ polygon) {\n    return all_furthest_neighbors<Point<T>>(polygon);\n}\n\n}  //\
    \ namespace m1une::geometry\n\n\n#line 1 \"geometry/angle_sort.hpp\"\n\n\n\n#include\
    \ <algorithm>\n#line 6 \"geometry/angle_sort.hpp\"\n\n#line 8 \"geometry/angle_sort.hpp\"\
    \n\nnamespace m1une {\nnamespace geometry {\n\nenum class AngleSortStart {\n \
    \   NegativeXAxis,\n    PositiveXAxis,\n};\n\ntemplate <Coordinate T>\nstruct\
    \ AngleLess {\n    Point<T> origin;\n    AngleSortStart start;\n\n    constexpr\
    \ explicit AngleLess(\n        Point<T> origin_value = Point<T>(),\n        AngleSortStart\
    \ start_value = AngleSortStart::NegativeXAxis\n    ) : origin(origin_value), start(start_value)\
    \ {}\n\n    constexpr bool operator()(\n        const Point<T>& first,\n     \
    \   const Point<T>& second\n    ) const {\n        using W = wide_type<T>;\n \
    \       W first_x = W(first.x) - W(origin.x);\n        W first_y = W(first.y)\
    \ - W(origin.y);\n        W second_x = W(second.x) - W(origin.x);\n        W second_y\
    \ = W(second.y) - W(origin.y);\n        W first_distance = first_x * first_x +\
    \ first_y * first_y;\n        W second_distance = second_x * second_x + second_y\
    \ * second_y;\n\n        // atan2(0, 0) is treated as angle zero.\n        if\
    \ (first_distance == 0) first_x = 1;\n        if (second_distance == 0) second_x\
    \ = 1;\n\n        auto half = [this](W x, W y) {\n            if (start == AngleSortStart::PositiveXAxis)\
    \ {\n                return y < 0 || (y == 0 && x < 0);\n            }\n     \
    \       return y > 0 || (y == 0 && x < 0);\n        };\n\n        bool first_half\
    \ = half(first_x, first_y);\n        bool second_half = half(second_x, second_y);\n\
    \        if (first_half != second_half) return first_half < second_half;\n\n \
    \       W product = first_x * second_y - first_y * second_x;\n        if (product\
    \ != 0) return product > 0;\n\n        return first_distance < second_distance;\n\
    \    }\n};\n\n// Sorts points counterclockwise by angle around `origin`.\ntemplate\
    \ <Coordinate T>\nvoid sort_by_angle(\n    std::vector<Point<T>>& points,\n  \
    \  Point<T> origin = Point<T>(),\n    AngleSortStart start = AngleSortStart::NegativeXAxis\n\
    ) {\n    std::sort(points.begin(), points.end(), AngleLess<T>(origin, start));\n\
    }\n\n// Returns a counterclockwise angle-sorted copy.\ntemplate <Coordinate T>\n\
    std::vector<Point<T>> angle_sorted(\n    std::vector<Point<T>> points,\n    Point<T>\
    \ origin = Point<T>(),\n    AngleSortStart start = AngleSortStart::NegativeXAxis\n\
    ) {\n    sort_by_angle(points, origin, start);\n    return points;\n}\n\ntemplate\
    \ <PointRecord P>\nrequires (!std::same_as<P, Point<typename P::coordinate_type>>)\n\
    void sort_by_angle(\n    std::vector<P>& points,\n    Point<typename P::coordinate_type>\
    \ origin = {},\n    AngleSortStart start = AngleSortStart::NegativeXAxis\n) {\n\
    \    using T = typename P::coordinate_type;\n    std::sort(points.begin(), points.end(),\
    \ AngleLess<T>(origin, start));\n}\n\ntemplate <PointRecord P>\nrequires (!std::same_as<P,\
    \ Point<typename P::coordinate_type>>)\nstd::vector<P> angle_sorted(\n    std::vector<P>\
    \ points,\n    Point<typename P::coordinate_type> origin = {},\n    AngleSortStart\
    \ start = AngleSortStart::NegativeXAxis\n) {\n    sort_by_angle(points, origin,\
    \ start);\n    return points;\n}\n\n}  // namespace geometry\n}  // namespace\
    \ m1une\n\n\n#line 1 \"geometry/circle.hpp\"\n\n\n\n#line 5 \"geometry/circle.hpp\"\
    \n#include <array>\n#line 8 \"geometry/circle.hpp\"\n#include <cstddef>\n#include\
    \ <numbers>\n#include <optional>\n#line 13 \"geometry/circle.hpp\"\n\n#line 1\
    \ \"geometry/linear.hpp\"\n\n\n\n#line 7 \"geometry/linear.hpp\"\n\n#line 9 \"\
    geometry/linear.hpp\"\n\nnamespace m1une {\nnamespace geometry {\n\ntemplate <Coordinate\
    \ T>\nstruct Line {\n    Point<T> a;\n    Point<T> b;\n};\n\ntemplate <Coordinate\
    \ T>\nstruct Segment {\n    Point<T> a;\n    Point<T> b;\n};\n\ntemplate <Coordinate\
    \ T>\nstruct Ray {\n    Point<T> origin;\n    Point<T> through;\n};\n\nenum class\
    \ LinearIntersectionKind {\n    Empty,\n    Point,\n    Segment,\n    Ray,\n \
    \   Line,\n};\n\nstruct LinearIntersection {\n    LinearIntersectionKind kind;\n\
    \    Point<long double> first;\n    Point<long double> second;\n};\n\nstruct ClosestPoints\
    \ {\n    Point<long double> first;\n    Point<long double> second;\n};\n\nnamespace\
    \ linear_intersection_detail {\n\ninline LinearIntersection make_empty() {\n \
    \   const Point<long double> zero;\n    return LinearIntersection{\n        LinearIntersectionKind::Empty,\n\
    \        zero,\n        zero,\n    };\n}\n\ntemplate <Coordinate T>\nLinearIntersection\
    \ make_point(const Point<T>& point) {\n    const Point<long double> converted(point);\n\
    \    return LinearIntersection{\n        LinearIntersectionKind::Point,\n    \
    \    converted,\n        converted,\n    };\n}\n\ntemplate <Coordinate T>\nLinearIntersection\
    \ make_object(\n    LinearIntersectionKind kind,\n    const Point<T>& first,\n\
    \    const Point<T>& second\n) {\n    return LinearIntersection{\n        kind,\n\
    \        Point<long double>(first),\n        Point<long double>(second),\n   \
    \ };\n}\n\n}  // namespace linear_intersection_detail\n\ntemplate <Coordinate\
    \ T>\nconstexpr Point<long double> centroid(const Segment<T>& segment) {\n   \
    \ return Point<long double>(\n        (\n            static_cast<long double>(segment.a.x)\
    \ +\n            static_cast<long double>(segment.b.x)\n        ) / 2,\n     \
    \   (\n            static_cast<long double>(segment.a.y) +\n            static_cast<long\
    \ double>(segment.b.y)\n        ) / 2\n    );\n}\n\ntemplate <Coordinate T>\n\
    bool on_line(\n    const Line<T>& line,\n    const Point<T>& point,\n    long\
    \ double eps = 1e-12L\n) {\n    assert(line.a != line.b);\n    return orientation(line.a,\
    \ line.b, point, eps) == 0;\n}\n\ntemplate <Coordinate T>\nbool parallel(const\
    \ Line<T>& first, const Line<T>& second, long double eps = 1e-12L) {\n    using\
    \ W = wide_type<T>;\n    W first_x = W(first.b.x) - W(first.a.x);\n    W first_y\
    \ = W(first.b.y) - W(first.a.y);\n    W second_x = W(second.b.x) - W(second.a.x);\n\
    \    W second_y = W(second.b.y) - W(second.a.y);\n    return predicate_detail::determinant_sign<ExactCoordinate<T>>(\n\
    \        first_x,\n        first_y,\n        second_x,\n        second_y,\n  \
    \      eps\n    ) == 0;\n}\n\ntemplate <Coordinate T>\nbool orthogonal(const Line<T>&\
    \ first, const Line<T>& second, long double eps = 1e-12L) {\n    using W = wide_type<T>;\n\
    \    W first_x = W(first.b.x) - W(first.a.x);\n    W first_y = W(first.b.y) -\
    \ W(first.a.y);\n    W second_x = W(second.b.x) - W(second.a.x);\n    W second_y\
    \ = W(second.b.y) - W(second.a.y);\n    return predicate_detail::dot_sign<ExactCoordinate<T>>(\n\
    \        first_x,\n        first_y,\n        second_x,\n        second_y,\n  \
    \      eps\n    ) == 0;\n}\n\ntemplate <Coordinate T>\nPoint<long double> projection(const\
    \ Line<T>& line, const Point<T>& point) {\n    assert(line.a != line.b);\n   \
    \ Point<long double> a(line.a);\n    Point<long double> direction(\n        static_cast<long\
    \ double>(line.b.x) - static_cast<long double>(line.a.x),\n        static_cast<long\
    \ double>(line.b.y) - static_cast<long double>(line.a.y)\n    );\n    Point<long\
    \ double> offset(\n        static_cast<long double>(point.x) - a.x,\n        static_cast<long\
    \ double>(point.y) - a.y\n    );\n    long double ratio = dot(offset, direction)\
    \ / dot(direction, direction);\n    return a + direction * ratio;\n}\n\ntemplate\
    \ <Coordinate T>\nPoint<long double> reflection(const Line<T>& line, const Point<T>&\
    \ point) {\n    Point<long double> projected = projection(line, point);\n    return\
    \ projected * 2.0L - Point<long double>(point);\n}\n\ntemplate <Coordinate T>\n\
    bool intersects(\n    const Line<T>& first,\n    const Line<T>& second,\n    long\
    \ double eps = 1e-12L\n) {\n    return !parallel(first, second, eps) || on_line(first,\
    \ second.a, eps);\n}\n\ntemplate <Coordinate T>\nbool on_segment(\n    const Segment<T>&\
    \ segment,\n    const Point<T>& point,\n    long double eps = 1e-12L\n) {\n  \
    \  if (orientation(segment.a, segment.b, point, eps) != 0) return false;\n   \
    \ using W = wide_type<T>;\n    const W direction_x = W(segment.b.x) - W(segment.a.x);\n\
    \    const W direction_y = W(segment.b.y) - W(segment.a.y);\n    if (direction_x\
    \ == W(0) && direction_y == W(0)) {\n        if constexpr (ExactCoordinate<T>)\
    \ {\n            return point == segment.a;\n        } else {\n            return\n\
    \                predicate_detail::absolute(W(point.x) - W(segment.a.x)) <= eps\
    \ &&\n                predicate_detail::absolute(W(point.y) - W(segment.a.y))\
    \ <= eps;\n        }\n    }\n    const W offset_x = W(point.x) - W(segment.a.x);\n\
    \    const W offset_y = W(point.y) - W(segment.a.y);\n    const W projection =\n\
    \        offset_x * direction_x + offset_y * direction_y;\n    const W length_squared\
    \ =\n        direction_x * direction_x + direction_y * direction_y;\n    return\n\
    \        predicate_detail::scaled_sign<ExactCoordinate<T>>(\n            projection,\n\
    \            length_squared,\n            eps\n        ) >= 0 &&\n        predicate_detail::scaled_sign<ExactCoordinate<T>>(\n\
    \            projection - length_squared,\n            length_squared,\n     \
    \       eps\n        ) <= 0;\n}\n\ntemplate <Coordinate T>\nPoint<long double>\
    \ projection(\n    const Segment<T>& segment,\n    const Point<T>& point\n) {\n\
    \    const Point<long double> first(segment.a);\n    const Point<long double>\
    \ direction =\n        Point<long double>(segment.b) - first;\n    const long\
    \ double length_squared = dot(direction, direction);\n    if (length_squared ==\
    \ 0) return first;\n    const long double ratio = std::clamp(\n        dot(Point<long\
    \ double>(point) - first, direction) / length_squared,\n        0.0L,\n      \
    \  1.0L\n    );\n    return first + direction * ratio;\n}\n\ntemplate <Coordinate\
    \ T>\nbool intersects(\n    const Segment<T>& first,\n    const Segment<T>& second,\n\
    \    long double eps = 1e-12L\n) {\n    int abc = orientation(first.a, first.b,\
    \ second.a, eps);\n    int abd = orientation(first.a, first.b, second.b, eps);\n\
    \    int cda = orientation(second.a, second.b, first.a, eps);\n    int cdb = orientation(second.a,\
    \ second.b, first.b, eps);\n\n    if (abc == 0 && on_segment(first, second.a,\
    \ eps)) return true;\n    if (abd == 0 && on_segment(first, second.b, eps)) return\
    \ true;\n    if (cda == 0 && on_segment(second, first.a, eps)) return true;\n\
    \    if (cdb == 0 && on_segment(second, first.b, eps)) return true;\n    return\
    \ abc * abd < 0 && cda * cdb < 0;\n}\n\ntemplate <Coordinate T>\nbool intersects(\n\
    \    const Line<T>& line,\n    const Segment<T>& segment,\n    long double eps\
    \ = 1e-12L\n) {\n    int first_side = orientation(line.a, line.b, segment.a, eps);\n\
    \    int second_side = orientation(line.a, line.b, segment.b, eps);\n    return\
    \ first_side == 0 || second_side == 0 || first_side != second_side;\n}\n\ntemplate\
    \ <Coordinate T>\nbool intersects(\n    const Segment<T>& segment,\n    const\
    \ Line<T>& line,\n    long double eps = 1e-12L\n) {\n    return intersects(line,\
    \ segment, eps);\n}\n\nnamespace linear_parameter_detail {\n\ntemplate <Coordinate\
    \ T>\nstruct Parameters {\n    wide_type<T> denominator;\n    wide_type<T> denominator_scale;\n\
    \    wide_type<T> first_numerator;\n    wide_type<T> second_numerator;\n};\n\n\
    template <Coordinate T>\nParameters<T> parameters(\n    const Point<T>& first_origin,\n\
    \    const Point<T>& first_through,\n    const Point<T>& second_origin,\n    const\
    \ Point<T>& second_through\n) {\n    using W = wide_type<T>;\n    W first_x =\
    \ W(first_through.x) - W(first_origin.x);\n    W first_y = W(first_through.y)\
    \ - W(first_origin.y);\n    W second_x = W(second_through.x) - W(second_origin.x);\n\
    \    W second_y = W(second_through.y) - W(second_origin.y);\n    W offset_x =\
    \ W(second_origin.x) - W(first_origin.x);\n    W offset_y = W(second_origin.y)\
    \ - W(first_origin.y);\n    return Parameters<T>{\n        first_x * second_y\
    \ - first_y * second_x,\n        predicate_detail::determinant_scale<ExactCoordinate<T>>(\n\
    \            first_x,\n            first_y,\n            second_x,\n         \
    \   second_y\n        ),\n        offset_x * second_y - offset_y * second_x,\n\
    \        offset_x * first_y - offset_y * first_x\n    };\n}\n\ntemplate <Coordinate\
    \ T>\nint denominator_sign(const Parameters<T>& values, long double eps) {\n \
    \   return predicate_detail::scaled_sign<ExactCoordinate<T>>(\n        values.denominator,\n\
    \        values.denominator_scale,\n        eps\n    );\n}\n\ntemplate <Coordinate\
    \ T>\nbool ratio_nonnegative(\n    wide_type<T> numerator,\n    wide_type<T> denominator,\n\
    \    long double eps\n) {\n    const int numerator_sign =\n        predicate_detail::scaled_sign<ExactCoordinate<T>>(\n\
    \            numerator,\n            predicate_detail::absolute(denominator),\n\
    \            eps\n        );\n    const int denominator_direction =\n        (denominator\
    \ > 0) - (denominator < 0);\n    return\n        numerator_sign == 0 ||\n    \
    \    numerator_sign == denominator_direction;\n}\n\ntemplate <Coordinate T>\n\
    bool ratio_in_unit_interval(\n    wide_type<T> numerator,\n    wide_type<T> denominator,\n\
    \    long double eps\n) {\n    const auto scale = predicate_detail::absolute(denominator);\n\
    \    const int start_sign =\n        predicate_detail::scaled_sign<ExactCoordinate<T>>(\n\
    \            numerator,\n            scale,\n            eps\n        );\n   \
    \ const int finish_sign =\n        predicate_detail::scaled_sign<ExactCoordinate<T>>(\n\
    \            numerator - denominator,\n            scale,\n            eps\n \
    \       );\n    if (denominator > 0) {\n        return start_sign >= 0 && finish_sign\
    \ <= 0;\n    }\n    return start_sign <= 0 && finish_sign >= 0;\n}\n\n}  // namespace\
    \ linear_parameter_detail\n\ntemplate <Coordinate T>\nbool on_ray(\n    const\
    \ Ray<T>& ray,\n    const Point<T>& point,\n    long double eps = 1e-12L\n) {\n\
    \    assert(ray.origin != ray.through);\n    if (orientation(ray.origin, ray.through,\
    \ point, eps) != 0) return false;\n    using W = wide_type<T>;\n    W direction_x\
    \ = W(ray.through.x) - W(ray.origin.x);\n    W direction_y = W(ray.through.y)\
    \ - W(ray.origin.y);\n    W offset_x = W(point.x) - W(ray.origin.x);\n    W offset_y\
    \ = W(point.y) - W(ray.origin.y);\n    const W projection =\n        direction_x\
    \ * offset_x + direction_y * offset_y;\n    const W length_squared =\n       \
    \ direction_x * direction_x + direction_y * direction_y;\n    return predicate_detail::scaled_sign<ExactCoordinate<T>>(\n\
    \        projection,\n        length_squared,\n        eps\n    ) >= 0;\n}\n\n\
    template <Coordinate T>\nPoint<long double> projection(const Ray<T>& ray, const\
    \ Point<T>& point) {\n    assert(ray.origin != ray.through);\n    Point<long double>\
    \ origin(ray.origin);\n    Point<long double> direction =\n        Point<long\
    \ double>(ray.through) - origin;\n    Point<long double> offset = Point<long double>(point)\
    \ - origin;\n    long double ratio = dot(offset, direction) / dot(direction, direction);\n\
    \    if (ratio < 0) ratio = 0;\n    return origin + direction * ratio;\n}\n\n\
    template <Coordinate T>\nRay<long double> reflection(const Line<T>& line, const\
    \ Ray<T>& ray) {\n    assert(ray.origin != ray.through);\n    return Ray<long\
    \ double>{\n        reflection(line, ray.origin),\n        reflection(line, ray.through)\n\
    \    };\n}\n\ntemplate <Coordinate T>\nRay<long double> reflected_ray(\n    const\
    \ Ray<T>& incoming,\n    const Point<T>& hit,\n    const Line<T>& mirror,\n  \
    \  long double eps = 1e-12L\n) {\n    assert(incoming.origin != incoming.through);\n\
    \    assert(on_line(mirror, hit, eps));\n    Point<T> translated = hit + (incoming.through\
    \ - incoming.origin);\n    return Ray<long double>{\n        Point<long double>(hit),\n\
    \        reflection(mirror, translated)\n    };\n}\n\ntemplate <Coordinate T>\n\
    bool intersects(\n    const Ray<T>& ray,\n    const Line<T>& line,\n    long double\
    \ eps = 1e-12L\n) {\n    assert(ray.origin != ray.through);\n    assert(line.a\
    \ != line.b);\n    linear_parameter_detail::Parameters<T> values =\n        linear_parameter_detail::parameters(\n\
    \        ray.origin,\n        ray.through,\n        line.a,\n        line.b\n\
    \    );\n    if (linear_parameter_detail::denominator_sign(values, eps) == 0)\
    \ {\n        return on_line(line, ray.origin, eps);\n    }\n    return linear_parameter_detail::ratio_nonnegative<T>(\n\
    \        values.first_numerator,\n        values.denominator,\n        eps\n \
    \   );\n}\n\ntemplate <Coordinate T>\nbool intersects(\n    const Line<T>& line,\n\
    \    const Ray<T>& ray,\n    long double eps = 1e-12L\n) {\n    return intersects(ray,\
    \ line, eps);\n}\n\ntemplate <Coordinate T>\nbool intersects(\n    const Ray<T>&\
    \ ray,\n    const Segment<T>& segment,\n    long double eps = 1e-12L\n) {\n  \
    \  assert(ray.origin != ray.through);\n    if (segment.a == segment.b) return\
    \ on_ray(ray, segment.a, eps);\n\n    linear_parameter_detail::Parameters<T> values\
    \ =\n        linear_parameter_detail::parameters(\n        ray.origin,\n     \
    \   ray.through,\n        segment.a,\n        segment.b\n    );\n    if (linear_parameter_detail::denominator_sign(values,\
    \ eps) == 0) {\n        if (orientation(ray.origin, ray.through, segment.a, eps)\
    \ != 0) {\n            return false;\n        }\n        return on_ray(ray, segment.a,\
    \ eps) ||\n               on_ray(ray, segment.b, eps) ||\n               on_segment(segment,\
    \ ray.origin, eps);\n    }\n    return linear_parameter_detail::ratio_nonnegative<T>(\n\
    \               values.first_numerator,\n               values.denominator,\n\
    \               eps\n           ) &&\n           linear_parameter_detail::ratio_in_unit_interval<T>(\n\
    \               values.second_numerator,\n               values.denominator,\n\
    \               eps\n           );\n}\n\ntemplate <Coordinate T>\nbool intersects(\n\
    \    const Segment<T>& segment,\n    const Ray<T>& ray,\n    long double eps =\
    \ 1e-12L\n) {\n    return intersects(ray, segment, eps);\n}\n\ntemplate <Coordinate\
    \ T>\nbool intersects(\n    const Ray<T>& first,\n    const Ray<T>& second,\n\
    \    long double eps = 1e-12L\n) {\n    assert(first.origin != first.through);\n\
    \    assert(second.origin != second.through);\n    linear_parameter_detail::Parameters<T>\
    \ values =\n        linear_parameter_detail::parameters(\n        first.origin,\n\
    \        first.through,\n        second.origin,\n        second.through\n    );\n\
    \    if (linear_parameter_detail::denominator_sign(values, eps) == 0) {\n    \
    \    if (orientation(first.origin, first.through, second.origin, eps) != 0) {\n\
    \            return false;\n        }\n        return on_ray(first, second.origin,\
    \ eps) ||\n               on_ray(second, first.origin, eps);\n    }\n    return\
    \ linear_parameter_detail::ratio_nonnegative<T>(\n               values.first_numerator,\n\
    \               values.denominator,\n               eps\n           ) &&\n   \
    \        linear_parameter_detail::ratio_nonnegative<T>(\n               values.second_numerator,\n\
    \               values.denominator,\n               eps\n           );\n}\n\n\
    namespace linear_intersection_detail {\n\nenum class Domain {\n    Line,\n   \
    \ Segment,\n    Ray,\n};\n\ntemplate <Coordinate T>\nstruct ParametricObject {\n\
    \    Point<T> origin;\n    Point<T> through;\n    Domain domain;\n};\n\ntemplate\
    \ <Coordinate T>\nParametricObject<T> parametric_object(const Line<T>& line) {\n\
    \    assert(line.a != line.b);\n    return ParametricObject<T>{line.a, line.b,\
    \ Domain::Line};\n}\n\ntemplate <Coordinate T>\nParametricObject<T> parametric_object(const\
    \ Segment<T>& segment) {\n    return ParametricObject<T>{segment.a, segment.b,\
    \ Domain::Segment};\n}\n\ntemplate <Coordinate T>\nParametricObject<T> parametric_object(const\
    \ Ray<T>& ray) {\n    assert(ray.origin != ray.through);\n    return ParametricObject<T>{ray.origin,\
    \ ray.through, Domain::Ray};\n}\n\ntemplate <Coordinate T>\nbool contains(\n \
    \   const ParametricObject<T>& object,\n    const Point<T>& point,\n    long double\
    \ eps\n) {\n    if (object.domain == Domain::Line) {\n        return on_line(Line<T>{object.origin,\
    \ object.through}, point, eps);\n    }\n    if (object.domain == Domain::Segment)\
    \ {\n        return on_segment(\n            Segment<T>{object.origin, object.through},\n\
    \            point,\n            eps\n        );\n    }\n    return on_ray(Ray<T>{object.origin,\
    \ object.through}, point, eps);\n}\n\ntemplate <Coordinate T>\nbool accepts_parameter(\n\
    \    Domain domain,\n    wide_type<T> numerator,\n    wide_type<T> denominator,\n\
    \    long double eps\n) {\n    if (domain == Domain::Line) return true;\n    if\
    \ (domain == Domain::Ray) {\n        return linear_parameter_detail::ratio_nonnegative<T>(\n\
    \            numerator,\n            denominator,\n            eps\n        );\n\
    \    }\n    return linear_parameter_detail::ratio_in_unit_interval<T>(\n     \
    \   numerator,\n        denominator,\n        eps\n    );\n}\n\ntemplate <Coordinate\
    \ T>\nPoint<long double> point_at_ratio(\n    const ParametricObject<T>& object,\n\
    \    wide_type<T> numerator,\n    wide_type<T> denominator\n) {\n    const long\
    \ double ratio =\n        static_cast<long double>(numerator) /\n        static_cast<long\
    \ double>(denominator);\n    const Point<long double> origin(object.origin);\n\
    \    const Point<long double> direction =\n        Point<long double>(object.through)\
    \ - origin;\n    return origin + direction * ratio;\n}\n\ntemplate <Coordinate\
    \ T>\nstruct AxisProjection {\n    bool use_x;\n    bool negate;\n\n    wide_type<T>\
    \ operator()(const Point<T>& point) const {\n        const wide_type<T> value\
    \ = use_x\n            ? wide_type<T>(point.x)\n            : wide_type<T>(point.y);\n\
    \        return negate ? -value : value;\n    }\n};\n\ntemplate <Coordinate T>\n\
    AxisProjection<T> axis_projection(const ParametricObject<T>& object) {\n    using\
    \ W = wide_type<T>;\n    const W direction_x = W(object.through.x) - W(object.origin.x);\n\
    \    const W direction_y = W(object.through.y) - W(object.origin.y);\n    const\
    \ bool use_x =\n        predicate_detail::absolute(direction_x) >=\n        predicate_detail::absolute(direction_y);\n\
    \    const W component = use_x ? direction_x : direction_y;\n    assert(component\
    \ != W(0));\n    return AxisProjection<T>{use_x, component < W(0)};\n}\n\ntemplate\
    \ <Coordinate T>\nstruct ParameterInterval {\n    bool has_lower;\n    bool has_upper;\n\
    \    wide_type<T> lower;\n    wide_type<T> upper;\n};\n\ntemplate <Coordinate\
    \ T>\nParameterInterval<T> parameter_interval(\n    const ParametricObject<T>&\
    \ object,\n    const AxisProjection<T>& projection\n) {\n    using W = wide_type<T>;\n\
    \    const W origin = projection(object.origin);\n    const W through = projection(object.through);\n\
    \    if (object.domain == Domain::Line) {\n        return ParameterInterval<T>{false,\
    \ false, W(0), W(0)};\n    }\n    if (object.domain == Domain::Segment) {\n  \
    \      return ParameterInterval<T>{\n            true,\n            true,\n  \
    \          std::min(origin, through),\n            std::max(origin, through),\n\
    \        };\n    }\n    if (origin < through) {\n        return ParameterInterval<T>{true,\
    \ false, origin, W(0)};\n    }\n    return ParameterInterval<T>{false, true, W(0),\
    \ origin};\n}\n\ntemplate <Coordinate T>\nParameterInterval<T> intersect_intervals(\n\
    \    ParameterInterval<T> first,\n    const ParameterInterval<T>& second\n) {\n\
    \    if (\n        second.has_lower &&\n        (!first.has_lower || first.lower\
    \ < second.lower)\n    ) {\n        first.has_lower = true;\n        first.lower\
    \ = second.lower;\n    }\n    if (\n        second.has_upper &&\n        (!first.has_upper\
    \ || second.upper < first.upper)\n    ) {\n        first.has_upper = true;\n \
    \       first.upper = second.upper;\n    }\n    return first;\n}\n\ntemplate <Coordinate\
    \ T>\nPoint<long double> point_at_projection(\n    const ParametricObject<T>&\
    \ object,\n    const AxisProjection<T>& projection,\n    long double target\n\
    ) {\n    const long double origin =\n        static_cast<long double>(projection(object.origin));\n\
    \    const long double through =\n        static_cast<long double>(projection(object.through));\n\
    \    const long double ratio = (target - origin) / (through - origin);\n    const\
    \ Point<long double> point(object.origin);\n    const Point<long double> direction\
    \ =\n        Point<long double>(object.through) - point;\n    return point + direction\
    \ * ratio;\n}\n\ntemplate <Coordinate T>\nLinearIntersection collinear_intersection(\n\
    \    const ParametricObject<T>& first,\n    const ParametricObject<T>& second,\n\
    \    long double eps\n) {\n    using W = wide_type<T>;\n    const AxisProjection<T>\
    \ projection = axis_projection(first);\n    const ParameterInterval<T> first_interval\
    \ =\n        parameter_interval(first, projection);\n    const ParameterInterval<T>\
    \ second_interval =\n        parameter_interval(second, projection);\n    const\
    \ ParameterInterval<T> common =\n        intersect_intervals(first_interval, second_interval);\n\
    \n    W scale = predicate_detail::absolute(\n        projection(first.through)\
    \ - projection(first.origin)\n    );\n    scale = std::max(\n        scale,\n\
    \        predicate_detail::absolute(\n            projection(second.through) -\
    \ projection(second.origin)\n        )\n    );\n\n    if (common.has_lower &&\
    \ common.has_upper) {\n        const int order = predicate_detail::scaled_sign<ExactCoordinate<T>>(\n\
    \            common.lower - common.upper,\n            scale,\n            eps\n\
    \        );\n        if (order > 0) return make_empty();\n        if (order ==\
    \ 0) {\n            const long double coordinate =\n                (\n      \
    \              static_cast<long double>(common.lower) +\n                    static_cast<long\
    \ double>(common.upper)\n                ) / 2.0L;\n            return make_point(\n\
    \                point_at_projection(first, projection, coordinate)\n        \
    \    );\n        }\n        return make_object(\n            LinearIntersectionKind::Segment,\n\
    \            point_at_projection(\n                first,\n                projection,\n\
    \                static_cast<long double>(common.lower)\n            ),\n    \
    \        point_at_projection(\n                first,\n                projection,\n\
    \                static_cast<long double>(common.upper)\n            )\n     \
    \   );\n    }\n\n    const Point<long double> direction =\n        Point<long\
    \ double>(first.through) -\n        Point<long double>(first.origin);\n    if\
    \ (common.has_lower) {\n        const Point<long double> origin = point_at_projection(\n\
    \            first,\n            projection,\n            static_cast<long double>(common.lower)\n\
    \        );\n        return make_object(\n            LinearIntersectionKind::Ray,\n\
    \            origin,\n            origin + direction\n        );\n    }\n    if\
    \ (common.has_upper) {\n        const Point<long double> origin = point_at_projection(\n\
    \            first,\n            projection,\n            static_cast<long double>(common.upper)\n\
    \        );\n        return make_object(\n            LinearIntersectionKind::Ray,\n\
    \            origin,\n            origin - direction\n        );\n    }\n    return\
    \ make_object(\n        LinearIntersectionKind::Line,\n        first.origin,\n\
    \        first.through\n    );\n}\n\ntemplate <Coordinate T>\nLinearIntersection\
    \ intersect(\n    const ParametricObject<T>& first,\n    const ParametricObject<T>&\
    \ second,\n    long double eps\n) {\n    const bool first_degenerate = first.origin\
    \ == first.through;\n    const bool second_degenerate = second.origin == second.through;\n\
    \    if (first_degenerate) {\n        assert(first.domain == Domain::Segment);\n\
    \        if (contains(second, first.origin, eps)) {\n            return make_point(first.origin);\n\
    \        }\n        return make_empty();\n    }\n    if (second_degenerate) {\n\
    \        assert(second.domain == Domain::Segment);\n        if (contains(first,\
    \ second.origin, eps)) {\n            return make_point(second.origin);\n    \
    \    }\n        return make_empty();\n    }\n\n    const linear_parameter_detail::Parameters<T>\
    \ values =\n        linear_parameter_detail::parameters(\n        first.origin,\n\
    \        first.through,\n        second.origin,\n        second.through\n    );\n\
    \    if (linear_parameter_detail::denominator_sign(values, eps) != 0) {\n    \
    \    if (\n            !accepts_parameter<T>(\n                first.domain,\n\
    \                values.first_numerator,\n                values.denominator,\n\
    \                eps\n            ) ||\n            !accepts_parameter<T>(\n \
    \               second.domain,\n                values.second_numerator,\n   \
    \             values.denominator,\n                eps\n            )\n      \
    \  ) {\n            return make_empty();\n        }\n        return make_point(\n\
    \            point_at_ratio(\n                first,\n                values.first_numerator,\n\
    \                values.denominator\n            )\n        );\n    }\n    if\
    \ (\n        orientation(\n            first.origin,\n            first.through,\n\
    \            second.origin,\n            eps\n        ) != 0\n    ) {\n      \
    \  return make_empty();\n    }\n    return collinear_intersection(first, second,\
    \ eps);\n}\n\n}  // namespace linear_intersection_detail\n\ntemplate <Coordinate\
    \ T>\nLinearIntersection linear_intersection(\n    const Line<T>& first,\n   \
    \ const Line<T>& second,\n    long double eps = 1e-12L\n) {\n    return linear_intersection_detail::intersect(\n\
    \        linear_intersection_detail::parametric_object(first),\n        linear_intersection_detail::parametric_object(second),\n\
    \        eps\n    );\n}\n\ntemplate <Coordinate T>\nLinearIntersection linear_intersection(\n\
    \    const Line<T>& line,\n    const Segment<T>& segment,\n    long double eps\
    \ = 1e-12L\n) {\n    return linear_intersection_detail::intersect(\n        linear_intersection_detail::parametric_object(line),\n\
    \        linear_intersection_detail::parametric_object(segment),\n        eps\n\
    \    );\n}\n\ntemplate <Coordinate T>\nLinearIntersection linear_intersection(\n\
    \    const Segment<T>& segment,\n    const Line<T>& line,\n    long double eps\
    \ = 1e-12L\n) {\n    return linear_intersection_detail::intersect(\n        linear_intersection_detail::parametric_object(segment),\n\
    \        linear_intersection_detail::parametric_object(line),\n        eps\n \
    \   );\n}\n\ntemplate <Coordinate T>\nLinearIntersection linear_intersection(\n\
    \    const Segment<T>& first,\n    const Segment<T>& second,\n    long double\
    \ eps = 1e-12L\n) {\n    return linear_intersection_detail::intersect(\n     \
    \   linear_intersection_detail::parametric_object(first),\n        linear_intersection_detail::parametric_object(second),\n\
    \        eps\n    );\n}\n\ntemplate <Coordinate T>\nLinearIntersection linear_intersection(\n\
    \    const Ray<T>& ray,\n    const Line<T>& line,\n    long double eps = 1e-12L\n\
    ) {\n    return linear_intersection_detail::intersect(\n        linear_intersection_detail::parametric_object(ray),\n\
    \        linear_intersection_detail::parametric_object(line),\n        eps\n \
    \   );\n}\n\ntemplate <Coordinate T>\nLinearIntersection linear_intersection(\n\
    \    const Line<T>& line,\n    const Ray<T>& ray,\n    long double eps = 1e-12L\n\
    ) {\n    return linear_intersection_detail::intersect(\n        linear_intersection_detail::parametric_object(line),\n\
    \        linear_intersection_detail::parametric_object(ray),\n        eps\n  \
    \  );\n}\n\ntemplate <Coordinate T>\nLinearIntersection linear_intersection(\n\
    \    const Ray<T>& ray,\n    const Segment<T>& segment,\n    long double eps =\
    \ 1e-12L\n) {\n    return linear_intersection_detail::intersect(\n        linear_intersection_detail::parametric_object(ray),\n\
    \        linear_intersection_detail::parametric_object(segment),\n        eps\n\
    \    );\n}\n\ntemplate <Coordinate T>\nLinearIntersection linear_intersection(\n\
    \    const Segment<T>& segment,\n    const Ray<T>& ray,\n    long double eps =\
    \ 1e-12L\n) {\n    return linear_intersection_detail::intersect(\n        linear_intersection_detail::parametric_object(segment),\n\
    \        linear_intersection_detail::parametric_object(ray),\n        eps\n  \
    \  );\n}\n\ntemplate <Coordinate T>\nLinearIntersection linear_intersection(\n\
    \    const Ray<T>& first,\n    const Ray<T>& second,\n    long double eps = 1e-12L\n\
    ) {\n    return linear_intersection_detail::intersect(\n        linear_intersection_detail::parametric_object(first),\n\
    \        linear_intersection_detail::parametric_object(second),\n        eps\n\
    \    );\n}\n\nnamespace closest_points_detail {\n\ninline ClosestPoints reversed(const\
    \ ClosestPoints& result) {\n    return ClosestPoints{result.second, result.first};\n\
    }\n\ninline bool point_less(\n    const Point<long double>& first,\n    const\
    \ Point<long double>& second\n) {\n    if (first.x != second.x) return first.x\
    \ < second.x;\n    return first.y < second.y;\n}\n\ninline ClosestPoints common_point(const\
    \ LinearIntersection& intersection) {\n    assert(intersection.kind != LinearIntersectionKind::Empty);\n\
    \    Point<long double> point = intersection.first;\n    if (intersection.kind\
    \ == LinearIntersectionKind::Segment) {\n        if (point_less(intersection.second,\
    \ point)) {\n            point = intersection.second;\n        }\n    } else if\
    \ (intersection.kind == LinearIntersectionKind::Line) {\n        const Line<long\
    \ double> line{\n            intersection.first,\n            intersection.second\n\
    \        };\n        point = projection(line, Point<long double>(0, 0));\n   \
    \ }\n    return ClosestPoints{point, point};\n}\n\ninline long double separation2(const\
    \ ClosestPoints& result) {\n    return distance2(result.first, result.second);\n\
    }\n\ninline bool canonical_less(\n    const ClosestPoints& first,\n    const ClosestPoints&\
    \ second\n) {\n    Point<long double> first_start = first.first;\n    Point<long\
    \ double> first_finish = first.second;\n    if (point_less(first_finish, first_start))\
    \ {\n        std::swap(first_start, first_finish);\n    }\n    Point<long double>\
    \ second_start = second.first;\n    Point<long double> second_finish = second.second;\n\
    \    if (point_less(second_finish, second_start)) {\n        std::swap(second_start,\
    \ second_finish);\n    }\n    if (point_less(first_start, second_start)) return\
    \ true;\n    if (point_less(second_start, first_start)) return false;\n    return\
    \ point_less(first_finish, second_finish);\n}\n\ninline void consider(ClosestPoints&\
    \ best, const ClosestPoints& candidate) {\n    const long double best_distance\
    \ = separation2(best);\n    const long double candidate_distance = separation2(candidate);\n\
    \    if (\n        candidate_distance < best_distance ||\n        (\n        \
    \    candidate_distance == best_distance &&\n            canonical_less(candidate,\
    \ best)\n        )\n    ) {\n        best = candidate;\n    }\n}\n\n}  // namespace\
    \ closest_points_detail\n\ntemplate <Coordinate T>\nClosestPoints closest_points(\n\
    \    const Point<T>& first,\n    const Point<T>& second\n) {\n    return ClosestPoints{\n\
    \        Point<long double>(first),\n        Point<long double>(second),\n   \
    \ };\n}\n\ntemplate <Coordinate T>\nClosestPoints closest_points(\n    const Line<T>&\
    \ line,\n    const Point<T>& point\n) {\n    return ClosestPoints{\n        projection(line,\
    \ point),\n        Point<long double>(point),\n    };\n}\n\ntemplate <Coordinate\
    \ T>\nClosestPoints closest_points(\n    const Point<T>& point,\n    const Line<T>&\
    \ line\n) {\n    return closest_points_detail::reversed(closest_points(line, point));\n\
    }\n\ntemplate <Coordinate T>\nClosestPoints closest_points(\n    const Segment<T>&\
    \ segment,\n    const Point<T>& point\n) {\n    return ClosestPoints{\n      \
    \  projection(segment, point),\n        Point<long double>(point),\n    };\n}\n\
    \ntemplate <Coordinate T>\nClosestPoints closest_points(\n    const Point<T>&\
    \ point,\n    const Segment<T>& segment\n) {\n    return closest_points_detail::reversed(closest_points(segment,\
    \ point));\n}\n\ntemplate <Coordinate T>\nClosestPoints closest_points(\n    const\
    \ Ray<T>& ray,\n    const Point<T>& point\n) {\n    return ClosestPoints{\n  \
    \      projection(ray, point),\n        Point<long double>(point),\n    };\n}\n\
    \ntemplate <Coordinate T>\nClosestPoints closest_points(\n    const Point<T>&\
    \ point,\n    const Ray<T>& ray\n) {\n    return closest_points_detail::reversed(closest_points(ray,\
    \ point));\n}\n\ntemplate <Coordinate T>\nClosestPoints closest_points(\n    const\
    \ Line<T>& first,\n    const Line<T>& second,\n    long double eps = 1e-12L\n\
    ) {\n    const LinearIntersection intersection =\n        linear_intersection(first,\
    \ second, eps);\n    if (intersection.kind != LinearIntersectionKind::Empty) {\n\
    \        return closest_points_detail::common_point(intersection);\n    }\n  \
    \  ClosestPoints result = closest_points(first, second.a);\n    closest_points_detail::consider(\n\
    \        result,\n        closest_points(first.a, second)\n    );\n    return\
    \ result;\n}\n\ntemplate <Coordinate T>\nClosestPoints closest_points(\n    const\
    \ Line<T>& line,\n    const Segment<T>& segment,\n    long double eps = 1e-12L\n\
    ) {\n    const LinearIntersection intersection =\n        linear_intersection(line,\
    \ segment, eps);\n    if (intersection.kind != LinearIntersectionKind::Empty)\
    \ {\n        return closest_points_detail::common_point(intersection);\n    }\n\
    \    ClosestPoints result = closest_points(line, segment.a);\n    closest_points_detail::consider(\n\
    \        result,\n        closest_points(line, segment.b)\n    );\n    return\
    \ result;\n}\n\ntemplate <Coordinate T>\nClosestPoints closest_points(\n    const\
    \ Segment<T>& segment,\n    const Line<T>& line,\n    long double eps = 1e-12L\n\
    ) {\n    return closest_points_detail::reversed(\n        closest_points(line,\
    \ segment, eps)\n    );\n}\n\ntemplate <Coordinate T>\nClosestPoints closest_points(\n\
    \    const Segment<T>& first,\n    const Segment<T>& second,\n    long double\
    \ eps = 1e-12L\n) {\n    const LinearIntersection intersection =\n        linear_intersection(first,\
    \ second, eps);\n    if (intersection.kind != LinearIntersectionKind::Empty) {\n\
    \        return closest_points_detail::common_point(intersection);\n    }\n  \
    \  ClosestPoints result = closest_points(first, second.a);\n    closest_points_detail::consider(\n\
    \        result,\n        closest_points(first, second.b)\n    );\n    closest_points_detail::consider(\n\
    \        result,\n        closest_points(first.a, second)\n    );\n    closest_points_detail::consider(\n\
    \        result,\n        closest_points(first.b, second)\n    );\n    return\
    \ result;\n}\n\ntemplate <Coordinate T>\nClosestPoints closest_points(\n    const\
    \ Line<T>& line,\n    const Ray<T>& ray,\n    long double eps = 1e-12L\n) {\n\
    \    const LinearIntersection intersection =\n        linear_intersection(line,\
    \ ray, eps);\n    if (intersection.kind != LinearIntersectionKind::Empty) {\n\
    \        return closest_points_detail::common_point(intersection);\n    }\n  \
    \  return closest_points(line, ray.origin);\n}\n\ntemplate <Coordinate T>\nClosestPoints\
    \ closest_points(\n    const Ray<T>& ray,\n    const Line<T>& line,\n    long\
    \ double eps = 1e-12L\n) {\n    return closest_points_detail::reversed(closest_points(line,\
    \ ray, eps));\n}\n\ntemplate <Coordinate T>\nClosestPoints closest_points(\n \
    \   const Ray<T>& ray,\n    const Segment<T>& segment,\n    long double eps =\
    \ 1e-12L\n) {\n    const LinearIntersection intersection =\n        linear_intersection(ray,\
    \ segment, eps);\n    if (intersection.kind != LinearIntersectionKind::Empty)\
    \ {\n        return closest_points_detail::common_point(intersection);\n    }\n\
    \    ClosestPoints result = closest_points(ray, segment.a);\n    closest_points_detail::consider(\n\
    \        result,\n        closest_points(ray, segment.b)\n    );\n    closest_points_detail::consider(\n\
    \        result,\n        closest_points(ray.origin, segment)\n    );\n    return\
    \ result;\n}\n\ntemplate <Coordinate T>\nClosestPoints closest_points(\n    const\
    \ Segment<T>& segment,\n    const Ray<T>& ray,\n    long double eps = 1e-12L\n\
    ) {\n    return closest_points_detail::reversed(\n        closest_points(ray,\
    \ segment, eps)\n    );\n}\n\ntemplate <Coordinate T>\nClosestPoints closest_points(\n\
    \    const Ray<T>& first,\n    const Ray<T>& second,\n    long double eps = 1e-12L\n\
    ) {\n    const LinearIntersection intersection =\n        linear_intersection(first,\
    \ second, eps);\n    if (intersection.kind != LinearIntersectionKind::Empty) {\n\
    \        return closest_points_detail::common_point(intersection);\n    }\n  \
    \  ClosestPoints result = closest_points(first, second.origin);\n    closest_points_detail::consider(\n\
    \        result,\n        closest_points(first.origin, second)\n    );\n    return\
    \ result;\n}\n\ntemplate <Coordinate T>\nlong double distance(const Line<T>& line,\
    \ const Point<T>& point) {\n    const ClosestPoints result = closest_points(line,\
    \ point);\n    return geometry::distance(result.first, result.second);\n}\n\n\
    template <Coordinate T>\nlong double distance(const Point<T>& point, const Line<T>&\
    \ line) {\n    return distance(line, point);\n}\n\ntemplate <Coordinate T>\nlong\
    \ double distance(const Segment<T>& segment, const Point<T>& point) {\n    const\
    \ ClosestPoints result = closest_points(segment, point);\n    return geometry::distance(result.first,\
    \ result.second);\n}\n\ntemplate <Coordinate T>\nlong double distance(const Point<T>&\
    \ point, const Segment<T>& segment) {\n    return distance(segment, point);\n\
    }\n\ntemplate <Coordinate T>\nlong double distance(const Ray<T>& ray, const Point<T>&\
    \ point) {\n    const ClosestPoints result = closest_points(ray, point);\n   \
    \ return geometry::distance(result.first, result.second);\n}\n\ntemplate <Coordinate\
    \ T>\nlong double distance(const Point<T>& point, const Ray<T>& ray) {\n    return\
    \ distance(ray, point);\n}\n\ntemplate <Coordinate T>\nlong double distance(const\
    \ Line<T>& first, const Line<T>& second) {\n    const ClosestPoints result = closest_points(first,\
    \ second);\n    return geometry::distance(result.first, result.second);\n}\n\n\
    template <Coordinate T>\nlong double distance(const Line<T>& line, const Segment<T>&\
    \ segment) {\n    const ClosestPoints result = closest_points(line, segment);\n\
    \    return geometry::distance(result.first, result.second);\n}\n\ntemplate <Coordinate\
    \ T>\nlong double distance(const Segment<T>& segment, const Line<T>& line) {\n\
    \    return distance(line, segment);\n}\n\ntemplate <Coordinate T>\nlong double\
    \ distance(const Segment<T>& first, const Segment<T>& second) {\n    const ClosestPoints\
    \ result = closest_points(first, second);\n    return geometry::distance(result.first,\
    \ result.second);\n}\n\ntemplate <Coordinate T>\nlong double distance(const Line<T>&\
    \ line, const Ray<T>& ray) {\n    const ClosestPoints result = closest_points(line,\
    \ ray);\n    return geometry::distance(result.first, result.second);\n}\n\ntemplate\
    \ <Coordinate T>\nlong double distance(const Ray<T>& ray, const Line<T>& line)\
    \ {\n    return distance(line, ray);\n}\n\ntemplate <Coordinate T>\nlong double\
    \ distance(const Ray<T>& ray, const Segment<T>& segment) {\n    const ClosestPoints\
    \ result = closest_points(ray, segment);\n    return geometry::distance(result.first,\
    \ result.second);\n}\n\ntemplate <Coordinate T>\nlong double distance(const Segment<T>&\
    \ segment, const Ray<T>& ray) {\n    return distance(ray, segment);\n}\n\ntemplate\
    \ <Coordinate T>\nlong double distance(const Ray<T>& first, const Ray<T>& second)\
    \ {\n    const ClosestPoints result = closest_points(first, second);\n    return\
    \ geometry::distance(result.first, result.second);\n}\n\n}  // namespace geometry\n\
    }  // namespace m1une\n\n\n#line 15 \"geometry/circle.hpp\"\n\nnamespace m1une\
    \ {\nnamespace geometry {\n\ntemplate <Coordinate T>\nstruct Circle {\n    Point<T>\
    \ center;\n    T radius;\n    bool filled = true;\n};\n\nenum class PointInCircle\
    \ {\n    Outside = 0,\n    Boundary = 1,\n    Inside = 2,\n};\n\nenum class CircleRelation\
    \ {\n    Separate,\n    ExternallyTangent,\n    Intersecting,\n    InternallyTangent,\n\
    \    Contained,\n    Coincident,\n};\n\nenum class AngularCoverageKind {\n   \
    \ Empty,\n    Point,\n    Arc,\n    Full,\n};\n\nstruct AngularCoverage {\n  \
    \  AngularCoverageKind kind = AngularCoverageKind::Empty;\n    long double begin\
    \ = 0.0L;\n    long double end = 0.0L;\n};\n\nstruct CircleContact {\n    Point<long\
    \ double> point;\n    long double first_argument = 0.0L;\n    long double second_argument\
    \ = 0.0L;\n};\n\nenum class CircleContactKind {\n    Empty,\n    Point,\n    TwoPoints,\n\
    \    Coincident,\n};\n\nstruct CircleCircleIntersection {\n    CircleRelation\
    \ relation = CircleRelation::Separate;\n    CircleContactKind contact_kind = CircleContactKind::Empty;\n\
    \    std::array<CircleContact, 2> contacts;\n    AngularCoverage first_inside_second;\n\
    \    AngularCoverage second_inside_first;\n\n    constexpr int contact_count()\
    \ const noexcept {\n        if (contact_kind == CircleContactKind::Point) return\
    \ 1;\n        if (contact_kind == CircleContactKind::TwoPoints) return 2;\n  \
    \      return 0;\n    }\n};\n\nstruct CircleLinearContact {\n    Point<long double>\
    \ point;\n    long double circle_argument = 0.0L;\n    long double linear_parameter\
    \ = 0.0L;\n};\n\nstruct CircleLinearIntersection {\n    int contact_count = 0;\n\
    \    std::array<CircleLinearContact, 2> contacts;\n};\n\nnamespace circle_detail\
    \ {\n\ninline int compare(long double first, long double second, long double eps)\
    \ {\n    if (first < second - eps) return -1;\n    if (first > second + eps) return\
    \ 1;\n    return 0;\n}\n\ninline bool close(\n    const Point<long double>& first,\n\
    \    const Point<long double>& second,\n    long double eps\n) {\n    return geometry::distance(first,\
    \ second) <= eps;\n}\n\ninline void push_unique(\n    std::vector<Point<long double>>&\
    \ points,\n    const Point<long double>& point,\n    long double eps\n) {\n  \
    \  for (const Point<long double>& existing : points) {\n        if (close(existing,\
    \ point, eps)) return;\n    }\n    points.push_back(point);\n}\n\ninline bool\
    \ same_line(\n    const Line<long double>& first,\n    const Line<long double>&\
    \ second,\n    long double eps\n) {\n    Point<long double> first_direction =\
    \ first.b - first.a;\n    Point<long double> second_direction = second.b - second.a;\n\
    \    if (std::fabs(cross(first_direction, second_direction)) > eps) {\n      \
    \  return false;\n    }\n    return std::fabs(cross(first_direction, second.a\
    \ - first.a)) <= eps;\n}\n\ninline Line<long double> tangent_line(\n    const\
    \ Point<long double>& contact,\n    Point<long double> normal,\n    long double\
    \ eps\n) {\n    Point<long double> direction(-normal.y, normal.x);\n    if (\n\
    \        direction.x < -eps ||\n        (std::fabs(direction.x) <= eps && direction.y\
    \ < 0)\n    ) {\n        direction = -direction;\n    }\n    return Line<long\
    \ double>{contact, contact + direction};\n}\n\ninline long double circular_segment_angle_term(\n\
    \    long double angle,\n    long double sine,\n    long double cosine\n) {\n\
    \    if (angle >= 0.01L) return angle - sine * cosine;\n    const long double\
    \ squared = angle * angle;\n    return angle * squared * (\n        2.0L / 3.0L\
    \ +\n        squared * (\n            -2.0L / 15.0L +\n            squared * (4.0L\
    \ / 315.0L - squared * 2.0L / 2835.0L)\n        )\n    );\n}\n\ninline long double\
    \ segment_disk_signed_area(\n    const Point<long double>& first,\n    const Point<long\
    \ double>& second,\n    long double radius,\n    long double eps\n) {\n    const\
    \ Point<long double> direction = second - first;\n    const long double quadratic\
    \ = dot(direction, direction);\n    if (quadratic == 0.0L || radius == 0.0L) return\
    \ 0.0L;\n\n    std::vector<long double> cuts = {0.0L, 1.0L};\n    const long double\
    \ linear = 2.0L * dot(first, direction);\n    const long double constant = dot(first,\
    \ first) - radius * radius;\n    const long double discriminant =\n        linear\
    \ * linear - 4.0L * quadratic * constant;\n    const long double tolerance = eps\
    \ * std::max({\n        1.0L,\n        std::fabs(linear * linear),\n        std::fabs(4.0L\
    \ * quadratic * constant)\n    });\n    if (discriminant >= -tolerance) {\n  \
    \      const long double root = std::sqrt(std::max(0.0L, discriminant));\n   \
    \     const long double first_ratio =\n            (-linear - root) / (2.0L *\
    \ quadratic);\n        const long double second_ratio =\n            (-linear\
    \ + root) / (2.0L * quadratic);\n        if (eps < first_ratio && first_ratio\
    \ < 1.0L - eps) {\n            cuts.push_back(first_ratio);\n        }\n     \
    \   if (eps < second_ratio && second_ratio < 1.0L - eps) {\n            cuts.push_back(second_ratio);\n\
    \        }\n    }\n    std::sort(cuts.begin(), cuts.end());\n    cuts.erase(\n\
    \        std::unique(\n            cuts.begin(),\n            cuts.end(),\n  \
    \          [eps](long double left, long double right) {\n                return\
    \ std::fabs(left - right) <= eps;\n            }\n        ),\n        cuts.end()\n\
    \    );\n\n    long double result = 0.0L;\n    for (std::size_t index = 1; index\
    \ < cuts.size(); ++index) {\n        const long double left = cuts[index - 1];\n\
    \        const long double right = cuts[index];\n        const Point<long double>\
    \ a = first + direction * left;\n        const Point<long double> b = first +\
    \ direction * right;\n        const Point<long double> middle =\n            first\
    \ + direction * ((left + right) / 2.0L);\n        if (norm(middle) <= radius +\
    \ eps) {\n            result += cross(a, b) / 2.0L;\n        } else {\n      \
    \      result +=\n                radius * radius * std::atan2(cross(a, b), dot(a,\
    \ b)) /\n                2.0L;\n        }\n    }\n    return result;\n}\n\n} \
    \ // namespace circle_detail\n\ntemplate <Coordinate T>\nconstexpr Point<long\
    \ double> centroid(const Circle<T>& circle) {\n    assert(circle.radius >= 0);\n\
    \    return Point<long double>(circle.center);\n}\n\ntemplate <Coordinate T>\n\
    constexpr long double circle_circumference(const Circle<T>& circle) {\n    assert(circle.radius\
    \ >= 0);\n    return\n        2.0L * std::numbers::pi_v<long double> *\n     \
    \   static_cast<long double>(circle.radius);\n}\n\ntemplate <Coordinate T>\nconstexpr\
    \ long double circle_area(const Circle<T>& circle) {\n    assert(circle.radius\
    \ >= 0);\n    const long double radius = static_cast<long double>(circle.radius);\n\
    \    return std::numbers::pi_v<long double> * radius * radius;\n}\n\ninline long\
    \ double normalize_circle_argument(long double argument) {\n    const long double\
    \ full = 2.0L * std::numbers::pi_v<long double>;\n    argument = std::fmod(argument,\
    \ full);\n    if (argument < 0.0L) argument += full;\n    if (argument == full)\
    \ argument = 0.0L;\n    return argument;\n}\n\ntemplate <Coordinate T>\nPoint<long\
    \ double> circle_point_at(\n    const Circle<T>& circle,\n    long double argument\n\
    ) {\n    assert(circle.radius >= 0);\n    const long double radius = static_cast<long\
    \ double>(circle.radius);\n    return Point<long double>(circle.center) + Point<long\
    \ double>(\n        radius * std::cos(argument),\n        radius * std::sin(argument)\n\
    \    );\n}\n\ninline long double angular_measure(const AngularCoverage& coverage)\
    \ {\n    if (\n        coverage.kind == AngularCoverageKind::Empty ||\n      \
    \  coverage.kind == AngularCoverageKind::Point\n    ) {\n        return 0.0L;\n\
    \    }\n    if (coverage.kind == AngularCoverageKind::Full) {\n        return\
    \ 2.0L * std::numbers::pi_v<long double>;\n    }\n    assert(coverage.kind ==\
    \ AngularCoverageKind::Arc);\n    assert(coverage.begin <= coverage.end);\n  \
    \  return coverage.end - coverage.begin;\n}\n\ntemplate <Coordinate T>\nlong double\
    \ circle_arc_length(\n    const Circle<T>& circle,\n    const AngularCoverage&\
    \ coverage\n) {\n    assert(circle.radius >= 0);\n    return static_cast<long\
    \ double>(circle.radius) * angular_measure(coverage);\n}\n\ntemplate <Coordinate\
    \ C, Coordinate P>\nPointInCircle point_in_circle(\n    const Circle<C>& circle,\n\
    \    const Point<P>& point,\n    long double eps = 1e-12L\n) {\n    assert(circle.radius\
    \ >= 0);\n    assert(eps >= 0.0L);\n    if constexpr (ExactCoordinate<C> && ExactCoordinate<P>)\
    \ {\n        using W = std::common_type_t<wide_type<C>, wide_type<P>>;\n     \
    \   const W dx = W(point.x) - W(circle.center.x);\n        const W dy = W(point.y)\
    \ - W(circle.center.y);\n        const W radius = W(circle.radius);\n        const\
    \ W squared_distance = dx * dx + dy * dy;\n        const W squared_radius = radius\
    \ * radius;\n        if (squared_distance < squared_radius) return PointInCircle::Inside;\n\
    \        if (squared_distance > squared_radius) return PointInCircle::Outside;\n\
    \        return PointInCircle::Boundary;\n    } else {\n        const int relation\
    \ = circle_detail::compare(\n            geometry::distance(\n               \
    \ Point<long double>(circle.center),\n                Point<long double>(point)\n\
    \            ),\n            static_cast<long double>(circle.radius),\n      \
    \      eps\n        );\n        if (relation < 0) return PointInCircle::Inside;\n\
    \        if (relation > 0) return PointInCircle::Outside;\n        return PointInCircle::Boundary;\n\
    \    }\n}\n\ntemplate <Coordinate C, Coordinate P>\nbool contains(\n    const\
    \ Circle<C>& circle,\n    const Point<P>& point,\n    long double eps = 1e-12L\n\
    ) {\n    const PointInCircle relation = point_in_circle(circle, point, eps);\n\
    \    return circle.filled\n        ? relation != PointInCircle::Outside\n    \
    \    : relation == PointInCircle::Boundary;\n}\n\ntemplate <Coordinate C, Coordinate\
    \ P>\nbool on_circle(\n    const Circle<C>& circle,\n    const Point<P>& point,\n\
    \    long double eps = 1e-12L\n) {\n    assert(circle.radius >= 0);\n    assert(eps\
    \ >= 0.0L);\n    if constexpr (ExactCoordinate<C> && ExactCoordinate<P>) {\n \
    \       using W = std::common_type_t<wide_type<C>, wide_type<P>>;\n        const\
    \ W dx = W(point.x) - W(circle.center.x);\n        const W dy = W(point.y) - W(circle.center.y);\n\
    \        const W radius = W(circle.radius);\n        return dx * dx + dy * dy\
    \ == radius * radius;\n    } else {\n        return circle_detail::compare(\n\
    \            geometry::distance(\n                Point<long double>(circle.center),\n\
    \                Point<long double>(point)\n            ),\n            static_cast<long\
    \ double>(circle.radius),\n            eps\n        ) == 0;\n    }\n}\n\ntemplate\
    \ <Coordinate C, Coordinate P>\nlong double circle_argument(\n    const Circle<C>&\
    \ circle,\n    const Point<P>& point\n) {\n    assert(circle.radius >= 0);\n \
    \   return normalize_circle_argument(std::atan2(\n        static_cast<long double>(point.y)\
    \ -\n            static_cast<long double>(circle.center.y),\n        static_cast<long\
    \ double>(point.x) -\n            static_cast<long double>(circle.center.x)\n\
    \    ));\n}\n\ntemplate <Coordinate C, Coordinate P>\nbool intersects(\n    const\
    \ Circle<C>& circle,\n    const Point<P>& point,\n    long double eps = 1e-12L\n\
    ) {\n    return contains(circle, point, eps);\n}\n\ntemplate <Coordinate P, Coordinate\
    \ C>\nbool intersects(\n    const Point<P>& point,\n    const Circle<C>& circle,\n\
    \    long double eps = 1e-12L\n) {\n    return intersects(circle, point, eps);\n\
    }\n\ntemplate <Coordinate A, Coordinate B>\nCircle<long double> circle_from_diameter(\n\
    \    const Point<A>& first,\n    const Point<B>& second\n) {\n    Point<long double>\
    \ a(first);\n    Point<long double> b(second);\n    Point<long double> center\
    \ = (a + b) / 2.0L;\n    return Circle<long double>{center, geometry::distance(a,\
    \ b) / 2.0L};\n}\n\ntemplate <Coordinate T>\nstd::optional<Circle<long double>>\
    \ incircle(\n    const Point<T>& first,\n    const Point<T>& second,\n    const\
    \ Point<T>& third,\n    long double eps = 1e-12L\n) {\n    assert(eps >= 0.0L);\n\
    \    if (orientation(first, second, third, eps) == 0) return std::nullopt;\n\n\
    \    long double opposite_first = geometry::distance(second, third);\n    long\
    \ double opposite_second = geometry::distance(third, first);\n    long double\
    \ opposite_third = geometry::distance(first, second);\n    long double perimeter\
    \ =\n        opposite_first + opposite_second + opposite_third;\n    Point<long\
    \ double> center =\n        (Point<long double>(first) * opposite_first +\n  \
    \       Point<long double>(second) * opposite_second +\n         Point<long double>(third)\
    \ * opposite_third) /\n        perimeter;\n    long double doubled_area = std::fabs(\n\
    \        static_cast<long double>(cross(first, second, third))\n    );\n    return\
    \ Circle<long double>{center, doubled_area / perimeter};\n}\n\ntemplate <Coordinate\
    \ T>\nstd::optional<Circle<long double>> circumcircle(\n    const Point<T>& first,\n\
    \    const Point<T>& second,\n    const Point<T>& third,\n    long double eps\
    \ = 1e-12L\n) {\n    assert(eps >= 0.0L);\n    if (orientation(first, second,\
    \ third, eps) == 0) return std::nullopt;\n\n    Point<long double> origin(first);\n\
    \    Point<long double> u = Point<long double>(second) - origin;\n    Point<long\
    \ double> v = Point<long double>(third) - origin;\n    long double denominator\
    \ = 2.0L * cross(u, v);\n    long double u_norm = norm2(u);\n    long double v_norm\
    \ = norm2(v);\n    Point<long double> offset(\n        (u_norm * v.y - v_norm\
    \ * u.y) / denominator,\n        (u.x * v_norm - v.x * u_norm) / denominator\n\
    \    );\n    Point<long double> center = origin + offset;\n    return Circle<long\
    \ double>{center, norm(offset)};\n}\n\ntemplate <Coordinate A, Coordinate B>\n\
    CircleRelation circle_relation(\n    const Circle<A>& first,\n    const Circle<B>&\
    \ second,\n    long double eps = 1e-12L\n) {\n    assert(first.radius >= 0);\n\
    \    assert(second.radius >= 0);\n    assert(eps >= 0.0L);\n    if constexpr (ExactCoordinate<A>\
    \ && ExactCoordinate<B>) {\n        using W = std::common_type_t<wide_type<A>,\
    \ wide_type<B>>;\n        W dx = W(second.center.x) - W(first.center.x);\n   \
    \     W dy = W(second.center.y) - W(first.center.y);\n        W squared_distance\
    \ = dx * dx + dy * dy;\n        W first_radius = W(first.radius);\n        W second_radius\
    \ = W(second.radius);\n        W sum = first_radius + second_radius;\n       \
    \ W difference = first_radius - second_radius;\n        if (difference < 0) difference\
    \ = -difference;\n        if (squared_distance == 0 && difference == 0) {\n  \
    \          return CircleRelation::Coincident;\n        }\n        if (squared_distance\
    \ > sum * sum) return CircleRelation::Separate;\n        if (squared_distance\
    \ == sum * sum) {\n            return CircleRelation::ExternallyTangent;\n   \
    \     }\n        if (squared_distance < difference * difference) {\n         \
    \   return CircleRelation::Contained;\n        }\n        if (squared_distance\
    \ == difference * difference) {\n            return CircleRelation::InternallyTangent;\n\
    \        }\n        return CircleRelation::Intersecting;\n    } else {\n     \
    \   long double center_distance = geometry::distance(\n            Point<long\
    \ double>(first.center),\n            Point<long double>(second.center)\n    \
    \    );\n        long double first_radius = static_cast<long double>(first.radius);\n\
    \        long double second_radius = static_cast<long double>(second.radius);\n\
    \        long double sum = first_radius + second_radius;\n        long double\
    \ difference = std::fabs(first_radius - second_radius);\n        if (\n      \
    \      center_distance <= eps &&\n            difference <= eps\n        ) {\n\
    \            return CircleRelation::Coincident;\n        }\n        int outer\
    \ = circle_detail::compare(center_distance, sum, eps);\n        if (outer > 0)\
    \ return CircleRelation::Separate;\n        if (outer == 0) return CircleRelation::ExternallyTangent;\n\
    \        int inner = circle_detail::compare(center_distance, difference, eps);\n\
    \        if (inner < 0) return CircleRelation::Contained;\n        if (inner ==\
    \ 0) return CircleRelation::InternallyTangent;\n        return CircleRelation::Intersecting;\n\
    \    }\n}\n\ntemplate <Coordinate C, Coordinate L>\nCircleLinearIntersection circle_boundary_intersection(\n\
    \    const Circle<C>& circle,\n    const Line<L>& line,\n    long double eps =\
    \ 1e-12L\n) {\n    assert(circle.radius >= 0);\n    assert(line.a != line.b);\n\
    \    assert(eps >= 0.0L);\n\n    const Point<long double> center(circle.center);\n\
    \    const Point<long double> origin(line.a);\n    const Point<long double> direction\
    \ =\n        Point<long double>(line.b) - origin;\n    const long double squared_length\
    \ = dot(direction, direction);\n    const long double length = std::sqrt(squared_length);\n\
    \    const long double foot_parameter =\n        dot(center - origin, direction)\
    \ / squared_length;\n    const Point<long double> foot =\n        origin + direction\
    \ * foot_parameter;\n    const long double distance_to_line = geometry::distance(center,\
    \ foot);\n    const long double radius = static_cast<long double>(circle.radius);\n\
    \    const int relation =\n        circle_detail::compare(distance_to_line, radius,\
    \ eps);\n\n    CircleLinearIntersection result;\n    if (relation > 0) return\
    \ result;\n    if (relation == 0) {\n        result.contact_count = 1;\n     \
    \   result.contacts[0] = CircleLinearContact{\n            foot,\n           \
    \ circle_argument(circle, foot),\n            foot_parameter\n        };\n   \
    \     return result;\n    }\n\n    const long double offset = std::sqrt(std::max(\n\
    \        0.0L,\n        radius * radius - distance_to_line * distance_to_line\n\
    \    ));\n    const long double parameter_offset = offset / length;\n    result.contact_count\
    \ = 2;\n    for (int index = 0; index < 2; ++index) {\n        const long double\
    \ parameter = foot_parameter +\n            (index == 0 ? -parameter_offset :\
    \ parameter_offset);\n        const Point<long double> point = origin + direction\
    \ * parameter;\n        result.contacts[index] = CircleLinearContact{\n      \
    \      point,\n            circle_argument(circle, point),\n            parameter\n\
    \        };\n    }\n    return result;\n}\n\ntemplate <Coordinate L, Coordinate\
    \ C>\nCircleLinearIntersection circle_boundary_intersection(\n    const Line<L>&\
    \ line,\n    const Circle<C>& circle,\n    long double eps = 1e-12L\n) {\n   \
    \ return circle_boundary_intersection(circle, line, eps);\n}\n\ntemplate <Coordinate\
    \ C, Coordinate R>\nCircleLinearIntersection circle_boundary_intersection(\n \
    \   const Circle<C>& circle,\n    const Ray<R>& ray,\n    long double eps = 1e-12L\n\
    ) {\n    assert(ray.origin != ray.through);\n    const Line<R> line{ray.origin,\
    \ ray.through};\n    const CircleLinearIntersection line_result =\n        circle_boundary_intersection(circle,\
    \ line, eps);\n    CircleLinearIntersection result;\n    for (int index = 0; index\
    \ < line_result.contact_count; ++index) {\n        CircleLinearContact contact\
    \ = line_result.contacts[index];\n        if (contact.linear_parameter < -eps)\
    \ continue;\n        if (std::fabs(contact.linear_parameter) <= eps) {\n     \
    \       contact.linear_parameter = 0.0L;\n            contact.point = Point<long\
    \ double>(ray.origin);\n            contact.circle_argument = circle_argument(circle,\
    \ contact.point);\n        }\n        result.contacts[result.contact_count++]\
    \ = contact;\n    }\n    return result;\n}\n\ntemplate <Coordinate R, Coordinate\
    \ C>\nCircleLinearIntersection circle_boundary_intersection(\n    const Ray<R>&\
    \ ray,\n    const Circle<C>& circle,\n    long double eps = 1e-12L\n) {\n    return\
    \ circle_boundary_intersection(circle, ray, eps);\n}\n\ntemplate <Coordinate C,\
    \ Coordinate S>\nCircleLinearIntersection circle_boundary_intersection(\n    const\
    \ Circle<C>& circle,\n    const Segment<S>& segment,\n    long double eps = 1e-12L\n\
    ) {\n    assert(circle.radius >= 0);\n    assert(eps >= 0.0L);\n    CircleLinearIntersection\
    \ result;\n    if (segment.a == segment.b) {\n        if (on_circle(circle, segment.a,\
    \ eps)) {\n            const Point<long double> point(segment.a);\n          \
    \  result.contact_count = 1;\n            result.contacts[0] = CircleLinearContact{\n\
    \                point,\n                circle_argument(circle, point),\n   \
    \             0.0L\n            };\n        }\n        return result;\n    }\n\
    \n    const Line<S> line{segment.a, segment.b};\n    const CircleLinearIntersection\
    \ line_result =\n        circle_boundary_intersection(circle, line, eps);\n  \
    \  for (int index = 0; index < line_result.contact_count; ++index) {\n       \
    \ CircleLinearContact contact = line_result.contacts[index];\n        if (\n \
    \           contact.linear_parameter < -eps ||\n            contact.linear_parameter\
    \ > 1.0L + eps\n        ) {\n            continue;\n        }\n        if (std::fabs(contact.linear_parameter)\
    \ <= eps) {\n            contact.linear_parameter = 0.0L;\n            contact.point\
    \ = Point<long double>(segment.a);\n        } else if (std::fabs(contact.linear_parameter\
    \ - 1.0L) <= eps) {\n            contact.linear_parameter = 1.0L;\n          \
    \  contact.point = Point<long double>(segment.b);\n        }\n        contact.circle_argument\
    \ = circle_argument(circle, contact.point);\n        result.contacts[result.contact_count++]\
    \ = contact;\n    }\n    return result;\n}\n\ntemplate <Coordinate S, Coordinate\
    \ C>\nCircleLinearIntersection circle_boundary_intersection(\n    const Segment<S>&\
    \ segment,\n    const Circle<C>& circle,\n    long double eps = 1e-12L\n) {\n\
    \    return circle_boundary_intersection(circle, segment, eps);\n}\n\ntemplate\
    \ <Coordinate A, Coordinate B>\nCircleCircleIntersection circle_boundary_intersection(\n\
    \    const Circle<A>& first,\n    const Circle<B>& second,\n    long double eps\
    \ = 1e-12L\n) {\n    assert(first.radius >= 0);\n    assert(second.radius >= 0);\n\
    \    assert(eps >= 0.0L);\n    const long double full = 2.0L * std::numbers::pi_v<long\
    \ double>;\n    const long double first_radius = static_cast<long double>(first.radius);\n\
    \    const long double second_radius = static_cast<long double>(second.radius);\n\
    \    CircleCircleIntersection result;\n    result.relation = circle_relation(first,\
    \ second, eps);\n\n    auto point_coverage = [](long double argument) {\n    \
    \    return AngularCoverage{\n            AngularCoverageKind::Point,\n      \
    \      argument,\n            argument\n        };\n    };\n    auto full_coverage\
    \ = [full]() {\n        return AngularCoverage{AngularCoverageKind::Full, 0.0L,\
    \ full};\n    };\n\n    if (result.relation == CircleRelation::Coincident) {\n\
    \        if (first_radius == 0.0L) {\n            const Point<long double> point(first.center);\n\
    \            result.contact_kind = CircleContactKind::Point;\n            result.contacts[0]\
    \ = CircleContact{point, 0.0L, 0.0L};\n            result.first_inside_second\
    \ = point_coverage(0.0L);\n            result.second_inside_first = point_coverage(0.0L);\n\
    \        } else {\n            result.contact_kind = CircleContactKind::Coincident;\n\
    \            result.first_inside_second = full_coverage();\n            result.second_inside_first\
    \ = full_coverage();\n        }\n        return result;\n    }\n\n    if (result.relation\
    \ == CircleRelation::Separate) return result;\n    if (result.relation == CircleRelation::Contained)\
    \ {\n        if (first_radius < second_radius) {\n            result.first_inside_second\
    \ = first_radius == 0.0L\n                ? point_coverage(0.0L)\n           \
    \     : full_coverage();\n        } else {\n            result.second_inside_first\
    \ = second_radius == 0.0L\n                ? point_coverage(0.0L)\n          \
    \      : full_coverage();\n        }\n        return result;\n    }\n\n    const\
    \ Point<long double> first_center(first.center);\n    const Point<long double>\
    \ second_center(second.center);\n    const Point<long double> center_direction\
    \ = second_center - first_center;\n    const long double center_distance = norm(center_direction);\n\
    \    const Point<long double> unit = center_direction / center_distance;\n   \
    \ const long double along =\n        (first_radius * first_radius - second_radius\
    \ * second_radius +\n         center_distance * center_distance) /\n        (2.0L\
    \ * center_distance);\n    const Point<long double> base = first_center + unit\
    \ * along;\n\n    if (\n        result.relation == CircleRelation::ExternallyTangent\
    \ ||\n        result.relation == CircleRelation::InternallyTangent\n    ) {\n\
    \        const long double first_argument =\n            circle_argument(first,\
    \ base);\n        const long double second_argument =\n            circle_argument(second,\
    \ base);\n        result.contact_kind = CircleContactKind::Point;\n        result.contacts[0]\
    \ = CircleContact{\n            base,\n            first_argument,\n         \
    \   second_argument\n        };\n        result.first_inside_second = point_coverage(first_argument);\n\
    \        result.second_inside_first = point_coverage(second_argument);\n     \
    \   if (result.relation == CircleRelation::InternallyTangent) {\n            if\
    \ (first_radius < second_radius && first_radius > 0.0L) {\n                result.first_inside_second\
    \ = full_coverage();\n            } else if (\n                second_radius <\
    \ first_radius && second_radius > 0.0L\n            ) {\n                result.second_inside_first\
    \ = full_coverage();\n            }\n        }\n        return result;\n    }\n\
    \n    assert(result.relation == CircleRelation::Intersecting);\n    const long\
    \ double height = std::sqrt(std::max(\n        0.0L,\n        first_radius * first_radius\
    \ - along * along\n    ));\n    const Point<long double> perpendicular(-unit.y,\
    \ unit.x);\n    const Point<long double> first_point = base - perpendicular *\
    \ height;\n    const Point<long double> second_point = base + perpendicular *\
    \ height;\n    result.contact_kind = CircleContactKind::TwoPoints;\n    result.contacts[0]\
    \ = CircleContact{\n        first_point,\n        circle_argument(first, first_point),\n\
    \        circle_argument(second, first_point)\n    };\n    result.contacts[1]\
    \ = CircleContact{\n        second_point,\n        circle_argument(first, second_point),\n\
    \        circle_argument(second, second_point)\n    };\n\n    const long double\
    \ first_begin = result.contacts[0].first_argument;\n    long double first_end\
    \ = result.contacts[1].first_argument;\n    if (first_end <= first_begin) first_end\
    \ += full;\n    result.first_inside_second = AngularCoverage{\n        AngularCoverageKind::Arc,\n\
    \        first_begin,\n        first_end\n    };\n\n    const long double second_begin\
    \ = result.contacts[1].second_argument;\n    long double second_end = result.contacts[0].second_argument;\n\
    \    if (second_end <= second_begin) second_end += full;\n    result.second_inside_first\
    \ = AngularCoverage{\n        AngularCoverageKind::Arc,\n        second_begin,\n\
    \        second_end\n    };\n    return result;\n}\n\ntemplate <Coordinate C,\
    \ Coordinate L>\nbool intersects(\n    const Circle<C>& circle,\n    const Line<L>&\
    \ line,\n    long double eps = 1e-12L\n) {\n    if (circle.filled) {\n       \
    \ const Line<long double> converted{\n            Point<long double>(line.a),\n\
    \            Point<long double>(line.b)\n        };\n        return contains(\n\
    \            circle,\n            projection(converted, Point<long double>(circle.center)),\n\
    \            eps\n        );\n    }\n    return circle_boundary_intersection(circle,\
    \ line, eps).contact_count > 0;\n}\n\ntemplate <Coordinate C, Coordinate L>\n\
    bool intersects(\n    const Line<L>& line,\n    const Circle<C>& circle,\n   \
    \ long double eps = 1e-12L\n) {\n    return intersects(circle, line, eps);\n}\n\
    \ntemplate <Coordinate C, Coordinate R>\nbool intersects(\n    const Circle<C>&\
    \ circle,\n    const Ray<R>& ray,\n    long double eps = 1e-12L\n) {\n    if (circle.filled)\
    \ {\n        const Ray<long double> converted{\n            Point<long double>(ray.origin),\n\
    \            Point<long double>(ray.through)\n        };\n        return contains(\n\
    \            circle,\n            projection(converted, Point<long double>(circle.center)),\n\
    \            eps\n        );\n    }\n    return circle_boundary_intersection(circle,\
    \ ray, eps).contact_count > 0;\n}\n\ntemplate <Coordinate C, Coordinate R>\nbool\
    \ intersects(\n    const Ray<R>& ray,\n    const Circle<C>& circle,\n    long\
    \ double eps = 1e-12L\n) {\n    return intersects(circle, ray, eps);\n}\n\ntemplate\
    \ <Coordinate C, Coordinate S>\nbool intersects(\n    const Circle<C>& circle,\n\
    \    const Segment<S>& segment,\n    long double eps = 1e-12L\n) {\n    if (circle.filled)\
    \ {\n        const Segment<long double> converted{\n            Point<long double>(segment.a),\n\
    \            Point<long double>(segment.b)\n        };\n        return contains(\n\
    \            circle,\n            projection(converted, Point<long double>(circle.center)),\n\
    \            eps\n        );\n    }\n    return\n        circle_boundary_intersection(circle,\
    \ segment, eps).contact_count > 0;\n}\n\ntemplate <Coordinate C, Coordinate S>\n\
    bool intersects(\n    const Segment<S>& segment,\n    const Circle<C>& circle,\n\
    \    long double eps = 1e-12L\n) {\n    return intersects(circle, segment, eps);\n\
    }\n\ntemplate <Coordinate A, Coordinate B>\nbool intersects(\n    const Circle<A>&\
    \ first,\n    const Circle<B>& second,\n    long double eps = 1e-12L\n) {\n  \
    \  assert(first.radius >= 0);\n    assert(second.radius >= 0);\n    assert(eps\
    \ >= 0.0L);\n    if (first.filled && second.filled) {\n        if constexpr (ExactCoordinate<A>\
    \ && ExactCoordinate<B>) {\n            using W = std::common_type_t<wide_type<A>,\
    \ wide_type<B>>;\n            const W dx = W(second.center.x) - W(first.center.x);\n\
    \            const W dy = W(second.center.y) - W(first.center.y);\n          \
    \  const W radius = W(first.radius) + W(second.radius);\n            return dx\
    \ * dx + dy * dy <= radius * radius;\n        } else {\n            const long\
    \ double center_distance = geometry::distance(\n                Point<long double>(first.center),\n\
    \                Point<long double>(second.center)\n            );\n         \
    \   const long double radius_sum =\n                static_cast<long double>(first.radius)\
    \ +\n                static_cast<long double>(second.radius);\n            return\
    \ circle_detail::compare(\n                center_distance,\n                radius_sum,\n\
    \                eps\n            ) <= 0;\n        }\n    }\n    if (first.filled\
    \ != second.filled) {\n        const long double center_distance = geometry::distance(\n\
    \            Point<long double>(first.center),\n            Point<long double>(second.center)\n\
    \        );\n        const long double boundary_radius = first.filled\n      \
    \      ? static_cast<long double>(second.radius)\n            : static_cast<long\
    \ double>(first.radius);\n        const long double filled_radius = first.filled\n\
    \            ? static_cast<long double>(first.radius)\n            : static_cast<long\
    \ double>(second.radius);\n        return circle_detail::compare(\n          \
    \  std::fabs(center_distance - boundary_radius),\n            filled_radius,\n\
    \            eps\n        ) <= 0;\n    }\n    CircleRelation relation = circle_relation(first,\
    \ second, eps);\n    return\n        relation == CircleRelation::ExternallyTangent\
    \ ||\n        relation == CircleRelation::Intersecting ||\n        relation ==\
    \ CircleRelation::InternallyTangent ||\n        relation == CircleRelation::Coincident;\n\
    }\n\ntemplate <Coordinate R, Coordinate H, Coordinate C>\nRay<long double> reflected_ray(\n\
    \    const Ray<R>& incoming,\n    const Point<H>& hit,\n    const Circle<C>& circle,\n\
    \    long double eps = 1e-12L\n) {\n    assert(incoming.origin != incoming.through);\n\
    \    assert(eps >= 0.0L);\n    assert(static_cast<long double>(circle.radius)\
    \ > eps);\n    assert(\n        std::fabs(\n            geometry::distance(\n\
    \                Point<long double>(hit),\n                Point<long double>(circle.center)\n\
    \            ) -\n            static_cast<long double>(circle.radius)\n      \
    \  ) <= eps\n    );\n\n    Point<long double> hit_point(hit);\n    Point<long\
    \ double> normal = normalized(\n        hit_point - Point<long double>(circle.center)\n\
    \    );\n    Point<long double> incoming_direction =\n        Point<long double>(incoming.through)\
    \ -\n        Point<long double>(incoming.origin);\n    Point<long double> outgoing_direction\
    \ =\n        incoming_direction - normal * (2.0L * dot(incoming_direction, normal));\n\
    \    return Ray<long double>{hit_point, hit_point + outgoing_direction};\n}\n\n\
    template <Coordinate C, Coordinate P>\nstd::vector<Point<long double>> tangent_points(\n\
    \    const Circle<C>& circle,\n    const Point<P>& point,\n    long double eps\
    \ = 1e-12L\n) {\n    assert(circle.radius >= 0);\n    assert(eps >= 0.0L);\n \
    \   Point<long double> center(circle.center);\n    Point<long double> external(point);\n\
    \    Point<long double> direction = external - center;\n    long double squared_distance\
    \ = dot(direction, direction);\n    long double radius = static_cast<long double>(circle.radius);\n\
    \    if (radius == 0.0L) return {center};\n\n    long double center_distance =\
    \ std::sqrt(squared_distance);\n    int relation = circle_detail::compare(center_distance,\
    \ radius, eps);\n    if (relation < 0) return {};\n    if (relation == 0) {\n\
    \        return {center + direction * (radius / center_distance)};\n    }\n\n\
    \    Point<long double> base =\n        center + direction * (radius * radius\
    \ / squared_distance);\n    long double scale =\n        radius * std::sqrt(std::max(\n\
    \            0.0L,\n            squared_distance - radius * radius\n        ))\
    \ /\n        squared_distance;\n    Point<long double> perpendicular(-direction.y,\
    \ direction.x);\n    Point<long double> first = base - perpendicular * scale;\n\
    \    Point<long double> second = base + perpendicular * scale;\n    if (second\
    \ < first) std::swap(first, second);\n    return {first, second};\n}\n\ntemplate\
    \ <Coordinate A, Coordinate B>\nstd::vector<Line<long double>> common_tangents(\n\
    \    const Circle<A>& first,\n    const Circle<B>& second,\n    long double eps\
    \ = 1e-12L\n) {\n    assert(first.radius >= 0);\n    assert(second.radius >= 0);\n\
    \    assert(eps >= 0.0L);\n    Point<long double> first_center(first.center);\n\
    \    Point<long double> second_center(second.center);\n    Point<long double>\
    \ direction = second_center - first_center;\n    long double squared_distance\
    \ = dot(direction, direction);\n    long double center_distance = std::sqrt(squared_distance);\n\
    \    if (center_distance <= eps) return {};\n\n    long double first_radius =\
    \ static_cast<long double>(first.radius);\n    long double second_radius = static_cast<long\
    \ double>(second.radius);\n    std::vector<Line<long double>> result;\n    for\
    \ (int second_side : {1, -1}) {\n        long double difference =\n          \
    \  first_radius - second_side * second_radius;\n        int relation = circle_detail::compare(\n\
    \            std::fabs(difference),\n            center_distance,\n          \
    \  eps\n        );\n        if (relation > 0) continue;\n        long double perpendicular_length\
    \ = relation == 0 ? 0.0L : std::sqrt(\n            std::max(0.0L, squared_distance\
    \ - difference * difference)\n        );\n        int choices = perpendicular_length\
    \ <= eps ? 1 : 2;\n        for (int choice = 0; choice < choices; ++choice) {\n\
    \            long double side = choice == 0 ? -1.0L : 1.0L;\n            Point<long\
    \ double> normal =\n                direction * (difference / squared_distance)\
    \ +\n                Point<long double>(-direction.y, direction.x) *\n       \
    \             (side * perpendicular_length / squared_distance);\n            normal\
    \ = normalized(normal);\n            Point<long double> contact =\n          \
    \      first_center + normal * first_radius;\n            Line<long double> tangent\
    \ =\n                circle_detail::tangent_line(contact, normal, eps);\n    \
    \        bool duplicate = false;\n            for (const Line<long double>& existing\
    \ : result) {\n                if (circle_detail::same_line(existing, tangent,\
    \ eps)) {\n                    duplicate = true;\n                    break;\n\
    \                }\n            }\n            if (!duplicate) result.push_back(tangent);\n\
    \        }\n    }\n    std::sort(\n        result.begin(),\n        result.end(),\n\
    \        [](const Line<long double>& left, const Line<long double>& right) {\n\
    \            if (left.a != right.a) return left.a < right.a;\n            return\
    \ left.b < right.b;\n        }\n    );\n    return result;\n}\n\ntemplate <Coordinate\
    \ A, Coordinate B>\nstd::vector<Point<long double>> common_tangent_points(\n \
    \   const Circle<A>& first,\n    const Circle<B>& second,\n    long double eps\
    \ = 1e-12L\n) {\n    std::vector<Point<long double>> result;\n    for (const Line<long\
    \ double>& line : common_tangents(first, second, eps)) {\n        circle_detail::push_unique(result,\
    \ line.a, eps);\n    }\n    std::sort(result.begin(), result.end());\n    return\
    \ result;\n}\n\n// These area functions use the enclosed disks, independent of\
    \ `filled`.\ntemplate <Coordinate A, Coordinate B>\nlong double circle_circle_intersection_area(\n\
    \    const Circle<A>& first,\n    const Circle<B>& second,\n    long double eps\
    \ = 1e-12L\n) {\n    assert(first.radius >= 0);\n    assert(second.radius >= 0);\n\
    \    assert(eps >= 0.0L);\n    const long double first_radius = static_cast<long\
    \ double>(first.radius);\n    const long double second_radius = static_cast<long\
    \ double>(second.radius);\n    const CircleRelation relation = circle_relation(first,\
    \ second, eps);\n    if (\n        relation == CircleRelation::Separate ||\n \
    \       relation == CircleRelation::ExternallyTangent\n    ) {\n        return\
    \ 0.0L;\n    }\n    if (\n        relation == CircleRelation::Contained ||\n \
    \       relation == CircleRelation::InternallyTangent ||\n        relation ==\
    \ CircleRelation::Coincident\n    ) {\n        const long double radius = std::min(first_radius,\
    \ second_radius);\n        return std::numbers::pi_v<long double> * radius * radius;\n\
    \    }\n\n    const long double center_distance = geometry::distance(\n      \
    \  Point<long double>(first.center),\n        Point<long double>(second.center)\n\
    \    );\n    const long double first_cosine = std::clamp(\n        (\n       \
    \     (center_distance - second_radius) *\n                (center_distance +\
    \ second_radius) +\n            first_radius * first_radius\n        ) / (2.0L\
    \ * center_distance * first_radius),\n        -1.0L,\n        1.0L\n    );\n \
    \   const long double second_cosine = std::clamp(\n        (\n            (center_distance\
    \ - first_radius) *\n                (center_distance + first_radius) +\n    \
    \        second_radius * second_radius\n        ) / (2.0L * center_distance *\
    \ second_radius),\n        -1.0L,\n        1.0L\n    );\n    const long double\
    \ radicand =\n        (-center_distance + first_radius + second_radius) *\n  \
    \      (center_distance + first_radius - second_radius) *\n        (center_distance\
    \ - first_radius + second_radius) *\n        (center_distance + first_radius +\
    \ second_radius);\n    const long double height =\n        std::sqrt(std::max(0.0L,\
    \ radicand)) / (2.0L * center_distance);\n    const long double first_sine =\n\
    \        std::clamp(height / first_radius, 0.0L, 1.0L);\n    const long double\
    \ second_sine =\n        std::clamp(height / second_radius, 0.0L, 1.0L);\n   \
    \ const long double first_angle = std::atan2(first_sine, first_cosine);\n    const\
    \ long double second_angle = std::atan2(second_sine, second_cosine);\n    return\n\
    \        first_radius * first_radius *\n            circle_detail::circular_segment_angle_term(\n\
    \                first_angle,\n                first_sine,\n                first_cosine\n\
    \            ) +\n        second_radius * second_radius *\n            circle_detail::circular_segment_angle_term(\n\
    \                second_angle,\n                second_sine,\n               \
    \ second_cosine\n            );\n}\n\ntemplate <Coordinate C, Coordinate P>\n\
    long double circle_polygon_intersection_area(\n    const Circle<C>& circle,\n\
    \    const std::vector<Point<P>>& polygon,\n    long double eps = 1e-12L\n) {\n\
    \    assert(circle.radius >= 0);\n    assert(eps >= 0.0L);\n    if (polygon.empty()\
    \ || circle.radius == 0) return 0.0L;\n\n    const Point<long double> center(circle.center);\n\
    \    const long double radius = static_cast<long double>(circle.radius);\n   \
    \ long double result = 0.0L;\n    for (std::size_t index = 0; index < polygon.size();\
    \ ++index) {\n        const Point<long double> first =\n            Point<long\
    \ double>(polygon[index]) - center;\n        const Point<long double> second =\n\
    \            Point<long double>(polygon[(index + 1) % polygon.size()]) - center;\n\
    \        result += circle_detail::segment_disk_signed_area(\n            first,\n\
    \            second,\n            radius,\n            eps\n        );\n    }\n\
    \    return std::fabs(result);\n}\n\nnamespace circle_detail {\n\ntemplate <Coordinate\
    \ T>\nPoint<long double> point_toward(\n    const Circle<T>& circle,\n    const\
    \ Point<long double>& target\n) {\n    assert(circle.radius >= 0);\n    const\
    \ Point<long double> center(circle.center);\n    const long double radius = static_cast<long\
    \ double>(circle.radius);\n    const Point<long double> direction = target - center;\n\
    \    const long double length = norm(direction);\n    if (length == 0.0L) {\n\
    \        return center + Point<long double>(-radius, 0.0L);\n    }\n    return\
    \ center + direction * (radius / length);\n}\n\ninline void consider(\n    ClosestPoints&\
    \ best,\n    const ClosestPoints& candidate\n) {\n    closest_points_detail::consider(best,\
    \ candidate);\n}\n\n}  // namespace circle_detail\n\ntemplate <Coordinate C, Coordinate\
    \ P>\nClosestPoints closest_points(\n    const Circle<C>& circle,\n    const Point<P>&\
    \ point,\n    long double eps = 1e-12L\n) {\n    const Point<long double> converted(point);\n\
    \    if (circle.filled && contains(circle, converted, eps)) {\n        return\
    \ ClosestPoints{converted, converted};\n    }\n    return ClosestPoints{\n   \
    \     circle_detail::point_toward(circle, converted),\n        converted\n   \
    \ };\n}\n\ntemplate <Coordinate P, Coordinate C>\nClosestPoints closest_points(\n\
    \    const Point<P>& point,\n    const Circle<C>& circle,\n    long double eps\
    \ = 1e-12L\n) {\n    return closest_points_detail::reversed(\n        closest_points(circle,\
    \ point, eps)\n    );\n}\n\ntemplate <Coordinate C, Coordinate L>\nClosestPoints\
    \ closest_points(\n    const Circle<C>& circle,\n    const Line<L>& line,\n  \
    \  long double eps = 1e-12L\n) {\n    const Line<long double> converted{\n   \
    \     Point<long double>(line.a),\n        Point<long double>(line.b)\n    };\n\
    \    const Point<long double> point = projection(\n        converted,\n      \
    \  Point<long double>(circle.center)\n    );\n    if (circle.filled) return closest_points(circle,\
    \ point, eps);\n\n    const CircleLinearIntersection common =\n        circle_boundary_intersection(circle,\
    \ line, eps);\n    if (common.contact_count > 0) {\n        return ClosestPoints{\n\
    \            common.contacts[0].point,\n            common.contacts[0].point\n\
    \        };\n    }\n    return ClosestPoints{\n        circle_detail::point_toward(circle,\
    \ point),\n        point\n    };\n}\n\ntemplate <Coordinate L, Coordinate C>\n\
    ClosestPoints closest_points(\n    const Line<L>& line,\n    const Circle<C>&\
    \ circle,\n    long double eps = 1e-12L\n) {\n    return closest_points_detail::reversed(closest_points(circle,\
    \ line, eps));\n}\n\ntemplate <Coordinate C, Coordinate R>\nClosestPoints closest_points(\n\
    \    const Circle<C>& circle,\n    const Ray<R>& ray,\n    long double eps = 1e-12L\n\
    ) {\n    const Ray<long double> converted{\n        Point<long double>(ray.origin),\n\
    \        Point<long double>(ray.through)\n    };\n    const Point<long double>\
    \ point = projection(\n        converted,\n        Point<long double>(circle.center)\n\
    \    );\n    if (circle.filled) return closest_points(circle, point, eps);\n\n\
    \    const CircleLinearIntersection common =\n        circle_boundary_intersection(circle,\
    \ ray, eps);\n    if (common.contact_count > 0) {\n        return ClosestPoints{\n\
    \            common.contacts[0].point,\n            common.contacts[0].point\n\
    \        };\n    }\n    return ClosestPoints{\n        circle_detail::point_toward(circle,\
    \ point),\n        point\n    };\n}\n\ntemplate <Coordinate R, Coordinate C>\n\
    ClosestPoints closest_points(\n    const Ray<R>& ray,\n    const Circle<C>& circle,\n\
    \    long double eps = 1e-12L\n) {\n    return closest_points_detail::reversed(closest_points(circle,\
    \ ray, eps));\n}\n\ntemplate <Coordinate C, Coordinate S>\nClosestPoints closest_points(\n\
    \    const Circle<C>& circle,\n    const Segment<S>& segment,\n    long double\
    \ eps = 1e-12L\n) {\n    const Segment<long double> converted{\n        Point<long\
    \ double>(segment.a),\n        Point<long double>(segment.b)\n    };\n    const\
    \ Point<long double> center(circle.center);\n    const Point<long double> projected\
    \ = projection(converted, center);\n    if (circle.filled) return closest_points(circle,\
    \ projected, eps);\n\n    const CircleLinearIntersection common =\n        circle_boundary_intersection(circle,\
    \ segment, eps);\n    if (common.contact_count > 0) {\n        return ClosestPoints{\n\
    \            common.contacts[0].point,\n            common.contacts[0].point\n\
    \        };\n    }\n    ClosestPoints result{\n        circle_detail::point_toward(circle,\
    \ projected),\n        projected\n    };\n    for (const Point<long double>& point\
    \ : {converted.a, converted.b}) {\n        circle_detail::consider(\n        \
    \    result,\n            ClosestPoints{circle_detail::point_toward(circle, point),\
    \ point}\n        );\n    }\n    return result;\n}\n\ntemplate <Coordinate S,\
    \ Coordinate C>\nClosestPoints closest_points(\n    const Segment<S>& segment,\n\
    \    const Circle<C>& circle,\n    long double eps = 1e-12L\n) {\n    return closest_points_detail::reversed(\n\
    \        closest_points(circle, segment, eps)\n    );\n}\n\ntemplate <Coordinate\
    \ A, Coordinate B>\nClosestPoints closest_points(\n    const Circle<A>& first,\n\
    \    const Circle<B>& second,\n    long double eps = 1e-12L\n) {\n    if (first.filled\
    \ && !second.filled) {\n        return closest_points_detail::reversed(\n    \
    \        closest_points(second, first, eps)\n        );\n    }\n\n    if (!first.filled\
    \ && second.filled) {\n        const ClosestPoints center_result =\n         \
    \   closest_points(first, second.center, eps);\n        if (contains(second, center_result.first,\
    \ eps)) {\n            return ClosestPoints{center_result.first, center_result.first};\n\
    \        }\n        const ClosestPoints filled_result =\n            closest_points(second,\
    \ center_result.first, eps);\n        return ClosestPoints{center_result.first,\
    \ filled_result.first};\n    }\n\n    if (first.filled && second.filled) {\n \
    \       assert(first.radius >= 0);\n        assert(second.radius >= 0);\n    \
    \    const Point<long double> first_center(first.center);\n        const Point<long\
    \ double> second_center(second.center);\n        Point<long double> direction\
    \ = second_center - first_center;\n        const long double center_distance =\
    \ norm(direction);\n        if (center_distance == 0.0L) {\n            return\
    \ ClosestPoints{first_center, first_center};\n        }\n        direction = direction\
    \ / center_distance;\n        const long double first_radius =\n            static_cast<long\
    \ double>(first.radius);\n        const long double second_radius =\n        \
    \    static_cast<long double>(second.radius);\n        if (intersects(first, second,\
    \ eps)) {\n            const long double left = std::max(\n                -first_radius,\n\
    \                center_distance - second_radius\n            );\n           \
    \ const long double right = std::min(\n                first_radius,\n       \
    \         center_distance + second_radius\n            );\n            const Point<long\
    \ double> common =\n                first_center + direction * ((left + right)\
    \ / 2.0L);\n            return ClosestPoints{common, common};\n        }\n   \
    \     return ClosestPoints{\n            first_center + direction * first_radius,\n\
    \            second_center - direction * second_radius\n        };\n    }\n\n\
    \    const CircleCircleIntersection common =\n        circle_boundary_intersection(first,\
    \ second, eps);\n    if (common.contact_count() > 0) {\n        return ClosestPoints{\n\
    \            common.contacts[0].point,\n            common.contacts[0].point\n\
    \        };\n    }\n\n    const Point<long double> first_center(first.center);\n\
    \    const Point<long double> second_center(second.center);\n    if (circle_relation(first,\
    \ second, eps) == CircleRelation::Coincident) {\n        const Point<long double>\
    \ point =\n            circle_detail::point_toward(first, first_center);\n   \
    \     return ClosestPoints{point, point};\n    }\n    Point<long double> direction\
    \ = second_center - first_center;\n    const long double center_distance = norm(direction);\n\
    \    if (center_distance == 0.0L) {\n        const Point<long double> first_point\
    \ =\n            circle_detail::point_toward(first, first_center);\n        const\
    \ Point<long double> second_point =\n            circle_detail::point_toward(second,\
    \ second_center);\n        return ClosestPoints{first_point, second_point};\n\
    \    }\n    direction = direction / center_distance;\n    const long double first_radius\
    \ = static_cast<long double>(first.radius);\n    const long double second_radius\
    \ = static_cast<long double>(second.radius);\n    ClosestPoints result{\n    \
    \    first_center + direction * first_radius,\n        second_center + direction\
    \ * second_radius\n    };\n    for (const long double first_sign : {-1.0L, 1.0L})\
    \ {\n        for (const long double second_sign : {-1.0L, 1.0L}) {\n         \
    \   circle_detail::consider(\n                result,\n                ClosestPoints{\n\
    \                    first_center + direction * (first_sign * first_radius),\n\
    \                    second_center + direction * (second_sign * second_radius)\n\
    \                }\n            );\n        }\n    }\n    return result;\n}\n\n\
    template <Coordinate C, Coordinate P>\nlong double distance(const Circle<C>& circle,\
    \ const Point<P>& point) {\n    const ClosestPoints result = closest_points(circle,\
    \ point);\n    return geometry::distance(result.first, result.second);\n}\n\n\
    template <Coordinate P, Coordinate C>\nlong double distance(const Point<P>& point,\
    \ const Circle<C>& circle) {\n    return distance(circle, point);\n}\n\ntemplate\
    \ <Coordinate C, Coordinate L>\nlong double distance(const Circle<C>& circle,\
    \ const Line<L>& line) {\n    const ClosestPoints result = closest_points(circle,\
    \ line);\n    return geometry::distance(result.first, result.second);\n}\n\ntemplate\
    \ <Coordinate L, Coordinate C>\nlong double distance(const Line<L>& line, const\
    \ Circle<C>& circle) {\n    return distance(circle, line);\n}\n\ntemplate <Coordinate\
    \ C, Coordinate R>\nlong double distance(const Circle<C>& circle, const Ray<R>&\
    \ ray) {\n    const ClosestPoints result = closest_points(circle, ray);\n    return\
    \ geometry::distance(result.first, result.second);\n}\n\ntemplate <Coordinate\
    \ R, Coordinate C>\nlong double distance(const Ray<R>& ray, const Circle<C>& circle)\
    \ {\n    return distance(circle, ray);\n}\n\ntemplate <Coordinate C, Coordinate\
    \ S>\nlong double distance(const Circle<C>& circle, const Segment<S>& segment)\
    \ {\n    const ClosestPoints result = closest_points(circle, segment);\n    return\
    \ geometry::distance(result.first, result.second);\n}\n\ntemplate <Coordinate\
    \ S, Coordinate C>\nlong double distance(const Segment<S>& segment, const Circle<C>&\
    \ circle) {\n    return distance(circle, segment);\n}\n\ntemplate <Coordinate\
    \ A, Coordinate B>\nlong double distance(const Circle<A>& first, const Circle<B>&\
    \ second) {\n    const ClosestPoints result = closest_points(first, second);\n\
    \    return geometry::distance(result.first, result.second);\n}\n\n}  // namespace\
    \ geometry\n}  // namespace m1une\n\n\n#line 1 \"geometry/circle_coverage_areas.hpp\"\
    \n\n\n\n#line 5 \"geometry/circle_coverage_areas.hpp\"\n\n#line 12 \"geometry/circle_coverage_areas.hpp\"\
    \n\nnamespace m1une {\nnamespace geometry {\n\nnamespace circle_coverage_areas_detail\
    \ {\n\ninline long double arc_integral(\n    long double center_x,\n    long double\
    \ center_y,\n    long double radius,\n    long double first_angle,\n    long double\
    \ second_angle\n) {\n    return (\n        radius * center_x *\n            (std::sin(second_angle)\
    \ - std::sin(first_angle)) -\n        radius * center_y *\n            (std::cos(second_angle)\
    \ - std::cos(first_angle)) +\n        radius * radius * (second_angle - first_angle)\n\
    \    ) / 2.0L;\n}\n\n}  // namespace circle_coverage_areas_detail\n\ntemplate\
    \ <Coordinate T>\nstd::vector<long double> circle_coverage_areas(\n    const std::vector<Circle<T>>&\
    \ circles,\n    long double eps = 1e-12L\n) {\n    assert(eps >= 0.0L);\n    const\
    \ int count = int(circles.size());\n    const long double full_angle =\n     \
    \   2.0L * std::numbers::pi_v<long double>;\n    std::vector<long double> at_least(count\
    \ + 2, 0.0L);\n\n    for (int index = 0; index < count; ++index) {\n        const\
    \ Circle<T>& circle = circles[index];\n        assert(circle.radius >= 0);\n \
    \       long double radius = static_cast<long double>(circle.radius);\n      \
    \  if (radius == 0.0L) continue;\n\n        long double center_x = static_cast<long\
    \ double>(circle.center.x);\n        long double center_y = static_cast<long double>(circle.center.y);\n\
    \        int coverage = 0;\n        int multiplicity = 1;\n        bool duplicate\
    \ = false;\n        std::vector<std::pair<long double, int>> events;\n       \
    \ events.reserve(2 * circles.size());\n\n        for (int other_index = 0; other_index\
    \ < count; ++other_index) {\n            if (other_index == index) continue;\n\
    \            const Circle<T>& other = circles[other_index];\n            assert(other.radius\
    \ >= 0);\n            long double other_radius =\n                static_cast<long\
    \ double>(other.radius);\n            if (other_radius == 0.0L) continue;\n\n\
    \            long double difference_x =\n                static_cast<long double>(other.center.x)\
    \ - center_x;\n            long double difference_y =\n                static_cast<long\
    \ double>(other.center.y) - center_y;\n            long double center_distance\
    \ =\n                std::hypot(difference_x, difference_y);\n            long\
    \ double tolerance = eps * std::max({\n                1.0L,\n               \
    \ center_distance,\n                radius,\n                other_radius\n  \
    \          });\n\n            if (\n                center_distance <= tolerance\
    \ &&\n                std::fabs(radius - other_radius) <= tolerance\n        \
    \    ) {\n                if (other_index < index) duplicate = true;\n       \
    \         multiplicity++;\n                continue;\n            }\n        \
    \    if (\n                radius <= other_radius &&\n                center_distance\
    \ + radius <= other_radius + tolerance\n            ) {\n                coverage++;\n\
    \                continue;\n            }\n            if (\n                center_distance\
    \ >= radius + other_radius - tolerance ||\n                center_distance <=\n\
    \                    std::fabs(radius - other_radius) + tolerance\n          \
    \  ) {\n                continue;\n            }\n\n            long double direction\
    \ =\n                std::atan2(difference_y, difference_x);\n            long\
    \ double cosine = std::clamp(\n                (\n                    center_distance\
    \ * center_distance + radius * radius -\n                    other_radius * other_radius\n\
    \                ) / (2.0L * center_distance * radius),\n                -1.0L,\n\
    \                1.0L\n            );\n            long double half_width = std::acos(cosine);\n\
    \            long double left = std::fmod(\n                direction - half_width,\n\
    \                full_angle\n            );\n            if (left < 0.0L) left\
    \ += full_angle;\n            long double right = std::fmod(\n               \
    \ direction + half_width,\n                full_angle\n            );\n      \
    \      if (right < 0.0L) right += full_angle;\n            if (left <= right)\
    \ {\n                events.emplace_back(left, 1);\n                events.emplace_back(right,\
    \ -1);\n            } else {\n                coverage++;\n                events.emplace_back(right,\
    \ -1);\n                events.emplace_back(left, 1);\n            }\n       \
    \ }\n        if (duplicate) continue;\n\n        std::sort(events.begin(), events.end());\n\
    \        long double previous_angle = 0.0L;\n        auto add_arc = [&](long double\
    \ first_angle, long double second_angle) {\n            long double integral =\n\
    \                circle_coverage_areas_detail::arc_integral(\n               \
    \     center_x,\n                    center_y,\n                    radius,\n\
    \                    first_angle,\n                    second_angle\n        \
    \        );\n            for (int offset = 1; offset <= multiplicity; ++offset)\
    \ {\n                at_least[coverage + offset] += integral;\n            }\n\
    \        };\n        int event_index = 0;\n        while (event_index < int(events.size()))\
    \ {\n            long double angle = events[event_index].first;\n            add_arc(previous_angle,\
    \ angle);\n            int next = event_index;\n            while (\n        \
    \        next < int(events.size()) &&\n                events[next].first == angle\n\
    \            ) {\n                coverage += events[next].second;\n         \
    \       next++;\n            }\n            previous_angle = angle;\n        \
    \    event_index = next;\n        }\n        add_arc(previous_angle, full_angle);\n\
    \    }\n\n    std::vector<long double> exact(count + 1, 0.0L);\n    for (int coverage\
    \ = 1; coverage <= count; ++coverage) {\n        exact[coverage] = std::max(\n\
    \            0.0L,\n            at_least[coverage] - at_least[coverage + 1]\n\
    \        );\n    }\n    return exact;\n}\n\n}  // namespace geometry\n}  // namespace\
    \ m1une\n\n\n#line 1 \"geometry/circle_union_area.hpp\"\n\n\n\n#line 5 \"geometry/circle_union_area.hpp\"\
    \n\n#line 12 \"geometry/circle_union_area.hpp\"\n\nnamespace m1une {\nnamespace\
    \ geometry {\n\nnamespace circle_union_area_detail {\n\ninline long double arc_integral(\n\
    \    long double center_x,\n    long double center_y,\n    long double radius,\n\
    \    long double first_angle,\n    long double second_angle\n) {\n    return (\n\
    \        radius * center_x *\n            (std::sin(second_angle) - std::sin(first_angle))\
    \ -\n        radius * center_y *\n            (std::cos(second_angle) - std::cos(first_angle))\
    \ +\n        radius * radius * (second_angle - first_angle)\n    ) / 2.0L;\n}\n\
    \n}  // namespace circle_union_area_detail\n\ntemplate <Coordinate T>\nlong double\
    \ circle_union_area(\n    const std::vector<Circle<T>>& circles,\n    long double\
    \ eps = 1e-12L\n) {\n    assert(eps >= 0.0L);\n    const long double pi = std::numbers::pi_v<long\
    \ double>;\n    const long double full_angle = 2.0L * pi;\n    long double area\
    \ = 0.0L;\n\n    for (int index = 0; index < int(circles.size()); ++index) {\n\
    \        const Circle<T>& circle = circles[index];\n        assert(circle.radius\
    \ >= 0);\n        long double radius = static_cast<long double>(circle.radius);\n\
    \        if (radius == 0.0L) continue;\n\n        long double center_x = static_cast<long\
    \ double>(circle.center.x);\n        long double center_y = static_cast<long double>(circle.center.y);\n\
    \        bool covered = false;\n        std::vector<std::pair<long double, long\
    \ double>> intervals;\n        intervals.reserve(2 * circles.size());\n\n    \
    \    for (int other_index = 0;\n             other_index < int(circles.size());\n\
    \             ++other_index) {\n            if (other_index == index) continue;\n\
    \            const Circle<T>& other = circles[other_index];\n            assert(other.radius\
    \ >= 0);\n            long double other_radius =\n                static_cast<long\
    \ double>(other.radius);\n            if (other_radius == 0.0L) continue;\n\n\
    \            long double difference_x =\n                static_cast<long double>(other.center.x)\
    \ - center_x;\n            long double difference_y =\n                static_cast<long\
    \ double>(other.center.y) - center_y;\n            long double center_distance\
    \ =\n                std::hypot(difference_x, difference_y);\n            long\
    \ double tolerance = eps * std::max({\n                1.0L,\n               \
    \ center_distance,\n                radius,\n                other_radius\n  \
    \          });\n\n            if (\n                center_distance <= tolerance\
    \ &&\n                std::fabs(radius - other_radius) <= tolerance\n        \
    \    ) {\n                if (other_index < index) covered = true;\n         \
    \       continue;\n            }\n            if (\n                radius <=\
    \ other_radius &&\n                center_distance + radius <= other_radius +\
    \ tolerance\n            ) {\n                covered = true;\n              \
    \  break;\n            }\n            if (\n                center_distance >=\
    \ radius + other_radius - tolerance ||\n                center_distance <=\n \
    \                   std::fabs(radius - other_radius) + tolerance\n           \
    \ ) {\n                continue;\n            }\n\n            long double direction\
    \ =\n                std::atan2(difference_y, difference_x);\n            long\
    \ double cosine = std::clamp(\n                (\n                    center_distance\
    \ * center_distance + radius * radius -\n                    other_radius * other_radius\n\
    \                ) / (2.0L * center_distance * radius),\n                -1.0L,\n\
    \                1.0L\n            );\n            long double half_width = std::acos(cosine);\n\
    \            long double left = std::fmod(\n                direction - half_width,\n\
    \                full_angle\n            );\n            if (left < 0.0L) left\
    \ += full_angle;\n            long double right = left + 2.0L * half_width;\n\
    \            if (right <= full_angle) {\n                intervals.emplace_back(left,\
    \ right);\n            } else {\n                intervals.emplace_back(left,\
    \ full_angle);\n                intervals.emplace_back(0.0L, right - full_angle);\n\
    \            }\n        }\n        if (covered) continue;\n\n        std::sort(intervals.begin(),\
    \ intervals.end());\n        long double exposed_begin = 0.0L;\n        for (const\
    \ auto& [left, right] : intervals) {\n            if (exposed_begin < left) {\n\
    \                area += circle_union_area_detail::arc_integral(\n           \
    \         center_x,\n                    center_y,\n                    radius,\n\
    \                    exposed_begin,\n                    left\n              \
    \  );\n            }\n            exposed_begin = std::max(exposed_begin, right);\n\
    \        }\n        if (exposed_begin < full_angle) {\n            area += circle_union_area_detail::arc_integral(\n\
    \                center_x,\n                center_y,\n                radius,\n\
    \                exposed_begin,\n                full_angle\n            );\n\
    \        }\n    }\n    return std::max(0.0L, area);\n}\n\n}  // namespace geometry\n\
    }  // namespace m1une\n\n\n#line 1 \"geometry/closest_pair.hpp\"\n\n\n\n#line\
    \ 8 \"geometry/closest_pair.hpp\"\n\n#line 10 \"geometry/closest_pair.hpp\"\n\n\
    namespace m1une {\nnamespace geometry {\n\ntemplate <Coordinate T>\nstruct ClosestPair\
    \ {\n    int first;\n    int second;\n    wide_type<T> distance_squared;\n};\n\
    \n// Returns two distinct original indices with minimum Euclidean distance.\n\
    template <PointRecord P>\nstd::optional<ClosestPair<typename P::coordinate_type>>\
    \ closest_pair(\n    const std::vector<P>& points\n) {\n    using T = typename\
    \ P::coordinate_type;\n    const int n = int(points.size());\n    if (n < 2) return\
    \ std::nullopt;\n\n    struct IndexedPoint {\n        Point<T> point;\n      \
    \  int index;\n    };\n\n    std::vector<IndexedPoint> ordered;\n    ordered.reserve(n);\n\
    \    for (int index = 0; index < n; index++) {\n        ordered.push_back(IndexedPoint{points[index],\
    \ index});\n    }\n    std::sort(\n        ordered.begin(),\n        ordered.end(),\n\
    \        [](const IndexedPoint& first, const IndexedPoint& second) {\n       \
    \     if (first.point < second.point) return true;\n            if (second.point\
    \ < first.point) return false;\n            return first.index < second.index;\n\
    \        }\n    );\n\n    std::optional<ClosestPair<T>> duplicate_result;\n  \
    \  for (int first = 0; first < n;) {\n        int last = first + 1;\n        while\
    \ (last < n && ordered[last].point == ordered[first].point) last++;\n        if\
    \ (last - first >= 2) {\n            int first_index = ordered[first].index;\n\
    \            int second_index = ordered[first + 1].index;\n            std::pair<int,\
    \ int> candidate(first_index, second_index);\n            if (\n             \
    \   !duplicate_result ||\n                candidate < std::pair(\n           \
    \         duplicate_result->first,\n                    duplicate_result->second\n\
    \                )\n            ) {\n                duplicate_result = ClosestPair<T>{\n\
    \                    first_index,\n                    second_index,\n       \
    \             wide_type<T>(0)\n                };\n            }\n        }\n\
    \        first = last;\n    }\n    if (duplicate_result) return duplicate_result;\n\
    \n    std::optional<ClosestPair<T>> result;\n    auto consider = [&result, &points](int\
    \ first, int second) {\n        if (second < first) std::swap(first, second);\n\
    \        wide_type<T> squared = distance2(points[first], points[second]);\n  \
    \      std::pair<int, int> candidate(first, second);\n        if (\n         \
    \   !result ||\n            squared < result->distance_squared ||\n          \
    \  (\n                squared == result->distance_squared &&\n               \
    \ candidate < std::pair(result->first, result->second)\n            )\n      \
    \  ) {\n            result = ClosestPair<T>{first, second, squared};\n       \
    \ }\n    };\n    consider(ordered[0].index, ordered[1].index);\n\n    auto by_y\
    \ = [](const IndexedPoint& first, const IndexedPoint& second) {\n        if (first.point.y\
    \ != second.point.y) {\n            return first.point.y < second.point.y;\n \
    \       }\n        if (first.point.x != second.point.x) {\n            return\
    \ first.point.x < second.point.x;\n        }\n        return first.index < second.index;\n\
    \    };\n\n    std::vector<IndexedPoint> buffer(n);\n    auto solve = [&](auto&&\
    \ self, int left, int right) -> void {\n        if (right - left <= 3) {\n   \
    \         for (int first = left; first < right; first++) {\n                for\
    \ (int second = first + 1; second < right; second++) {\n                    consider(ordered[first].index,\
    \ ordered[second].index);\n                }\n            }\n            std::sort(ordered.begin()\
    \ + left, ordered.begin() + right, by_y);\n            return;\n        }\n\n\
    \        int middle = (left + right) / 2;\n        T middle_x = ordered[middle].point.x;\n\
    \        self(self, left, middle);\n        self(self, middle, right);\n     \
    \   std::merge(\n            ordered.begin() + left,\n            ordered.begin()\
    \ + middle,\n            ordered.begin() + middle,\n            ordered.begin()\
    \ + right,\n            buffer.begin() + left,\n            by_y\n        );\n\
    \        std::copy(\n            buffer.begin() + left,\n            buffer.begin()\
    \ + right,\n            ordered.begin() + left\n        );\n\n        int strip_size\
    \ = 0;\n        for (int index = left; index < right; index++) {\n           \
    \ using W = wide_type<T>;\n            W dx = W(ordered[index].point.x) - W(middle_x);\n\
    \            if (result->distance_squared < dx * dx) continue;\n\n           \
    \ for (int previous = strip_size - 1; previous >= 0; previous--) {\n         \
    \       W dy = W(ordered[index].point.y) - W(buffer[previous].point.y);\n    \
    \            if (result->distance_squared < dy * dy) break;\n                consider(ordered[index].index,\
    \ buffer[previous].index);\n            }\n            buffer[strip_size++] =\
    \ ordered[index];\n        }\n    };\n    solve(solve, 0, n);\n    return result;\n\
    }\n\ntemplate <Coordinate T>\nstd::optional<ClosestPair<T>> closest_pair(\n  \
    \  const std::vector<Point<T>>& points\n) {\n    return closest_pair<Point<T>>(points);\n\
    }\n\n}  // namespace geometry\n}  // namespace m1une\n\n\n#line 1 \"geometry/convex_decomposition.hpp\"\
    \n\n\n\n#line 8 \"geometry/convex_decomposition.hpp\"\n#include <cstdint>\n#include\
    \ <deque>\n#line 11 \"geometry/convex_decomposition.hpp\"\n#include <map>\n#include\
    \ <memory>\n#line 17 \"geometry/convex_decomposition.hpp\"\n\n#line 1 \"utilities/int256.hpp\"\
    \n\n\n\n#include <string>\n#include <string_view>\n\n#line 1 \"utilities/detail/fixed_int.hpp\"\
    \n\n\n\n#line 9 \"utilities/detail/fixed_int.hpp\"\n#include <istream>\n#include\
    \ <ostream>\n#include <stdexcept>\n#line 16 \"utilities/detail/fixed_int.hpp\"\
    \n\nnamespace m1une {\nnamespace utilities {\nnamespace detail {\n\n// A signed\
    \ two's-complement integer whose arithmetic wraps modulo 2^Bits.\n// Public aliases\
    \ select contest-friendly fixed widths in int*.hpp.\ntemplate <std::size_t Bits>\n\
    class FixedInt {\n    static_assert(Bits >= 64);\n    static_assert(Bits % 64\
    \ == 0);\n\n   private:\n    static constexpr std::size_t limb_count = Bits /\
    \ 64;\n    using LimbArray = std::array<std::uint64_t, limb_count>;\n\n   public:\n\
    \    static constexpr std::size_t bit_width = Bits;\n\n    constexpr FixedInt()\
    \ = default;\n\n    template <std::integral Integer>\n    constexpr FixedInt(Integer\
    \ value) {\n        static_assert(sizeof(Integer) <= sizeof(std::uint64_t));\n\
    \        if constexpr (std::signed_integral<Integer>) {\n            const std::uint64_t\
    \ extension =\n                value < 0 ? ~std::uint64_t(0) : std::uint64_t(0);\n\
    \            limbs_.fill(extension);\n            limbs_[0] = static_cast<std::uint64_t>(\n\
    \                static_cast<std::int64_t>(value)\n            );\n        } else\
    \ {\n            limbs_[0] = static_cast<std::uint64_t>(value);\n        }\n \
    \   }\n\n    explicit FixedInt(std::string_view text) { read(text); }\n\n    FixedInt&\
    \ operator=(std::string_view text) {\n        read(text);\n        return *this;\n\
    \    }\n\n    void read(std::string_view text) {\n        if (text.empty()) {\n\
    \            throw std::invalid_argument(\"empty fixed-width integer\");\n   \
    \     }\n        const bool negative = text.front() == '-';\n        std::size_t\
    \ position =\n            (text.front() == '-' || text.front() == '+') ? 1 : 0;\n\
    \        if (position == text.size()) {\n            throw std::invalid_argument(\"\
    invalid fixed-width integer\");\n        }\n\n        FixedInt result;\n     \
    \   for (; position < text.size(); ++position) {\n            const char digit\
    \ = text[position];\n            if (digit < '0' || digit > '9') {\n         \
    \       throw std::invalid_argument(\"invalid fixed-width integer\");\n      \
    \      }\n            result.multiply_unsigned_small(10);\n            result\
    \ += FixedInt(static_cast<unsigned>(digit - '0'));\n        }\n        *this =\
    \ negative ? -result : result;\n    }\n\n    constexpr bool is_zero() const {\n\
    \        for (const std::uint64_t limb : limbs_) {\n            if (limb != 0)\
    \ return false;\n        }\n        return true;\n    }\n\n    constexpr bool\
    \ is_negative() const {\n        return (limbs_.back() >> 63) != 0;\n    }\n\n\
    \    constexpr int sign() const {\n        if (is_zero()) return 0;\n        return\
    \ is_negative() ? -1 : 1;\n    }\n\n    constexpr FixedInt operator+() const {\
    \ return *this; }\n\n    constexpr FixedInt operator-() const {\n        FixedInt\
    \ result;\n        result.limbs_ = limbs_;\n        negate_unsigned(result.limbs_);\n\
    \        return result;\n    }\n\n    constexpr FixedInt& operator+=(const FixedInt&\
    \ other) {\n        __uint128_t carry = 0;\n        for (std::size_t index = 0;\
    \ index < limb_count; ++index) {\n            const __uint128_t current =\n  \
    \              __uint128_t(limbs_[index]) + other.limbs_[index] + carry;\n   \
    \         limbs_[index] = static_cast<std::uint64_t>(current);\n            carry\
    \ = current >> 64;\n        }\n        return *this;\n    }\n\n    constexpr FixedInt&\
    \ operator-=(const FixedInt& other) {\n        return *this += -other;\n    }\n\
    \n    constexpr FixedInt& operator*=(const FixedInt& other) {\n        LimbArray\
    \ product{};\n        for (std::size_t first = 0; first < limb_count; ++first)\
    \ {\n            __uint128_t carry = 0;\n            for (\n                std::size_t\
    \ second = 0;\n                first + second < limb_count;\n                ++second\n\
    \            ) {\n                const std::size_t position = first + second;\n\
    \                const __uint128_t current =\n                    __uint128_t(limbs_[first])\
    \ * other.limbs_[second] +\n                    product[position] + carry;\n \
    \               product[position] = static_cast<std::uint64_t>(current);\n   \
    \             carry = current >> 64;\n            }\n        }\n        limbs_\
    \ = product;\n        return *this;\n    }\n\n    constexpr FixedInt& multiply_small(std::uint64_t\
    \ value) {\n        multiply_unsigned_small(value);\n        return *this;\n \
    \   }\n\n    constexpr FixedInt& operator/=(const FixedInt& other) {\n       \
    \ return *this = divmod(*this, other).first;\n    }\n\n    constexpr FixedInt&\
    \ operator%=(const FixedInt& other) {\n        return *this = divmod(*this, other).second;\n\
    \    }\n\n    std::string to_string() const {\n        if (is_zero()) return \"\
    0\";\n        const bool negative = is_negative();\n        LimbArray magnitude\
    \ = unsigned_magnitude();\n\n        constexpr std::size_t chunk_capacity =\n\
    \            (Bits * 30103 / 100000 + 9) / 9;\n        std::array<std::uint32_t,\
    \ chunk_capacity> chunks{};\n        std::size_t chunk_count = 0;\n        while\
    \ (!magnitude_is_zero(magnitude)) {\n            chunks[chunk_count++] = static_cast<std::uint32_t>(\n\
    \                divide_unsigned_by_small(magnitude, 1000000000)\n           \
    \ );\n        }\n\n        std::string result;\n        result.reserve(chunk_count\
    \ * 9 + negative);\n        if (negative) result.push_back('-');\n        result\
    \ += std::to_string(chunks[chunk_count - 1]);\n        char digits[9];\n     \
    \   while (--chunk_count != 0) {\n            std::uint32_t chunk = chunks[chunk_count\
    \ - 1];\n            for (int index = 8; index >= 0; --index) {\n            \
    \    digits[index] = static_cast<char>('0' + chunk % 10);\n                chunk\
    \ /= 10;\n            }\n            result.append(digits, 9);\n        }\n  \
    \      return result;\n    }\n\n    friend constexpr std::pair<FixedInt, FixedInt>\
    \ divmod(\n        const FixedInt& dividend,\n        const FixedInt& divisor\n\
    \    ) {\n        if (divisor.is_zero()) {\n            throw std::domain_error(\"\
    fixed-width integer division by zero\");\n        }\n\n        const bool quotient_negative\
    \ =\n            dividend.is_negative() != divisor.is_negative();\n        const\
    \ bool remainder_negative = dividend.is_negative();\n        auto [quotient_limbs,\
    \ remainder_limbs] = divide_unsigned(\n            dividend.unsigned_magnitude(),\
    \ divisor.unsigned_magnitude()\n        );\n\n        FixedInt quotient;\n   \
    \     FixedInt remainder;\n        quotient.limbs_ = quotient_limbs;\n       \
    \ remainder.limbs_ = remainder_limbs;\n        if (quotient_negative) quotient\
    \ = -quotient;\n        if (remainder_negative) remainder = -remainder;\n    \
    \    return std::make_pair(quotient, remainder);\n    }\n\n    friend constexpr\
    \ std::pair<FixedInt, std::int64_t> divmod_small(\n        const FixedInt& dividend,\n\
    \        std::uint32_t divisor\n    ) {\n        if (divisor == 0) {\n       \
    \     throw std::domain_error(\"fixed-width integer division by zero\");\n   \
    \     }\n\n        LimbArray quotient_limbs = dividend.unsigned_magnitude();\n\
    \        const std::uint64_t unsigned_remainder =\n            divide_unsigned_by_small(quotient_limbs,\
    \ divisor);\n        FixedInt quotient;\n        quotient.limbs_ = quotient_limbs;\n\
    \        if (dividend.is_negative()) quotient = -quotient;\n        const std::int64_t\
    \ remainder = dividend.is_negative()\n                                       \
    \    ? -std::int64_t(unsigned_remainder)\n                                   \
    \        : std::int64_t(unsigned_remainder);\n        return std::make_pair(quotient,\
    \ remainder);\n    }\n\n    friend constexpr std::int64_t mod_small(\n       \
    \ const FixedInt& dividend,\n        std::uint32_t divisor\n    ) {\n        if\
    \ (divisor == 0) {\n            throw std::domain_error(\"fixed-width integer\
    \ division by zero\");\n        }\n        const bool negative = dividend.is_negative();\n\
    \        const std::uint64_t remainder = negative\n                          \
    \                  ? remainder_unsigned_by_small(\n                          \
    \                        dividend.unsigned_magnitude(),\n                    \
    \                              divisor\n                                     \
    \         )\n                                            : remainder_unsigned_by_small(\n\
    \                                                  dividend.limbs_, divisor\n\
    \                                              );\n        return negative ? -std::int64_t(remainder)\n\
    \                        : std::int64_t(remainder);\n    }\n\n    friend constexpr\
    \ FixedInt operator+(\n        FixedInt first,\n        const FixedInt& second\n\
    \    ) {\n        return first += second;\n    }\n\n    friend constexpr FixedInt\
    \ operator-(\n        FixedInt first,\n        const FixedInt& second\n    ) {\n\
    \        return first -= second;\n    }\n\n    friend constexpr FixedInt operator*(\n\
    \        FixedInt first,\n        const FixedInt& second\n    ) {\n        return\
    \ first *= second;\n    }\n\n    friend constexpr FixedInt operator/(\n      \
    \  FixedInt first,\n        const FixedInt& second\n    ) {\n        return first\
    \ /= second;\n    }\n\n    friend constexpr FixedInt operator%(\n        FixedInt\
    \ first,\n        const FixedInt& second\n    ) {\n        return first %= second;\n\
    \    }\n\n    friend constexpr bool operator==(\n        const FixedInt& first,\n\
    \        const FixedInt& second\n    ) = default;\n\n    friend constexpr bool\
    \ operator<(\n        const FixedInt& first,\n        const FixedInt& second\n\
    \    ) {\n        const bool first_negative = first.is_negative();\n        const\
    \ bool second_negative = second.is_negative();\n        if (first_negative !=\
    \ second_negative) return first_negative;\n        return compare_unsigned(first.limbs_,\
    \ second.limbs_) < 0;\n    }\n\n    friend constexpr bool operator!=(\n      \
    \  const FixedInt& first,\n        const FixedInt& second\n    ) {\n        return\
    \ !(first == second);\n    }\n\n    friend constexpr bool operator>(\n       \
    \ const FixedInt& first,\n        const FixedInt& second\n    ) {\n        return\
    \ second < first;\n    }\n\n    friend constexpr bool operator<=(\n        const\
    \ FixedInt& first,\n        const FixedInt& second\n    ) {\n        return !(second\
    \ < first);\n    }\n\n    friend constexpr bool operator>=(\n        const FixedInt&\
    \ first,\n        const FixedInt& second\n    ) {\n        return !(first < second);\n\
    \    }\n\n    friend std::ostream& operator<<(\n        std::ostream& output,\n\
    \        const FixedInt& value\n    ) {\n        return output << value.to_string();\n\
    \    }\n\n    friend std::istream& operator>>(\n        std::istream& input,\n\
    \        FixedInt& value\n    ) {\n        std::string text;\n        if (input\
    \ >> text) value.read(text);\n        return input;\n    }\n\n   private:\n  \
    \  LimbArray limbs_{};\n\n    constexpr LimbArray unsigned_magnitude() const {\n\
    \        LimbArray result = limbs_;\n        if (is_negative()) negate_unsigned(result);\n\
    \        return result;\n    }\n\n    constexpr void multiply_unsigned_small(std::uint64_t\
    \ value) {\n        __uint128_t carry = 0;\n        for (std::size_t index = 0;\
    \ index < limb_count; ++index) {\n            const __uint128_t current =\n  \
    \              __uint128_t(limbs_[index]) * value + carry;\n            limbs_[index]\
    \ = static_cast<std::uint64_t>(current);\n            carry = current >> 64;\n\
    \        }\n    }\n\n    static constexpr void negate_unsigned(LimbArray& value)\
    \ {\n        for (std::uint64_t& limb : value) limb = ~limb;\n        for (std::size_t\
    \ index = 0; index < limb_count; ++index) {\n            if (++value[index] !=\
    \ 0) break;\n        }\n    }\n\n    static constexpr int compare_unsigned(\n\
    \        const LimbArray& first,\n        const LimbArray& second\n    ) {\n \
    \       for (std::size_t offset = 0; offset < limb_count; ++offset) {\n      \
    \      const std::size_t index = limb_count - 1 - offset;\n            if (first[index]\
    \ != second[index]) {\n                return first[index] < second[index] ? -1\
    \ : 1;\n            }\n        }\n        return 0;\n    }\n\n    static constexpr\
    \ void subtract_unsigned(\n        LimbArray& first,\n        const LimbArray&\
    \ second\n    ) {\n        std::uint64_t borrow = 0;\n        for (std::size_t\
    \ index = 0; index < limb_count; ++index) {\n            const std::uint64_t previous\
    \ = first[index];\n            first[index] -= second[index] + borrow;\n     \
    \       const bool addition_overflow =\n                borrow != 0 && second[index]\
    \ == ~std::uint64_t(0);\n            borrow = addition_overflow ||\n         \
    \            previous < second[index] + borrow;\n        }\n    }\n\n    static\
    \ constexpr void shift_left_one(LimbArray& value) {\n        std::uint64_t carry\
    \ = 0;\n        for (std::size_t index = 0; index < limb_count; ++index) {\n \
    \           const std::uint64_t next_carry = value[index] >> 63;\n           \
    \ value[index] = (value[index] << 1) | carry;\n            carry = next_carry;\n\
    \        }\n    }\n\n    static constexpr std::pair<LimbArray, LimbArray> divide_unsigned(\n\
    \        const LimbArray& dividend,\n        const LimbArray& divisor\n    ) {\n\
    \        LimbArray quotient{};\n        LimbArray remainder{};\n        for (std::size_t\
    \ offset = 0; offset < Bits; ++offset) {\n            const std::size_t bit =\
    \ Bits - 1 - offset;\n            shift_left_one(remainder);\n            remainder[0]\
    \ |=\n                (dividend[bit / 64] >> (bit % 64)) & std::uint64_t(1);\n\
    \            if (compare_unsigned(remainder, divisor) >= 0) {\n              \
    \  subtract_unsigned(remainder, divisor);\n                quotient[bit / 64]\
    \ |= std::uint64_t(1) << (bit % 64);\n            }\n        }\n        return\
    \ std::make_pair(quotient, remainder);\n    }\n\n    static bool magnitude_is_zero(const\
    \ LimbArray& value) {\n        for (const std::uint64_t limb : value) {\n    \
    \        if (limb != 0) return false;\n        }\n        return true;\n    }\n\
    \n    static constexpr std::uint64_t divide_unsigned_by_small(\n        LimbArray&\
    \ value,\n        std::uint32_t divisor\n    ) {\n        std::uint64_t remainder\
    \ = 0;\n        for (std::size_t offset = 0; offset < limb_count; ++offset) {\n\
    \            const std::size_t index = limb_count - 1 - offset;\n            const\
    \ std::uint64_t high =\n                (remainder << 32) | (value[index] >> 32);\n\
    \            const std::uint64_t quotient_high = high / divisor;\n           \
    \ remainder = high % divisor;\n            const std::uint64_t low =\n       \
    \         (remainder << 32) | std::uint32_t(value[index]);\n            const\
    \ std::uint64_t quotient_low = low / divisor;\n            remainder = low % divisor;\n\
    \            value[index] = (quotient_high << 32) | quotient_low;\n        }\n\
    \        return remainder;\n    }\n\n    static constexpr std::uint64_t remainder_unsigned_by_small(\n\
    \        const LimbArray& value,\n        std::uint32_t divisor\n    ) {\n   \
    \     std::uint64_t remainder = 0;\n        for (std::size_t offset = 0; offset\
    \ < limb_count; ++offset) {\n            const std::size_t index = limb_count\
    \ - 1 - offset;\n            remainder = ((remainder << 32) | (value[index] >>\
    \ 32)) % divisor;\n            remainder =\n                ((remainder << 32)\
    \ | std::uint32_t(value[index])) % divisor;\n        }\n        return remainder;\n\
    \    }\n\n};\n\n}  // namespace detail\n}  // namespace utilities\n}  // namespace\
    \ m1une\n\n\n#line 8 \"utilities/int256.hpp\"\n\nnamespace m1une {\nnamespace\
    \ utilities {\n\nusing Int256 = detail::FixedInt<256>;\nusing i256 = Int256;\n\
    \ninline Int256 parse_int256(std::string_view text) {\n    return Int256(text);\n\
    }\n\ninline std::string to_string(const Int256& value) {\n    return value.to_string();\n\
    }\n\n}  // namespace utilities\n}  // namespace m1une\n\n\n#line 1 \"utilities/int512.hpp\"\
    \n\n\n\n#line 6 \"utilities/int512.hpp\"\n\n#line 8 \"utilities/int512.hpp\"\n\
    \nnamespace m1une {\nnamespace utilities {\n\nusing Int512 = detail::FixedInt<512>;\n\
    using i512 = Int512;\n\ninline Int512 parse_int512(std::string_view text) {\n\
    \    return Int512(text);\n}\n\ninline std::string to_string(const Int512& value)\
    \ {\n    return value.to_string();\n}\n\n}  // namespace utilities\n}  // namespace\
    \ m1une\n\n\n#line 1 \"geometry/polygon.hpp\"\n\n\n\n#line 9 \"geometry/polygon.hpp\"\
    \n#include <iterator>\n#line 14 \"geometry/polygon.hpp\"\n#include <set>\n#line\
    \ 17 \"geometry/polygon.hpp\"\n\n#line 19 \"geometry/polygon.hpp\"\n\nnamespace\
    \ m1une {\nnamespace geometry {\n\nenum class PointInPolygon {\n    Outside =\
    \ 0,\n    Boundary = 1,\n    Inside = 2,\n};\n\ntemplate <Coordinate T>\nstruct\
    \ Polygon {\n    std::vector<Point<T>> vertices;\n    bool filled = true;\n};\n\
    \ntemplate <Coordinate T, typename Scalar>\nrequires (std::is_arithmetic_v<Scalar>\
    \ || Coordinate<Scalar>)\nPolygon<std::common_type_t<T, Scalar>> operator*(\n\
    \    const Polygon<T>& polygon,\n    Scalar scalar\n) {\n    using Result = std::common_type_t<T,\
    \ Scalar>;\n    Polygon<Result> scaled;\n    scaled.vertices.reserve(polygon.vertices.size());\n\
    \    for (const Point<T>& point : polygon.vertices) {\n        scaled.vertices.push_back(point\
    \ * scalar);\n    }\n    scaled.filled = polygon.filled;\n    return scaled;\n\
    }\n\ntemplate <typename Scalar, Coordinate T>\nrequires (std::is_arithmetic_v<Scalar>\
    \ || Coordinate<Scalar>)\nPolygon<std::common_type_t<T, Scalar>> operator*(\n\
    \    Scalar scalar,\n    const Polygon<T>& polygon\n) {\n    return polygon *\
    \ scalar;\n}\n\nstruct ParameterInterval {\n    long double begin = 0.0L;\n  \
    \  long double end = 0.0L;\n};\n\ntemplate <Coordinate T>\nconstexpr Point<long\
    \ double> centroid(\n    const std::array<Point<T>, 3>& triangle\n) {\n    return\
    \ Point<long double>(\n        (\n            static_cast<long double>(triangle[0].x)\
    \ +\n            static_cast<long double>(triangle[1].x) +\n            static_cast<long\
    \ double>(triangle[2].x)\n        ) / 3,\n        (\n            static_cast<long\
    \ double>(triangle[0].y) +\n            static_cast<long double>(triangle[1].y)\
    \ +\n            static_cast<long double>(triangle[2].y)\n        ) / 3\n    );\n\
    }\n\nnamespace polygon_detail {\n\ntemplate <Coordinate T>\nstd::vector<Point<T>>\
    \ clean_polygon_vertices(\n    std::vector<Point<T>> polygon,\n    long double\
    \ eps\n) {\n    if (\n        polygon.size() >= 2 &&\n        polygon.front()\
    \ == polygon.back()\n    ) {\n        polygon.pop_back();\n    }\n\n    std::vector<Point<T>>\
    \ deduplicated;\n    for (const Point<T>& point : polygon) {\n        if (deduplicated.empty()\
    \ || deduplicated.back() != point) {\n            deduplicated.push_back(point);\n\
    \        }\n    }\n    if (\n        deduplicated.size() >= 2 &&\n        deduplicated.front()\
    \ == deduplicated.back()\n    ) {\n        deduplicated.pop_back();\n    }\n\n\
    \    bool changed = true;\n    while (changed && deduplicated.size() >= 3) {\n\
    \        changed = false;\n        std::vector<Point<T>> cleaned;\n        std::size_t\
    \ size = deduplicated.size();\n        for (std::size_t index = 0; index < size;\
    \ ++index) {\n            const Point<T>& previous =\n                deduplicated[(index\
    \ + size - 1) % size];\n            const Point<T>& current = deduplicated[index];\n\
    \            const Point<T>& next =\n                deduplicated[(index + 1)\
    \ % size];\n            if (\n                orientation(previous, current, next,\
    \ eps) == 0 &&\n                sign<T>(dot(current - previous, next - current),\
    \ eps) >= 0\n            ) {\n                changed = true;\n            } else\
    \ {\n                cleaned.push_back(current);\n            }\n        }\n \
    \       deduplicated = std::move(cleaned);\n    }\n    return deduplicated;\n\
    }\n\ntemplate <Coordinate T>\nbool in_ccw_triangle(\n    const Point<T>& point,\n\
    \    const Point<T>& first,\n    const Point<T>& second,\n    const Point<T>&\
    \ third,\n    long double eps\n) {\n    return\n        orientation(first, second,\
    \ point, eps) >= 0 &&\n        orientation(second, third, point, eps) >= 0 &&\n\
    \        orientation(third, first, point, eps) >= 0;\n}\n\n}  // namespace polygon_detail\n\
    \ntemplate <PointRecord P>\nwide_type<typename P::coordinate_type> polygon_area2(const\
    \ std::vector<P>& polygon) {\n    using T = typename P::coordinate_type;\n   \
    \ wide_type<T> result = 0;\n    std::size_t n = polygon.size();\n    for (std::size_t\
    \ i = 0; i < n; i++) {\n        result += cross(polygon[i], polygon[(i + 1) %\
    \ n]);\n    }\n    return result;\n}\n\ntemplate <Coordinate T>\nwide_type<T>\
    \ polygon_area2(const std::vector<Point<T>>& polygon) {\n    return polygon_area2<Point<T>>(polygon);\n\
    }\n\ntemplate <PointRecord P>\nlong double polygon_area(const std::vector<P>&\
    \ polygon) {\n    return std::fabs(static_cast<long double>(polygon_area2(polygon)))\
    \ / 2;\n}\n\ntemplate <Coordinate T>\nlong double polygon_area(const std::vector<Point<T>>&\
    \ polygon) {\n    return polygon_area<Point<T>>(polygon);\n}\n\ntemplate <PointRecord\
    \ P>\nstd::optional<Point<long double>> polygon_centroid(\n    const std::vector<P>&\
    \ polygon,\n    long double eps = 1e-12L\n) {\n    using T = typename P::coordinate_type;\n\
    \    if (polygon.size() < 3) return std::nullopt;\n\n    wide_type<T> signed_area2\
    \ = polygon_area2(polygon);\n    if (sign<T>(signed_area2, eps) == 0) return std::nullopt;\n\
    \n    long double x_numerator = 0;\n    long double y_numerator = 0;\n    std::size_t\
    \ size = polygon.size();\n    for (std::size_t index = 0; index < size; ++index)\
    \ {\n        const Point<T>& current = polygon[index];\n        const Point<T>&\
    \ next = polygon[(index + 1) % size];\n        long double weight = static_cast<long\
    \ double>(cross(current, next));\n        x_numerator +=\n            (static_cast<long\
    \ double>(current.x) +\n             static_cast<long double>(next.x)) *\n   \
    \         weight;\n        y_numerator +=\n            (static_cast<long double>(current.y)\
    \ +\n             static_cast<long double>(next.y)) *\n            weight;\n \
    \   }\n    long double denominator =\n        3.0L * static_cast<long double>(signed_area2);\n\
    \    return Point<long double>(\n        x_numerator / denominator,\n        y_numerator\
    \ / denominator\n    );\n}\n\ntemplate <Coordinate T>\nstd::optional<Point<long\
    \ double>> polygon_centroid(\n    const std::vector<Point<T>>& polygon,\n    long\
    \ double eps = 1e-12L\n) {\n    return polygon_centroid<Point<T>>(polygon, eps);\n\
    }\n\ntemplate <Coordinate T>\nstd::optional<Point<long double>> centroid(\n  \
    \  const std::vector<Point<T>>& polygon,\n    long double eps = 1e-12L\n) {\n\
    \    return polygon_centroid(polygon, eps);\n}\n\ntemplate <Coordinate T>\nstd::optional<Point<long\
    \ double>> polygon_center_of_gravity(\n    const std::vector<Point<T>>& polygon,\n\
    \    long double eps = 1e-12L\n) {\n    return polygon_centroid(polygon, eps);\n\
    }\n\nnamespace polygon_detail {\n\n// Lexicographic event order is an infinitesimal\
    \ shear of the plane.\n// Vertical edges need no special events or division.\n\
    template <PointRecord P>\nbool simple_sweep(const std::vector<P>& polygon) {\n\
    \    using T = typename P::coordinate_type;\n    const std::size_t n = polygon.size();\n\
    \    auto point = [&](std::size_t i) -> const Point<T>& { return polygon[i]; };\n\
    \    std::vector<std::size_t> order(n);\n    std::iota(order.begin(), order.end(),\
    \ std::size_t(0));\n    std::sort(order.begin(), order.end(), [&](auto a, auto\
    \ b) { return point(a) < point(b); });\n    for (std::size_t i = 1; i < n; ++i)\
    \ {\n        if (point(order[i - 1]) == point(order[i])) return false;\n    }\n\
    \n    auto ends = [&](std::size_t i) {\n        return std::minmax(point(i), point((i\
    \ + 1) % n));\n    };\n    // Compare at the later left endpoint. Active edges\
    \ keep this order\n    // up to the first intersection, which is tested as soon\
    \ as its two\n    // edges become neighbors. At a shared start compare outgoing\
    \ slopes.\n    auto below = [&](std::size_t i, std::size_t j) {\n        auto\
    \ [a, b] = ends(i);\n        auto [c, d] = ends(j);\n        if (a < c) return\
    \ orientation(a, b, c) >= 0;\n        if (c < a) return orientation(c, d, a) <\
    \ 0;\n        return orientation(a, b, d) > 0;\n    };\n    auto conflict = [&](std::size_t\
    \ i, std::size_t j) {\n        std::size_t u = (i + 1) % n, v = (j + 1) % n;\n\
    \        if (u == j || v == i) return false;\n        return intersects(Segment<T>{point(i),\
    \ point(u)}, Segment<T>{point(j), point(v)});\n    };\n    std::set<std::size_t,\
    \ decltype(below)> active(below);\n    std::vector<typename decltype(active)::iterator>\
    \ position(n);\n    for (auto v : order) {\n        std::size_t prev = (v + n\
    \ - 1) % n;\n        for (auto i : {prev, v}) {\n            if (ends(i).second\
    \ != point(v)) continue;\n            auto next = active.erase(position[i]);\n\
    \            if (next != active.begin() && next != active.end() &&\n         \
    \       conflict(*std::prev(next), *next)) return false;\n        }\n        for\
    \ (auto i : {prev, v}) {\n            if (ends(i).first != point(v)) continue;\n\
    \            auto [it, inserted] = active.insert(i);\n            if (!inserted)\
    \ return false;\n            position[i] = it;\n            if (it != active.begin()\
    \ && conflict(*std::prev(it), i)) return false;\n            if (std::next(it)\
    \ != active.end() && conflict(i, *std::next(it))) return false;\n        }\n \
    \   }\n    return true;\n}\n\n}  // namespace polygon_detail\n\ntemplate <PointRecord\
    \ P>\nbool is_simple_polygon(\n    const std::vector<P>& polygon,\n    long double\
    \ eps = 1e-12L\n) {\n    using T = typename P::coordinate_type;\n    if (polygon.size()\
    \ < 3) return false;\n    std::size_t size = polygon.size();\n    for (std::size_t\
    \ index = 0; index < size; ++index) {\n        const Point<T>& previous = polygon[(index\
    \ + size - 1) % size];\n        const Point<T>& current = polygon[index];\n  \
    \      const Point<T>& next = polygon[(index + 1) % size];\n        if (current\
    \ == next) return false;\n        if (orientation(previous, current, next, eps)\
    \ == 0) {\n            if constexpr (ExactCoordinate<T>) {\n                if\
    \ ((previous < current) == (next < current)) return false;\n            } else\
    \ if (sign<T>(dot(current - previous, next - current), eps) < 0) {\n         \
    \       return false;\n            }\n        }\n    }\n    if constexpr (ExactCoordinate<T>)\
    \ return polygon_detail::simple_sweep(polygon);\n    // Epsilon comparisons do\
    \ not give a strict ordering for the sweep.\n    for (std::size_t first_index\
    \ = 0; first_index < size; ++first_index) {\n        Segment<T> first{\n     \
    \       polygon[first_index],\n            polygon[(first_index + 1) % size]\n\
    \        };\n        for (\n            std::size_t second_index = first_index\
    \ + 1;\n            second_index < size;\n            ++second_index\n       \
    \ ) {\n            bool adjacent =\n                second_index == first_index\
    \ + 1 ||\n                (first_index == 0 && second_index + 1 == size);\n  \
    \          if (adjacent) continue;\n\n            Segment<T> second{\n       \
    \         polygon[second_index],\n                polygon[(second_index + 1) %\
    \ size]\n            };\n            if (intersects(first, second, eps)) return\
    \ false;\n        }\n    }\n    return true;\n}\n\ntemplate <Coordinate T>\nbool\
    \ is_simple_polygon(\n    const std::vector<Point<T>>& polygon,\n    long double\
    \ eps = 1e-12L\n) {\n    return is_simple_polygon<Point<T>>(polygon, eps);\n}\n\
    \ntemplate <Coordinate T>\nstd::optional<std::vector<std::array<Point<T>, 3>>>\
    \ triangulate_polygon(\n    std::vector<Point<T>> polygon,\n    long double eps\
    \ = 1e-12L\n) {\n    polygon =\n        polygon_detail::clean_polygon_vertices(std::move(polygon),\
    \ eps);\n    if (polygon.size() < 3) return std::nullopt;\n\n    wide_type<T>\
    \ signed_area2 = polygon_area2(polygon);\n    if (sign<T>(signed_area2, eps) ==\
    \ 0) return std::nullopt;\n    if (!is_simple_polygon(polygon, eps)) return std::nullopt;\n\
    \    if (sign<T>(signed_area2, eps) < 0) {\n        std::reverse(polygon.begin(),\
    \ polygon.end());\n    }\n\n    std::vector<std::size_t> remaining(polygon.size());\n\
    \    for (std::size_t index = 0; index < polygon.size(); ++index) {\n        remaining[index]\
    \ = index;\n    }\n\n    std::vector<std::array<Point<T>, 3>> result;\n    result.reserve(polygon.size()\
    \ - 2);\n    while (remaining.size() > 3) {\n        bool found_ear = false;\n\
    \        std::size_t size = remaining.size();\n        for (std::size_t position\
    \ = 0; position < size; ++position) {\n            std::size_t previous_index\
    \ =\n                remaining[(position + size - 1) % size];\n            std::size_t\
    \ current_index = remaining[position];\n            std::size_t next_index =\n\
    \                remaining[(position + 1) % size];\n            const Point<T>&\
    \ previous = polygon[previous_index];\n            const Point<T>& current = polygon[current_index];\n\
    \            const Point<T>& next = polygon[next_index];\n            if (orientation(previous,\
    \ current, next, eps) <= 0) continue;\n\n            bool contains_vertex = false;\n\
    \            for (std::size_t other_index : remaining) {\n                if (\n\
    \                    other_index == previous_index ||\n                    other_index\
    \ == current_index ||\n                    other_index == next_index\n       \
    \         ) {\n                    continue;\n                }\n            \
    \    if (\n                    polygon_detail::in_ccw_triangle(\n            \
    \            polygon[other_index],\n                        previous,\n      \
    \                  current,\n                        next,\n                 \
    \       eps\n                    )\n                ) {\n                    contains_vertex\
    \ = true;\n                    break;\n                }\n            }\n    \
    \        if (contains_vertex) continue;\n\n            std::array<Point<T>, 3>\
    \ triangle;\n            triangle[0] = previous;\n            triangle[1] = current;\n\
    \            triangle[2] = next;\n            result.push_back(std::move(triangle));\n\
    \            remaining.erase(\n                remaining.begin() +\n         \
    \       static_cast<std::ptrdiff_t>(position)\n            );\n            found_ear\
    \ = true;\n            break;\n        }\n        if (!found_ear) return std::nullopt;\n\
    \    }\n\n    std::array<Point<T>, 3> triangle;\n    triangle[0] = polygon[remaining[0]];\n\
    \    triangle[1] = polygon[remaining[1]];\n    triangle[2] = polygon[remaining[2]];\n\
    \    if (orientation(triangle[0], triangle[1], triangle[2], eps) <= 0) {\n   \
    \     return std::nullopt;\n    }\n    result.push_back(std::move(triangle));\n\
    \    return result;\n}\n\ntemplate <PointRecord P>\nPointInPolygon point_in_polygon(\n\
    \    const std::vector<P>& polygon,\n    const Point<typename P::coordinate_type>&\
    \ point,\n    long double eps = 1e-12L\n) {\n    using T = typename P::coordinate_type;\n\
    \    bool inside = false;\n    std::size_t n = polygon.size();\n    for (std::size_t\
    \ i = 0; i < n; i++) {\n        const Point<T>& a = polygon[i];\n        const\
    \ Point<T>& b = polygon[(i + 1) % n];\n        if (on_segment(Segment<T>{a, b},\
    \ point, eps)) {\n            return PointInPolygon::Boundary;\n        }\n\n\
    \        if (a.y <= point.y) {\n            if (point.y < b.y && orientation(a,\
    \ b, point, eps) > 0) {\n                inside = !inside;\n            }\n  \
    \      } else if (b.y <= point.y && orientation(a, b, point, eps) < 0) {\n   \
    \         inside = !inside;\n        }\n    }\n    return inside ? PointInPolygon::Inside\
    \ : PointInPolygon::Outside;\n}\n\ntemplate <Coordinate T>\nPointInPolygon point_in_polygon(\n\
    \    const std::vector<Point<T>>& polygon,\n    const Point<T>& point,\n    long\
    \ double eps = 1e-12L\n) {\n    return point_in_polygon<Point<T>>(polygon, point,\
    \ eps);\n}\n\ntemplate <Coordinate T, Coordinate P>\nPointInPolygon point_in_polygon(\n\
    \    const Polygon<T>& polygon,\n    const Point<P>& point,\n    long double eps\
    \ = 1e-12L\n) {\n    assert(polygon.vertices.size() >= 3);\n    if constexpr (std::is_same_v<T,\
    \ P>) {\n        return point_in_polygon(polygon.vertices, point, eps);\n    }\
    \ else {\n        std::vector<Point<long double>> vertices;\n        vertices.reserve(polygon.vertices.size());\n\
    \        for (const Point<T>& vertex : polygon.vertices) {\n            vertices.emplace_back(vertex);\n\
    \        }\n        return point_in_polygon(vertices, Point<long double>(point),\
    \ eps);\n    }\n}\n\ntemplate <Coordinate T, Coordinate P>\nbool contains(\n \
    \   const Polygon<T>& polygon,\n    const Point<P>& point,\n    long double eps\
    \ = 1e-12L\n) {\n    const PointInPolygon relation = point_in_polygon(polygon,\
    \ point, eps);\n    return polygon.filled\n        ? relation != PointInPolygon::Outside\n\
    \        : relation == PointInPolygon::Boundary;\n}\n\nnamespace polygon_clip_detail\
    \ {\n\nstruct Event {\n    long double parameter;\n    bool toggle;\n};\n\ninline\
    \ bool close_parameter(\n    long double first,\n    long double second,\n   \
    \ long double eps\n) {\n    return std::fabs(first - second) <= eps * std::max({\n\
    \        1.0L,\n        std::fabs(first),\n        std::fabs(second)\n    });\n\
    }\n\ninline long double parameter_on_line(\n    const Point<long double>& origin,\n\
    \    const Point<long double>& direction,\n    const Point<long double>& point\n\
    ) {\n    return dot(point - origin, direction) / dot(direction, direction);\n\
    }\n\ninline std::vector<Event> grouped_events(\n    std::vector<Event> events,\n\
    \    long double eps\n) {\n    std::sort(\n        events.begin(),\n        events.end(),\n\
    \        [](const Event& first, const Event& second) {\n            return first.parameter\
    \ < second.parameter;\n        }\n    );\n    std::vector<Event> result;\n   \
    \ for (const Event& event : events) {\n        if (\n            result.empty()\
    \ ||\n            !close_parameter(result.back().parameter, event.parameter, eps)\n\
    \        ) {\n            result.push_back(event);\n        } else {\n       \
    \     result.back().toggle = result.back().toggle != event.toggle;\n        }\n\
    \    }\n    return result;\n}\n\ninline std::vector<ParameterInterval> merge_intervals(\n\
    \    std::vector<ParameterInterval> intervals,\n    long double eps\n) {\n   \
    \ for (ParameterInterval& interval : intervals) {\n        if (interval.end <\
    \ interval.begin) {\n            std::swap(interval.begin, interval.end);\n  \
    \      }\n    }\n    std::sort(\n        intervals.begin(),\n        intervals.end(),\n\
    \        [](const ParameterInterval& first, const ParameterInterval& second) {\n\
    \            if (first.begin != second.begin) return first.begin < second.begin;\n\
    \            return first.end < second.end;\n        }\n    );\n    std::vector<ParameterInterval>\
    \ result;\n    for (const ParameterInterval& interval : intervals) {\n       \
    \ if (\n            result.empty() ||\n            interval.begin > result.back().end\
    \ + eps * std::max({\n                1.0L,\n                std::fabs(interval.begin),\n\
    \                std::fabs(result.back().end)\n            })\n        ) {\n \
    \           result.push_back(interval);\n        } else if (result.back().end\
    \ < interval.end) {\n            result.back().end = interval.end;\n        }\n\
    \    }\n    return result;\n}\n\ntemplate <Coordinate T>\nstd::vector<ParameterInterval>\
    \ clip_line(\n    const Point<long double>& origin,\n    const Point<long double>&\
    \ direction,\n    const Polygon<T>& polygon,\n    long double eps\n) {\n    assert(polygon.vertices.size()\
    \ >= 3);\n    assert(direction != Point<long double>());\n    std::vector<Event>\
    \ events;\n    std::vector<ParameterInterval> intervals;\n    events.reserve(polygon.vertices.size()\
    \ * 2);\n    intervals.reserve(polygon.vertices.size());\n\n    const Line<long\
    \ double> line{origin, origin + direction};\n    for (std::size_t index = 0; index\
    \ < polygon.vertices.size(); ++index) {\n        const Point<long double> first(polygon.vertices[index]);\n\
    \        const Point<long double> second(\n            polygon.vertices[(index\
    \ + 1) % polygon.vertices.size()]\n        );\n        assert(first != second);\n\
    \        const Segment<long double> edge{first, second};\n        const LinearIntersection\
    \ intersection =\n            linear_intersection(line, edge, eps);\n        if\
    \ (intersection.kind == LinearIntersectionKind::Empty) continue;\n        if (intersection.kind\
    \ == LinearIntersectionKind::Segment) {\n            intervals.push_back(ParameterInterval{\n\
    \                parameter_on_line(origin, direction, intersection.first),\n \
    \               parameter_on_line(origin, direction, intersection.second)\n  \
    \          });\n            continue;\n        }\n        assert(intersection.kind\
    \ == LinearIntersectionKind::Point);\n        const Point<long double> point =\
    \ intersection.first;\n        const Point<long double> edge_direction = second\
    \ - first;\n        const long double edge_parameter =\n            dot(point\
    \ - first, edge_direction) /\n            dot(edge_direction, edge_direction);\n\
    \        bool toggle = false;\n        if (edge_parameter <= eps) {\n        \
    \    toggle = orientation(line.a, line.b, second, eps) > 0;\n        } else if\
    \ (edge_parameter >= 1.0L - eps) {\n            toggle = orientation(line.a, line.b,\
    \ first, eps) > 0;\n        } else {\n            toggle = true;\n        }\n\
    \        events.push_back(Event{\n            parameter_on_line(origin, direction,\
    \ point),\n            toggle\n        });\n    }\n\n    const std::vector<Event>\
    \ grouped = grouped_events(std::move(events), eps);\n    if (polygon.filled) {\n\
    \        bool inside = false;\n        for (std::size_t index = 0; index < grouped.size();\
    \ ++index) {\n            if (index > 0 && inside) {\n                intervals.push_back(ParameterInterval{\n\
    \                    grouped[index - 1].parameter,\n                    grouped[index].parameter\n\
    \                });\n            }\n            intervals.push_back(ParameterInterval{\n\
    \                grouped[index].parameter,\n                grouped[index].parameter\n\
    \            });\n            inside = inside != grouped[index].toggle;\n    \
    \    }\n    } else {\n        for (const Event& event : grouped) {\n         \
    \   intervals.push_back(ParameterInterval{\n                event.parameter,\n\
    \                event.parameter\n            });\n        }\n    }\n    return\
    \ merge_intervals(std::move(intervals), eps);\n}\n\ninline std::vector<ParameterInterval>\
    \ restrict_domain(\n    const std::vector<ParameterInterval>& intervals,\n   \
    \ long double lower,\n    long double upper,\n    long double eps\n) {\n    std::vector<ParameterInterval>\
    \ result;\n    result.reserve(intervals.size());\n    for (const ParameterInterval&\
    \ interval : intervals) {\n        long double begin = std::max(interval.begin,\
    \ lower);\n        long double end = std::min(interval.end, upper);\n        if\
    \ (\n            end < begin &&\n            !close_parameter(begin, end, eps)\n\
    \        ) {\n            continue;\n        }\n        if (end < begin) {\n \
    \           const long double middle = (begin + end) / 2.0L;\n            begin\
    \ = middle;\n            end = middle;\n        }\n        result.push_back(ParameterInterval{begin,\
    \ end});\n    }\n    return merge_intervals(std::move(result), eps);\n}\n\ninline\
    \ std::vector<Event> grouped_circle_events(\n    std::vector<Event> events,\n\
    \    long double eps\n) {\n    std::vector<Event> result = grouped_events(std::move(events),\
    \ eps);\n    const long double full = 2.0L * std::numbers::pi_v<long double>;\n\
    \    if (\n        result.size() >= 2 &&\n        close_parameter(result.front().parameter\
    \ + full,\n                        result.back().parameter, eps)\n    ) {\n  \
    \      result.front().parameter = 0.0L;\n        result.front().toggle =\n   \
    \         result.front().toggle != result.back().toggle;\n        result.pop_back();\n\
    \    }\n    return result;\n}\n\ntemplate <Coordinate C, Coordinate T>\nstd::vector<AngularCoverage>\
    \ clip_circle(\n    const Circle<C>& circle,\n    const Polygon<T>& polygon,\n\
    \    long double eps\n) {\n    assert(circle.radius >= 0);\n    assert(polygon.vertices.size()\
    \ >= 3);\n    if (circle.radius == 0) {\n        return contains(polygon, circle.center,\
    \ eps)\n            ? std::vector<AngularCoverage>{AngularCoverage{\n        \
    \          AngularCoverageKind::Point,\n                  0.0L,\n            \
    \      0.0L\n              }}\n            : std::vector<AngularCoverage>();\n\
    \    }\n\n    std::vector<Event> events;\n    events.reserve(polygon.vertices.size()\
    \ * 2);\n    for (std::size_t index = 0; index < polygon.vertices.size(); ++index)\
    \ {\n        const Point<long double> first(polygon.vertices[index]);\n      \
    \  const Point<long double> second(\n            polygon.vertices[(index + 1)\
    \ % polygon.vertices.size()]\n        );\n        assert(first != second);\n \
    \       const Point<long double> direction = second - first;\n        const Segment<long\
    \ double> edge{first, second};\n        const CircleLinearIntersection intersection\
    \ =\n            circle_boundary_intersection(circle, edge, eps);\n        for\
    \ (\n            int contact_index = 0;\n            contact_index < intersection.contact_count;\n\
    \            ++contact_index\n        ) {\n            const CircleLinearContact&\
    \ contact =\n                intersection.contacts[contact_index];\n         \
    \   const Point<long double> radial =\n                contact.point - Point<long\
    \ double>(circle.center);\n            bool toggle = false;\n            if (contact.linear_parameter\
    \ <= eps) {\n                toggle = predicate_detail::dot_sign<false>(\n   \
    \                 radial.x,\n                    radial.y,\n                 \
    \   direction.x,\n                    direction.y,\n                    eps\n\
    \                ) < 0;\n            } else if (contact.linear_parameter >= 1.0L\
    \ - eps) {\n                toggle = predicate_detail::dot_sign<false>(\n    \
    \                radial.x,\n                    radial.y,\n                  \
    \  -direction.x,\n                    -direction.y,\n                    eps\n\
    \                ) < 0;\n            } else {\n                toggle = predicate_detail::dot_sign<false>(\n\
    \                    radial.x,\n                    radial.y,\n              \
    \      direction.x,\n                    direction.y,\n                    eps\n\
    \                ) != 0;\n            }\n            events.push_back(Event{contact.circle_argument,\
    \ toggle});\n        }\n    }\n\n    const std::vector<Event> grouped =\n    \
    \    grouped_circle_events(std::move(events), eps);\n    const long double full\
    \ = 2.0L * std::numbers::pi_v<long double>;\n    if (grouped.empty()) {\n    \
    \    return contains(polygon, circle_point_at(circle, 0.0L), eps)\n          \
    \  ? std::vector<AngularCoverage>{AngularCoverage{\n                  AngularCoverageKind::Full,\n\
    \                  0.0L,\n                  full\n              }}\n         \
    \   : std::vector<AngularCoverage>();\n    }\n\n    std::vector<bool> inside_gap(grouped.size(),\
    \ false);\n    if (polygon.filled) {\n        const long double wrap_middle =\
    \ normalize_circle_argument(\n            (grouped.back().parameter + grouped.front().parameter\
    \ + full) /\n            2.0L\n        );\n        bool inside = point_in_polygon(\n\
    \            polygon,\n            circle_point_at(circle, wrap_middle),\n   \
    \         eps\n        ) != PointInPolygon::Outside;\n        for (std::size_t\
    \ index = 0; index < grouped.size(); ++index) {\n            inside = inside !=\
    \ grouped[index].toggle;\n            inside_gap[index] = inside;\n        }\n\
    \    }\n\n    if (\n        polygon.filled &&\n        std::all_of(\n        \
    \    inside_gap.begin(),\n            inside_gap.end(),\n            [](bool inside)\
    \ { return inside; }\n        )\n    ) {\n        return {AngularCoverage{AngularCoverageKind::Full,\
    \ 0.0L, full}};\n    }\n\n    std::vector<AngularCoverage> result;\n    for (std::size_t\
    \ index = 0; index < grouped.size(); ++index) {\n        const std::size_t previous\
    \ =\n            (index + grouped.size() - 1) % grouped.size();\n        if (!inside_gap[previous]\
    \ && !inside_gap[index]) {\n            result.push_back(AngularCoverage{\n  \
    \              AngularCoverageKind::Point,\n                grouped[index].parameter,\n\
    \                grouped[index].parameter\n            });\n        }\n      \
    \  if (!inside_gap[previous] && inside_gap[index]) {\n            std::size_t\
    \ finish = index;\n            while (inside_gap[finish]) {\n                finish\
    \ = (finish + 1) % grouped.size();\n            }\n            long double end\
    \ = grouped[finish].parameter;\n            if (end <= grouped[index].parameter)\
    \ end += full;\n            result.push_back(AngularCoverage{\n              \
    \  AngularCoverageKind::Arc,\n                grouped[index].parameter,\n    \
    \            end\n            });\n        }\n    }\n    std::sort(\n        result.begin(),\n\
    \        result.end(),\n        [](const AngularCoverage& first, const AngularCoverage&\
    \ second) {\n            return first.begin < second.begin;\n        }\n    );\n\
    \    return result;\n}\n\n}  // namespace polygon_clip_detail\n\ntemplate <Coordinate\
    \ L, Coordinate T>\nstd::vector<ParameterInterval> clip(\n    const Line<L>& line,\n\
    \    const Polygon<T>& polygon,\n    long double eps = 1e-12L\n) {\n    assert(line.a\
    \ != line.b);\n    assert(eps >= 0.0L);\n    const Point<long double> origin(line.a);\n\
    \    const Point<long double> direction =\n        Point<long double>(line.b)\
    \ - origin;\n    return polygon_clip_detail::clip_line(\n        origin,\n   \
    \     direction,\n        polygon,\n        eps\n    );\n}\n\ntemplate <Coordinate\
    \ R, Coordinate T>\nstd::vector<ParameterInterval> clip(\n    const Ray<R>& ray,\n\
    \    const Polygon<T>& polygon,\n    long double eps = 1e-12L\n) {\n    assert(ray.origin\
    \ != ray.through);\n    assert(eps >= 0.0L);\n    const Point<long double> origin(ray.origin);\n\
    \    const Point<long double> direction =\n        Point<long double>(ray.through)\
    \ - origin;\n    return polygon_clip_detail::restrict_domain(\n        polygon_clip_detail::clip_line(origin,\
    \ direction, polygon, eps),\n        0.0L,\n        std::numeric_limits<long double>::infinity(),\n\
    \        eps\n    );\n}\n\ntemplate <Coordinate S, Coordinate T>\nstd::vector<ParameterInterval>\
    \ clip(\n    const Segment<S>& segment,\n    const Polygon<T>& polygon,\n    long\
    \ double eps = 1e-12L\n) {\n    assert(eps >= 0.0L);\n    if (segment.a == segment.b)\
    \ {\n        return contains(polygon, segment.a, eps)\n            ? std::vector<ParameterInterval>{ParameterInterval{0.0L,\
    \ 0.0L}}\n            : std::vector<ParameterInterval>();\n    }\n    const Point<long\
    \ double> origin(segment.a);\n    const Point<long double> direction =\n     \
    \   Point<long double>(segment.b) - origin;\n    return polygon_clip_detail::restrict_domain(\n\
    \        polygon_clip_detail::clip_line(origin, direction, polygon, eps),\n  \
    \      0.0L,\n        1.0L,\n        eps\n    );\n}\n\ntemplate <Coordinate C,\
    \ Coordinate T>\nstd::vector<AngularCoverage> clip(\n    const Circle<C>& circle,\n\
    \    const Polygon<T>& polygon,\n    long double eps = 1e-12L\n) {\n    assert(eps\
    \ >= 0.0L);\n    return polygon_clip_detail::clip_circle(circle, polygon, eps);\n\
    }\n\ntemplate <Coordinate T>\nbool intersects(\n    const Ray<T>& ray,\n    const\
    \ std::vector<Point<T>>& polygon,\n    long double eps = 1e-12L\n) {\n    assert(polygon.size()\
    \ >= 3);\n    if (point_in_polygon(polygon, ray.origin, eps) != PointInPolygon::Outside)\
    \ {\n        return true;\n    }\n    Polygon<T> region{polygon};\n    return\
    \ !clip(ray, region, eps).empty();\n}\n\ntemplate <Coordinate T>\nbool intersects(\n\
    \    const std::vector<Point<T>>& polygon,\n    const Ray<T>& ray,\n    long double\
    \ eps = 1e-12L\n) {\n    return intersects(ray, polygon, eps);\n}\n\ntemplate\
    \ <Coordinate T>\nlong double distance(\n    const Ray<T>& ray,\n    const std::vector<Point<T>>&\
    \ polygon\n) {\n    assert(polygon.size() >= 3);\n    if (intersects(ray, polygon))\
    \ return 0;\n    long double result = std::numeric_limits<long double>::infinity();\n\
    \    std::size_t size = polygon.size();\n    for (std::size_t index = 0; index\
    \ < size; ++index) {\n        result = std::min(\n            result,\n      \
    \      distance(\n                ray,\n                Segment<T>{\n        \
    \            polygon[index],\n                    polygon[(index + 1) % size]\n\
    \                }\n            )\n        );\n    }\n    return result;\n}\n\n\
    template <Coordinate T>\nlong double distance(\n    const std::vector<Point<T>>&\
    \ polygon,\n    const Ray<T>& ray\n) {\n    return distance(ray, polygon);\n}\n\
    \ntemplate <Coordinate T>\nbool intersects(\n    const std::vector<Point<T>>&\
    \ first,\n    const std::vector<Point<T>>& second,\n    long double eps = 1e-12L\n\
    ) {\n    assert(first.size() >= 3);\n    assert(second.size() >= 3);\n    std::size_t\
    \ first_size = first.size();\n    std::size_t second_size = second.size();\n \
    \   for (\n        std::size_t first_index = 0;\n        first_index < first_size;\n\
    \        ++first_index\n    ) {\n        Segment<T> first_edge{\n            first[first_index],\n\
    \            first[(first_index + 1) % first_size]\n        };\n        for (\n\
    \            std::size_t second_index = 0;\n            second_index < second_size;\n\
    \            ++second_index\n        ) {\n            Segment<T> second_edge{\n\
    \                second[second_index],\n                second[(second_index +\
    \ 1) % second_size]\n            };\n            if (intersects(first_edge, second_edge,\
    \ eps)) return true;\n        }\n    }\n    return\n        point_in_polygon(first,\
    \ second.front(), eps) !=\n            PointInPolygon::Outside ||\n        point_in_polygon(second,\
    \ first.front(), eps) !=\n            PointInPolygon::Outside;\n}\n\ntemplate\
    \ <Coordinate T>\nlong double distance(\n    const std::vector<Point<T>>& first,\n\
    \    const std::vector<Point<T>>& second\n) {\n    assert(first.size() >= 3);\n\
    \    assert(second.size() >= 3);\n    if (intersects(first, second)) return 0;\n\
    \n    long double result = std::numeric_limits<long double>::infinity();\n   \
    \ std::size_t first_size = first.size();\n    std::size_t second_size = second.size();\n\
    \    for (\n        std::size_t first_index = 0;\n        first_index < first_size;\n\
    \        ++first_index\n    ) {\n        Segment<T> first_edge{\n            first[first_index],\n\
    \            first[(first_index + 1) % first_size]\n        };\n        for (\n\
    \            std::size_t second_index = 0;\n            second_index < second_size;\n\
    \            ++second_index\n        ) {\n            Segment<T> second_edge{\n\
    \                second[second_index],\n                second[(second_index +\
    \ 1) % second_size]\n            };\n            result = std::min(result, distance(first_edge,\
    \ second_edge));\n        }\n    }\n    return result;\n}\n\ntemplate <Coordinate\
    \ T>\nwide_type<T> polygon_area2(const Polygon<T>& polygon) {\n    return polygon_area2(polygon.vertices);\n\
    }\n\ntemplate <Coordinate T>\nlong double polygon_area(const Polygon<T>& polygon)\
    \ {\n    return polygon_area(polygon.vertices);\n}\n\ntemplate <Coordinate T>\n\
    std::optional<Point<long double>> polygon_centroid(\n    const Polygon<T>& polygon,\n\
    \    long double eps = 1e-12L\n) {\n    return polygon_centroid(polygon.vertices,\
    \ eps);\n}\n\ntemplate <Coordinate T>\nstd::optional<Point<long double>> centroid(\n\
    \    const Polygon<T>& polygon,\n    long double eps = 1e-12L\n) {\n    return\
    \ polygon_centroid(polygon.vertices, eps);\n}\n\nnamespace polygon_detail {\n\n\
    template <Coordinate T>\nSegment<long double> edge(const Polygon<T>& polygon,\
    \ std::size_t index) {\n    return Segment<long double>{\n        Point<long double>(polygon.vertices[index]),\n\
    \        Point<long double>(\n            polygon.vertices[(index + 1) % polygon.vertices.size()]\n\
    \        )\n    };\n}\n\ntemplate <Coordinate T>\nClosestPoints closest_boundary_point(\n\
    \    const Polygon<T>& polygon,\n    const Point<long double>& point\n) {\n  \
    \  assert(polygon.vertices.size() >= 3);\n    ClosestPoints result = closest_points(edge(polygon,\
    \ 0), point);\n    for (std::size_t index = 1; index < polygon.vertices.size();\
    \ ++index) {\n        closest_points_detail::consider(\n            result,\n\
    \            closest_points(edge(polygon, index), point)\n        );\n    }\n\
    \    return result;\n}\n\ntemplate <Coordinate T, class Object>\nClosestPoints\
    \ closest_boundary_object(\n    const Polygon<T>& polygon,\n    const Object&\
    \ object\n) {\n    assert(polygon.vertices.size() >= 3);\n    ClosestPoints result\
    \ = closest_points(edge(polygon, 0), object);\n    for (std::size_t index = 1;\
    \ index < polygon.vertices.size(); ++index) {\n        closest_points_detail::consider(\n\
    \            result,\n            closest_points(edge(polygon, index), object)\n\
    \        );\n    }\n    return result;\n}\n\ntemplate <Coordinate A, Coordinate\
    \ B>\nClosestPoints closest_boundaries(\n    const Polygon<A>& first,\n    const\
    \ Polygon<B>& second\n) {\n    assert(first.vertices.size() >= 3);\n    assert(second.vertices.size()\
    \ >= 3);\n    ClosestPoints result = closest_points(edge(first, 0), edge(second,\
    \ 0));\n    for (\n        std::size_t first_index = 0;\n        first_index <\
    \ first.vertices.size();\n        ++first_index\n    ) {\n        for (\n    \
    \        std::size_t second_index = 0;\n            second_index < second.vertices.size();\n\
    \            ++second_index\n        ) {\n            closest_points_detail::consider(\n\
    \                result,\n                closest_points(\n                  \
    \  edge(first, first_index),\n                    edge(second, second_index)\n\
    \                )\n            );\n        }\n    }\n    return result;\n}\n\n\
    }  // namespace polygon_detail\n\ntemplate <Coordinate T, Coordinate P>\nClosestPoints\
    \ closest_points(\n    const Polygon<T>& polygon,\n    const Point<P>& point,\n\
    \    long double eps = 1e-12L\n) {\n    assert(polygon.vertices.size() >= 3);\n\
    \    const Point<long double> converted(point);\n    if (polygon.filled && contains(polygon,\
    \ point, eps)) {\n        return ClosestPoints{converted, converted};\n    }\n\
    \    return polygon_detail::closest_boundary_point(polygon, converted);\n}\n\n\
    template <Coordinate P, Coordinate T>\nClosestPoints closest_points(\n    const\
    \ Point<P>& point,\n    const Polygon<T>& polygon,\n    long double eps = 1e-12L\n\
    ) {\n    return closest_points_detail::reversed(\n        closest_points(polygon,\
    \ point, eps)\n    );\n}\n\ntemplate <Coordinate T, Coordinate S>\nClosestPoints\
    \ closest_points(\n    const Polygon<T>& polygon,\n    const Segment<S>& segment,\n\
    \    long double eps = 1e-12L\n) {\n    assert(polygon.vertices.size() >= 3);\n\
    \    const Segment<long double> converted{\n        Point<long double>(segment.a),\n\
    \        Point<long double>(segment.b)\n    };\n    if (polygon.filled) {\n  \
    \      if (contains(polygon, segment.a, eps)) {\n            const Point<long\
    \ double> point(segment.a);\n            return ClosestPoints{point, point};\n\
    \        }\n        if (contains(polygon, segment.b, eps)) {\n            const\
    \ Point<long double> point(segment.b);\n            return ClosestPoints{point,\
    \ point};\n        }\n    }\n    return polygon_detail::closest_boundary_object(polygon,\
    \ converted);\n}\n\ntemplate <Coordinate S, Coordinate T>\nClosestPoints closest_points(\n\
    \    const Segment<S>& segment,\n    const Polygon<T>& polygon,\n    long double\
    \ eps = 1e-12L\n) {\n    return closest_points_detail::reversed(\n        closest_points(polygon,\
    \ segment, eps)\n    );\n}\n\ntemplate <Coordinate T, Coordinate R>\nClosestPoints\
    \ closest_points(\n    const Polygon<T>& polygon,\n    const Ray<R>& ray,\n  \
    \  long double eps = 1e-12L\n) {\n    assert(polygon.vertices.size() >= 3);\n\
    \    const Ray<long double> converted{\n        Point<long double>(ray.origin),\n\
    \        Point<long double>(ray.through)\n    };\n    if (polygon.filled && contains(polygon,\
    \ ray.origin, eps)) {\n        const Point<long double> point(ray.origin);\n \
    \       return ClosestPoints{point, point};\n    }\n    return polygon_detail::closest_boundary_object(polygon,\
    \ converted);\n}\n\ntemplate <Coordinate R, Coordinate T>\nClosestPoints closest_points(\n\
    \    const Ray<R>& ray,\n    const Polygon<T>& polygon,\n    long double eps =\
    \ 1e-12L\n) {\n    return closest_points_detail::reversed(\n        closest_points(polygon,\
    \ ray, eps)\n    );\n}\n\ntemplate <Coordinate A, Coordinate B>\nClosestPoints\
    \ closest_points(\n    const Polygon<A>& first,\n    const Polygon<B>& second,\n\
    \    long double eps = 1e-12L\n) {\n    assert(first.vertices.size() >= 3);\n\
    \    assert(second.vertices.size() >= 3);\n    ClosestPoints result = polygon_detail::closest_boundaries(first,\
    \ second);\n    if (geometry::distance(result.first, result.second) <= eps) return\
    \ result;\n\n    if (first.filled) {\n        for (const Point<B>& vertex : second.vertices)\
    \ {\n            if (contains(first, vertex, eps)) {\n                const Point<long\
    \ double> point(vertex);\n                return ClosestPoints{point, point};\n\
    \            }\n        }\n    }\n    if (second.filled) {\n        for (const\
    \ Point<A>& vertex : first.vertices) {\n            if (contains(second, vertex,\
    \ eps)) {\n                const Point<long double> point(vertex);\n         \
    \       return ClosestPoints{point, point};\n            }\n        }\n    }\n\
    \    return result;\n}\n\ntemplate <Coordinate C, Coordinate T>\nClosestPoints\
    \ closest_points(\n    const Circle<C>& circle,\n    const Polygon<T>& polygon,\n\
    \    long double eps = 1e-12L\n) {\n    assert(polygon.vertices.size() >= 3);\n\
    \    ClosestPoints result = closest_points(\n        circle,\n        polygon_detail::edge(polygon,\
    \ 0),\n        eps\n    );\n    for (std::size_t index = 1; index < polygon.vertices.size();\
    \ ++index) {\n        closest_points_detail::consider(\n            result,\n\
    \            closest_points(circle, polygon_detail::edge(polygon, index), eps)\n\
    \        );\n    }\n    if (geometry::distance(result.first, result.second) <=\
    \ eps) return result;\n\n    if (polygon.filled) {\n        Point<long double>\
    \ member(circle.center);\n        if (!circle.filled) {\n            member =\
    \ circle_detail::point_toward(circle, member);\n        }\n        if (contains(polygon,\
    \ member, eps)) {\n            return ClosestPoints{member, member};\n       \
    \ }\n    }\n    return result;\n}\n\ntemplate <Coordinate T, Coordinate C>\nClosestPoints\
    \ closest_points(\n    const Polygon<T>& polygon,\n    const Circle<C>& circle,\n\
    \    long double eps = 1e-12L\n) {\n    return closest_points_detail::reversed(\n\
    \        closest_points(circle, polygon, eps)\n    );\n}\n\ntemplate <Coordinate\
    \ T, Coordinate P>\nbool intersects(\n    const Polygon<T>& polygon,\n    const\
    \ Point<P>& point,\n    long double eps = 1e-12L\n) {\n    return contains(polygon,\
    \ point, eps);\n}\n\ntemplate <Coordinate P, Coordinate T>\nbool intersects(\n\
    \    const Point<P>& point,\n    const Polygon<T>& polygon,\n    long double eps\
    \ = 1e-12L\n) {\n    return intersects(polygon, point, eps);\n}\n\ntemplate <Coordinate\
    \ T, Coordinate S>\nbool intersects(\n    const Polygon<T>& polygon,\n    const\
    \ Segment<S>& segment,\n    long double eps = 1e-12L\n) {\n    const ClosestPoints\
    \ result = closest_points(polygon, segment, eps);\n    return geometry::distance(result.first,\
    \ result.second) <= eps;\n}\n\ntemplate <Coordinate S, Coordinate T>\nbool intersects(\n\
    \    const Segment<S>& segment,\n    const Polygon<T>& polygon,\n    long double\
    \ eps = 1e-12L\n) {\n    return intersects(polygon, segment, eps);\n}\n\ntemplate\
    \ <Coordinate T, Coordinate R>\nbool intersects(\n    const Polygon<T>& polygon,\n\
    \    const Ray<R>& ray,\n    long double eps = 1e-12L\n) {\n    const ClosestPoints\
    \ result = closest_points(polygon, ray, eps);\n    return geometry::distance(result.first,\
    \ result.second) <= eps;\n}\n\ntemplate <Coordinate R, Coordinate T>\nbool intersects(\n\
    \    const Ray<R>& ray,\n    const Polygon<T>& polygon,\n    long double eps =\
    \ 1e-12L\n) {\n    return intersects(polygon, ray, eps);\n}\n\ntemplate <Coordinate\
    \ A, Coordinate B>\nbool intersects(\n    const Polygon<A>& first,\n    const\
    \ Polygon<B>& second,\n    long double eps = 1e-12L\n) {\n    const ClosestPoints\
    \ result = closest_points(first, second, eps);\n    return geometry::distance(result.first,\
    \ result.second) <= eps;\n}\n\ntemplate <Coordinate C, Coordinate T>\nbool intersects(\n\
    \    const Circle<C>& circle,\n    const Polygon<T>& polygon,\n    long double\
    \ eps = 1e-12L\n) {\n    const ClosestPoints result = closest_points(circle, polygon,\
    \ eps);\n    return geometry::distance(result.first, result.second) <= eps;\n\
    }\n\ntemplate <Coordinate T, Coordinate C>\nbool intersects(\n    const Polygon<T>&\
    \ polygon,\n    const Circle<C>& circle,\n    long double eps = 1e-12L\n) {\n\
    \    return intersects(circle, polygon, eps);\n}\n\ntemplate <Coordinate A, Coordinate\
    \ B>\nlong double distance(\n    const Polygon<A>& first,\n    const Polygon<B>&\
    \ second\n) {\n    const ClosestPoints result = closest_points(first, second);\n\
    \    return geometry::distance(result.first, result.second);\n}\n\ntemplate <Coordinate\
    \ C, Coordinate T>\nlong double distance(\n    const Circle<C>& circle,\n    const\
    \ Polygon<T>& polygon\n) {\n    const ClosestPoints result = closest_points(circle,\
    \ polygon);\n    return geometry::distance(result.first, result.second);\n}\n\n\
    template <Coordinate T, Coordinate C>\nlong double distance(\n    const Polygon<T>&\
    \ polygon,\n    const Circle<C>& circle\n) {\n    return distance(circle, polygon);\n\
    }\n\ntemplate <Coordinate C, Coordinate T>\nlong double circle_polygon_intersection_area(\n\
    \    const Circle<C>& circle,\n    const Polygon<T>& polygon,\n    long double\
    \ eps = 1e-12L\n) {\n    return circle_polygon_intersection_area(circle, polygon.vertices,\
    \ eps);\n}\n\ntemplate <Coordinate T, Coordinate P>\nlong double distance(\n \
    \   const Polygon<T>& polygon,\n    const Point<P>& point\n) {\n    const ClosestPoints\
    \ result = closest_points(polygon, point);\n    return geometry::distance(result.first,\
    \ result.second);\n}\n\ntemplate <Coordinate P, Coordinate T>\nlong double distance(\n\
    \    const Point<P>& point,\n    const Polygon<T>& polygon\n) {\n    return distance(polygon,\
    \ point);\n}\n\ntemplate <Coordinate T, Coordinate S>\nlong double distance(\n\
    \    const Polygon<T>& polygon,\n    const Segment<S>& segment\n) {\n    const\
    \ ClosestPoints result = closest_points(polygon, segment);\n    return geometry::distance(result.first,\
    \ result.second);\n}\n\ntemplate <Coordinate S, Coordinate T>\nlong double distance(\n\
    \    const Segment<S>& segment,\n    const Polygon<T>& polygon\n) {\n    return\
    \ distance(polygon, segment);\n}\n\ntemplate <Coordinate T, Coordinate R>\nlong\
    \ double distance(\n    const Polygon<T>& polygon,\n    const Ray<R>& ray\n) {\n\
    \    const ClosestPoints result = closest_points(polygon, ray);\n    return geometry::distance(result.first,\
    \ result.second);\n}\n\ntemplate <Coordinate R, Coordinate T>\nlong double distance(\n\
    \    const Ray<R>& ray,\n    const Polygon<T>& polygon\n) {\n    return distance(polygon,\
    \ ray);\n}\n\ntemplate <PointRecord P>\nrequires (!std::same_as<P, Point<typename\
    \ P::coordinate_type>>)\nstd::optional<Point<long double>> centroid(\n    const\
    \ std::vector<P>& polygon,\n    long double eps = 1e-12L\n) {\n    return polygon_centroid(polygon,\
    \ eps);\n}\n\ntemplate <PointRecord P>\nrequires (!std::same_as<P, Point<typename\
    \ P::coordinate_type>>)\nstd::optional<Point<long double>> polygon_center_of_gravity(\n\
    \    const std::vector<P>& polygon,\n    long double eps = 1e-12L\n) {\n    return\
    \ polygon_centroid(polygon, eps);\n}\n\n}  // namespace geometry\n}  // namespace\
    \ m1une\n\n\n#line 21 \"geometry/convex_decomposition.hpp\"\n\nnamespace m1une\
    \ {\nnamespace geometry {\n\nnamespace convex_decomposition_detail {\n\nusing\
    \ Index = std::size_t;\nusing IndexPolygon = std::vector<Index>;\n\nenum class\
    \ ExactPredicateWidth { Int128, Int256, Int512 };\n\ntemplate <std::integral T>\n\
    std::size_t coordinate_magnitude_bits(\n    const std::vector<Point<T>>& polygon\n\
    ) {\n    using Unsigned = std::make_unsigned_t<T>;\n    std::size_t result = 0;\n\
    \    auto update = [&](T coordinate) {\n        Unsigned magnitude = static_cast<Unsigned>(coordinate);\n\
    \        if constexpr (std::signed_integral<T>) {\n            if (coordinate\
    \ < 0) magnitude = Unsigned(0) - magnitude;\n        }\n        std::size_t bits\
    \ = 0;\n        while (magnitude != 0) {\n            ++bits;\n            magnitude\
    \ >>= 1;\n        }\n        result = std::max(result, bits);\n    };\n    for\
    \ (const Point<T>& point : polygon) {\n        update(point.x);\n        update(point.y);\n\
    \    }\n    return result;\n}\n\ntemplate <std::integral T>\nExactPredicateWidth\
    \ select_exact_predicate_width(\n    const std::vector<Point<T>>& polygon\n) {\n\
    \    static_assert(sizeof(T) <= sizeof(std::uint64_t));\n    const std::size_t\
    \ coordinate_bits =\n        coordinate_magnitude_bits(polygon);\n    // Cross-multiplied\
    \ ray parameters and projective visibility\n    // determinants have magnitude\
    \ below 2^(4 * coordinate_bits + 6).\n    const std::size_t required_bits = 4\
    \ * coordinate_bits + 7;\n    if (required_bits <= 128) return ExactPredicateWidth::Int128;\n\
    \    if (required_bits <= 256) return ExactPredicateWidth::Int256;\n    assert(required_bits\
    \ <= 512);\n    return ExactPredicateWidth::Int512;\n}\n\ntemplate <typename Number,\
    \ Coordinate T>\nNumber predicate_number(T value) {\n    return static_cast<Number>(value);\n\
    }\n\ntemplate <Coordinate T, typename Number>\nint predicate_sign(const Number&\
    \ value, long double eps) {\n    if constexpr (ExactCoordinate<T>) {\n       \
    \ return (value > 0) - (value < 0);\n    } else {\n        return (value > eps)\
    \ - (value < -eps);\n    }\n}\n\ntemplate <Coordinate T>\nstd::optional<std::vector<Point<T>>>\
    \ prepare_polygon(\n    std::vector<Point<T>> polygon,\n    long double eps\n\
    ) {\n    polygon =\n        polygon_detail::clean_polygon_vertices(std::move(polygon),\
    \ eps);\n    if (polygon.size() < 3) return std::nullopt;\n    const int area_sign\
    \ = sign<T>(polygon_area2(polygon), eps);\n    if (area_sign == 0 || !is_simple_polygon(polygon,\
    \ eps)) {\n        return std::nullopt;\n    }\n    if (area_sign < 0) std::reverse(polygon.begin(),\
    \ polygon.end());\n    return polygon;\n}\n\ntemplate <Coordinate T>\nbool is_weakly_convex(\n\
    \    const std::vector<Point<T>>& polygon,\n    long double eps\n) {\n    if (polygon.size()\
    \ < 3) return false;\n    for (Index index = 0; index < polygon.size(); ++index)\
    \ {\n        if (\n            orientation(\n                polygon[index],\n\
    \                polygon[(index + 1) % polygon.size()],\n                polygon[(index\
    \ + 2) % polygon.size()],\n                eps\n            ) < 0\n        ) {\n\
    \            return false;\n        }\n    }\n    return true;\n}\n\ntemplate\
    \ <Coordinate T>\nstd::optional<std::vector<IndexPolygon>> triangulate_indices(\n\
    \    const std::vector<Point<T>>& polygon,\n    long double eps\n) {\n    const\
    \ Index size = polygon.size();\n    std::vector<Index> previous(size), next(size);\n\
    \    std::vector<bool> active(size, true);\n    for (Index index = 0; index <\
    \ size; ++index) {\n        previous[index] = (index + size - 1) % size;\n   \
    \     next[index] = (index + 1) % size;\n    }\n\n    auto is_ear = [&](Index\
    \ index) {\n        if (!active[index]) return false;\n        const Index first\
    \ = previous[index];\n        const Index third = next[index];\n        if (\n\
    \            orientation(\n                polygon[first], polygon[index], polygon[third],\
    \ eps\n            ) <= 0\n        ) {\n            return false;\n        }\n\
    \        for (Index other = 0; other < size; ++other) {\n            if (\n  \
    \              !active[other] || other == first || other == index ||\n       \
    \         other == third\n            ) {\n                continue;\n       \
    \     }\n            if (\n                polygon_detail::in_ccw_triangle(\n\
    \                    polygon[other],\n                    polygon[first],\n  \
    \                  polygon[index],\n                    polygon[third],\n    \
    \                eps\n                )\n            ) {\n                return\
    \ false;\n            }\n        }\n        return true;\n    };\n\n    std::deque<Index>\
    \ ears;\n    for (Index index = 0; index < size; ++index) {\n        if (is_ear(index))\
    \ ears.push_back(index);\n    }\n\n    std::vector<IndexPolygon> triangles;\n\
    \    triangles.reserve(size - 2);\n    Index remaining = size;\n    while (remaining\
    \ > 3) {\n        while (!ears.empty() && !is_ear(ears.front())) {\n         \
    \   ears.pop_front();\n        }\n        if (ears.empty()) return std::nullopt;\n\
    \n        const Index ear = ears.front();\n        ears.pop_front();\n       \
    \ const Index first = previous[ear];\n        const Index third = next[ear];\n\
    \        triangles.push_back(IndexPolygon{first, ear, third});\n\n        active[ear]\
    \ = false;\n        next[first] = third;\n        previous[third] = first;\n \
    \       --remaining;\n        if (is_ear(first)) ears.push_back(first);\n    \
    \    if (is_ear(third)) ears.push_back(third);\n    }\n\n    Index first = 0;\n\
    \    while (first < size && !active[first]) ++first;\n    if (first == size) return\
    \ std::nullopt;\n    const Index second = next[first];\n    const Index third\
    \ = next[second];\n    if (\n        third == first || next[third] != first ||\n\
    \        orientation(\n            polygon[first], polygon[second], polygon[third],\
    \ eps\n        ) <= 0\n    ) {\n        return std::nullopt;\n    }\n    triangles.push_back(IndexPolygon{first,\
    \ second, third});\n    return triangles;\n}\n\ninline Index find_root(std::vector<Index>&\
    \ parent, Index index) {\n    Index root = index;\n    while (parent[root] !=\
    \ root) root = parent[root];\n    while (parent[index] != index) {\n        const\
    \ Index next = parent[index];\n        parent[index] = root;\n        index =\
    \ next;\n    }\n    return root;\n}\n\ninline std::optional<IndexPolygon> merge_across_edge(\n\
    \    const IndexPolygon& first,\n    const IndexPolygon& second,\n    Index edge_first,\n\
    \    Index edge_second\n) {\n    for (Index first_position = 0;\n         first_position\
    \ < first.size();\n         ++first_position) {\n        const Index first_next\
    \ = (first_position + 1) % first.size();\n        const Index from = first[first_position];\n\
    \        const Index to = first[first_next];\n        if (\n            !(\n \
    \               (from == edge_first && to == edge_second) ||\n               \
    \ (from == edge_second && to == edge_first)\n            )\n        ) {\n    \
    \        continue;\n        }\n\n        for (Index second_position = 0;\n   \
    \          second_position < second.size();\n             ++second_position) {\n\
    \            const Index second_next =\n                (second_position + 1)\
    \ % second.size();\n            if (\n                second[second_position]\
    \ != to ||\n                second[second_next] != from\n            ) {\n   \
    \             continue;\n            }\n\n            IndexPolygon merged;\n \
    \           merged.reserve(first.size() + second.size() - 2);\n            for\
    \ (Index position = first_next;\n                 position != first_position;\n\
    \                 position = (position + 1) % first.size()) {\n              \
    \  merged.push_back(first[position]);\n            }\n            for (Index position\
    \ = second_next;\n                 position != second_position;\n            \
    \     position = (position + 1) % second.size()) {\n                merged.push_back(second[position]);\n\
    \            }\n            return merged;\n        }\n    }\n    return std::nullopt;\n\
    }\n\ntemplate <Coordinate T>\nbool is_weakly_convex(\n    const IndexPolygon&\
    \ polygon,\n    const std::vector<Point<T>>& points,\n    long double eps\n) {\n\
    \    for (Index index = 0; index < polygon.size(); ++index) {\n        if (\n\
    \            orientation(\n                points[polygon[index]],\n         \
    \       points[polygon[(index + 1) % polygon.size()]],\n                points[polygon[(index\
    \ + 2) % polygon.size()]],\n                eps\n            ) < 0\n        )\
    \ {\n            return false;\n        }\n    }\n    return true;\n}\n\ntemplate\
    \ <Coordinate T>\nstd::vector<Point<T>> materialize(\n    const IndexPolygon&\
    \ indices,\n    const std::vector<Point<T>>& points,\n    long double eps\n) {\n\
    \    std::vector<Point<T>> polygon;\n    polygon.reserve(indices.size());\n  \
    \  for (const Index index : indices) polygon.push_back(points[index]);\n    return\
    \ polygon_detail::clean_polygon_vertices(std::move(polygon), eps);\n}\n\nstruct\
    \ Diagonal {\n    Index first;\n    Index second;\n};\n\ntemplate <Coordinate\
    \ T>\nstd::optional<std::vector<Point<T>>> prepare_minimum_polygon(\n    std::vector<Point<T>>\
    \ polygon,\n    long double eps\n) {\n    if (polygon.size() >= 2 && polygon.front()\
    \ == polygon.back()) {\n        polygon.pop_back();\n    }\n    std::vector<Point<T>>\
    \ distinct;\n    distinct.reserve(polygon.size());\n    for (const Point<T>& point\
    \ : polygon) {\n        if (distinct.empty() || distinct.back() != point) {\n\
    \            distinct.push_back(point);\n        }\n    }\n    if (distinct.size()\
    \ >= 2 && distinct.front() == distinct.back()) {\n        distinct.pop_back();\n\
    \    }\n    if (distinct.size() < 3) return std::nullopt;\n\n    const int original_size\
    \ = static_cast<int>(distinct.size());\n    std::vector<int> previous(original_size),\
    \ next(original_size);\n    std::vector<bool> removed(original_size, false);\n\
    \    std::deque<int> candidates;\n    for (int index = 0; index < original_size;\
    \ ++index) {\n        previous[index] = (index + original_size - 1) % original_size;\n\
    \        next[index] = (index + 1) % original_size;\n        candidates.push_back(index);\n\
    \    }\n    int remaining = original_size;\n    while (!candidates.empty() &&\
    \ remaining >= 3) {\n        const int index = candidates.front();\n        candidates.pop_front();\n\
    \        if (removed[index]) continue;\n        const int before = previous[index];\n\
    \        const int after = next[index];\n        if (\n            orientation(\n\
    \                distinct[before], distinct[index], distinct[after], eps\n   \
    \         ) != 0 ||\n            sign<T>(\n                dot(\n            \
    \        distinct[index] - distinct[before],\n                    distinct[after]\
    \ - distinct[index]\n                ),\n                eps\n            ) <\
    \ 0\n        ) {\n            continue;\n        }\n        removed[index] = true;\n\
    \        next[before] = after;\n        previous[after] = before;\n        --remaining;\n\
    \        candidates.push_back(before);\n        candidates.push_back(after);\n\
    \    }\n    if (remaining < 3) return std::nullopt;\n\n    std::vector<Point<T>>\
    \ cleaned;\n    cleaned.reserve(static_cast<Index>(remaining));\n    int first\
    \ = 0;\n    while (removed[first]) ++first;\n    int index = first;\n    do {\n\
    \        cleaned.push_back(distinct[index]);\n        index = next[index];\n \
    \   } while (index != first);\n\n    const int area_sign = sign<T>(polygon_area2(cleaned),\
    \ eps);\n    if (area_sign == 0) return std::nullopt;\n    if (area_sign < 0)\
    \ std::reverse(cleaned.begin(), cleaned.end());\n    return cleaned;\n}\n\ntemplate\
    \ <Coordinate T, typename Number>\nclass BiasedPolygonReduction {\n   private:\n\
    \    struct Vector {\n        Number x;\n        Number y;\n    };\n\n    struct\
    \ Fraction {\n        Number numerator;\n        Number denominator;\n    };\n\
    \n    struct Chain {\n        int first_edge;\n        int edge_count;\n    };\n\
    \n   public:\n    struct Result {\n        std::vector<Point<T>> polygon;\n  \
    \      std::vector<Index> original_index;\n    };\n\n    BiasedPolygonReduction(\n\
    \        const std::vector<Point<T>>& polygon,\n        long double eps\n    )\n\
    \        : polygon_(polygon),\n          eps_(eps),\n          size_(static_cast<int>(polygon.size())),\n\
    \          marked_edge_(polygon.size(), false) {\n        for (int index = 0;\
    \ index < size_; ++index) {\n            if (\n                orientation(\n\
    \                    polygon_[(index + size_ - 1) % size_],\n                \
    \    polygon_[index],\n                    polygon_[(index + 1) % size_],\n  \
    \                  eps_\n                ) < 0\n            ) {\n            \
    \    reflex_vertices_.push_back(index);\n            }\n        }\n        build_chains();\n\
    \    }\n\n    Result run() {\n        for (const int reflex : reflex_vertices_)\
    \ {\n            marked_edge_[(reflex + size_ - 1) % size_] = true;\n        \
    \    marked_edge_[reflex] = true;\n        }\n\n        std::vector<std::vector<int>>\
    \ extension_endpoints(size_);\n        for (const int reflex : reflex_vertices_)\
    \ {\n            const Vector direction = vector_between(\n                reflex,\
    \ (reflex + 1) % size_\n            );\n            for (const int edge : ray_shoot(reflex,\
    \ direction)) {\n                marked_edge_[edge] = true;\n                extension_endpoints[reflex].push_back(edge);\n\
    \                extension_endpoints[reflex].push_back((edge + 1) % size_);\n\
    \            }\n        }\n\n        for (Index first = 0; first < reflex_vertices_.size();\
    \ ++first) {\n            for (Index second = first + 1;\n                 second\
    \ < reflex_vertices_.size();\n                 ++second) {\n                const\
    \ int first_vertex = reflex_vertices_[first];\n                const int second_vertex\
    \ = reflex_vertices_[second];\n                mark_ray(\n                   \
    \ first_vertex,\n                    vector_between(first_vertex, second_vertex)\n\
    \                );\n                mark_ray(\n                    second_vertex,\n\
    \                    vector_between(second_vertex, first_vertex)\n           \
    \     );\n            }\n        }\n        for (const int reflex : reflex_vertices_)\
    \ {\n            auto& endpoints = extension_endpoints[reflex];\n            std::sort(endpoints.begin(),\
    \ endpoints.end());\n            endpoints.erase(\n                std::unique(endpoints.begin(),\
    \ endpoints.end()),\n                endpoints.end()\n            );\n       \
    \     for (const int endpoint : endpoints) {\n                if (endpoint ==\
    \ reflex) continue;\n                mark_ray(\n                    reflex, vector_between(reflex,\
    \ endpoint)\n                );\n            }\n        }\n\n        Result result;\n\
    \        for (int index = 0; index < size_; ++index) {\n            if (\n   \
    \             marked_edge_[index] ||\n                marked_edge_[(index + size_\
    \ - 1) % size_]\n            ) {\n                result.polygon.push_back(polygon_[index]);\n\
    \                result.original_index.push_back(static_cast<Index>(index));\n\
    \            }\n        }\n        return result;\n    }\n\n   private:\n    const\
    \ std::vector<Point<T>>& polygon_;\n    long double eps_;\n    int size_;\n  \
    \  std::vector<int> reflex_vertices_;\n    std::vector<Chain> chains_;\n    std::vector<bool>\
    \ marked_edge_;\n\n    Vector vector_between(int first, int second) const {\n\
    \        return {\n            predicate_number<Number>(polygon_[first].x) -\n\
    \                predicate_number<Number>(polygon_[second].x),\n            predicate_number<Number>(polygon_[first].y)\
    \ -\n                predicate_number<Number>(polygon_[second].y)\n        };\n\
    \    }\n\n    Number vector_cross(const Vector& first, const Vector& second) const\
    \ {\n        return first.x * second.y - first.y * second.x;\n    }\n\n    Number\
    \ vector_dot(const Vector& first, const Vector& second) const {\n        return\
    \ first.x * second.x + first.y * second.y;\n    }\n\n    int vector_sign(const\
    \ Number& value) const {\n        return predicate_sign<T>(value, eps_);\n   \
    \ }\n\n    int quadrant(const Vector& direction) const {\n        const int x_sign\
    \ = vector_sign(direction.x);\n        const int y_sign = vector_sign(direction.y);\n\
    \        if (y_sign >= 0) return x_sign >= 0 ? 0 : 1;\n        return x_sign <\
    \ 0 ? 2 : 3;\n    }\n\n    void build_chains() {\n        // Within one quadrant,\
    \ monotonically turning edge directions span at\n        // most pi/2. This gives\
    \ the bitonic sidedness needed by ray shooting\n        // without evaluating\
    \ an angle.\n        int first_edge = 0;\n        Vector previous_direction =\
    \ vector_between(1, 0);\n        int current_quadrant = quadrant(previous_direction);\n\
    \        for (int edge = 1; edge < size_; ++edge) {\n            const Vector\
    \ direction = vector_between(\n                (edge + 1) % size_, edge\n    \
    \        );\n            const int direction_quadrant = quadrant(direction);\n\
    \            if (\n                vector_sign(vector_cross(previous_direction,\
    \ direction)) <\n                    0 ||\n                direction_quadrant\
    \ != current_quadrant\n            ) {\n                chains_.push_back(Chain{\n\
    \                    first_edge, edge - first_edge\n                });\n    \
    \            first_edge = edge;\n                current_quadrant = direction_quadrant;\n\
    \            }\n            previous_direction = direction;\n        }\n     \
    \   chains_.push_back(Chain{first_edge, size_ - first_edge});\n    }\n\n    int\
    \ side(\n        int origin,\n        const Vector& direction,\n        int vertex\n\
    \    ) const {\n        return vector_sign(\n            vector_cross(\n     \
    \           direction,\n                vector_between(vertex % size_, origin)\n\
    \            )\n        );\n    }\n\n    int edge_side(const Vector& direction,\
    \ int edge) const {\n        return vector_sign(\n            vector_cross(\n\
    \                direction,\n                vector_between((edge + 1) % size_,\
    \ edge)\n            )\n        );\n    }\n\n    void crossing_on_monotone_part(\n\
    \        const Chain& chain,\n        int origin,\n        const Vector& direction,\n\
    \        int first_position,\n        int last_position,\n        std::vector<int>&\
    \ candidates\n    ) const {\n        if (first_position >= last_position) return;\n\
    \        const int first_sign = side(\n            origin,\n            direction,\n\
    \            chain.first_edge + first_position\n        );\n        const int\
    \ last_sign = side(\n            origin,\n            direction,\n           \
    \ chain.first_edge + last_position\n        );\n        if (first_sign == 0) {\n\
    \            candidates.push_back(\n                chain.first_edge + first_position\n\
    \            );\n        }\n        if (last_sign == 0) {\n            candidates.push_back(\n\
    \                chain.first_edge + last_position - 1\n            );\n      \
    \  }\n        if (first_sign == 0 || last_sign == 0 || first_sign == last_sign)\
    \ {\n            return;\n        }\n        int low = first_position;\n     \
    \   int high = last_position;\n        while (high - low > 1) {\n            const\
    \ int middle = (low + high) / 2;\n            const int middle_sign = side(\n\
    \                origin,\n                direction,\n                chain.first_edge\
    \ + middle\n            );\n            if (middle_sign == 0 || middle_sign !=\
    \ first_sign) {\n                high = middle;\n            } else {\n      \
    \          low = middle;\n            }\n        }\n        candidates.push_back(chain.first_edge\
    \ + high - 1);\n    }\n\n    void chain_candidates(\n        const Chain& chain,\n\
    \        int origin,\n        const Vector& direction,\n        std::vector<int>&\
    \ candidates\n    ) const {\n        int split = 0;\n        const int first_derivative\
    \ =\n            edge_side(direction, chain.first_edge);\n        const int last_derivative\
    \ = edge_side(\n            direction,\n            chain.first_edge + chain.edge_count\
    \ - 1\n        );\n        if (\n            first_derivative != 0 && last_derivative\
    \ != 0 &&\n            first_derivative != last_derivative\n        ) {\n    \
    \        int low = 0;\n            int high = chain.edge_count - 1;\n        \
    \    while (high - low > 1) {\n                const int middle = (low + high)\
    \ / 2;\n                const int middle_sign = edge_side(\n                 \
    \   direction, chain.first_edge + middle\n                );\n               \
    \ if (\n                    middle_sign == 0 ||\n                    middle_sign\
    \ != first_derivative\n                ) {\n                    high = middle;\n\
    \                } else {\n                    low = middle;\n               \
    \ }\n            }\n            split = high;\n        }\n        if (split ==\
    \ 0) {\n            crossing_on_monotone_part(\n                chain,\n     \
    \           origin,\n                direction,\n                0,\n        \
    \        chain.edge_count,\n                candidates\n            );\n     \
    \   } else {\n            crossing_on_monotone_part(\n                chain, origin,\
    \ direction, 0, split, candidates\n            );\n            crossing_on_monotone_part(\n\
    \                chain,\n                origin,\n                direction,\n\
    \                split,\n                chain.edge_count,\n                candidates\n\
    \            );\n        }\n    }\n\n    std::vector<int> ray_shoot(\n       \
    \ int origin,\n        const Vector& direction\n    ) const {\n        std::vector<int>\
    \ candidates;\n        for (const Chain& chain : chains_) {\n            chain_candidates(chain,\
    \ origin, direction, candidates);\n        }\n        std::sort(candidates.begin(),\
    \ candidates.end());\n        candidates.erase(\n            std::unique(candidates.begin(),\
    \ candidates.end()),\n            candidates.end()\n        );\n\n        if constexpr\
    \ (ExactCoordinate<T>) {\n            return exact_ray_shoot(origin, direction,\
    \ candidates);\n        } else {\n            return floating_ray_shoot(origin,\
    \ direction, candidates);\n        }\n    }\n\n    std::vector<int> exact_ray_shoot(\n\
    \        int origin,\n        const Vector& direction,\n        const std::vector<int>&\
    \ candidates\n    ) const {\n        // Intersections are rational parameters\
    \ along the ray. Keep their\n        // numerators and denominators and compare\
    \ them by cross products.\n        std::optional<Fraction> best;\n        std::vector<int>\
    \ result;\n        const Number direction_norm2 = vector_dot(direction, direction);\n\
    \        for (int edge : candidates) {\n            edge %= size_;\n         \
    \   const Vector first = vector_between(edge, origin);\n            const Vector\
    \ second = vector_between(\n                (edge + 1) % size_, origin\n     \
    \       );\n            const Vector edge_direction = vector_between(\n      \
    \          (edge + 1) % size_, edge\n            );\n            Number denominator\
    \ = vector_cross(direction, edge_direction);\n            Fraction parameter{0,\
    \ 1};\n            bool valid = false;\n            if (denominator == 0) {\n\
    \                if (vector_cross(direction, first) != 0) continue;\n        \
    \        const Number first_parameter =\n                    vector_dot(first,\
    \ direction);\n                const Number second_parameter =\n             \
    \       vector_dot(second, direction);\n                if (first_parameter >\
    \ 0) {\n                    parameter = Fraction{\n                        first_parameter,\
    \ direction_norm2\n                    };\n                    valid = true;\n\
    \                }\n                if (\n                    second_parameter\
    \ > 0 &&\n                    (!valid || second_parameter < parameter.numerator)\n\
    \                ) {\n                    parameter = Fraction{\n            \
    \            second_parameter, direction_norm2\n                    };\n     \
    \               valid = true;\n                }\n            } else {\n     \
    \           Number numerator = vector_cross(first, edge_direction);\n        \
    \        Number segment_numerator = vector_cross(first, direction);\n        \
    \        if (denominator < 0) {\n                    denominator = -denominator;\n\
    \                    numerator = -numerator;\n                    segment_numerator\
    \ = -segment_numerator;\n                }\n                if (\n           \
    \         numerator <= 0 || segment_numerator < 0 ||\n                    segment_numerator\
    \ > denominator\n                ) {\n                    continue;\n        \
    \        }\n                parameter = Fraction{numerator, denominator};\n  \
    \              valid = true;\n            }\n            if (!valid) continue;\n\
    \            if (!best.has_value()) {\n                best = parameter;\n   \
    \             result.assign(1, edge);\n                continue;\n           \
    \ }\n            const Number left =\n                parameter.numerator * best->denominator;\n\
    \            const Number right =\n                best->numerator * parameter.denominator;\n\
    \            if (left < right) {\n                best = parameter;\n        \
    \        result.assign(1, edge);\n            } else if (left == right) {\n  \
    \              result.push_back(edge);\n            }\n        }\n        return\
    \ result;\n    }\n\n    std::vector<int> floating_ray_shoot(\n        int origin,\n\
    \        const Vector& direction,\n        const std::vector<int>& candidates\n\
    \    ) const {\n        long double best = std::numeric_limits<long double>::infinity();\n\
    \        std::vector<int> result;\n        const long double direction_norm2 =\
    \ vector_dot(\n            direction, direction\n        );\n        for (int\
    \ edge : candidates) {\n            edge %= size_;\n            const Vector first\
    \ = vector_between(edge, origin);\n            const Vector second = vector_between(\n\
    \                (edge + 1) % size_, origin\n            );\n            const\
    \ Vector edge_direction = vector_between(\n                (edge + 1) % size_,\
    \ edge\n            );\n            const long double denominator = vector_cross(\n\
    \                direction, edge_direction\n            );\n            long double\
    \ parameter = -1;\n            if (std::fabs(denominator) <= eps_) {\n       \
    \         if (std::fabs(vector_cross(direction, first)) > eps_) {\n          \
    \          continue;\n                }\n                const long double first_parameter\
    \ =\n                    vector_dot(first, direction) / direction_norm2;\n   \
    \             const long double second_parameter =\n                    vector_dot(second,\
    \ direction) / direction_norm2;\n                if (first_parameter > eps_) parameter\
    \ = first_parameter;\n                if (\n                    second_parameter\
    \ > eps_ &&\n                    (parameter < 0 || second_parameter < parameter)\n\
    \                ) {\n                    parameter = second_parameter;\n    \
    \            }\n            } else {\n                parameter =\n          \
    \          vector_cross(first, edge_direction) / denominator;\n              \
    \  const long double segment_parameter =\n                    vector_cross(first,\
    \ direction) / denominator;\n                if (\n                    parameter\
    \ <= eps_ || segment_parameter < -eps_ ||\n                    segment_parameter\
    \ > 1 + eps_\n                ) {\n                    continue;\n           \
    \     }\n            }\n            if (parameter < 0) continue;\n           \
    \ if (parameter + eps_ < best) {\n                best = parameter;\n        \
    \        result.assign(1, edge);\n            } else if (std::fabs(parameter -\
    \ best) <= eps_) {\n                result.push_back(edge);\n            }\n \
    \       }\n        return result;\n    }\n\n    void mark_ray(int origin, const\
    \ Vector& direction) {\n        for (const int edge : ray_shoot(origin, direction))\
    \ {\n            marked_edge_[edge] = true;\n        }\n    }\n};\n\ntemplate\
    \ <Coordinate T, typename Number>\nclass KeilSnoeyinkDecomposition {\n   private:\n\
    \    static constexpr int infinity = 100000000;\n    static constexpr int bad\
    \ = 1000000000;\n\n    struct SolutionNode;\n    using NodePointer = std::shared_ptr<const\
    \ SolutionNode>;\n\n    struct SolutionNode {\n        NodePointer first;\n  \
    \      NodePointer second;\n        Diagonal diagonal{0, 0};\n        bool is_diagonal\
    \ = false;\n    };\n\n    struct NarrowPair {\n        int first;\n        int\
    \ second;\n        NodePointer solution;\n    };\n\n    // Two independently popped\
    \ views of the same narrowest-pair stack.\n    // Pairs are appended from back\
    \ to front in the terminology of the\n    // Keil--Snoeyink paper.\n    struct\
    \ PairDeque {\n        std::vector<NarrowPair> pairs;\n        int front = -1;\n\
    \        int back = 0;\n\n        bool empty_front() const { return front < 0;\
    \ }\n        bool more_front() const { return front > 0; }\n        bool empty_back()\
    \ const {\n            return back >= static_cast<int>(pairs.size());\n      \
    \  }\n        bool more_back() const {\n            return back + 1 < static_cast<int>(pairs.size());\n\
    \        }\n\n        const NarrowPair& front_pair() const { return pairs[front];\
    \ }\n        const NarrowPair& under_front() const {\n            return pairs[front\
    \ - 1];\n        }\n        const NarrowPair& back_pair() const { return pairs[back];\
    \ }\n        const NarrowPair& under_back() const {\n            return pairs[back\
    \ + 1];\n        }\n\n        void pop_front() { --front; }\n        void pop_back()\
    \ { ++back; }\n        void restore() {\n            front = static_cast<int>(pairs.size())\
    \ - 1;\n            back = 0;\n        }\n        void clear() {\n           \
    \ pairs.clear();\n            restore();\n        }\n        void push(int first,\
    \ int second, NodePointer solution = nullptr) {\n            pairs.push_back(NarrowPair{first,\
    \ second, std::move(solution)});\n            restore();\n        }\n        void\
    \ push_narrow(\n            int first,\n            int second,\n            NodePointer\
    \ solution\n        ) {\n            if (!empty_front() && first <= front_pair().first)\
    \ return;\n            while (!empty_front() && front_pair().second >= second)\
    \ {\n                pairs.pop_back();\n                --front;\n           \
    \ }\n            push(first, second, std::move(solution));\n        }\n    };\n\
    \n    struct State {\n        int weight = bad;\n        PairDeque pairs;\n  \
    \  };\n\n    using ProjectiveNumber = Number;\n\n    struct Homogeneous {\n  \
    \      ProjectiveNumber w;\n        ProjectiveNumber x;\n        ProjectiveNumber\
    \ y;\n\n        Homogeneous negated() const { return {-w, -x, -y}; }\n\n     \
    \   ProjectiveNumber side(const Point<T>& point) const {\n            return w\
    \ + x * predicate_number<ProjectiveNumber>(point.x) +\n                   y *\
    \ predicate_number<ProjectiveNumber>(point.y);\n        }\n\n        static Homogeneous\
    \ line(\n            const Point<T>& first,\n            const Point<T>& second\n\
    \        ) {\n            const ProjectiveNumber ax =\n                predicate_number<ProjectiveNumber>(first.x);\n\
    \            const ProjectiveNumber ay =\n                predicate_number<ProjectiveNumber>(first.y);\n\
    \            const ProjectiveNumber bx =\n                predicate_number<ProjectiveNumber>(second.x);\n\
    \            const ProjectiveNumber by =\n                predicate_number<ProjectiveNumber>(second.y);\n\
    \            return {ax * by - ay * bx, ay - by, bx - ax};\n        }\n\n    \
    \    static ProjectiveNumber determinant(\n            const Homogeneous& first,\n\
    \            const Homogeneous& second,\n            const Homogeneous& third\n\
    \        ) {\n            return\n                first.w *\n                \
    \    (second.x * third.y - second.y * third.x) -\n                second.w *\n\
    \                    (first.x * third.y - first.y * third.x) +\n             \
    \   third.w *\n                    (first.x * second.y - first.y * second.x);\n\
    \        }\n    };\n\n    // ElGindy--Avis visibility-polygon scan, specialized\
    \ to a polygon\n    // vertex. Only original polygon vertices are returned; artificial\
    \ lid\n    // intersections are discarded.\n    class VisibilityPolygon {\n  \
    \     private:\n        enum VertexType { right_lid, left_lid, right_wall, left_wall\
    \ };\n\n       public:\n        VisibilityPolygon(\n            const std::vector<Point<T>>&\
    \ polygon,\n            long double eps\n        )\n            : polygon_(polygon),\
    \ eps_(eps), size_(polygon.size()) {}\n\n        std::vector<Index> build(Index\
    \ origin_index) {\n            origin_ = &polygon_[origin_index];\n          \
    \  vertices_.clear();\n            types_.clear();\n            left_lid_index_\
    \ = not_saved;\n            right_lid_index_ = not_saved;\n\n            int vertex\
    \ = static_cast<int>(origin_index);\n            push(vertex++, right_wall);\n\
    \            do {\n                push(vertex++, right_wall);\n             \
    \   if (vertex >= static_cast<int>(size_ + origin_index)) {\n                \
    \    break;\n                }\n                Homogeneous edge = line(vertex\
    \ - 1, vertex);\n                if (left(edge, *origin_)) continue;\n\n     \
    \           if (!left(edge, point(vertex - 2))) {\n                    vertex\
    \ = exit_right_bay(\n                        vertex,\n                       \
    \ top(),\n                        Homogeneous{1, 0, 0}\n                    );\n\
    \                    push(vertex++, right_lid);\n                    continue;\n\
    \                }\n\n                save_lid();\n                for (;;) {\n\
    \                    if (\n                        orientation(\n            \
    \                *origin_, top(), point(vertex), eps_\n                      \
    \  ) > 0\n                    ) {\n                        if (\n            \
    \                orientation(\n                                point(vertex),\n\
    \                                point(vertex + 1),\n                        \
    \        *origin_,\n                                eps_\n                   \
    \         ) < 0\n                        ) {\n                            ++vertex;\n\
    \                        } else if (left(edge, point(vertex + 1))) {\n       \
    \                     vertex = exit_left_bay(\n                              \
    \  vertex,\n                                point(vertex),\n                 \
    \               line(left_lid_index_, left_lid_index_ - 1)\n                 \
    \           ) + 1;\n                        } else {\n                       \
    \     restore_lid();\n                            push(vertex++, left_wall);\n\
    \                            break;\n                        }\n             \
    \           edge = line(vertex - 1, vertex);\n                    } else if (!left(edge,\
    \ top())) {\n                        if (right_lid_index_ == not_saved) break;\n\
    \                        vertex = exit_right_bay(\n                          \
    \  vertex, top(), edge.negated()\n                        );\n               \
    \         push(vertex++, right_lid);\n                        break;\n       \
    \             } else {\n                        save_lid();\n                \
    \    }\n                }\n            } while (vertex < static_cast<int>(size_\
    \ + origin_index));\n\n            std::vector<Index> result;\n            while\
    \ (!vertices_.empty()) {\n                while (\n                    !vertices_.empty()\
    \ &&\n                    (types_.back() == right_lid ||\n                   \
    \  types_.back() == left_lid)\n                ) {\n                    vertices_.pop_back();\n\
    \                    types_.pop_back();\n                }\n                if\
    \ (vertices_.empty()) break;\n                result.push_back(\n            \
    \        static_cast<Index>(vertices_.back()) % size_\n                );\n  \
    \              vertices_.pop_back();\n                types_.pop_back();\n   \
    \         }\n            return result;\n        }\n\n       private:\n      \
    \  static constexpr int not_saved = -1;\n\n        const std::vector<Point<T>>&\
    \ polygon_;\n        long double eps_;\n        Index size_;\n        const Point<T>*\
    \ origin_ = nullptr;\n        std::vector<int> vertices_;\n        std::vector<VertexType>\
    \ types_;\n        int left_lid_index_ = not_saved;\n        int right_lid_index_\
    \ = not_saved;\n\n        const Point<T>& point(int index) const {\n         \
    \   int reduced = index % static_cast<int>(size_);\n            if (reduced <\
    \ 0) reduced += static_cast<int>(size_);\n            return polygon_[static_cast<Index>(reduced)];\n\
    \        }\n        const Point<T>& top() const { return point(vertices_.back());\
    \ }\n        Homogeneous line(int first, int second) const {\n            return\
    \ Homogeneous::line(point(first), point(second));\n        }\n        bool left(\n\
    \            const Homogeneous& line_value,\n            const Point<T>& point_value\n\
    \        ) const {\n            return\n                predicate_sign<T>(line_value.side(point_value),\
    \ eps_) > 0;\n        }\n        bool right(\n            const Homogeneous& line_value,\n\
    \            const Point<T>& point_value\n        ) const {\n            return\n\
    \                predicate_sign<T>(line_value.side(point_value), eps_) < 0;\n\
    \        }\n        bool clockwise(\n            const Homogeneous& first,\n \
    \           const Homogeneous& second,\n            const Homogeneous& third\n\
    \        ) const {\n            return predicate_sign<T>(\n                Homogeneous::determinant(first,\
    \ second, third), eps_\n            ) < 0;\n        }\n        void push(int index,\
    \ VertexType type) {\n            vertices_.push_back(index);\n            types_.push_back(type);\n\
    \        }\n\n        void save_lid() {\n            if (types_.back() == left_wall)\
    \ {\n                vertices_.pop_back();\n                types_.pop_back();\n\
    \            }\n            left_lid_index_ = vertices_.back();\n            vertices_.pop_back();\n\
    \            types_.pop_back();\n            if (types_.back() == right_lid) {\n\
    \                right_lid_index_ = vertices_.back();\n                vertices_.pop_back();\n\
    \                types_.pop_back();\n            } else {\n                right_lid_index_\
    \ = not_saved;\n            }\n        }\n\n        void restore_lid() {\n   \
    \         if (right_lid_index_ != not_saved) {\n                push(right_lid_index_,\
    \ right_lid);\n            }\n            push(left_lid_index_, left_lid);\n \
    \       }\n\n        int exit_right_bay(\n            int vertex,\n          \
    \  const Point<T>& bottom,\n            const Homogeneous& lid\n        ) const\
    \ {\n            int winding = 0;\n            const Homogeneous mouth = Homogeneous::line(*origin_,\
    \ bottom);\n            bool current_left = false;\n            while (++vertex\
    \ < 3 * static_cast<int>(size_)) {\n                const bool last_left = current_left;\n\
    \                current_left = left(mouth, point(vertex));\n                if\
    \ (\n                    current_left != last_left &&\n                    (orientation(\n\
    \                         point(vertex - 1),\n                         point(vertex),\n\
    \                         *origin_,\n                         eps_\n         \
    \            ) > 0) == current_left\n                ) {\n                   \
    \ if (!current_left) {\n                        --winding;\n                 \
    \   } else if (winding++ == 0) {\n                        const Homogeneous edge\
    \ = line(vertex - 1, vertex);\n                        if (\n                \
    \            left(edge, bottom) &&\n                            !clockwise(mouth,\
    \ edge, lid)\n                        ) {\n                            return\
    \ vertex - 1;\n                        }\n                    }\n            \
    \    }\n            }\n            return vertex;\n        }\n\n        int exit_left_bay(\n\
    \            int vertex,\n            const Point<T>& bottom,\n            const\
    \ Homogeneous& lid\n        ) const {\n            int winding = 0;\n        \
    \    const Homogeneous mouth = Homogeneous::line(*origin_, bottom);\n        \
    \    bool current_right = false;\n            while (++vertex < 3 * static_cast<int>(size_))\
    \ {\n                const bool last_right = current_right;\n                current_right\
    \ = right(mouth, point(vertex));\n                if (\n                    current_right\
    \ != last_right &&\n                    (orientation(\n                      \
    \   point(vertex - 1),\n                         point(vertex),\n            \
    \             *origin_,\n                         eps_\n                     )\
    \ < 0) == current_right\n                ) {\n                    if (!current_right)\
    \ {\n                        ++winding;\n                    } else if (winding--\
    \ == 0) {\n                        const Homogeneous edge = line(vertex - 1, vertex);\n\
    \                        if (\n                            right(edge, bottom)\
    \ &&\n                            !clockwise(mouth, edge, lid)\n             \
    \           ) {\n                            return vertex - 1;\n            \
    \            }\n                    }\n                }\n            }\n    \
    \        return vertex;\n        }\n    };\n\n   public:\n    KeilSnoeyinkDecomposition(\n\
    \        const std::vector<Point<T>>& polygon,\n        long double eps\n    )\n\
    \        : polygon_(polygon),\n          eps_(eps),\n          size_(polygon.size()),\n\
    \          reflex_(size_, false),\n          remapped_(size_) {}\n\n    std::optional<std::vector<Diagonal>>\
    \ run() {\n        initialize_reflex_vertices();\n        allocate_states();\n\
    \        initialize_visibility();\n        initialize_base_subproblems();\n\n\
    \        for (int span = 3; span < static_cast<int>(size_); ++span) {\n      \
    \      for (const int first : reflex_vertices_) {\n                const int last\
    \ = first + span;\n                if (last >= static_cast<int>(size_)) break;\n\
    \                if (!visible(first, last)) continue;\n                initialize_pairs(first,\
    \ last);\n                if (reflex_[last]) {\n                    for (int middle\
    \ = first + 1; middle < last; ++middle) {\n                        type_a(first,\
    \ middle, last);\n                    }\n                } else {\n          \
    \          for (const int middle : reflex_vertices_) {\n                     \
    \   if (middle <= first) continue;\n                        if (middle >= last\
    \ - 1) break;\n                        type_a(first, middle, last);\n        \
    \            }\n                    type_a(first, last - 1, last);\n         \
    \       }\n            }\n\n            for (const int last : reflex_vertices_)\
    \ {\n                if (last < span) continue;\n                const int first\
    \ = last - span;\n                if (reflex_[first] || !visible(first, last))\
    \ continue;\n                initialize_pairs(first, last);\n                type_b(first,\
    \ first + 1, last);\n                for (const int middle : reflex_vertices_)\
    \ {\n                    if (middle <= first + 1) continue;\n                \
    \    if (middle >= last) break;\n                    type_b(first, middle, last);\n\
    \                }\n            }\n        }\n\n        if (weight(0, static_cast<int>(size_)\
    \ - 1) >= infinity) {\n            return std::nullopt;\n        }\n        std::vector<Diagonal>\
    \ diagonals;\n        const PairDeque& root = state(0, static_cast<int>(size_)\
    \ - 1).pairs;\n        if (root.pairs.empty()) return std::nullopt;\n        flatten(root.pairs.front().solution,\
    \ diagonals);\n        for (Diagonal& diagonal : diagonals) {\n            if\
    \ (diagonal.second < diagonal.first) {\n                std::swap(diagonal.first,\
    \ diagonal.second);\n            }\n        }\n        std::sort(\n          \
    \  diagonals.begin(),\n            diagonals.end(),\n            [](const Diagonal&\
    \ first, const Diagonal& second) {\n                return std::pair(first.first,\
    \ first.second) <\n                       std::pair(second.first, second.second);\n\
    \            }\n        );\n        diagonals.erase(\n            std::unique(\n\
    \                diagonals.begin(),\n                diagonals.end(),\n      \
    \          [](const Diagonal& first, const Diagonal& second) {\n             \
    \       return\n                        first.first == second.first &&\n     \
    \                   first.second == second.second;\n                }\n      \
    \      ),\n            diagonals.end()\n        );\n        if (\n           \
    \ static_cast<int>(diagonals.size()) !=\n            weight(0, static_cast<int>(size_)\
    \ - 1)\n        ) {\n            return std::nullopt;\n        }\n        return\
    \ diagonals;\n    }\n\n   private:\n    const std::vector<Point<T>>& polygon_;\n\
    \    long double eps_;\n    Index size_;\n    std::vector<bool> reflex_;\n   \
    \ std::vector<int> reflex_vertices_;\n    std::vector<int> remapped_;\n    std::vector<std::vector<State>>\
    \ states_;\n\n    void initialize_reflex_vertices() {\n        for (int index\
    \ = 0; index < static_cast<int>(size_); ++index) {\n            reflex_[index]\
    \ = index == 0 || orientation(\n                polygon_[(index + static_cast<int>(size_)\
    \ - 1) % size_],\n                polygon_[index],\n                polygon_[(index\
    \ + 1) % size_],\n                eps_\n            ) < 0;\n            if (reflex_[index])\
    \ reflex_vertices_.push_back(index);\n        }\n    }\n\n    void allocate_states()\
    \ {\n        int next = 0;\n        for (const int index : reflex_vertices_) remapped_[index]\
    \ = next++;\n        for (int index = 0; index < static_cast<int>(size_); ++index)\
    \ {\n            if (!reflex_[index]) remapped_[index] = next++;\n        }\n\
    \        const int reflex_count = static_cast<int>(reflex_vertices_.size());\n\
    \        states_.resize(size_);\n        for (int index = 0; index < static_cast<int>(size_);\
    \ ++index) {\n            states_[index].resize(reflex_[index] ? size_ : reflex_count);\n\
    \        }\n    }\n\n    State& state(int first, int last) {\n        assert(first\
    \ <= last);\n        assert(reflex_[first] || reflex_[last]);\n        return\
    \ states_[first][remapped_[last]];\n    }\n    const State& state(int first, int\
    \ last) const {\n        assert(first <= last);\n        assert(reflex_[first]\
    \ || reflex_[last]);\n        return states_[first][remapped_[last]];\n    }\n\
    \    int weight(int first, int last) const {\n        return state(first, last).weight;\n\
    \    }\n    bool visible(int first, int last) const {\n        return weight(first,\
    \ last) < bad;\n    }\n\n    void initialize_visibility() {\n        VisibilityPolygon\
    \ visibility_polygon(polygon_, eps_);\n        for (const int reflex : reflex_vertices_)\
    \ {\n            for (const Index visible_vertex :\n                 visibility_polygon.build(static_cast<Index>(reflex)))\
    \ {\n                int first = reflex;\n                int last = static_cast<int>(visible_vertex);\n\
    \                if (last < first) std::swap(first, last);\n                if\
    \ (first == last) continue;\n                state(first, last).weight = infinity;\n\
    \            }\n        }\n        // The visibility scan treats the closing edge\
    \ like every other\n        // boundary edge, but make the DP convention explicit.\n\
    \        state(0, static_cast<int>(size_) - 1).weight = infinity;\n    }\n\n \
    \   void initialize_base_subproblems() {\n        const int size = static_cast<int>(size_);\n\
    \        for (const int index : reflex_vertices_) {\n            if (index + 1\
    \ < size) state(index, index + 1).weight = 0;\n            if (index > 0) state(index\
    \ - 1, index).weight = 0;\n            if (index + 2 < size && visible(index,\
    \ index + 2)) {\n                State& base = state(index, index + 2);\n    \
    \            base.weight = 0;\n                base.pairs.clear();\n         \
    \       base.pairs.push(index + 1, index + 1, nullptr);\n            }\n     \
    \       if (index >= 2 && visible(index - 2, index)) {\n                State&\
    \ base = state(index - 2, index);\n                base.weight = 0;\n        \
    \        base.pairs.clear();\n                base.pairs.push(index - 1, index\
    \ - 1, nullptr);\n            }\n        }\n    }\n\n    void initialize_pairs(int\
    \ first, int last) {\n        state(first, last).pairs.clear();\n    }\n\n   \
    \ void update(\n        int first,\n        int last,\n        int new_weight,\n\
    \        int pair_first,\n        int pair_second,\n        NodePointer solution\n\
    \    ) {\n        State& subproblem = state(first, last);\n        if (new_weight\
    \ > subproblem.weight) return;\n        if (new_weight < subproblem.weight) {\n\
    \            subproblem.weight = new_weight;\n            subproblem.pairs.clear();\n\
    \        }\n        subproblem.pairs.push_narrow(\n            pair_first, pair_second,\
    \ std::move(solution)\n        );\n    }\n\n    NodePointer concatenate(NodePointer\
    \ first, NodePointer second) const {\n        if (!first) return second;\n   \
    \     if (!second) return first;\n        SolutionNode node;\n        node.first\
    \ = std::move(first);\n        node.second = std::move(second);\n        return\
    \ std::make_shared<const SolutionNode>(std::move(node));\n    }\n\n    NodePointer\
    \ append_diagonal(\n        NodePointer solution,\n        int first,\n      \
    \  int last\n    ) const {\n        SolutionNode leaf;\n        leaf.diagonal\
    \ = Diagonal{\n            static_cast<Index>(first), static_cast<Index>(last)\n\
    \        };\n        leaf.is_diagonal = true;\n        return concatenate(\n \
    \           std::move(solution),\n            std::make_shared<const SolutionNode>(std::move(leaf))\n\
    \        );\n    }\n\n    NodePointer any_solution(int first, int last) const\
    \ {\n        const PairDeque& pairs = state(first, last).pairs;\n        assert(!pairs.pairs.empty());\n\
    \        return pairs.pairs.front().solution;\n    }\n\n    void type_a(int first,\
    \ int middle, int last) {\n        if (!visible(first, middle)) return;\n    \
    \    int top = middle;\n        int new_weight = weight(first, middle);\n    \
    \    NodePointer solution;\n        if (last - middle > 1) {\n            if (!visible(middle,\
    \ last)) return;\n            new_weight += weight(middle, last) + 1;\n      \
    \      solution = any_solution(middle, last);\n            solution = append_diagonal(\n\
    \                std::move(solution), middle, last\n            );\n        }\n\
    \        bool use_first_diagonal = false;\n        if (middle - first > 1) {\n\
    \            PairDeque& pairs = state(first, middle).pairs;\n            if (pairs.empty_back())\
    \ return;\n            if (\n                orientation(\n                  \
    \  polygon_[last],\n                    polygon_[middle],\n                  \
    \  polygon_[pairs.back_pair().second],\n                    eps_\n           \
    \     ) <= 0\n            ) {\n                while (\n                    pairs.more_back()\
    \ &&\n                    orientation(\n                        polygon_[last],\n\
    \                        polygon_[middle],\n                        polygon_[pairs.under_back().second],\n\
    \                        eps_\n                    ) <= 0\n                ) {\n\
    \                    pairs.pop_back();\n                }\n                if\
    \ (\n                    !pairs.empty_back() &&\n                    orientation(\n\
    \                        polygon_[last],\n                        polygon_[first],\n\
    \                        polygon_[pairs.back_pair().first],\n                \
    \        eps_\n                    ) >= 0\n                ) {\n             \
    \       top = pairs.back_pair().first;\n                } else {\n           \
    \         ++new_weight;\n                    use_first_diagonal = true;\n    \
    \            }\n            } else {\n                ++new_weight;\n        \
    \        use_first_diagonal = true;\n            }\n            solution = concatenate(\n\
    \                pairs.back_pair().solution, std::move(solution)\n           \
    \ );\n            if (use_first_diagonal) {\n                solution = append_diagonal(\n\
    \                    std::move(solution), first, middle\n                );\n\
    \            }\n        }\n        update(\n            first,\n            last,\n\
    \            new_weight,\n            top,\n            middle,\n            std::move(solution)\n\
    \        );\n    }\n\n    void type_b(int first, int middle, int last) {\n   \
    \     if (!visible(middle, last)) return;\n        int top = middle;\n       \
    \ int new_weight = weight(middle, last);\n        NodePointer solution;\n    \
    \    if (middle - first > 1) {\n            if (!visible(first, middle)) return;\n\
    \            new_weight += weight(first, middle) + 1;\n            solution =\
    \ any_solution(first, middle);\n            solution = append_diagonal(\n    \
    \            std::move(solution), first, middle\n            );\n        }\n \
    \       bool use_second_diagonal = false;\n        if (last - middle > 1) {\n\
    \            PairDeque& pairs = state(middle, last).pairs;\n            if (pairs.empty_front())\
    \ return;\n            if (\n                orientation(\n                  \
    \  polygon_[first],\n                    polygon_[middle],\n                 \
    \   polygon_[pairs.front_pair().first],\n                    eps_\n          \
    \      ) >= 0\n            ) {\n                while (\n                    pairs.more_front()\
    \ &&\n                    orientation(\n                        polygon_[first],\n\
    \                        polygon_[middle],\n                        polygon_[pairs.under_front().first],\n\
    \                        eps_\n                    ) >= 0\n                ) {\n\
    \                    pairs.pop_front();\n                }\n                if\
    \ (\n                    !pairs.empty_front() &&\n                    orientation(\n\
    \                        polygon_[first],\n                        polygon_[last],\n\
    \                        polygon_[pairs.front_pair().second],\n              \
    \          eps_\n                    ) <= 0\n                ) {\n           \
    \         top = pairs.front_pair().second;\n                } else {\n       \
    \             ++new_weight;\n                    use_second_diagonal = true;\n\
    \                }\n            } else {\n                ++new_weight;\n    \
    \            use_second_diagonal = true;\n            }\n            solution\
    \ = concatenate(\n                std::move(solution), pairs.front_pair().solution\n\
    \            );\n            if (use_second_diagonal) {\n                solution\
    \ = append_diagonal(\n                    std::move(solution), middle, last\n\
    \                );\n            }\n        }\n        update(\n            first,\n\
    \            last,\n            new_weight,\n            middle,\n           \
    \ top,\n            std::move(solution)\n        );\n    }\n\n    void flatten(\n\
    \        const NodePointer& node,\n        std::vector<Diagonal>& diagonals\n\
    \    ) const {\n        if (!node) return;\n        if (node->is_diagonal) {\n\
    \            diagonals.push_back(node->diagonal);\n            return;\n     \
    \   }\n        flatten(node->first, diagonals);\n        flatten(node->second,\
    \ diagonals);\n    }\n\n};\n\ntemplate <Coordinate T>\nstd::optional<std::vector<IndexPolygon>>\
    \ faces_from_diagonals(\n    const std::vector<Point<T>>& polygon,\n    const\
    \ std::vector<Diagonal>& diagonals,\n    long double eps\n) {\n    const Index\
    \ size = polygon.size();\n    std::vector<std::vector<Index>> adjacent(size);\n\
    \    auto add_edge = [&](Index first, Index second) {\n        adjacent[first].push_back(second);\n\
    \        adjacent[second].push_back(first);\n    };\n    for (Index index = 0;\
    \ index < size; ++index) {\n        add_edge(index, (index + 1) % size);\n   \
    \ }\n    for (const Diagonal& diagonal : diagonals) {\n        if (\n        \
    \    diagonal.first >= size || diagonal.second >= size ||\n            diagonal.first\
    \ == diagonal.second\n        ) {\n            return std::nullopt;\n        }\n\
    \        add_edge(diagonal.first, diagonal.second);\n    }\n\n    for (Index origin\
    \ = 0; origin < size; ++origin) {\n        auto upper_half = [&](Index target)\
    \ {\n            const auto direction = polygon[target] - polygon[origin];\n \
    \           const int y_sign = sign<T>(direction.y, eps);\n            return\n\
    \                y_sign > 0 ||\n                (y_sign == 0 && sign<T>(direction.x,\
    \ eps) >= 0);\n        };\n        std::sort(\n            adjacent[origin].begin(),\n\
    \            adjacent[origin].end(),\n            [&](Index first, Index second)\
    \ {\n                const bool first_upper = upper_half(first);\n           \
    \     const bool second_upper = upper_half(second);\n                if (first_upper\
    \ != second_upper) return first_upper;\n                const auto first_direction\
    \ =\n                    polygon[first] - polygon[origin];\n                const\
    \ auto second_direction =\n                    polygon[second] - polygon[origin];\n\
    \                const int turn = sign<T>(\n                    cross(first_direction,\
    \ second_direction), eps\n                );\n                if (turn != 0) return\
    \ turn > 0;\n                return\n                    norm2(first_direction)\
    \ < norm2(second_direction);\n            }\n        );\n        adjacent[origin].erase(\n\
    \            std::unique(\n                adjacent[origin].begin(), adjacent[origin].end()\n\
    \            ),\n            adjacent[origin].end()\n        );\n    }\n\n   \
    \ std::vector<std::vector<bool>> visited(size);\n    Index directed_edge_count\
    \ = 0;\n    for (Index index = 0; index < size; ++index) {\n        visited[index].assign(adjacent[index].size(),\
    \ false);\n        directed_edge_count += adjacent[index].size();\n    }\n\n \
    \   std::vector<IndexPolygon> result;\n    for (Index start = 0; start < size;\
    \ ++start) {\n        for (Index start_position = 0;\n             start_position\
    \ < adjacent[start].size();\n             ++start_position) {\n            if\
    \ (visited[start][start_position]) continue;\n            IndexPolygon face;\n\
    \            Index current = start;\n            Index position = start_position;\n\
    \            for (Index guard = 0;; ++guard) {\n                if (guard > directed_edge_count)\
    \ return std::nullopt;\n                if (visited[current][position]) {\n  \
    \                  if (current != start || position != start_position) {\n   \
    \                     return std::nullopt;\n                    }\n          \
    \          break;\n                }\n                visited[current][position]\
    \ = true;\n                face.push_back(current);\n                const Index\
    \ next = adjacent[current][position];\n                const auto reverse = std::find(\n\
    \                    adjacent[next].begin(), adjacent[next].end(), current\n \
    \               );\n                if (reverse == adjacent[next].end()) return\
    \ std::nullopt;\n                const Index reverse_position =\n            \
    \        static_cast<Index>(reverse - adjacent[next].begin());\n             \
    \   current = next;\n                position =\n                    (reverse_position\
    \ + adjacent[current].size() - 1) %\n                    adjacent[current].size();\n\
    \            }\n            if (face.size() < 3) continue;\n            std::vector<Point<T>>\
    \ points;\n            points.reserve(face.size());\n            for (const Index\
    \ index : face) points.push_back(polygon[index]);\n            if (sign<T>(polygon_area2(points),\
    \ eps) > 0) {\n                if (!is_weakly_convex(face, polygon, eps)) {\n\
    \                    return std::nullopt;\n                }\n               \
    \ result.push_back(std::move(face));\n            }\n        }\n    }\n    if\
    \ (result.size() != diagonals.size() + 1) return std::nullopt;\n    return result;\n\
    }\n\n}  // namespace convex_decomposition_detail\n\ntemplate <Coordinate T>\n\
    std::optional<std::vector<std::vector<Point<T>>>>\nconvex_decomposition(\n   \
    \ std::vector<Point<T>> polygon,\n    long double eps = 1e-12L\n) {\n    auto\
    \ prepared = convex_decomposition_detail::prepare_polygon(\n        std::move(polygon),\
    \ eps\n    );\n    if (!prepared.has_value()) return std::nullopt;\n    polygon\
    \ = std::move(*prepared);\n    if (convex_decomposition_detail::is_weakly_convex(polygon,\
    \ eps)) {\n        return std::vector<std::vector<Point<T>>>{std::move(polygon)};\n\
    \    }\n\n    auto triangulation =\n        convex_decomposition_detail::triangulate_indices(polygon,\
    \ eps);\n    if (!triangulation.has_value()) return std::nullopt;\n\n    using\
    \ convex_decomposition_detail::Index;\n    using convex_decomposition_detail::IndexPolygon;\n\
    \    const Index triangle_count = triangulation->size();\n    const Index absent\
    \ = std::numeric_limits<Index>::max();\n    struct Owners {\n        Index first\
    \ = std::numeric_limits<Index>::max();\n        Index second = std::numeric_limits<Index>::max();\n\
    \    };\n    std::map<std::pair<Index, Index>, Owners> edge_owners;\n    for (Index\
    \ triangle = 0; triangle < triangle_count; ++triangle) {\n        for (Index edge\
    \ = 0; edge < 3; ++edge) {\n            Index first = (*triangulation)[triangle][edge];\n\
    \            Index second = (*triangulation)[triangle][(edge + 1) % 3];\n    \
    \        if (second < first) std::swap(first, second);\n            Owners& owners\
    \ = edge_owners[{first, second}];\n            if (owners.first == absent) {\n\
    \                owners.first = triangle;\n            } else {\n            \
    \    owners.second = triangle;\n            }\n        }\n    }\n\n    std::vector<Index>\
    \ parent(triangle_count);\n    std::vector<IndexPolygon> pieces = std::move(*triangulation);\n\
    \    for (Index index = 0; index < triangle_count; ++index) {\n        parent[index]\
    \ = index;\n    }\n    for (const auto& [edge, owners] : edge_owners) {\n    \
    \    if (owners.second == absent) continue;\n        Index first_root =\n    \
    \        convex_decomposition_detail::find_root(parent, owners.first);\n     \
    \   Index second_root =\n            convex_decomposition_detail::find_root(parent,\
    \ owners.second);\n        if (first_root == second_root) continue;\n\n      \
    \  auto merged = convex_decomposition_detail::merge_across_edge(\n           \
    \ pieces[first_root],\n            pieces[second_root],\n            edge.first,\n\
    \            edge.second\n        );\n        if (\n            !merged.has_value()\
    \ ||\n            !convex_decomposition_detail::is_weakly_convex(\n          \
    \      *merged, polygon, eps\n            )\n        ) {\n            continue;\n\
    \        }\n        pieces[first_root] = std::move(*merged);\n        pieces[second_root].clear();\n\
    \        parent[second_root] = first_root;\n    }\n\n    std::vector<std::vector<Point<T>>>\
    \ result;\n    for (Index index = 0; index < triangle_count; ++index) {\n    \
    \    if (convex_decomposition_detail::find_root(parent, index) != index) {\n \
    \           continue;\n        }\n        result.push_back(convex_decomposition_detail::materialize(\n\
    \            pieces[index], polygon, eps\n        ));\n    }\n    return result;\n\
    }\n\ntemplate <Coordinate T>\nstd::optional<std::vector<std::vector<Point<T>>>>\n\
    minimum_convex_decomposition(\n    std::vector<Point<T>> polygon,\n    long double\
    \ eps = 1e-12L\n) {\n    auto prepared = convex_decomposition_detail::prepare_minimum_polygon(\n\
    \        std::move(polygon), eps\n    );\n    if (!prepared.has_value()) return\
    \ std::nullopt;\n    polygon = std::move(*prepared);\n    if (convex_decomposition_detail::is_weakly_convex(polygon,\
    \ eps)) {\n        return std::vector<std::vector<Point<T>>>{std::move(polygon)};\n\
    \    }\n\n    std::size_t first_reflex = polygon.size();\n    for (std::size_t\
    \ index = 0; index < polygon.size(); ++index) {\n        if (\n            orientation(\n\
    \                polygon[(index + polygon.size() - 1) % polygon.size()],\n   \
    \             polygon[index],\n                polygon[(index + 1) % polygon.size()],\n\
    \                eps\n            ) < 0\n        ) {\n            first_reflex\
    \ = index;\n            break;\n        }\n    }\n    assert(first_reflex < polygon.size());\n\
    \    std::rotate(\n        polygon.begin(), polygon.begin() + first_reflex, polygon.end()\n\
    \    );\n\n    std::size_t reflex_count = 0;\n    for (std::size_t index = 0;\
    \ index < polygon.size(); ++index) {\n        if (\n            orientation(\n\
    \                polygon[(index + polygon.size() - 1) % polygon.size()],\n   \
    \             polygon[index],\n                polygon[(index + 1) % polygon.size()],\n\
    \                eps\n            ) < 0\n        ) {\n            ++reflex_count;\n\
    \        }\n    }\n\n    auto solve = [&]<typename Number>()\n        -> std::optional<std::vector<std::vector<Point<T>>>>\
    \ {\n        std::vector<Point<T>> dynamic_polygon = polygon;\n        std::vector<convex_decomposition_detail::Index>\
    \ original_index(\n            polygon.size()\n        );\n        for (std::size_t\
    \ index = 0; index < polygon.size(); ++index) {\n            original_index[index]\
    \ = index;\n        }\n        if (\n            reflex_count > 0 &&\n       \
    \     polygon.size() / reflex_count > reflex_count\n        ) {\n            convex_decomposition_detail::BiasedPolygonReduction<T,\
    \ Number>\n                reduction(polygon, eps);\n            auto reduced\
    \ = reduction.run();\n            dynamic_polygon = std::move(reduced.polygon);\n\
    \            original_index = std::move(reduced.original_index);\n        }\n\n\
    \        convex_decomposition_detail::KeilSnoeyinkDecomposition<T, Number>\n \
    \           solver(dynamic_polygon, eps);\n        auto diagonals = solver.run();\n\
    \        if (!diagonals.has_value()) return std::nullopt;\n        for (auto&\
    \ diagonal : *diagonals) {\n            diagonal.first = original_index[diagonal.first];\n\
    \            diagonal.second = original_index[diagonal.second];\n        }\n \
    \       auto index_decomposition =\n            convex_decomposition_detail::faces_from_diagonals(\n\
    \                polygon, *diagonals, eps\n            );\n        if (!index_decomposition.has_value())\
    \ return std::nullopt;\n\n        std::vector<std::vector<Point<T>>> result;\n\
    \        result.reserve(index_decomposition->size());\n        for (const auto&\
    \ indices : *index_decomposition) {\n            result.push_back(convex_decomposition_detail::materialize(\n\
    \                indices, polygon, eps\n            ));\n        }\n        return\
    \ result;\n    };\n\n    if constexpr (std::integral<T>) {\n        using convex_decomposition_detail::ExactPredicateWidth;\n\
    \        switch (\n            convex_decomposition_detail::select_exact_predicate_width(\n\
    \                polygon\n            )\n        ) {\n            case ExactPredicateWidth::Int128:\n\
    \                return solve.template operator()<__int128_t>();\n           \
    \ case ExactPredicateWidth::Int256:\n                return solve.template operator()<\n\
    \                    m1une::utilities::Int256\n                >();\n        \
    \    case ExactPredicateWidth::Int512:\n                return solve.template\
    \ operator()<\n                    m1une::utilities::Int512\n                >();\n\
    \        }\n        assert(false);\n        return std::nullopt;\n    } else {\n\
    \        return solve.template operator()<wide_type<T>>();\n    }\n}\n\n}  //\
    \ namespace geometry\n}  // namespace m1une\n\n\n#line 1 \"geometry/convex_hull.hpp\"\
    \n\n\n\n#line 8 \"geometry/convex_hull.hpp\"\n\n#line 10 \"geometry/convex_hull.hpp\"\
    \n\nnamespace m1une {\nnamespace geometry {\n\n// Returns the convex hull counterclockwise\
    \ from its lexicographically smallest\n// point. The first point is not repeated\
    \ at the end. Equal coordinates retain\n// the first input record, independently\
    \ of metadata.\ntemplate <PointRecord P>\nstd::vector<P> convex_hull(\n    std::vector<P>\
    \ points,\n    bool include_collinear = false\n) {\n    using T = typename P::coordinate_type;\n\
    \    auto less = [](const Point<T>& a, const Point<T>& b) { return a < b; };\n\
    \    if constexpr (std::same_as<P, Point<T>>) {\n        std::sort(points.begin(),\
    \ points.end(), less);\n    } else {\n        std::stable_sort(points.begin(),\
    \ points.end(), less);\n    }\n    points.erase(\n        std::unique(points.begin(),\
    \ points.end(),\n            [](const Point<T>& a, const Point<T>& b) { return\
    \ a == b; }),\n        points.end()\n    );\n    std::size_t size = points.size();\n\
    \    if (size <= 1) return points;\n\n    std::vector<P> hull;\n    hull.reserve(2\
    \ * size);\n    auto should_pop = [include_collinear](\n        const Point<T>&\
    \ first,\n        const Point<T>& second,\n        const Point<T>& third\n   \
    \ ) {\n        int turn = orientation(first, second, third);\n        return include_collinear\
    \ ? turn < 0 : turn <= 0;\n    };\n\n    for (const P& point : points) {\n   \
    \     while (\n            hull.size() >= 2 &&\n            should_pop(hull[hull.size()\
    \ - 2], hull.back(), point)\n        ) {\n            hull.pop_back();\n     \
    \   }\n        hull.push_back(point);\n    }\n\n    std::size_t lower_size = hull.size();\n\
    \    for (std::size_t index = size - 1; index-- > 0;) {\n        const P& point\
    \ = points[index];\n        while (\n            hull.size() > lower_size &&\n\
    \            should_pop(hull[hull.size() - 2], hull.back(), point)\n        )\
    \ {\n            hull.pop_back();\n        }\n        hull.push_back(point);\n\
    \    }\n    hull.pop_back();\n\n    if (include_collinear && hull.size() == 2\
    \ * points.size() - 2) {\n        hull = std::move(points);\n    }\n    return\
    \ hull;\n}\n\ntemplate <Coordinate T>\nstd::vector<Point<T>> convex_hull(\n  \
    \  std::vector<Point<T>> points,\n    bool include_collinear = false\n) {\n  \
    \  return convex_hull<Point<T>>(std::move(points), include_collinear);\n}\n\n\
    }  // namespace geometry\n}  // namespace m1une\n\n\n#line 1 \"geometry/convex_layers.hpp\"\
    \n\n\n\n#line 9 \"geometry/convex_layers.hpp\"\n\n#line 11 \"geometry/convex_layers.hpp\"\
    \n\nnamespace m1une {\nnamespace geometry {\n\nnamespace convex_layers_detail\
    \ {\n\ntemplate <Coordinate T>\nstruct LayerPoint {\n    wide_type<T> x;\n   \
    \ wide_type<T> y;\n};\n\ntemplate <Coordinate T>\nwide_type<T> layer_cross(\n\
    \    const LayerPoint<T>& first,\n    const LayerPoint<T>& second,\n    const\
    \ LayerPoint<T>& third\n) {\n    return\n        (second.x - first.x) * (third.y\
    \ - first.y) -\n        (second.y - first.y) * (third.x - first.x);\n}\n\ntemplate\
    \ <Coordinate T>\nclass DecrementalHull {\n   private:\n    struct Node {\n  \
    \      int left_bound;\n        int right_bound;\n        int bridge_left;\n \
    \       int bridge_right;\n        int left_child;\n        int right_child;\n\
    \    };\n\n    std::vector<LayerPoint<T>> points;\n    std::vector<Node> nodes;\n\
    \    int root;\n\n    bool is_leaf(int node) const {\n        return nodes[node].left_child\
    \ == -1 && nodes[node].right_child == -1;\n    }\n\n    void pull(int node) {\n\
    \        int left = nodes[node].left_child;\n        int right = nodes[node].right_child;\n\
    \        assert(left != -1 && right != -1);\n        using Wide = wide_type<T>;\n\
    \        const Wide split_y = points[nodes[right].left_bound].y;\n\n        while\
    \ (!is_leaf(left) || !is_leaf(right)) {\n            const int a = nodes[left].bridge_left;\n\
    \            const int b = nodes[left].bridge_right;\n            const int c\
    \ = nodes[right].bridge_left;\n            const int d = nodes[right].bridge_right;\n\
    \n            if (\n                a != b &&\n                sign<T>(layer_cross<T>(points[a],\
    \ points[b], points[c])) > 0\n            ) {\n                left = nodes[left].left_child;\n\
    \            } else if (\n                c != d &&\n                sign<T>(layer_cross<T>(points[b],\
    \ points[c], points[d])) > 0\n            ) {\n                right = nodes[right].right_child;\n\
    \            } else if (a == b) {\n                right = nodes[right].left_child;\n\
    \            } else if (c == d) {\n                left = nodes[left].right_child;\n\
    \            } else {\n                const Wide first =\n                  \
    \  layer_cross<T>(points[a], points[b], points[c]);\n                const Wide\
    \ second =\n                    layer_cross<T>(points[b], points[a], points[d]);\n\
    \                const Wide sum = first + second;\n                assert(sign<T>(sum)\
    \ >= 0);\n                const Wide comparison =\n                    first *\
    \ points[d].y + second * points[c].y - split_y * sum;\n                if (sign<T>(sum)\
    \ == 0 || sign<T>(comparison) < 0) {\n                    left = nodes[left].right_child;\n\
    \                } else {\n                    right = nodes[right].left_child;\n\
    \                }\n            }\n        }\n        nodes[node].bridge_left\
    \ = nodes[left].left_bound;\n        nodes[node].bridge_right = nodes[right].left_bound;\n\
    \    }\n\n    void build(int node, int left, int right) {\n        nodes[node].left_bound\
    \ = left;\n        nodes[node].right_bound = right;\n        if (right - left\
    \ == 1) {\n            nodes[node].bridge_left = left;\n            nodes[node].bridge_right\
    \ = left;\n            nodes[node].left_child = -1;\n            nodes[node].right_child\
    \ = -1;\n            return;\n        }\n\n        const int middle = (left +\
    \ right) / 2;\n        nodes[node].left_child = node + 1;\n        nodes[node].right_child\
    \ = node + 2 * (middle - left);\n        build(nodes[node].left_child, left, middle);\n\
    \        build(nodes[node].right_child, middle, right);\n        pull(node);\n\
    \    }\n\n    int erase(int node, int position) {\n        if (\n            position\
    \ < nodes[node].left_bound ||\n            nodes[node].right_bound <= position\n\
    \        ) {\n            return node;\n        }\n        if (nodes[node].right_bound\
    \ - nodes[node].left_bound == 1) return -1;\n\n        nodes[node].left_child\
    \ = erase(nodes[node].left_child, position);\n        nodes[node].right_child\
    \ = erase(nodes[node].right_child, position);\n        if (nodes[node].left_child\
    \ == -1) return nodes[node].right_child;\n        if (nodes[node].right_child\
    \ == -1) return nodes[node].left_child;\n        pull(node);\n        return node;\n\
    \    }\n\n    void collect(\n        int node,\n        int left,\n        int\
    \ right,\n        std::vector<int>& result\n    ) const {\n        if (is_leaf(node))\
    \ {\n            result.push_back(nodes[node].left_bound);\n        } else if\
    \ (right <= nodes[node].bridge_left) {\n            collect(nodes[node].left_child,\
    \ left, right, result);\n        } else if (nodes[node].bridge_right <= left)\
    \ {\n            collect(nodes[node].right_child, left, right, result);\n    \
    \    } else {\n            assert(\n                left <= nodes[node].bridge_left\
    \ &&\n                nodes[node].bridge_right <= right\n            );\n    \
    \        collect(\n                nodes[node].left_child,\n                left,\n\
    \                nodes[node].bridge_left,\n                result\n          \
    \  );\n            collect(\n                nodes[node].right_child,\n      \
    \          nodes[node].bridge_right,\n                right,\n               \
    \ result\n            );\n        }\n    }\n\n   public:\n    explicit DecrementalHull(std::vector<LayerPoint<T>>\
    \ ordered_points)\n        : points(std::move(ordered_points)),\n          nodes(2\
    \ * points.size()),\n          root(points.empty() ? -1 : 0) {\n        if (!points.empty())\
    \ build(0, 0, int(points.size()));\n    }\n\n    std::vector<int> hull() const\
    \ {\n        std::vector<int> result;\n        if (root != -1) collect(root, 0,\
    \ int(points.size()) - 1, result);\n        return result;\n    }\n\n    void\
    \ erase(int position) {\n        assert(root != -1);\n        assert(0 <= position\
    \ && position < int(points.size()));\n        root = erase(root, position);\n\
    \    }\n};\n\n}  // namespace convex_layers_detail\n\ntemplate <PointRecord P>\n\
    std::vector<int> convex_layers(const std::vector<P>& points) {\n    using T =\
    \ typename P::coordinate_type;\n    const int n = int(points.size());\n    if\
    \ (n == 0) return {};\n\n    struct IndexedPoint {\n        Point<T> point;\n\
    \        int original_index;\n    };\n    std::vector<IndexedPoint> indexed;\n\
    \    indexed.reserve(n);\n    for (int index = 0; index < n; index++) {\n    \
    \    indexed.push_back(IndexedPoint{points[index], index});\n    }\n    std::sort(\n\
    \        indexed.begin(),\n        indexed.end(),\n        [](const IndexedPoint&\
    \ first, const IndexedPoint& second) {\n            if (first.point.y != second.point.y)\
    \ {\n                return first.point.y < second.point.y;\n            }\n \
    \           if (first.point.x != second.point.x) {\n                return first.point.x\
    \ < second.point.x;\n            }\n            return first.original_index <\
    \ second.original_index;\n        }\n    );\n\n    std::vector<Point<T>> ordered;\n\
    \    std::vector<int> position(n);\n    ordered.reserve(n);\n    for (const IndexedPoint&\
    \ item : indexed) {\n        if (ordered.empty() || !(ordered.back() == item.point))\
    \ {\n            ordered.push_back(item.point);\n        }\n        position[item.original_index]\
    \ = int(ordered.size()) - 1;\n    }\n\n    using LayerPoint = convex_layers_detail::LayerPoint<T>;\n\
    \    using Wide = wide_type<T>;\n    std::vector<LayerPoint> left_points;\n  \
    \  left_points.reserve(ordered.size());\n    for (const Point<T>& point : ordered)\
    \ {\n        left_points.push_back(LayerPoint{Wide(point.x), Wide(point.y)});\n\
    \    }\n    convex_layers_detail::DecrementalHull<T> left_hull(\n        std::move(left_points)\n\
    \    );\n\n    std::vector<LayerPoint> reversed;\n    reversed.reserve(ordered.size());\n\
    \    for (auto iterator = ordered.rbegin(); iterator != ordered.rend(); ++iterator)\
    \ {\n        reversed.push_back(LayerPoint{-Wide(iterator->x), -Wide(iterator->y)});\n\
    \    }\n    convex_layers_detail::DecrementalHull<T> right_hull(std::move(reversed));\n\
    \n    const int distinct_count = int(ordered.size());\n    std::vector<int> layer_by_position(distinct_count,\
    \ 0);\n    std::vector<int> selected_in_layer(distinct_count, 0);\n    int remaining\
    \ = distinct_count;\n    for (int layer = 1; remaining > 0; layer++) {\n     \
    \   std::vector<int> boundary;\n        auto add_boundary = [&](int ordered_position)\
    \ {\n            if (selected_in_layer[ordered_position] == layer) return;\n \
    \           selected_in_layer[ordered_position] = layer;\n            boundary.push_back(ordered_position);\n\
    \        };\n        for (int ordered_position : left_hull.hull()) {\n       \
    \     add_boundary(ordered_position);\n        }\n        for (int reversed_position\
    \ : right_hull.hull()) {\n            add_boundary(distinct_count - 1 - reversed_position);\n\
    \        }\n\n        assert(!boundary.empty());\n        for (int ordered_position\
    \ : boundary) {\n            layer_by_position[ordered_position] = layer;\n  \
    \          left_hull.erase(ordered_position);\n            right_hull.erase(distinct_count\
    \ - 1 - ordered_position);\n            remaining--;\n        }\n    }\n\n   \
    \ std::vector<int> result(n);\n    for (int index = 0; index < n; index++) {\n\
    \        result[index] = layer_by_position[position[index]];\n    }\n    return\
    \ result;\n}\n\ntemplate <Coordinate T>\nstd::vector<int> convex_layers(const\
    \ std::vector<Point<T>>& points) {\n    return convex_layers<Point<T>>(points);\n\
    }\n\n}  // namespace geometry\n}  // namespace m1une\n\n\n#line 1 \"geometry/convex_polygon.hpp\"\
    \n\n\n\n#line 17 \"geometry/convex_polygon.hpp\"\n\n#line 1 \"geometry/half_plane_intersection.hpp\"\
    \n\n\n\n#line 12 \"geometry/half_plane_intersection.hpp\"\n#include <random>\n\
    #line 15 \"geometry/half_plane_intersection.hpp\"\n\n#line 17 \"geometry/half_plane_intersection.hpp\"\
    \n\nnamespace m1une {\nnamespace geometry {\n\nenum class HalfPlaneIntersectionStatus\
    \ {\n    Empty,\n    Unbounded,\n    Degenerate,\n    Bounded,\n};\n\nstruct HalfPlaneIntersectionResult\
    \ {\n    HalfPlaneIntersectionStatus status;\n    std::vector<Point<long double>>\
    \ polygon;\n};\n\nnamespace half_plane_intersection_detail {\n\nstruct HalfPlane\
    \ {\n    Point<long double> point;\n    Point<long double> direction;\n    long\
    \ double angle;\n\n    HalfPlane(\n        const Point<long double>& point_value,\n\
    \        const Point<long double>& direction_value\n    ) : point(point_value),\
    \ direction(direction_value) {\n        angle = std::atan2(direction.y, direction.x);\n\
    \        if (angle < 0) angle += 2 * std::numbers::pi_v<long double>;\n    }\n\
    };\n\ninline bool direction_less(const HalfPlane& first, const HalfPlane& second)\
    \ {\n    return first.angle < second.angle;\n}\n\ninline bool parallel(\n    const\
    \ HalfPlane& first,\n    const HalfPlane& second,\n    long double eps\n) {\n\
    \    return std::fabs(cross(first.direction, second.direction)) <= eps;\n}\n\n\
    inline bool same_direction(\n    const HalfPlane& first,\n    const HalfPlane&\
    \ second,\n    long double eps\n) {\n    return parallel(first, second, eps) &&\n\
    \           dot(first.direction, second.direction) > 0;\n}\n\ninline bool outside(\n\
    \    const HalfPlane& half_plane,\n    const Point<long double>& point,\n    long\
    \ double eps\n) {\n    return cross(half_plane.direction, point - half_plane.point)\
    \ < -eps;\n}\n\ninline bool more_restrictive(\n    const HalfPlane& candidate,\n\
    \    const HalfPlane& current,\n    long double eps\n) {\n    return cross(\n\
    \        current.direction,\n        candidate.point - current.point\n    ) >\
    \ eps;\n}\n\ninline std::optional<Point<long double>> intersection(\n    const\
    \ HalfPlane& first,\n    const HalfPlane& second,\n    long double eps\n) {\n\
    \    long double denominator = cross(first.direction, second.direction);\n   \
    \ if (std::fabs(denominator) <= eps) return std::nullopt;\n    long double ratio\
    \ = cross(\n        second.point - first.point,\n        second.direction\n  \
    \  ) / denominator;\n    return first.point + first.direction * ratio;\n}\n\n\
    inline void merge_same_direction(\n    std::vector<HalfPlane>& half_planes,\n\
    \    const HalfPlane& half_plane,\n    long double eps\n) {\n    if (\n      \
    \  half_planes.empty() ||\n        !same_direction(half_planes.back(), half_plane,\
    \ eps)\n    ) {\n        half_planes.push_back(half_plane);\n        return;\n\
    \    }\n    if (more_restrictive(half_plane, half_planes.back(), eps)) {\n   \
    \     half_planes.back() = half_plane;\n    }\n}\n\ninline void merge_cyclic_ends(\n\
    \    std::vector<HalfPlane>& half_planes,\n    long double eps\n) {\n    if (\n\
    \        half_planes.size() < 2 ||\n        !same_direction(half_planes.front(),\
    \ half_planes.back(), eps)\n    ) {\n        return;\n    }\n    if (more_restrictive(half_planes.back(),\
    \ half_planes.front(), eps)) {\n        half_planes.front() = half_planes.back();\n\
    \    }\n    half_planes.pop_back();\n}\n\ninline bool has_feasible_point(\n  \
    \  std::vector<HalfPlane> half_planes,\n    long double eps\n) {\n    std::mt19937_64\
    \ generator(0x6a09e667f3bcc909ULL);\n    std::shuffle(half_planes.begin(), half_planes.end(),\
    \ generator);\n\n    Point<long double> feasible(0, 0);\n    for (std::size_t\
    \ index = 0; index < half_planes.size(); ++index) {\n        const HalfPlane&\
    \ current = half_planes[index];\n        if (!outside(current, feasible, eps))\
    \ continue;\n\n        Point<long double> normal(\n            -current.direction.y,\n\
    \            current.direction.x\n        );\n        Point<long double> base\
    \ = normal * dot(normal, current.point);\n        long double lower = -std::numeric_limits<long\
    \ double>::infinity();\n        long double upper = std::numeric_limits<long double>::infinity();\n\
    \        for (std::size_t previous_index = 0;\n             previous_index < index;\n\
    \             ++previous_index) {\n            const HalfPlane& previous = half_planes[previous_index];\n\
    \            long double coefficient = cross(\n                previous.direction,\n\
    \                current.direction\n            );\n            long double constant\
    \ = cross(\n                previous.direction,\n                base - previous.point\n\
    \            );\n            if (std::fabs(coefficient) <= eps) {\n          \
    \      if (constant < -eps) return false;\n                continue;\n       \
    \     }\n\n            long double bound = (-eps - constant) / coefficient;\n\
    \            if (coefficient > 0) {\n                lower = std::max(lower, bound);\n\
    \            } else {\n                upper = std::min(upper, bound);\n     \
    \       }\n            if (lower > upper) return false;\n        }\n\n       \
    \ long double parameter = 0;\n        if (parameter < lower) parameter = lower;\n\
    \        if (parameter > upper) parameter = upper;\n        feasible = base +\
    \ current.direction * parameter;\n    }\n    return true;\n}\n\ninline bool has_bounded_recession_cone(\n\
    \    const std::vector<HalfPlane>& half_planes,\n    long double eps\n) {\n  \
    \  if (half_planes.empty()) return false;\n\n    constexpr long double pi = std::numbers::pi_v<long\
    \ double>;\n    long double maximum_gap =\n        half_planes.front().angle +\
    \ 2 * pi - half_planes.back().angle;\n    for (std::size_t index = 1; index <\
    \ half_planes.size(); ++index) {\n        maximum_gap = std::max(\n          \
    \  maximum_gap,\n            half_planes[index].angle - half_planes[index - 1].angle\n\
    \        );\n    }\n    return maximum_gap < pi - eps;\n}\n\n}  // namespace half_plane_intersection_detail\n\
    \n// Each directed line keeps its closed left half-plane. Returns the vertices\
    \ of\n// a bounded intersection with positive area in counterclockwise order.\
    \ Empty,\n// unbounded, and bounded zero-area intersections have distinct statuses.\n\
    template <Coordinate T>\nHalfPlaneIntersectionResult half_plane_intersection(\n\
    \    const std::vector<Line<T>>& half_planes,\n    long double eps = 1e-12L\n\
    ) {\n    using half_plane_intersection_detail::HalfPlane;\n    namespace detail\
    \ = half_plane_intersection_detail;\n\n    assert(eps >= 0);\n    std::vector<HalfPlane>\
    \ sorted;\n    sorted.reserve(half_planes.size());\n    for (const Line<T>& line\
    \ : half_planes) {\n        assert(line.a != line.b);\n        Point<long double>\
    \ point(line.a);\n        Point<long double> direction = Point<long double>(line.b)\
    \ - point;\n        long double length = norm(direction);\n        direction =\
    \ direction / length;\n        sorted.push_back(HalfPlane{point, direction});\n\
    \    }\n    if (!detail::has_feasible_point(sorted, eps)) {\n        return HalfPlaneIntersectionResult{\n\
    \            HalfPlaneIntersectionStatus::Empty,\n            {},\n        };\n\
    \    }\n    std::sort(sorted.begin(), sorted.end(), detail::direction_less);\n\
    \    if (!detail::has_bounded_recession_cone(sorted, eps)) {\n        return HalfPlaneIntersectionResult{\n\
    \            HalfPlaneIntersectionStatus::Unbounded,\n            {},\n      \
    \  };\n    }\n    if (sorted.size() < 3) {\n        return HalfPlaneIntersectionResult{\n\
    \            HalfPlaneIntersectionStatus::Degenerate,\n            {},\n     \
    \   };\n    }\n\n    std::vector<HalfPlane> unique;\n    unique.reserve(sorted.size());\n\
    \    for (const HalfPlane& half_plane : sorted) {\n        detail::merge_same_direction(unique,\
    \ half_plane, eps);\n    }\n    detail::merge_cyclic_ends(unique, eps);\n    if\
    \ (unique.size() < 3) {\n        return HalfPlaneIntersectionResult{\n       \
    \     HalfPlaneIntersectionStatus::Degenerate,\n            {},\n        };\n\
    \    }\n\n    std::deque<HalfPlane> deque;\n    for (const HalfPlane& half_plane\
    \ : unique) {\n        while (deque.size() >= 2) {\n            auto point = detail::intersection(\n\
    \                deque[deque.size() - 2],\n                deque.back(),\n   \
    \             eps\n            );\n            if (!point.has_value()) {\n   \
    \             return HalfPlaneIntersectionResult{\n                    HalfPlaneIntersectionStatus::Degenerate,\n\
    \                    {},\n                };\n            }\n            if (!detail::outside(half_plane,\
    \ *point, eps)) break;\n            deque.pop_back();\n        }\n        while\
    \ (deque.size() >= 2) {\n            auto point = detail::intersection(deque[0],\
    \ deque[1], eps);\n            if (!point.has_value()) {\n                return\
    \ HalfPlaneIntersectionResult{\n                    HalfPlaneIntersectionStatus::Degenerate,\n\
    \                    {},\n                };\n            }\n            if (!detail::outside(half_plane,\
    \ *point, eps)) break;\n            deque.pop_front();\n        }\n        deque.push_back(half_plane);\n\
    \    }\n\n    while (deque.size() >= 3) {\n        auto point = detail::intersection(\n\
    \            deque[deque.size() - 2],\n            deque.back(),\n           \
    \ eps\n        );\n        if (!point.has_value()) {\n            return HalfPlaneIntersectionResult{\n\
    \                HalfPlaneIntersectionStatus::Degenerate,\n                {},\n\
    \            };\n        }\n        if (!detail::outside(deque.front(), *point,\
    \ eps)) break;\n        deque.pop_back();\n    }\n    while (deque.size() >= 3)\
    \ {\n        auto point = detail::intersection(deque[0], deque[1], eps);\n   \
    \     if (!point.has_value()) {\n            return HalfPlaneIntersectionResult{\n\
    \                HalfPlaneIntersectionStatus::Degenerate,\n                {},\n\
    \            };\n        }\n        if (!detail::outside(deque.back(), *point,\
    \ eps)) break;\n        deque.pop_front();\n    }\n    if (deque.size() < 3) {\n\
    \        return HalfPlaneIntersectionResult{\n            HalfPlaneIntersectionStatus::Degenerate,\n\
    \            {},\n        };\n    }\n\n    std::vector<Point<long double>> polygon;\n\
    \    polygon.reserve(deque.size());\n    for (std::size_t index = 0; index < deque.size();\
    \ ++index) {\n        auto point = detail::intersection(\n            deque[index],\n\
    \            deque[(index + 1) % deque.size()],\n            eps\n        );\n\
    \        if (!point.has_value()) {\n            return HalfPlaneIntersectionResult{\n\
    \                HalfPlaneIntersectionStatus::Degenerate,\n                {},\n\
    \            };\n        }\n        if (\n            polygon.empty() ||\n   \
    \         distance(polygon.back(), *point) > eps\n        ) {\n            polygon.push_back(*point);\n\
    \        }\n    }\n    if (\n        polygon.size() >= 2 &&\n        distance(polygon.front(),\
    \ polygon.back()) <= eps\n    ) {\n        polygon.pop_back();\n    }\n    if\
    \ (polygon.size() < 3) {\n        return HalfPlaneIntersectionResult{\n      \
    \      HalfPlaneIntersectionStatus::Degenerate,\n            {},\n        };\n\
    \    }\n\n    long double signed_area2 = 0;\n    Point<long double> origin = polygon.front();\n\
    \    for (std::size_t index = 1; index + 1 < polygon.size(); ++index) {\n    \
    \    signed_area2 += cross(\n            polygon[index] - origin,\n          \
    \  polygon[index + 1] - origin\n        );\n    }\n    if (signed_area2 <= eps)\
    \ {\n        return HalfPlaneIntersectionResult{\n            HalfPlaneIntersectionStatus::Degenerate,\n\
    \            {},\n        };\n    }\n\n    auto first = std::min_element(polygon.begin(),\
    \ polygon.end());\n    std::rotate(polygon.begin(), first, polygon.end());\n \
    \   return HalfPlaneIntersectionResult{\n        HalfPlaneIntersectionStatus::Bounded,\n\
    \        std::move(polygon),\n    };\n}\n\n}  // namespace geometry\n}  // namespace\
    \ m1une\n\n\n#line 1 \"geometry/minkowski_sum.hpp\"\n\n\n\n#line 8 \"geometry/minkowski_sum.hpp\"\
    \n\n#line 1 \"geometry/detail/convex_polygon_normalize.hpp\"\n\n\n\n#line 8 \"\
    geometry/detail/convex_polygon_normalize.hpp\"\n\n#line 10 \"geometry/detail/convex_polygon_normalize.hpp\"\
    \n\nnamespace m1une {\nnamespace geometry {\nnamespace convex_polygon_detail {\n\
    \ntemplate <PointRecord P>\nwide_type<typename P::coordinate_type> boundary_area2(const\
    \ std::vector<P>& polygon) {\n    using T = typename P::coordinate_type;\n   \
    \ wide_type<T> result = 0;\n    for (std::size_t index = 0; index < polygon.size();\
    \ ++index) {\n        result += cross(\n            polygon[index],\n        \
    \    polygon[(index + 1) % polygon.size()]\n        );\n    }\n    return result;\n\
    }\n\ntemplate <PointRecord P>\nstd::vector<P> normalize_convex_boundary(\n   \
    \ std::vector<P> polygon,\n    long double eps\n) {\n    using T = typename P::coordinate_type;\n\
    \    if (polygon.size() >= 2 && static_cast<const Point<T>&>(polygon.front())\
    \ ==\n            static_cast<const Point<T>&>(polygon.back())) {\n        polygon.pop_back();\n\
    \    }\n    polygon.erase(\n        std::unique(polygon.begin(), polygon.end(),\n\
    \            [](const Point<T>& a, const Point<T>& b) { return a == b; }),\n \
    \       polygon.end()\n    );\n    if (polygon.size() >= 2 && static_cast<const\
    \ Point<T>&>(polygon.front()) ==\n            static_cast<const Point<T>&>(polygon.back()))\
    \ {\n        polygon.pop_back();\n    }\n    if (polygon.size() <= 1) return polygon;\n\
    \    if (\n        polygon.size() >= 3 &&\n        sign<T>(boundary_area2(polygon),\
    \ eps) < 0\n    ) {\n        std::reverse(polygon.begin(), polygon.end());\n \
    \   }\n\n    const auto start = std::min_element(\n        polygon.begin(),\n\
    \        polygon.end(),\n        [](const Point<T>& first, const Point<T>& second)\
    \ {\n            if (first.y != second.y) return first.y < second.y;\n       \
    \     return first.x < second.x;\n        }\n    );\n    std::rotate(polygon.begin(),\
    \ start, polygon.end());\n\n    if (polygon.size() >= 3) {\n        std::vector<P>\
    \ cleaned;\n        const std::size_t size = polygon.size();\n        cleaned.reserve(size);\n\
    \        for (std::size_t index = 0; index < size; ++index) {\n            const\
    \ Point<T>& previous = polygon[(index + size - 1) % size];\n            const\
    \ Point<T>& current = polygon[index];\n            const Point<T>& next = polygon[(index\
    \ + 1) % size];\n            if (\n                orientation(previous, current,\
    \ next, eps) != 0 ||\n                sign<T>(dot(current - previous, next - current),\
    \ eps) < 0\n            ) {\n                cleaned.push_back(polygon[index]);\n\
    \            }\n        }\n        polygon = std::move(cleaned);\n    }\n    return\
    \ polygon;\n}\n\n}  // namespace convex_polygon_detail\n}  // namespace geometry\n\
    }  // namespace m1une\n\n\n#line 10 \"geometry/minkowski_sum.hpp\"\n\nnamespace\
    \ m1une {\nnamespace geometry {\n\n// Returns the normalized boundary of the Minkowski\
    \ sum of two nonempty\n// ordered convex polygons.\ntemplate <Coordinate T>\n\
    std::vector<Point<T>> minkowski_sum(\n    std::vector<Point<T>> first,\n    std::vector<Point<T>>\
    \ second,\n    long double eps = 1e-12L\n) {\n    assert(!first.empty());\n  \
    \  assert(!second.empty());\n    first = convex_polygon_detail::normalize_convex_boundary(\n\
    \        std::move(first),\n        eps\n    );\n    second = convex_polygon_detail::normalize_convex_boundary(\n\
    \        std::move(second),\n        eps\n    );\n\n    if (first.size() == 1\
    \ || second.size() == 1) {\n        if (second.size() == 1) std::swap(first, second);\n\
    \        for (Point<T>& point : second) point += first[0];\n        return convex_polygon_detail::normalize_convex_boundary(\n\
    \            std::move(second),\n            eps\n        );\n    }\n\n    std::vector<Point<T>>\
    \ first_edges;\n    std::vector<Point<T>> second_edges;\n    first_edges.reserve(first.size());\n\
    \    second_edges.reserve(second.size());\n    for (std::size_t index = 0; index\
    \ < first.size(); ++index) {\n        first_edges.push_back(\n            first[(index\
    \ + 1) % first.size()] - first[index]\n        );\n    }\n    for (std::size_t\
    \ index = 0; index < second.size(); ++index) {\n        second_edges.push_back(\n\
    \            second[(index + 1) % second.size()] - second[index]\n        );\n\
    \    }\n\n    Point<T> current = first.front() + second.front();\n    std::vector<Point<T>>\
    \ result;\n    result.reserve(first.size() + second.size());\n    result.push_back(current);\n\
    \    std::size_t first_index = 0;\n    std::size_t second_index = 0;\n    while\
    \ (\n        first_index < first_edges.size() ||\n        second_index < second_edges.size()\n\
    \    ) {\n        Point<T> step;\n        if (first_index == first_edges.size())\
    \ {\n            step = second_edges[second_index++];\n        } else if (second_index\
    \ == second_edges.size()) {\n            step = first_edges[first_index++];\n\
    \        } else {\n            const auto turn = cross(\n                first_edges[first_index],\n\
    \                second_edges[second_index]\n            );\n            if (turn\
    \ > 0) {\n                step = first_edges[first_index++];\n            } else\
    \ if (turn < 0) {\n                step = second_edges[second_index++];\n    \
    \        } else {\n                step = first_edges[first_index++] +\n     \
    \                  second_edges[second_index++];\n            }\n        }\n \
    \       current += step;\n        if (\n            first_index < first_edges.size()\
    \ ||\n            second_index < second_edges.size()\n        ) {\n          \
    \  result.push_back(current);\n        }\n    }\n    return convex_polygon_detail::normalize_convex_boundary(\n\
    \        std::move(result),\n        eps\n    );\n}\n\n}  // namespace geometry\n\
    }  // namespace m1une\n\n\n#line 22 \"geometry/convex_polygon.hpp\"\n\nnamespace\
    \ m1une {\nnamespace geometry {\n\nnamespace convex_polygon_detail {\n\ninline\
    \ bool points_close(\n    const Point<long double>& first,\n    const Point<long\
    \ double>& second,\n    long double eps\n) {\n    return geometry::distance(first,\
    \ second) <= eps;\n}\n\ninline std::vector<Point<long double>> clean_polygon(\n\
    \    std::vector<Point<long double>> polygon,\n    long double eps\n) {\n    if\
    \ (polygon.empty()) return polygon;\n\n    std::vector<Point<long double>> deduplicated;\n\
    \    for (const Point<long double>& point : polygon) {\n        if (\n       \
    \     deduplicated.empty() ||\n            !points_close(deduplicated.back(),\
    \ point, eps)\n        ) {\n            deduplicated.push_back(point);\n     \
    \   }\n    }\n    if (\n        deduplicated.size() >= 2 &&\n        points_close(\n\
    \            deduplicated.front(),\n            deduplicated.back(),\n       \
    \     eps\n        )\n    ) {\n        deduplicated.pop_back();\n    }\n    if\
    \ (deduplicated.size() <= 2) return deduplicated;\n    std::vector<Point<long\
    \ double>> cleaned;\n    const std::size_t size = deduplicated.size();\n    cleaned.reserve(size);\n\
    \    for (std::size_t index = 0; index < size; ++index) {\n        const Point<long\
    \ double>& previous =\n            deduplicated[(index + size - 1) % size];\n\
    \        const Point<long double>& current = deduplicated[index];\n        const\
    \ Point<long double>& next =\n            deduplicated[(index + 1) % size];\n\
    \        if (\n            orientation(previous, current, next, eps) != 0 ||\n\
    \            dot(current - previous, next - current) < -eps\n        ) {\n   \
    \         cleaned.push_back(current);\n        }\n    }\n    return cleaned;\n\
    }\n\n}  // namespace convex_polygon_detail\n\ntemplate <PointRecord P>\nbool is_convex_polygon(\n\
    \    const std::vector<P>& polygon,\n    bool strict = false,\n    long double\
    \ eps = 1e-12L\n) {\n    using T = typename P::coordinate_type;\n    std::size_t\
    \ size = polygon.size();\n    if (size >= 2 &&\n        static_cast<const Point<T>&>(polygon.front())\
    \ ==\n            static_cast<const Point<T>&>(polygon.back())) size--;\n    if\
    \ (size < 3) return false;\n\n    int direction = 0;\n    for (std::size_t index\
    \ = 0; index < size; ++index) {\n        const Point<T>& current = polygon[index];\n\
    \        const Point<T>& next = polygon[(index + 1) % size];\n        const Point<T>&\
    \ after = polygon[(index + 2) % size];\n        if (current == next) return false;\n\
    \        const int turn = orientation(current, next, after, eps);\n        if\
    \ (turn == 0) {\n            if (strict) return false;\n            continue;\n\
    \        }\n        if (direction != 0 && direction != turn) return false;\n \
    \       direction = turn;\n    }\n    return !strict || direction != 0;\n}\n\n\
    template <Coordinate T>\nbool is_convex_polygon(\n    const std::vector<Point<T>>&\
    \ polygon,\n    bool strict = false,\n    long double eps = 1e-12L\n) {\n    return\
    \ is_convex_polygon<Point<T>>(polygon, strict, eps);\n}\n\ntemplate <PointRecord\
    \ P>\nstd::vector<P> normalize_convex_polygon(\n    std::vector<P> polygon,\n\
    \    long double eps = 1e-12L\n) {\n    return convex_polygon_detail::normalize_convex_boundary(\n\
    \        std::move(polygon),\n        eps\n    );\n}\n\ntemplate <Coordinate T>\n\
    std::vector<Point<T>> normalize_convex_polygon(\n    std::vector<Point<T>> polygon,\n\
    \    long double eps = 1e-12L\n) {\n    return normalize_convex_polygon<Point<T>>(std::move(polygon),\
    \ eps);\n}\n\ntemplate <PointRecord P>\nPointInPolygon point_in_convex_polygon(\n\
    \    const std::vector<P>& polygon,\n    const Point<typename P::coordinate_type>&\
    \ point,\n    long double eps = 1e-12L\n) {\n    using T = typename P::coordinate_type;\n\
    \    const std::size_t size = polygon.size();\n    if (size == 0) return PointInPolygon::Outside;\n\
    \    if (size == 1) {\n        return distance(polygon[0], point) <= eps\n   \
    \         ? PointInPolygon::Boundary\n            : PointInPolygon::Outside;\n\
    \    }\n    if (size == 2) {\n        return on_segment(Segment<T>{polygon[0],\
    \ polygon[1]}, point, eps)\n            ? PointInPolygon::Boundary\n         \
    \   : PointInPolygon::Outside;\n    }\n\n    const int order = orientation(\n\
    \        polygon[0],\n        polygon[1],\n        polygon[size - 1],\n      \
    \  eps\n    );\n    if (order == 0) return point_in_polygon(polygon, point, eps);\n\
    \    auto vertex = [&](std::size_t index) -> const Point<T>& {\n        if (order\
    \ > 0 || index == 0) return polygon[index];\n        return polygon[size - index];\n\
    \    };\n\n    const int first_side = orientation(vertex(0), vertex(1), point,\
    \ eps);\n    const int last_side =\n        orientation(vertex(0), vertex(size\
    \ - 1), point, eps);\n    if (first_side < 0 || last_side > 0) {\n        return\
    \ PointInPolygon::Outside;\n    }\n    if (first_side == 0) {\n        return\
    \ on_segment(Segment<T>{vertex(0), vertex(1)}, point, eps)\n            ? PointInPolygon::Boundary\n\
    \            : PointInPolygon::Outside;\n    }\n    if (last_side == 0) {\n  \
    \      return on_segment(\n            Segment<T>{vertex(0), vertex(size - 1)},\n\
    \            point,\n            eps\n        )\n            ? PointInPolygon::Boundary\n\
    \            : PointInPolygon::Outside;\n    }\n\n    std::size_t left = 1;\n\
    \    std::size_t right = size - 1;\n    while (right - left >= 2) {\n        const\
    \ std::size_t middle = (left + right) / 2;\n        if (orientation(vertex(0),\
    \ vertex(middle), point, eps) >= 0) {\n            left = middle;\n        } else\
    \ {\n            right = middle;\n        }\n    }\n    const int triangle_side\
    \ =\n        orientation(vertex(left), vertex(right), point, eps);\n    if (triangle_side\
    \ < 0) return PointInPolygon::Outside;\n    if (triangle_side == 0) return PointInPolygon::Boundary;\n\
    \    return PointInPolygon::Inside;\n}\n\ntemplate <Coordinate T>\nPointInPolygon\
    \ point_in_convex_polygon(\n    const std::vector<Point<T>>& polygon,\n    const\
    \ Point<T>& point,\n    long double eps = 1e-12L\n) {\n    return point_in_convex_polygon<Point<T>>(polygon,\
    \ point, eps);\n}\n\ntemplate <Coordinate T>\nclass ConvexPolygon {\n   public:\n\
    \    using Wide = wide_type<T>;\n\n   private:\n    std::vector<Point<T>> points;\n\
    \    std::vector<Wide> area_prefix;\n    long double epsilon;\n\n    template\
    \ <class Compare>\n    int periodic_best(Compare better) const {\n        const\
    \ int size = int(points.size());\n        int left = 0;\n        int middle =\
    \ size;\n        int right = 2 * size;\n        while (right - left > 2) {\n \
    \           const int left_middle = (left + middle) / 2;\n            const int\
    \ right_middle = (middle + right + 1) / 2;\n            if (better(left_middle\
    \ % size, middle % size)) {\n                right = middle;\n               \
    \ middle = left_middle;\n            } else if (better(right_middle % size, middle\
    \ % size)) {\n                left = middle;\n                middle = right_middle;\n\
    \            } else {\n                left = left_middle;\n                right\
    \ = right_middle;\n            }\n        }\n        return middle % size;\n \
    \   }\n\n    int previous(int index) const {\n        return index == 0 ? int(points.size())\
    \ - 1 : index - 1;\n    }\n\n    int next(int index) const {\n        return index\
    \ + 1 == int(points.size()) ? 0 : index + 1;\n    }\n\n   public:\n    explicit\
    \ ConvexPolygon(\n        std::vector<Point<T>> polygon,\n        long double\
    \ eps = 1e-12L\n    )\n        : points(normalize_convex_polygon(std::move(polygon),\
    \ eps)),\n          epsilon(eps) {\n        assert(\n            points.size()\
    \ <=\n            static_cast<std::size_t>(\n                std::numeric_limits<int>::max()\
    \ / 2\n            )\n        );\n        assert(\n            points.size() <\
    \ 3 ||\n            is_convex_polygon(points, true, epsilon)\n        );\n   \
    \     area_prefix.resize(2 * points.size() + 1, Wide(0));\n        for (std::size_t\
    \ index = 0; index < 2 * points.size(); ++index) {\n            area_prefix[index\
    \ + 1] =\n                area_prefix[index] +\n                cross(\n     \
    \               points[index % points.size()],\n                    points[(index\
    \ + 1) % points.size()]\n                );\n        }\n    }\n\n    int size()\
    \ const noexcept {\n        return int(points.size());\n    }\n\n    bool empty()\
    \ const noexcept {\n        return points.empty();\n    }\n\n    const std::vector<Point<T>>&\
    \ vertices() const noexcept {\n        return points;\n    }\n\n    const Point<T>&\
    \ operator[](int index) const {\n        assert(0 <= index && index < size());\n\
    \        return points[index];\n    }\n\n    ConvexPolygon operator+(const ConvexPolygon&\
    \ other) const {\n        const long double eps = std::max(epsilon, other.epsilon);\n\
    \        return ConvexPolygon(\n            minkowski_sum(points, other.points,\
    \ eps),\n            eps\n        );\n    }\n\n    template <typename Scalar>\n\
    \    requires (std::is_arithmetic_v<Scalar> || Coordinate<Scalar>)\n    ConvexPolygon<std::common_type_t<T,\
    \ Scalar>> operator*(Scalar scalar) const {\n        using Result = std::common_type_t<T,\
    \ Scalar>;\n        std::vector<Point<Result>> scaled;\n        scaled.reserve(points.size());\n\
    \        for (const Point<T>& point : points) {\n            scaled.push_back(point\
    \ * scalar);\n        }\n        return ConvexPolygon<Result>(std::move(scaled),\
    \ epsilon);\n    }\n\n    template <typename Scalar>\n    requires (std::is_arithmetic_v<Scalar>\
    \ || Coordinate<Scalar>)\n    friend ConvexPolygon<std::common_type_t<T, Scalar>>\
    \ operator*(\n        Scalar scalar,\n        const ConvexPolygon& polygon\n \
    \   ) {\n        return polygon * scalar;\n    }\n\n    Wide area2() const {\n\
    \        if (points.empty()) return Wide(0);\n        return area_prefix[points.size()];\n\
    \    }\n\n    Wide chain_area2(int first, int last) const {\n        assert(0\
    \ <= first && first < size());\n        assert(0 <= last && last < size());\n\
    \        int extended_last = last;\n        if (extended_last < first) extended_last\
    \ += size();\n        return\n            area_prefix[extended_last] - area_prefix[first]\
    \ +\n            cross(points[last], points[first]);\n    }\n\n    PointInPolygon\
    \ contains(const Point<T>& point) const {\n        return point_in_convex_polygon(points,\
    \ point, epsilon);\n    }\n\n    std::pair<Wide, int> min_dot(const Point<T>&\
    \ direction) const {\n        assert(!points.empty());\n        const int index\
    \ = periodic_best([&](int first, int second) {\n            return dot(points[first],\
    \ direction) <\n                   dot(points[second], direction);\n        });\n\
    \        return std::pair<Wide, int>(dot(points[index], direction), index);\n\
    \    }\n\n    std::pair<Wide, int> max_dot(const Point<T>& direction) const {\n\
    \        assert(!points.empty());\n        const int index = periodic_best([&](int\
    \ first, int second) {\n            return dot(points[first], direction) >\n \
    \                  dot(points[second], direction);\n        });\n        return\
    \ std::pair<Wide, int>(dot(points[index], direction), index);\n    }\n\n    std::pair<int,\
    \ int> tangent_vertices(const Point<T>& point) const {\n        assert(points.size()\
    \ >= 3);\n        assert(contains(point) == PointInPolygon::Outside);\n      \
    \  int first = periodic_best([&](int left, int right) {\n            return orientation(point,\
    \ points[left], points[right], epsilon) < 0;\n        });\n        int second\
    \ = periodic_best([&](int left, int right) {\n            return orientation(point,\
    \ points[left], points[right], epsilon) > 0;\n        });\n        if (\n    \
    \        orientation(\n                point,\n                points[first],\n\
    \                points[previous(first)],\n                epsilon\n         \
    \   ) == 0\n        ) {\n            first = previous(first);\n        }\n   \
    \     if (\n            orientation(\n                point,\n               \
    \ points[second],\n                points[next(second)],\n                epsilon\n\
    \            ) == 0\n        ) {\n            second = next(second);\n       \
    \ }\n        return std::pair<int, int>(first, second);\n    }\n};\n\ntemplate\
    \ <Coordinate T>\nstd::optional<Point<long double>> centroid(\n    const ConvexPolygon<T>&\
    \ polygon,\n    long double eps = 1e-12L\n) {\n    return polygon_centroid(polygon.vertices(),\
    \ eps);\n}\n\nnamespace convex_polygon_detail {\n\ntemplate <Coordinate T>\nclass\
    \ MinkowskiDifferenceView {\n   private:\n    struct Cycle {\n        const ConvexPolygon<T>*\
    \ polygon;\n        int start;\n        bool negate;\n\n        int edge_count()\
    \ const {\n            return polygon->size() >= 2 ? polygon->size() : 0;\n  \
    \      }\n\n        Point<T> point(int index) const {\n            const int size\
    \ = polygon->size();\n            const Point<T>& result = (*polygon)[(start +\
    \ index) % size];\n            return negate ? -result : result;\n        }\n\n\
    \        Point<T> edge(int index) const {\n            return point((index + 1)\
    \ % polygon->size()) - point(index);\n        }\n    };\n\n    Cycle first;\n\
    \    Cycle second;\n\n    std::pair<int, int> prefixes(int rank) const {\n   \
    \     const int first_size = first.edge_count();\n        const int second_size\
    \ = second.edge_count();\n        if (first_size + second_size == 0) {\n     \
    \       return std::pair<int, int>(0, 0);\n        }\n\n        int low = std::max(0,\
    \ rank - second_size);\n        int high = std::min(rank, first_size);\n     \
    \   while (low <= high) {\n            const int first_prefix = (low + high) /\
    \ 2;\n            const int second_prefix = rank - first_prefix;\n           \
    \ if (\n                first_prefix > 0 &&\n                second_prefix < second_size\
    \ &&\n                entry_less(\n                    second.edge(second_prefix),\n\
    \                    1,\n                    first.edge(first_prefix - 1),\n \
    \                   0\n                )\n            ) {\n                high\
    \ = first_prefix - 1;\n                continue;\n            }\n            if\
    \ (\n                second_prefix > 0 &&\n                first_prefix < first_size\
    \ &&\n                entry_less(\n                    first.edge(first_prefix),\n\
    \                    0,\n                    second.edge(second_prefix - 1),\n\
    \                    1\n                )\n            ) {\n                low\
    \ = first_prefix + 1;\n                continue;\n            }\n            return\
    \ std::pair<int, int>(first_prefix, second_prefix);\n        }\n        assert(false);\n\
    \        return std::pair<int, int>(0, 0);\n    }\n\n    static int direction_half(const\
    \ Point<T>& direction) {\n        return\n            direction.y > 0 ||\n   \
    \         (direction.y == 0 && direction.x >= 0)\n            ? 0\n          \
    \  : 1;\n    }\n\n    static bool entry_less(\n        const Point<T>& left,\n\
    \        int left_cycle,\n        const Point<T>& right,\n        int right_cycle\n\
    \    ) {\n        if constexpr (std::floating_point<T>) {\n            long double\
    \ left_angle = std::atan2(\n                static_cast<long double>(left.y),\n\
    \                static_cast<long double>(left.x)\n            );\n          \
    \  long double right_angle = std::atan2(\n                static_cast<long double>(right.y),\n\
    \                static_cast<long double>(right.x)\n            );\n         \
    \   if (left_angle < 0) {\n                left_angle += 2 * std::numbers::pi_v<long\
    \ double>;\n            }\n            if (right_angle < 0) {\n              \
    \  right_angle += 2 * std::numbers::pi_v<long double>;\n            }\n      \
    \      if (left_angle != right_angle) return left_angle < right_angle;\n     \
    \       return left_cycle < right_cycle;\n        }\n        const int left_half\
    \ = direction_half(left);\n        const int right_half = direction_half(right);\n\
    \        if (left_half != right_half) return left_half < right_half;\n       \
    \ const auto turn = cross(left, right);\n        if (turn != 0) return turn >\
    \ 0;\n        return left_cycle < right_cycle;\n    }\n\n    static int negated_start(const\
    \ ConvexPolygon<T>& polygon) {\n        if (polygon.size() <= 1) return 0;\n \
    \       int result = polygon.max_dot(Point<T>(0, 1)).second;\n        const int\
    \ previous = result == 0 ? polygon.size() - 1 : result - 1;\n        const int\
    \ next = result + 1 == polygon.size() ? 0 : result + 1;\n        for (const int\
    \ candidate : {previous, next}) {\n            if (\n                polygon[candidate].y\
    \ == polygon[result].y &&\n                polygon[candidate].x > polygon[result].x\n\
    \            ) {\n                result = candidate;\n            }\n       \
    \ }\n        return result;\n    }\n\n   public:\n    MinkowskiDifferenceView(\n\
    \        const ConvexPolygon<T>& minuend,\n        const ConvexPolygon<T>& subtrahend\n\
    \    )\n        : first{&minuend, 0, false},\n          second{&subtrahend, negated_start(subtrahend),\
    \ true} {\n        assert(!minuend.empty());\n        assert(!subtrahend.empty());\n\
    \    }\n\n    int size() const {\n        const int edge_count =\n           \
    \ first.edge_count() + second.edge_count();\n        return edge_count == 0 ?\
    \ 1 : edge_count;\n    }\n\n    Point<T> operator[](int rank) const {\n      \
    \  assert(0 <= rank && rank < size());\n        const auto [first_prefix, second_prefix]\
    \ = prefixes(rank);\n        return\n            first.point(first_prefix % first.polygon->size())\
    \ +\n            second.point(second_prefix % second.polygon->size());\n    }\n\
    \n    std::pair<Point<T>, Point<T>> components(int rank) const {\n        assert(0\
    \ <= rank && rank < size());\n        const auto [first_prefix, second_prefix]\
    \ = prefixes(rank);\n        return std::pair<Point<T>, Point<T>>(\n         \
    \   first.point(first_prefix % first.polygon->size()),\n            -second.point(second_prefix\
    \ % second.polygon->size())\n        );\n    }\n};\n\nstruct OriginLocation {\n\
    \    PointInPolygon location;\n    int outside_edge;\n    std::array<int, 3> simplex;\n\
    \    int simplex_size;\n};\n\ntemplate <Coordinate T, class Polygon>\nOriginLocation\
    \ locate_origin(\n    const Polygon& polygon,\n    long double eps\n) {\n    const\
    \ int size = polygon.size();\n    assert(size >= 3);\n    const Point<T> origin;\n\
    \    const Point<T> base = polygon[0];\n    int first = 1;\n    if (\n       \
    \ size >= 4 &&\n        orientation(base, polygon[1], polygon[2], eps) == 0 &&\n\
    \        dot(polygon[1] - base, polygon[2] - polygon[1]) > 0\n    ) {\n      \
    \  first = 2;\n    }\n    const int last = size - 1;\n\n    const int first_side\
    \ = orientation(base, polygon[first], origin, eps);\n    const int last_side =\
    \ orientation(base, polygon[last], origin, eps);\n    if (first_side < 0) {\n\
    \        return OriginLocation{\n            PointInPolygon::Outside,\n      \
    \      0,\n            std::array<int, 3>{0, 0, 0},\n            0,\n        };\n\
    \    }\n    if (last_side > 0) {\n        return OriginLocation{\n           \
    \ PointInPolygon::Outside,\n            last,\n            std::array<int, 3>{0,\
    \ 0, 0},\n            0,\n        };\n    }\n    if (first_side == 0) {\n    \
    \    if (on_segment(Segment<T>{base, polygon[first]}, origin, eps)) {\n      \
    \      return OriginLocation{\n                PointInPolygon::Boundary,\n   \
    \             -1,\n                std::array<int, 3>{0, first, 0},\n        \
    \        2,\n            };\n        }\n        return OriginLocation{\n     \
    \       PointInPolygon::Outside,\n            first,\n            std::array<int,\
    \ 3>{0, 0, 0},\n            0,\n        };\n    }\n    if (last_side == 0) {\n\
    \        if (on_segment(Segment<T>{base, polygon[last]}, origin, eps)) {\n   \
    \         return OriginLocation{\n                PointInPolygon::Boundary,\n\
    \                -1,\n                std::array<int, 3>{0, last, 0},\n      \
    \          2,\n            };\n        }\n        return OriginLocation{\n   \
    \         PointInPolygon::Outside,\n            last - 1,\n            std::array<int,\
    \ 3>{0, 0, 0},\n            0,\n        };\n    }\n\n    int left = first;\n \
    \   int right = last;\n    while (right - left >= 2) {\n        const int middle\
    \ = (left + right) / 2;\n        if (orientation(base, polygon[middle], origin,\
    \ eps) >= 0) {\n            left = middle;\n        } else {\n            right\
    \ = middle;\n        }\n    }\n    const int side = orientation(polygon[left],\
    \ polygon[right], origin, eps);\n    if (side < 0) {\n        return OriginLocation{\n\
    \            PointInPolygon::Outside,\n            left,\n            std::array<int,\
    \ 3>{0, 0, 0},\n            0,\n        };\n    }\n    if (side == 0) {\n    \
    \    const bool boundary = on_segment(\n            Segment<T>{polygon[left],\
    \ polygon[right]},\n            origin,\n            eps\n        );\n       \
    \ return OriginLocation{\n            boundary ? PointInPolygon::Boundary : PointInPolygon::Outside,\n\
    \            boundary ? -1 : left,\n            std::array<int, 3>{left, right,\
    \ 0},\n            boundary ? 2 : 0,\n        };\n    }\n    return OriginLocation{\n\
    \        PointInPolygon::Inside,\n        -1,\n        std::array<int, 3>{0, left,\
    \ right},\n        3,\n    };\n}\n\ntemplate <class Compare>\nint periodic_best(int\
    \ size, Compare better) {\n    int left = 0;\n    int middle = size;\n    int\
    \ right = 2 * size;\n    while (right - left > 2) {\n        const int left_middle\
    \ = (left + middle) / 2;\n        const int right_middle = (middle + right + 1)\
    \ / 2;\n        if (better(left_middle % size, middle % size)) {\n           \
    \ right = middle;\n            middle = left_middle;\n        } else if (better(right_middle\
    \ % size, middle % size)) {\n            left = middle;\n            middle =\
    \ right_middle;\n        } else {\n            left = left_middle;\n         \
    \   right = right_middle;\n        }\n    }\n    return middle % size;\n}\n\n\
    template <Coordinate T, class Polygon>\nstd::pair<int, int> tangent_vertices_from_origin(\n\
    \    const Polygon& polygon,\n    long double eps\n) {\n    const int size = polygon.size();\n\
    \    const Point<T> origin;\n    int first = periodic_best(size, [&](int left,\
    \ int right) {\n        return orientation(origin, polygon[left], polygon[right],\
    \ eps) < 0;\n    });\n    int second = periodic_best(size, [&](int left, int right)\
    \ {\n        return orientation(origin, polygon[left], polygon[right], eps) >\
    \ 0;\n    });\n    const int previous = first == 0 ? size - 1 : first - 1;\n \
    \   if (orientation(origin, polygon[first], polygon[previous], eps) == 0) {\n\
    \        first = previous;\n    }\n    const int next = second + 1 == size ? 0\
    \ : second + 1;\n    if (orientation(origin, polygon[second], polygon[next], eps)\
    \ == 0) {\n        second = next;\n    }\n    return std::pair<int, int>(first,\
    \ second);\n}\n\nstruct ClosestBoundaryFeature {\n    int first;\n    int second;\n\
    \    long double ratio;\n    long double distance;\n};\n\ntemplate <Coordinate\
    \ T, class Polygon>\nClosestBoundaryFeature closest_boundary_feature(\n    const\
    \ Polygon& polygon,\n    const OriginLocation& location,\n    long double eps\n\
    ) {\n    const int size = polygon.size();\n    assert(size >= 3);\n    assert(location.location\
    \ == PointInPolygon::Outside);\n    const Point<T> origin;\n\n    const auto tangents\
    \ = tangent_vertices_from_origin<T>(polygon, eps);\n    auto visible = [&](int\
    \ index) {\n        return orientation(\n            polygon[index],\n       \
    \     polygon[(index + 1) % size],\n            origin,\n            eps\n   \
    \     ) < 0;\n    };\n    auto forward_edges = [&](int start, int finish) {\n\
    \        return finish >= start ? finish - start : finish + size - start;\n  \
    \  };\n\n    int witness = location.outside_edge;\n    if (!visible(witness))\
    \ {\n        const int previous = witness == 0 ? size - 1 : witness - 1;\n   \
    \     const int next = witness + 1 == size ? 0 : witness + 1;\n        if (visible(previous))\
    \ {\n            witness = previous;\n        } else if (visible(next)) {\n  \
    \          witness = next;\n        }\n    }\n\n    int start = tangents.first;\n\
    \    int finish = tangents.second;\n    if (forward_edges(start, witness) >= forward_edges(start,\
    \ finish)) {\n        std::swap(start, finish);\n    }\n    int edge_count = forward_edges(start,\
    \ finish);\n    if (edge_count == 0) {\n        start = location.outside_edge;\n\
    \        finish = (start + 1) % size;\n        edge_count = 1;\n    }\n\n    auto\
    \ vertex = [&](int offset) {\n        return polygon[(start + offset) % size];\n\
    \    };\n    int left = 0;\n    int right = edge_count;\n    while (left < right)\
    \ {\n        const int middle = (left + right) / 2;\n        if (norm2(vertex(middle))\
    \ <= norm2(vertex(middle + 1))) {\n            right = middle;\n        } else\
    \ {\n            left = middle + 1;\n        }\n    }\n\n    ClosestBoundaryFeature\
    \ result{\n        (start + left) % size,\n        (start + left) % size,\n  \
    \      0,\n        norm(vertex(left)),\n    };\n    auto consider_edge = [&](int\
    \ first_offset, int second_offset) {\n        const Point<long double> first_point(vertex(first_offset));\n\
    \        const Point<long double> second_point(vertex(second_offset));\n     \
    \   const Point<long double> direction = second_point - first_point;\n       \
    \ long double ratio =\n            -dot(first_point, direction) / dot(direction,\
    \ direction);\n        ratio = std::clamp(ratio, 0.0L, 1.0L);\n        const long\
    \ double candidate_distance =\n            norm(first_point + direction * ratio);\n\
    \        if (candidate_distance < result.distance) {\n            result = ClosestBoundaryFeature{\n\
    \                (start + first_offset) % size,\n                (start + second_offset)\
    \ % size,\n                ratio,\n                candidate_distance,\n     \
    \       };\n        }\n    };\n    if (left > 0) {\n        consider_edge(left\
    \ - 1, left);\n    }\n    if (left < edge_count) {\n        consider_edge(left,\
    \ left + 1);\n    }\n    return result;\n}\n\ntemplate <Coordinate T, class Polygon>\n\
    long double distance_from_origin(\n    const Polygon& polygon,\n    long double\
    \ eps\n) {\n    const OriginLocation location = locate_origin<T>(polygon, eps);\n\
    \    if (location.location != PointInPolygon::Outside) return 0;\n    return closest_boundary_feature<T>(polygon,\
    \ location, eps).distance;\n}\n\ninline Point<long double> interpolate(\n    const\
    \ Point<long double>& first,\n    const Point<long double>& second,\n    long\
    \ double ratio\n) {\n    return first + (second - first) * ratio;\n}\n\ntemplate\
    \ <Coordinate T>\nClosestPoints\nclosest_points_from_difference(\n    const MinkowskiDifferenceView<T>&\
    \ difference,\n    long double eps\n) {\n    const OriginLocation location = locate_origin<T>(difference,\
    \ eps);\n    if (location.location == PointInPolygon::Outside) {\n        const\
    \ ClosestBoundaryFeature feature =\n            closest_boundary_feature<T>(difference,\
    \ location, eps);\n        const auto first_components = difference.components(feature.first);\n\
    \        const auto second_components = difference.components(feature.second);\n\
    \        return ClosestPoints{\n            interpolate(\n                Point<long\
    \ double>(first_components.first),\n                Point<long double>(second_components.first),\n\
    \                feature.ratio\n            ),\n            interpolate(\n   \
    \             Point<long double>(first_components.second),\n                Point<long\
    \ double>(second_components.second),\n                feature.ratio\n        \
    \    )\n        };\n    }\n\n    assert(location.simplex_size == 2 || location.simplex_size\
    \ == 3);\n    std::array<long double, 3> weight{0, 0, 0};\n    if (location.simplex_size\
    \ == 2) {\n        const Point<long double> first(difference[location.simplex[0]]);\n\
    \        const Point<long double> second(difference[location.simplex[1]]);\n \
    \       const Point<long double> direction = second - first;\n        weight[1]\
    \ = -dot(first, direction) / dot(direction, direction);\n        weight[1] = std::clamp(weight[1],\
    \ 0.0L, 1.0L);\n        weight[0] = 1 - weight[1];\n    } else {\n        const\
    \ Point<long double> first(difference[location.simplex[0]]);\n        const Point<long\
    \ double> second(difference[location.simplex[1]]);\n        const Point<long double>\
    \ third(difference[location.simplex[2]]);\n        const long double denominator\
    \ = cross(\n            second - first,\n            third - first\n        );\n\
    \        weight[0] = cross(second, third) / denominator;\n        weight[1] =\
    \ cross(third, first) / denominator;\n        weight[2] = cross(first, second)\
    \ / denominator;\n    }\n\n    Point<long double> first_result;\n    Point<long\
    \ double> second_result;\n    for (int index = 0; index < location.simplex_size;\
    \ ++index) {\n        const auto components = difference.components(\n       \
    \     location.simplex[index]\n        );\n        first_result += Point<long\
    \ double>(components.first) * weight[index];\n        second_result +=\n     \
    \       Point<long double>(components.second) * weight[index];\n    }\n    return\
    \ ClosestPoints{\n        first_result,\n        second_result\n    };\n}\n\n\
    }  // namespace convex_polygon_detail\n\ntemplate <Coordinate T>\nstd::vector<std::array<Point<T>,\
    \ 3>> triangulate_convex_polygon(\n    std::vector<Point<T>> polygon,\n    long\
    \ double eps = 1e-12L\n) {\n    polygon = normalize_convex_polygon(std::move(polygon),\
    \ eps);\n    if (polygon.size() < 3) return {};\n\n    std::vector<std::array<Point<T>,\
    \ 3>> result;\n    result.reserve(polygon.size() - 2);\n    for (std::size_t index\
    \ = 1; index + 1 < polygon.size(); ++index) {\n        std::array<Point<T>, 3>\
    \ triangle;\n        triangle[0] = polygon[0];\n        triangle[1] = polygon[index];\n\
    \        triangle[2] = polygon[index + 1];\n        result.push_back(std::move(triangle));\n\
    \    }\n    return result;\n}\n\ntemplate <PointRecord P>\nwide_type<typename\
    \ P::coordinate_type> convex_diameter2(\n    std::vector<P> polygon,\n    long\
    \ double eps = 1e-12L\n) {\n    using T = typename P::coordinate_type;\n    polygon\
    \ = normalize_convex_polygon(std::move(polygon), eps);\n    const std::size_t\
    \ size = polygon.size();\n    if (size <= 1) return 0;\n    if (size == 2) return\
    \ distance2(polygon[1], polygon[0]);\n\n    wide_type<T> result = 0;\n    std::size_t\
    \ opposite = 1;\n    for (std::size_t index = 0; index < size; ++index) {\n  \
    \      const std::size_t next = (index + 1) % size;\n        while (true) {\n\
    \            const std::size_t candidate = (opposite + 1) % size;\n          \
    \  const auto current_area =\n                cross(polygon[index], polygon[next],\
    \ polygon[opposite]);\n            const auto candidate_area =\n             \
    \   cross(polygon[index], polygon[next], polygon[candidate]);\n            if\
    \ (candidate_area <= current_area) break;\n            opposite = candidate;\n\
    \        }\n        result = std::max(\n            result,\n            distance2(polygon[index],\
    \ polygon[opposite])\n        );\n        result = std::max(\n            result,\n\
    \            distance2(polygon[next], polygon[opposite])\n        );\n    }\n\
    \    return result;\n}\n\ntemplate <Coordinate T>\nwide_type<T> convex_diameter2(\n\
    \    std::vector<Point<T>> polygon,\n    long double eps = 1e-12L\n) {\n    return\
    \ convex_diameter2<Point<T>>(std::move(polygon), eps);\n}\n\ntemplate <Coordinate\
    \ T>\nstd::vector<Point<long double>> convex_cut(\n    const std::vector<Point<T>>&\
    \ polygon,\n    const Line<T>& boundary,\n    long double eps = 1e-12L\n) {\n\
    \    assert(boundary.a != boundary.b);\n    std::vector<Point<long double>> input;\n\
    \    input.reserve(polygon.size());\n    for (const Point<T>& point : polygon)\
    \ input.emplace_back(point);\n    if (input.empty()) return input;\n\n    const\
    \ Point<long double> line_start(boundary.a);\n    const Point<long double> line_end(boundary.b);\n\
    \    const Line<long double> line{line_start, line_end};\n    std::vector<Point<long\
    \ double>> result;\n    Point<long double> previous = input.back();\n    int previous_side\
    \ = orientation(line_start, line_end, previous, eps);\n    for (const Point<long\
    \ double>& current : input) {\n        const int current_side =\n            orientation(line_start,\
    \ line_end, current, eps);\n        const bool previous_inside = previous_side\
    \ >= 0;\n        const bool current_inside = current_side >= 0;\n        if (previous_inside\
    \ != current_inside) {\n            const Line<long double> crossing{previous,\
    \ current};\n            const LinearIntersection intersection =\n           \
    \     linear_intersection(line, crossing, eps);\n            if (intersection.kind\
    \ == LinearIntersectionKind::Point) {\n                result.push_back(intersection.first);\n\
    \            }\n        }\n        if (current_inside) result.push_back(current);\n\
    \        previous = current;\n        previous_side = current_side;\n    }\n \
    \   return convex_polygon_detail::clean_polygon(std::move(result), eps);\n}\n\n\
    template <Coordinate T>\nbool convex_polygons_intersect(\n    const ConvexPolygon<T>&\
    \ first,\n    const ConvexPolygon<T>& second,\n    long double eps = 1e-12L\n\
    ) {\n    assert(!first.empty());\n    assert(!second.empty());\n    if (first.size()\
    \ <= 2 && second.size() <= 2) {\n        if (first.size() == 1 && second.size()\
    \ == 1) {\n            return distance(first[0], second[0]) <= eps;\n        }\n\
    \        if (first.size() == 1) {\n            return on_segment(\n          \
    \      Segment<T>{second[0], second[1]},\n                first[0],\n        \
    \        eps\n            );\n        }\n        if (second.size() == 1) {\n \
    \           return on_segment(\n                Segment<T>{first[0], first[1]},\n\
    \                second[0],\n                eps\n            );\n        }\n\
    \        return intersects(\n            Segment<T>{first[0], first[1]},\n   \
    \         Segment<T>{second[0], second[1]},\n            eps\n        );\n   \
    \ }\n\n    const convex_polygon_detail::MinkowskiDifferenceView<T> difference(\n\
    \        first,\n        second\n    );\n    return\n        convex_polygon_detail::locate_origin<T>(difference,\
    \ eps).location !=\n        PointInPolygon::Outside;\n}\n\ntemplate <Coordinate\
    \ T>\nbool convex_polygons_intersect(\n    const std::vector<Point<T>>& first,\n\
    \    const std::vector<Point<T>>& second,\n    long double eps = 1e-12L\n) {\n\
    \    assert(!first.empty());\n    assert(!second.empty());\n    std::vector<Point<T>>\
    \ negated;\n    negated.reserve(second.size());\n    for (const Point<T>& point\
    \ : second) negated.push_back(-point);\n    const std::vector<Point<T>> difference\
    \ =\n        minkowski_sum(first, std::move(negated), eps);\n    return\n    \
    \    point_in_convex_polygon(difference, Point<T>(), eps) !=\n        PointInPolygon::Outside;\n\
    }\n\ntemplate <Coordinate T>\nClosestPoints\nconvex_polygons_closest_points(\n\
    \    const ConvexPolygon<T>& first,\n    const ConvexPolygon<T>& second,\n   \
    \ long double eps = 1e-12L\n) {\n    assert(!first.empty());\n    assert(!second.empty());\n\
    \    if (first.size() <= 2 && second.size() <= 2) {\n        return closest_points(\n\
    \            Segment<T>{first[0], first[first.size() - 1]},\n            Segment<T>{second[0],\
    \ second[second.size() - 1]},\n            eps\n        );\n    }\n    const convex_polygon_detail::MinkowskiDifferenceView<T>\
    \ difference(\n        first,\n        second\n    );\n    return convex_polygon_detail::closest_points_from_difference(\n\
    \        difference,\n        eps\n    );\n}\n\ntemplate <Coordinate T>\nClosestPoints\n\
    convex_polygons_closest_points(\n    const std::vector<Point<T>>& first,\n   \
    \ const std::vector<Point<T>>& second,\n    long double eps = 1e-12L\n) {\n  \
    \  assert(!first.empty());\n    assert(!second.empty());\n    const ConvexPolygon<T>\
    \ first_query(first, eps);\n    const ConvexPolygon<T> second_query(second, eps);\n\
    \    return convex_polygons_closest_points(first_query, second_query, eps);\n\
    }\n\ntemplate <Coordinate T>\nlong double convex_polygons_distance(\n    const\
    \ ConvexPolygon<T>& first,\n    const ConvexPolygon<T>& second,\n    long double\
    \ eps = 1e-12L\n) {\n    assert(!first.empty());\n    assert(!second.empty());\n\
    \    if (first.size() <= 2 && second.size() <= 2) {\n        if (convex_polygons_intersect(first,\
    \ second, eps)) return 0;\n        if (first.size() == 1 && second.size() == 1)\
    \ {\n            return distance(first[0], second[0]);\n        }\n        if\
    \ (first.size() == 1) {\n            return distance(\n                Segment<T>{second[0],\
    \ second[1]},\n                first[0]\n            );\n        }\n        if\
    \ (second.size() == 1) {\n            return distance(\n                Segment<T>{first[0],\
    \ first[1]},\n                second[0]\n            );\n        }\n        return\
    \ distance(\n            Segment<T>{first[0], first[1]},\n            Segment<T>{second[0],\
    \ second[1]}\n        );\n    }\n\n    const convex_polygon_detail::MinkowskiDifferenceView<T>\
    \ difference(\n        first,\n        second\n    );\n    return convex_polygon_detail::distance_from_origin<T>(difference,\
    \ eps);\n}\n\ntemplate <Coordinate T>\nstd::vector<Point<long double>> convex_polygon_intersection(\n\
    \    const std::vector<Point<T>>& first,\n    const std::vector<Point<T>>& second,\n\
    \    long double eps = 1e-12L\n) {\n    using HalfPlane = half_plane_intersection_detail::HalfPlane;\n\
    \    namespace detail = half_plane_intersection_detail;\n\n    const std::vector<Point<T>>\
    \ normalized_first =\n        normalize_convex_polygon(first, eps);\n    const\
    \ std::vector<Point<T>> normalized_second =\n        normalize_convex_polygon(second,\
    \ eps);\n    assert(normalized_first.size() >= 3);\n    assert(normalized_second.size()\
    \ >= 3);\n    assert(is_convex_polygon(normalized_first, true, eps));\n    assert(is_convex_polygon(normalized_second,\
    \ true, eps));\n    if (!convex_polygons_intersect(\n            normalized_first,\n\
    \            normalized_second,\n            eps\n        )) {\n        return\
    \ {};\n    }\n\n    auto boundaries = [](const std::vector<Point<T>>& polygon)\
    \ {\n        std::vector<HalfPlane> result;\n        result.reserve(polygon.size());\n\
    \        for (std::size_t index = 0; index < polygon.size(); ++index) {\n    \
    \        const Point<long double> point(polygon[index]);\n            Point<long\
    \ double> direction =\n                Point<long double>(polygon[(index + 1)\
    \ % polygon.size()]) -\n                point;\n            direction = direction\
    \ / norm(direction);\n            result.push_back(HalfPlane{point, direction});\n\
    \        }\n        return result;\n    };\n    const std::vector<HalfPlane> first_boundaries\
    \ =\n        boundaries(normalized_first);\n    const std::vector<HalfPlane> second_boundaries\
    \ =\n        boundaries(normalized_second);\n\n    std::vector<HalfPlane> merged;\n\
    \    merged.reserve(first_boundaries.size() + second_boundaries.size());\n   \
    \ std::size_t first_index = 0;\n    std::size_t second_index = 0;\n    while (\n\
    \        first_index < first_boundaries.size() ||\n        second_index < second_boundaries.size()\n\
    \    ) {\n        const bool take_first =\n            second_index == second_boundaries.size()\
    \ ||\n            (\n                first_index < first_boundaries.size() &&\n\
    \                detail::direction_less(\n                    first_boundaries[first_index],\n\
    \                    second_boundaries[second_index]\n                )\n    \
    \        );\n        if (take_first) {\n            detail::merge_same_direction(\n\
    \                merged,\n                first_boundaries[first_index++],\n \
    \               eps\n            );\n        } else {\n            detail::merge_same_direction(\n\
    \                merged,\n                second_boundaries[second_index++],\n\
    \                eps\n            );\n        }\n    }\n    detail::merge_cyclic_ends(merged,\
    \ eps);\n\n    std::deque<HalfPlane> active;\n    for (const HalfPlane& half_plane\
    \ : merged) {\n        while (active.size() >= 2) {\n            const std::optional<Point<long\
    \ double>> point =\n                detail::intersection(\n                  \
    \  active[active.size() - 2],\n                    active.back(),\n          \
    \          eps\n                );\n            if (\n                !point.has_value()\
    \ ||\n                !detail::outside(half_plane, *point, eps)\n            )\
    \ {\n                break;\n            }\n            active.pop_back();\n \
    \       }\n        while (active.size() >= 2) {\n            const std::optional<Point<long\
    \ double>> point =\n                detail::intersection(active[0], active[1],\
    \ eps);\n            if (\n                !point.has_value() ||\n           \
    \     !detail::outside(half_plane, *point, eps)\n            ) {\n           \
    \     break;\n            }\n            active.pop_front();\n        }\n    \
    \    active.push_back(half_plane);\n    }\n    while (active.size() >= 3) {\n\
    \        const std::optional<Point<long double>> point =\n            detail::intersection(\n\
    \                active[active.size() - 2],\n                active.back(),\n\
    \                eps\n            );\n        if (\n            !point.has_value()\
    \ ||\n            !detail::outside(active.front(), *point, eps)\n        ) {\n\
    \            break;\n        }\n        active.pop_back();\n    }\n    while (active.size()\
    \ >= 3) {\n        const std::optional<Point<long double>> point =\n         \
    \   detail::intersection(active[0], active[1], eps);\n        if (\n         \
    \   !point.has_value() ||\n            !detail::outside(active.back(), *point,\
    \ eps)\n        ) {\n            break;\n        }\n        active.pop_front();\n\
    \    }\n\n    std::vector<Point<long double>> result;\n    result.reserve(active.size());\n\
    \    for (std::size_t index = 0; index < active.size(); ++index) {\n        const\
    \ std::optional<Point<long double>> point =\n            detail::intersection(\n\
    \                active[index],\n                active[(index + 1) % active.size()],\n\
    \                eps\n            );\n        if (point.has_value()) result.push_back(*point);\n\
    \    }\n    return convex_polygon_detail::clean_polygon(std::move(result), eps);\n\
    }\n\ntemplate <Coordinate T>\nlong double convex_polygons_distance(\n    const\
    \ std::vector<Point<T>>& first,\n    const std::vector<Point<T>>& second,\n  \
    \  long double eps = 1e-12L\n) {\n    assert(!first.empty());\n    assert(!second.empty());\n\
    \    std::vector<Point<T>> negated;\n    negated.reserve(second.size());\n   \
    \ for (const Point<T>& point : second) negated.push_back(-point);\n    const std::vector<Point<T>>\
    \ difference =\n        minkowski_sum(first, std::move(negated), eps);\n    const\
    \ Point<T> origin;\n    if (\n        point_in_convex_polygon(difference, origin,\
    \ eps) !=\n        PointInPolygon::Outside\n    ) {\n        return 0;\n    }\n\
    \    if (difference.size() == 1) return distance(difference[0], origin);\n\n \
    \   long double result = std::numeric_limits<long double>::infinity();\n    for\
    \ (std::size_t index = 0; index < difference.size(); ++index) {\n        if (difference.size()\
    \ == 2 && index == 1) break;\n        result = std::min(\n            result,\n\
    \            distance(\n                Segment<T>{\n                    difference[index],\n\
    \                    difference[(index + 1) % difference.size()]\n           \
    \     },\n                origin\n            )\n        );\n    }\n    return\
    \ result;\n}\n\n}  // namespace geometry\n}  // namespace m1une\n\n\n#line 1 \"\
    geometry/count_points_in_triangle.hpp\"\n\n\n\n#line 12 \"geometry/count_points_in_triangle.hpp\"\
    \n\n#line 14 \"geometry/count_points_in_triangle.hpp\"\n\nnamespace m1une {\n\
    namespace geometry {\n\nnamespace count_points_in_triangle_detail {\n\nclass FenwickTree\
    \ {\n   private:\n    std::vector<int> values;\n\n   public:\n    explicit FenwickTree(std::size_t\
    \ size) : values(size, 0) {}\n\n    void add(std::size_t position) {\n       \
    \ for (\n            ++position;\n            position <= values.size();\n   \
    \         position += position & -position\n        ) {\n            values[position\
    \ - 1]++;\n        }\n    }\n\n    int prefix_sum(std::size_t right) const {\n\
    \        int result = 0;\n        for (; right > 0; right -= right & -right) {\n\
    \            result += values[right - 1];\n        }\n        return result;\n\
    \    }\n};\n\ntemplate <ExactCoordinate T>\nstruct SweepItem {\n    using Wide\
    \ = wide_type<T>;\n\n    Wide x;\n    Wide y;\n    int index;\n    int kind;\n\
    };\n\n}  // namespace count_points_in_triangle_detail\n\ntemplate <ExactCoordinate\
    \ T>\nclass CountPointsInTriangle {\n   private:\n    using Wide = wide_type<T>;\n\
    \    using SweepItem = count_points_in_triangle_detail::SweepItem<T>;\n\n    static\
    \ constexpr int before_counted_points = 0;\n    static constexpr int counted_point\
    \ = 1;\n    static constexpr int after_counted_points = 2;\n\n    std::vector<Point<T>>\
    \ vertices;\n    std::vector<int> horizontal_left;\n    std::vector<int> horizontal_equal;\n\
    \    std::vector<std::vector<int>> edge_left;\n    std::vector<std::vector<int>>\
    \ edge_equal;\n\n    static bool yx_less(const Point<T>& first, const Point<T>&\
    \ second) {\n        if (first.y != second.y) return first.y < second.y;\n   \
    \     return first.x < second.x;\n    }\n\n    SweepItem make_item(\n        const\
    \ Point<T>& origin,\n        const Point<T>& point,\n        int index,\n    \
    \    int kind\n    ) const {\n        return SweepItem{\n            Wide(point.x)\
    \ - Wide(origin.x),\n            Wide(point.y) - Wide(origin.y),\n           \
    \ index,\n            kind\n        };\n    }\n\n    void build(const std::vector<Point<T>>&\
    \ counted_points) {\n        const int vertex_count = int(vertices.size());\n\
    \        const int counted_point_count = int(counted_points.size());\n       \
    \ for (int anchor = 0; anchor < vertex_count; ++anchor) {\n            for (const\
    \ Point<T>& point : counted_points) {\n                if (point.y != vertices[anchor].y)\
    \ continue;\n                if (point.x < vertices[anchor].x) {\n           \
    \         horizontal_left[anchor]++;\n                } else if (point.x == vertices[anchor].x)\
    \ {\n                    horizontal_equal[anchor]++;\n                }\n    \
    \        }\n\n            std::vector<SweepItem> items;\n            items.reserve(2\
    \ * vertices.size() + counted_points.size());\n            for (int index = 0;\
    \ index < vertex_count; ++index) {\n                if (vertices[anchor].y < vertices[index].y)\
    \ {\n                    items.push_back(make_item(\n                        vertices[anchor],\n\
    \                        vertices[index],\n                        index,\n  \
    \                      before_counted_points\n                    ));\n      \
    \          }\n            }\n            for (int index = 0; index < counted_point_count;\
    \ ++index) {\n                if (vertices[anchor].y < counted_points[index].y)\
    \ {\n                    items.push_back(make_item(\n                        vertices[anchor],\n\
    \                        counted_points[index],\n                        index,\n\
    \                        counted_point\n                    ));\n            \
    \    }\n            }\n            for (int index = 0; index < vertex_count; ++index)\
    \ {\n                if (vertices[anchor].y < vertices[index].y) {\n         \
    \           items.push_back(make_item(\n                        vertices[anchor],\n\
    \                        vertices[index],\n                        index,\n  \
    \                      after_counted_points\n                    ));\n       \
    \         }\n            }\n\n            std::sort(\n                items.begin(),\n\
    \                items.end(),\n                [](const SweepItem& first, const\
    \ SweepItem& second) {\n                    const Wide determinant =\n       \
    \                 first.x * second.y - first.y * second.x;\n                 \
    \   if (determinant != 0) return determinant < 0;\n                    return\
    \ first.kind < second.kind;\n                }\n            );\n\n           \
    \ std::vector<std::size_t> height_order(items.size());\n            std::iota(height_order.begin(),\
    \ height_order.end(), 0);\n            std::sort(\n                height_order.begin(),\n\
    \                height_order.end(),\n                [&items](std::size_t first,\
    \ std::size_t second) {\n                    if (items[first].y != items[second].y)\
    \ {\n                        return items[first].y < items[second].y;\n      \
    \              }\n                    return items[first].kind % 2 < items[second].kind\
    \ % 2;\n                }\n            );\n\n            count_points_in_triangle_detail::FenwickTree\
    \ fenwick(items.size());\n            for (std::size_t position : height_order)\
    \ {\n                const SweepItem& item = items[position];\n              \
    \  if (item.kind == before_counted_points) {\n                    edge_left[anchor][item.index]\
    \ =\n                        fenwick.prefix_sum(position + 1);\n             \
    \   } else if (item.kind == counted_point) {\n                    fenwick.add(position);\n\
    \                } else {\n                    edge_equal[anchor][item.index]\
    \ =\n                        fenwick.prefix_sum(position + 1);\n             \
    \   }\n            }\n            for (int index = 0; index < vertex_count; ++index)\
    \ {\n                edge_equal[anchor][index] -= edge_left[anchor][index];\n\
    \            }\n        }\n    }\n\n   public:\n    CountPointsInTriangle(\n \
    \       const std::vector<Point<T>>& triangle_vertices,\n        const std::vector<Point<T>>&\
    \ counted_points\n    )\n        : vertices(triangle_vertices),\n          horizontal_left(vertices.size(),\
    \ 0),\n          horizontal_equal(vertices.size(), 0),\n          edge_left(vertices.size(),\
    \ std::vector<int>(vertices.size(), 0)),\n          edge_equal(vertices.size(),\
    \ std::vector<int>(vertices.size(), 0)) {\n        assert(\n            vertices.size()\
    \ <=\n            static_cast<std::size_t>(std::numeric_limits<int>::max())\n\
    \        );\n        assert(\n            counted_points.size() <=\n         \
    \   static_cast<std::size_t>(std::numeric_limits<int>::max())\n        );\n  \
    \      build(counted_points);\n    }\n\n    int query(int first, int second, int\
    \ third) const {\n        const int size = int(vertices.size());\n        assert(0\
    \ <= first && first < size);\n        assert(0 <= second && second < size);\n\
    \        assert(0 <= third && third < size);\n\n        if (yx_less(vertices[second],\
    \ vertices[first])) {\n            std::swap(first, second);\n        }\n    \
    \    if (yx_less(vertices[third], vertices[second])) {\n            std::swap(second,\
    \ third);\n        }\n        if (yx_less(vertices[second], vertices[first]))\
    \ {\n            std::swap(first, second);\n        }\n\n        const Wide determinant\
    \ = cross(\n            vertices[first],\n            vertices[second],\n    \
    \        vertices[third]\n        );\n        if (determinant == 0) return 0;\n\
    \n        long long result;\n        if (vertices[first].y == vertices[second].y)\
    \ {\n            result =\n                static_cast<long long>(edge_left[second][third])\
    \ -\n                edge_left[first][third] -\n                edge_equal[first][third];\n\
    \        } else if (vertices[second].y == vertices[third].y) {\n            result\
    \ =\n                static_cast<long long>(edge_left[first][third]) -\n     \
    \           edge_left[first][second] -\n                edge_equal[first][second];\n\
    \        } else if (determinant < 0) {\n            result =\n               \
    \ static_cast<long long>(edge_left[first][third]) -\n                edge_left[second][third]\
    \ -\n                edge_equal[second][third] -\n                edge_left[first][second]\
    \ -\n                edge_equal[first][second] -\n                horizontal_left[second]\
    \ -\n                horizontal_equal[second];\n        } else {\n           \
    \ result =\n                static_cast<long long>(edge_left[first][second]) +\n\
    \                edge_left[second][third] +\n                horizontal_left[second]\
    \ -\n                edge_left[first][third] -\n                edge_equal[first][third];\n\
    \        }\n        assert(\n            0 <= result &&\n            result <=\
    \ std::numeric_limits<int>::max()\n        );\n        return int(result);\n \
    \   }\n};\n\n}  // namespace geometry\n}  // namespace m1une\n\n\n#line 1 \"geometry/delaunay_triangulation.hpp\"\
    \n\n\n\n#line 10 \"geometry/delaunay_triangulation.hpp\"\n\n#line 1 \"geometry/euclidean_mst.hpp\"\
    \n\n\n\n#line 10 \"geometry/euclidean_mst.hpp\"\n#include <tuple>\n#line 13 \"\
    geometry/euclidean_mst.hpp\"\n\n#line 1 \"ds/dsu/dsu.hpp\"\n\n\n\n#line 8 \"ds/dsu/dsu.hpp\"\
    \n\nnamespace m1une {\nnamespace ds {\n\nstruct Dsu {\n   private:\n    int _n;\n\
    \    // parent_or_size[i] is the parent of i if it's >= 0.\n    // If it's < 0,\
    \ then i is a root and -parent_or_size[i] is the size of the group.\n    std::vector<int>\
    \ parent_or_size;\n\n    // Returns {new leader, absorbed leader}. The absorbed\
    \ leader is -1 when\n    // both vertices already belong to the same component.\n\
    \    std::pair<int, int> merge_leaders(int a, int b) {\n        int x = leader(a),\
    \ y = leader(b);\n        if (x == y) return {x, -1};\n        if (-parent_or_size[x]\
    \ < -parent_or_size[y]) std::swap(x, y);\n        parent_or_size[x] += parent_or_size[y];\n\
    \        parent_or_size[y] = x;\n        return {x, y};\n    }\n\n   public:\n\
    \    Dsu() : _n(0) {}\n    explicit Dsu(int n) : _n(n), parent_or_size(n, -1)\
    \ {}\n\n    // Merges the group containing 'a' with the group containing 'b'.\n\
    \    // Returns the leader of the merged group.\n    int merge(int a, int b) {\n\
    \        return merge_leaders(a, b).first;\n    }\n\n    // Invokes callback(new_leader,\
    \ absorbed_leader) after an actual merge.\n    // Returns the leader of the merged\
    \ group.\n    template <class Callback>\n    int merge(int a, int b, Callback&&\
    \ callback) {\n        std::pair<int, int> merged = merge_leaders(a, b);\n   \
    \     if (merged.second != -1) callback(merged.first, merged.second);\n      \
    \  return merged.first;\n    }\n\n    // Returns true if 'a' and 'b' belong to\
    \ the same group.\n    bool same(int a, int b) {\n        return leader(a) ==\
    \ leader(b);\n    }\n\n    // Returns the leader (representative) of the group\
    \ containing 'a'.\n    int leader(int a) {\n        if (parent_or_size[a] < 0)\
    \ return a;\n        // Path compression\n        return parent_or_size[a] = leader(parent_or_size[a]);\n\
    \    }\n\n    // Returns the size of the group containing 'a'.\n    int size(int\
    \ a) {\n        return -parent_or_size[leader(a)];\n    }\n\n    // Returns a\
    \ list of all groups, where each group is a vector of its elements.\n    std::vector<std::vector<int>>\
    \ groups() {\n        std::vector<int> leader_buf(_n), group_size(_n);\n     \
    \   for (int i = 0; i < _n; i++) {\n            leader_buf[i] = leader(i);\n \
    \           group_size[leader_buf[i]]++;\n        }\n        std::vector<std::vector<int>>\
    \ result(_n);\n        for (int i = 0; i < _n; i++) {\n            result[i].reserve(group_size[i]);\n\
    \        }\n        for (int i = 0; i < _n; i++) {\n            result[leader_buf[i]].push_back(i);\n\
    \        }\n        result.erase(std::remove_if(result.begin(), result.end(),\
    \ [&](const std::vector<int>& v) { return v.empty(); }),\n                   \
    \  result.end());\n        return result;\n    }\n};\n\n}  // namespace ds\n}\
    \  // namespace m1une\n\n\n#line 16 \"geometry/euclidean_mst.hpp\"\n\nnamespace\
    \ m1une {\nnamespace geometry {\n\ntemplate <class T>\nstruct EuclideanMstEdge\
    \ {\n    int from;\n    int to;\n    T squared_distance;\n};\n\ntemplate <class\
    \ T>\nstruct EuclideanMst {\n    long double cost;\n    std::vector<EuclideanMstEdge<T>>\
    \ edges;\n};\n\nnamespace detail {\n\ntemplate <ExactCoordinate T>\nclass EuclideanDelaunay\
    \ {\n   private:\n    using W = wide_type<T>;\n\n    struct InternalPoint {\n\
    \        W x;\n        W y;\n\n        friend bool operator==(const InternalPoint&,\
    \ const InternalPoint&) = default;\n    };\n\n    struct Edge {\n        int to;\n\
    \        int ccw;\n        int cw;\n        int reverse;\n        bool enabled\
    \ = false;\n    };\n\n    std::vector<int> open_addresses;\n    std::vector<InternalPoint>\
    \ points;\n    std::vector<Edge> edges;\n    std::vector<int> duplicate_representative;\n\
    \n    static InternalPoint subtract(const InternalPoint& a, const InternalPoint&\
    \ b) {\n        return InternalPoint{a.x - b.x, a.y - b.y};\n    }\n\n    static\
    \ W cross_product(const InternalPoint& a, const InternalPoint& b) {\n        return\
    \ a.x * b.y - a.y * b.x;\n    }\n\n    static W squared_norm(const InternalPoint&\
    \ point) {\n        return point.x * point.x + point.y * point.y;\n    }\n\n \
    \   static bool inside_circumcircle(\n        InternalPoint a,\n        InternalPoint\
    \ b,\n        InternalPoint c,\n        const InternalPoint& d\n    ) {\n    \
    \    a = subtract(a, d);\n        b = subtract(b, d);\n        c = subtract(c,\
    \ d);\n        W determinant = cross_product(b, c) * squared_norm(a)\n       \
    \               + cross_product(c, a) * squared_norm(b)\n                    \
    \  + cross_product(a, b) * squared_norm(c);\n        return determinant > 0;\n\
    \    }\n\n    int get_open_address() {\n        if (open_addresses.empty()) {\n\
    \            edges.push_back(Edge());\n            return int(edges.size()) -\
    \ 1;\n        }\n        int result = open_addresses.back();\n        open_addresses.pop_back();\n\
    \        return result;\n    }\n\n    std::pair<int, int> add_edge(int from, int\
    \ to) {\n        int forward = get_open_address();\n        int backward = get_open_address();\n\
    \        edges[forward].to = to;\n        edges[forward].ccw = forward;\n    \
    \    edges[forward].cw = forward;\n        edges[forward].reverse = backward;\n\
    \        edges[forward].enabled = true;\n        edges[backward].to = from;\n\
    \        edges[backward].ccw = backward;\n        edges[backward].cw = backward;\n\
    \        edges[backward].reverse = forward;\n        edges[backward].enabled =\
    \ true;\n        return {forward, backward};\n    }\n\n    void erase_directed_edge(int\
    \ edge) {\n        int ccw = edges[edge].ccw;\n        int cw = edges[edge].cw;\n\
    \        edges[ccw].cw = cw;\n        edges[cw].ccw = ccw;\n        edges[edge].enabled\
    \ = false;\n    }\n\n    void erase_edge(int edge) {\n        int reverse = edges[edge].reverse;\n\
    \        erase_directed_edge(edge);\n        erase_directed_edge(reverse);\n \
    \       open_addresses.push_back(edge);\n        open_addresses.push_back(reverse);\n\
    \    }\n\n    void insert_ccw_after(int edge, int position) {\n        int next\
    \ = edges[position].ccw;\n        edges[edge].ccw = next;\n        edges[next].cw\
    \ = edge;\n        edges[edge].cw = position;\n        edges[position].ccw = edge;\n\
    \    }\n\n    void insert_cw_after(int edge, int position) {\n        int next\
    \ = edges[position].cw;\n        edges[edge].cw = next;\n        edges[next].ccw\
    \ = edge;\n        edges[edge].ccw = position;\n        edges[position].cw = edge;\n\
    \    }\n\n    int orientation(int a, int b, int c) const {\n        InternalPoint\
    \ ab = subtract(points[b], points[a]);\n        InternalPoint ac = subtract(points[c],\
    \ points[a]);\n        W value = cross_product(ab, ac);\n        return (value\
    \ > 0) - (value < 0);\n    }\n\n    std::pair<int, int> go_next(int edge) const\
    \ {\n        int vertex = edges[edge].to;\n        int next_edge = edges[edges[edge].reverse].ccw;\n\
    \        return {vertex, next_edge};\n    }\n\n    std::pair<int, int> go_previous(int\
    \ edge) const {\n        int vertex = edges[edges[edge].cw].to;\n        int next_edge\
    \ = edges[edges[edge].cw].reverse;\n        return {vertex, next_edge};\n    }\n\
    \n    std::tuple<int, int, int, int> lower_tangent(\n        int left_vertex,\n\
    \        int left_edge,\n        int right_vertex,\n        int right_edge\n \
    \   ) const {\n        while (true) {\n            auto [next_left_vertex, next_left_edge]\
    \ = go_previous(left_edge);\n            if (orientation(right_vertex, left_vertex,\
    \ next_left_vertex) > 0) {\n                left_vertex = next_left_vertex;\n\
    \                left_edge = next_left_edge;\n                continue;\n    \
    \        }\n            auto [next_right_vertex, next_right_edge] = go_next(right_edge);\n\
    \            if (orientation(left_vertex, right_vertex, next_right_vertex) < 0)\
    \ {\n                right_vertex = next_right_vertex;\n                right_edge\
    \ = next_right_edge;\n                continue;\n            }\n            break;\n\
    \        }\n        return {left_vertex, left_edge, right_vertex, right_edge};\n\
    \    }\n\n    std::pair<int, int> extreme_vertex(int vertex, int edge, bool minimum)\
    \ const {\n        std::pair<int, int> result = {vertex, edge};\n        int current_vertex\
    \ = vertex;\n        int current_edge = edge;\n        do {\n            std::tie(current_vertex,\
    \ current_edge) = go_next(current_edge);\n            std::pair<int, int> candidate\
    \ = {current_vertex, current_edge};\n            if ((minimum && candidate < result)\
    \ || (!minimum && result < candidate)) {\n                result = candidate;\n\
    \            }\n        } while (current_edge != edge);\n        return result;\n\
    \    }\n\n    bool inside_circumcircle(int a, int b, int c, int d) const {\n \
    \       return inside_circumcircle(points[a], points[b], points[c], points[d]);\n\
    \    }\n\n    std::pair<int, int> merge_triangulations(\n        int left_vertex,\n\
    \        int left_edge,\n        int right_vertex,\n        int right_edge\n \
    \   ) {\n        std::tie(left_vertex, left_edge) = extreme_vertex(left_vertex,\
    \ left_edge, false);\n        std::tie(right_vertex, right_edge) = extreme_vertex(right_vertex,\
    \ right_edge, true);\n\n        auto [lower_left, lower_left_edge, lower_right,\
    \ lower_right_edge]\n            = lower_tangent(left_vertex, left_edge, right_vertex,\
    \ right_edge);\n        auto [upper_right, upper_right_edge, upper_left, upper_left_edge]\n\
    \            = lower_tangent(right_vertex, right_edge, left_vertex, left_edge);\n\
    \        lower_right_edge = edges[lower_right_edge].cw;\n        upper_right_edge\
    \ = edges[upper_right_edge].cw;\n\n        auto [base, reverse_base] = add_edge(lower_left,\
    \ lower_right);\n        insert_cw_after(base, lower_left_edge);\n        insert_ccw_after(reverse_base,\
    \ lower_right_edge);\n        if (lower_left == upper_left) upper_left_edge =\
    \ base;\n        if (lower_right == upper_right) upper_right_edge = reverse_base;\n\
    \n        int left = lower_left;\n        int left_candidate = lower_left_edge;\n\
    \        int right = lower_right;\n        int right_candidate = lower_right_edge;\n\
    \        while (left != upper_left || right != upper_right) {\n            int\
    \ next_left = edges[left_candidate].to;\n            int next_right = edges[right_candidate].to;\n\
    \            int next_left_candidate = edges[left_candidate].ccw;\n          \
    \  int next_right_candidate = edges[right_candidate].cw;\n\n            if (left_candidate\
    \ != upper_left_edge && next_left_candidate != base) {\n                int second_left\
    \ = edges[next_left_candidate].to;\n                if (inside_circumcircle(left,\
    \ right, next_left, second_left)) {\n                    erase_edge(left_candidate);\n\
    \                    left_candidate = next_left_candidate;\n                 \
    \   continue;\n                }\n            }\n\n            if (right_candidate\
    \ != upper_right_edge && next_right_candidate != reverse_base) {\n           \
    \     int second_right = edges[next_right_candidate].to;\n                if (inside_circumcircle(next_right,\
    \ left, right, second_right)) {\n                    erase_edge(right_candidate);\n\
    \                    right_candidate = next_right_candidate;\n               \
    \     continue;\n                }\n            }\n\n            bool choose_left\
    \ = right_candidate == upper_right_edge;\n            if (left_candidate != upper_left_edge\
    \ && right_candidate != upper_right_edge) {\n                if (orientation(left,\
    \ right, next_right) < 0) {\n                    choose_left = true;\n       \
    \         } else if (orientation(next_left, left, right) < 0) {\n            \
    \        choose_left = false;\n                } else {\n                    choose_left\
    \ = inside_circumcircle(left, right, next_right, next_left);\n               \
    \ }\n            }\n\n            if (choose_left) {\n                next_left_candidate\
    \ = edges[edges[left_candidate].reverse].ccw;\n                auto [new_base,\
    \ new_reverse_base] = add_edge(next_left, right);\n                insert_cw_after(new_base,\
    \ next_left_candidate);\n                insert_ccw_after(new_reverse_base, right_candidate);\n\
    \                left_candidate = next_left_candidate;\n                left =\
    \ next_left;\n            } else {\n                next_right_candidate = edges[edges[right_candidate].reverse].cw;\n\
    \                auto [new_reverse_base, new_base] = add_edge(next_right, left);\n\
    \                insert_ccw_after(new_reverse_base, next_right_candidate);\n \
    \               insert_cw_after(new_base, left_candidate);\n                right_candidate\
    \ = next_right_candidate;\n                right = next_right;\n            }\n\
    \        }\n        return {lower_left, base};\n    }\n\n    std::pair<int, int>\
    \ solve_range(int left, int right) {\n        if (right - left == 2) {\n     \
    \       auto [forward, backward] = add_edge(left, left + 1);\n            (void)backward;\n\
    \            return {left, forward};\n        }\n        if (right - left == 3)\
    \ {\n            int middle = left + 1;\n            int last = left + 2;\n  \
    \          auto [first_middle, middle_first] = add_edge(left, middle);\n     \
    \       auto [middle_last, last_middle] = add_edge(middle, last);\n          \
    \  int direction = orientation(left, middle, last);\n            if (direction\
    \ == 0) {\n                insert_ccw_after(middle_first, middle_last);\n    \
    \            return {left, first_middle};\n            }\n\n            auto [first_last,\
    \ last_first] = add_edge(left, last);\n            if (direction > 0) {\n    \
    \            insert_cw_after(first_middle, first_last);\n                insert_cw_after(middle_last,\
    \ middle_first);\n                insert_cw_after(last_first, last_middle);\n\
    \                return {left, first_middle};\n            }\n            insert_ccw_after(first_middle,\
    \ first_last);\n            insert_ccw_after(middle_last, middle_first);\n   \
    \         insert_ccw_after(last_first, last_middle);\n            return {middle,\
    \ middle_first};\n        }\n\n        int middle = (left + right) / 2;\n    \
    \    auto [left_vertex, left_edge] = solve_range(left, middle);\n        auto\
    \ [right_vertex, right_edge] = solve_range(middle, right);\n        return merge_triangulations(left_vertex,\
    \ left_edge, right_vertex, right_edge);\n    }\n\n    void solve() {\n       \
    \ int size = int(points.size());\n        if (size <= 1) return;\n\n        std::vector<int>\
    \ order(size);\n        for (int i = 0; i < size; i++) order[i] = i;\n       \
    \ std::stable_sort(order.begin(), order.end(), [&](int left, int right) {\n  \
    \          if (points[left].x != points[right].x) {\n                return points[left].x\
    \ < points[right].x;\n            }\n            return points[left].y < points[right].y;\n\
    \        });\n\n        std::vector<InternalPoint> original_points = points;\n\
    \        duplicate_representative.assign(size, 0);\n        int unique_size =\
    \ 0;\n        for (int i = 0; i < size; i++) {\n            int vertex = order[i];\n\
    \            if (i == 0 || !(original_points[order[unique_size - 1]] == original_points[vertex]))\
    \ {\n                order[unique_size] = vertex;\n                points[unique_size]\
    \ = original_points[vertex];\n                unique_size++;\n               \
    \ duplicate_representative[vertex] = vertex;\n            } else {\n         \
    \       duplicate_representative[vertex] = order[unique_size - 1];\n         \
    \   }\n        }\n\n        if (unique_size >= 2) solve_range(0, unique_size);\n\
    \        points.swap(original_points);\n        for (auto& edge : edges) edge.to\
    \ = order[edge.to];\n    }\n\n   public:\n    template <PointRecord P>\n    requires\
    \ std::same_as<typename P::coordinate_type, T>\n    explicit EuclideanDelaunay(const\
    \ std::vector<P>& input_points) {\n        assert(input_points.size() <= std::size_t(std::numeric_limits<int>::max()));\n\
    \        points.reserve(input_points.size());\n        edges.reserve(std::size_t(6)\
    \ * input_points.size());\n        for (const auto& point : input_points) {\n\
    \            points.push_back(InternalPoint{W(point.x), W(point.y)});\n      \
    \  }\n        solve();\n    }\n\n    bool has_duplicates() const {\n        for\
    \ (\n            int vertex = 0;\n            vertex < int(duplicate_representative.size());\n\
    \            ++vertex\n        ) {\n            if (duplicate_representative[vertex]\
    \ != vertex) return true;\n        }\n        return false;\n    }\n\n    std::vector<std::pair<int,\
    \ int>> get_edges() const {\n        std::vector<std::pair<int, int>> result;\n\
    \        result.reserve(edges.size() / 2 + duplicate_representative.size());\n\
    \        for (int edge = 0; edge < int(edges.size()); edge++) {\n            if\
    \ (!edges[edge].enabled) continue;\n            int reverse = edges[edge].reverse;\n\
    \            if (edge < reverse) continue;\n            result.emplace_back(edges[edge].to,\
    \ edges[reverse].to);\n        }\n        for (int vertex = 0; vertex < int(duplicate_representative.size());\
    \ vertex++) {\n            if (duplicate_representative[vertex] != vertex) {\n\
    \                result.emplace_back(vertex, duplicate_representative[vertex]);\n\
    \            }\n        }\n        return result;\n    }\n};\n\n}  // namespace\
    \ detail\n\n// Returns O(n) Delaunay edges containing a Euclidean minimum spanning\
    \ tree.\ntemplate <PointRecord P>\nrequires ExactCoordinate<typename P::coordinate_type>\n\
    std::vector<EuclideanMstEdge<wide_type<typename P::coordinate_type>>> euclidean_mst_edges(\n\
    \    const std::vector<P>& points\n) {\n    using T = typename P::coordinate_type;\n\
    \    using W = wide_type<T>;\n    auto delaunay_edges = detail::EuclideanDelaunay<T>(points).get_edges();\n\
    \    std::vector<EuclideanMstEdge<W>> result;\n    result.reserve(delaunay_edges.size());\n\
    \    for (auto [from, to] : delaunay_edges) {\n        result.push_back(EuclideanMstEdge<W>{from,\
    \ to, distance2(points[from], points[to])});\n    }\n    return result;\n}\n\n\
    template <ExactCoordinate T>\nstd::vector<EuclideanMstEdge<wide_type<T>>> euclidean_mst_edges(const\
    \ std::vector<Point<T>>& points) {\n    return euclidean_mst_edges<Point<T>>(points);\n\
    }\n\n// Returns a Euclidean minimum spanning tree.\ntemplate <PointRecord P>\n\
    requires ExactCoordinate<typename P::coordinate_type>\nEuclideanMst<wide_type<typename\
    \ P::coordinate_type>> euclidean_mst(const std::vector<P>& points) {\n    using\
    \ T = typename P::coordinate_type;\n    using W = wide_type<T>;\n    auto candidates\
    \ = euclidean_mst_edges(points);\n    std::sort(candidates.begin(), candidates.end(),\
    \ [](const auto& left, const auto& right) {\n        if (left.squared_distance\
    \ != right.squared_distance) {\n            return left.squared_distance < right.squared_distance;\n\
    \        }\n        if (left.from != right.from) return left.from < right.from;\n\
    \        return left.to < right.to;\n    });\n\n    m1une::ds::Dsu dsu(int(points.size()));\n\
    \    EuclideanMst<W> result;\n    result.cost = 0;\n    result.edges.reserve(points.empty()\
    \ ? 0 : points.size() - 1);\n    for (const auto& edge : candidates) {\n     \
    \   if (dsu.same(edge.from, edge.to)) continue;\n        dsu.merge(edge.from,\
    \ edge.to);\n        result.cost += std::sqrt(static_cast<long double>(edge.squared_distance));\n\
    \        result.edges.push_back(edge);\n        if (result.edges.size() + 1 ==\
    \ points.size()) break;\n    }\n    assert(points.empty() || result.edges.size()\
    \ + 1 == points.size());\n    return result;\n}\n\ntemplate <ExactCoordinate T>\n\
    EuclideanMst<wide_type<T>> euclidean_mst(const std::vector<Point<T>>& points)\
    \ {\n    return euclidean_mst<Point<T>>(points);\n}\n\n}  // namespace geometry\n\
    }  // namespace m1une\n\n\n#line 12 \"geometry/delaunay_triangulation.hpp\"\n\n\
    namespace m1une {\nnamespace geometry {\n\nstruct DelaunayTriangulation {\n  \
    \  std::vector<std::pair<int, int>> edges;\n    std::vector<std::array<int, 3>>\
    \ triangles;\n};\n\nnamespace delaunay_triangulation_detail {\n\ntemplate <ExactCoordinate\
    \ T>\nint direction_half(\n    const Point<T>& origin,\n    const Point<T>& destination\n\
    ) {\n    using W = wide_type<T>;\n    W x = W(destination.x) - W(origin.x);\n\
    \    W y = W(destination.y) - W(origin.y);\n    return y > 0 || (y == 0 && x >=\
    \ 0) ? 0 : 1;\n}\n\ntemplate <PointRecord P>\nrequires ExactCoordinate<typename\
    \ P::coordinate_type>\nbool direction_less(\n    const std::vector<P>& points,\n\
    \    int origin,\n    int first,\n    int second\n) {\n    using T = typename\
    \ P::coordinate_type;\n    int first_half = direction_half(points[origin], points[first]);\n\
    \    int second_half = direction_half(points[origin], points[second]);\n    if\
    \ (first_half != second_half) return first_half < second_half;\n\n    using W\
    \ = wide_type<T>;\n    W first_x = W(points[first].x) - W(points[origin].x);\n\
    \    W first_y = W(points[first].y) - W(points[origin].y);\n    W second_x = W(points[second].x)\
    \ - W(points[origin].x);\n    W second_y = W(points[second].y) - W(points[origin].y);\n\
    \    W product = first_x * second_y - first_y * second_x;\n    if (product !=\
    \ 0) return product > 0;\n\n    W first_norm = first_x * first_x + first_y * first_y;\n\
    \    W second_norm = second_x * second_x + second_y * second_y;\n    if (first_norm\
    \ != second_norm) return first_norm < second_norm;\n    return first < second;\n\
    }\n\ninline void rotate_minimum_first(std::array<int, 3>& triangle) {\n    int\
    \ minimum = int(std::min_element(triangle.begin(), triangle.end()) -\n       \
    \               triangle.begin());\n    std::rotate(\n        triangle.begin(),\n\
    \        triangle.begin() + minimum,\n        triangle.end()\n    );\n}\n\n} \
    \ // namespace delaunay_triangulation_detail\n\n// Constructs one Delaunay triangulation\
    \ of distinct exact-coordinate points.\ntemplate <PointRecord P>\nrequires ExactCoordinate<typename\
    \ P::coordinate_type>\nDelaunayTriangulation delaunay_triangulation(\n    const\
    \ std::vector<P>& points\n) {\n    using T = typename P::coordinate_type;\n  \
    \  namespace detail = delaunay_triangulation_detail;\n\n    DelaunayTriangulation\
    \ result;\n    geometry::detail::EuclideanDelaunay<T> builder(points);\n    assert(!builder.has_duplicates());\n\
    \    result.edges = builder.get_edges();\n    for (auto& [first, second] : result.edges)\
    \ {\n        if (first > second) std::swap(first, second);\n    }\n    std::sort(result.edges.begin(),\
    \ result.edges.end());\n    result.edges.erase(\n        std::unique(result.edges.begin(),\
    \ result.edges.end()),\n        result.edges.end()\n    );\n\n    std::vector<std::vector<int>>\
    \ neighbors(points.size());\n    for (auto [first, second] : result.edges) {\n\
    \        neighbors[first].push_back(second);\n        neighbors[second].push_back(first);\n\
    \    }\n    for (int point = 0; point < int(points.size()); ++point) {\n     \
    \   std::sort(\n            neighbors[point].begin(),\n            neighbors[point].end(),\n\
    \            [&](int first, int second) {\n                return detail::direction_less(points,\
    \ point, first, second);\n            }\n        );\n    }\n\n    auto has_edge\
    \ = [&](int first, int second) {\n        if (first > second) std::swap(first,\
    \ second);\n        return std::binary_search(\n            result.edges.begin(),\n\
    \            result.edges.end(),\n            std::pair(first, second)\n     \
    \   );\n    };\n    result.triangles.reserve(result.edges.size());\n    for (int\
    \ point = 0; point < int(points.size()); ++point) {\n        int degree = int(neighbors[point].size());\n\
    \        for (int index = 0; index < degree; ++index) {\n            int first\
    \ = neighbors[point][index];\n            int second = neighbors[point][(index\
    \ + 1) % degree];\n            if (orientation(points[point], points[first], points[second])\
    \ <= 0) {\n                continue;\n            }\n            if (!has_edge(first,\
    \ second)) continue;\n            std::array<int, 3> triangle{point, first, second};\n\
    \            detail::rotate_minimum_first(triangle);\n            result.triangles.push_back(triangle);\n\
    \        }\n    }\n    std::sort(result.triangles.begin(), result.triangles.end());\n\
    \    result.triangles.erase(\n        std::unique(result.triangles.begin(), result.triangles.end()),\n\
    \        result.triangles.end()\n    );\n    return result;\n}\n\ntemplate <ExactCoordinate\
    \ T>\nDelaunayTriangulation delaunay_triangulation(\n    const std::vector<Point<T>>&\
    \ points\n) {\n    return delaunay_triangulation<Point<T>>(points);\n}\n\n}  //\
    \ namespace geometry\n}  // namespace m1une\n\n\n#line 1 \"geometry/farthest_pair.hpp\"\
    \n\n\n\n#line 10 \"geometry/farthest_pair.hpp\"\n\n#line 12 \"geometry/farthest_pair.hpp\"\
    \n\nnamespace m1une {\nnamespace geometry {\n\ntemplate <Coordinate T>\nstruct\
    \ FarthestPair {\n    int first;\n    int second;\n    wide_type<T> distance_squared;\n\
    };\n\n// Returns two distinct original indices with maximum Euclidean distance.\n\
    template <PointRecord P>\nstd::optional<FarthestPair<typename P::coordinate_type>>\
    \ farthest_pair(\n    const std::vector<P>& points\n) {\n    using T = typename\
    \ P::coordinate_type;\n    if (points.size() < 2) return std::nullopt;\n\n   \
    \ auto hull = convex_hull(to_points(points));\n    if (hull.size() == 1) {\n \
    \       FarthestPair<T> result;\n        result.first = 0;\n        result.second\
    \ = 1;\n        result.distance_squared = 0;\n        return result;\n    }\n\n\
    \    std::map<Point<T>, int> original_index;\n    for (int index = 0; index <\
    \ int(points.size()); ++index) {\n        original_index.emplace(points[index],\
    \ index);\n    }\n\n    std::vector<int> hull_index;\n    hull_index.reserve(hull.size());\n\
    \    for (const Point<T>& point : hull) {\n        hull_index.push_back(original_index.find(point)->second);\n\
    \    }\n\n    std::optional<FarthestPair<T>> result;\n    auto consider = [&result,\
    \ &points](int first, int second) {\n        if (second < first) std::swap(first,\
    \ second);\n        wide_type<T> squared = distance2(points[first], points[second]);\n\
    \        if (\n            !result.has_value() ||\n            result->distance_squared\
    \ < squared ||\n            (\n                result->distance_squared == squared\
    \ &&\n                std::pair(first, second) <\n                    std::pair(result->first,\
    \ result->second)\n            )\n        ) {\n            result = FarthestPair<T>{first,\
    \ second, squared};\n        }\n    };\n\n    if (hull.size() == 2) {\n      \
    \  consider(hull_index[0], hull_index[1]);\n        return result;\n    }\n\n\
    \    std::size_t opposite = 1;\n    for (std::size_t index = 0; index < hull.size();\
    \ ++index) {\n        std::size_t next = (index + 1) % hull.size();\n        while\
    \ (true) {\n            std::size_t candidate = (opposite + 1) % hull.size();\n\
    \            auto current_area = cross(\n                hull[index],\n      \
    \          hull[next],\n                hull[opposite]\n            );\n     \
    \       auto candidate_area = cross(\n                hull[index],\n         \
    \       hull[next],\n                hull[candidate]\n            );\n       \
    \     if (candidate_area <= current_area) break;\n            opposite = candidate;\n\
    \        }\n        consider(hull_index[index], hull_index[opposite]);\n     \
    \   consider(hull_index[next], hull_index[opposite]);\n\n        std::size_t candidate\
    \ = (opposite + 1) % hull.size();\n        auto current_area = cross(hull[index],\
    \ hull[next], hull[opposite]);\n        auto candidate_area = cross(hull[index],\
    \ hull[next], hull[candidate]);\n        if (candidate_area == current_area) {\n\
    \            consider(hull_index[index], hull_index[candidate]);\n           \
    \ consider(hull_index[next], hull_index[candidate]);\n        }\n    }\n    return\
    \ result;\n}\n\ntemplate <Coordinate T>\nstd::optional<FarthestPair<T>> farthest_pair(\n\
    \    const std::vector<Point<T>>& points\n) {\n    return farthest_pair<Point<T>>(points);\n\
    }\n\ntemplate <PointRecord P>\nstd::optional<FarthestPair<typename P::coordinate_type>>\
    \ furthest_pair(\n    const std::vector<P>& points\n) {\n    return farthest_pair(points);\n\
    }\n\ntemplate <Coordinate T>\nstd::optional<FarthestPair<T>> furthest_pair(\n\
    \    const std::vector<Point<T>>& points\n) {\n    return farthest_pair<Point<T>>(points);\n\
    }\n\n}  // namespace geometry\n}  // namespace m1une\n\n\n#line 1 \"geometry/lattice_point_count.hpp\"\
    \n\n\n\n#line 12 \"geometry/lattice_point_count.hpp\"\n\n#line 1 \"utilities/bigint.hpp\"\
    \n\n\n\n#line 6 \"utilities/bigint.hpp\"\n#include <bit>\n#line 8 \"utilities/bigint.hpp\"\
    \n#include <charconv>\n#line 11 \"utilities/bigint.hpp\"\n#include <cstring>\n\
    #include <iostream>\n#line 19 \"utilities/bigint.hpp\"\n\n#if (defined(__GNUC__)\
    \ || defined(__clang__)) && \\\n    (defined(__x86_64__) || defined(__i386__))\n\
    #include <immintrin.h>\n#define M1UNE_BIGINT_HAS_X86_SIMD 1\n#endif\n\n#line 1\
    \ \"math/fps/convolution.hpp\"\n\n\n\n#line 9 \"math/fps/convolution.hpp\"\n#include\
    \ <new>\n#line 13 \"math/fps/convolution.hpp\"\n\n#if defined(__GNUC__) && !defined(__clang__)\
    \ && \\\n    (defined(__x86_64__) || defined(__i386__)) && \\\n    !defined(M1UNE_FPS_DISABLE_X86_SIMD)\n\
    #include <immintrin.h>\n#define M1UNE_FPS_HAS_X86_SIMD 1\n// Defer target selection\
    \ until compilation. The documentation bundler uses\n// -fpreprocessed -dD, where\
    \ a target pragma can inject extra macro lines.\n#pragma GCC push_options\n_Pragma(\"\
    GCC target(\\\"avx2,bmi\\\")\")\n#endif\n\n#line 1 \"math/fps/internal/ntt998_faster.hpp\"\
    \n\n\n\n#ifdef M1UNE_FPS_HAS_X86_SIMD\n\n#line 9 \"math/fps/internal/ntt998_faster.hpp\"\
    \n\n#include <immintrin.h>\n\nnamespace m1une {\nnamespace fps {\nnamespace internal\
    \ {\nnamespace fast998_v2 {\n\n// Fixed-modulus AVX2 transform with an in-register\
    \ degree-8 residue product.\n\nusing u32=unsigned;\nusing u64=unsigned long long;\n\
    using idt=std::size_t;\nusing I256=__m256i;\ninline void store256(void*p,I256\
    \ x){\n    _mm256_store_si256((I256*)p,x);\n}\ninline I256 load256(const void*p){\n\
    \    return _mm256_load_si256((const I256*)p);\n}\nconstexpr u32 shrk(u32 x,u32\
    \ M){\n    return std::min(x,x-M);\n}\nconstexpr u32 dilt(u32 x,u32 M){\n    return\
    \ std::min(x,x+M);\n}\nconstexpr u32 reduce(u64 x,u32 niv,u32 M){\n    return\
    \ (x+u64(u32(x)*niv)*M)>>32;\n}\nconstexpr u32 mul(u32 x,u32 y,u32 niv,u32 M){\n\
    \    return reduce(u64(x)*y,niv,M);\n}\nconstexpr u32 mul_s(u32 x,u32 y,u32 niv,u32\
    \ M){\n    return shrk(reduce(u64(x)*y,niv,M),M);\n}\nconstexpr u32 qpw(u32 a,u32\
    \ b,u32 niv,u32 M,u32 r){\n    for(;b;b>>=1,a=mul(a,a,niv,M)){\n        if(b&1){\n\
    \            r=mul(r,a,niv,M);\n        }\n    }\n    return r;\n}\nconstexpr\
    \ u32 qpw_s(u32 a,u32 b,u32 niv,u32 M,u32 r){\n    return shrk(qpw(a,b,niv,M,r),M);\n\
    }\ninline I256 shrk32(I256 x,I256 M){\n    return _mm256_min_epu32(x,_mm256_sub_epi32(x,M));\n\
    }\ninline I256 dilt32(I256 x,I256 M){\n    return _mm256_min_epu32(x,_mm256_add_epi32(x,M));\n\
    }\ninline I256 Ladd32(I256 x,I256 y,I256){\n    return _mm256_add_epi32(x,y);\n\
    }\ninline I256 Lsub32(I256 x,I256 y,I256 M){\n    return _mm256_add_epi32(_mm256_sub_epi32(x,y),M);\n\
    }\ninline I256 add32(I256 x,I256 y,I256 M){\n    return shrk32(_mm256_add_epi32(x,y),M);\n\
    }\ninline I256 sub32(I256 x,I256 y,I256 M){\n    return dilt32(_mm256_sub_epi32(x,y),M);\n\
    }\ntemplate<int msk>inline I256 neg32_m(I256 x,I256 M){\n    return _mm256_blend_epi32(x,_mm256_sub_epi32(M,x),msk);\n\
    }\ninline I256 reduce(I256 a,I256 b,I256 niv,I256 M){\n    I256 c=_mm256_mul_epu32(a,niv),d=_mm256_mul_epu32(b,niv);\n\
    \    c=_mm256_mul_epu32(c,M),d=_mm256_mul_epu32(d,M);\n    return _mm256_blend_epi32(_mm256_srli_epi64(_mm256_add_epi64(a,c),32),_mm256_add_epi64(b,d),0xaa);\n\
    }\ninline I256 mul(I256 a,I256 b,I256 niv,I256 M){\n    return reduce(_mm256_mul_epu32(a,b),_mm256_mul_epu32(_mm256_srli_epi64(a,32),_mm256_srli_epi64(b,32)),niv,M);\n\
    }\ninline I256 mul_s(I256 a,I256 b,I256 niv,I256 M){\n    return shrk32(mul(a,b,niv,M),M);\n\
    }\ninline I256 mul_bsm(I256 a,I256 b,I256 niv,I256 M){\n    return reduce(_mm256_mul_epu32(a,b),_mm256_mul_epu32(_mm256_srli_epi64(a,32),b),niv,M);\n\
    }\ninline I256 mul_bsmfxd(I256 a,I256 b,I256 bniv,I256 M){\n    I256 cc=_mm256_mul_epu32(a,bniv),dd=_mm256_mul_epu32(_mm256_srli_epi64(a,32),bniv);\n\
    \    I256 c=_mm256_mul_epu32(a,b),d=_mm256_mul_epu32(_mm256_srli_epi64(a,32),b);\n\
    \    cc=_mm256_mul_epu32(cc,M),dd=_mm256_mul_epu32(dd,M);\n    return _mm256_blend_epi32(_mm256_srli_epi64(_mm256_add_epi64(c,cc),32),_mm256_add_epi64(d,dd),0xaa);\n\
    }\ninline I256 mul_bfxd(I256 a,I256 b,I256 bniv,I256 M){\n    I256 cc=_mm256_mul_epu32(a,bniv),dd=_mm256_mul_epu32(_mm256_srli_epi64(a,32),_mm256_srli_epi64(bniv,32));\n\
    \    I256 c=_mm256_mul_epu32(a,b),d=_mm256_mul_epu32(_mm256_srli_epi64(a,32),_mm256_srli_epi64(b,32));\n\
    \    cc=_mm256_mul_epu32(cc,M),dd=_mm256_mul_epu32(dd,M);\n    return _mm256_blend_epi32(_mm256_srli_epi64(_mm256_add_epi64(c,cc),32),_mm256_add_epi64(d,dd),0xaa);\n\
    }\ninline I256 mul_upd_rt(I256 a,I256 bu,I256 M){\n    I256 cc=_mm256_mul_epu32(a,bu),c=_mm256_mul_epu32(a,_mm256_srli_epi64(bu,32));\n\
    \    cc=_mm256_mul_epu32(cc,M);\n    return shrk32(_mm256_srli_epi64(_mm256_add_epi64(c,cc),32),M);\n\
    }\nconstexpr auto _mxlg=26,_lg_itth=6;\nconstexpr auto _itth=idt(1)<<_lg_itth;\n\
    static_assert(_lg_itth%2==0);\nstruct FNTT32_info{\n    u32 mod,mod2,niv,one,r2,r3,img,imgniv,RT1[_mxlg];\n\
    \    alignas(32) std::array<u32,8> rt3[_mxlg-2],rt3i[_mxlg-2],bwbr,bwb,bwbi,rt4[_mxlg-3],rt4niv[_mxlg-3],rt4i[_mxlg-3],rt4iniv[_mxlg-3],pr2,pr4,pr2niv,pr4niv,pr2i,pr2iniv,pr4i,pr4iniv;\n\
    \    constexpr FNTT32_info(const u32 m):mod(m),mod2(m*2),niv([&]{u32 n=2+m;for(int\
    \ i=0;i<4;++i){n*=2+m*n;}return n;}()),one((-m)%m),r2((-u64(m))%m),r3(mul_s(r2,r2,niv,m)),img{},imgniv{},RT1{},rt3{},rt3i{},bwbr{},bwb{},bwbi{},rt4{},rt4niv{},rt4i{},rt4iniv{},pr2{},pr4{},pr2niv{},pr4niv{},pr2i{},pr2iniv{},pr4i{},pr4iniv{}{\n\
    \        const int k=__builtin_ctz(m-1);\n\t\tu32 _g=mul(3,r2,niv,mod);\n    \
    \    for(;;++_g){\n            if(qpw_s(_g,mod>>1,niv,mod,one)!=one){\n      \
    \          break;\n            }\n        }\n\t\t_g=qpw(_g,mod>>k,niv,mod,one);\n\
    \        u32 rt1[_mxlg-1],rt1i[_mxlg-1];\n        rt1[k-2]=_g,rt1i[k-2]=qpw(_g,mod-2,niv,mod,one);\n\
    \        for(int i=k-2;i>0;--i){\n            rt1[i-1]=mul(rt1[i],rt1[i],niv,mod);\n\
    \            rt1i[i-1]=mul(rt1i[i],rt1i[i],niv,mod);\n        }\n        RT1[k-1]=qpw_s(_g,3,niv,mod,one);\n\
    \        for(int i=k-1;i>0;--i){\n\t\t\tRT1[i-1]=mul_s(RT1[i],RT1[i],niv,mod);\n\
    \        }\n        img=rt1[0],imgniv=img*niv;\n        bwbr={one,0,one,0,one};\n\
    \        bwb={rt1[1],0,rt1[0],0,mod-mul_s(rt1[0],rt1[1],niv,mod)};\n        bwbi={rt1i[1],0,rt1i[0],0,mul_s(rt1i[0],rt1i[1],niv,mod)};\n\
    \        u32 pr=one,pri=one;\n        for(int i=0;i<k-2;++i){\n            const\
    \ u32 r=mul_s(pr,rt1[i+1],niv,mod),ri=mul_s(pri,rt1i[i+1],niv,mod);\n        \
    \    const u32 r2=mul_s(r,r,niv,mod),r2i=mul_s(ri,ri,niv,mod);\n            const\
    \ u32 r3=mul_s(r,r2,niv,mod),r3i=mul_s(ri,r2i,niv,mod);\n            rt3[i]={r*niv,r,r2*niv,r2,r3*niv,r3};\n\
    \            rt3i[i]={ri*niv,ri,r2i*niv,r2i,r3i*niv,r3i};\n            pr=mul(pr,rt1i[i+1],niv,mod),pri=mul(pri,rt1[i+1],niv,mod);\n\
    \        }\n        pr=one,pri=one;\n        for(int i=0;i<k-3;++i){\n       \
    \     const u32 r=mul_s(pr,rt1[i+2],niv,mod),ri=mul_s(pri,rt1i[i+2],niv,mod);\n\
    \            rt4[i][0]=rt4i[i][0]=one;\n            for(int j=1;j<8;++j){\n  \
    \              rt4[i][j]=mul_s(rt4[i][j-1],r,niv,mod);\n                rt4i[i][j]=mul_s(rt4i[i][j-1],ri,niv,mod);\n\
    \            }\n            for(int j=0;j<8;++j){\n                rt4niv[i][j]=rt4[i][j]*niv;\n\
    \                rt4iniv[i][j]=rt4i[i][j]*niv;\n            }\n            pr=mul(pr,rt1i[i+2],niv,mod),pri=mul(pri,rt1[i+2],niv,mod);\n\
    \        }\n        pr2={one,one,one,img,one,one,one,img};\n        pr4={one,one,one,one,one,rt1[1],img,mul_s(img,rt1[1],niv,mod)};\n\
    \        const u32 nr2=mod-r2,imgr2=mul_s(img,r2,niv,mod);\n        pr2i={nr2,nr2,nr2,imgr2,nr2,nr2,nr2,imgr2};\n\
    \        pr4i={one,one,one,one,one,rt1i[1],rt1i[0],mul_s(rt1i[0],rt1i[1],niv,mod)};\n\
    \        for(int j=0;j<8;++j){\n            pr2niv[j]=pr2[j]*niv,pr4niv[j]=pr4[j]*niv;\n\
    \            pr2iniv[j]=pr2i[j]*niv,pr4iniv[j]=pr4i[j]*niv;\n        }\n    }\n\
    };\ninline void vector_dif(I256*const f,const idt n,const FNTT32_info*info){\n\
    \    alignas(32) std::array<u32,8> st_1[_mxlg>>1];\n    const I256 Mod=_mm256_set1_epi32(info->mod),Mod2=_mm256_set1_epi32(info->mod2),Niv=_mm256_set1_epi32(info->niv);\n\
    \    const I256 Img=_mm256_set1_epi32(info->img),ImgNiv=_mm256_set1_epi32(info->imgniv),id=_mm256_setr_epi32(0,2,0,4,0,2,0,4);\n\
    \    const int lgn=__builtin_ctzll(n);\n    std::fill(st_1,st_1+(lgn>>1),info->bwb);\n\
    \    const idt nn=n>>(lgn&1),m=std::min(n,_itth),mm=std::min(nn,_itth);\n    //\
    \ I256 rr=_mm256_set1_epi32(info->one);\n    if(nn!=n){\n        for(idt i=0;i<nn;++i){\n\
    \            auto const p0=f+i,p1=f+nn+i;\n            const auto f0=load256(p0),f1=load256(p1);\n\
    \            const auto g0=add32(f0,f1,Mod2),g1=Lsub32(f0,f1,Mod2);\n        \
    \    store256(p0,g0),store256(p1,g1);\n        }\n    }\n    for(idt L=nn>>2;L>0;L>>=2){\n\
    \        for(idt i=0;i<L;++i){\n            auto const p0=f+i,p1=p0+L,p2=p1+L,p3=p2+L;\n\
    \            const auto f1=load256(p1),f3=load256(p3),f2=load256(p2),f0=load256(p0);\n\
    \            const auto g3=mul_bsmfxd(Lsub32(f1,f3,Mod2),Img,ImgNiv,Mod),g1=add32(f1,f3,Mod2);\n\
    \            const auto g0=add32(f0,f2,Mod2),g2=sub32(f0,f2,Mod2);\n         \
    \   const auto h0=add32(g0,g1,Mod2),h1=Lsub32(g0,g1,Mod2);\n            const\
    \ auto h2=Ladd32(g2,g3,Mod2),h3=Lsub32(g2,g3,Mod2);\n            store256(p0,h0),store256(p1,h1),store256(p2,h2),store256(p3,h3);\n\
    \        }\n    }\n    for(idt j=0;j<n;j+=m){\n        int t=((j==0)?std::min(_lg_itth,lgn):__builtin_ctzll(j))&-2,p=(t-2)>>1;\n\
    \        for(idt L=(idt(1)<<t)>>2;L>=_itth;L>>=2,t-=2,--p){\n            auto\
    \ rt=load256(st_1+p);\n            const auto r1=_mm256_permutevar8x32_epi32(rt,id);\n\
    \            const auto r1Niv=_mm256_permutevar8x32_epi32(_mm256_mul_epu32(rt,Niv),id);\n\
    \            rt=mul_upd_rt(rt,load256(info->rt3+__builtin_ctzll(~j>>t)),Mod);\n\
    \            const auto r2=_mm256_shuffle_epi32(r1,_MM_PERM_BBBB),nr3=_mm256_shuffle_epi32(r1,_MM_PERM_DDDD);\n\
    \            const auto r2Niv=_mm256_shuffle_epi32(r1Niv,_MM_PERM_BBBB),nr3Niv=_mm256_shuffle_epi32(r1Niv,_MM_PERM_DDDD);\n\
    \            store256(st_1+p,rt);\n            for(idt i=0;i<L;++i){\n       \
    \         auto const p0=f+i+j,p1=p0+L,p2=p1+L,p3=p2+L;\n                const\
    \ auto f1=load256(p1),f3=load256(p3),f2=load256(p2),f0=load256(p0);\n        \
    \        const auto g1=mul_bsmfxd(f1,r1,r1Niv,Mod),ng3=mul_bsmfxd(f3,nr3,nr3Niv,Mod);\n\
    \                const auto g2=mul_bsmfxd(f2,r2,r2Niv,Mod),g0=shrk32(f0,Mod2);\n\
    \                const auto h3=mul_bsmfxd(Ladd32(g1,ng3,Mod2),Img,ImgNiv,Mod),h1=sub32(g1,ng3,Mod2);\n\
    \                const auto h0=add32(g0,g2,Mod2),h2=sub32(g0,g2,Mod2);\n     \
    \           const auto u0=Ladd32(h0,h1,Mod2),u1=Lsub32(h0,h1,Mod2);\n        \
    \        const auto u2=Ladd32(h2,h3,Mod2),u3=Lsub32(h2,h3,Mod2);\n           \
    \     store256(p0,u0),store256(p1,u1),store256(p2,u2),store256(p3,u3);\n     \
    \       }\n        }\n        I256*const g=f+j;\n        for(idt l=mm,L=mm>>2;L;l=L,L>>=2,t-=2,--p){\n\
    \            auto rt=load256(st_1+p);\n            for(idt i=(j==0?l:0),k=(j+i)>>t;i<m;i+=l,++k){\n\
    \                const auto r1=_mm256_permutevar8x32_epi32(rt,id);\n         \
    \       const auto r2=_mm256_shuffle_epi32(r1,_MM_PERM_BBBB);\n              \
    \  const auto nr3=_mm256_shuffle_epi32(r1,_MM_PERM_DDDD);\n                for(idt\
    \ j=0;j<L;++j){\n                    auto const p0=g+i+j,p1=p0+L,p2=p1+L,p3=p2+L;\n\
    \                    const auto f1=load256(p1),f3=load256(p3),f2=load256(p2),f0=load256(p0);\n\
    \                    const auto g1=mul_bsm(f1,r1,Niv,Mod),ng3=mul_bsm(f3,nr3,Niv,Mod);\n\
    \                    const auto g2=mul_bsm(f2,r2,Niv,Mod),g0=shrk32(f0,Mod2);\n\
    \                    const auto h3=mul_bsmfxd(Ladd32(g1,ng3,Mod2),Img,ImgNiv,Mod),h1=sub32(g1,ng3,Mod2);\n\
    \                    const auto h0=add32(g0,g2,Mod2),h2=sub32(g0,g2,Mod2);\n \
    \                   const auto u0=Ladd32(h0,h1,Mod2),u1=Lsub32(h0,h1,Mod2);\n\
    \                    const auto u2=Ladd32(h2,h3,Mod2),u3=Lsub32(h2,h3,Mod2);\n\
    \                    store256(p0,u0),store256(p1,u1),store256(p2,u2),store256(p3,u3);\n\
    \                }\n                rt=mul_upd_rt(rt,load256(info->rt3+__builtin_ctzll(~k)),Mod);\n\
    \            }\n            store256(st_1+p,rt);\n        }\n        // const\
    \ auto pr2=load256(&info->pr2),pr4=load256(&info->pr4);\n        // const auto\
    \ pr2Niv=load256(&info->pr2niv),pr4Niv=load256(&info->pr4niv);\n        // for(idt\
    \ i=j;i<j+m;++i){\n        //     auto fi=load256(f+i);\n        //     fi=mul(fi,rr,Niv,Mod);\n\
    \        //     rr=shrk32(mul_bfxd(rr,load256(info->rt4+__builtin_ctzll(~i)),load256(info->rt4niv+__builtin_ctzll(~i)),Mod),Mod);\n\
    \        //     fi=mul_bfxd(Ladd32(neg32_m<0xf0>(fi,Mod2),_mm256_permute2x128_si256(fi,fi,1),Mod2),pr4,pr4Niv,Mod);\n\
    \        //     fi=mul_bfxd(Ladd32(neg32_m<0xcc>(fi,Mod2),_mm256_shuffle_epi32(fi,0x4e),Mod2),pr2,pr2Niv,Mod);\n\
    \        //     fi=sub32(_mm256_shuffle_epi32(fi,0xb1),neg32_m<0x55>(fi,Mod2),Mod2);\n\
    \        //     store256(f+i,fi);\n        // }\n    }\n}\ntemplate<bool shrk=false>inline\
    \ void vector_dit(I256*const f,idt n,const FNTT32_info*const info){\n    alignas(32)\
    \ std::array<u32,8> st_1[_mxlg>>1];\n    const I256 Mod=_mm256_set1_epi32(info->mod),Mod2=_mm256_set1_epi32(info->mod2),Niv=_mm256_set1_epi32(info->niv);\n\
    \    const I256 Img=_mm256_set1_epi32(info->img),ImgNiv=_mm256_set1_epi32(info->imgniv),id=_mm256_setr_epi32(0,2,0,4,0,2,0,4);\n\
    \    const int lgn=__builtin_ctzll(n);\n    std::fill(st_1,st_1+(_lg_itth>>1),info->bwbr);\n\
    \    std::fill(st_1+(_lg_itth>>1),st_1+(_mxlg>>1),info->bwbi);\n    const idt\
    \ nn=n>>(lgn&1),mm=std::min(nn,_itth);\n    // I256 rr=_mm256_set1_epi32((info->mod-1)>>(lgn+3));\n\
    \    for(idt j=0;j<n;j+=mm){\n        // const auto pr2=load256(&info->pr2i),pr4=load256(&info->pr4i);\n\
    \        // const auto pr2Niv=load256(&info->pr2iniv),pr4Niv=load256(&info->pr4iniv);\n\
    \        // for(idt i=j;i<j+mm;++i){\n        //     auto fi=load256(f+i);\n \
    \       //     const auto rt=rr;\n        //     rr=shrk32(mul_bfxd(rr,load256(info->rt4i+__builtin_ctzll(~i)),load256(info->rt4iniv+__builtin_ctzll(~i)),Mod),Mod);\n\
    \        //     fi=mul_bfxd(Ladd32(neg32_m<0xaa>(fi,Mod2),_mm256_shuffle_epi32(fi,0xb1),Mod2),pr2,pr2Niv,Mod);\n\
    \        //     fi=mul_bfxd(Ladd32(neg32_m<0xcc>(fi,Mod2),_mm256_shuffle_epi32(fi,0x4e),Mod2),pr4,pr4Niv,Mod);\n\
    \        //     fi=mul(Ladd32(neg32_m<0xf0>(fi,Mod2),_mm256_permute2x128_si256(fi,fi,1),Mod2),rt,Niv,Mod);\n\
    \        //     store256(f+i,fi);\n        // }\n        I256*const g=f+j;\n \
    \       int t=2,p=0;\n        for(idt l=4,L=1;l<=mm;L=l,l<<=2,t+=2,++p){\n   \
    \         auto rt=load256(st_1+p);\n            for(idt i=0,k=j>>t;i<mm;i+=l,++k){\n\
    \                const auto r1=_mm256_permutevar8x32_epi32(rt,id);\n         \
    \       const auto r2=_mm256_shuffle_epi32(r1,_MM_PERM_BBBB);\n              \
    \  const auto r3=_mm256_shuffle_epi32(r1,_MM_PERM_DDDD);\n                for(idt\
    \ j=0;j<L;++j){\n                    auto const p0=g+i+j,p1=p0+L,p2=p1+L,p3=p2+L;\n\
    \                    const auto f0=load256(p0),f1=load256(p1),f2=load256(p2),f3=load256(p3);\n\
    \                    const auto g0=add32(f0,f1,Mod2),g1=sub32(f0,f1,Mod2);\n \
    \                   const auto g2=add32(f2,f3,Mod2),g3=mul_bsmfxd(Lsub32(f3,f2,Mod2),Img,ImgNiv,Mod);\n\
    \                    const auto h0=Ladd32(g0,g2,Mod2),h1=Ladd32(g1,g3,Mod2);\n\
    \                    const auto h2=Lsub32(g0,g2,Mod2),h3=Lsub32(g1,g3,Mod2);\n\
    \                    const auto u0=shrk32(h0,Mod2),u1=mul_bsm(h1,r1,Niv,Mod);\n\
    \                    const auto u2=mul_bsm(h2,r2,Niv,Mod),u3=mul_bsm(h3,r3,Niv,Mod);\n\
    \                    store256(p0,u0),store256(p1,u1),store256(p2,u2),store256(p3,u3);\n\
    \                }\n                rt=mul_upd_rt(rt,load256(info->rt3i+__builtin_ctzll(~k)),Mod);\n\
    \            }\n            store256(st_1+p,rt);\n        }\n        int tt=std::min(__builtin_ctzll(~(j>>_lg_itth))+_lg_itth,lgn);\n\
    \        for(idt L=_itth,l=L<<2;t<=tt;L=l,l<<=2,t+=2,++p){\n            if((j+_itth)==l){\n\
    \                if(shrk && l==n){\n                    for(idt i=0;i<L;++i){\n\
    \                        auto const p0=f+i,p1=p0+L,p2=p1+L,p3=p2+L;\n        \
    \                const auto f2=load256(p2),f3=load256(p3),f0=load256(p0),f1=load256(p1);\n\
    \                        const auto g3=mul_bsmfxd(Lsub32(f3,f2,Mod2),Img,ImgNiv,Mod),g2=add32(f2,f3,Mod2);\n\
    \                        const auto g0=add32(f0,f1,Mod2),g1=sub32(f0,f1,Mod2);\n\
    \                        const auto h0=add32(g0,g2,Mod2),h1=add32(g1,g3,Mod2);\n\
    \                        const auto h2=sub32(g0,g2,Mod2),h3=sub32(g1,g3,Mod2);\n\
    \                        const auto u0=shrk32(h0,Mod),u1=shrk32(h1,Mod);\n   \
    \                     const auto u2=shrk32(h2,Mod),u3=shrk32(h3,Mod);\n      \
    \                  store256(p0,u0),store256(p1,u1),store256(p2,u2),store256(p3,u3);\n\
    \                    }\n                }\n                else{\n           \
    \         for(idt i=0;i<L;++i){\n                        auto const p0=f+i,p1=p0+L,p2=p1+L,p3=p2+L;\n\
    \                        const auto f2=load256(p2),f3=load256(p3),f0=load256(p0),f1=load256(p1);\n\
    \                        const auto g3=mul_bsmfxd(Lsub32(f3,f2,Mod2),Img,ImgNiv,Mod),g2=add32(f2,f3,Mod2);\n\
    \                        const auto g0=add32(f0,f1,Mod2),g1=sub32(f0,f1,Mod2);\n\
    \                        const auto h0=add32(g0,g2,Mod2),h1=add32(g1,g3,Mod2);\n\
    \                        const auto h2=sub32(g0,g2,Mod2),h3=sub32(g1,g3,Mod2);\n\
    \                        store256(p0,h0),store256(p1,h1),store256(p2,h2),store256(p3,h3);\n\
    \                    }\n                }\n            }\n            else{\n\
    \                auto rt=load256(st_1+p);\n                const auto r1=_mm256_permutevar8x32_epi32(rt,id);\n\
    \                const auto r1Niv=_mm256_permutevar8x32_epi32(_mm256_mul_epu32(rt,Niv),id);\n\
    \                rt=mul_upd_rt(rt,load256(info->rt3i+__builtin_ctzll(~j>>t)),Mod);\n\
    \                const auto r2=_mm256_shuffle_epi32(r1,_MM_PERM_BBBB),r3=_mm256_shuffle_epi32(r1,_MM_PERM_DDDD);\n\
    \                const auto r2Niv=_mm256_shuffle_epi32(r1Niv,_MM_PERM_BBBB),r3Niv=_mm256_shuffle_epi32(r1Niv,_MM_PERM_DDDD);\n\
    \                store256(st_1+p,rt);\n                for(idt i=0;i<L;++i){\n\
    \                    auto const p0=f+j+_itth-l+i,p1=p0+L,p2=p1+L,p3=p2+L;\n  \
    \                  const auto f0=load256(p0),f1=load256(p1),f2=load256(p2),f3=load256(p3);\n\
    \                    const auto g0=add32(f0,f1,Mod2),g1=sub32(f0,f1,Mod2);\n \
    \                   const auto g2=add32(f2,f3,Mod2),g3=mul_bsmfxd(Lsub32(f3,f2,Mod2),Img,ImgNiv,Mod);\n\
    \                    const auto h0=Ladd32(g0,g2,Mod2),h1=Ladd32(g1,g3,Mod2);\n\
    \                    const auto h2=Lsub32(g0,g2,Mod2),h3=Lsub32(g1,g3,Mod2);\n\
    \                    const auto u0=shrk32(h0,Mod2),u1=mul_bsmfxd(h1,r1,r1Niv,Mod);\n\
    \                    const auto u2=mul_bsmfxd(h2,r2,r2Niv,Mod),u3=mul_bsmfxd(h3,r3,r3Niv,Mod);\n\
    \                    store256(p0,u0),store256(p1,u1),store256(p2,u2),store256(p3,u3);\n\
    \                }\n            }\n        }\n    }\n    if(shrk && nn==n && n<=_itth){\n\
    \        for(idt i=0;i<n;++i){\n            const auto f0=load256(f+i);\n    \
    \        store256(f+i,shrk32(f0,Mod));\n        }\n    }\n    if(nn!=n){\n   \
    \     for(idt i=0;i<nn;++i){\n            auto const p0=f+i,p1=f+nn+i;\n     \
    \       const auto f0=load256(p0),f1=load256(p1);\n            const auto g0=add32(f0,f1,Mod2),g1=sub32(f0,f1,Mod2);\n\
    \            if constexpr(shrk){\n                const auto h0=shrk32(g0,Mod),h1=shrk32(g1,Mod);\n\
    \                store256(p0,h0),store256(p1,h1);\n            }\n           \
    \ else{\n                store256(p0,g0),store256(p1,g1);\n            }\n   \
    \     }\n    }\n}\n// Returns fx * f[0,8) * g[0,8) (mod x^8 - ww).\n[[gnu::always_inline]]\
    \ inline I256 convolve8(const I256*f,const I256*g,I256 ww,I256 fx,I256 Niv,I256\
    \ Mod,I256 Mod2){\n    const auto raa=load256(f),rbb=load256(g);\n    const auto\
    \ taa=shrk32(raa,Mod2),bb=shrk32(mul_bsm(rbb,fx,Niv,Mod),Mod);\n    const auto\
    \ aw=shrk32(mul_bsm(taa,ww,Niv,Mod),Mod);\n    const auto aa=shrk32(taa,Mod);\n\
    \    const auto awa=_mm256_permute2x128_si256(aa,aw,3);\n    \n    const auto\
    \ b0=_mm256_permute4x64_epi64(bb,0x00),b1=_mm256_shuffle_epi32(b0,_MM_PERM_CDAB);\n\
    \    const auto a0=aa,a1=_mm256_srli_epi64(a0,32);\n    const auto aw7=_mm256_alignr_epi8(aa,awa,12);\n\
    \    auto res00=_mm256_mul_epu32(a0,b0);\n    auto res01=_mm256_mul_epu32(a1,b0);\n\
    \    auto res10=_mm256_mul_epu32(aw7,b1);\n    auto res11=_mm256_mul_epu32(a0,b1);\n\
    \n    const auto b2=_mm256_permute4x64_epi64(bb,0x55),b3=_mm256_shuffle_epi32(b2,_MM_PERM_CDAB);\n\
    \    const auto aw6=_mm256_alignr_epi8(aa,awa,8);\n    const auto aw5=_mm256_alignr_epi8(aa,awa,4);\n\
    \    res00=_mm256_add_epi64(res00,_mm256_mul_epu32(aw6,b2));\n    res01=_mm256_add_epi64(res01,_mm256_mul_epu32(aw7,b2));\n\
    \    res10=_mm256_add_epi64(res10,_mm256_mul_epu32(aw5,b3));\n    res11=_mm256_add_epi64(res11,_mm256_mul_epu32(aw6,b3));\n\
    \n    const auto b4=_mm256_permute4x64_epi64(bb,0xaa),b5=_mm256_shuffle_epi32(b4,_MM_PERM_CDAB);\n\
    \    const auto aw3=_mm256_alignr_epi8(awa,aw,12);\n    res00=_mm256_add_epi64(res00,_mm256_mul_epu32(awa,b4));\n\
    \    res01=_mm256_add_epi64(res01,_mm256_mul_epu32(aw5,b4));\n    res10=_mm256_add_epi64(res10,_mm256_mul_epu32(aw3,b5));\n\
    \    res11=_mm256_add_epi64(res11,_mm256_mul_epu32(awa,b5));\n\n    const auto\
    \ b6=_mm256_permute4x64_epi64(bb,0xff),b7=_mm256_shuffle_epi32(b6,_MM_PERM_CDAB);\n\
    \    const auto aw2=_mm256_alignr_epi8(awa,aw,8);\n    const auto aw1=_mm256_alignr_epi8(awa,aw,4);\n\
    \    res00=_mm256_add_epi64(res00,_mm256_mul_epu32(aw2,b6));\n    res01=_mm256_add_epi64(res01,_mm256_mul_epu32(aw3,b6));\n\
    \    res10=_mm256_add_epi64(res10,_mm256_mul_epu32(aw1,b7));\n    res11=_mm256_add_epi64(res11,_mm256_mul_epu32(aw2,b7));\n\
    \n    res00=_mm256_add_epi64(res00,res10);\n    res01=_mm256_add_epi64(res01,res11);\n\
    \n    return shrk32(reduce(res00,res01,Niv,Mod),Mod2);\n}\ninline void vector_convolution_direct(I256*f,const\
    \ I256*g,idt lm,const FNTT32_info*const info){\n    u32 RR=info->one;\n    const\
    \ auto mod=info->mod,niv=info->niv;\n    const auto Fx=_mm256_set1_epi32(mul_s((mod-((mod-1)>>(__builtin_ctzll(lm)))),info->r3,niv,mod));\n\
    \    const auto Niv=_mm256_set1_epi32(niv),Mod=_mm256_set1_epi32(mod),Mod2=_mm256_set1_epi32(info->mod2);\n\
    \    for(idt i=0;i<lm;++i){\n        store256(f+i,convolve8(f+i,g+i,_mm256_set1_epi32(RR),Fx,Niv,Mod,Mod2));\n\
    \        RR=mul(RR,info->RT1[__builtin_ctzll(~i)],niv,mod);\n    }\n}\ninline\
    \ void vector_convolution_accumulate(I256*const result,const I256*const f,\n \
    \                                         const I256*const g,idt lm,\n       \
    \                                   const FNTT32_info*const info){\n    u32 RR=info->one;\n\
    \    const auto mod=info->mod,niv=info->niv;\n    const auto Fx=_mm256_set1_epi32(mul_s((mod-((mod-1)>>(__builtin_ctzll(lm)))),info->r3,niv,mod));\n\
    \    const auto Niv=_mm256_set1_epi32(niv),Mod=_mm256_set1_epi32(mod),Mod2=_mm256_set1_epi32(info->mod2);\n\
    \    for(idt i=0;i<lm;++i){\n        const auto product=convolve8(f+i,g+i,_mm256_set1_epi32(RR),Fx,Niv,Mod,Mod2);\n\
    \        store256(result+i,add32(load256(result+i),product,Mod2));\n        RR=mul(RR,info->RT1[__builtin_ctzll(~i)],niv,mod);\n\
    \    }\n}\n\n}  // namespace fast998_v2\n}  // namespace internal\n}  // namespace\
    \ fps\n}  // namespace m1une\n\n#endif  // M1UNE_FPS_HAS_X86_SIMD\n\n\n#line 26\
    \ \"math/fps/convolution.hpp\"\n#ifdef M1UNE_FPS_HAS_X86_SIMD\n#pragma GCC pop_options\n\
    #endif\n\n#line 1 \"math/modint.hpp\"\n\n\n\n#line 10 \"math/modint.hpp\"\n\n\
    namespace m1une {\nnamespace math {\nnamespace modint_detail {\n\n// Some standard\
    \ libraries exclude the 128-bit extension in strict C++ mode.\ntemplate <class\
    \ T>\nconcept IntegerInput = std::is_integral_v<T> || std::is_same_v<T, __int128_t>\n\
    \                    || std::is_same_v<T, __uint128_t>;\n\ntemplate <IntegerInput\
    \ T>\nconstexpr uint32_t normalize(T value, uint32_t mod) noexcept {\n    if constexpr\
    \ (std::is_signed_v<T> || std::is_same_v<T, __int128_t>) {\n        using Wide\
    \ = std::conditional_t<(sizeof(T) > sizeof(int64_t)), T, int64_t>;\n        Wide\
    \ x = static_cast<Wide>(value) % static_cast<Wide>(mod);\n        if (x < 0) x\
    \ += mod;\n        return static_cast<uint32_t>(x);\n    } else {\n        return\
    \ static_cast<uint32_t>(value % mod);\n    }\n}\n\n}  // namespace modint_detail\n\
    \ntemplate <uint32_t Modulus>\nstruct ModInt {\n    static_assert(0 < Modulus,\
    \ \"Modulus must be positive\");\n\n   private:\n    uint32_t _v;\n\n    // For\
    \ moduli greater than one, zero marks a missing inverse.\n    static constexpr\
    \ uint32_t inverse_or_zero(uint32_t value) noexcept {\n        int64_t a = Modulus,\
    \ b = value, u = 0, v = 1;\n        while (b) {\n            const int64_t t =\
    \ a / b;\n            a -= t * b;\n            std::swap(a, b);\n            u\
    \ -= t * v;\n            std::swap(u, v);\n        }\n        if (a != 1) return\
    \ 0;\n        if (u < 0) u += Modulus;\n        return static_cast<uint32_t>(u);\n\
    \    }\n\n    static constexpr auto small_inverses = [] {\n        std::array<uint32_t,\
    \ 16> table{};\n        for (uint32_t i = 1; i <= table.size() && i < Modulus;\
    \ ++i) {\n            table[i - 1] = inverse_or_zero(i);\n        }\n        return\
    \ table;\n    }();\n\n   public:\n    static constexpr uint32_t mod() {\n    \
    \    return Modulus;\n    }\n\n    static constexpr ModInt raw(uint32_t v) noexcept\
    \ {\n        ModInt x;\n        x._v = v;\n        return x;\n    }\n\n    constexpr\
    \ ModInt() noexcept : _v(0) {}\n\n    template <modint_detail::IntegerInput Integer>\n\
    \    constexpr ModInt(Integer v) noexcept : _v(modint_detail::normalize(v, Modulus))\
    \ {}\n\n    constexpr uint32_t val() const noexcept {\n        return _v;\n  \
    \  }\n\n    constexpr ModInt& operator++() noexcept {\n        _v++;\n       \
    \ if (_v == Modulus) _v = 0;\n        return *this;\n    }\n\n    constexpr ModInt&\
    \ operator--() noexcept {\n        if (_v == 0) _v = Modulus;\n        _v--;\n\
    \        return *this;\n    }\n\n    constexpr ModInt operator++(int) noexcept\
    \ {\n        ModInt res = *this;\n        ++*this;\n        return res;\n    }\n\
    \n    constexpr ModInt operator--(int) noexcept {\n        ModInt res = *this;\n\
    \        --*this;\n        return res;\n    }\n\n    constexpr ModInt& operator+=(const\
    \ ModInt& rhs) noexcept {\n        if constexpr (Modulus <= (uint32_t(1) << 31))\
    \ {\n            _v += rhs._v;\n            if (_v >= Modulus) _v -= Modulus;\n\
    \        } else {\n            const uint64_t sum = uint64_t(_v) + rhs._v;\n \
    \           _v = static_cast<uint32_t>(sum >= Modulus ? sum - Modulus : sum);\n\
    \        }\n        return *this;\n    }\n\n    constexpr ModInt& operator-=(const\
    \ ModInt& rhs) noexcept {\n        const bool borrow = _v < rhs._v;\n        _v\
    \ -= rhs._v;\n        if (borrow) _v += Modulus;\n        return *this;\n    }\n\
    \n    constexpr ModInt& operator*=(const ModInt& rhs) noexcept {\n        uint64_t\
    \ z = _v;\n        z *= rhs._v;\n        _v = static_cast<uint32_t>(z % Modulus);\n\
    \        return *this;\n    }\n\n    constexpr ModInt& operator/=(const ModInt&\
    \ rhs) noexcept {\n        return *this *= rhs.inv();\n    }\n\n    constexpr\
    \ ModInt operator-() const noexcept {\n        return raw(_v == 0 ? 0 : Modulus\
    \ - _v);\n    }\n\n    constexpr ModInt operator+(const ModInt& rhs) const noexcept\
    \ {\n        return ModInt(*this) += rhs;\n    }\n    constexpr ModInt operator-(const\
    \ ModInt& rhs) const noexcept {\n        return ModInt(*this) -= rhs;\n    }\n\
    \    constexpr ModInt operator*(const ModInt& rhs) const noexcept {\n        return\
    \ ModInt(*this) *= rhs;\n    }\n    constexpr ModInt operator/(const ModInt& rhs)\
    \ const noexcept {\n        return ModInt(*this) /= rhs;\n    }\n\n    constexpr\
    \ bool operator==(const ModInt& rhs) const noexcept {\n        return _v == rhs._v;\n\
    \    }\n    constexpr bool operator!=(const ModInt& rhs) const noexcept {\n  \
    \      return _v != rhs._v;\n    }\n\n    constexpr ModInt pow(long long n) const\
    \ noexcept {\n        ModInt res = raw(1 % Modulus);\n        ModInt x = n < 0\
    \ ? inv() : *this;\n        uint64_t exponent = n < 0 ? uint64_t(-(n + 1)) + 1\
    \ : uint64_t(n);\n        while (exponent > 0) {\n            if (exponent & 1)\
    \ res *= x;\n            x *= x;\n            exponent >>= 1;\n        }\n   \
    \     return res;\n    }\n\n    constexpr ModInt inv() const noexcept {\n    \
    \    const uint32_t index = _v - 1;\n        const uint32_t result = index < small_inverses.size()\n\
    \            ? small_inverses[index]\n            : inverse_or_zero(_v);\n   \
    \     assert(result != 0 || Modulus == 1);\n        return raw(result);\n    }\n\
    \n    friend std::ostream& operator<<(std::ostream& os, const ModInt& rhs) {\n\
    \        return os << rhs._v;\n    }\n\n    friend std::istream& operator>>(std::istream&\
    \ is, ModInt& rhs) {\n        long long v;\n        is >> v;\n        rhs = ModInt(v);\n\
    \        return is;\n    }\n};\n\nusing modint998244353 = ModInt<998244353>;\n\
    using modint1000000007 = ModInt<1000000007>;\n\ntemplate <int Id = 0>\nstruct\
    \ DynamicModInt {\n   private:\n    uint32_t _v;\n    inline static uint32_t _mod\
    \ = 1;\n\n   public:\n    static uint32_t mod() noexcept {\n        return _mod;\n\
    \    }\n\n    static void set_mod(uint32_t modulus) noexcept {\n        assert(modulus\
    \ > 0);\n        assert(modulus <= uint32_t(1) << 31);\n        _mod = modulus;\n\
    \    }\n\n    static DynamicModInt raw(uint32_t v) noexcept {\n        assert(v\
    \ < _mod);\n        DynamicModInt x;\n        x._v = v;\n        return x;\n \
    \   }\n\n    DynamicModInt() noexcept : _v(0) {}\n\n    template <modint_detail::IntegerInput\
    \ Integer>\n    DynamicModInt(Integer v) noexcept : _v(modint_detail::normalize(v,\
    \ _mod)) {}\n\n    uint32_t val() const noexcept {\n        return _v;\n    }\n\
    \n    DynamicModInt& operator++() noexcept {\n        _v++;\n        if (_v ==\
    \ _mod) _v = 0;\n        return *this;\n    }\n\n    DynamicModInt& operator--()\
    \ noexcept {\n        if (_v == 0) _v = _mod;\n        _v--;\n        return *this;\n\
    \    }\n\n    DynamicModInt operator++(int) noexcept {\n        DynamicModInt\
    \ result = *this;\n        ++*this;\n        return result;\n    }\n\n    DynamicModInt\
    \ operator--(int) noexcept {\n        DynamicModInt result = *this;\n        --*this;\n\
    \        return result;\n    }\n\n    DynamicModInt& operator+=(const DynamicModInt&\
    \ rhs) noexcept {\n        _v += rhs._v;\n        if (_v >= _mod) _v -= _mod;\n\
    \        return *this;\n    }\n\n    DynamicModInt& operator-=(const DynamicModInt&\
    \ rhs) noexcept {\n        _v -= rhs._v;\n        if (_v >= _mod) _v += _mod;\n\
    \        return *this;\n    }\n\n    DynamicModInt& operator*=(const DynamicModInt&\
    \ rhs) noexcept {\n        _v = static_cast<uint32_t>(uint64_t(_v) * rhs._v %\
    \ _mod);\n        return *this;\n    }\n\n    DynamicModInt& operator/=(const\
    \ DynamicModInt& rhs) noexcept {\n        return *this *= rhs.inv();\n    }\n\n\
    \    DynamicModInt operator-() const noexcept {\n        return raw(_v == 0 ?\
    \ 0 : _mod - _v);\n    }\n\n    DynamicModInt operator+(const DynamicModInt& rhs)\
    \ const noexcept {\n        return DynamicModInt(*this) += rhs;\n    }\n\n   \
    \ DynamicModInt operator-(const DynamicModInt& rhs) const noexcept {\n       \
    \ return DynamicModInt(*this) -= rhs;\n    }\n\n    DynamicModInt operator*(const\
    \ DynamicModInt& rhs) const noexcept {\n        return DynamicModInt(*this) *=\
    \ rhs;\n    }\n\n    DynamicModInt operator/(const DynamicModInt& rhs) const noexcept\
    \ {\n        return DynamicModInt(*this) /= rhs;\n    }\n\n    bool operator==(const\
    \ DynamicModInt& rhs) const noexcept {\n        return _v == rhs._v;\n    }\n\n\
    \    bool operator!=(const DynamicModInt& rhs) const noexcept {\n        return\
    \ _v != rhs._v;\n    }\n\n    DynamicModInt pow(long long exponent) const noexcept\
    \ {\n        DynamicModInt result = raw(1 % _mod);\n        DynamicModInt base\
    \ = exponent < 0 ? inv() : *this;\n        uint64_t magnitude =\n            exponent\
    \ < 0 ? uint64_t(-(exponent + 1)) + 1 : uint64_t(exponent);\n        while (magnitude\
    \ > 0) {\n            if (magnitude & 1) result *= base;\n            base *=\
    \ base;\n            magnitude >>= 1;\n        }\n        return result;\n   \
    \ }\n\n    DynamicModInt inv() const noexcept {\n        int64_t a = _v, b = _mod,\
    \ u = 1, v = 0;\n        while (b) {\n            int64_t quotient = a / b;\n\
    \            a -= quotient * b;\n            std::swap(a, b);\n            u -=\
    \ quotient * v;\n            std::swap(u, v);\n        }\n        assert(a ==\
    \ 1);\n        u %= _mod;\n        if (u < 0) u += _mod;\n        return raw(static_cast<uint32_t>(u));\n\
    \    }\n\n    friend std::ostream& operator<<(std::ostream& os, const DynamicModInt&\
    \ rhs) {\n        return os << rhs._v;\n    }\n\n    friend std::istream& operator>>(std::istream&\
    \ is, DynamicModInt& rhs) {\n        long long value;\n        is >> value;\n\
    \        rhs = DynamicModInt(value);\n        return is;\n    }\n};\n\n}  // namespace\
    \ math\n}  // namespace m1une\n\n\n#line 31 \"math/fps/convolution.hpp\"\n\nnamespace\
    \ m1une {\nnamespace fps {\n\nnamespace internal {\n\ntemplate <class Mint, class\
    \ = void>\nstruct has_static_modulus : std::false_type {};\n\ntemplate <class\
    \ Mint>\nstruct has_static_modulus<\n    Mint, std::void_t<decltype(std::integral_constant<uint32_t,\
    \ Mint::mod()>{})>>\n    : std::true_type {};\n\nconstexpr uint32_t primitive_root_constexpr(uint32_t\
    \ mod) {\n    if (mod == 2) return 1;\n    if (mod == 167772161) return 3;\n \
    \   if (mod == 469762049) return 3;\n    if (mod == 754974721) return 11;\n  \
    \  if (mod == 998244353) return 3;\n    if (mod == 1224736769) return 3;\n\n \
    \   uint32_t divisors[32] = {};\n    int count = 0;\n    uint32_t x = mod - 1;\n\
    \    for (uint32_t p = 2; uint64_t(p) * p <= x; p++) {\n        if (x % p != 0)\
    \ continue;\n        divisors[count++] = p;\n        while (x % p == 0) x /= p;\n\
    \    }\n    if (x > 1) divisors[count++] = x;\n\n    for (uint32_t g = 2;; g++)\
    \ {\n        bool ok = true;\n        for (int i = 0; i < count; i++) {\n    \
    \        uint64_t value = 1;\n            uint64_t base = g;\n            uint32_t\
    \ exponent = (mod - 1) / divisors[i];\n            while (exponent > 0) {\n  \
    \              if (exponent & 1) value = value * base % mod;\n               \
    \ base = base * base % mod;\n                exponent >>= 1;\n            }\n\
    \            if (value == 1) {\n                ok = false;\n                break;\n\
    \            }\n        }\n        if (ok) return g;\n    }\n}\n\nconstexpr int\
    \ two_adic_order(uint32_t x) {\n    int result = 0;\n    while ((x & 1) == 0)\
    \ {\n        x >>= 1;\n        result++;\n    }\n    return result;\n}\n\ntemplate\
    \ <class Mint>\nstruct NttRoots {\n    static constexpr int max_base = two_adic_order(Mint::mod()\
    \ - 1);\n    std::array<Mint, max_base + 1> root;\n    std::array<Mint, max_base\
    \ + 1> inverse_root;\n    std::array<Mint, max_base> rate;\n    std::array<Mint,\
    \ max_base> inverse_rate;\n    std::array<Mint, max_base> rate_radix4;\n    std::array<Mint,\
    \ max_base> inverse_rate_radix4;\n\n    NttRoots() {\n        constexpr uint32_t\
    \ primitive_root = primitive_root_constexpr(Mint::mod());\n        for (int level\
    \ = 1; level <= max_base; level++) {\n            root[level] = Mint(primitive_root).pow((Mint::mod()\
    \ - 1) >> level);\n            inverse_root[level] = root[level].inv();\n    \
    \    }\n        Mint product = 1;\n        Mint inverse_product = 1;\n       \
    \ for (int i = 0; i + 1 < max_base; i++) {\n            rate[i] = root[i + 2]\
    \ * product;\n            inverse_rate[i] = inverse_root[i + 2] * inverse_product;\n\
    \            product *= inverse_root[i + 2];\n            inverse_product *= root[i\
    \ + 2];\n        }\n        product = 1;\n        inverse_product = 1;\n     \
    \   for (int i = 0; i + 2 < max_base; i++) {\n            rate_radix4[i] = root[i\
    \ + 3] * product;\n            inverse_rate_radix4[i] = inverse_root[i + 3] *\
    \ inverse_product;\n            product *= inverse_root[i + 3];\n            inverse_product\
    \ *= root[i + 3];\n        }\n    }\n};\n\ntemplate <class Mint>\nconst NttRoots<Mint>&\
    \ ntt_roots() {\n    static const NttRoots<Mint> roots;\n    return roots;\n}\n\
    \ntemplate <class Mint>\nvoid ntt(std::vector<Mint>& a, bool inverse, bool normalize\
    \ = true) {\n    const int n = int(a.size());\n    assert(n > 0 && (n & (n - 1))\
    \ == 0);\n    assert((Mint::mod() - 1) % uint32_t(n) == 0);\n\n    const auto&\
    \ roots = ntt_roots<Mint>();\n    const int height = two_adic_order(uint32_t(n));\n\
    \    if (!inverse) {\n        int phase = 0;\n        while (phase < height) {\n\
    \            if (height - phase == 1) {\n                const int width = 1 <<\
    \ (height - phase - 1);\n                Mint twiddle = 1;\n                for\
    \ (int block = 0; block < (1 << phase); block++) {\n                    const\
    \ int offset = block << (height - phase);\n                    for (int i = 0;\
    \ i < width; i++) {\n                        const Mint left = a[offset + i];\n\
    \                        const Mint right = a[offset + i + width] * twiddle;\n\
    \                        a[offset + i] = left + right;\n                     \
    \   a[offset + i + width] = left - right;\n                    }\n           \
    \         if (block + 1 != (1 << phase))\n                        twiddle *= roots.rate[__builtin_ctz(~uint32_t(block))];\n\
    \                }\n                phase++;\n                continue;\n    \
    \        }\n\n            const int width = 1 << (height - phase - 2);\n     \
    \       Mint twiddle = 1;\n            const Mint imaginary = roots.root[2];\n\
    \            for (int block = 0; block < (1 << phase); block++) {\n          \
    \      const Mint twiddle2 = twiddle * twiddle;\n                const Mint twiddle3\
    \ = twiddle2 * twiddle;\n                const int offset = block << (height -\
    \ phase);\n                for (int i = 0; i < width; i++) {\n               \
    \     const uint64_t mod2 = uint64_t(Mint::mod()) * Mint::mod();\n           \
    \         const uint64_t a0 = a[offset + i].val();\n                    const\
    \ uint64_t a1 = uint64_t(a[offset + i + width].val()) * twiddle.val();\n     \
    \               const uint64_t a2 =\n                        uint64_t(a[offset\
    \ + i + 2 * width].val()) * twiddle2.val();\n                    const uint64_t\
    \ a3 =\n                        uint64_t(a[offset + i + 3 * width].val()) * twiddle3.val();\n\
    \                    const uint64_t a1na3i =\n                        uint64_t(Mint(a1\
    \ + mod2 - a3).val()) * imaginary.val();\n                    const uint64_t negative_a2\
    \ = mod2 - a2;\n                    a[offset + i] = Mint(a0 + a2 + a1 + a3);\n\
    \                    a[offset + i + width] = Mint(a0 + a2 + 2 * mod2 - a1 - a3);\n\
    \                    a[offset + i + 2 * width] = Mint(a0 + negative_a2 + a1na3i);\n\
    \                    a[offset + i + 3 * width] = Mint(a0 + negative_a2 + mod2\
    \ - a1na3i);\n                }\n                if (block + 1 != (1 << phase))\n\
    \                    twiddle *= roots.rate_radix4[__builtin_ctz(~uint32_t(block))];\n\
    \            }\n            phase += 2;\n        }\n    } else {\n        int\
    \ phase = height;\n        while (phase > 0) {\n            if (phase == 1) {\n\
    \                const int width = 1 << (height - phase);\n                Mint\
    \ twiddle = 1;\n                for (int block = 0; block < (1 << (phase - 1));\
    \ block++) {\n                    const int offset = block << (height - phase\
    \ + 1);\n                    for (int i = 0; i < width; i++) {\n             \
    \           const Mint left = a[offset + i];\n                        const Mint\
    \ right = a[offset + i + width];\n                        a[offset + i] = left\
    \ + right;\n                        a[offset + i + width] = (left - right) * twiddle;\n\
    \                    }\n                    if (block + 1 != (1 << (phase - 1)))\n\
    \                        twiddle *= roots.inverse_rate[__builtin_ctz(~uint32_t(block))];\n\
    \                }\n                phase--;\n                continue;\n    \
    \        }\n\n            const int width = 1 << (height - phase);\n         \
    \   Mint twiddle = 1;\n            const Mint inverse_imaginary = roots.inverse_root[2];\n\
    \            for (int block = 0; block < (1 << (phase - 2)); block++) {\n    \
    \            const Mint twiddle2 = twiddle * twiddle;\n                const Mint\
    \ twiddle3 = twiddle2 * twiddle;\n                const int offset = block <<\
    \ (height - phase + 2);\n                for (int i = 0; i < width; i++) {\n \
    \                   const uint64_t a0 = a[offset + i].val();\n               \
    \     const uint64_t a1 = a[offset + i + width].val();\n                    const\
    \ uint64_t a2 = a[offset + i + 2 * width].val();\n                    const uint64_t\
    \ a3 = a[offset + i + 3 * width].val();\n                    const uint64_t a2na3i\
    \ =\n                        uint64_t(Mint((Mint::mod() + a2 - a3) * inverse_imaginary.val()).val());\n\
    \                    a[offset + i] = Mint(a0 + a1 + a2 + a3);\n              \
    \      a[offset + i + width] =\n                        Mint((a0 + Mint::mod()\
    \ - a1 + a2na3i) * twiddle.val());\n                    a[offset + i + 2 * width]\
    \ = Mint(\n                        (a0 + a1 + 2ULL * Mint::mod() - a2 - a3) *\
    \ twiddle2.val());\n                    a[offset + i + 3 * width] = Mint(\n  \
    \                      (a0 + Mint::mod() - a1 + Mint::mod() - a2na3i) * twiddle3.val());\n\
    \                }\n                if (block + 1 != (1 << (phase - 2)))\n   \
    \                 twiddle *= roots.inverse_rate_radix4[__builtin_ctz(~uint32_t(block))];\n\
    \            }\n            phase -= 2;\n        }\n        if (normalize) {\n\
    \            const Mint inverse_n = Mint(n).inv();\n            for (Mint& value\
    \ : a) value *= inverse_n;\n        }\n    }\n}\n\n#ifdef M1UNE_FPS_HAS_X86_SIMD\n\
    \n#pragma GCC push_options\n_Pragma(\"GCC target(\\\"avx2,bmi\\\")\")\n\ntemplate\
    \ <class Mint>\n__attribute__((target(\"avx2,bmi\"), hot))\nstd::vector<Mint>\
    \ convolution_998244353_simd(const std::vector<Mint>& a,\n                   \
    \                          const std::vector<Mint>& b) {\n    const int result_size\
    \ = int(a.size() + b.size() - 1);\n    int n = 1;\n    while (n < result_size)\
    \ n <<= 1;\n    const bool squaring = &a == &b;\n    auto* transformed_a = static_cast<uint32_t*>(\n\
    \        ::operator new[](sizeof(uint32_t) * n, std::align_val_t(32)));\n    auto*\
    \ transformed_b = squaring\n                              ? transformed_a\n  \
    \                            : static_cast<uint32_t*>(::operator new[](\n    \
    \                                sizeof(uint32_t) * n, std::align_val_t(32)));\n\
    \    if constexpr (std::is_same_v<Mint, math::ModInt<998244353>>) {\n        static_assert(sizeof(Mint)\
    \ == sizeof(uint32_t) && std::is_trivially_copyable_v<Mint>);\n        std::memcpy(transformed_a,\
    \ a.data(), sizeof(uint32_t) * a.size());\n        if (!squaring)\n          \
    \  std::memcpy(transformed_b, b.data(), sizeof(uint32_t) * b.size());\n    } else\
    \ {\n        for (int i = 0; i < int(a.size()); i++) transformed_a[i] = a[i].val();\n\
    \        if (!squaring)\n            for (int i = 0; i < int(b.size()); i++) transformed_b[i]\
    \ = b[i].val();\n    }\n    std::memset(transformed_a + a.size(), 0, sizeof(uint32_t)\
    \ * (n - a.size()));\n    if (!squaring)\n        std::memset(transformed_b +\
    \ b.size(), 0, sizeof(uint32_t) * (n - b.size()));\n\n    static constexpr fast998_v2::FNTT32_info\
    \ transform(998244353);\n    const std::size_t vector_size = std::size_t(n) >>\
    \ 3;\n    fast998_v2::vector_dif(reinterpret_cast<__m256i*>(transformed_a), vector_size,\
    \ &transform);\n    if (!squaring)\n        fast998_v2::vector_dif(reinterpret_cast<__m256i*>(transformed_b),\
    \ vector_size,\n                              &transform);\n    fast998_v2::vector_convolution_direct(\n\
    \        reinterpret_cast<__m256i*>(transformed_a),\n        reinterpret_cast<const\
    \ __m256i*>(transformed_b), vector_size, &transform);\n    fast998_v2::vector_dit<true>(reinterpret_cast<__m256i*>(transformed_a),\
    \ vector_size,\n                                 &transform);\n\n    std::vector<Mint>\
    \ result(result_size);\n    for (int j = 0; j < result_size; j++) result[j] =\
    \ Mint::raw(transformed_a[j]);\n    ::operator delete[](transformed_a, std::align_val_t(32));\n\
    \    if (!squaring) ::operator delete[](transformed_b, std::align_val_t(32));\n\
    \    return result;\n}\n\n#pragma GCC pop_options\n\n#endif\n\n}  // namespace\
    \ internal\n\ntemplate <class Mint>\nstd::vector<Mint> convolution_naive(const\
    \ std::vector<Mint>& a, const std::vector<Mint>& b) {\n    if (a.empty() || b.empty())\
    \ return {};\n    std::vector<Mint> result(a.size() + b.size() - 1);\n    if (a.size()\
    \ < b.size()) {\n        for (int i = 0; i < int(a.size()); i++) {\n         \
    \   for (int j = 0; j < int(b.size()); j++) result[i + j] += a[i] * b[j];\n  \
    \      }\n    } else {\n        for (int j = 0; j < int(b.size()); j++) {\n  \
    \          for (int i = 0; i < int(a.size()); i++) result[i + j] += a[i] * b[j];\n\
    \        }\n    }\n    return result;\n}\n\ntemplate <class Mint>\nstd::vector<Mint>\
    \ convolution_ntt(const std::vector<Mint>& a, const std::vector<Mint>& b) {\n\
    \    const int result_size = int(a.size() + b.size() - 1);\n    int n = 1;\n \
    \   while (n < result_size) n <<= 1;\n    assert((Mint::mod() - 1) % uint32_t(n)\
    \ == 0);\n\n#ifdef M1UNE_FPS_HAS_X86_SIMD\n    if constexpr (Mint::mod() == 998244353)\
    \ {\n        if (n >= 64 && __builtin_cpu_supports(\"avx2\"))\n            return\
    \ internal::convolution_998244353_simd(a, b);\n    }\n#endif\n\n    // Allocate\
    \ the padded buffers directly.  Constructing from the inputs and\n    // then\
    \ resizing used to allocate and copy both large operands twice.\n    const bool\
    \ squaring = &a == &b;\n    std::vector<Mint> fa(n);\n    std::copy(a.begin(),\
    \ a.end(), fa.begin());\n    internal::ntt(fa, false);\n    const Mint inverse_n\
    \ = Mint(n).inv();\n    if (squaring) {\n        for (int i = 0; i < n; i++) fa[i]\
    \ *= fa[i] * inverse_n;\n    } else {\n        std::vector<Mint> fb(n);\n    \
    \    std::copy(b.begin(), b.end(), fb.begin());\n        internal::ntt(fb, false);\n\
    \        for (int i = 0; i < n; i++) fa[i] *= fb[i] * inverse_n;\n    }\n    internal::ntt(fa,\
    \ true, false);\n    fa.resize(result_size);\n    return fa;\n}\n\nnamespace internal\
    \ {\n\ntemplate <class Mint>\nstd::vector<Mint> convolution_998244353_blocked_scalar(const\
    \ std::vector<Mint>& a,\n                                                    \
    \   const std::vector<Mint>& b,\n                                            \
    \           int transform_size) {\n    assert(Mint::mod() == 998244353);\n   \
    \ assert(transform_size >= 2 && (transform_size & (transform_size - 1)) == 0);\n\
    \    assert((Mint::mod() - 1) % uint32_t(transform_size) == 0);\n\n    const int\
    \ block_size = transform_size / 2;\n    const int a_blocks = int((a.size() + block_size\
    \ - 1) / block_size);\n    const int b_blocks = int((b.size() + block_size - 1)\
    \ / block_size);\n\n    auto transform_blocks = [&](const std::vector<Mint>& values,\
    \ int block_count) {\n        std::vector<std::vector<Mint>> blocks;\n       \
    \ blocks.reserve(block_count);\n        for (int block = 0; block < block_count;\
    \ block++) {\n            const int begin = block * block_size;\n            const\
    \ int count = std::min(block_size, int(values.size()) - begin);\n            std::vector<Mint>\
    \ transformed(transform_size);\n            std::copy_n(values.begin() + begin,\
    \ count, transformed.begin());\n            ntt(transformed, false);\n       \
    \     blocks.emplace_back(std::move(transformed));\n        }\n        return\
    \ blocks;\n    };\n\n    std::vector<std::vector<Mint>> transformed_a = transform_blocks(a,\
    \ a_blocks);\n    std::vector<std::vector<Mint>> transformed_b = transform_blocks(b,\
    \ b_blocks);\n    const int result_size = int(a.size() + b.size() - 1);\n    std::vector<Mint>\
    \ result(result_size);\n    std::vector<Mint> transformed_result(transform_size);\n\
    \    for (int diagonal = 0; diagonal < a_blocks + b_blocks - 1; diagonal++) {\n\
    \        std::fill(transformed_result.begin(), transformed_result.end(), Mint(0));\n\
    \        const int first_a = std::max(0, diagonal - (b_blocks - 1));\n       \
    \ const int last_a = std::min(a_blocks - 1, diagonal);\n        for (int a_block\
    \ = first_a; a_block <= last_a; a_block++) {\n            const int b_block =\
    \ diagonal - a_block;\n            for (int i = 0; i < transform_size; i++)\n\
    \                transformed_result[i] +=\n                    transformed_a[a_block][i]\
    \ * transformed_b[b_block][i];\n        }\n        ntt(transformed_result, true);\n\
    \n        const int output_offset = diagonal * block_size;\n        const int\
    \ output_count = std::min(transform_size, result_size - output_offset);\n    \
    \    for (int i = 0; i < output_count; i++)\n            result[output_offset\
    \ + i] += transformed_result[i];\n    }\n    return result;\n}\n\n#ifdef M1UNE_FPS_HAS_X86_SIMD\n\
    \nclass AlignedUint32Buffer {\n   private:\n    uint32_t* data_;\n\n   public:\n\
    \    explicit AlignedUint32Buffer(std::size_t size)\n        : data_(static_cast<uint32_t*>(\n\
    \              ::operator new[](sizeof(uint32_t) * size, std::align_val_t(32))))\
    \ {}\n\n    AlignedUint32Buffer(const AlignedUint32Buffer&) = delete;\n    AlignedUint32Buffer&\
    \ operator=(const AlignedUint32Buffer&) = delete;\n\n    AlignedUint32Buffer(AlignedUint32Buffer&&\
    \ other) noexcept : data_(other.data_) {\n        other.data_ = nullptr;\n   \
    \ }\n\n    AlignedUint32Buffer& operator=(AlignedUint32Buffer&& other) noexcept\
    \ {\n        if (this == &other) return *this;\n        ::operator delete[](data_,\
    \ std::align_val_t(32));\n        data_ = other.data_;\n        other.data_ =\
    \ nullptr;\n        return *this;\n    }\n\n    ~AlignedUint32Buffer() {\n   \
    \     ::operator delete[](data_, std::align_val_t(32));\n    }\n\n    uint32_t*\
    \ data() {\n        return data_;\n    }\n\n    const uint32_t* data() const {\n\
    \        return data_;\n    }\n};\n\ntemplate <class Mint>\n__attribute__((target(\"\
    avx2,bmi\"), hot))\nstd::vector<Mint> convolution_998244353_blocked_simd(const\
    \ std::vector<Mint>& a,\n                                                    \
    \ const std::vector<Mint>& b,\n                                              \
    \       int transform_size) {\n    assert(Mint::mod() == 998244353);\n    assert(transform_size\
    \ >= 64 && (transform_size & (transform_size - 1)) == 0);\n    assert((Mint::mod()\
    \ - 1) % uint32_t(transform_size) == 0);\n\n    const int block_size = transform_size\
    \ / 2;\n    const int a_blocks = int((a.size() + block_size - 1) / block_size);\n\
    \    const int b_blocks = int((b.size() + block_size - 1) / block_size);\n   \
    \ static constexpr fast998_v2::FNTT32_info transform(998244353);\n    const std::size_t\
    \ vector_size = std::size_t(transform_size) / 8;\n\n    auto transform_blocks\
    \ = [&](const std::vector<Mint>& values, int block_count) {\n        std::vector<AlignedUint32Buffer>\
    \ blocks;\n        blocks.reserve(block_count);\n        for (int block = 0; block\
    \ < block_count; block++) {\n            const int begin = block * block_size;\n\
    \            const int count = std::min(block_size, int(values.size()) - begin);\n\
    \            AlignedUint32Buffer transformed(transform_size);\n            if\
    \ constexpr (std::is_same_v<Mint, math::ModInt<998244353>>) {\n              \
    \  static_assert(sizeof(Mint) == sizeof(uint32_t) &&\n                       \
    \       std::is_trivially_copyable_v<Mint>);\n                std::memcpy(transformed.data(),\
    \ values.data() + begin,\n                            sizeof(uint32_t) * count);\n\
    \            } else {\n                for (int i = 0; i < count; i++)\n     \
    \               transformed.data()[i] = values[begin + i].val();\n           \
    \ }\n            std::memset(transformed.data() + count, 0,\n                \
    \        sizeof(uint32_t) * (transform_size - count));\n            fast998_v2::vector_dif(reinterpret_cast<__m256i*>(transformed.data()),\n\
    \                                   vector_size, &transform);\n            blocks.emplace_back(std::move(transformed));\n\
    \        }\n        return blocks;\n    };\n\n    std::vector<AlignedUint32Buffer>\
    \ transformed_a = transform_blocks(a, a_blocks);\n    std::vector<AlignedUint32Buffer>\
    \ transformed_b = transform_blocks(b, b_blocks);\n    const int result_size =\
    \ int(a.size() + b.size() - 1);\n    std::vector<Mint> result(result_size);\n\
    \    AlignedUint32Buffer transformed_result(transform_size);\n    for (int diagonal\
    \ = 0; diagonal < a_blocks + b_blocks - 1; diagonal++) {\n        std::memset(transformed_result.data(),\
    \ 0, sizeof(uint32_t) * transform_size);\n        const int first_a = std::max(0,\
    \ diagonal - (b_blocks - 1));\n        const int last_a = std::min(a_blocks -\
    \ 1, diagonal);\n        for (int a_block = first_a; a_block <= last_a; a_block++)\
    \ {\n            const int b_block = diagonal - a_block;\n            fast998_v2::vector_convolution_accumulate(\n\
    \                reinterpret_cast<__m256i*>(transformed_result.data()),\n    \
    \            reinterpret_cast<const __m256i*>(transformed_a[a_block].data()),\n\
    \                reinterpret_cast<const __m256i*>(transformed_b[b_block].data()),\n\
    \                vector_size, &transform);\n        }\n        fast998_v2::vector_dit<true>(\n\
    \            reinterpret_cast<__m256i*>(transformed_result.data()), vector_size,\n\
    \            &transform);\n\n        const int output_offset = diagonal * block_size;\n\
    \        const int output_count = std::min(transform_size, result_size - output_offset);\n\
    \        for (int i = 0; i < output_count; i++) {\n            uint32_t value\
    \ = result[output_offset + i].val() + transformed_result.data()[i];\n        \
    \    if (value >= Mint::mod()) value -= Mint::mod();\n            result[output_offset\
    \ + i] = Mint::raw(value);\n        }\n    }\n    return result;\n}\n\n#endif\n\
    \ntemplate <class Mint>\nstd::vector<Mint> convolution_998244353_blocked(const\
    \ std::vector<Mint>& a,\n                                                const\
    \ std::vector<Mint>& b,\n                                                int transform_size\
    \ = 1 << 23) {\n#ifdef M1UNE_FPS_HAS_X86_SIMD\n    if (transform_size >= 64 &&\
    \ __builtin_cpu_supports(\"avx2\"))\n        return convolution_998244353_blocked_simd(a,\
    \ b, transform_size);\n#endif\n    return convolution_998244353_blocked_scalar(a,\
    \ b, transform_size);\n}\n\n}  // namespace internal\n\ntemplate <class Mint>\n\
    std::vector<Mint> convolution(const std::vector<Mint>& a, const std::vector<Mint>&\
    \ b) {\n    if (a.empty() || b.empty()) return {};\n    if (std::min(a.size(),\
    \ b.size()) <= 32) return convolution_naive(a, b);\n\n    const int result_size\
    \ = int(a.size() + b.size() - 1);\n    int n = 1;\n    while (n < result_size)\
    \ n <<= 1;\n    if constexpr (internal::has_static_modulus<Mint>::value) {\n \
    \       if constexpr (Mint::mod() == 998244353) {\n            if (n > (1 << 23))\n\
    \                return internal::convolution_998244353_blocked(a, b);\n     \
    \   }\n        if ((Mint::mod() - 1) % uint32_t(n) == 0) return convolution_ntt(a,\
    \ b);\n    }\n\n    using Mint1 = math::ModInt<167772161>;\n    using Mint2 =\
    \ math::ModInt<469762049>;\n    using Mint3 = math::ModInt<754974721>;\n    assert(n\
    \ <= (1 << 24));\n\n    [[maybe_unused]] const unsigned __int128 coefficient_bound\
    \ =\n        static_cast<unsigned __int128>(std::min(a.size(), b.size())) * (Mint::mod()\
    \ - 1) *\n        (Mint::mod() - 1);\n    [[maybe_unused]] const unsigned __int128\
    \ crt_modulus =\n        static_cast<unsigned __int128>(Mint1::mod()) * Mint2::mod()\
    \ * Mint3::mod();\n    assert(coefficient_bound < crt_modulus);\n\n    auto converted_convolution\
    \ = [&]<class OtherMint>() {\n        std::vector<OtherMint> converted_a(a.size());\n\
    \        std::vector<OtherMint> converted_b(b.size());\n        for (int i = 0;\
    \ i < int(a.size()); i++) converted_a[i] = OtherMint(a[i].val());\n        for\
    \ (int i = 0; i < int(b.size()); i++) converted_b[i] = OtherMint(b[i].val());\n\
    \        return convolution_ntt(converted_a, converted_b);\n    };\n    std::vector<Mint1>\
    \ c1 = converted_convolution.template operator()<Mint1>();\n    std::vector<Mint2>\
    \ c2 = converted_convolution.template operator()<Mint2>();\n    std::vector<Mint3>\
    \ c3 = converted_convolution.template operator()<Mint3>();\n    static const uint64_t\
    \ inverse_mod1_mod2 = Mint2(Mint1::mod()).inv().val();\n    static const uint64_t\
    \ mod1_mod3 = Mint1::mod() % Mint3::mod();\n    static const uint64_t mod1_mod2_mod3\
    \ =\n        mod1_mod3 * (Mint2::mod() % Mint3::mod()) % Mint3::mod();\n    static\
    \ const uint64_t inverse_mod1_mod2_mod3 = Mint3(uint32_t(mod1_mod2_mod3)).inv().val();\n\
    \n    const uint64_t target_mod = Mint::mod();\n    const uint64_t mod1_target\
    \ = Mint1::mod() % target_mod;\n    const uint64_t mod1_mod2_target = mod1_target\
    \ * (Mint2::mod() % target_mod) % target_mod;\n    std::vector<Mint> result(result_size);\n\
    \    for (int i = 0; i < result_size; i++) {\n        const uint64_t r1 = c1[i].val();\n\
    \        const uint64_t r2 = c2[i].val();\n        const uint64_t r3 = c3[i].val();\n\
    \        const uint64_t first =\n            (r2 + Mint2::mod() - r1 % Mint2::mod())\
    \ % Mint2::mod() * inverse_mod1_mod2 %\n            Mint2::mod();\n        const\
    \ uint64_t combined_mod3 =\n            (r1 % Mint3::mod() + mod1_mod3 * (first\
    \ % Mint3::mod())) % Mint3::mod();\n        const uint64_t second =\n        \
    \    (r3 + Mint3::mod() - combined_mod3) % Mint3::mod() * inverse_mod1_mod2_mod3\
    \ %\n            Mint3::mod();\n\n        uint64_t value = r1 % target_mod;\n\
    \        value = (value + mod1_target * (first % target_mod)) % target_mod;\n\
    \        value = (value + mod1_mod2_target * (second % target_mod)) % target_mod;\n\
    \        result[i] = Mint::raw(uint32_t(value));\n    }\n    return result;\n\
    }\n\n}  // namespace fps\n}  // namespace m1une\n\n#ifdef M1UNE_FPS_HAS_X86_SIMD\n\
    #undef M1UNE_FPS_HAS_X86_SIMD\n#endif\n\n\n#line 27 \"utilities/bigint.hpp\"\n\
    \nnamespace m1une {\nnamespace utilities {\n\nstruct BigInt {\n    static constexpr\
    \ int BASE = 1000000000;\n    static constexpr int BASE_DIGITS = 9;\n\n    std::vector<int>\
    \ a;\n    int sign;\n\n    BigInt() : sign(1) {}\n\n    BigInt(long long v) {\n\
    \        *this = v;\n    }\n\n    BigInt(const std::string& s) {\n        read(s);\n\
    \    }\n\n    BigInt& operator=(long long v) {\n        sign = 1;\n        unsigned\
    \ long long magnitude = static_cast<unsigned long long>(v);\n        if (v < 0)\
    \ {\n            sign = -1;\n            magnitude = 0 - magnitude;\n        }\n\
    \        a.clear();\n        for (; magnitude > 0; magnitude /= BASE) {\n    \
    \        a.push_back(int(magnitude % BASE));\n        }\n        return *this;\n\
    \    }\n\n    BigInt& operator=(const std::string& s) {\n        read(s);\n  \
    \      return *this;\n    }\n\n    void trim() {\n        while (!a.empty() &&\
    \ a.back() == 0) {\n            a.pop_back();\n        }\n        if (a.empty())\
    \ sign = 1;\n    }\n\n    void read(const std::string& s) {\n        sign = 1;\n\
    \        a.clear();\n        int pos = 0;\n        while (pos < (int)s.size()\
    \ && (s[pos] == '-' || s[pos] == '+')) {\n            if (s[pos] == '-') sign\
    \ = -1;\n            ++pos;\n        }\n        a.reserve((int(s.size()) - pos\
    \ + BASE_DIGITS - 1) / BASE_DIGITS);\n        for (int i = int(s.size()) - 1;\
    \ i >= pos; i -= BASE_DIGITS) {\n            int x = 0;\n            for (int\
    \ j = std::max(pos, i - BASE_DIGITS + 1); j <= i; ++j) {\n                x =\
    \ x * 10 + (s[j] - '0');\n            }\n            a.push_back(x);\n       \
    \ }\n        trim();\n    }\n\n    std::string to_string() const {\n        if\
    \ (a.empty()) return \"0\";\n        static const auto digit_quads = [] {\n  \
    \          std::array<char, 40000> digits{};\n            for (int value = 0;\
    \ value < 10000; ++value) {\n                int current = value;\n          \
    \      for (int index = 3; index >= 0; --index) {\n                    digits[4\
    \ * value + index] = char('0' + current % 10);\n                    current /=\
    \ 10;\n                }\n            }\n            return digits;\n        }();\n\
    \        char leading[BASE_DIGITS];\n        const std::to_chars_result converted\
    \ =\n            std::to_chars(leading, leading + BASE_DIGITS, a.back());\n  \
    \      assert(converted.ec == std::errc());\n        const int leading_size =\
    \ int(converted.ptr - leading);\n        std::string res((sign == -1) + leading_size\
    \ +\n                            (a.size() - 1) * BASE_DIGITS,\n             \
    \           '0');\n        int offset = 0;\n        if (sign == -1) res[offset++]\
    \ = '-';\n        std::copy(leading, converted.ptr, res.begin() + offset);\n \
    \       offset += leading_size;\n        for (int i = (int)a.size() - 2; i >=\
    \ 0; --i) {\n            const unsigned value = unsigned(a[i]);\n            const\
    \ unsigned leading_digit = value / 100000000;\n            const unsigned remaining\
    \ = value - leading_digit * 100000000;\n            const unsigned middle = remaining\
    \ / 10000;\n            const unsigned trailing = remaining - middle * 10000;\n\
    \            res[offset] = char('0' + leading_digit);\n            std::memcpy(res.data()\
    \ + offset + 1, digit_quads.data() + 4 * middle, 4);\n            std::memcpy(res.data()\
    \ + offset + 5, digit_quads.data() + 4 * trailing, 4);\n            offset +=\
    \ BASE_DIGITS;\n        }\n        return res;\n    }\n\n    bool is_zero() const\
    \ {\n        return a.empty() || (a.size() == 1 && a[0] == 0);\n    }\n\n    BigInt\
    \ operator-() const {\n        BigInt res = *this;\n        if (!is_zero()) res.sign\
    \ = -sign;\n        return res;\n    }\n\n    BigInt abs() const {\n        BigInt\
    \ res = *this;\n        res.sign = 1;\n        return res;\n    }\n\n    friend\
    \ bool operator<(const BigInt& x, const BigInt& y) {\n        if (x.sign != y.sign)\
    \ return x.sign < y.sign;\n        if (x.a.size() != y.a.size()) {\n         \
    \   return (x.sign == 1) ? (x.a.size() < y.a.size()) : (x.a.size() > y.a.size());\n\
    \        }\n        for (int i = (int)x.a.size() - 1; i >= 0; --i) {\n       \
    \     if (x.a[i] != y.a[i]) {\n                return (x.sign == 1) ? (x.a[i]\
    \ < y.a[i]) : (x.a[i] > y.a[i]);\n            }\n        }\n        return false;\n\
    \    }\n\n    friend bool operator>(const BigInt& x, const BigInt& y) {\n    \
    \    return y < x;\n    }\n    friend bool operator<=(const BigInt& x, const BigInt&\
    \ y) {\n        return !(y < x);\n    }\n    friend bool operator>=(const BigInt&\
    \ x, const BigInt& y) {\n        return !(x < y);\n    }\n    friend bool operator==(const\
    \ BigInt& x, const BigInt& y) {\n        return x.sign == y.sign && x.a == y.a;\n\
    \    }\n    friend bool operator!=(const BigInt& x, const BigInt& y) {\n     \
    \   return !(x == y);\n    }\n\n    BigInt& operator+=(const BigInt& other) {\n\
    \        if (other.is_zero()) return *this;\n        if (is_zero()) return *this\
    \ = other;\n        if (sign != other.sign) {\n            const int comparison\
    \ = magnitude_compare(a, other.a);\n            if (comparison == 0) {\n     \
    \           a.clear();\n                sign = 1;\n            } else if (comparison\
    \ > 0) {\n                subtract_magnitude_inplace(a, other.a);\n          \
    \  } else {\n                std::vector<int> result = other.a;\n            \
    \    subtract_magnitude_inplace(result, a);\n                a = std::move(result);\n\
    \                sign = other.sign;\n            }\n            return *this;\n\
    \        }\n        add_magnitude_inplace(a, other.a);\n        return *this;\n\
    \    }\n\n    BigInt& operator-=(const BigInt& other) {\n        if (other.is_zero())\
    \ return *this;\n        if (is_zero()) return *this = -other;\n        if (sign\
    \ != other.sign) {\n            add_magnitude_inplace(a, other.a);\n         \
    \   return *this;\n        }\n        const int comparison = magnitude_compare(a,\
    \ other.a);\n        if (comparison == 0) {\n            a.clear();\n        \
    \    sign = 1;\n        } else if (comparison > 0) {\n            subtract_magnitude_inplace(a,\
    \ other.a);\n        } else {\n            std::vector<int> result = other.a;\n\
    \            subtract_magnitude_inplace(result, a);\n            a = std::move(result);\n\
    \            sign = -sign;\n        }\n        return *this;\n    }\n\n    BigInt&\
    \ operator*=(int v) {\n        if (v == 0 || is_zero()) return *this = 0;\n  \
    \      long long multiplier = v;\n        if (multiplier < 0) {\n            sign\
    \ = -sign;\n            multiplier = -multiplier;\n        }\n        a.reserve(a.size()\
    \ + 2);\n        long long carry = 0;\n        for (int i = 0; i < (int)a.size()\
    \ || carry; ++i) {\n            if (i == (int)a.size()) a.push_back(0);\n    \
    \        const long long cur = a[i] * multiplier + carry;\n            carry =\
    \ cur / BASE;\n            a[i] = (int)(cur % BASE);\n        }\n        trim();\n\
    \        return *this;\n    }\n\n   private:\n    static constexpr int MULTIPLICATION_THRESHOLD\
    \ = 128;\n    static constexpr int SQUARE_THRESHOLD = 224;\n    static constexpr\
    \ int DIVISION_THRESHOLD = 64;\n    static constexpr int FFT_SPLIT = 1 << 15;\n\
    \n    struct FftComplex {\n        double real;\n        double imaginary;\n\n\
    \        FftComplex operator+(const FftComplex& other) const {\n            return\
    \ {real + other.real, imaginary + other.imaginary};\n        }\n\n        FftComplex\
    \ operator-(const FftComplex& other) const {\n            return {real - other.real,\
    \ imaginary - other.imaginary};\n        }\n\n        FftComplex operator*(const\
    \ FftComplex& other) const {\n            return {real * other.real - imaginary\
    \ * other.imaginary,\n                    real * other.imaginary + imaginary *\
    \ other.real};\n        }\n\n        FftComplex operator*(double scalar) const\
    \ {\n            return {real * scalar, imaginary * scalar};\n        }\n\n  \
    \      FftComplex conjugate() const {\n            return {real, -imaginary};\n\
    \        }\n    };\n\n    struct FftProducts {\n        FftComplex diagonal;\n\
    \        FftComplex cross;\n    };\n\n    static const std::vector<FftComplex>&\
    \ fft_roots(int size) {\n        static std::vector<FftComplex> roots(2, FftComplex{1,\
    \ 0});\n        if (int(roots.size()) < size) {\n            int length = int(roots.size());\n\
    \            roots.resize(size);\n            while (length < size) {\n      \
    \          const long double angle = std::numbers::pi_v<long double> / length;\n\
    \                const long double step_real = std::cos(angle);\n            \
    \    const long double step_imaginary = std::sin(angle);\n                for\
    \ (int i = length; i < 2 * length; ++i) {\n                    roots[i] = roots[i\
    \ / 2];\n                    if (i & 1) {\n                        const long\
    \ double real = roots[i].real;\n                        const long double imaginary\
    \ = roots[i].imaginary;\n                        roots[i] = {\n              \
    \              double(real * step_real - imaginary * step_imaginary),\n      \
    \                      double(real * step_imaginary + imaginary * step_real)};\n\
    \                    }\n                }\n                length *= 2;\n    \
    \        }\n        }\n        return roots;\n    }\n\n#ifdef M1UNE_BIGINT_HAS_X86_SIMD\n\
    \    __attribute__((target(\"avx2,fma\"), always_inline)) static inline __m256d\n\
    \    multiply_complex(__m256d value, __m256d root) {\n        const __m256d real\
    \ = _mm256_movedup_pd(value);\n        const __m256d imaginary = _mm256_permute_pd(value,\
    \ 0xf);\n        const __m256d swapped_root = _mm256_permute_pd(root, 0x5);\n\
    \        return _mm256_fmaddsub_pd(real, root,\n                             \
    \     _mm256_mul_pd(imaginary, swapped_root));\n    }\n\n    __attribute__((target(\"\
    avx2,fma\"), hot)) static void fft_simd(\n        FftComplex* values, int size)\
    \ {\n        const std::vector<FftComplex>& roots = fft_roots(size);\n       \
    \ for (int length = size / 2; length > 0; length /= 2) {\n            for (int\
    \ offset = 0; offset < size; offset += 2 * length) {\n                int i =\
    \ 0;\n                for (; i + 1 < length; i += 2) {\n                    const\
    \ __m256d even = _mm256_loadu_pd(reinterpret_cast<const double*>(\n          \
    \              values + offset + i));\n                    const __m256d odd =\
    \ _mm256_loadu_pd(reinterpret_cast<const double*>(\n                        values\
    \ + offset + i + length));\n                    const __m256d root = _mm256_loadu_pd(reinterpret_cast<const\
    \ double*>(\n                        roots.data() + length + i));\n          \
    \          _mm256_storeu_pd(reinterpret_cast<double*>(values + offset + i),\n\
    \                                     _mm256_add_pd(even, odd));\n           \
    \         _mm256_storeu_pd(\n                        reinterpret_cast<double*>(values\
    \ + offset + i + length),\n                        multiply_complex(_mm256_sub_pd(even,\
    \ odd), root));\n                }\n                for (; i < length; ++i) {\n\
    \                    const FftComplex even = values[offset + i];\n           \
    \         const FftComplex odd = values[offset + i + length];\n              \
    \      values[offset + i] = even + odd;\n                    values[offset + i\
    \ + length] =\n                        (even - odd) * roots[length + i];\n   \
    \             }\n            }\n        }\n    }\n\n    __attribute__((target(\"\
    avx2,fma\"), hot)) static void inverse_fft_simd(\n        FftComplex* values,\
    \ int size) {\n        const std::vector<FftComplex>& roots = fft_roots(size);\n\
    \        const __m256d conjugate_mask = _mm256_setr_pd(0.0, -0.0, 0.0, -0.0);\n\
    \        for (int length = 1; length < size; length *= 2) {\n            for (int\
    \ offset = 0; offset < size; offset += 2 * length) {\n                int i =\
    \ 0;\n                for (; i + 1 < length; i += 2) {\n                    const\
    \ __m256d even = _mm256_loadu_pd(reinterpret_cast<const double*>(\n          \
    \              values + offset + i));\n                    const __m256d value\
    \ = _mm256_loadu_pd(reinterpret_cast<const double*>(\n                       \
    \ values + offset + i + length));\n                    __m256d root = _mm256_loadu_pd(reinterpret_cast<const\
    \ double*>(\n                        roots.data() + length + i));\n          \
    \          root = _mm256_xor_pd(root, conjugate_mask);\n                    const\
    \ __m256d odd = multiply_complex(value, root);\n                    _mm256_storeu_pd(reinterpret_cast<double*>(values\
    \ + offset + i),\n                                     _mm256_add_pd(even, odd));\n\
    \                    _mm256_storeu_pd(\n                        reinterpret_cast<double*>(values\
    \ + offset + i + length),\n                        _mm256_sub_pd(even, odd));\n\
    \                }\n                for (; i < length; ++i) {\n              \
    \      const FftComplex even = values[offset + i];\n                    const\
    \ FftComplex value = values[offset + i + length];\n                    const FftComplex\
    \ root = roots[length + i];\n                    const FftComplex odd = {\n  \
    \                      value.real * root.real + value.imaginary * root.imaginary,\n\
    \                        value.imaginary * root.real - value.real * root.imaginary};\n\
    \                    values[offset + i] = even + odd;\n                    values[offset\
    \ + i + length] = even - odd;\n                }\n            }\n        }\n \
    \       const __m256d inverse_size = _mm256_set1_pd(1.0 / double(size));\n   \
    \     int i = 0;\n        for (; i + 1 < size; i += 2) {\n            const __m256d\
    \ value = _mm256_loadu_pd(\n                reinterpret_cast<const double*>(values\
    \ + i));\n            _mm256_storeu_pd(reinterpret_cast<double*>(values + i),\n\
    \                             _mm256_mul_pd(value, inverse_size));\n        }\n\
    \        for (; i < size; ++i) {\n            values[i].real /= size;\n      \
    \      values[i].imaginary /= size;\n        }\n    }\n#endif\n\n    static void\
    \ fft(FftComplex* values, int size) {\n        assert(size > 0 && (size & (size\
    \ - 1)) == 0);\n#ifdef M1UNE_BIGINT_HAS_X86_SIMD\n        fft_simd(values, size);\n\
    \        return;\n#endif\n        const std::vector<FftComplex>& roots = fft_roots(size);\n\
    \n        // Decimation in frequency leaves the spectrum bit-reversed. The inverse\n\
    \        // transform consumes that order directly, avoiding permutation passes.\n\
    \        for (int length = size / 2; length > 0; length /= 2) {\n            for\
    \ (int offset = 0; offset < size; offset += 2 * length) {\n                for\
    \ (int i = 0; i < length; ++i) {\n                    const FftComplex even =\
    \ values[offset + i];\n                    const FftComplex odd = values[offset\
    \ + i + length];\n                    values[offset + i] = even + odd;\n     \
    \               values[offset + i + length] =\n                        (even -\
    \ odd) * roots[length + i];\n                }\n            }\n        }\n   \
    \ }\n\n    static void inverse_fft(FftComplex* values, int size) {\n        assert(size\
    \ > 0 && (size & (size - 1)) == 0);\n#ifdef M1UNE_BIGINT_HAS_X86_SIMD\n      \
    \  inverse_fft_simd(values, size);\n        return;\n#endif\n        const std::vector<FftComplex>&\
    \ roots = fft_roots(size);\n\n        for (int length = 1; length < size; length\
    \ *= 2) {\n            for (int offset = 0; offset < size; offset += 2 * length)\
    \ {\n                for (int i = 0; i < length; ++i) {\n                    const\
    \ FftComplex even = values[offset + i];\n                    const FftComplex\
    \ value = values[offset + i + length];\n                    const FftComplex root\
    \ = roots[length + i];\n                    const FftComplex odd = {\n       \
    \                 value.real * root.real + value.imaginary * root.imaginary,\n\
    \                        value.imaginary * root.real - value.real * root.imaginary};\n\
    \                    values[offset + i] = even + odd;\n                    values[offset\
    \ + i + length] = even - odd;\n                }\n            }\n        }\n \
    \       const double inverse_size = 1.0 / double(size);\n        for (int i =\
    \ 0; i < size; ++i) {\n            values[i].real *= inverse_size;\n         \
    \   values[i].imaginary *= inverse_size;\n        }\n    }\n\n    static FftComplex\
    \ fft_low(const FftComplex& value,\n                              const FftComplex&\
    \ reflected) {\n        return (value + reflected) * 0.5;\n    }\n\n    static\
    \ FftComplex fft_high(const FftComplex& value,\n                             \
    \  const FftComplex& reflected) {\n        const FftComplex difference = value\
    \ - reflected;\n        return {difference.imaginary * 0.5, -difference.real *\
    \ 0.5};\n    }\n\n    static void inverse_real_fft(FftComplex* values, int size)\
    \ {\n        assert(size >= 2 && (size & (size - 1)) == 0);\n        const int\
    \ half_size = size / 2;\n        const std::vector<FftComplex>& roots = fft_roots(size);\n\
    \        static std::vector<FftComplex> bit_reversed_roots;\n        static int\
    \ cached_size = 0;\n        if (cached_size != size) {\n            bit_reversed_roots.resize(half_size);\n\
    \            std::vector<int> reversed(half_size);\n            const int shift\
    \ = std::countr_zero(unsigned(half_size));\n            for (int i = 1; i < half_size;\
    \ ++i) {\n                reversed[i] =\n                    (reversed[i / 2]\
    \ >> 1) | ((i & 1) << (shift - 1));\n            }\n            for (int i = 0;\
    \ i < half_size; ++i) {\n                bit_reversed_roots[i] = roots[half_size\
    \ + reversed[i]];\n            }\n            cached_size = size;\n        }\n\
    \n        for (int i = 0; i < half_size; ++i) {\n            const FftComplex\
    \ first = values[2 * i];\n            const FftComplex second = values[2 * i +\
    \ 1];\n            const FftComplex even = (first + second) * 0.5;\n         \
    \   const FftComplex odd =\n                ((first - second) * 0.5) * bit_reversed_roots[i].conjugate();\n\
    \            values[i] = {even.real - odd.imaginary,\n                       \
    \  even.imaginary + odd.real};\n        }\n        inverse_fft(values, half_size);\n\
    \    }\n\n    static void trim_magnitude(std::vector<int>& value) {\n        while\
    \ (!value.empty() && value.back() == 0) value.pop_back();\n    }\n\n    static\
    \ bool magnitude_less(const std::vector<int>& lhs, const std::vector<int>& rhs)\
    \ {\n        return magnitude_compare(lhs, rhs) < 0;\n    }\n\n    static int\
    \ magnitude_compare(const std::vector<int>& lhs,\n                           \
    \      const std::vector<int>& rhs) {\n        if (lhs.size() != rhs.size()) return\
    \ lhs.size() < rhs.size() ? -1 : 1;\n        for (int i = int(lhs.size()) - 1;\
    \ i >= 0; --i) {\n            if (lhs[i] != rhs[i]) return lhs[i] < rhs[i] ? -1\
    \ : 1;\n        }\n        return 0;\n    }\n\n    static void add_magnitude_inplace(std::vector<int>&\
    \ lhs,\n                                      const std::vector<int>& rhs) {\n\
    \        const int lhs_size = int(lhs.size());\n        const int rhs_size = int(rhs.size());\n\
    \        const int size = std::max(lhs_size, rhs_size);\n        if (lhs_size\
    \ < rhs_size) lhs.resize(rhs_size);\n        int carry = 0;\n        int i = 0;\n\
    \        for (; i < rhs_size; ++i) {\n            const long long current = (long\
    \ long)lhs[i] + rhs[i] + carry;\n            lhs[i] = int(current >= BASE ? current\
    \ - BASE : current);\n            carry = current >= BASE;\n        }\n      \
    \  while (i < size && carry) {\n            ++lhs[i];\n            carry = lhs[i]\
    \ == BASE;\n            if (carry) lhs[i] = 0;\n            ++i;\n        }\n\
    \        if (carry) lhs.push_back(1);\n    }\n\n    static void subtract_magnitude_inplace(std::vector<int>&\
    \ lhs,\n                                           const std::vector<int>& rhs)\
    \ {\n        assert(!magnitude_less(lhs, rhs));\n        int borrow = 0;\n   \
    \     for (int i = 0; i < int(rhs.size()) || borrow; ++i) {\n            int current\
    \ = lhs[i] - borrow - (i < int(rhs.size()) ? rhs[i] : 0);\n            borrow\
    \ = current < 0;\n            if (borrow) current += BASE;\n            lhs[i]\
    \ = current;\n        }\n        assert(borrow == 0);\n        trim_magnitude(lhs);\n\
    \    }\n\n    static bool magnitude_less_equal(const std::vector<int>& lhs,\n\
    \                                     const std::vector<int>& rhs) {\n       \
    \ return !magnitude_less(rhs, lhs);\n    }\n\n    static std::vector<int> add_magnitude(const\
    \ std::vector<int>& lhs,\n                                          const std::vector<int>&\
    \ rhs) {\n        std::vector<int> result(std::max(lhs.size(), rhs.size()) + 1);\n\
    \        for (int i = 0; i < int(result.size()) - 1; ++i) {\n            if (i\
    \ < int(lhs.size())) result[i] += lhs[i];\n            if (i < int(rhs.size()))\
    \ result[i] += rhs[i];\n            if (result[i] >= BASE) {\n               \
    \ result[i] -= BASE;\n                result[i + 1]++;\n            }\n      \
    \  }\n        trim_magnitude(result);\n        return result;\n    }\n\n    static\
    \ std::vector<int> subtract_magnitude(const std::vector<int>& lhs,\n         \
    \                                      const std::vector<int>& rhs) {\n      \
    \  assert(!magnitude_less(lhs, rhs));\n        std::vector<int> result = lhs;\n\
    \        int borrow = 0;\n        for (int i = 0; i < int(result.size()); ++i)\
    \ {\n            const long long current =\n                (long long)result[i]\
    \ - borrow - (i < int(rhs.size()) ? rhs[i] : 0);\n            if (current < 0)\
    \ {\n                result[i] = int(current + BASE);\n                borrow\
    \ = 1;\n            } else {\n                result[i] = int(current);\n    \
    \            borrow = 0;\n            }\n        }\n        assert(borrow == 0);\n\
    \        trim_magnitude(result);\n        return result;\n    }\n\n    static\
    \ std::vector<int> multiply_naive(const std::vector<int>& lhs,\n             \
    \                              const std::vector<int>& rhs) {\n        if (lhs.empty()\
    \ || rhs.empty()) return std::vector<int>();\n        std::vector<long long> product(lhs.size()\
    \ + rhs.size());\n        constexpr long long REDUCTION = 4LL * BASE * BASE;\n\
    \        for (int i = 0; i < int(lhs.size()); ++i) {\n            for (int j =\
    \ 0; j < int(rhs.size()); ++j) {\n                product[i + j] += (long long)lhs[i]\
    \ * rhs[j];\n                if (product[i + j] >= REDUCTION) {\n            \
    \        product[i + j] -= REDUCTION;\n                    product[i + j + 1]\
    \ += 4LL * BASE;\n                }\n            }\n        }\n\n        std::vector<int>\
    \ result;\n        result.reserve(product.size() + 1);\n        long long carry\
    \ = 0;\n        for (int i = 0; i < int(product.size()) || carry > 0; ++i) {\n\
    \            if (i < int(product.size())) carry += product[i];\n            result.push_back(int(carry\
    \ % BASE));\n            carry /= BASE;\n        }\n        trim_magnitude(result);\n\
    \        return result;\n    }\n\n    static std::vector<int> square_naive(const\
    \ std::vector<int>& value) {\n        if (value.empty()) return std::vector<int>();\n\
    \        std::vector<long long> product(2 * value.size());\n        constexpr\
    \ long long REDUCTION = 4LL * BASE * BASE;\n        for (int i = 0; i < int(value.size());\
    \ ++i) {\n            product[2 * i] += (long long)value[i] * value[i];\n    \
    \        if (product[2 * i] >= REDUCTION) {\n                product[2 * i] -=\
    \ REDUCTION;\n                product[2 * i + 1] += 4LL * BASE;\n            }\n\
    \            for (int j = i + 1; j < int(value.size()); ++j) {\n             \
    \   product[i + j] += 2LL * value[i] * value[j];\n                if (product[i\
    \ + j] >= REDUCTION) {\n                    product[i + j] -= REDUCTION;\n   \
    \                 product[i + j + 1] += 4LL * BASE;\n                }\n     \
    \       }\n        }\n\n        std::vector<int> result;\n        result.reserve(product.size()\
    \ + 1);\n        long long carry = 0;\n        for (int i = 0; i < int(product.size())\
    \ || carry > 0; ++i) {\n            if (i < int(product.size())) carry += product[i];\n\
    \            result.push_back(int(carry % BASE));\n            carry /= BASE;\n\
    \        }\n        trim_magnitude(result);\n        return result;\n    }\n\n\
    \    static std::vector<int> multiply_by_limb(const std::vector<int>& value,\n\
    \                                             int multiplier) {\n        assert(0\
    \ <= multiplier && multiplier < BASE);\n        if (value.empty() || multiplier\
    \ == 0) return std::vector<int>();\n        std::vector<int> result;\n       \
    \ result.reserve(value.size() + 1);\n        uint64_t carry = 0;\n        for\
    \ (int limb : value) {\n            const uint64_t current = uint64_t(limb) *\
    \ multiplier + carry;\n            result.push_back(int(current % BASE));\n  \
    \          carry = current / BASE;\n        }\n        if (carry) result.push_back(int(carry));\n\
    \        return result;\n    }\n\n    static std::vector<int> multiply_ntt(const\
    \ std::vector<int>& lhs,\n                                         const std::vector<int>&\
    \ rhs) {\n        using Mint1 = math::ModInt<998244353>;\n        using Mint2\
    \ = math::ModInt<754974721>;\n        using Mint3 = math::ModInt<469762049>;\n\
    \n        const int result_size = int(lhs.size() + rhs.size() - 1);\n        assert(result_size\
    \ <= (1 << 24));\n\n        auto convolve = [&]<class Mint>() {\n            std::vector<Mint>\
    \ x(lhs.begin(), lhs.end());\n            if (&lhs == &rhs) return fps::convolution(x,\
    \ x);\n            std::vector<Mint> y(rhs.begin(), rhs.end());\n            return\
    \ fps::convolution(x, y);\n        };\n        const std::vector<Mint1> residues1\
    \ = convolve.template operator()<Mint1>();\n        const std::vector<Mint2> residues2\
    \ = convolve.template operator()<Mint2>();\n        const std::vector<Mint3> residues3\
    \ = convolve.template operator()<Mint3>();\n\n        constexpr uint64_t MOD1\
    \ = Mint1::mod();\n        constexpr uint64_t MOD2 = Mint2::mod();\n        constexpr\
    \ uint64_t MOD3 = Mint3::mod();\n        constexpr uint64_t MOD12 = MOD1 * MOD2;\n\
    \        const static uint64_t inverse_mod1_mod2 = Mint2(MOD1).inv().val();\n\
    \        const static uint64_t inverse_mod12_mod3 = Mint3(MOD12 % MOD3).inv().val();\n\
    \        [[maybe_unused]] const unsigned __int128 coefficient_bound =\n      \
    \      static_cast<unsigned __int128>(std::min(lhs.size(), rhs.size())) *\n  \
    \          (BASE - 1) * (BASE - 1);\n        [[maybe_unused]] constexpr unsigned\
    \ __int128 CRT_MODULUS =\n            static_cast<unsigned __int128>(MOD12) *\
    \ MOD3;\n        assert(coefficient_bound < CRT_MODULUS);\n\n        std::vector<int>\
    \ result;\n        result.reserve(result_size + 2);\n        unsigned __int128\
    \ carry = 0;\n        for (int i = 0; i < result_size || carry > 0; ++i) {\n \
    \           if (i < result_size) {\n                const uint64_t first = residues1[i].val();\n\
    \                const uint64_t second = residues2[i].val();\n               \
    \ const uint64_t third = residues3[i].val();\n                const uint64_t difference12\
    \ =\n                    (second + MOD2 - first % MOD2) % MOD2;\n            \
    \    const uint64_t quotient12 =\n                    difference12 * inverse_mod1_mod2\
    \ % MOD2;\n                const uint64_t combined12 = first + MOD1 * quotient12;\n\
    \                const uint64_t difference3 =\n                    (third + MOD3\
    \ - combined12 % MOD3) % MOD3;\n                const uint64_t quotient3 =\n \
    \                   difference3 * inverse_mod12_mod3 % MOD3;\n               \
    \ carry += combined12 +\n                         static_cast<unsigned __int128>(MOD12)\
    \ * quotient3;\n            }\n            result.push_back(int(carry % BASE));\n\
    \            carry /= BASE;\n        }\n        trim_magnitude(result);\n    \
    \    return result;\n    }\n\n    struct ProductFingerprint {\n        uint32_t\
    \ mod31;\n        uint32_t mod29;\n    };\n\n    template <int bits>\n    static\
    \ uint32_t mersenne_reduce(uint64_t value) {\n        constexpr uint64_t MODULUS\
    \ = (uint64_t(1) << bits) - 1;\n        value = (value & MODULUS) + (value >>\
    \ bits);\n        value = (value & MODULUS) + (value >> bits);\n        if (value\
    \ >= MODULUS) value -= MODULUS;\n        return uint32_t(value);\n    }\n\n  \
    \  static ProductFingerprint magnitude_fingerprint(const std::vector<int>& value)\
    \ {\n        ProductFingerprint result{0, 0};\n        for (int i = int(value.size())\
    \ - 1; i >= 0; --i) {\n            result.mod31 = mersenne_reduce<31>(uint64_t(result.mod31)\
    \ * BASE + value[i]);\n            result.mod29 = mersenne_reduce<29>(uint64_t(result.mod29)\
    \ * BASE + value[i]);\n        }\n        return result;\n    }\n\n    static\
    \ bool product_matches(const std::vector<int>& lhs, const std::vector<int>& rhs,\n\
    \                                const std::vector<int>& product) {\n        const\
    \ ProductFingerprint lhs_value = magnitude_fingerprint(lhs);\n        const ProductFingerprint\
    \ rhs_value = magnitude_fingerprint(rhs);\n        const ProductFingerprint actual\
    \ = magnitude_fingerprint(product);\n        return actual.mod31 ==\n        \
    \           mersenne_reduce<31>(uint64_t(lhs_value.mod31) * rhs_value.mod31) &&\n\
    \               actual.mod29 ==\n                   mersenne_reduce<29>(uint64_t(lhs_value.mod29)\
    \ * rhs_value.mod29);\n    }\n\n    static std::vector<int> multiply_fft(const\
    \ std::vector<int>& lhs,\n                                         const std::vector<int>&\
    \ rhs) {\n        const int result_size = int(lhs.size() + rhs.size() - 1);\n\
    \        const int transform_size = int(std::bit_ceil(unsigned(result_size)));\n\
    \        const unsigned __int128 coefficient_bound =\n            static_cast<unsigned\
    \ __int128>(std::min(lhs.size(), rhs.size())) *\n            2 * (FFT_SPLIT -\
    \ 1) * ((BASE - 1) / FFT_SPLIT);\n        if (transform_size > (1 << 20) || coefficient_bound\
    \ >= (uint64_t(1) << 50)) {\n            return multiply_ntt(lhs, rhs);\n    \
    \    }\n\n        std::unique_ptr<FftComplex[]> transformed_lhs(\n           \
    \ new FftComplex[transform_size]);\n        for (int i = 0; i < int(lhs.size());\
    \ ++i) {\n            transformed_lhs[i] = {double(lhs[i] % FFT_SPLIT),\n    \
    \                              double(lhs[i] / FFT_SPLIT)};\n        }\n     \
    \   std::fill(transformed_lhs.get() + lhs.size(),\n                  transformed_lhs.get()\
    \ + transform_size, FftComplex{0, 0});\n        fft(transformed_lhs.get(), transform_size);\n\
    \n        const bool squaring = &lhs == &rhs;\n        std::unique_ptr<FftComplex[]>\
    \ transformed_rhs(\n            new FftComplex[transform_size]);\n        if (!squaring)\
    \ {\n            for (int i = 0; i < int(rhs.size()); ++i) {\n               \
    \ transformed_rhs[i] = {double(rhs[i] % FFT_SPLIT),\n                        \
    \              double(rhs[i] / FFT_SPLIT)};\n            }\n            std::fill(transformed_rhs.get()\
    \ + rhs.size(),\n                      transformed_rhs.get() + transform_size,\
    \ FftComplex{0, 0});\n            fft(transformed_rhs.get(), transform_size);\n\
    \        }\n\n        static std::vector<int> reflected_indices;\n        if (int(reflected_indices.size())\
    \ < transform_size) {\n            const int previous_size = int(reflected_indices.size());\n\
    \            reflected_indices.resize(transform_size);\n            for (int i\
    \ = std::max(1, previous_size); i < transform_size; ++i) {\n                //\
    \ Negating a frequency complements the bits below the highest\n              \
    \  // set bit of its bit-reversed index.\n                reflected_indices[i]\
    \ =\n                    i ^ int(std::bit_floor(unsigned(i)) - 1);\n         \
    \   }\n        }\n        auto calculate_products = [&](int index) {\n       \
    \     const int opposite = reflected_indices[index];\n            const FftComplex\
    \ lhs_reflected =\n                transformed_lhs[opposite].conjugate();\n  \
    \          const FftComplex lhs_low =\n                fft_low(transformed_lhs[index],\
    \ lhs_reflected);\n            const FftComplex lhs_high =\n                fft_high(transformed_lhs[index],\
    \ lhs_reflected);\n\n            FftComplex rhs_low = lhs_low;\n            FftComplex\
    \ rhs_high = lhs_high;\n            if (!squaring) {\n                const FftComplex\
    \ rhs_reflected =\n                    transformed_rhs[opposite].conjugate();\n\
    \                rhs_low = fft_low(transformed_rhs[index], rhs_reflected);\n \
    \               rhs_high = fft_high(transformed_rhs[index], rhs_reflected);\n\
    \            }\n\n            const FftComplex low_product = lhs_low * rhs_low;\n\
    \            const FftComplex high_product = lhs_high * rhs_high;\n          \
    \  const FftComplex diagonal =\n                low_product + FftComplex{-high_product.imaginary,\n\
    \                                         high_product.real};\n            const\
    \ FftComplex cross =\n                lhs_low * rhs_high + lhs_high * rhs_low;\n\
    \            return FftProducts{diagonal, cross};\n        };\n\n        for (int\
    \ i = 0; i < transform_size; ++i) {\n            const int opposite = reflected_indices[i];\n\
    \            if (i > opposite) continue;\n            const FftProducts products\
    \ = calculate_products(i);\n            FftProducts opposite_products = products;\n\
    \            if (i != opposite) opposite_products = calculate_products(opposite);\n\
    \n            transformed_lhs[i] = products.diagonal;\n            transformed_lhs[opposite]\
    \ = opposite_products.diagonal;\n            transformed_rhs[i] = products.cross;\n\
    \            transformed_rhs[opposite] = opposite_products.cross;\n        }\n\
    \        inverse_fft(transformed_lhs.get(), transform_size);\n        inverse_real_fft(transformed_rhs.get(),\
    \ transform_size);\n\n        std::vector<int> result;\n        result.reserve(result_size\
    \ + 2);\n        unsigned __int128 carry = 0;\n        for (int i = 0; i < result_size\
    \ || carry > 0; ++i) {\n            if (i < result_size) {\n                const\
    \ long long low = std::llround(transformed_lhs[i].real);\n                const\
    \ long long high = std::llround(transformed_lhs[i].imaginary);\n             \
    \   const FftComplex packed_cross = transformed_rhs[i / 2];\n                const\
    \ long long cross = std::llround(\n                    (i & 1) ? packed_cross.imaginary\
    \ : packed_cross.real);\n                if (low < 0 || high < 0 || cross < 0)\
    \ return multiply_ntt(lhs, rhs);\n                carry += low + static_cast<unsigned\
    \ __int128>(cross) * FFT_SPLIT +\n                         static_cast<unsigned\
    \ __int128>(high) * FFT_SPLIT * FFT_SPLIT;\n            }\n            result.push_back(int(carry\
    \ % BASE));\n            carry /= BASE;\n        }\n        trim_magnitude(result);\n\
    \        if (result.empty() || !product_matches(lhs, rhs, result)) {\n       \
    \     return multiply_ntt(lhs, rhs);\n        }\n        return result;\n    }\n\
    \n    static std::vector<int> multiply_magnitude(const std::vector<int>& lhs,\n\
    \                                               const std::vector<int>& rhs) {\n\
    \        if (lhs.empty() || rhs.empty()) return std::vector<int>();\n        if\
    \ (lhs.size() == 1) return multiply_by_limb(rhs, lhs[0]);\n        if (rhs.size()\
    \ == 1) return multiply_by_limb(lhs, rhs[0]);\n        if (&lhs == &rhs && lhs.size()\
    \ <= SQUARE_THRESHOLD) {\n            return square_naive(lhs);\n        }\n \
    \       if (std::min(lhs.size(), rhs.size()) <= MULTIPLICATION_THRESHOLD) {\n\
    \            return multiply_naive(lhs, rhs);\n        }\n        return multiply_fft(lhs,\
    \ rhs);\n    }\n\n    static std::pair<std::vector<int>, std::vector<int>> divide_by_limb(\n\
    \        const std::vector<int>& dividend, int divisor) {\n        assert(0 <\
    \ divisor && divisor < BASE);\n        if (divisor == 1) {\n            return\
    \ std::make_pair(dividend, std::vector<int>());\n        }\n        std::vector<int>\
    \ quotient(dividend.size());\n        long long remainder = 0;\n        for (int\
    \ i = int(dividend.size()) - 1; i >= 0; --i) {\n            const long long current\
    \ = remainder * BASE + dividend[i];\n            quotient[i] = int(current / divisor);\n\
    \            remainder = current % divisor;\n        }\n        trim_magnitude(quotient);\n\
    \        std::vector<int> remainder_digits;\n        if (remainder != 0) remainder_digits.push_back(int(remainder));\n\
    \        return std::make_pair(std::move(quotient), std::move(remainder_digits));\n\
    \    }\n\n    static std::pair<std::vector<int>, std::vector<int>> divide_classical(\n\
    \        const std::vector<int>& dividend, const std::vector<int>& divisor) {\n\
    \        assert(!divisor.empty());\n        if (divisor.size() == 1) return divide_by_limb(dividend,\
    \ divisor[0]);\n        if (magnitude_less(dividend, divisor)) {\n           \
    \ return std::make_pair(std::vector<int>(), dividend);\n        }\n\n        const\
    \ int normalization = BASE / (divisor.back() + 1);\n        std::vector<int> normalized_divisor(divisor.size());\n\
    \        uint64_t carry = 0;\n        for (int i = 0; i < int(divisor.size());\
    \ ++i) {\n            const uint64_t current = uint64_t(divisor[i]) * normalization\
    \ + carry;\n            normalized_divisor[i] = int(current % BASE);\n       \
    \     carry = current / BASE;\n        }\n        assert(carry == 0);\n\n    \
    \    std::vector<int> normalized_dividend(dividend.size() + 1);\n        carry\
    \ = 0;\n        for (int i = 0; i < int(dividend.size()); ++i) {\n           \
    \ const uint64_t current = uint64_t(dividend[i]) * normalization + carry;\n  \
    \          normalized_dividend[i] = int(current % BASE);\n            carry =\
    \ current / BASE;\n        }\n        normalized_dividend[dividend.size()] = int(carry);\n\
    \n        const int divisor_size = int(normalized_divisor.size());\n        const\
    \ int quotient_size = int(dividend.size()) - divisor_size + 1;\n        const\
    \ uint64_t leading_divisor = normalized_divisor.back();\n        const uint64_t\
    \ second_divisor = normalized_divisor[divisor_size - 2];\n        std::vector<int>\
    \ quotient(quotient_size);\n\n        for (int position = quotient_size - 1; position\
    \ >= 0; --position) {\n            const uint64_t leading_dividend =\n       \
    \         uint64_t(normalized_dividend[position + divisor_size]) * BASE +\n  \
    \              normalized_dividend[position + divisor_size - 1];\n           \
    \ uint64_t digit = leading_dividend / leading_divisor;\n            uint64_t remainder\
    \ = leading_dividend % leading_divisor;\n            if (digit >= BASE) {\n  \
    \              digit = BASE - 1;\n                remainder = leading_dividend\
    \ - digit * leading_divisor;\n            }\n            while (remainder < BASE\
    \ &&\n                   digit * second_divisor >\n                       remainder\
    \ * BASE +\n                           normalized_dividend[position + divisor_size\
    \ - 2]) {\n                --digit;\n                remainder += leading_divisor;\n\
    \            }\n\n            uint64_t borrow = 0;\n            for (int i = 0;\
    \ i < divisor_size; ++i) {\n                const uint64_t product =\n       \
    \             digit * uint64_t(normalized_divisor[i]) + borrow;\n            \
    \    const uint64_t low = product % BASE;\n                borrow = product /\
    \ BASE;\n                if (uint64_t(normalized_dividend[position + i]) < low)\
    \ {\n                    normalized_dividend[position + i] =\n               \
    \         int(uint64_t(normalized_dividend[position + i]) + BASE - low);\n   \
    \                 ++borrow;\n                } else {\n                    normalized_dividend[position\
    \ + i] -= int(low);\n                }\n            }\n\n            long long\
    \ top =\n                (long long)normalized_dividend[position + divisor_size]\
    \ -\n                static_cast<long long>(borrow);\n            if (top < 0)\
    \ {\n                --digit;\n                uint64_t add_carry = 0;\n     \
    \           for (int i = 0; i < divisor_size; ++i) {\n                    const\
    \ uint64_t current =\n                        uint64_t(normalized_dividend[position\
    \ + i]) +\n                        normalized_divisor[i] + add_carry;\n      \
    \              normalized_dividend[position + i] = int(current % BASE);\n    \
    \                add_carry = current / BASE;\n                }\n            \
    \    top += add_carry;\n            }\n            assert(0 <= top && top < BASE);\n\
    \            normalized_dividend[position + divisor_size] = int(top);\n      \
    \      quotient[position] = int(digit);\n        }\n\n        trim_magnitude(quotient);\n\
    \        std::vector<int> remainder(normalized_dividend.begin(),\n           \
    \                        normalized_dividend.begin() + divisor_size);\n      \
    \  trim_magnitude(remainder);\n        std::pair<std::vector<int>, std::vector<int>>\
    \ denormalized =\n            divide_by_limb(remainder, normalization);\n    \
    \    assert(denormalized.second.empty());\n        return std::make_pair(std::move(quotient),\
    \ std::move(denormalized.first));\n    }\n\n    static std::vector<int> reciprocal(const\
    \ std::vector<int>& value, int degree) {\n        assert(!value.empty());\n  \
    \      assert(BASE / 2 <= value.back() && value.back() < BASE);\n        assert(degree\
    \ >= 0);\n\n        int precision = degree;\n        const int value_size = int(value.size());\n\
    \        while (precision > DIVISION_THRESHOLD) precision = (precision + 1) /\
    \ 2;\n\n        std::vector<int> inverse(value_size + precision + 1);\n      \
    \  inverse.back() = 1;\n        inverse = divide_classical(inverse, value).first;\n\
    \n        while (precision < degree) {\n            std::vector<int> square =\
    \ multiply_magnitude(inverse, inverse);\n            square.insert(square.begin(),\
    \ 0);\n\n            const int copied = std::min(value_size, 2 * precision + 1);\n\
    \            const std::vector<int> leading(value.end() - copied, value.end());\n\
    \n            // The original Newton formula right-aligns `leading` in 2p + 1\n\
    \            // limbs, then discards the same 2p + 1 low limbs of the product.\n\
    \            // Cancelling that shift avoids convolving a long zero prefix.\n\
    \            std::vector<int> correction = multiply_magnitude(square, leading);\n\
    \            assert(int(correction.size()) >= copied);\n            correction.erase(correction.begin(),\
    \ correction.begin() + copied);\n\n            std::vector<int> shifted(precision\
    \ + 1);\n            const std::vector<int> doubled = add_magnitude(inverse, inverse);\n\
    \            shifted.insert(shifted.end(), doubled.begin(), doubled.end());\n\
    \            inverse = subtract_magnitude(shifted, correction);\n            assert(!inverse.empty());\n\
    \            inverse.erase(inverse.begin());\n            precision *= 2;\n  \
    \      }\n\n        assert(precision >= degree);\n        inverse.erase(inverse.begin(),\
    \ inverse.begin() + precision - degree);\n        trim_magnitude(inverse);\n \
    \       return inverse;\n    }\n\n    static std::pair<std::vector<int>, std::vector<int>>\
    \ divide_magnitude(\n        const std::vector<int>& dividend, const std::vector<int>&\
    \ divisor) {\n        assert(!divisor.empty());\n        if (divisor.size() <=\
    \ DIVISION_THRESHOLD ||\n            int(dividend.size()) - int(divisor.size())\
    \ <= DIVISION_THRESHOLD) {\n            return divide_classical(dividend, divisor);\n\
    \        }\n\n        if (dividend.size() > 2 * divisor.size()) {\n          \
    \  const int size_ratio = int(dividend.size() / divisor.size());\n           \
    \ const int block_multiplier = size_ratio >= 16 ? 3 : size_ratio >= 7 ? 2 : 1;\n\
    \            const int block_size = block_multiplier * int(divisor.size());\n\
    \            const int block_count =\n                (int(dividend.size()) +\
    \ block_size - 1) / block_size;\n            const int normalization = BASE /\
    \ (divisor.back() + 1);\n            const std::vector<int> normalized_divisor\
    \ =\n                multiply_by_limb(divisor, normalization);\n            const\
    \ int degree = block_size + 3;\n            const std::vector<int> inverse = reciprocal(normalized_divisor,\
    \ degree);\n            const int discarded = int(divisor.size()) + degree;\n\n\
    \            auto divide_block = [&](const std::vector<int>& current) {\n    \
    \            const std::vector<int> normalized_current =\n                   \
    \ multiply_by_limb(current, normalization);\n                std::vector<int>\
    \ quotient_product =\n                    multiply_magnitude(normalized_current,\
    \ inverse);\n                std::vector<int> partial_quotient;\n            \
    \    if (int(quotient_product.size()) > discarded) {\n                    partial_quotient.assign(quotient_product.begin()\
    \ + discarded,\n                                            quotient_product.end());\n\
    \                }\n\n                std::vector<int> product =\n           \
    \         multiply_magnitude(normalized_divisor, partial_quotient);\n        \
    \        while (magnitude_less(normalized_current, product)) {\n             \
    \       partial_quotient =\n                        subtract_magnitude(partial_quotient,\
    \ std::vector<int>(1, 1));\n                    product = subtract_magnitude(product,\
    \ normalized_divisor);\n                }\n                std::vector<int> partial_remainder\
    \ =\n                    subtract_magnitude(normalized_current, product);\n  \
    \              while (magnitude_less_equal(normalized_divisor, partial_remainder))\
    \ {\n                    partial_quotient =\n                        add_magnitude(partial_quotient,\
    \ std::vector<int>(1, 1));\n                    partial_remainder =\n        \
    \                subtract_magnitude(partial_remainder, normalized_divisor);\n\
    \                }\n                trim_magnitude(partial_quotient);\n      \
    \          trim_magnitude(partial_remainder);\n                std::pair<std::vector<int>,\
    \ std::vector<int>> denormalized =\n                    divide_by_limb(partial_remainder,\
    \ normalization);\n                assert(denormalized.second.empty());\n    \
    \            return std::make_pair(std::move(partial_quotient),\n            \
    \                          std::move(denormalized.first));\n            };\n\n\
    \            std::vector<int> quotient(dividend.size());\n            std::vector<int>\
    \ remainder;\n            for (int block = block_count - 1; block >= 0; --block)\
    \ {\n                const int begin = block * block_size;\n                const\
    \ int end = std::min(begin + block_size, int(dividend.size()));\n            \
    \    std::vector<int> current(dividend.begin() + begin,\n                    \
    \                     dividend.begin() + end);\n                current.insert(current.end(),\
    \ remainder.begin(), remainder.end());\n                trim_magnitude(current);\n\
    \n                std::pair<std::vector<int>, std::vector<int>> partial =\n  \
    \                  divide_block(current);\n                assert(int(partial.first.size())\
    \ <= end - begin);\n                std::copy(partial.first.begin(), partial.first.end(),\n\
    \                          quotient.begin() + begin);\n                remainder\
    \ = std::move(partial.second);\n            }\n            trim_magnitude(quotient);\n\
    \            trim_magnitude(remainder);\n            return std::make_pair(std::move(quotient),\
    \ std::move(remainder));\n        }\n\n        const int normalization = BASE\
    \ / (divisor.back() + 1);\n        const std::vector<int> normalized_dividend\
    \ =\n            multiply_magnitude(dividend, std::vector<int>(1, normalization));\n\
    \        const std::vector<int> normalized_divisor =\n            multiply_magnitude(divisor,\
    \ std::vector<int>(1, normalization));\n        const int dividend_size = int(normalized_dividend.size());\n\
    \        const int divisor_size = int(normalized_divisor.size());\n        const\
    \ int degree = dividend_size - divisor_size + 2;\n        const std::vector<int>\
    \ inverse = reciprocal(normalized_divisor, degree);\n\n        std::vector<int>\
    \ quotient = multiply_magnitude(normalized_dividend, inverse);\n        const\
    \ int discarded = divisor_size + degree;\n        assert(discarded <= int(quotient.size()));\n\
    \        quotient.erase(quotient.begin(), quotient.begin() + discarded);\n\n \
    \       std::vector<int> product = multiply_magnitude(normalized_divisor, quotient);\n\
    \        while (magnitude_less(normalized_dividend, product)) {\n            quotient\
    \ = subtract_magnitude(quotient, std::vector<int>(1, 1));\n            product\
    \ = subtract_magnitude(product, normalized_divisor);\n        }\n        std::vector<int>\
    \ remainder = subtract_magnitude(normalized_dividend, product);\n        while\
    \ (magnitude_less_equal(normalized_divisor, remainder)) {\n            quotient\
    \ = add_magnitude(quotient, std::vector<int>(1, 1));\n            remainder =\
    \ subtract_magnitude(remainder, normalized_divisor);\n        }\n        trim_magnitude(quotient);\n\
    \        trim_magnitude(remainder);\n\n        std::pair<std::vector<int>, std::vector<int>>\
    \ denormalized =\n            divide_by_limb(remainder, normalization);\n    \
    \    assert(denormalized.second.empty());\n        return std::make_pair(std::move(quotient),\
    \ std::move(denormalized.first));\n    }\n\n   public:\n    BigInt& operator*=(const\
    \ BigInt& other) {\n        if (is_zero() || other.is_zero()) return *this = 0;\n\
    \        const int result_sign = sign * other.sign;\n        a = multiply_magnitude(a,\
    \ other.a);\n        sign = result_sign;\n        trim();\n        return *this;\n\
    \    }\n\n    friend std::pair<BigInt, BigInt> divmod(const BigInt& a1, const\
    \ BigInt& b1) {\n        if (b1.is_zero()) {\n            throw std::domain_error(\"\
    BigInt division by zero\");\n        }\n        std::pair<std::vector<int>, std::vector<int>>\
    \ result =\n            divide_magnitude(a1.a, b1.a);\n        BigInt q, r;\n\
    \        q.a = std::move(result.first);\n        r.a = std::move(result.second);\n\
    \        q.sign = a1.sign * b1.sign;\n        r.sign = a1.sign;\n        q.trim();\n\
    \        r.trim();\n        return {q, r};\n    }\n\n    friend BigInt gcd(BigInt\
    \ first, BigInt second) {\n        first.sign = 1;\n        second.sign = 1;\n\
    \        while (!second.is_zero()) {\n            first %= second;\n         \
    \   std::swap(first, second);\n        }\n        return first;\n    }\n\n   \
    \ BigInt& operator/=(const BigInt& other) {\n        return *this = divmod(*this,\
    \ other).first;\n    }\n    BigInt& operator%=(const BigInt& other) {\n      \
    \  return *this = divmod(*this, other).second;\n    }\n\n    friend BigInt operator+(BigInt\
    \ x, const BigInt& y) {\n        return x += y;\n    }\n    friend BigInt operator-(BigInt\
    \ x, const BigInt& y) {\n        return x -= y;\n    }\n    friend BigInt operator*(BigInt\
    \ x, const BigInt& y) {\n        return x *= y;\n    }\n    friend BigInt operator/(BigInt\
    \ x, const BigInt& y) {\n        return x /= y;\n    }\n    friend BigInt operator%(BigInt\
    \ x, const BigInt& y) {\n        return x %= y;\n    }\n\n    friend std::ostream&\
    \ operator<<(std::ostream& os, const BigInt& b) {\n        return os << b.to_string();\n\
    \    }\n\n    friend std::istream& operator>>(std::istream& is, BigInt& b) {\n\
    \        std::string s;\n        if (is >> s) b.read(s);\n        return is;\n\
    \    }\n};\n\n}  // namespace utilities\n}  // namespace m1une\n\n#ifdef M1UNE_BIGINT_HAS_X86_SIMD\n\
    #undef M1UNE_BIGINT_HAS_X86_SIMD\n#endif\n\n\n#line 14 \"geometry/lattice_point_count.hpp\"\
    \n\nnamespace m1une {\nnamespace geometry {\n\ntemplate <class T>\nstruct LinearInequality\
    \ {\n    T a;\n    T b;\n    T c;\n};\n\nnamespace lattice_point_count_detail\
    \ {\n\nusing Integer = ::m1une::utilities::BigInt;\n\ninline Integer signed_int128_max()\
    \ {\n    Integer result = 1;\n    for (int bit = 0; bit < 127; ++bit) result *=\
    \ 2;\n    result -= 1;\n    return result;\n}\n\ninline __int128_t to_int128(const\
    \ Integer& value) {\n    assert(0 <= value);\n    __uint128_t result = 0;\n  \
    \  for (\n        int index = static_cast<int>(value.a.size()) - 1;\n        index\
    \ >= 0;\n        --index\n    ) {\n        result = result * Integer::BASE + static_cast<unsigned>(value.a[index]);\n\
    \    }\n    return static_cast<__int128_t>(result);\n}\n\nstruct Fraction {\n\
    \    Integer numerator = 0;\n    Integer denominator = 1;\n\n    Fraction() =\
    \ default;\n\n    Fraction(Integer numerator_value, Integer denominator_value)\n\
    \        : numerator(numerator_value), denominator(denominator_value) {\n    \
    \    assert(denominator != 0);\n        if (denominator < 0) {\n            numerator\
    \ = -numerator;\n            denominator = -denominator;\n        }\n    }\n};\n\
    \ninline bool operator<(const Fraction& left, const Fraction& right) {\n    return\
    \ left.numerator * right.denominator <\n           right.numerator * left.denominator;\n\
    }\n\ninline bool operator==(const Fraction& left, const Fraction& right) {\n \
    \   return left.numerator * right.denominator ==\n           right.numerator *\
    \ left.denominator;\n}\n\ninline bool operator<=(const Fraction& left, const Fraction&\
    \ right) {\n    return !(right < left);\n}\n\nstruct Bound {\n    // -1 is negative\
    \ infinity, 0 is finite, and 1 is positive infinity.\n    int infinity = 0;\n\
    \    Fraction value;\n\n    static Bound negative_infinity() {\n        Bound\
    \ result;\n        result.infinity = -1;\n        return result;\n    }\n\n  \
    \  static Bound positive_infinity() {\n        Bound result;\n        result.infinity\
    \ = 1;\n        return result;\n    }\n\n    static Bound finite(const Fraction&\
    \ fraction) {\n        Bound result;\n        result.value = fraction;\n     \
    \   return result;\n    }\n};\n\ninline bool operator<(const Bound& left, const\
    \ Bound& right) {\n    if (left.infinity != right.infinity) {\n        return\
    \ left.infinity < right.infinity;\n    }\n    if (left.infinity != 0) return false;\n\
    \    return left.value < right.value;\n}\n\ninline bool operator==(const Bound&\
    \ left, const Bound& right) {\n    if (left.infinity != right.infinity) return\
    \ false;\n    return left.infinity != 0 || left.value == right.value;\n}\n\ninline\
    \ bool operator<=(const Bound& left, const Bound& right) {\n    return !(right\
    \ < left);\n}\n\ninline Bound maximum(const Bound& left, const Bound& right) {\n\
    \    return left < right ? right : left;\n}\n\ninline Bound minimum(const Bound&\
    \ left, const Bound& right) {\n    return right < left ? right : left;\n}\n\n\
    struct Line {\n    // Represents (slope_numerator * x + intercept_numerator) /\
    \ denominator.\n    Integer slope_numerator;\n    Integer intercept_numerator;\n\
    \    Integer denominator;\n};\n\ninline bool slope_less(const Line& left, const\
    \ Line& right) {\n    return left.slope_numerator * right.denominator <\n    \
    \       right.slope_numerator * left.denominator;\n}\n\ninline bool same_slope(const\
    \ Line& left, const Line& right) {\n    return left.slope_numerator * right.denominator\
    \ ==\n           right.slope_numerator * left.denominator;\n}\n\ninline bool intercept_less(const\
    \ Line& left, const Line& right) {\n    return left.intercept_numerator * right.denominator\
    \ <\n           right.intercept_numerator * left.denominator;\n}\n\ninline Fraction\
    \ intersection(const Line& left, const Line& right) {\n    Integer numerator =\n\
    \        left.intercept_numerator * right.denominator -\n        right.intercept_numerator\
    \ * left.denominator;\n    Integer denominator =\n        right.slope_numerator\
    \ * left.denominator -\n        left.slope_numerator * right.denominator;\n  \
    \  assert(denominator > 0);\n    return Fraction(numerator, denominator);\n}\n\
    \nstruct Envelope {\n    std::vector<Line> lines;\n    // starts[i] is the finite\
    \ x-coordinate where lines[i] becomes maximal.\n    // starts[0] is unused because\
    \ lines[0] starts at negative infinity.\n    std::vector<Fraction> starts;\n};\n\
    \ninline Envelope maximum_envelope(std::vector<Line> lines) {\n    std::sort(\n\
    \        lines.begin(),\n        lines.end(),\n        [](const Line& left, const\
    \ Line& right) {\n            if (!same_slope(left, right)) return slope_less(left,\
    \ right);\n            return intercept_less(right, left);\n        }\n    );\n\
    \n    std::vector<Line> unique;\n    for (const Line& line : lines) {\n      \
    \  if (unique.empty() || !same_slope(unique.back(), line)) {\n            unique.push_back(line);\n\
    \        }\n    }\n\n    Envelope result;\n    for (const Line& line : unique)\
    \ {\n        Fraction start;\n        while (!result.lines.empty()) {\n      \
    \      start = intersection(result.lines.back(), line);\n            if (\n  \
    \              result.lines.size() == 1 ||\n                result.starts.back()\
    \ < start\n            ) {\n                break;\n            }\n          \
    \  result.lines.pop_back();\n            result.starts.pop_back();\n        }\n\
    \        result.lines.push_back(line);\n        if (result.lines.size() == 1)\
    \ {\n            result.starts.emplace_back();\n        } else {\n           \
    \ result.starts.push_back(start);\n        }\n    }\n    return result;\n}\n\n\
    inline Bound segment_start(const Envelope& envelope, std::size_t index) {\n  \
    \  if (index == 0) return Bound::negative_infinity();\n    return Bound::finite(envelope.starts[index]);\n\
    }\n\ninline Bound segment_end(const Envelope& envelope, std::size_t index) {\n\
    \    if (index + 1 == envelope.lines.size()) {\n        return Bound::positive_infinity();\n\
    \    }\n    return Bound::finite(envelope.starts[index + 1]);\n}\n\ninline Integer\
    \ floor_div(Integer numerator, const Integer& denominator) {\n    assert(denominator\
    \ > 0);\n    Integer quotient = numerator / denominator;\n    Integer remainder\
    \ = numerator % denominator;\n    if (remainder < 0) quotient -= 1;\n    return\
    \ quotient;\n}\n\ninline Integer ceil_div(Integer numerator, const Integer& denominator)\
    \ {\n    return -floor_div(-numerator, denominator);\n}\n\ninline Integer floor_sum(\n\
    \    Integer count,\n    Integer modulus,\n    Integer multiplier,\n    Integer\
    \ constant\n) {\n    assert(count >= 0);\n    assert(modulus > 0);\n\n    Integer\
    \ answer = 0;\n    Integer quotient = floor_div(multiplier, modulus);\n    answer\
    \ += quotient * count * (count - 1) / 2;\n    multiplier -= quotient * modulus;\n\
    \n    quotient = floor_div(constant, modulus);\n    answer += quotient * count;\n\
    \    constant -= quotient * modulus;\n\n    while (true) {\n        if (multiplier\
    \ >= modulus) {\n            answer += count * (count - 1) / 2 * (multiplier /\
    \ modulus);\n            multiplier %= modulus;\n        }\n        if (constant\
    \ >= modulus) {\n            answer += count * (constant / modulus);\n       \
    \     constant %= modulus;\n        }\n\n        Integer maximum = multiplier\
    \ * count + constant;\n        if (maximum < modulus) break;\n        count =\
    \ maximum / modulus;\n        constant = maximum % modulus;\n        std::swap(modulus,\
    \ multiplier);\n    }\n    return answer;\n}\n\ninline std::pair<Bound, Bound>\
    \ feasible_projection(\n    const Envelope& lower,\n    const Envelope& negative_upper,\n\
    \    Bound domain_lower,\n    Bound domain_upper,\n    bool& feasible\n) {\n \
    \   Bound result_lower = Bound::positive_infinity();\n    Bound result_upper =\
    \ Bound::negative_infinity();\n    std::size_t lower_index = 0;\n    std::size_t\
    \ upper_index = 0;\n\n    while (\n        lower_index < lower.lines.size() &&\n\
    \        upper_index < negative_upper.lines.size()\n    ) {\n        Bound lower_end\
    \ = segment_end(lower, lower_index);\n        Bound upper_end = segment_end(negative_upper,\
    \ upper_index);\n        Bound left = maximum(\n            maximum(\n       \
    \         segment_start(lower, lower_index),\n                segment_start(negative_upper,\
    \ upper_index)\n            ),\n            domain_lower\n        );\n       \
    \ Bound right = minimum(minimum(lower_end, upper_end), domain_upper);\n\n    \
    \    const Line& lower_line = lower.lines[lower_index];\n        const Line& upper_line\
    \ = negative_upper.lines[upper_index];\n        Integer slope =\n            lower_line.slope_numerator\
    \ * upper_line.denominator +\n            upper_line.slope_numerator * lower_line.denominator;\n\
    \        Integer intercept =\n            lower_line.intercept_numerator * upper_line.denominator\
    \ +\n            upper_line.intercept_numerator * lower_line.denominator;\n\n\
    \        if (slope > 0) {\n            right = minimum(\n                right,\n\
    \                Bound::finite(Fraction(-intercept, slope))\n            );\n\
    \        } else if (slope < 0) {\n            left = maximum(\n              \
    \  left,\n                Bound::finite(Fraction(-intercept, slope))\n       \
    \     );\n        } else if (intercept > 0) {\n            left = Bound::positive_infinity();\n\
    \            right = Bound::negative_infinity();\n        }\n\n        if (left\
    \ <= right) {\n            if (!feasible) {\n                result_lower = left;\n\
    \                result_upper = right;\n                feasible = true;\n   \
    \         } else {\n                result_lower = minimum(result_lower, left);\n\
    \                result_upper = maximum(result_upper, right);\n            }\n\
    \        }\n\n        if (lower_end == upper_end) {\n            ++lower_index;\n\
    \            ++upper_index;\n        } else if (lower_end < upper_end) {\n   \
    \         ++lower_index;\n        } else {\n            ++upper_index;\n     \
    \   }\n    }\n    return {result_lower, result_upper};\n}\n\ninline Integer sum_floor_of_negative(\n\
    \    const Envelope& envelope,\n    Integer first_x,\n    Integer last_x\n) {\n\
    \    Integer answer = 0;\n    for (std::size_t index = 0; index < envelope.lines.size();\
    \ ++index) {\n        Integer left = first_x;\n        Integer right = last_x;\n\
    \        if (index > 0) {\n            left = std::max(\n                left,\n\
    \                ceil_div(\n                    envelope.starts[index].numerator,\n\
    \                    envelope.starts[index].denominator\n                )\n \
    \           );\n        }\n        if (index + 1 < envelope.lines.size()) {\n\
    \            right = std::min(\n                right,\n                ceil_div(\n\
    \                    envelope.starts[index + 1].numerator,\n                 \
    \   envelope.starts[index + 1].denominator\n                ) - 1\n          \
    \  );\n        }\n        if (right < left) continue;\n\n        const Line& line\
    \ = envelope.lines[index];\n        Integer count = right - left + 1;\n      \
    \  Integer multiplier = -line.slope_numerator;\n        Integer constant = -line.intercept_numerator\
    \ + multiplier * left;\n        answer += floor_sum(\n            count,\n   \
    \         line.denominator,\n            multiplier,\n            constant\n \
    \       );\n    }\n    return answer;\n}\n\n}  // namespace lattice_point_count_detail\n\
    \n// Counts integer pairs (x, y) satisfying every closed inequality\n// a * x\
    \ + b * y <= c. The real feasible region must be bounded.\ntemplate <class T>\n\
    __int128_t count_lattice_points(\n    const std::vector<LinearInequality<T>>&\
    \ inequalities\n) {\n    static_assert(\n        std::is_integral_v<T> && std::is_signed_v<T>\
    \ && sizeof(T) <= 8,\n        \"count_lattice_points requires a signed integer\
    \ type of at most 64 bits\"\n    );\n    namespace detail = lattice_point_count_detail;\n\
    \    using detail::Bound;\n    using detail::Envelope;\n    using detail::Fraction;\n\
    \    using detail::Integer;\n    using detail::Line;\n\n    std::vector<Line>\
    \ lower_lines;\n    std::vector<Line> negative_upper_lines;\n    Bound domain_lower\
    \ = Bound::negative_infinity();\n    Bound domain_upper = Bound::positive_infinity();\n\
    \n    for (const LinearInequality<T>& inequality : inequalities) {\n        Integer\
    \ a = inequality.a;\n        Integer b = inequality.b;\n        Integer c = inequality.c;\n\
    \        if (b < 0) {\n            lower_lines.push_back(Line{a, -c, -b});\n \
    \       } else if (b > 0) {\n            negative_upper_lines.push_back(Line{a,\
    \ -c, b});\n        } else if (a > 0) {\n            domain_upper = detail::minimum(\n\
    \                domain_upper,\n                Bound::finite(Fraction(c, a))\n\
    \            );\n        } else if (a < 0) {\n            domain_lower = detail::maximum(\n\
    \                domain_lower,\n                Bound::finite(Fraction(c, a))\n\
    \            );\n        } else if (c < 0) {\n            return 0;\n        }\n\
    \    }\n\n    if (domain_upper < domain_lower) return 0;\n    // Without both\
    \ y-envelopes, every feasible x-column is unbounded.\n    assert(!lower_lines.empty()\
    \ && !negative_upper_lines.empty());\n\n    Envelope lower = detail::maximum_envelope(std::move(lower_lines));\n\
    \    Envelope negative_upper =\n        detail::maximum_envelope(std::move(negative_upper_lines));\n\
    \n    bool feasible = false;\n    auto projection = detail::feasible_projection(\n\
    \        lower,\n        negative_upper,\n        domain_lower,\n        domain_upper,\n\
    \        feasible\n    );\n    if (!feasible) return 0;\n    assert(projection.first.infinity\
    \ == 0);\n    assert(projection.second.infinity == 0);\n\n    Integer first_x\
    \ = detail::ceil_div(\n        projection.first.value.numerator,\n        projection.first.value.denominator\n\
    \    );\n    Integer last_x = detail::floor_div(\n        projection.second.value.numerator,\n\
    \        projection.second.value.denominator\n    );\n    if (last_x < first_x)\
    \ return 0;\n    assert(first_x >= std::numeric_limits<long long>::min());\n \
    \   assert(first_x <= std::numeric_limits<long long>::max());\n    assert(last_x\
    \ >= std::numeric_limits<long long>::min());\n    assert(last_x <= std::numeric_limits<long\
    \ long>::max());\n\n    Integer answer = last_x - first_x + 1;\n    answer +=\
    \ detail::sum_floor_of_negative(\n        negative_upper,\n        first_x,\n\
    \        last_x\n    );\n    answer += detail::sum_floor_of_negative(lower, first_x,\
    \ last_x);\n\n    assert(answer >= 0);\n    assert(answer <= detail::signed_int128_max());\n\
    \    return detail::to_int128(answer);\n}\n\n}  // namespace geometry\n}  // namespace\
    \ m1une\n\n\n#line 1 \"geometry/manhattan_mst.hpp\"\n\n\n\n#line 12 \"geometry/manhattan_mst.hpp\"\
    \n\n#line 15 \"geometry/manhattan_mst.hpp\"\n\nnamespace m1une {\nnamespace geometry\
    \ {\n\ntemplate <class T>\nstruct ManhattanMstEdge {\n    int from;\n    int to;\n\
    \    T cost;\n};\n\ntemplate <class T>\nstruct ManhattanMst {\n    T cost;\n \
    \   std::vector<ManhattanMstEdge<T>> edges;\n};\n\n// Returns O(n) edges containing\
    \ a Manhattan minimum spanning tree.\ntemplate <PointRecord P>\nrequires ExactCoordinate<typename\
    \ P::coordinate_type>\nstd::vector<ManhattanMstEdge<wide_type<typename P::coordinate_type>>>\
    \ manhattan_mst_edges(const std::vector<P>& points) {\n    using T = typename\
    \ P::coordinate_type;\n    using W = wide_type<T>;\n    assert(points.size() <=\
    \ std::size_t(std::numeric_limits<int>::max()));\n    int n = int(points.size());\n\
    \    std::vector<Point<W>> transformed;\n    transformed.reserve(points.size());\n\
    \    for (const auto& point : points) {\n        transformed.emplace_back(W(point.x),\
    \ W(point.y));\n    }\n\n    std::vector<int> order(n);\n    std::iota(order.begin(),\
    \ order.end(), 0);\n    std::vector<ManhattanMstEdge<W>> edges;\n    edges.reserve(std::size_t(4)\
    \ * points.size());\n\n    for (int direction = 0; direction < 4; direction++)\
    \ {\n        std::sort(order.begin(), order.end(), [&transformed](int i, int j)\
    \ {\n            W first = transformed[i].x + transformed[i].y;\n            W\
    \ second = transformed[j].x + transformed[j].y;\n            if (first != second)\
    \ return first < second;\n            if (transformed[i].x != transformed[j].x)\
    \ {\n                return transformed[i].x < transformed[j].x;\n           \
    \ }\n            return i < j;\n        });\n\n        std::map<W, int> sweep;\n\
    \        for (int i : order) {\n            auto it = sweep.lower_bound(-transformed[i].y);\n\
    \            while (it != sweep.end()) {\n                int j = it->second;\n\
    \                if (transformed[i].x - transformed[j].x < transformed[i].y -\
    \ transformed[j].y) {\n                    break;\n                }\n\n     \
    \           W dx = W(points[i].x) - W(points[j].x);\n                W dy = W(points[i].y)\
    \ - W(points[j].y);\n                if (dx < 0) dx = -dx;\n                if\
    \ (dy < 0) dy = -dy;\n                edges.push_back(ManhattanMstEdge<W>{i, j,\
    \ dx + dy});\n                it = sweep.erase(it);\n            }\n         \
    \   sweep[-transformed[i].y] = i;\n        }\n\n        for (auto& point : transformed)\
    \ {\n            if (direction & 1) {\n                point.x = -point.x;\n \
    \           } else {\n                std::swap(point.x, point.y);\n         \
    \   }\n        }\n    }\n    return edges;\n}\n\ntemplate <ExactCoordinate T>\n\
    std::vector<ManhattanMstEdge<wide_type<T>>> manhattan_mst_edges(const std::vector<Point<T>>&\
    \ points) {\n    return manhattan_mst_edges<Point<T>>(points);\n}\n\n// Returns\
    \ a Manhattan minimum spanning tree.\ntemplate <PointRecord P>\nrequires ExactCoordinate<typename\
    \ P::coordinate_type>\nManhattanMst<wide_type<typename P::coordinate_type>> manhattan_mst(const\
    \ std::vector<P>& points) {\n    using T = typename P::coordinate_type;\n    using\
    \ W = wide_type<T>;\n    auto candidates = manhattan_mst_edges(points);\n    std::sort(candidates.begin(),\
    \ candidates.end(), [](const auto& a, const auto& b) { return a.cost < b.cost;\
    \ });\n\n    m1une::ds::Dsu dsu(int(points.size()));\n    ManhattanMst<W> result;\n\
    \    result.cost = W(0);\n    result.edges.reserve(points.empty() ? 0 : points.size()\
    \ - 1);\n    for (const auto& edge : candidates) {\n        if (dsu.same(edge.from,\
    \ edge.to)) continue;\n        dsu.merge(edge.from, edge.to);\n        result.cost\
    \ += edge.cost;\n        result.edges.push_back(edge);\n        if (result.edges.size()\
    \ + 1 == points.size()) break;\n    }\n    assert(points.empty() || result.edges.size()\
    \ + 1 == points.size());\n    return result;\n}\n\ntemplate <ExactCoordinate T>\n\
    ManhattanMst<wide_type<T>> manhattan_mst(const std::vector<Point<T>>& points)\
    \ {\n    return manhattan_mst<Point<T>>(points);\n}\n\n}  // namespace geometry\n\
    }  // namespace m1une\n\n\n#line 1 \"geometry/manhattan_segment_intersections.hpp\"\
    \n\n\n\n#line 1 \"ds/range_query/fenwick_tree.hpp\"\n\n\n\n#line 9 \"ds/range_query/fenwick_tree.hpp\"\
    \n\n#line 1 \"ds/detail/fenwick_value.hpp\"\n\n\n\n#line 5 \"ds/detail/fenwick_value.hpp\"\
    \n\nnamespace m1une::ds::detail {\n\n// Signed Fenwick cells and partial sums\
    \ can exceed T before cancellation.\n// Compute modulo 2^w and convert back to\
    \ T only at the public boundary.\ntemplate <class T, bool = std::is_integral_v<T>\
    \ && std::is_signed_v<T>>\nstruct FenwickValue {\n    using type = T;\n};\n\n\
    template <class T>\nstruct FenwickValue<T, true> {\n    using type = std::make_unsigned_t<T>;\n\
    };\n\n}  // namespace m1une::ds::detail\n\n\n#line 11 \"ds/range_query/fenwick_tree.hpp\"\
    \n\nnamespace m1une {\nnamespace ds {\n\ntemplate <typename T>\nstruct FenwickTree\
    \ {\n   private:\n    using Cell = typename detail::FenwickValue<T>::type;\n \
    \   // The unsuccessful lower_bound result n + 1 must fit in int.\n    static\
    \ int checked_size(std::size_t n) {\n        assert(n < std::numeric_limits<int>::max());\n\
    \        return int(n);\n    }\n\n    int _n;\n    int _max_power;\n    std::vector<Cell>\
    \ _data;\n\n    Cell prefix_sum(int r) const {\n        Cell result{};\n     \
    \   const Cell* data = _data.data();\n        while (r > 0) {\n            result\
    \ += data[r];\n            r -= r & -r;\n        }\n        return result;\n \
    \   }\n\n   public:\n    FenwickTree() : _n(0), _max_power(0) {}\n\n    explicit\
    \ FenwickTree(int n)\n        : _n(checked_size(n)), _max_power(std::bit_floor(unsigned(_n))),\n\
    \          _data(_n + 1, Cell{}) {}\n\n    explicit FenwickTree(const std::vector<T>&\
    \ a)\n        : _n(checked_size(a.size())),\n          _max_power(std::bit_floor(unsigned(_n))),\n\
    \          _data(a.size() + 1, Cell{}) {\n        for (unsigned i = 1; i <= unsigned(_n);\
    \ ++i) {\n            _data[i] += a[i - 1];\n            const unsigned p = i\
    \ + (i & -i);\n            if (p <= unsigned(_n)) {\n                _data[p]\
    \ += _data[i];\n            }\n        }\n    }\n\n    int size() const {\n  \
    \      return _n;\n    }\n\n    bool empty() const {\n        return _n == 0;\n\
    \    }\n\n    // Adds `x` to the element at zero-based index `p`.\n    void add(int\
    \ p, const T& x) {\n        assert(0 <= p && p < _n);\n        unsigned i = unsigned(p)\
    \ + 1;\n        Cell* data = _data.data();\n        while (i <= unsigned(_n))\
    \ {\n            data[i] += x;\n            i += i & -i;\n        }\n    }\n\n\
    \    // Returns the sum of elements in the range [0, r).\n    T sum(int r) const\
    \ {\n        assert(0 <= r && r <= _n);\n        return prefix_sum(r);\n    }\n\
    \n    // Returns the sum of elements in the range [l, r).\n    T sum(int l, int\
    \ r) const {\n        assert(0 <= l && l <= r && r <= _n);\n        return prefix_sum(r)\
    \ - prefix_sum(l);\n    }\n\n    // Returns the minimum index `r` such that the\
    \ sum of [0, r) >= w.\n    // Requires all elements in the tree to be non-negative.\n\
    \    int lower_bound(T w) const {\n        if (w <= 0) return 0;\n        Cell\
    \ target = w;\n        int x = 0;\n        const Cell* data = _data.data();\n\
    \        for (int k = _max_power; k > 0; k >>= 1) {\n            if (x + k <=\
    \ _n && data[x + k] < target) {\n                target -= data[x + k];\n    \
    \            x += k;\n            }\n        }\n        return x + 1;\n    }\n\
    };\n\n}  // namespace ds\n}  // namespace m1une\n\n\n#line 6 \"geometry/manhattan_segment_intersections.hpp\"\
    \n\n#line 13 \"geometry/manhattan_segment_intersections.hpp\"\n\nnamespace m1une\
    \ {\nnamespace geometry {\n\nnamespace manhattan_segment_intersections_detail\
    \ {\n\nenum class EventKind {\n    add,\n    query,\n    remove,\n};\n\ntemplate\
    \ <ExactCoordinate T>\nstruct Event {\n    T y;\n    T left;\n    T right;\n \
    \   EventKind kind;\n\n    Event(T y_value, T left_value, T right_value, EventKind\
    \ kind_value)\n        : y(y_value),\n          left(left_value),\n          right(right_value),\n\
    \          kind(kind_value) {}\n};\n\ntemplate <ExactCoordinate T>\nstd::vector<Event<T>>\
    \ make_events(\n    const std::vector<Segment<T>>& segments,\n    std::vector<T>*\
    \ vertical_x_coordinates = nullptr\n) {\n    assert(segments.size() <= std::size_t(std::numeric_limits<int>::max()));\n\
    \n    std::vector<Event<T>> events;\n    events.reserve(2 * segments.size());\n\
    \    if (vertical_x_coordinates != nullptr) {\n        vertical_x_coordinates->reserve(segments.size());\n\
    \    }\n\n    for (const Segment<T>& segment : segments) {\n        assert(segment.a\
    \ != segment.b);\n        assert(segment.a.x == segment.b.x || segment.a.y ==\
    \ segment.b.y);\n\n        if (segment.a.x == segment.b.x) {\n            T bottom\
    \ = std::min(segment.a.y, segment.b.y);\n            T top = std::max(segment.a.y,\
    \ segment.b.y);\n            events.emplace_back(\n                bottom,\n \
    \               segment.a.x,\n                segment.a.x,\n                EventKind::add\n\
    \            );\n            events.emplace_back(\n                top,\n    \
    \            segment.a.x,\n                segment.a.x,\n                EventKind::remove\n\
    \            );\n            if (vertical_x_coordinates != nullptr) {\n      \
    \          vertical_x_coordinates->push_back(segment.a.x);\n            }\n  \
    \      } else {\n            T left = std::min(segment.a.x, segment.b.x);\n  \
    \          T right = std::max(segment.a.x, segment.b.x);\n            events.emplace_back(\n\
    \                segment.a.y,\n                left,\n                right,\n\
    \                EventKind::query\n            );\n        }\n    }\n\n    std::sort(\n\
    \        events.begin(),\n        events.end(),\n        [](const Event<T>& a,\
    \ const Event<T>& b) {\n            if (a.y != b.y) return a.y < b.y;\n      \
    \      if (a.kind != b.kind) return a.kind < b.kind;\n            if (a.left !=\
    \ b.left) return a.left < b.left;\n            return a.right < b.right;\n   \
    \     }\n    );\n    return events;\n}\n\n}  // namespace manhattan_segment_intersections_detail\n\
    \n// Counts intersecting horizontal-vertical pairs of closed segments.\ntemplate\
    \ <ExactCoordinate T>\nlong long manhattan_segment_intersections(\n    const std::vector<Segment<T>>&\
    \ segments\n) {\n    using Event = manhattan_segment_intersections_detail::Event<T>;\n\
    \    using EventKind =\n        manhattan_segment_intersections_detail::EventKind;\n\
    \n    std::vector<T> vertical_x_coordinates;\n    std::vector<Event> events =\n\
    \        manhattan_segment_intersections_detail::make_events(\n            segments,\n\
    \            &vertical_x_coordinates\n        );\n\n    std::sort(\n        vertical_x_coordinates.begin(),\n\
    \        vertical_x_coordinates.end()\n    );\n    vertical_x_coordinates.erase(\n\
    \        std::unique(\n            vertical_x_coordinates.begin(),\n         \
    \   vertical_x_coordinates.end()\n        ),\n        vertical_x_coordinates.end()\n\
    \    );\n    m1une::ds::FenwickTree<long long> active(\n        int(vertical_x_coordinates.size())\n\
    \    );\n    long long result = 0;\n    for (const Event& event : events) {\n\
    \        if (event.kind == EventKind::query) {\n            int left = int(\n\
    \                std::lower_bound(\n                    vertical_x_coordinates.begin(),\n\
    \                    vertical_x_coordinates.end(),\n                    event.left\n\
    \                ) - vertical_x_coordinates.begin()\n            );\n        \
    \    int right = int(\n                std::upper_bound(\n                   \
    \ vertical_x_coordinates.begin(),\n                    vertical_x_coordinates.end(),\n\
    \                    event.right\n                ) - vertical_x_coordinates.begin()\n\
    \            );\n            result += active.sum(left, right);\n            continue;\n\
    \        }\n\n        int x = int(\n            std::lower_bound(\n          \
    \      vertical_x_coordinates.begin(),\n                vertical_x_coordinates.end(),\n\
    \                event.left\n            ) - vertical_x_coordinates.begin()\n\
    \        );\n        active.add(x, event.kind == EventKind::add ? 1 : -1);\n \
    \   }\n    return result;\n}\n\n// Returns one point per intersecting horizontal-vertical\
    \ pair.\ntemplate <ExactCoordinate T>\nstd::vector<Point<T>> manhattan_segment_intersection_points(\n\
    \    const std::vector<Segment<T>>& segments\n) {\n    using Event = manhattan_segment_intersections_detail::Event<T>;\n\
    \    using EventKind =\n        manhattan_segment_intersections_detail::EventKind;\n\
    \n    std::vector<Event> events =\n        manhattan_segment_intersections_detail::make_events(segments);\n\
    \    std::multiset<T> active;\n    std::vector<Point<T>> result;\n\n    for (const\
    \ Event& event : events) {\n        if (event.kind == EventKind::add) {\n    \
    \        active.insert(event.left);\n        } else if (event.kind == EventKind::remove)\
    \ {\n            auto iterator = active.find(event.left);\n            assert(iterator\
    \ != active.end());\n            active.erase(iterator);\n        } else {\n \
    \           auto iterator = active.lower_bound(event.left);\n            while\
    \ (iterator != active.end() && *iterator <= event.right) {\n                result.emplace_back(*iterator,\
    \ event.y);\n                ++iterator;\n            }\n        }\n    }\n  \
    \  return result;\n}\n\n}  // namespace geometry\n}  // namespace m1une\n\n\n\
    #line 1 \"geometry/minimum_enclosing_circle.hpp\"\n\n\n\n#line 13 \"geometry/minimum_enclosing_circle.hpp\"\
    \n\n#line 15 \"geometry/minimum_enclosing_circle.hpp\"\n\nnamespace m1une {\n\
    namespace geometry {\n\nstruct MinimumEnclosingCircle {\n    Circle<long double>\
    \ circle;\n    std::vector<int> support;\n};\n\nnamespace internal {\n\nstruct\
    \ MinimumEnclosingCircleSupport {\n    int size = 0;\n    std::array<int, 3> index\
    \ = {-1, -1, -1};\n};\n\ntemplate <PointRecord P>\nCircle<long double> circle_from_support(\n\
    \    const std::vector<P>& points,\n    const MinimumEnclosingCircleSupport& support\n\
    ) {\n    assert(1 <= support.size && support.size <= 3);\n    Point<long double>\
    \ first(points[support.index[0]]);\n    if (support.size == 1) return Circle<long\
    \ double>{first, 0.0L};\n\n    Point<long double> second(points[support.index[1]]);\n\
    \    if (support.size == 2) {\n        Point<long double> center = (first + second)\
    \ / 2.0L;\n        return Circle<long double>{center, distance(first, second)\
    \ / 2.0L};\n    }\n\n    Point<long double> third(points[support.index[2]]);\n\
    \    long double denominator = 2.0L * cross(first, second, third);\n    assert(denominator\
    \ != 0.0L);\n    long double first_norm = norm2(first);\n    long double second_norm\
    \ = norm2(second);\n    long double third_norm = norm2(third);\n    Point<long\
    \ double> center(\n        (\n            first_norm * (second.y - third.y) +\n\
    \            second_norm * (third.y - first.y) +\n            third_norm * (first.y\
    \ - second.y)\n        ) / denominator,\n        (\n            first_norm * (third.x\
    \ - second.x) +\n            second_norm * (first.x - third.x) +\n           \
    \ third_norm * (second.x - first.x)\n        ) / denominator\n    );\n    return\
    \ Circle<long double>{center, distance(center, first)};\n}\n\ntemplate <PointRecord\
    \ P>\nvoid reduce_collinear_support(\n    const std::vector<P>& points,\n    MinimumEnclosingCircleSupport&\
    \ support\n) {\n    using T = typename P::coordinate_type;\n    if (support.size\
    \ != 3) return;\n    const Point<T>& first = points[support.index[0]];\n    const\
    \ Point<T>& second = points[support.index[1]];\n    const Point<T>& third = points[support.index[2]];\n\
    \    if (cross(first, second, third) != 0) return;\n\n    wide_type<T> first_second\
    \ = distance2(first, second);\n    wide_type<T> second_third = distance2(second,\
    \ third);\n    wide_type<T> first_third = distance2(first, third);\n    if (first_second\
    \ >= second_third && first_second >= first_third) {\n        support.size = 2;\n\
    \    } else if (second_third >= first_second && second_third >= first_third) {\n\
    \        support.size = 2;\n        support.index[0] = support.index[1];\n   \
    \     support.index[1] = support.index[2];\n    } else {\n        support.size\
    \ = 2;\n        support.index[1] = support.index[2];\n    }\n}\n\ntemplate <PointRecord\
    \ P>\nbool support_contains(\n    const std::vector<P>& points,\n    const MinimumEnclosingCircleSupport&\
    \ support,\n    int point_index,\n    long double eps\n) {\n    using T = typename\
    \ P::coordinate_type;\n    if (support.size == 0) return false;\n    const Point<T>&\
    \ point = points[point_index];\n    const Point<T>& first = points[support.index[0]];\n\
    \    if (support.size == 1) return point == first;\n\n    if constexpr (ExactCoordinate<T>)\
    \ {\n        using W = wide_type<T>;\n        const Point<T>& second = points[support.index[1]];\n\
    \        if (support.size == 2) {\n            W ux = W(2) * W(point.x) - W(first.x)\
    \ - W(second.x);\n            W uy = W(2) * W(point.y) - W(first.y) - W(second.y);\n\
    \            W dx = W(first.x) - W(second.x);\n            W dy = W(first.y) -\
    \ W(second.y);\n            return ux * ux + uy * uy <= dx * dx + dy * dy;\n \
    \       }\n\n        const Point<T>& third = points[support.index[2]];\n     \
    \   W ax = W(first.x) - W(point.x);\n        W ay = W(first.y) - W(point.y);\n\
    \        W bx = W(second.x) - W(point.x);\n        W by = W(second.y) - W(point.y);\n\
    \        W cx = W(third.x) - W(point.x);\n        W cy = W(third.y) - W(point.y);\n\
    \        W a_norm = ax * ax + ay * ay;\n        W b_norm = bx * bx + by * by;\n\
    \        W c_norm = cx * cx + cy * cy;\n        W determinant =\n            ax\
    \ * (by * c_norm - cy * b_norm) -\n            ay * (bx * c_norm - cx * b_norm)\
    \ +\n            a_norm * (bx * cy - by * cx);\n        W direction = cross(first,\
    \ second, third);\n        return direction > 0 ? determinant >= 0 : determinant\
    \ <= 0;\n    } else {\n        Circle<long double> circle = circle_from_support(points,\
    \ support);\n        long double squared = distance2(Point<long double>(point),\
    \ circle.center);\n        long double radius_squared = circle.radius * circle.radius;\n\
    \        long double tolerance = eps * std::max(1.0L, radius_squared);\n     \
    \   return squared <= radius_squared + tolerance;\n    }\n}\n\ninline std::uint64_t\
    \ minimum_enclosing_circle_random(std::uint64_t& state) {\n    state ^= state\
    \ << 7;\n    state ^= state >> 9;\n    return state;\n}\n\n}  // namespace internal\n\
    \n// Returns the unique minimum circle containing every input point.\ntemplate\
    \ <PointRecord P>\nstd::optional<MinimumEnclosingCircle> minimum_enclosing_circle(\n\
    \    const std::vector<P>& points,\n    long double eps = 1e-12L\n) {\n    if\
    \ (points.empty()) return std::nullopt;\n    assert(eps >= 0.0L);\n\n    const\
    \ int n = int(points.size());\n    std::vector<int> order(n);\n    std::iota(order.begin(),\
    \ order.end(), 0);\n    std::uint64_t state = 0x9e3779b97f4a7c15ULL;\n    for\
    \ (int index = n - 1; index >= 1; index--) {\n        int other = int(\n     \
    \       internal::minimum_enclosing_circle_random(state) %\n            std::uint64_t(index\
    \ + 1)\n        );\n        std::swap(order[index], order[other]);\n    }\n\n\
    \    internal::MinimumEnclosingCircleSupport support;\n    for (int first = 0;\
    \ first < n; first++) {\n        if (internal::support_contains(points, support,\
    \ order[first], eps)) {\n            continue;\n        }\n        support.size\
    \ = 1;\n        support.index[0] = order[first];\n        for (int second = 0;\
    \ second < first; second++) {\n            if (internal::support_contains(points,\
    \ support, order[second], eps)) {\n                continue;\n            }\n\
    \            support.size = 2;\n            support.index[0] = order[first];\n\
    \            support.index[1] = order[second];\n            for (int third = 0;\
    \ third < second; third++) {\n                if (internal::support_contains(\n\
    \                        points,\n                        support,\n         \
    \               order[third],\n                        eps\n                 \
    \   )) {\n                    continue;\n                }\n                support.size\
    \ = 3;\n                support.index[0] = order[first];\n                support.index[1]\
    \ = order[second];\n                support.index[2] = order[third];\n       \
    \         internal::reduce_collinear_support(points, support);\n            }\n\
    \        }\n    }\n\n    MinimumEnclosingCircle result;\n    result.circle = internal::circle_from_support(points,\
    \ support);\n    result.support.assign(\n        support.index.begin(),\n    \
    \    support.index.begin() + support.size\n    );\n    std::sort(result.support.begin(),\
    \ result.support.end());\n    return result;\n}\n\ntemplate <Coordinate T>\nstd::optional<MinimumEnclosingCircle>\
    \ minimum_enclosing_circle(\n    const std::vector<Point<T>>& points,\n    long\
    \ double eps = 1e-12L\n) {\n    return minimum_enclosing_circle<Point<T>>(points,\
    \ eps);\n}\n\n}  // namespace geometry\n}  // namespace m1une\n\n\n#line 1 \"\
    geometry/perpendicular_bisector.hpp\"\n\n\n\n#line 9 \"geometry/perpendicular_bisector.hpp\"\
    \n\n#line 11 \"geometry/perpendicular_bisector.hpp\"\n\nnamespace m1une {\nnamespace\
    \ geometry {\n\nnamespace perpendicular_bisector_detail {\n\ntemplate <class Integer>\n\
    constexpr Integer absolute(Integer value) {\n    return value < 0 ? -value : value;\n\
    }\n\ntemplate <class Integer>\nconstexpr Integer gcd(Integer first, Integer second)\
    \ {\n    first = absolute(first);\n    second = absolute(second);\n    while (second\
    \ != 0) {\n        Integer remainder = first % second;\n        first = second;\n\
    \        second = remainder;\n    }\n    return first;\n}\n\ntemplate <class Integer>\n\
    constexpr Integer floor_div(Integer numerator, Integer denominator) {\n    assert(denominator\
    \ > 0);\n    Integer quotient = numerator / denominator;\n    if (numerator %\
    \ denominator < 0) --quotient;\n    return quotient;\n}\n\ntemplate <class Integer>\n\
    constexpr Integer ceil_div(Integer numerator, Integer denominator) {\n    assert(denominator\
    \ > 0);\n    Integer quotient = numerator / denominator;\n    if (numerator %\
    \ denominator > 0) ++quotient;\n    return quotient;\n}\n\ntemplate <class Integer>\n\
    struct ParameterBounds {\n    Integer lower;\n    Integer upper;\n};\n\ntemplate\
    \ <class Integer>\nconstexpr ParameterBounds<Integer> parameter_bounds(\n    Integer\
    \ value,\n    Integer step,\n    Integer minimum,\n    Integer maximum\n) {\n\
    \    assert(step != 0);\n    Integer valid_minimum = std::max(minimum, minimum\
    \ - step);\n    Integer valid_maximum = std::min(maximum, maximum - step);\n \
    \   if (step > 0) {\n        return ParameterBounds<Integer>{\n            ceil_div(valid_minimum\
    \ - value, step),\n            floor_div(valid_maximum - value, step)\n      \
    \  };\n    }\n    Integer positive_step = -step;\n    return ParameterBounds<Integer>{\n\
    \        ceil_div(value - valid_maximum, positive_step),\n        floor_div(value\
    \ - valid_minimum, positive_step)\n    };\n}\n\ntemplate <Coordinate T>\nrequires\
    \ std::integral<T>\nconstexpr Line<T> integral_perpendicular_bisector(\n    const\
    \ Point<T>& first,\n    const Point<T>& second\n) {\n    using W = wide_type<T>;\n\
    \    W first_x = W(first.x);\n    W first_y = W(first.y);\n    W second_x = W(second.x);\n\
    \    W second_y = W(second.y);\n    W difference_x = second_x - first_x;\n   \
    \ W difference_y = second_y - first_y;\n    W divisor = gcd(difference_x, difference_y);\n\
    \    assert(divisor != 0);\n\n    W primitive_x = difference_x / divisor;\n  \
    \  W primitive_y = difference_y / divisor;\n    W sum_x = first_x + second_x;\n\
    \    W sum_y = first_y + second_y;\n\n    W base_x;\n    W base_y;\n    if (sum_x\
    \ % 2 == 0 && sum_y % 2 == 0) {\n        base_x = sum_x / 2;\n        base_y =\
    \ sum_y / 2;\n    } else {\n        assert((sum_x + primitive_y) % 2 == 0);\n\
    \        assert((sum_y - primitive_x) % 2 == 0);\n        base_x = (sum_x + primitive_y)\
    \ / 2;\n        base_y = (sum_y - primitive_x) / 2;\n    }\n\n    W step_x = -primitive_y;\n\
    \    W step_y = primitive_x;\n    W minimum = W(std::numeric_limits<T>::lowest());\n\
    \    W maximum = W(std::numeric_limits<T>::max());\n    W lower = std::numeric_limits<W>::lowest();\n\
    \    W upper = std::numeric_limits<W>::max();\n\n    auto restrict_parameter =\
    \ [&](W value, W step) {\n        if (step == 0) {\n            assert(minimum\
    \ <= value && value <= maximum);\n            return;\n        }\n        ParameterBounds<W>\
    \ bounds =\n            parameter_bounds(value, step, minimum, maximum);\n   \
    \     lower = std::max(lower, bounds.lower);\n        upper = std::min(upper,\
    \ bounds.upper);\n    };\n    restrict_parameter(base_x, step_x);\n    restrict_parameter(base_y,\
    \ step_y);\n    assert(lower <= upper);\n\n    W parameter = std::clamp(W(0),\
    \ lower, upper);\n    W result_x = base_x + step_x * parameter;\n    W result_y\
    \ = base_y + step_y * parameter;\n    W next_x = result_x + step_x;\n    W next_y\
    \ = result_y + step_y;\n    assert(minimum <= result_x && result_x <= maximum);\n\
    \    assert(minimum <= result_y && result_y <= maximum);\n    assert(minimum <=\
    \ next_x && next_x <= maximum);\n    assert(minimum <= next_y && next_y <= maximum);\n\
    \n    Line<T> result;\n    result.a = Point<T>(T(result_x), T(result_y));\n  \
    \  result.b = Point<T>(T(next_x), T(next_y));\n    return result;\n}\n\n}  //\
    \ namespace perpendicular_bisector_detail\n\ntemplate <Coordinate T>\nconstexpr\
    \ Line<T> perpendicular_bisector(\n    const Point<T>& first,\n    const Point<T>&\
    \ second\n) {\n    assert(first != second);\n    if constexpr (std::integral<T>)\
    \ {\n        return perpendicular_bisector_detail::integral_perpendicular_bisector(\n\
    \            first,\n            second\n        );\n    } else if constexpr (std::floating_point<T>)\
    \ {\n        Point<T> midpoint(\n            std::midpoint(first.x, second.x),\n\
    \            std::midpoint(first.y, second.y)\n        );\n        Point<T> direction(first.y\
    \ - second.y, second.x - first.x);\n\n        Line<T> result;\n        result.a\
    \ = midpoint;\n        result.b = midpoint + direction;\n        return result;\n\
    \    } else {\n        const Point<T> midpoint = (first + second) / 2;\n     \
    \   const Point<T> direction(first.y - second.y, second.x - first.x);\n      \
    \  return Line<T>{midpoint, midpoint + direction};\n    }\n}\n\n}  // namespace\
    \ geometry\n}  // namespace m1une\n\n\n#line 1 \"geometry/rectangle_union_area.hpp\"\
    \n\n\n\n#line 5 \"geometry/rectangle_union_area.hpp\"\n\n#line 11 \"geometry/rectangle_union_area.hpp\"\
    \n\nnamespace m1une {\nnamespace geometry {\n\ntemplate <Coordinate T>\nstruct\
    \ AxisAlignedRectangle {\n    T left;\n    T right;\n    T bottom;\n    T top;\n\
    \n    constexpr AxisAlignedRectangle()\n        : left(0), right(0), bottom(0),\
    \ top(0) {}\n\n    constexpr AxisAlignedRectangle(\n        T left_value,\n  \
    \      T right_value,\n        T bottom_value,\n        T top_value\n    )\n \
    \       : left(left_value),\n          right(right_value),\n          bottom(bottom_value),\n\
    \          top(top_value) {}\n\n    friend constexpr bool operator==(\n      \
    \  const AxisAlignedRectangle&,\n        const AxisAlignedRectangle&\n    ) =\
    \ default;\n};\n\ntemplate <Coordinate T>\nstruct RectangleUnionStats {\n    wide_type<T>\
    \ area = 0;\n    wide_type<T> perimeter = 0;\n    int max_overlap = 0;\n};\n\n\
    namespace rectangle_union_area_detail {\n\ntemplate <Coordinate T>\nstruct Event\
    \ {\n    T x;\n    T bottom;\n    T top;\n    int delta;\n\n    Event(T x_value,\
    \ T bottom_value, T top_value, int delta_value)\n        : x(x_value),\n     \
    \     bottom(bottom_value),\n          top(top_value),\n          delta(delta_value)\
    \ {}\n};\n\ntemplate <Coordinate T, bool TrackBoundary>\nstruct CoveredLengthTree\
    \ {\n    struct Profile {\n        int runs = 0, maximum = 0;\n        bool left\
    \ = false, right = false;\n    };\n    struct Empty {};\n    using Wide = wide_type<T>;\n\
    \n    int interval_count;\n    const std::vector<T>& coordinates;\n    std::vector<int>\
    \ cover;\n    std::vector<Wide> covered;\n    [[no_unique_address]] std::conditional_t<TrackBoundary,\
    \ std::vector<Profile>, Empty> profile;\n\n    explicit CoveredLengthTree(const\
    \ std::vector<T>& values)\n        : interval_count(std::max(0, int(values.size())\
    \ - 1)),\n          coordinates(values),\n          cover(2 * std::bit_ceil(unsigned(interval_count)),\
    \ 0),\n          covered(cover.size(), Wide(0)) {\n        if constexpr (TrackBoundary)\
    \ profile.resize(cover.size());\n    }\n\n    void pull(int node, int left, int\
    \ right) {\n        if (cover[node] > 0) {\n            covered[node] =\n    \
    \            Wide(coordinates[right]) - Wide(coordinates[left]);\n        } else\
    \ if (right - left == 1) {\n            covered[node] = 0;\n        } else {\n\
    \            covered[node] = covered[2 * node] + covered[2 * node + 1];\n    \
    \    }\n        if constexpr (TrackBoundary) {\n            auto& p = profile[node];\n\
    \            p.maximum = cover[node];\n            p.runs = int(cover[node] >\
    \ 0);\n            p.left = p.right = cover[node] > 0;\n            if (right\
    \ - left == 1) return;\n            const auto& a = profile[2 * node];\n     \
    \       const auto& b = profile[2 * node + 1];\n            p.maximum += std::max(a.maximum,\
    \ b.maximum);\n            if (cover[node] == 0) {\n                p.runs = a.runs\
    \ + b.runs - int(a.right && b.left);\n                p.left = a.left;\n     \
    \           p.right = b.right;\n            }\n        }\n    }\n\n    void add(\n\
    \        int query_left,\n        int query_right,\n        int delta,\n     \
    \   int node,\n        int left,\n        int right\n    ) {\n        if (query_right\
    \ <= left || right <= query_left) return;\n        if (query_left <= left && right\
    \ <= query_right) {\n            cover[node] += delta;\n            assert(cover[node]\
    \ >= 0);\n            pull(node, left, right);\n            return;\n        }\n\
    \        int middle = (left + right) / 2;\n        add(query_left, query_right,\
    \ delta, 2 * node, left, middle);\n        add(\n            query_left,\n   \
    \         query_right,\n            delta,\n            2 * node + 1,\n      \
    \      middle,\n            right\n        );\n        pull(node, left, right);\n\
    \    }\n\n    void add(int left, int right, int delta) {\n        if (left >=\
    \ right) return;\n        assert(0 <= left && left < right && right <= interval_count);\n\
    \        add(left, right, delta, 1, 0, interval_count);\n    }\n\n    Wide length()\
    \ const {\n        return interval_count == 0 ? Wide(0) : covered[1];\n    }\n\
    };\n\ntemplate <bool TrackBoundary, Coordinate T>\nRectangleUnionStats<T> sweep(\n\
    \    const std::vector<AxisAlignedRectangle<T>>& rectangles\n) {\n    using Wide\
    \ = wide_type<T>;\n    RectangleUnionStats<T> result;\n\n    std::vector<Event<T>>\
    \ events;\n    std::vector<T> y_coordinates;\n    events.reserve(2 * rectangles.size());\n\
    \    y_coordinates.reserve(2 * rectangles.size());\n    for (const AxisAlignedRectangle<T>&\
    \ rectangle : rectangles) {\n        assert(rectangle.left <= rectangle.right);\n\
    \        assert(rectangle.bottom <= rectangle.top);\n        if (\n          \
    \  rectangle.left == rectangle.right ||\n            rectangle.bottom == rectangle.top\n\
    \        ) {\n            continue;\n        }\n        events.emplace_back(\n\
    \            rectangle.left,\n            rectangle.bottom,\n            rectangle.top,\n\
    \            1\n        );\n        events.emplace_back(\n            rectangle.right,\n\
    \            rectangle.bottom,\n            rectangle.top,\n            -1\n \
    \       );\n        y_coordinates.push_back(rectangle.bottom);\n        y_coordinates.push_back(rectangle.top);\n\
    \    }\n    if (events.empty()) return result;\n\n    std::sort(y_coordinates.begin(),\
    \ y_coordinates.end());\n    y_coordinates.erase(\n        std::unique(y_coordinates.begin(),\
    \ y_coordinates.end()),\n        y_coordinates.end()\n    );\n    std::sort(events.begin(),\
    \ events.end(), [](const Event<T>& a, const Event<T>& b) {\n        if constexpr\
    \ (TrackBoundary) {\n            // Add before removing to cancel shared vertical\
    \ boundaries.\n            if (a.x == b.x) return a.delta > b.delta;\n       \
    \ }\n        return a.x < b.x;\n    });\n\n    CoveredLengthTree<T, TrackBoundary>\
    \ tree(y_coordinates);\n    T previous_x = events.front().x;\n    int event_index\
    \ = 0;\n    while (event_index < int(events.size())) {\n        T x = events[event_index].x;\n\
    \        Wide dx = Wide(x) - Wide(previous_x);\n        result.area += tree.length()\
    \ * dx;\n        if constexpr (TrackBoundary) {\n            result.perimeter\
    \ += Wide(2 * tree.profile[1].runs) * dx;\n            // Read the maximum only\
    \ on a slab of positive width.\n            if (previous_x < x) {\n          \
    \      result.max_overlap = std::max(result.max_overlap, tree.profile[1].maximum);\n\
    \            }\n        }\n\n        int next = event_index;\n        while (next\
    \ < int(events.size()) && events[next].x == x) {\n            int bottom = int(\n\
    \                std::lower_bound(\n                    y_coordinates.begin(),\n\
    \                    y_coordinates.end(),\n                    events[next].bottom\n\
    \                ) - y_coordinates.begin()\n            );\n            int top\
    \ = int(\n                std::lower_bound(\n                    y_coordinates.begin(),\n\
    \                    y_coordinates.end(),\n                    events[next].top\n\
    \                ) - y_coordinates.begin()\n            );\n            if constexpr\
    \ (TrackBoundary) {\n                Wide before = tree.length();\n          \
    \      tree.add(bottom, top, events[next].delta);\n                Wide after\
    \ = tree.length();\n                result.perimeter += events[next].delta > 0\
    \ ? after - before : before - after;\n            } else {\n                tree.add(bottom,\
    \ top, events[next].delta);\n            }\n            next++;\n        }\n \
    \       previous_x = x;\n        event_index = next;\n    }\n    return result;\n\
    }\n\n}  // namespace rectangle_union_area_detail\n\ntemplate <Coordinate T>\n\
    wide_type<T> rectangle_union_area(\n    const std::vector<AxisAlignedRectangle<T>>&\
    \ rectangles\n) {\n    return rectangle_union_area_detail::sweep<false>(rectangles).area;\n\
    }\n\ntemplate <Coordinate T>\nRectangleUnionStats<T> rectangle_union_stats(\n\
    \    const std::vector<AxisAlignedRectangle<T>>& rectangles\n) {\n    return rectangle_union_area_detail::sweep<true>(rectangles);\n\
    }\n\n}  // namespace geometry\n}  // namespace m1une\n\n\n#line 1 \"geometry/steiner_convex_decomposition.hpp\"\
    \n\n\n\n#line 14 \"geometry/steiner_convex_decomposition.hpp\"\n\n#line 16 \"\
    geometry/steiner_convex_decomposition.hpp\"\n\nnamespace m1une {\nnamespace geometry\
    \ {\n\nnamespace steiner_convex_decomposition_detail {\n\nusing PointType = Point<long\
    \ double>;\n\ninline int scalar_sign(long double value, long double eps) {\n \
    \   return (value > eps) - (value < -eps);\n}\n\ninline bool close(\n    const\
    \ PointType& first,\n    const PointType& second,\n    long double eps\n) {\n\
    \    return distance2(first, second) <= eps * eps;\n}\n\ntemplate <Coordinate\
    \ T>\nstd::optional<std::vector<PointType>> prepare_polygon(\n    const std::vector<Point<T>>&\
    \ input,\n    long double eps\n) {\n    std::vector<PointType> points;\n    points.reserve(input.size());\n\
    \    for (const Point<T>& point : input) {\n        const PointType converted(point);\n\
    \        if (points.empty() || !close(points.back(), converted, eps)) {\n    \
    \        points.push_back(converted);\n        }\n    }\n    if (points.size()\
    \ >= 2 && close(points.front(), points.back(), eps)) {\n        points.pop_back();\n\
    \    }\n    if (points.size() < 3) return std::nullopt;\n\n    const int size\
    \ = static_cast<int>(points.size());\n    std::vector<int> previous(size), next(size);\n\
    \    std::vector<bool> removed(size, false), queued(size, true);\n    std::deque<int>\
    \ candidates;\n    for (int index = 0; index < size; ++index) {\n        previous[index]\
    \ = (index + size - 1) % size;\n        next[index] = (index + 1) % size;\n  \
    \      candidates.push_back(index);\n    }\n\n    int remaining = size;\n    while\
    \ (!candidates.empty() && remaining >= 3) {\n        const int index = candidates.front();\n\
    \        candidates.pop_front();\n        queued[index] = false;\n        if (removed[index])\
    \ continue;\n        const int before = previous[index];\n        const int after\
    \ = next[index];\n        if (\n            orientation(points[before], points[index],\
    \ points[after], eps) !=\n                0 ||\n            scalar_sign(\n   \
    \             dot(\n                    points[index] - points[before],\n    \
    \                points[after] - points[index]\n                ),\n         \
    \       eps\n            ) < 0\n        ) {\n            continue;\n        }\n\
    \        removed[index] = true;\n        next[before] = after;\n        previous[after]\
    \ = before;\n        --remaining;\n        for (const int adjacent : {before,\
    \ after}) {\n            if (!queued[adjacent]) {\n                queued[adjacent]\
    \ = true;\n                candidates.push_back(adjacent);\n            }\n  \
    \      }\n    }\n    if (remaining < 3) return std::nullopt;\n\n    std::vector<PointType>\
    \ polygon;\n    polygon.reserve(static_cast<std::size_t>(remaining));\n    int\
    \ first = 0;\n    while (removed[first]) ++first;\n    int index = first;\n  \
    \  do {\n        polygon.push_back(points[index]);\n        index = next[index];\n\
    \    } while (index != first);\n\n    const int area_sign = scalar_sign(polygon_area2(polygon),\
    \ eps);\n    if (area_sign == 0) return std::nullopt;\n    if (area_sign < 0)\
    \ std::reverse(polygon.begin(), polygon.end());\n    return polygon;\n}\n\nclass\
    \ BoundaryRayShooter {\n   private:\n    struct Chain {\n        int first_edge;\n\
    \        int edge_count;\n    };\n\n   public:\n    struct Hit {\n        long\
    \ double parameter;\n        PointType point;\n        std::vector<int> edges;\n\
    \    };\n\n    BoundaryRayShooter(\n        const std::vector<PointType>& polygon,\n\
    \        long double eps\n    )\n        : polygon_(polygon),\n          size_(static_cast<int>(polygon.size())),\n\
    \          eps_(eps) {\n        build_chains();\n    }\n\n    std::optional<Hit>\
    \ shoot(\n        int origin_index,\n        const PointType& direction\n    )\
    \ const {\n        std::vector<int> candidates;\n        for (const Chain& chain\
    \ : chains_) {\n            chain_candidates(\n                chain, polygon_[origin_index],\
    \ direction, candidates\n            );\n        }\n        // Adjacent chains\
    \ may report the same edge. Testing that constant\n        // duplication directly\
    \ keeps the query linear in the chain count.\n\n        long double best = std::numeric_limits<long\
    \ double>::infinity();\n        std::vector<int> best_edges;\n        for (int\
    \ edge : candidates) {\n            edge %= size_;\n            const PointType\
    \ offset = polygon_[edge] - polygon_[origin_index];\n            const PointType\
    \ edge_direction =\n                polygon_[(edge + 1) % size_] - polygon_[edge];\n\
    \            const long double denominator = cross(direction, edge_direction);\n\
    \            long double parameter = -1;\n            if (std::fabs(denominator)\
    \ <= eps_) {\n                if (std::fabs(cross(direction, offset)) > eps_)\
    \ continue;\n                const long double norm2 = dot(direction, direction);\n\
    \                const long double first = dot(offset, direction) / norm2;\n \
    \               const long double second = dot(\n                    polygon_[(edge\
    \ + 1) % size_] - polygon_[origin_index],\n                    direction\n   \
    \             ) / norm2;\n                if (first > eps_) parameter = first;\n\
    \                if (\n                    second > eps_ &&\n                \
    \    (parameter < 0 || second < parameter)\n                ) {\n            \
    \        parameter = second;\n                }\n            } else {\n      \
    \          parameter = cross(offset, edge_direction) / denominator;\n        \
    \        const long double edge_parameter =\n                    cross(offset,\
    \ direction) / denominator;\n                if (\n                    parameter\
    \ <= eps_ || edge_parameter < -eps_ ||\n                    edge_parameter > 1\
    \ + eps_\n                ) {\n                    continue;\n               \
    \ }\n            }\n            if (parameter < 0) continue;\n            if (parameter\
    \ + eps_ < best) {\n                best = parameter;\n                best_edges.assign(1,\
    \ edge);\n            } else if (std::fabs(parameter - best) <= eps_) {\n    \
    \            best_edges.push_back(edge);\n            }\n        }\n        if\
    \ (best_edges.empty()) return std::nullopt;\n        return Hit{\n           \
    \ best,\n            polygon_[origin_index] + direction * best,\n            std::move(best_edges)\n\
    \        };\n    }\n\n   private:\n    const std::vector<PointType>& polygon_;\n\
    \    int size_;\n    long double eps_;\n    std::vector<Chain> chains_;\n\n  \
    \  int quadrant(const PointType& direction) const {\n        const int x_sign\
    \ = scalar_sign(direction.x, eps_);\n        const int y_sign = scalar_sign(direction.y,\
    \ eps_);\n        if (y_sign >= 0) return x_sign >= 0 ? 0 : 1;\n        return\
    \ x_sign < 0 ? 2 : 3;\n    }\n\n    void build_chains() {\n        int first_edge\
    \ = 0;\n        PointType previous_direction = polygon_[1] - polygon_[0];\n  \
    \      int current_quadrant = quadrant(previous_direction);\n        for (int\
    \ edge = 1; edge < size_; ++edge) {\n            const PointType direction =\n\
    \                polygon_[(edge + 1) % size_] - polygon_[edge];\n            const\
    \ int direction_quadrant = quadrant(direction);\n            if (\n          \
    \      scalar_sign(cross(previous_direction, direction), eps_) < 0 ||\n      \
    \          direction_quadrant != current_quadrant\n            ) {\n         \
    \       chains_.push_back(Chain{first_edge, edge - first_edge});\n           \
    \     first_edge = edge;\n                current_quadrant = direction_quadrant;\n\
    \            }\n            previous_direction = direction;\n        }\n     \
    \   chains_.push_back(Chain{first_edge, size_ - first_edge});\n    }\n\n    int\
    \ vertex_side(\n        const PointType& origin,\n        const PointType& direction,\n\
    \        int vertex\n    ) const {\n        return scalar_sign(\n            cross(direction,\
    \ polygon_[vertex % size_] - origin), eps_\n        );\n    }\n\n    int edge_side(const\
    \ PointType& direction, int edge) const {\n        return scalar_sign(\n     \
    \       cross(\n                direction,\n                polygon_[(edge + 1)\
    \ % size_] - polygon_[edge]\n            ),\n            eps_\n        );\n  \
    \  }\n\n    void crossing_on_monotone_part(\n        const Chain& chain,\n   \
    \     const PointType& origin,\n        const PointType& direction,\n        int\
    \ first_position,\n        int last_position,\n        std::vector<int>& candidates\n\
    \    ) const {\n        if (first_position >= last_position) return;\n       \
    \ const int first_sign = vertex_side(\n            origin, direction, chain.first_edge\
    \ + first_position\n        );\n        const int last_sign = vertex_side(\n \
    \           origin, direction, chain.first_edge + last_position\n        );\n\
    \        if (first_sign == 0) {\n            candidates.push_back(chain.first_edge\
    \ + first_position);\n        }\n        if (last_sign == 0) {\n            candidates.push_back(chain.first_edge\
    \ + last_position - 1);\n        }\n        if (\n            first_sign == 0\
    \ || last_sign == 0 ||\n            first_sign == last_sign\n        ) {\n   \
    \         return;\n        }\n        int low = first_position;\n        int high\
    \ = last_position;\n        while (high - low > 1) {\n            const int middle\
    \ = (low + high) / 2;\n            const int middle_sign = vertex_side(\n    \
    \            origin, direction, chain.first_edge + middle\n            );\n  \
    \          if (middle_sign == 0 || middle_sign != first_sign) {\n            \
    \    high = middle;\n            } else {\n                low = middle;\n   \
    \         }\n        }\n        candidates.push_back(chain.first_edge + high -\
    \ 1);\n    }\n\n    void chain_candidates(\n        const Chain& chain,\n    \
    \    const PointType& origin,\n        const PointType& direction,\n        std::vector<int>&\
    \ candidates\n    ) const {\n        int split = 0;\n        const int first_derivative\
    \ =\n            edge_side(direction, chain.first_edge);\n        const int last_derivative\
    \ = edge_side(\n            direction, chain.first_edge + chain.edge_count - 1\n\
    \        );\n        if (\n            first_derivative != 0 && last_derivative\
    \ != 0 &&\n            first_derivative != last_derivative\n        ) {\n    \
    \        int low = 0;\n            int high = chain.edge_count - 1;\n        \
    \    while (high - low > 1) {\n                const int middle = (low + high)\
    \ / 2;\n                const int middle_sign = edge_side(\n                 \
    \   direction, chain.first_edge + middle\n                );\n               \
    \ if (\n                    middle_sign == 0 ||\n                    middle_sign\
    \ != first_derivative\n                ) {\n                    high = middle;\n\
    \                } else {\n                    low = middle;\n               \
    \ }\n            }\n            split = high;\n        }\n        if (split ==\
    \ 0) {\n            crossing_on_monotone_part(\n                chain,\n     \
    \           origin,\n                direction,\n                0,\n        \
    \        chain.edge_count,\n                candidates\n            );\n     \
    \   } else {\n            crossing_on_monotone_part(\n                chain, origin,\
    \ direction, 0, split, candidates\n            );\n            crossing_on_monotone_part(\n\
    \                chain,\n                origin,\n                direction,\n\
    \                split,\n                chain.edge_count,\n                candidates\n\
    \            );\n        }\n    }\n};\n\nclass DecompositionGraph {\n   private:\n\
    \    struct Edge {\n        int first;\n        int second;\n        int boundary_source;\n\
    \        bool active;\n    };\n\n    struct CutHit {\n        long double parameter;\n\
    \        PointType point;\n        int edge;\n        long double edge_parameter;\n\
    \    };\n\n   public:\n    DecompositionGraph(\n        const std::vector<PointType>&\
    \ polygon,\n        const std::vector<int>& reflex_vertices,\n        long double\
    \ eps\n    )\n        : original_size_(static_cast<int>(polygon.size())),\n  \
    \        eps_(eps),\n          vertices_(polygon),\n          boundary_splits_(polygon.size()),\n\
    \          special_(polygon.size(), false) {\n        for (int index = 0; index\
    \ + 1 < original_size_; ++index) {\n            const int edge = static_cast<int>(edges_.size());\n\
    \            edges_.push_back(Edge{index, index + 1, index, true});\n        \
    \    active_edges_.emplace_hint(\n                active_edges_.end(), edge_key(index,\
    \ index + 1), edge\n            );\n        }\n        const int closing_edge\
    \ = static_cast<int>(edges_.size());\n        edges_.push_back(Edge{\n       \
    \     original_size_ - 1, 0, original_size_ - 1, true\n        });\n        active_edges_.emplace(\n\
    \            edge_key(original_size_ - 1, 0), closing_edge\n        );\n     \
    \   for (int index = 0; index < original_size_; ++index) {\n            boundary_splits_[index].emplace(0,\
    \ index);\n            boundary_splits_[index].emplace(\n                1, (index\
    \ + 1) % original_size_\n            );\n        }\n        for (const int reflex\
    \ : reflex_vertices) {\n            special_[reflex] = true;\n            special_vertices_.push_back(reflex);\n\
    \        }\n    }\n\n    std::vector<long double> candidate_alphas(int origin)\
    \ const {\n        const int previous = (origin + original_size_ - 1) % original_size_;\n\
    \        const int next = (origin + 1) % original_size_;\n        const PointType\
    \ left = normalized(\n            vertices_[origin] - vertices_[previous]\n  \
    \      );\n        const PointType right = normalized(\n            vertices_[origin]\
    \ - vertices_[next]\n        );\n        const PointType difference = left - right;\n\
    \n        std::vector<long double> forbidden;\n        for (const int vertex :\
    \ special_vertices_) {\n            if (vertex == origin) continue;\n        \
    \    const PointType offset = vertices_[vertex] - vertices_[origin];\n       \
    \     const long double coefficient = cross(difference, offset);\n           \
    \ if (std::fabs(coefficient) <= eps_) continue;\n            const long double\
    \ alpha = -cross(right, offset) / coefficient;\n            if (eps_ < alpha &&\
    \ alpha < 1 - eps_) forbidden.push_back(alpha);\n        }\n        const int\
    \ candidate_count =\n            static_cast<int>(forbidden.size()) + 5;\n   \
    \     const long double denominator = candidate_count + 1;\n        std::vector<int>\
    \ blocked_delta(candidate_count + 1, 0);\n        for (const long double value\
    \ : forbidden) {\n            int first = static_cast<int>(std::ceil(\n      \
    \          (value - eps_) * denominator - 1\n            ));\n            int\
    \ last = static_cast<int>(std::floor(\n                (value + eps_) * denominator\
    \ - 1\n            ));\n            first = std::max(first, 0);\n            last\
    \ = std::min(last, candidate_count - 1);\n            if (first > last) continue;\n\
    \            ++blocked_delta[first];\n            --blocked_delta[last + 1];\n\
    \        }\n        std::vector<bool> blocked(candidate_count, false);\n     \
    \   int active_blocks = 0;\n        for (int index = 0; index < candidate_count;\
    \ ++index) {\n            active_blocks += blocked_delta[index];\n           \
    \ blocked[index] = active_blocks > 0;\n        }\n\n        std::vector<long double>\
    \ result;\n        result.reserve(4);\n        const int middle = (candidate_count\
    \ - 1) / 2;\n        for (int distance = 0;\n             distance < candidate_count\
    \ && result.size() < 4;\n             ++distance) {\n            for (const int\
    \ index : {middle - distance, middle + distance}) {\n                if (\n  \
    \                  index < 0 || index >= candidate_count ||\n                \
    \    blocked[index]\n                ) {\n                    continue;\n    \
    \            }\n                const long double candidate = (index + 1) / denominator;\n\
    \                if (\n                    result.empty() ||\n               \
    \     std::fabs(candidate - result.back()) > eps_\n                ) {\n     \
    \               result.push_back(candidate);\n                }\n            \
    \    if (result.size() == 4) break;\n            }\n        }\n        return\
    \ result;\n    }\n\n    PointType direction(int origin, long double alpha) const\
    \ {\n        const int previous = (origin + original_size_ - 1) % original_size_;\n\
    \        const int next = (origin + 1) % original_size_;\n        const PointType\
    \ left = normalized(\n            vertices_[origin] - vertices_[previous]\n  \
    \      );\n        const PointType right = normalized(\n            vertices_[origin]\
    \ - vertices_[next]\n        );\n        return left * alpha + right * (1 - alpha);\n\
    \    }\n\n    bool add_cut(\n        int origin,\n        const PointType& direction,\n\
    \        const BoundaryRayShooter::Hit& boundary_hit\n    ) {\n        const std::optional<CutHit>\
    \ cut_hit = closest_cut_hit(\n            vertices_[origin], direction\n     \
    \   );\n        if (\n            cut_hit.has_value() &&\n            cut_hit->parameter\
    \ + eps_ < boundary_hit.parameter\n        ) {\n            const int target =\
    \ split_cut_edge(*cut_hit);\n            if (\n                target < 0 || target\
    \ == origin || special_[target]\n            ) {\n                return false;\n\
    \            }\n            special_[target] = true;\n            special_vertices_.push_back(target);\n\
    \            add_edge(origin, target, -1);\n            return true;\n       \
    \ }\n\n        const int target = boundary_target(boundary_hit);\n        if (target\
    \ < 0 || target == origin || special_[target]) return false;\n        special_[target]\
    \ = true;\n        special_vertices_.push_back(target);\n        add_edge(origin,\
    \ target, -1);\n        return true;\n    }\n\n    std::optional<std::vector<std::vector<PointType>>>\
    \ faces(\n        std::size_t expected_faces\n    ) const {\n        std::vector<std::vector<int>>\
    \ adjacency(vertices_.size());\n        for (const Edge& edge : edges_) {\n  \
    \          if (!edge.active) continue;\n            adjacency[edge.first].push_back(edge.second);\n\
    \            adjacency[edge.second].push_back(edge.first);\n        }\n      \
    \  for (int vertex = 0;\n             vertex < static_cast<int>(vertices_.size());\n\
    \             ++vertex) {\n            auto angle = [&](int neighbor) {\n    \
    \            const PointType offset =\n                    vertices_[neighbor]\
    \ - vertices_[vertex];\n                return std::atan2(offset.y, offset.x);\n\
    \            };\n            std::sort(\n                adjacency[vertex].begin(),\n\
    \                adjacency[vertex].end(),\n                [&](int first, int\
    \ second) {\n                    return angle(first) < angle(second);\n      \
    \          }\n            );\n        }\n\n        std::vector<std::vector<bool>>\
    \ visited(vertices_.size());\n        for (std::size_t vertex = 0; vertex < adjacency.size();\
    \ ++vertex) {\n            visited[vertex].assign(adjacency[vertex].size(), false);\n\
    \        }\n        std::vector<std::vector<PointType>> result;\n        for (int\
    \ first = 0;\n             first < static_cast<int>(vertices_.size());\n     \
    \        ++first) {\n            for (int first_position = 0;\n              \
    \   first_position < static_cast<int>(adjacency[first].size());\n            \
    \     ++first_position) {\n                if (visited[first][first_position])\
    \ continue;\n                const int second = adjacency[first][first_position];\n\
    \                std::vector<PointType> face;\n                int from = first;\n\
    \                int to = second;\n                int from_position = first_position;\n\
    \                while (!visited[from][from_position]) {\n                   \
    \ visited[from][from_position] = true;\n                    face.push_back(vertices_[from]);\n\
    \                    const auto found = std::find(\n                        adjacency[to].begin(),\
    \ adjacency[to].end(), from\n                    );\n                    if (found\
    \ == adjacency[to].end()) return std::nullopt;\n                    const int\
    \ position = static_cast<int>(\n                        found - adjacency[to].begin()\n\
    \                    );\n                    const int degree =\n            \
    \            static_cast<int>(adjacency[to].size());\n                    const\
    \ int next_position =\n                        (position + degree - 1) % degree;\n\
    \                    const int next = adjacency[to][next_position];\n        \
    \            from = to;\n                    to = next;\n                    from_position\
    \ = next_position;\n                }\n                if (from != first || to\
    \ != second) return std::nullopt;\n                if (scalar_sign(polygon_area2(face),\
    \ eps_) <= 0) continue;\n                if (!weakly_convex(face)) return std::nullopt;\n\
    \                result.push_back(std::move(face));\n            }\n        }\n\
    \        if (result.size() != expected_faces) return std::nullopt;\n        return\
    \ result;\n    }\n\n   private:\n    int original_size_;\n    long double eps_;\n\
    \    std::vector<PointType> vertices_;\n    std::vector<Edge> edges_;\n    std::map<std::pair<int,\
    \ int>, int> active_edges_;\n    std::vector<std::map<long double, int>> boundary_splits_;\n\
    \    std::vector<bool> special_;\n    std::vector<int> special_vertices_;\n\n\
    \    static std::pair<int, int> edge_key(int first, int second) {\n        if\
    \ (first > second) std::swap(first, second);\n        return {first, second};\n\
    \    }\n\n    int add_edge(int first, int second, int boundary_source) {\n   \
    \     const int index = static_cast<int>(edges_.size());\n        edges_.push_back(Edge{first,\
    \ second, boundary_source, true});\n        active_edges_[edge_key(first, second)]\
    \ = index;\n        return index;\n    }\n\n    bool remove_edge(int first, int\
    \ second) {\n        const auto found = active_edges_.find(edge_key(first, second));\n\
    \        if (found == active_edges_.end()) return false;\n        edges_[found->second].active\
    \ = false;\n        active_edges_.erase(found);\n        return true;\n    }\n\
    \n    int add_vertex(const PointType& point) {\n        const int index = static_cast<int>(vertices_.size());\n\
    \        vertices_.push_back(point);\n        special_.push_back(false);\n   \
    \     return index;\n    }\n\n    std::optional<CutHit> closest_cut_hit(\n   \
    \     const PointType& origin,\n        const PointType& direction\n    ) const\
    \ {\n        std::optional<CutHit> result;\n        for (int index = 0; index\
    \ < static_cast<int>(edges_.size()); ++index) {\n            const Edge& edge\
    \ = edges_[index];\n            if (!edge.active || edge.boundary_source >= 0)\
    \ continue;\n            const PointType offset = vertices_[edge.first] - origin;\n\
    \            const PointType edge_direction =\n                vertices_[edge.second]\
    \ - vertices_[edge.first];\n            const long double denominator = cross(direction,\
    \ edge_direction);\n            if (std::fabs(denominator) <= eps_) continue;\n\
    \            const long double parameter =\n                cross(offset, edge_direction)\
    \ / denominator;\n            const long double edge_parameter =\n           \
    \     cross(offset, direction) / denominator;\n            if (\n            \
    \    parameter <= eps_ || edge_parameter < -eps_ ||\n                edge_parameter\
    \ > 1 + eps_\n            ) {\n                continue;\n            }\n    \
    \        if (\n                !result.has_value() ||\n                parameter\
    \ + eps_ < result->parameter\n            ) {\n                result = CutHit{\n\
    \                    parameter,\n                    origin + direction * parameter,\n\
    \                    index,\n                    edge_parameter\n            \
    \    };\n            } else if (\n                std::fabs(parameter - result->parameter)\
    \ <= eps_ &&\n                !close(result->point, origin + direction * parameter,\
    \ eps_)\n            ) {\n                return std::nullopt;\n            }\n\
    \        }\n        return result;\n    }\n\n    int split_cut_edge(const CutHit&\
    \ hit) {\n        Edge& edge = edges_[hit.edge];\n        if (!edge.active) return\
    \ -1;\n        if (hit.edge_parameter <= eps_) return edge.first;\n        if\
    \ (hit.edge_parameter >= 1 - eps_) return edge.second;\n        const int first\
    \ = edge.first;\n        const int second = edge.second;\n        const int source\
    \ = edge.boundary_source;\n        if (!remove_edge(first, second)) return -1;\n\
    \        const int vertex = add_vertex(hit.point);\n        add_edge(first, vertex,\
    \ source);\n        add_edge(vertex, second, source);\n        return vertex;\n\
    \    }\n\n    int boundary_target(const BoundaryRayShooter::Hit& hit) {\n    \
    \    int vertex_target = -1;\n        for (const int source : hit.edges) {\n \
    \           const PointType edge =\n                vertices_[(source + 1) % original_size_]\
    \ - vertices_[source];\n            const long double parameter = dot(\n     \
    \           hit.point - vertices_[source], edge\n            ) / dot(edge, edge);\n\
    \            int candidate = -1;\n            if (parameter <= eps_) candidate\
    \ = source;\n            if (parameter >= 1 - eps_) {\n                candidate\
    \ = (source + 1) % original_size_;\n            }\n            if (candidate <\
    \ 0) continue;\n            if (vertex_target >= 0 && vertex_target != candidate)\
    \ return -1;\n            vertex_target = candidate;\n        }\n        if (vertex_target\
    \ >= 0) return vertex_target;\n        if (hit.edges.size() != 1) return -1;\n\
    \n        const int source = hit.edges.front();\n        const PointType edge\
    \ =\n            vertices_[(source + 1) % original_size_] - vertices_[source];\n\
    \        const long double parameter = dot(\n            hit.point - vertices_[source],\
    \ edge\n        ) / dot(edge, edge);\n        auto& splits = boundary_splits_[source];\n\
    \        auto after = splits.lower_bound(parameter);\n        if (\n         \
    \   after != splits.end() &&\n            std::fabs(after->first - parameter)\
    \ <= eps_\n        ) {\n            return after->second;\n        }\n       \
    \ if (after == splits.begin() || after == splits.end()) return -1;\n        const\
    \ auto before = std::prev(after);\n        if (!remove_edge(before->second, after->second))\
    \ return -1;\n        const int vertex = add_vertex(hit.point);\n        add_edge(before->second,\
    \ vertex, source);\n        add_edge(vertex, after->second, source);\n       \
    \ splits.emplace(parameter, vertex);\n        return vertex;\n    }\n\n    bool\
    \ weakly_convex(const std::vector<PointType>& polygon) const {\n        for (std::size_t\
    \ index = 0; index < polygon.size(); ++index) {\n            if (\n          \
    \      orientation(\n                    polygon[index],\n                   \
    \ polygon[(index + 1) % polygon.size()],\n                    polygon[(index +\
    \ 2) % polygon.size()],\n                    eps_\n                ) < 0\n   \
    \         ) {\n                return false;\n            }\n        }\n     \
    \   return true;\n    }\n};\n\n}  // namespace steiner_convex_decomposition_detail\n\
    \ntemplate <Coordinate T>\nstd::optional<std::vector<std::vector<Point<long double>>>>\n\
    steiner_convex_decomposition(\n    const std::vector<Point<T>>& input,\n    long\
    \ double eps = 1e-12L\n) {\n    using namespace steiner_convex_decomposition_detail;\n\
    \    auto prepared = prepare_polygon(input, eps);\n    if (!prepared.has_value())\
    \ return std::nullopt;\n    const std::vector<PointType>& polygon = *prepared;\n\
    \    const int size = static_cast<int>(polygon.size());\n\n    std::vector<int>\
    \ reflex_vertices;\n    for (int index = 0; index < size; ++index) {\n       \
    \ if (\n            orientation(\n                polygon[(index + size - 1) %\
    \ size],\n                polygon[index],\n                polygon[(index + 1)\
    \ % size],\n                eps\n            ) < 0\n        ) {\n            reflex_vertices.push_back(index);\n\
    \        }\n    }\n    if (reflex_vertices.empty()) {\n        return std::vector<std::vector<PointType>>(1,\
    \ polygon);\n    }\n\n    BoundaryRayShooter boundary(polygon, eps);\n    DecompositionGraph\
    \ graph(polygon, reflex_vertices, eps);\n    for (const int reflex : reflex_vertices)\
    \ {\n        bool added = false;\n        for (const long double alpha : graph.candidate_alphas(reflex))\
    \ {\n            const PointType direction = graph.direction(reflex, alpha);\n\
    \            const auto hit = boundary.shoot(reflex, direction);\n           \
    \ if (!hit.has_value()) continue;\n            if (graph.add_cut(reflex, direction,\
    \ *hit)) {\n                added = true;\n                break;\n          \
    \  }\n        }\n        if (!added) return std::nullopt;\n    }\n    return graph.faces(reflex_vertices.size()\
    \ + 1);\n}\n\n}  // namespace geometry\n}  // namespace m1une\n\n\n#line 1 \"\
    geometry/voronoi_diagram.hpp\"\n\n\n\n#line 14 \"geometry/voronoi_diagram.hpp\"\
    \n\n#line 16 \"geometry/voronoi_diagram.hpp\"\n\nnamespace m1une {\nnamespace\
    \ geometry {\n\nenum class VoronoiEdgeKind {\n    Segment,\n    Ray,\n    Line,\n\
    };\n\nstruct VoronoiEdge {\n    VoronoiEdgeKind kind;\n    int first_site;\n \
    \   int second_site;\n    int first_vertex;\n    int second_vertex;\n    Point<long\
    \ double> point;\n    Point<long double> direction;\n};\n\nstruct VoronoiDiagram\
    \ {\n    std::vector<Point<long double>> vertices;\n    std::vector<VoronoiEdge>\
    \ edges;\n    std::vector<std::vector<int>> cell_edges;\n};\n\nnamespace voronoi_diagram_detail\
    \ {\n\ntemplate <ExactCoordinate T>\nint direction_half(\n    const Point<T>&\
    \ origin,\n    const Point<T>& destination\n) {\n    using W = wide_type<T>;\n\
    \    W x = W(destination.x) - W(origin.x);\n    W y = W(destination.y) - W(origin.y);\n\
    \    return y > 0 || (y == 0 && x >= 0) ? 0 : 1;\n}\n\ntemplate <ExactCoordinate\
    \ T>\nbool direction_less(\n    const std::vector<Point<T>>& sites,\n    int origin,\n\
    \    int first,\n    int second\n) {\n    int first_half = direction_half(sites[origin],\
    \ sites[first]);\n    int second_half = direction_half(sites[origin], sites[second]);\n\
    \    if (first_half != second_half) return first_half < second_half;\n\n    using\
    \ W = wide_type<T>;\n    W first_x = W(sites[first].x) - W(sites[origin].x);\n\
    \    W first_y = W(sites[first].y) - W(sites[origin].y);\n    W second_x = W(sites[second].x)\
    \ - W(sites[origin].x);\n    W second_y = W(sites[second].y) - W(sites[origin].y);\n\
    \    W product = first_x * second_y - first_y * second_x;\n    if (product !=\
    \ 0) return product > 0;\n\n    W first_norm = first_x * first_x + first_y * first_y;\n\
    \    W second_norm = second_x * second_x + second_y * second_y;\n    if (first_norm\
    \ != second_norm) return first_norm < second_norm;\n    return first < second;\n\
    }\n\ntemplate <ExactCoordinate T>\nbool cocircular(\n    const Point<T>& first,\n\
    \    const Point<T>& second,\n    const Point<T>& third,\n    const Point<T>&\
    \ fourth\n) {\n    using W = wide_type<T>;\n    W ax = W(first.x) - W(fourth.x);\n\
    \    W ay = W(first.y) - W(fourth.y);\n    W bx = W(second.x) - W(fourth.x);\n\
    \    W by = W(second.y) - W(fourth.y);\n    W cx = W(third.x) - W(fourth.x);\n\
    \    W cy = W(third.y) - W(fourth.y);\n    W a_norm = ax * ax + ay * ay;\n   \
    \ W b_norm = bx * bx + by * by;\n    W c_norm = cx * cx + cy * cy;\n    W determinant\
    \ =\n        (bx * cy - by * cx) * a_norm +\n        (cx * ay - cy * ax) * b_norm\
    \ +\n        (ax * by - ay * bx) * c_norm;\n    return determinant == 0;\n}\n\n\
    template <ExactCoordinate T>\nPoint<long double> circumcenter(\n    const Point<T>&\
    \ first,\n    const Point<T>& second,\n    const Point<T>& third\n) {\n    long\
    \ double ax = static_cast<long double>(first.x);\n    long double ay = static_cast<long\
    \ double>(first.y);\n    long double bx = static_cast<long double>(second.x);\n\
    \    long double by = static_cast<long double>(second.y);\n    long double cx\
    \ = static_cast<long double>(third.x);\n    long double cy = static_cast<long\
    \ double>(third.y);\n    long double denominator = 2 * (\n        ax * (by - cy)\
    \ +\n        bx * (cy - ay) +\n        cx * (ay - by)\n    );\n    assert(denominator\
    \ != 0);\n    long double first_norm = ax * ax + ay * ay;\n    long double second_norm\
    \ = bx * bx + by * by;\n    long double third_norm = cx * cx + cy * cy;\n    return\
    \ Point<long double>(\n        (first_norm * (by - cy) +\n         second_norm\
    \ * (cy - ay) +\n         third_norm * (ay - by)) /\n            denominator,\n\
    \        (first_norm * (cx - bx) +\n         second_norm * (ax - cx) +\n     \
    \    third_norm * (bx - ax)) /\n            denominator\n    );\n}\n\ninline Point<long\
    \ double> unit(Point<long double> direction) {\n    long double length = norm(direction);\n\
    \    assert(length != 0);\n    return direction / length;\n}\n\ninline int other_site(const\
    \ VoronoiEdge& edge, int site) {\n    assert(edge.first_site == site || edge.second_site\
    \ == site);\n    return edge.first_site == site ? edge.second_site : edge.first_site;\n\
    }\n\n}  // namespace voronoi_diagram_detail\n\n// Constructs the ordinary Euclidean\
    \ Voronoi diagram of distinct exact-coordinate sites.\ntemplate <ExactCoordinate\
    \ T>\nVoronoiDiagram voronoi_diagram(const std::vector<Point<T>>& sites) {\n \
    \   namespace detail = voronoi_diagram_detail;\n    assert(sites.size() <= std::size_t(std::numeric_limits<int>::max()));\n\
    \n    const int size = int(sites.size());\n    std::vector<int> site_order(size);\n\
    \    std::iota(site_order.begin(), site_order.end(), 0);\n    std::sort(site_order.begin(),\
    \ site_order.end(), [&](int first, int second) {\n        return sites[first]\
    \ < sites[second];\n    });\n    for (int index = 1; index < size; ++index) {\n\
    \        assert(sites[site_order[index - 1]] != sites[site_order[index]]);\n \
    \   }\n\n    std::vector<std::pair<int, int>> delaunay_edges =\n        geometry::detail::EuclideanDelaunay<T>(sites).get_edges();\n\
    \    for (auto& [first, second] : delaunay_edges) {\n        if (first > second)\
    \ std::swap(first, second);\n    }\n    std::sort(delaunay_edges.begin(), delaunay_edges.end());\n\
    \    delaunay_edges.erase(\n        std::unique(delaunay_edges.begin(), delaunay_edges.end()),\n\
    \        delaunay_edges.end()\n    );\n\n    auto find_edge_index = [&](int first,\
    \ int second) {\n        if (first > second) std::swap(first, second);\n     \
    \   auto iterator = std::lower_bound(\n            delaunay_edges.begin(),\n \
    \           delaunay_edges.end(),\n            std::pair(first, second)\n    \
    \    );\n        if (\n            iterator == delaunay_edges.end() ||\n     \
    \       *iterator != std::pair(first, second)\n        ) {\n            return\
    \ -1;\n        }\n        return int(iterator - delaunay_edges.begin());\n   \
    \ };\n    std::vector<std::vector<int>> neighbors(size);\n    for (int index =\
    \ 0; index < int(delaunay_edges.size()); ++index) {\n        auto [first, second]\
    \ = delaunay_edges[index];\n        neighbors[first].push_back(second);\n    \
    \    neighbors[second].push_back(first);\n    }\n    for (int site = 0; site <\
    \ size; ++site) {\n        std::sort(\n            neighbors[site].begin(),\n\
    \            neighbors[site].end(),\n            [&](int first, int second) {\n\
    \                return detail::direction_less(sites, site, first, second);\n\
    \            }\n        );\n    }\n\n    std::vector<std::array<int, 3>> triangles;\n\
    \    for (int site = 0; site < size; ++site) {\n        int degree = int(neighbors[site].size());\n\
    \        for (int index = 0; index < degree; ++index) {\n            int first\
    \ = neighbors[site][index];\n            int second = neighbors[site][(index +\
    \ 1) % degree];\n            if (orientation(sites[site], sites[first], sites[second])\
    \ <= 0) {\n                continue;\n            }\n            if (find_edge_index(first,\
    \ second) == -1) continue;\n            std::array<int, 3> triangle{site, first,\
    \ second};\n            std::sort(triangle.begin(), triangle.end());\n       \
    \     triangles.push_back(triangle);\n        }\n    }\n    std::sort(triangles.begin(),\
    \ triangles.end());\n    triangles.erase(\n        std::unique(triangles.begin(),\
    \ triangles.end()),\n        triangles.end()\n    );\n    for (auto& triangle\
    \ : triangles) {\n        if (orientation(\n                sites[triangle[0]],\n\
    \                sites[triangle[1]],\n                sites[triangle[2]]\n   \
    \         ) < 0) {\n            std::swap(triangle[1], triangle[2]);\n       \
    \ }\n    }\n\n    std::vector<std::array<int, 2>> incident_triangles(\n      \
    \  delaunay_edges.size(),\n        std::array<int, 2>{-1, -1}\n    );\n    std::vector<int>\
    \ incident_count(delaunay_edges.size(), 0);\n    for (int triangle = 0; triangle\
    \ < int(triangles.size()); ++triangle) {\n        for (int side = 0; side < 3;\
    \ ++side) {\n            int first = triangles[triangle][side];\n            int\
    \ second = triangles[triangle][(side + 1) % 3];\n            int edge = find_edge_index(first,\
    \ second);\n            assert(edge != -1);\n            assert(incident_count[edge]\
    \ < 2);\n            incident_triangles[edge][incident_count[edge]++] = triangle;\n\
    \        }\n    }\n\n    std::vector<int> parent(triangles.size());\n    std::vector<int>\
    \ component_size(triangles.size(), 1);\n    std::iota(parent.begin(), parent.end(),\
    \ 0);\n    auto find_root = [&](auto&& self, int vertex) -> int {\n        if\
    \ (parent[vertex] == vertex) return vertex;\n        return parent[vertex] = self(self,\
    \ parent[vertex]);\n    };\n    auto merge = [&](int first, int second) {\n  \
    \      first = find_root(find_root, first);\n        second = find_root(find_root,\
    \ second);\n        if (first == second) return;\n        if (component_size[first]\
    \ < component_size[second]) {\n            std::swap(first, second);\n       \
    \ }\n        parent[second] = first;\n        component_size[first] += component_size[second];\n\
    \    };\n    for (int edge = 0; edge < int(delaunay_edges.size()); ++edge) {\n\
    \        if (incident_count[edge] != 2) continue;\n        int first_triangle\
    \ = incident_triangles[edge][0];\n        int second_triangle = incident_triangles[edge][1];\n\
    \        const auto& first = triangles[first_triangle];\n        const auto& second\
    \ = triangles[second_triangle];\n        int fourth = second[0];\n        if (fourth\
    \ == first[0] || fourth == first[1] || fourth == first[2]) {\n            fourth\
    \ = second[1];\n        }\n        if (fourth == first[0] || fourth == first[1]\
    \ || fourth == first[2]) {\n            fourth = second[2];\n        }\n     \
    \   assert(\n            fourth != first[0] &&\n            fourth != first[1]\
    \ &&\n            fourth != first[2]\n        );\n        if (detail::cocircular(\n\
    \                sites[first[0]],\n                sites[first[1]],\n        \
    \        sites[first[2]],\n                sites[fourth]\n            )) {\n \
    \           merge(first_triangle, second_triangle);\n        }\n    }\n\n    VoronoiDiagram\
    \ result;\n    result.cell_edges.resize(size);\n    std::vector<int> root_vertex(triangles.size(),\
    \ -1);\n    std::vector<int> triangle_vertex(triangles.size(), -1);\n    for (int\
    \ triangle = 0; triangle < int(triangles.size()); ++triangle) {\n        int root\
    \ = find_root(find_root, triangle);\n        if (root_vertex[root] == -1) {\n\
    \            const auto& sites_on_circle = triangles[triangle];\n            root_vertex[root]\
    \ = int(result.vertices.size());\n            result.vertices.push_back(detail::circumcenter(\n\
    \                sites[sites_on_circle[0]],\n                sites[sites_on_circle[1]],\n\
    \                sites[sites_on_circle[2]]\n            ));\n        }\n     \
    \   triangle_vertex[triangle] = root_vertex[root];\n    }\n\n    result.edges.reserve(delaunay_edges.size());\n\
    \    for (int edge = 0; edge < int(delaunay_edges.size()); ++edge) {\n       \
    \ auto [first_site, second_site] = delaunay_edges[edge];\n        VoronoiEdge\
    \ voronoi_edge;\n        voronoi_edge.first_site = first_site;\n        voronoi_edge.second_site\
    \ = second_site;\n        voronoi_edge.first_vertex = -1;\n        voronoi_edge.second_vertex\
    \ = -1;\n\n        if (incident_count[edge] == 2) {\n            int first_vertex\
    \ =\n                triangle_vertex[incident_triangles[edge][0]];\n         \
    \   int second_vertex =\n                triangle_vertex[incident_triangles[edge][1]];\n\
    \            if (first_vertex == second_vertex) continue;\n            if (first_vertex\
    \ > second_vertex) {\n                std::swap(first_vertex, second_vertex);\n\
    \            }\n            voronoi_edge.kind = VoronoiEdgeKind::Segment;\n  \
    \          voronoi_edge.first_vertex = first_vertex;\n            voronoi_edge.second_vertex\
    \ = second_vertex;\n            voronoi_edge.point = result.vertices[first_vertex];\n\
    \            voronoi_edge.direction =\n                result.vertices[second_vertex]\
    \ - result.vertices[first_vertex];\n        } else if (incident_count[edge] ==\
    \ 1) {\n            int triangle = incident_triangles[edge][0];\n            int\
    \ third_site = triangles[triangle][0];\n            if (third_site == first_site\
    \ || third_site == second_site) {\n                third_site = triangles[triangle][1];\n\
    \            }\n            if (third_site == first_site || third_site == second_site)\
    \ {\n                third_site = triangles[triangle][2];\n            }\n   \
    \         assert(third_site != first_site && third_site != second_site);\n\n \
    \           Point<long double> first(sites[first_site]);\n            Point<long\
    \ double> second(sites[second_site]);\n            Point<long double> edge_direction\
    \ = second - first;\n            Point<long double> outward;\n            if (orientation(\n\
    \                    sites[first_site],\n                    sites[second_site],\n\
    \                    sites[third_site]\n                ) > 0) {\n           \
    \     outward = Point<long double>(\n                    edge_direction.y,\n \
    \                   -edge_direction.x\n                );\n            } else\
    \ {\n                outward = Point<long double>(\n                    -edge_direction.y,\n\
    \                    edge_direction.x\n                );\n            }\n   \
    \         voronoi_edge.kind = VoronoiEdgeKind::Ray;\n            voronoi_edge.first_vertex\
    \ = triangle_vertex[triangle];\n            voronoi_edge.point = result.vertices[voronoi_edge.first_vertex];\n\
    \            voronoi_edge.direction = detail::unit(outward);\n        } else {\n\
    \            assert(incident_count[edge] == 0);\n            Point<long double>\
    \ first(sites[first_site]);\n            Point<long double> second(sites[second_site]);\n\
    \            Point<long double> edge_direction = second - first;\n           \
    \ voronoi_edge.kind = VoronoiEdgeKind::Line;\n            voronoi_edge.point =\
    \ (first + second) / 2.0L;\n            voronoi_edge.direction = detail::unit(Point<long\
    \ double>(\n                edge_direction.y,\n                -edge_direction.x\n\
    \            ));\n        }\n\n        int voronoi_edge_index = int(result.edges.size());\n\
    \        result.edges.push_back(voronoi_edge);\n        result.cell_edges[first_site].push_back(voronoi_edge_index);\n\
    \        result.cell_edges[second_site].push_back(voronoi_edge_index);\n    }\n\
    \n    for (int site = 0; site < size; ++site) {\n        std::sort(\n        \
    \    result.cell_edges[site].begin(),\n            result.cell_edges[site].end(),\n\
    \            [&](int first_edge, int second_edge) {\n                int first_other\
    \ =\n                    detail::other_site(result.edges[first_edge], site);\n\
    \                int second_other =\n                    detail::other_site(result.edges[second_edge],\
    \ site);\n                return detail::direction_less(\n                   \
    \ sites,\n                    site,\n                    first_other,\n      \
    \              second_other\n                );\n            }\n        );\n \
    \   }\n    return result;\n}\n\n}  // namespace geometry\n}  // namespace m1une\n\
    \n\n#line 31 \"geometry/all.hpp\"\n\n\n#line 1 \"math/rational.hpp\"\n\n\n\n#line\
    \ 7 \"math/rational.hpp\"\n#include <compare>\n#line 11 \"math/rational.hpp\"\n\
    #include <sstream>\n#line 15 \"math/rational.hpp\"\n\nnamespace m1une {\nnamespace\
    \ math {\n\nnamespace rational_detail {\n\ntemplate <class T>\nconcept IntegerLike\
    \ =\n    std::signed_integral<T> ||\n    (!std::integral<T> && std::copyable<T>\
    \ && requires(T first, T second) {\n        T(0);\n        T(1);\n        { -first\
    \ } -> std::same_as<T>;\n        { first + second } -> std::same_as<T>;\n    \
    \    { first - second } -> std::same_as<T>;\n        { first * second } -> std::same_as<T>;\n\
    \        { first / second } -> std::same_as<T>;\n        { first % second } ->\
    \ std::same_as<T>;\n        { first += second } -> std::same_as<T&>;\n       \
    \ { first -= second } -> std::same_as<T&>;\n        { first /= second } -> std::same_as<T&>;\n\
    \        { first == second } -> std::convertible_to<bool>;\n        { first <\
    \ second } -> std::convertible_to<bool>;\n    });\n\n}  // namespace rational_detail\n\
    \ntemplate <rational_detail::IntegerLike T = long long>\nstruct Rational {\n \
    \   static_assert(!std::signed_integral<T> || sizeof(T) <= sizeof(long long));\n\
    \n   private:\n    static constexpr bool BUILTIN_INTEGER = std::signed_integral<T>;\n\
    \    using Wide = std::conditional_t<BUILTIN_INTEGER, __int128_t, T>;\n    using\
    \ Magnitude = std::conditional_t<BUILTIN_INTEGER, __uint128_t, T>;\n\n    T _numerator;\n\
    \    T _denominator;\n\n    static constexpr Magnitude magnitude(Wide value) {\n\
    \        if constexpr (BUILTIN_INTEGER) {\n            if (value < 0) {\n    \
    \            return static_cast<Magnitude>(-(value + 1)) + 1;\n            }\n\
    \            return static_cast<Magnitude>(value);\n        } else {\n       \
    \     return value < 0 ? -value : value;\n        }\n    }\n\n    static constexpr\
    \ Magnitude gcd(Magnitude first, Magnitude second) {\n        while (second !=\
    \ 0) {\n            Magnitude remainder = first % second;\n            first =\
    \ second;\n            second = remainder;\n        }\n        return first;\n\
    \    }\n\n    static constexpr T narrow(Wide value) {\n        if constexpr (BUILTIN_INTEGER)\
    \ {\n            assert(Wide(std::numeric_limits<T>::min()) <= value);\n     \
    \       assert(value <= Wide(std::numeric_limits<T>::max()));\n            return\
    \ static_cast<T>(value);\n        } else {\n            return value;\n      \
    \  }\n    }\n\n    constexpr void assign_normalized(Wide numerator, Wide denominator)\
    \ {\n        assert(denominator != 0);\n        if (numerator == 0) {\n      \
    \      _numerator = 0;\n            _denominator = 1;\n            return;\n \
    \       }\n\n        Magnitude divisor = gcd(magnitude(numerator), magnitude(denominator));\n\
    \        numerator /= static_cast<Wide>(divisor);\n        denominator /= static_cast<Wide>(divisor);\n\
    \        if (denominator < 0) {\n            numerator = -numerator;\n       \
    \     denominator = -denominator;\n        }\n        _numerator = narrow(numerator);\n\
    \        _denominator = narrow(denominator);\n    }\n\n    static constexpr Rational\
    \ from_wide(Wide numerator, Wide denominator) {\n        Rational result;\n  \
    \      result.assign_normalized(numerator, denominator);\n        return result;\n\
    \    }\n\n    static std::pair<long double, long long> decimal_scientific(const\
    \ T& value) {\n        std::ostringstream output;\n        output << value;\n\
    \        const std::string text = output.str();\n        std::size_t begin = 0;\n\
    \        int sign = 1;\n        if (!text.empty() && (text[0] == '-' || text[0]\
    \ == '+')) {\n            if (text[0] == '-') sign = -1;\n            begin =\
    \ 1;\n        }\n        while (begin < text.size() && text[begin] == '0') ++begin;\n\
    \        if (begin == text.size()) return std::make_pair(0.0L, 0LL);\n\n     \
    \   constexpr int DIGITS = std::numeric_limits<long double>::digits10 + 1;\n \
    \       const std::size_t used = std::min<std::size_t>(DIGITS, text.size() - begin);\n\
    \        long double significand = 0;\n        for (std::size_t i = 0; i < used;\
    \ ++i) {\n            assert('0' <= text[begin + i] && text[begin + i] <= '9');\n\
    \            significand = significand * 10 + (text[begin + i] - '0');\n     \
    \   }\n        for (std::size_t i = 1; i < used; ++i) significand /= 10;\n   \
    \     const long long exponent = static_cast<long long>(text.size() - begin -\
    \ 1);\n        return std::make_pair(sign * significand, exponent);\n    }\n\n\
    \   public:\n    constexpr Rational() : _numerator(0), _denominator(1) {}\n\n\
    \    constexpr Rational(T integer) : _numerator(integer), _denominator(1) {}\n\
    \n    template <std::integral U>\n        requires std::constructible_from<T,\
    \ U> &&\n                 (!std::same_as<std::remove_cv_t<U>, T>)\n    constexpr\
    \ Rational(U integer) : Rational(T(integer)) {}\n\n    constexpr Rational(T numerator,\
    \ T denominator) {\n        assign_normalized(Wide(numerator), Wide(denominator));\n\
    \    }\n\n    constexpr T numerator() const {\n        return _numerator;\n  \
    \  }\n\n    constexpr T denominator() const {\n        return _denominator;\n\
    \    }\n\n    constexpr bool is_integer() const {\n        return _denominator\
    \ == 1;\n    }\n\n    constexpr int sign() const {\n        return (_numerator\
    \ > 0) - (_numerator < 0);\n    }\n\n    constexpr Rational reciprocal() const\
    \ {\n        assert(_numerator != 0);\n        return from_wide(Wide(_denominator),\
    \ Wide(_numerator));\n    }\n\n    constexpr Rational abs() const {\n        return\
    \ _numerator < 0 ? -*this : *this;\n    }\n\n    constexpr long double to_long_double()\
    \ const\n        requires requires(const T& value) { static_cast<long double>(value);\
    \ }\n    {\n        return static_cast<long double>(_numerator) / static_cast<long\
    \ double>(_denominator);\n    }\n\n    long double to_long_double() const\n  \
    \      requires(!requires(const T& value) { static_cast<long double>(value); })\n\
    \    {\n        const auto [numerator, numerator_exponent] = decimal_scientific(_numerator);\n\
    \        const auto [denominator, denominator_exponent] = decimal_scientific(_denominator);\n\
    \        return numerator / denominator *\n               std::pow(10.0L, numerator_exponent\
    \ - denominator_exponent);\n    }\n\n    template <std::floating_point F>\n  \
    \  explicit constexpr operator F() const\n        requires requires(const T& value)\
    \ { static_cast<long double>(value); }\n    {\n        return static_cast<F>(to_long_double());\n\
    \    }\n\n    template <std::floating_point F>\n    explicit operator F() const\n\
    \        requires(!requires(const T& value) { static_cast<long double>(value);\
    \ })\n    {\n        return static_cast<F>(to_long_double());\n    }\n\n    constexpr\
    \ T trunc() const {\n        return _numerator / _denominator;\n    }\n\n    constexpr\
    \ T floor() const {\n        T quotient = _numerator / _denominator;\n       \
    \ if (_numerator < 0 && _numerator % _denominator != 0) quotient -= T(1);\n  \
    \      return quotient;\n    }\n\n    constexpr T ceil() const {\n        T quotient\
    \ = _numerator / _denominator;\n        if (0 < _numerator && _numerator % _denominator\
    \ != 0) quotient += T(1);\n        return quotient;\n    }\n\n    constexpr Rational\
    \ operator+() const {\n        return *this;\n    }\n\n    constexpr Rational\
    \ operator-() const {\n        return from_wide(-Wide(_numerator), Wide(_denominator));\n\
    \    }\n\n    constexpr Rational& operator+=(const Rational& other) {\n      \
    \  Magnitude common =\n            gcd(static_cast<Magnitude>(_denominator), static_cast<Magnitude>(other._denominator));\n\
    \        Wide left_scale = Wide(other._denominator) / static_cast<Wide>(common);\n\
    \        Wide right_scale = Wide(_denominator) / static_cast<Wide>(common);\n\
    \        Wide numerator =\n            Wide(_numerator) * left_scale + Wide(other._numerator)\
    \ * right_scale;\n\n        // With both operands already reduced, every factor\
    \ shared by the new\n        // numerator and denominator must divide `common`.\
    \  Restricting the\n        // second gcd to that value avoids a full-size gcd\
    \ against the product\n        // of both denominators, which is especially important\
    \ for BigInt.\n        Magnitude reduction = common == Magnitude(1)\n        \
    \                          ? Magnitude(1)\n                                  :\
    \ gcd(magnitude(numerator), common);\n        if (reduction != Magnitude(1)) {\n\
    \            numerator /= static_cast<Wide>(reduction);\n        }\n        Wide\
    \ remaining_denominator = Wide(other._denominator);\n        if (reduction !=\
    \ Magnitude(1)) {\n            remaining_denominator /= static_cast<Wide>(reduction);\n\
    \        }\n        _numerator = narrow(numerator);\n        _denominator = narrow(right_scale\
    \ * remaining_denominator);\n        return *this;\n    }\n\n    constexpr Rational&\
    \ operator-=(const Rational& other) {\n        return *this += -other;\n    }\n\
    \n    constexpr Rational& operator*=(const Rational& other) {\n        Magnitude\
    \ first_gcd = gcd(magnitude(Wide(_numerator)), static_cast<Magnitude>(other._denominator));\n\
    \        Magnitude second_gcd = gcd(magnitude(Wide(other._numerator)), static_cast<Magnitude>(_denominator));\n\
    \        assign_normalized((Wide(_numerator) / static_cast<Wide>(first_gcd)) *\n\
    \                              (Wide(other._numerator) / static_cast<Wide>(second_gcd)),\n\
    \                          (Wide(_denominator) / static_cast<Wide>(second_gcd))\
    \ *\n                              (Wide(other._denominator) / static_cast<Wide>(first_gcd)));\n\
    \        return *this;\n    }\n\n    constexpr Rational& operator/=(const Rational&\
    \ other) {\n        return *this *= other.reciprocal();\n    }\n\n    friend constexpr\
    \ Rational operator+(Rational left, const Rational& right) {\n        return left\
    \ += right;\n    }\n\n    friend constexpr Rational operator-(Rational left, const\
    \ Rational& right) {\n        return left -= right;\n    }\n\n    friend constexpr\
    \ Rational operator*(Rational left, const Rational& right) {\n        return left\
    \ *= right;\n    }\n\n    friend constexpr Rational operator/(Rational left, const\
    \ Rational& right) {\n        return left /= right;\n    }\n\n    friend constexpr\
    \ bool operator==(const Rational& left, const Rational& right) {\n        return\
    \ left._numerator == right._numerator && left._denominator == right._denominator;\n\
    \    }\n\n    friend constexpr std::strong_ordering operator<=>(const Rational&\
    \ left, const Rational& right) {\n        Wide first = Wide(left._numerator) *\
    \ Wide(right._denominator);\n        Wide second = Wide(right._numerator) * Wide(left._denominator);\n\
    \        if (first < second) return std::strong_ordering::less;\n        if (second\
    \ < first) return std::strong_ordering::greater;\n        return std::strong_ordering::equal;\n\
    \    }\n\n    friend std::ostream& operator<<(std::ostream& output, const Rational&\
    \ value) {\n        output << value._numerator;\n        if (value._denominator\
    \ != 1) {\n            output << '/' << value._denominator;\n        }\n     \
    \   return output;\n    }\n\n    friend std::istream& operator>>(std::istream&\
    \ input, Rational& value) {\n        std::string token;\n        if (!(input >>\
    \ token)) return input;\n\n        std::size_t slash = token.find('/');\n    \
    \    if (slash != std::string::npos && token.find('/', slash + 1) != std::string::npos)\
    \ {\n            input.setstate(std::ios::failbit);\n            return input;\n\
    \        }\n\n        T numerator = 0;\n        T denominator = 1;\n        std::istringstream\
    \ numerator_input(token.substr(0, slash));\n        if (!(numerator_input >> numerator)\
    \ || numerator_input.peek() != std::char_traits<char>::eof()) {\n            input.setstate(std::ios::failbit);\n\
    \            return input;\n        }\n        if (slash != std::string::npos)\
    \ {\n            std::istringstream denominator_input(token.substr(slash + 1));\n\
    \            if (!(denominator_input >> denominator) ||\n                denominator_input.peek()\
    \ != std::char_traits<char>::eof()) {\n                input.setstate(std::ios::failbit);\n\
    \                return input;\n            }\n        }\n        value = Rational(numerator,\
    \ denominator);\n        return input;\n    }\n};\n\ntemplate <rational_detail::IntegerLike\
    \ T>\nconstexpr Rational<T> abs(const Rational<T>& value) {\n    return value.abs();\n\
    }\n\n}  // namespace math\n}  // namespace m1une\n\nnamespace std {\n\n// Integer/rational\
    \ common types already follow from implicit integer\n// construction. Mixing a\
    \ floating scalar explicitly chooses approximation.\ntemplate <m1une::math::rational_detail::IntegerLike\
    \ T, floating_point F>\nstruct common_type<m1une::math::Rational<T>, F> {\n  \
    \  using type = long double;\n};\n\ntemplate <floating_point F, m1une::math::rational_detail::IntegerLike\
    \ T>\nstruct common_type<F, m1une::math::Rational<T>> {\n    using type = long\
    \ double;\n};\n\n}  // namespace std\n\n\n#line 1 \"math/matrix/linear_algebra.hpp\"\
    \n\n\n\n#line 7 \"math/matrix/linear_algebra.hpp\"\n\n#line 1 \"math/matrix/matrix.hpp\"\
    \n\n\n\n#line 10 \"math/matrix/matrix.hpp\"\n\nnamespace m1une {\nnamespace matrix\
    \ {\n\ntemplate <class T>\nclass Matrix {\n   private:\n    static_assert(!std::is_same_v<T,\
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
    #line 1 \"utilities/fast_io.hpp\"\n\n\n\n#line 6 \"utilities/fast_io.hpp\"\n#include\
    \ <cerrno>\n#line 9 \"utilities/fast_io.hpp\"\n#include <cstdio>\n#include <cstdlib>\n\
    #line 15 \"utilities/fast_io.hpp\"\n#include <sys/stat.h>\n#line 18 \"utilities/fast_io.hpp\"\
    \n#include <unistd.h>\n#line 20 \"utilities/fast_io.hpp\"\n\nnamespace m1une {\n\
    namespace utilities {\n\nstruct FastOutput;\n\nnamespace internal {\n\n// Shared\
    \ with the convenience helpers in template.hpp.\ninline FastOutput* standard_output_instance\
    \ = nullptr;\n\n// Detect std::begin(x), std::end(x).\ntemplate <class T, class\
    \ = void>\nstruct is_range : std::false_type {};\n\ntemplate <class T>\nstruct\
    \ is_range<T, std::void_t<\n    decltype(std::begin(std::declval<T&>())),\n  \
    \  decltype(std::end(std::declval<T&>()))\n>> : std::true_type {};\n\ntemplate\
    \ <class T>\ninline constexpr bool is_range_v = is_range<T>::value;\n\ntemplate\
    \ <class T>\nusing range_reference_t = decltype(*std::begin(std::declval<T&>()));\n\
    \ntemplate <class T>\nusing range_value_t = std::remove_cv_t<std::remove_reference_t<range_reference_t<T>>>;\n\
    \ntemplate <class T, class = void>\nstruct range_stored_value {\n    using type\
    \ = range_value_t<T>;\n};\n\ntemplate <class T>\nstruct range_stored_value<T,\
    \ std::void_t<typename std::remove_cv_t<std::remove_reference_t<T>>::value_type>>\
    \ {\n    using type = typename std::remove_cv_t<std::remove_reference_t<T>>::value_type;\n\
    };\n\ntemplate <class T>\nusing range_stored_value_t = typename range_stored_value<T>::type;\n\
    \n// Treat strings and C strings as scalar output objects, not as ranges.\ntemplate\
    \ <class T>\nstruct is_char_array : std::false_type {};\n\ntemplate <class T,\
    \ std::size_t N>\nstruct is_char_array<T[N]>\n    : std::bool_constant<std::is_same_v<std::remove_cv_t<T>,\
    \ char>> {};\n\ntemplate <class T>\nstruct is_string_like\n    : std::bool_constant<\n\
    \          std::is_same_v<std::decay_t<T>, std::string>\n          || std::is_same_v<std::decay_t<T>,\
    \ const char*>\n          || std::is_same_v<std::decay_t<T>, char*>\n        \
    \  || is_char_array<std::remove_reference_t<T>>::value\n      > {};\n\ntemplate\
    \ <class T>\ninline constexpr bool is_string_like_v = is_string_like<T>::value;\n\
    \n// ModInt-like type: x.val() is printable, and x can be assigned from long long.\n\
    template <class T, class = void>\nstruct has_val_method : std::false_type {};\n\
    \ntemplate <class T>\nstruct has_val_method<T, std::void_t<decltype(std::declval<const\
    \ T&>().val())>>\n    : std::true_type {};\n\ntemplate <class T>\ninline constexpr\
    \ bool has_val_method_v = has_val_method<T>::value;\n\ntemplate <class T, class\
    \ = void>\nstruct has_static_mod_raw : std::false_type {};\n\ntemplate <class\
    \ T>\nstruct has_static_mod_raw<\n    T, std::void_t<decltype(T::mod()), decltype(T::raw(std::declval<uint32_t>()))>>\n\
    \    : std::true_type {};\n\ntemplate <class T>\ninline constexpr bool has_static_mod_raw_v\
    \ = has_static_mod_raw<T>::value;\n\n// libstdc++ before GCC 16 does not classify\
    \ __int128 as an integral type in\n// strict ISO modes such as -std=c++23. Keep\
    \ the fast-I/O interface independent\n// of that implementation detail.\ntemplate\
    \ <class T>\ninline constexpr bool is_integral_v =\n    std::is_integral_v<T>\n\
    \    || std::is_same_v<std::remove_cv_t<T>, __int128_t>\n    || std::is_same_v<std::remove_cv_t<T>,\
    \ __uint128_t>;\n\ntemplate <class T>\ninline constexpr bool is_signed_v =\n \
    \   std::is_signed_v<T>\n    || std::is_same_v<std::remove_cv_t<T>, __int128_t>;\n\
    \ntemplate <class T>\nstruct make_unsigned {\n    using type = std::make_unsigned_t<T>;\n\
    };\n\ntemplate <>\nstruct make_unsigned<__int128_t> {\n    using type = __uint128_t;\n\
    };\n\ntemplate <>\nstruct make_unsigned<__uint128_t> {\n    using type = __uint128_t;\n\
    };\n\ntemplate <class T>\nusing make_unsigned_t = typename make_unsigned<std::remove_cv_t<T>>::type;\n\
    \n}  // namespace internal\n\nstruct FastInput {\n    static constexpr int buffer_size\
    \ = 1 << 20;\n\n   private:\n    std::FILE* _stream;\n    char _buffer[buffer_size];\n\
    \    int _position;\n    int _length;\n    int _file_descriptor;\n    bool _streaming;\n\
    \n    bool refill() {\n        _position = 0;\n        if (_streaming) {\n   \
    \         ssize_t length;\n            do {\n                length = ::read(_file_descriptor,\
    \ _buffer, buffer_size);\n            } while (length < 0 && errno == EINTR);\n\
    \            if (length <= 0) {\n                _length = 0;\n              \
    \  return false;\n            }\n            _length = int(length);\n        }\
    \ else {\n            _length = int(std::fread(_buffer, 1, buffer_size, _stream));\n\
    \        }\n        return _length != 0;\n    }\n\n   public:\n    explicit FastInput(std::FILE*\
    \ stream = stdin)\n        : _stream(stream),\n          _position(0),\n     \
    \     _length(0),\n          _file_descriptor(::fileno(stream)),\n          _streaming([&]\
    \ {\n              struct stat status;\n              return _file_descriptor\
    \ >= 0\n                     && ::fstat(_file_descriptor, &status) == 0\n    \
    \                 && !S_ISREG(status.st_mode);\n          }()) {}\n\n    FastInput(const\
    \ FastInput&) = delete;\n    FastInput& operator=(const FastInput&) = delete;\n\
    \n    int read_char_raw() {\n        if (_position == _length && !refill()) return\
    \ EOF;\n        return static_cast<unsigned char>(_buffer[_position++]);\n   \
    \ }\n\n    bool skip_spaces() {\n        int c = read_char_raw();\n        while\
    \ (c != EOF && c <= ' ') c = read_char_raw();\n        if (c == EOF) return false;\n\
    \        --_position;\n        return true;\n    }\n\n    bool read(char& value)\
    \ {\n        if (!skip_spaces()) return false;\n        value = char(read_char_raw());\n\
    \        return true;\n    }\n\n    bool read(std::string& value) {\n        if\
    \ (!skip_spaces()) return false;\n        value.clear();\n        while (true)\
    \ {\n            const int begin = _position;\n            while (_position <\
    \ _length &&\n                   static_cast<unsigned char>(_buffer[_position])\
    \ > ' ') {\n                ++_position;\n            }\n            value.append(_buffer\
    \ + begin, _position - begin);\n            if (_position < _length) {\n     \
    \           ++_position;\n                return true;\n            }\n      \
    \      if (!refill()) return true;\n        }\n    }\n\n    bool read(bool& value)\
    \ {\n        int x;\n        if (!read(x)) return false;\n        value = x !=\
    \ 0;\n        return true;\n    }\n\n    template <class T>\n    std::enable_if_t<\n\
    \        internal::is_integral_v<T>\n            && !std::is_same_v<std::remove_cv_t<T>,\
    \ bool>\n            && !std::is_same_v<std::remove_cv_t<T>, char>,\n        bool\n\
    \    >\n    read(T& value) {\n        if (!skip_spaces()) return false;\n    \
    \    int c = read_char_raw();\n        const bool negative = c == '-';\n     \
    \   if (negative || c == '+') c = read_char_raw();\n\n        // Accumulate the\
    \ magnitude unsigned so the signed minimum fits too.\n        using U = internal::make_unsigned_t<T>;\n\
    \        U result = 0;\n        const bool has_digits = '0' <= c && c <= '9';\n\
    \        while ('0' <= c && c <= '9') {\n            const int first = c - '0';\n\
    \            if (_position < _length && '0' <= _buffer[_position] && _buffer[_position]\
    \ <= '9') {\n                const int second = _buffer[_position++] - '0';\n\
    \                result = result * 100 + (first * 10 + second);\n            }\
    \ else {\n                result = result * 10 + first;\n            }\n     \
    \       c = read_char_raw();\n        }\n        if (!has_digits || c > ' ') {\n\
    \            while (c > ' ') c = read_char_raw();\n            return false;\n\
    \        }\n        value = static_cast<T>(negative ? U(0) - result : result);\n\
    \        return true;\n    }\n\n    template <class T>\n    std::enable_if_t<std::is_floating_point_v<T>,\
    \ bool>\n    read(T& value) {\n        if (!skip_spaces()) return false;\n   \
    \     // Parse in place for ordinary tokens. Only a split token needs copying.\n\
    \        const int begin = _position;\n        while (_position < _length && static_cast<unsigned\
    \ char>(_buffer[_position]) > ' ') {\n            ++_position;\n        }\n  \
    \      std::string token;\n        const char* first = _buffer + begin;\n    \
    \    const char* last = _buffer + _position;\n        if (_position == _length)\
    \ {\n            _position = begin;\n            if (!read(token)) return false;\n\
    \            first = token.data();\n            last = first + token.size();\n\
    \        } else {\n            ++_position;\n        }\n        if (*first ==\
    \ '+') {\n            if (++first == last || *first == '-' || *first == '+') return\
    \ false;\n        }\n\n        T parsed;\n        if constexpr (requires { std::from_chars(first,\
    \ last, parsed, std::chars_format::general); }) {\n            const auto [end,\
    \ ec] = std::from_chars(first, last, parsed, std::chars_format::general);\n  \
    \          if (end != last || ec == std::errc::invalid_argument) return false;\n\
    \            if (ec == std::errc()) {\n                value = parsed;\n     \
    \           return true;\n            }\n        }\n        // Preserve signed\
    \ underflow and overflow on range errors. Some\n        // standard libraries\
    \ also lack floating-point from_chars overloads.\n        const std::string terminated(first,\
    \ last);\n        char* end;\n        if constexpr (std::is_same_v<T, float>)\
    \ parsed = std::strtof(terminated.c_str(), &end);\n        else if constexpr (std::is_same_v<T,\
    \ double>) parsed = std::strtod(terminated.c_str(), &end);\n        else parsed\
    \ = std::strtold(terminated.c_str(), &end);\n        if (end != terminated.data()\
    \ + terminated.size()) return false;\n        value = parsed;\n        return\
    \ true;\n    }\n\n    template <class T>\n    std::enable_if_t<\n        internal::has_val_method_v<T>\n\
    \            && !internal::is_integral_v<T>\n            && !internal::is_range_v<T>,\n\
    \        bool\n    >\n    read(T& value) {\n        long long x;\n        if (!read(x))\
    \ return false;\n        if constexpr (internal::has_static_mod_raw_v<T>) {\n\
    \            if (x >= 0 && uint64_t(x) < uint64_t(T::mod())) {\n             \
    \   value = T::raw(uint32_t(x));\n            } else {\n                value\
    \ = T(x);\n            }\n        } else {\n            value = T(x);\n      \
    \  }\n        return true;\n    }\n\n    template <class First, class Second>\n\
    \    bool read(std::pair<First, Second>& value) {\n        if (!read(value.first))\
    \ return false;\n        return read(value.second);\n    }\n\n    template <class\
    \ Range>\n    std::enable_if_t<\n        internal::is_range_v<Range>\n       \
    \     && !internal::is_string_like_v<Range>,\n        bool\n    >\n    read(Range&\
    \ range) {\n        using StoredValue = internal::range_stored_value_t<Range>;\n\
    \        constexpr bool nested = internal::is_range_v<StoredValue>\n         \
    \                       && !internal::is_string_like_v<StoredValue>;\n\n     \
    \   for (auto&& value : range) {\n            if constexpr (std::is_same_v<StoredValue,\
    \ bool> && !nested) {\n                bool x;\n                if (!read(x))\
    \ return false;\n                value = x;\n            } else {\n          \
    \      if (!read(value)) return false;\n            }\n        }\n        return\
    \ true;\n    }\n\n    template <class First, class Second, class... Rest>\n  \
    \  bool read(First& first, Second& second, Rest&... rest) {\n        if (!read(first))\
    \ return false;\n        return read(second, rest...);\n    }\n\n    template\
    \ <class T>\n    FastInput& operator>>(T& value) {\n        if (!read(value))\
    \ std::abort();\n        return *this;\n    }\n};\n\nstruct FastOutput {\n   \
    \ static constexpr int buffer_size = 1 << 20;\n\n   private:\n    inline static\
    \ const auto digit_quads = [] {\n        std::array<char, 40000> result{};\n \
    \       for (int i = 0; i < 10000; i++) {\n            int value = i;\n      \
    \      for (int j = 3; j >= 0; j--) {\n                result[4 * i + j] = char('0'\
    \ + value % 10);\n                value /= 10;\n            }\n        }\n   \
    \     return result;\n    }();\n\n    std::FILE* _stream;\n    char _buffer[buffer_size];\n\
    \    int _position;\n    int _precision;\n    std::chars_format _float_format;\n\
    \    char _range_separator;\n    std::string* _capture = nullptr;\n\n    template\
    \ <class T>\n    std::string format_cell(const T& value) {\n        std::string\
    \ result;\n        struct CaptureGuard {\n            std::string*& target;\n\
    \            std::string* previous;\n            ~CaptureGuard() { target = previous;\
    \ }\n        } guard{_capture, _capture};\n        _capture = &result;\n     \
    \   write(value);\n        return result;\n    }\n\n    template <class Matrix>\n\
    \    void write_aligned_matrix(const Matrix& matrix) {\n        std::vector<std::vector<std::string>>\
    \ rows;\n        std::vector<std::size_t> widths;\n        for (const auto& row\
    \ : matrix) {\n            auto& cells = rows.emplace_back();\n            std::size_t\
    \ column = 0;\n            for (const auto& value : row) {\n                cells.push_back(format_cell(value));\n\
    \                if (column == widths.size()) widths.push_back(0);\n         \
    \       widths[column] = std::max(widths[column], cells.back().size());\n    \
    \            ++column;\n            }\n        }\n        bool first = true;\n\
    \        for (const auto& row : rows) {\n            if (!first) write_char('\\\
    n');\n            first = false;\n            for (std::size_t column = 0; column\
    \ < row.size(); ++column) {\n                if (column != 0) write_char(_range_separator);\n\
    \                for (std::size_t padding = row[column].size();\n            \
    \         padding < widths[column]; ++padding) {\n                    write_char('\
    \ ');\n                }\n                write(row[column]);\n            }\n\
    \        }\n    }\n\n   public:\n    explicit FastOutput(std::FILE* stream = stdout)\n\
    \        : _stream(stream),\n          _position(0),\n          _precision(6),\n\
    \          _float_format(std::chars_format::general),\n          _range_separator('\
    \ ') {\n        if (_stream == stdout\n            && internal::standard_output_instance\
    \ == nullptr) {\n            internal::standard_output_instance = this;\n    \
    \    }\n    }\n\n    FastOutput(const FastOutput&) = delete;\n    FastOutput&\
    \ operator=(const FastOutput&) = delete;\n\n    ~FastOutput() {\n        flush();\n\
    \        if (internal::standard_output_instance == this) {\n            internal::standard_output_instance\
    \ = nullptr;\n        }\n    }\n\n    void flush() {\n        if (_position !=\
    \ 0) {\n            std::fwrite(_buffer, 1, _position, _stream);\n           \
    \ _position = 0;\n        }\n        std::fflush(_stream);\n    }\n\n    void\
    \ write_char(char c) {\n        if (_capture != nullptr) {\n            _capture->push_back(c);\n\
    \            return;\n        }\n        if (_position == buffer_size) flush();\n\
    \        _buffer[_position++] = c;\n    }\n\n    void write(const char* s) {\n\
    \        while (*s != '\\0') write_char(*s++);\n    }\n\n    void write(const\
    \ std::string& s) {\n        if (_capture != nullptr) {\n            _capture->append(s);\n\
    \            return;\n        }\n        std::size_t position = 0;\n        while\
    \ (position < s.size()) {\n            if (_position == buffer_size) flush();\n\
    \            const std::size_t copied =\n                std::min<std::size_t>(buffer_size\
    \ - _position, s.size() - position);\n            std::memcpy(_buffer + _position,\
    \ s.data() + position, copied);\n            _position += int(copied);\n     \
    \       position += copied;\n        }\n    }\n\n    void write(char c) {\n  \
    \      write_char(c);\n    }\n\n    void write(bool value) {\n        write_char(value\
    \ ? '1' : '0');\n    }\n\n    template <class T>\n    std::enable_if_t<std::is_floating_point_v<T>>\n\
    \    write(T value) {\n        char digits[128];\n        auto [end, error] =\
    \ std::to_chars(\n            digits,\n            digits + sizeof(digits),\n\
    \            value,\n            _float_format,\n            _precision\n    \
    \    );\n        if (error == std::errc::value_too_large) {\n            std::string\
    \ large(2 * sizeof(digits), '\\0');\n            for (;;) {\n                auto\
    \ [ptr, ec] = std::to_chars(large.data(), large.data() + large.size(),\n     \
    \                                          value, _float_format, _precision);\n\
    \                if (ec == std::errc()) {\n                    large.resize(ptr\
    \ - large.data());\n                    write(large);\n                    return;\n\
    \                }\n                if (ec != std::errc::value_too_large) std::abort();\n\
    \                large.resize(large.size() * 2);\n            }\n        }\n \
    \       if (error != std::errc()) std::abort();\n        for (const char* pointer\
    \ = digits; pointer != end; pointer++) {\n            write_char(*pointer);\n\
    \        }\n    }\n\n    template <class T>\n    std::enable_if_t<\n        internal::is_integral_v<T>\n\
    \            && !std::is_same_v<std::remove_cv_t<T>, bool>\n            && !std::is_same_v<std::remove_cv_t<T>,\
    \ char>\n    >\n    write(T value) {\n        using Raw = std::remove_cv_t<T>;\n\
    \        using Unsigned = internal::make_unsigned_t<Raw>;\n\n        Unsigned\
    \ magnitude;\n        if constexpr (internal::is_signed_v<Raw>) {\n          \
    \  if (value < 0) {\n                write_char('-');\n                magnitude\
    \ = Unsigned(0) - Unsigned(value);\n            } else {\n                magnitude\
    \ = Unsigned(value);\n            }\n        } else {\n            magnitude =\
    \ value;\n        }\n\n        if (magnitude == 0) {\n            write_char('0');\n\
    \            return;\n        }\n\n        unsigned chunks[16];\n        int count\
    \ = 0;\n        while (magnitude >= 10000) {\n            const Unsigned quotient\
    \ = magnitude / 10000;\n            chunks[count++] = unsigned(magnitude - quotient\
    \ * 10000);\n            magnitude = quotient;\n        }\n        if (_capture\
    \ == nullptr && _position > buffer_size - 64) flush();\n        char captured[64];\n\
    \        char* const begin = _capture != nullptr ? captured : _buffer + _position;\n\
    \        char* destination = begin;\n        const unsigned leading = unsigned(magnitude);\n\
    \        const char* first = digit_quads.data() + 4 * leading;\n        int skip\
    \ = leading < 10 ? 3 : leading < 100 ? 2 : leading < 1000 ? 1 : 0;\n        for\
    \ (; skip < 4; skip++) *destination++ = first[skip];\n        while (count--)\
    \ {\n            const char* digits = digit_quads.data() + 4 * chunks[count];\n\
    \            std::memcpy(destination, digits, 4);\n            destination +=\
    \ 4;\n        }\n        if (_capture != nullptr) {\n            _capture->append(begin,\
    \ destination - begin);\n        } else {\n            _position += int(destination\
    \ - begin);\n        }\n    }\n\n    template <class T>\n    std::enable_if_t<\n\
    \        internal::has_val_method_v<T>\n            && !internal::is_integral_v<T>\n\
    \            && !internal::is_range_v<T>\n    >\n    write(const T& value) {\n\
    \        write(value.val());\n    }\n\n    template <class First, class Second>\n\
    \    void write(const std::pair<First, Second>& value) {\n        write(value.first);\n\
    \        write_char(' ');\n        write(value.second);\n    }\n\n    template\
    \ <class Range>\n    std::enable_if_t<\n        internal::is_range_v<Range>\n\
    \            && !internal::is_string_like_v<Range>\n    >\n    write(const Range&\
    \ range) {\n        using StoredValue = internal::range_stored_value_t<const Range>;\n\
    \        constexpr bool nested = internal::is_range_v<StoredValue>\n         \
    \                       && !internal::is_string_like_v<StoredValue>;\n\n     \
    \   bool first = true;\n        for (const auto& value : range) {\n          \
    \  if (!first) write_char(nested ? '\\n' : _range_separator);\n            first\
    \ = false;\n            if constexpr (std::is_same_v<StoredValue, bool> && !nested)\
    \ {\n                write(static_cast<bool>(value));\n            } else {\n\
    \                write(value);\n            }\n        }\n    }\n\n    template\
    \ <class First, class... Rest>\n    void print(const First& first, const Rest&...\
    \ rest) {\n        write(first);\n        ((write_char(' '), write(rest)), ...);\n\
    \    }\n\n    void println() {\n        write_char('\\n');\n    }\n\n    void\
    \ set_precision(int precision) {\n        _precision = precision;\n    }\n\n \
    \   void set_fixed(int precision = 6) {\n        _float_format = std::chars_format::fixed;\n\
    \        _precision = precision;\n    }\n\n    void set_general(int precision\
    \ = 6) {\n        _float_format = std::chars_format::general;\n        _precision\
    \ = precision;\n    }\n\n    void set_range_separator(char separator) {\n    \
    \    _range_separator = separator;\n    }\n\n    template <class Matrix>\n   \
    \ void write_aligned(const Matrix& matrix) {\n        using Row = internal::range_stored_value_t<const\
    \ Matrix>;\n        using Cell = internal::range_stored_value_t<const Row>;\n\
    \        static_assert(internal::is_range_v<Row> && !internal::is_string_like_v<Row>,\n\
    \                      \"write_aligned requires a two-dimensional range\");\n\
    \        static_assert(!internal::is_range_v<Cell> || internal::is_string_like_v<Cell>,\n\
    \                      \"write_aligned requires scalar cells\");\n        write_aligned_matrix(matrix);\n\
    \    }\n\n    template <class Matrix>\n    void println_aligned(const Matrix&\
    \ matrix) {\n        write_aligned(matrix);\n        write_char('\\n');\n    }\n\
    \n    template <class... Args>\n    void println(const Args&... args) {\n    \
    \    print(args...);\n        write_char('\\n');\n    }\n\n    template <class\
    \ T>\n    FastOutput& operator<<(const T& value) {\n        write(value);\n  \
    \      return *this;\n    }\n};\n\n}  // namespace utilities\n}  // namespace\
    \ m1une\n\n\n#line 9 \"verify/geometry/rational.test.cpp\"\n\n#line 18 \"verify/geometry/rational.test.cpp\"\
    \n\nnamespace {\n\nusing namespace m1une::geometry;\nusing Fraction = m1une::math::Rational<>;\n\
    using BigInt = m1une::utilities::BigInt;\nusing BigFraction = m1une::math::Rational<BigInt>;\n\
    \nstatic_assert(Coordinate<Fraction> && ExactCoordinate<Fraction>);\nstatic_assert(Coordinate<BigFraction>\
    \ && ExactCoordinate<BigFraction>);\nstatic_assert(!Coordinate<bool> && !Coordinate<std::string>);\n\
    static_assert(!ExactCoordinate<double>);\nstatic_assert(std::same_as<wide_type<Fraction>,\
    \ Fraction>);\nstatic_assert(std::same_as<wide_type<BigFraction>, BigFraction>);\n\
    static_assert(std::same_as<wide_type<long long>, __int128_t>);\nstatic_assert(std::same_as<wide_type<float>,\
    \ long double>);\nstatic_assert(std::same_as<std::common_type_t<Fraction, int>,\
    \ Fraction>);\nstatic_assert(std::same_as<std::common_type_t<Fraction, double>,\
    \ long double>);\nstatic_assert(std::same_as<std::common_type_t<float, BigFraction>,\
    \ long double>);\nstatic_assert(!std::convertible_to<Fraction, double>);\nstatic_assert(static_cast<float>(Fraction(1,\
    \ 2)) == 0.5F);\nstatic_assert(static_cast<double>(Fraction(1, 2)) == 0.5);\n\
    static_assert(orientation(Point<Fraction>(0, 0), Point<Fraction>(1, 0),\n    \
    \                      Point<Fraction>(0, Fraction(1, 1000000000000000LL))) ==\
    \ 1);\n\ntemplate <class R>\nvoid fixed_test() {\n    using P = Point<R>;\n  \
    \  const P origin;\n    const P half(R(1, 2), R(1, 2));\n    assert(dot(half,\
    \ half) == R(1, 2));\n    assert(cross(P(R(1, 2), 0), P(0, R(1, 3))) == R(1, 6));\n\
    \    assert(distance2(origin, half) == R(1, 2));\n    assert(half * 2 == P(1,\
    \ 1));\n    assert(2 * half == P(1, 1));\n    assert(half / 2 == P(R(1, 4), R(1,\
    \ 4)));\n    assert(half * R(2, 3) == P(R(1, 3), R(1, 3)));\n    assert(R(2, 3)\
    \ * half == P(R(1, 3), R(1, 3)));\n    assert(half / R(2, 3) == P(R(3, 4), R(3,\
    \ 4)));\n    assert((half * 0.5L == Point<long double>(0.25L, 0.25L)));\n    assert((Point<int>(1,\
    \ 2) * R(1, 2) == P(R(1, 2), 1)));\n    assert((Point<float>(half) == Point<float>(0.5F,\
    \ 0.5F)));\n    assert((Point<double>(half) == Point<double>(0.5, 0.5)));\n  \
    \  assert((internal_division_point(origin, P(1, 1), R(1, 2), R(1, 2)) ==\n   \
    \         Point<long double>(0.5L, 0.5L)));\n    assert((external_division_point(origin,\
    \ P(1, 1), R(1, 2), R(1, 4)) ==\n            Point<long double>(2, 2)));\n\n \
    \   const Segment<R> singleton{half, half};\n    assert(on_segment(singleton,\
    \ half));\n    assert(!on_segment(singleton, half + P(R(1, 1000000), 0), 1));\n\
    \    const Segment<R> diagonal{origin, P(1, 1)};\n    const Segment<R> other{P(0,\
    \ 1), P(1, 0)};\n    assert(intersects(diagonal, other));\n    assert(linear_intersection(diagonal,\
    \ other).kind == LinearIntersectionKind::Point);\n    const Ray<R> ray{origin,\
    \ half};\n    assert(on_ray(ray, P(1, 1)) && !on_ray(ray, P(-1, -1)));\n    assert(intersects(ray,\
    \ other));\n    const Line<R> horizontal{origin, P(1, 0)};\n    const Line<R>\
    \ vertical{origin, P(0, 1)};\n    assert(orthogonal(horizontal, vertical));\n\
    \    assert(parallel(horizontal, Line<R>{P(0, 1), P(1, 1)}));\n    const Line<R>\
    \ bisector = perpendicular_bisector(origin, P(1, 0));\n    assert(on_line(bisector,\
    \ P(R(1, 2), 0)));\n    assert(on_line(bisector, half));\n\n    const std::vector<P>\
    \ square{origin, P(1, 0), P(1, 1), P(0, 1)};\n    const std::vector<P> points{origin,\
    \ P(1, 0), P(1, 1), P(0, 1), half};\n    assert(convex_hull(points) == square);\n\
    \    assert(polygon_area2(square) == 2);\n    assert(point_in_polygon(square,\
    \ half) == PointInPolygon::Inside);\n    const ConvexPolygon<R> polygon(square);\n\
    \    assert(polygon.contains(half) == PointInPolygon::Inside);\n    assert(convex_layers(points)\
    \ == std::vector<int>({1, 1, 1, 1, 2}));\n    assert(minkowski_sum(square, square).size()\
    \ == 4);\n    assert(convex_decomposition(square)->size() == 1);\n    assert(steiner_convex_decomposition(square)->size()\
    \ == 1);\n    const std::vector<P> concave{\n        origin, P(1, 0), P(1, R(1,\
    \ 2)), P(R(1, 2), R(1, 2)),\n        P(R(1, 2), 1), P(0, 1)\n    };\n    const\
    \ auto minimum_decomposition = minimum_convex_decomposition(concave);\n    assert(minimum_decomposition.has_value()\
    \ && minimum_decomposition->size() == 2);\n    R total_area = 0;\n    for (const\
    \ auto& piece : *minimum_decomposition) {\n        assert(is_convex_polygon(piece));\n\
    \        total_area += polygon_area2(piece);\n    }\n    assert(total_area ==\
    \ polygon_area2(concave));\n    const CountPointsInTriangle<R> counter(square,\
    \ std::vector<P>{P(R(3, 4), R(1, 4))});\n    assert(counter.query(0, 1, 2) ==\
    \ 1);\n    assert(manhattan_mst(square).cost == 3);\n    assert(euclidean_mst(square).cost\
    \ == 3);\n    assert(delaunay_triangulation(square).triangles.size() == 2);\n\
    \    assert(voronoi_diagram(square).edges.size() > 0);\n    assert(minimum_enclosing_circle(square)->support.size()\
    \ == 2);\n    std::vector<P> fractional_square = square;\n    for (P& point :\
    \ fractional_square) point = point / R(3);\n    assert(manhattan_mst(fractional_square).cost\
    \ == 1);\n    assert(std::fabs(euclidean_mst(fractional_square).cost - 1) < 1e-12L);\n\
    \    assert(delaunay_triangulation(fractional_square).triangles.size() == 2);\n\
    \    assert(!voronoi_diagram(fractional_square).edges.empty());\n\n    const std::vector<Segment<R>>\
    \ segments{\n        Segment<R>{P(R(1, 2), 0), P(R(1, 2), 1)},\n        Segment<R>{P(0,\
    \ R(1, 2)), P(1, R(1, 2))}\n    };\n    assert(manhattan_segment_intersections(segments)\
    \ == 1);\n    assert(manhattan_segment_intersection_points(segments) == std::vector<P>{half});\n\
    \    const std::vector<AxisAlignedRectangle<R>> rectangles{\n        AxisAlignedRectangle<R>(0,\
    \ R(1, 2), 0, 1),\n        AxisAlignedRectangle<R>(R(1, 4), 1, 0, 1)\n    };\n\
    \    assert(rectangle_union_area(rectangles) == 1);\n\n    const Circle<R> circle{origin,\
    \ R(1, 2)};\n    assert(point_in_circle(circle, P(R(1, 2), 0)) == PointInCircle::Boundary);\n\
    \    assert(point_in_circle(circle, P(R(1, 2) + R(1, 1000000), 0), 1) ==\n   \
    \        PointInCircle::Outside);\n    assert(on_circle(circle, P(R(1, 2), 0)));\n\
    \    assert(on_circle(circle, Point<int>(0, 0)) == false);\n    assert(circle_relation(circle,\
    \ Circle<R>{P(1, 0), R(1, 2)}) ==\n           CircleRelation::ExternallyTangent);\n\
    \    assert(intersects(circle, circle));\n\n    m1une::matrix::Matrix<R> matrix(2,\
    \ 2);\n    matrix[0][0] = R(1, 2); matrix[0][1] = R(1, 3);\n    matrix[1][0] =\
    \ 1; matrix[1][1] = -1;\n    const auto inverse = m1une::matrix::inverse(matrix);\n\
    \    assert(inverse.has_value());\n    assert(matrix * *inverse == m1une::matrix::Matrix<R>::identity(2));\n\
    }\n\n// Gift wrapping is an independent quadratic hull oracle on scaled integers.\n\
    std::vector<Point<long long>> naive_hull(std::vector<Point<long long>> points)\
    \ {\n    std::sort(points.begin(), points.end());\n    points.erase(std::unique(points.begin(),\
    \ points.end()), points.end());\n    if (points.size() < 2) return points;\n \
    \   std::vector<Point<long long>> hull;\n    int current = 0;\n    do {\n    \
    \    hull.push_back(points[current]);\n        int next = (current + 1) % int(points.size());\n\
    \        for (int i = 0; i < int(points.size()); ++i) {\n            const auto\
    \ turn = cross(points[current], points[next], points[i]);\n            if (turn\
    \ < 0 || (turn == 0 && distance2(points[current], points[next]) <\n          \
    \                              distance2(points[current], points[i]))) next =\
    \ i;\n        }\n        current = next;\n    } while (current != 0);\n    return\
    \ hull;\n}\n\ntemplate <class R>\nvoid randomized_test(int trials) {\n    using\
    \ P = Point<R>;\n    std::uint64_t state = 1307;\n    auto random = [&state]()\
    \ {\n        state ^= state << 7;\n        state ^= state >> 9;\n        return\
    \ state;\n    };\n    for (int trial = 0; trial < trials; ++trial) {\n       \
    \ std::vector<P> points;\n        std::vector<Point<long long>> scaled;\n    \
    \    const int size = int(random() % 20);\n        for (int i = 0; i < size; ++i)\
    \ {\n            const long long x = static_cast<long long>(random() % 41) - 20;\n\
    \            const long long y = static_cast<long long>(random() % 41) - 20;\n\
    \            const int dx = 1 + int(random() % 5), dy = 1 + int(random() % 5);\n\
    \            points.emplace_back(R(x, dx), R(y, dy));\n            scaled.emplace_back(x\
    \ * (60 / dx), y * (60 / dy));\n        }\n        const auto expected_hull =\
    \ naive_hull(scaled);\n        const auto hull = convex_hull(points);\n      \
    \  assert(hull.size() == expected_hull.size());\n        for (std::size_t i =\
    \ 0; i < hull.size(); ++i) {\n            assert(hull[i].x * 60 == expected_hull[i].x);\n\
    \            assert(hull[i].y * 60 == expected_hull[i].y);\n        }\n      \
    \  const auto nearest = closest_pair(points);\n        const auto farthest = farthest_pair(points);\n\
    \        assert(nearest.has_value() == (size >= 2));\n        assert(farthest.has_value()\
    \ == (size >= 2));\n        if (size >= 2) {\n            auto minimum = distance2(scaled[0],\
    \ scaled[1]);\n            auto maximum = minimum;\n            std::pair<int,\
    \ int> nearest_indices(0, 1);\n            for (int i = 0; i < size; ++i) {\n\
    \                for (int j = i + 1; j < size; ++j) {\n                    const\
    \ auto squared = distance2(scaled[i], scaled[j]);\n                    if (squared\
    \ < minimum) {\n                        minimum = squared;\n                 \
    \       nearest_indices = std::pair(i, j);\n                    }\n          \
    \          maximum = std::max(maximum, squared);\n                }\n        \
    \    }\n            assert(nearest->distance_squared * 3600 == static_cast<long\
    \ long>(minimum));\n            assert(std::pair(nearest->first, nearest->second)\
    \ == nearest_indices);\n            assert(farthest->distance_squared * 3600 ==\
    \ static_cast<long long>(maximum));\n        }\n        if (size >= 3) {\n   \
    \         assert(orientation(points[0], points[1], points[2], 1) ==\n        \
    \           orientation(scaled[0], scaled[1], scaled[2]));\n        }\n    }\n\
    }\n\nvoid bigint_precision_test() {\n    const BigInt power(\"1000000000000000000000000000000000000000000000000000000000000\"\
    );\n    const BigFraction base(power);\n    const BigFraction tiny(1, power);\n\
    \    using P = Point<BigFraction>;\n    const P a(base, base), b(base + 1, base),\
    \ c(base, base + tiny);\n    assert(cross(a, b, c) == tiny);\n    assert(orientation(a,\
    \ b, c) == 1);\n    assert(convex_hull(std::vector<P>{a, b, c}).size() == 3);\n\
    \    assert(sign<BigFraction>(tiny, 1) == 1);\n    const Segment<BigFraction>\
    \ singleton{a, a};\n    assert(!on_segment(singleton, c));\n    const Circle<BigFraction>\
    \ circle{P(), 1};\n    assert(!on_circle(circle, P(1 + tiny, 0)));\n    assert(point_in_circle(circle,\
    \ P(1 + tiny, 0)) == PointInCircle::Outside);\n    assert(static_cast<float>(BigFraction(1,\
    \ 2)) == 0.5F);\n    assert(static_cast<double>(BigFraction(1, 2)) == 0.5);\n\
    }\n\n}  // namespace\n\nint main() {\n    fixed_test<Fraction>();\n    fixed_test<BigFraction>();\n\
    \    randomized_test<Fraction>(1000);\n    randomized_test<BigFraction>(100);\n\
    \    bigint_precision_test();\n\n    m1une::utilities::FastInput input;\n    m1une::utilities::FastOutput\
    \ output;\n    int test_count;\n    input >> test_count;\n    while (test_count--)\
    \ {\n        int size;\n        input >> size;\n        std::vector<Point<Fraction>>\
    \ points;\n        points.reserve(size);\n        for (int i = 0; i < size; ++i)\
    \ {\n            long long x, y;\n            input >> x >> y;\n            points.emplace_back(Fraction(x,\
    \ 2), Fraction(y, 2));\n        }\n        const auto hull = convex_hull(std::move(points));\n\
    \        output << hull.size() << '\\n';\n        for (const auto& point : hull)\
    \ {\n            output << (point.x * 2).numerator() << ' ' << (point.y * 2).numerator()\
    \ << '\\n';\n        }\n    }\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/static_convex_hull\"\n\n\
    // Include geometry first to check that support does not depend on include order.\n\
    #include \"../../geometry/all.hpp\"\n#include \"../../math/rational.hpp\"\n#include\
    \ \"../../math/matrix/linear_algebra.hpp\"\n#include \"../../utilities/bigint.hpp\"\
    \n#include \"../../utilities/fast_io.hpp\"\n\n#include <algorithm>\n#include <cassert>\n\
    #include <cmath>\n#include <cstdint>\n#include <string>\n#include <type_traits>\n\
    #include <utility>\n#include <vector>\n\nnamespace {\n\nusing namespace m1une::geometry;\n\
    using Fraction = m1une::math::Rational<>;\nusing BigInt = m1une::utilities::BigInt;\n\
    using BigFraction = m1une::math::Rational<BigInt>;\n\nstatic_assert(Coordinate<Fraction>\
    \ && ExactCoordinate<Fraction>);\nstatic_assert(Coordinate<BigFraction> && ExactCoordinate<BigFraction>);\n\
    static_assert(!Coordinate<bool> && !Coordinate<std::string>);\nstatic_assert(!ExactCoordinate<double>);\n\
    static_assert(std::same_as<wide_type<Fraction>, Fraction>);\nstatic_assert(std::same_as<wide_type<BigFraction>,\
    \ BigFraction>);\nstatic_assert(std::same_as<wide_type<long long>, __int128_t>);\n\
    static_assert(std::same_as<wide_type<float>, long double>);\nstatic_assert(std::same_as<std::common_type_t<Fraction,\
    \ int>, Fraction>);\nstatic_assert(std::same_as<std::common_type_t<Fraction, double>,\
    \ long double>);\nstatic_assert(std::same_as<std::common_type_t<float, BigFraction>,\
    \ long double>);\nstatic_assert(!std::convertible_to<Fraction, double>);\nstatic_assert(static_cast<float>(Fraction(1,\
    \ 2)) == 0.5F);\nstatic_assert(static_cast<double>(Fraction(1, 2)) == 0.5);\n\
    static_assert(orientation(Point<Fraction>(0, 0), Point<Fraction>(1, 0),\n    \
    \                      Point<Fraction>(0, Fraction(1, 1000000000000000LL))) ==\
    \ 1);\n\ntemplate <class R>\nvoid fixed_test() {\n    using P = Point<R>;\n  \
    \  const P origin;\n    const P half(R(1, 2), R(1, 2));\n    assert(dot(half,\
    \ half) == R(1, 2));\n    assert(cross(P(R(1, 2), 0), P(0, R(1, 3))) == R(1, 6));\n\
    \    assert(distance2(origin, half) == R(1, 2));\n    assert(half * 2 == P(1,\
    \ 1));\n    assert(2 * half == P(1, 1));\n    assert(half / 2 == P(R(1, 4), R(1,\
    \ 4)));\n    assert(half * R(2, 3) == P(R(1, 3), R(1, 3)));\n    assert(R(2, 3)\
    \ * half == P(R(1, 3), R(1, 3)));\n    assert(half / R(2, 3) == P(R(3, 4), R(3,\
    \ 4)));\n    assert((half * 0.5L == Point<long double>(0.25L, 0.25L)));\n    assert((Point<int>(1,\
    \ 2) * R(1, 2) == P(R(1, 2), 1)));\n    assert((Point<float>(half) == Point<float>(0.5F,\
    \ 0.5F)));\n    assert((Point<double>(half) == Point<double>(0.5, 0.5)));\n  \
    \  assert((internal_division_point(origin, P(1, 1), R(1, 2), R(1, 2)) ==\n   \
    \         Point<long double>(0.5L, 0.5L)));\n    assert((external_division_point(origin,\
    \ P(1, 1), R(1, 2), R(1, 4)) ==\n            Point<long double>(2, 2)));\n\n \
    \   const Segment<R> singleton{half, half};\n    assert(on_segment(singleton,\
    \ half));\n    assert(!on_segment(singleton, half + P(R(1, 1000000), 0), 1));\n\
    \    const Segment<R> diagonal{origin, P(1, 1)};\n    const Segment<R> other{P(0,\
    \ 1), P(1, 0)};\n    assert(intersects(diagonal, other));\n    assert(linear_intersection(diagonal,\
    \ other).kind == LinearIntersectionKind::Point);\n    const Ray<R> ray{origin,\
    \ half};\n    assert(on_ray(ray, P(1, 1)) && !on_ray(ray, P(-1, -1)));\n    assert(intersects(ray,\
    \ other));\n    const Line<R> horizontal{origin, P(1, 0)};\n    const Line<R>\
    \ vertical{origin, P(0, 1)};\n    assert(orthogonal(horizontal, vertical));\n\
    \    assert(parallel(horizontal, Line<R>{P(0, 1), P(1, 1)}));\n    const Line<R>\
    \ bisector = perpendicular_bisector(origin, P(1, 0));\n    assert(on_line(bisector,\
    \ P(R(1, 2), 0)));\n    assert(on_line(bisector, half));\n\n    const std::vector<P>\
    \ square{origin, P(1, 0), P(1, 1), P(0, 1)};\n    const std::vector<P> points{origin,\
    \ P(1, 0), P(1, 1), P(0, 1), half};\n    assert(convex_hull(points) == square);\n\
    \    assert(polygon_area2(square) == 2);\n    assert(point_in_polygon(square,\
    \ half) == PointInPolygon::Inside);\n    const ConvexPolygon<R> polygon(square);\n\
    \    assert(polygon.contains(half) == PointInPolygon::Inside);\n    assert(convex_layers(points)\
    \ == std::vector<int>({1, 1, 1, 1, 2}));\n    assert(minkowski_sum(square, square).size()\
    \ == 4);\n    assert(convex_decomposition(square)->size() == 1);\n    assert(steiner_convex_decomposition(square)->size()\
    \ == 1);\n    const std::vector<P> concave{\n        origin, P(1, 0), P(1, R(1,\
    \ 2)), P(R(1, 2), R(1, 2)),\n        P(R(1, 2), 1), P(0, 1)\n    };\n    const\
    \ auto minimum_decomposition = minimum_convex_decomposition(concave);\n    assert(minimum_decomposition.has_value()\
    \ && minimum_decomposition->size() == 2);\n    R total_area = 0;\n    for (const\
    \ auto& piece : *minimum_decomposition) {\n        assert(is_convex_polygon(piece));\n\
    \        total_area += polygon_area2(piece);\n    }\n    assert(total_area ==\
    \ polygon_area2(concave));\n    const CountPointsInTriangle<R> counter(square,\
    \ std::vector<P>{P(R(3, 4), R(1, 4))});\n    assert(counter.query(0, 1, 2) ==\
    \ 1);\n    assert(manhattan_mst(square).cost == 3);\n    assert(euclidean_mst(square).cost\
    \ == 3);\n    assert(delaunay_triangulation(square).triangles.size() == 2);\n\
    \    assert(voronoi_diagram(square).edges.size() > 0);\n    assert(minimum_enclosing_circle(square)->support.size()\
    \ == 2);\n    std::vector<P> fractional_square = square;\n    for (P& point :\
    \ fractional_square) point = point / R(3);\n    assert(manhattan_mst(fractional_square).cost\
    \ == 1);\n    assert(std::fabs(euclidean_mst(fractional_square).cost - 1) < 1e-12L);\n\
    \    assert(delaunay_triangulation(fractional_square).triangles.size() == 2);\n\
    \    assert(!voronoi_diagram(fractional_square).edges.empty());\n\n    const std::vector<Segment<R>>\
    \ segments{\n        Segment<R>{P(R(1, 2), 0), P(R(1, 2), 1)},\n        Segment<R>{P(0,\
    \ R(1, 2)), P(1, R(1, 2))}\n    };\n    assert(manhattan_segment_intersections(segments)\
    \ == 1);\n    assert(manhattan_segment_intersection_points(segments) == std::vector<P>{half});\n\
    \    const std::vector<AxisAlignedRectangle<R>> rectangles{\n        AxisAlignedRectangle<R>(0,\
    \ R(1, 2), 0, 1),\n        AxisAlignedRectangle<R>(R(1, 4), 1, 0, 1)\n    };\n\
    \    assert(rectangle_union_area(rectangles) == 1);\n\n    const Circle<R> circle{origin,\
    \ R(1, 2)};\n    assert(point_in_circle(circle, P(R(1, 2), 0)) == PointInCircle::Boundary);\n\
    \    assert(point_in_circle(circle, P(R(1, 2) + R(1, 1000000), 0), 1) ==\n   \
    \        PointInCircle::Outside);\n    assert(on_circle(circle, P(R(1, 2), 0)));\n\
    \    assert(on_circle(circle, Point<int>(0, 0)) == false);\n    assert(circle_relation(circle,\
    \ Circle<R>{P(1, 0), R(1, 2)}) ==\n           CircleRelation::ExternallyTangent);\n\
    \    assert(intersects(circle, circle));\n\n    m1une::matrix::Matrix<R> matrix(2,\
    \ 2);\n    matrix[0][0] = R(1, 2); matrix[0][1] = R(1, 3);\n    matrix[1][0] =\
    \ 1; matrix[1][1] = -1;\n    const auto inverse = m1une::matrix::inverse(matrix);\n\
    \    assert(inverse.has_value());\n    assert(matrix * *inverse == m1une::matrix::Matrix<R>::identity(2));\n\
    }\n\n// Gift wrapping is an independent quadratic hull oracle on scaled integers.\n\
    std::vector<Point<long long>> naive_hull(std::vector<Point<long long>> points)\
    \ {\n    std::sort(points.begin(), points.end());\n    points.erase(std::unique(points.begin(),\
    \ points.end()), points.end());\n    if (points.size() < 2) return points;\n \
    \   std::vector<Point<long long>> hull;\n    int current = 0;\n    do {\n    \
    \    hull.push_back(points[current]);\n        int next = (current + 1) % int(points.size());\n\
    \        for (int i = 0; i < int(points.size()); ++i) {\n            const auto\
    \ turn = cross(points[current], points[next], points[i]);\n            if (turn\
    \ < 0 || (turn == 0 && distance2(points[current], points[next]) <\n          \
    \                              distance2(points[current], points[i]))) next =\
    \ i;\n        }\n        current = next;\n    } while (current != 0);\n    return\
    \ hull;\n}\n\ntemplate <class R>\nvoid randomized_test(int trials) {\n    using\
    \ P = Point<R>;\n    std::uint64_t state = 1307;\n    auto random = [&state]()\
    \ {\n        state ^= state << 7;\n        state ^= state >> 9;\n        return\
    \ state;\n    };\n    for (int trial = 0; trial < trials; ++trial) {\n       \
    \ std::vector<P> points;\n        std::vector<Point<long long>> scaled;\n    \
    \    const int size = int(random() % 20);\n        for (int i = 0; i < size; ++i)\
    \ {\n            const long long x = static_cast<long long>(random() % 41) - 20;\n\
    \            const long long y = static_cast<long long>(random() % 41) - 20;\n\
    \            const int dx = 1 + int(random() % 5), dy = 1 + int(random() % 5);\n\
    \            points.emplace_back(R(x, dx), R(y, dy));\n            scaled.emplace_back(x\
    \ * (60 / dx), y * (60 / dy));\n        }\n        const auto expected_hull =\
    \ naive_hull(scaled);\n        const auto hull = convex_hull(points);\n      \
    \  assert(hull.size() == expected_hull.size());\n        for (std::size_t i =\
    \ 0; i < hull.size(); ++i) {\n            assert(hull[i].x * 60 == expected_hull[i].x);\n\
    \            assert(hull[i].y * 60 == expected_hull[i].y);\n        }\n      \
    \  const auto nearest = closest_pair(points);\n        const auto farthest = farthest_pair(points);\n\
    \        assert(nearest.has_value() == (size >= 2));\n        assert(farthest.has_value()\
    \ == (size >= 2));\n        if (size >= 2) {\n            auto minimum = distance2(scaled[0],\
    \ scaled[1]);\n            auto maximum = minimum;\n            std::pair<int,\
    \ int> nearest_indices(0, 1);\n            for (int i = 0; i < size; ++i) {\n\
    \                for (int j = i + 1; j < size; ++j) {\n                    const\
    \ auto squared = distance2(scaled[i], scaled[j]);\n                    if (squared\
    \ < minimum) {\n                        minimum = squared;\n                 \
    \       nearest_indices = std::pair(i, j);\n                    }\n          \
    \          maximum = std::max(maximum, squared);\n                }\n        \
    \    }\n            assert(nearest->distance_squared * 3600 == static_cast<long\
    \ long>(minimum));\n            assert(std::pair(nearest->first, nearest->second)\
    \ == nearest_indices);\n            assert(farthest->distance_squared * 3600 ==\
    \ static_cast<long long>(maximum));\n        }\n        if (size >= 3) {\n   \
    \         assert(orientation(points[0], points[1], points[2], 1) ==\n        \
    \           orientation(scaled[0], scaled[1], scaled[2]));\n        }\n    }\n\
    }\n\nvoid bigint_precision_test() {\n    const BigInt power(\"1000000000000000000000000000000000000000000000000000000000000\"\
    );\n    const BigFraction base(power);\n    const BigFraction tiny(1, power);\n\
    \    using P = Point<BigFraction>;\n    const P a(base, base), b(base + 1, base),\
    \ c(base, base + tiny);\n    assert(cross(a, b, c) == tiny);\n    assert(orientation(a,\
    \ b, c) == 1);\n    assert(convex_hull(std::vector<P>{a, b, c}).size() == 3);\n\
    \    assert(sign<BigFraction>(tiny, 1) == 1);\n    const Segment<BigFraction>\
    \ singleton{a, a};\n    assert(!on_segment(singleton, c));\n    const Circle<BigFraction>\
    \ circle{P(), 1};\n    assert(!on_circle(circle, P(1 + tiny, 0)));\n    assert(point_in_circle(circle,\
    \ P(1 + tiny, 0)) == PointInCircle::Outside);\n    assert(static_cast<float>(BigFraction(1,\
    \ 2)) == 0.5F);\n    assert(static_cast<double>(BigFraction(1, 2)) == 0.5);\n\
    }\n\n}  // namespace\n\nint main() {\n    fixed_test<Fraction>();\n    fixed_test<BigFraction>();\n\
    \    randomized_test<Fraction>(1000);\n    randomized_test<BigFraction>(100);\n\
    \    bigint_precision_test();\n\n    m1une::utilities::FastInput input;\n    m1une::utilities::FastOutput\
    \ output;\n    int test_count;\n    input >> test_count;\n    while (test_count--)\
    \ {\n        int size;\n        input >> size;\n        std::vector<Point<Fraction>>\
    \ points;\n        points.reserve(size);\n        for (int i = 0; i < size; ++i)\
    \ {\n            long long x, y;\n            input >> x >> y;\n            points.emplace_back(Fraction(x,\
    \ 2), Fraction(y, 2));\n        }\n        const auto hull = convex_hull(std::move(points));\n\
    \        output << hull.size() << '\\n';\n        for (const auto& point : hull)\
    \ {\n            output << (point.x * 2).numerator() << ' ' << (point.y * 2).numerator()\
    \ << '\\n';\n        }\n    }\n}\n"
  dependsOn:
  - geometry/all.hpp
  - geometry/all_furthest_neighbors.hpp
  - convex/monge/smawk.hpp
  - geometry/point.hpp
  - geometry/detail/floating_predicate.hpp
  - geometry/angle_sort.hpp
  - geometry/circle.hpp
  - geometry/linear.hpp
  - geometry/circle_coverage_areas.hpp
  - geometry/circle_union_area.hpp
  - geometry/closest_pair.hpp
  - geometry/convex_decomposition.hpp
  - utilities/int256.hpp
  - utilities/detail/fixed_int.hpp
  - utilities/int512.hpp
  - geometry/polygon.hpp
  - geometry/convex_hull.hpp
  - geometry/convex_layers.hpp
  - geometry/convex_polygon.hpp
  - geometry/half_plane_intersection.hpp
  - geometry/minkowski_sum.hpp
  - geometry/detail/convex_polygon_normalize.hpp
  - geometry/point.hpp
  - geometry/count_points_in_triangle.hpp
  - geometry/delaunay_triangulation.hpp
  - geometry/euclidean_mst.hpp
  - ds/dsu/dsu.hpp
  - geometry/farthest_pair.hpp
  - geometry/lattice_point_count.hpp
  - utilities/bigint.hpp
  - math/fps/convolution.hpp
  - math/fps/internal/ntt998_faster.hpp
  - math/modint.hpp
  - geometry/manhattan_mst.hpp
  - geometry/manhattan_segment_intersections.hpp
  - ds/range_query/fenwick_tree.hpp
  - ds/detail/fenwick_value.hpp
  - geometry/minimum_enclosing_circle.hpp
  - geometry/perpendicular_bisector.hpp
  - geometry/rectangle_union_area.hpp
  - geometry/steiner_convex_decomposition.hpp
  - geometry/voronoi_diagram.hpp
  - math/rational.hpp
  - math/matrix/linear_algebra.hpp
  - math/matrix/matrix.hpp
  - utilities/bigint.hpp
  - utilities/fast_io.hpp
  isVerificationFile: true
  path: verify/geometry/rational.test.cpp
  requiredBy: []
  timestamp: '2026-12-25 01:10:31+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/geometry/rational.test.cpp
layout: document
redirect_from:
- /verify/verify/geometry/rational.test.cpp
- /verify/verify/geometry/rational.test.cpp.html
title: verify/geometry/rational.test.cpp
---
