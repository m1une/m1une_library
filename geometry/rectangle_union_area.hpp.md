---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: geometry/detail/floating_predicate.hpp
    title: geometry/detail/floating_predicate.hpp
  - icon: ':heavy_check_mark:'
    path: geometry/point.hpp
    title: 2D Point and Predicates
  _extendedRequiredBy:
  - icon: ':heavy_check_mark:'
    path: geometry/all.hpp
    title: Geometry Bundle
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/geometry/centroid.test.cpp
    title: verify/geometry/centroid.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/geometry/geometry_algorithms.test.cpp
    title: verify/geometry/geometry_algorithms.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/geometry/point_data.test.cpp
    title: verify/geometry/point_data.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/geometry/rational.test.cpp
    title: verify/geometry/rational.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/geometry/rectangle_union_area.test.cpp
    title: verify/geometry/rectangle_union_area.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 1 \"geometry/rectangle_union_area.hpp\"\n\n\n\n#line 1 \"geometry/point.hpp\"\
    \n\n\n\n#include <cmath>\n#include <concepts>\n#include <cassert>\n#include <type_traits>\n\
    #include <utility>\n#include <vector>\n\n#line 1 \"geometry/detail/floating_predicate.hpp\"\
    \n\n\n\nnamespace m1une {\nnamespace geometry {\nnamespace predicate_detail {\n\
    \ntemplate <typename T>\nconstexpr T absolute(T value) {\n    return value < T(0)\
    \ ? -value : value;\n}\n\ntemplate <typename T>\nconstexpr T max_value(T first,\
    \ T second) {\n    return first < second ? second : first;\n}\n\ntemplate <typename\
    \ T>\nconstexpr T vector_scale(T x, T y) {\n    return max_value(absolute(x),\
    \ absolute(y));\n}\n\ntemplate <bool Exact, typename T>\nconstexpr int scaled_sign(T\
    \ value, T scale, long double eps) {\n    if constexpr (Exact) {\n        return\
    \ (value > T(0)) - (value < T(0));\n    } else {\n        const T tolerance =\
    \ T(eps) * scale;\n        return (value > tolerance) - (value < -tolerance);\n\
    \    }\n}\n\ntemplate <bool Exact, typename T>\nconstexpr T determinant_scale(T\
    \ ax, T ay, T bx, T by) {\n    if constexpr (Exact) {\n        return T(0);\n\
    \    } else {\n        return vector_scale(ax, ay) * vector_scale(bx, by);\n \
    \   }\n}\n\ntemplate <bool Exact, typename T>\nconstexpr int determinant_sign(\n\
    \    T ax,\n    T ay,\n    T bx,\n    T by,\n    long double eps\n) {\n    const\
    \ T determinant = ax * by - ay * bx;\n    return scaled_sign<Exact>(\n       \
    \ determinant,\n        determinant_scale<Exact>(ax, ay, bx, by),\n        eps\n\
    \    );\n}\n\ntemplate <bool Exact, typename T>\nconstexpr int orientation_sign(\n\
    \    T direction_x,\n    T direction_y,\n    T offset_x,\n    T offset_y,\n  \
    \  long double eps\n) {\n    const T determinant =\n        direction_x * offset_y\
    \ - direction_y * offset_x;\n    T scale = T(0);\n    if constexpr (!Exact) {\n\
    \        const T direction_scale =\n            vector_scale(direction_x, direction_y);\n\
    \        scale = direction_scale * max_value(\n            direction_scale,\n\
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
    \    );\n}\n\n}  // namespace geometry\n}  // namespace m1une\n\n\n#line 5 \"\
    geometry/rectangle_union_area.hpp\"\n\n#include <algorithm>\n#include <bit>\n\
    #line 11 \"geometry/rectangle_union_area.hpp\"\n\nnamespace m1une {\nnamespace\
    \ geometry {\n\ntemplate <Coordinate T>\nstruct AxisAlignedRectangle {\n    T\
    \ left;\n    T right;\n    T bottom;\n    T top;\n\n    constexpr AxisAlignedRectangle()\n\
    \        : left(0), right(0), bottom(0), top(0) {}\n\n    constexpr AxisAlignedRectangle(\n\
    \        T left_value,\n        T right_value,\n        T bottom_value,\n    \
    \    T top_value\n    )\n        : left(left_value),\n          right(right_value),\n\
    \          bottom(bottom_value),\n          top(top_value) {}\n\n    friend constexpr\
    \ bool operator==(\n        const AxisAlignedRectangle&,\n        const AxisAlignedRectangle&\n\
    \    ) = default;\n};\n\ntemplate <Coordinate T>\nstruct RectangleUnionStats {\n\
    \    wide_type<T> area = 0;\n    wide_type<T> perimeter = 0;\n    int max_overlap\
    \ = 0;\n};\n\nnamespace rectangle_union_area_detail {\n\ntemplate <Coordinate\
    \ T>\nstruct Event {\n    T x;\n    T bottom;\n    T top;\n    int delta;\n\n\
    \    Event(T x_value, T bottom_value, T top_value, int delta_value)\n        :\
    \ x(x_value),\n          bottom(bottom_value),\n          top(top_value),\n  \
    \        delta(delta_value) {}\n};\n\ntemplate <Coordinate T, bool TrackBoundary>\n\
    struct CoveredLengthTree {\n    struct Profile {\n        int runs = 0, maximum\
    \ = 0;\n        bool left = false, right = false;\n    };\n    struct Empty {};\n\
    \    using Wide = wide_type<T>;\n\n    int interval_count;\n    const std::vector<T>&\
    \ coordinates;\n    std::vector<int> cover;\n    std::vector<Wide> covered;\n\
    \    [[no_unique_address]] std::conditional_t<TrackBoundary, std::vector<Profile>,\
    \ Empty> profile;\n\n    explicit CoveredLengthTree(const std::vector<T>& values)\n\
    \        : interval_count(std::max(0, int(values.size()) - 1)),\n          coordinates(values),\n\
    \          cover(2 * std::bit_ceil(unsigned(interval_count)), 0),\n          covered(cover.size(),\
    \ Wide(0)) {\n        if constexpr (TrackBoundary) profile.resize(cover.size());\n\
    \    }\n\n    void pull(int node, int left, int right) {\n        if (cover[node]\
    \ > 0) {\n            covered[node] =\n                Wide(coordinates[right])\
    \ - Wide(coordinates[left]);\n        } else if (right - left == 1) {\n      \
    \      covered[node] = 0;\n        } else {\n            covered[node] = covered[2\
    \ * node] + covered[2 * node + 1];\n        }\n        if constexpr (TrackBoundary)\
    \ {\n            auto& p = profile[node];\n            p.maximum = cover[node];\n\
    \            p.runs = int(cover[node] > 0);\n            p.left = p.right = cover[node]\
    \ > 0;\n            if (right - left == 1) return;\n            const auto& a\
    \ = profile[2 * node];\n            const auto& b = profile[2 * node + 1];\n \
    \           p.maximum += std::max(a.maximum, b.maximum);\n            if (cover[node]\
    \ == 0) {\n                p.runs = a.runs + b.runs - int(a.right && b.left);\n\
    \                p.left = a.left;\n                p.right = b.right;\n      \
    \      }\n        }\n    }\n\n    void add(\n        int query_left,\n       \
    \ int query_right,\n        int delta,\n        int node,\n        int left,\n\
    \        int right\n    ) {\n        if (query_right <= left || right <= query_left)\
    \ return;\n        if (query_left <= left && right <= query_right) {\n       \
    \     cover[node] += delta;\n            assert(cover[node] >= 0);\n         \
    \   pull(node, left, right);\n            return;\n        }\n        int middle\
    \ = (left + right) / 2;\n        add(query_left, query_right, delta, 2 * node,\
    \ left, middle);\n        add(\n            query_left,\n            query_right,\n\
    \            delta,\n            2 * node + 1,\n            middle,\n        \
    \    right\n        );\n        pull(node, left, right);\n    }\n\n    void add(int\
    \ left, int right, int delta) {\n        if (left >= right) return;\n        assert(0\
    \ <= left && left < right && right <= interval_count);\n        add(left, right,\
    \ delta, 1, 0, interval_count);\n    }\n\n    Wide length() const {\n        return\
    \ interval_count == 0 ? Wide(0) : covered[1];\n    }\n};\n\ntemplate <bool TrackBoundary,\
    \ Coordinate T>\nRectangleUnionStats<T> sweep(\n    const std::vector<AxisAlignedRectangle<T>>&\
    \ rectangles\n) {\n    using Wide = wide_type<T>;\n    RectangleUnionStats<T>\
    \ result;\n\n    std::vector<Event<T>> events;\n    std::vector<T> y_coordinates;\n\
    \    events.reserve(2 * rectangles.size());\n    y_coordinates.reserve(2 * rectangles.size());\n\
    \    for (const AxisAlignedRectangle<T>& rectangle : rectangles) {\n        assert(rectangle.left\
    \ <= rectangle.right);\n        assert(rectangle.bottom <= rectangle.top);\n \
    \       if (\n            rectangle.left == rectangle.right ||\n            rectangle.bottom\
    \ == rectangle.top\n        ) {\n            continue;\n        }\n        events.emplace_back(\n\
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
    }\n\n}  // namespace geometry\n}  // namespace m1une\n\n\n"
  code: "#ifndef M1UNE_GEOMETRY_RECTANGLE_UNION_AREA_HPP\n#define M1UNE_GEOMETRY_RECTANGLE_UNION_AREA_HPP\
    \ 1\n\n#include \"point.hpp\"\n\n#include <algorithm>\n#include <bit>\n#include\
    \ <cassert>\n#include <type_traits>\n#include <vector>\n\nnamespace m1une {\n\
    namespace geometry {\n\ntemplate <Coordinate T>\nstruct AxisAlignedRectangle {\n\
    \    T left;\n    T right;\n    T bottom;\n    T top;\n\n    constexpr AxisAlignedRectangle()\n\
    \        : left(0), right(0), bottom(0), top(0) {}\n\n    constexpr AxisAlignedRectangle(\n\
    \        T left_value,\n        T right_value,\n        T bottom_value,\n    \
    \    T top_value\n    )\n        : left(left_value),\n          right(right_value),\n\
    \          bottom(bottom_value),\n          top(top_value) {}\n\n    friend constexpr\
    \ bool operator==(\n        const AxisAlignedRectangle&,\n        const AxisAlignedRectangle&\n\
    \    ) = default;\n};\n\ntemplate <Coordinate T>\nstruct RectangleUnionStats {\n\
    \    wide_type<T> area = 0;\n    wide_type<T> perimeter = 0;\n    int max_overlap\
    \ = 0;\n};\n\nnamespace rectangle_union_area_detail {\n\ntemplate <Coordinate\
    \ T>\nstruct Event {\n    T x;\n    T bottom;\n    T top;\n    int delta;\n\n\
    \    Event(T x_value, T bottom_value, T top_value, int delta_value)\n        :\
    \ x(x_value),\n          bottom(bottom_value),\n          top(top_value),\n  \
    \        delta(delta_value) {}\n};\n\ntemplate <Coordinate T, bool TrackBoundary>\n\
    struct CoveredLengthTree {\n    struct Profile {\n        int runs = 0, maximum\
    \ = 0;\n        bool left = false, right = false;\n    };\n    struct Empty {};\n\
    \    using Wide = wide_type<T>;\n\n    int interval_count;\n    const std::vector<T>&\
    \ coordinates;\n    std::vector<int> cover;\n    std::vector<Wide> covered;\n\
    \    [[no_unique_address]] std::conditional_t<TrackBoundary, std::vector<Profile>,\
    \ Empty> profile;\n\n    explicit CoveredLengthTree(const std::vector<T>& values)\n\
    \        : interval_count(std::max(0, int(values.size()) - 1)),\n          coordinates(values),\n\
    \          cover(2 * std::bit_ceil(unsigned(interval_count)), 0),\n          covered(cover.size(),\
    \ Wide(0)) {\n        if constexpr (TrackBoundary) profile.resize(cover.size());\n\
    \    }\n\n    void pull(int node, int left, int right) {\n        if (cover[node]\
    \ > 0) {\n            covered[node] =\n                Wide(coordinates[right])\
    \ - Wide(coordinates[left]);\n        } else if (right - left == 1) {\n      \
    \      covered[node] = 0;\n        } else {\n            covered[node] = covered[2\
    \ * node] + covered[2 * node + 1];\n        }\n        if constexpr (TrackBoundary)\
    \ {\n            auto& p = profile[node];\n            p.maximum = cover[node];\n\
    \            p.runs = int(cover[node] > 0);\n            p.left = p.right = cover[node]\
    \ > 0;\n            if (right - left == 1) return;\n            const auto& a\
    \ = profile[2 * node];\n            const auto& b = profile[2 * node + 1];\n \
    \           p.maximum += std::max(a.maximum, b.maximum);\n            if (cover[node]\
    \ == 0) {\n                p.runs = a.runs + b.runs - int(a.right && b.left);\n\
    \                p.left = a.left;\n                p.right = b.right;\n      \
    \      }\n        }\n    }\n\n    void add(\n        int query_left,\n       \
    \ int query_right,\n        int delta,\n        int node,\n        int left,\n\
    \        int right\n    ) {\n        if (query_right <= left || right <= query_left)\
    \ return;\n        if (query_left <= left && right <= query_right) {\n       \
    \     cover[node] += delta;\n            assert(cover[node] >= 0);\n         \
    \   pull(node, left, right);\n            return;\n        }\n        int middle\
    \ = (left + right) / 2;\n        add(query_left, query_right, delta, 2 * node,\
    \ left, middle);\n        add(\n            query_left,\n            query_right,\n\
    \            delta,\n            2 * node + 1,\n            middle,\n        \
    \    right\n        );\n        pull(node, left, right);\n    }\n\n    void add(int\
    \ left, int right, int delta) {\n        if (left >= right) return;\n        assert(0\
    \ <= left && left < right && right <= interval_count);\n        add(left, right,\
    \ delta, 1, 0, interval_count);\n    }\n\n    Wide length() const {\n        return\
    \ interval_count == 0 ? Wide(0) : covered[1];\n    }\n};\n\ntemplate <bool TrackBoundary,\
    \ Coordinate T>\nRectangleUnionStats<T> sweep(\n    const std::vector<AxisAlignedRectangle<T>>&\
    \ rectangles\n) {\n    using Wide = wide_type<T>;\n    RectangleUnionStats<T>\
    \ result;\n\n    std::vector<Event<T>> events;\n    std::vector<T> y_coordinates;\n\
    \    events.reserve(2 * rectangles.size());\n    y_coordinates.reserve(2 * rectangles.size());\n\
    \    for (const AxisAlignedRectangle<T>& rectangle : rectangles) {\n        assert(rectangle.left\
    \ <= rectangle.right);\n        assert(rectangle.bottom <= rectangle.top);\n \
    \       if (\n            rectangle.left == rectangle.right ||\n            rectangle.bottom\
    \ == rectangle.top\n        ) {\n            continue;\n        }\n        events.emplace_back(\n\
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
    }\n\n}  // namespace geometry\n}  // namespace m1une\n\n#endif  // M1UNE_GEOMETRY_RECTANGLE_UNION_AREA_HPP\n"
  dependsOn:
  - geometry/point.hpp
  - geometry/detail/floating_predicate.hpp
  isVerificationFile: false
  path: geometry/rectangle_union_area.hpp
  requiredBy:
  - geometry/all.hpp
  timestamp: '2026-12-24 15:15:53+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/geometry/rectangle_union_area.test.cpp
  - verify/geometry/point_data.test.cpp
  - verify/geometry/geometry_algorithms.test.cpp
  - verify/geometry/centroid.test.cpp
  - verify/geometry/rational.test.cpp
documentation_of: geometry/rectangle_union_area.hpp
layout: document
title: Union of Axis-Aligned Rectangles
---

## Overview

`rectangle_union_area` returns the area covered by at least one axis-aligned
rectangle. Overlaps are counted once. Coordinates may be negative, rectangles
may touch, and zero-width or zero-height rectangles contribute no area.

The implementation sweeps rectangle edges from left to right. A segment tree
over compressed y-coordinates maintains the total y-length currently covered.
Between consecutive x-events, that length is multiplied by the x-distance.

## Interface

```cpp
template <Coordinate T>
struct AxisAlignedRectangle {
    T left;
    T right;
    T bottom;
    T top;
};

template <Coordinate T>
wide_type<T> rectangle_union_area(
    const std::vector<AxisAlignedRectangle<T>>& rectangles
);
```

| Member / Function | Complexity | Description |
| --- | --- | --- |
| `AxisAlignedRectangle<T>()` | $O(1)$ | Constructs a zero-area rectangle at the origin. |
| `AxisAlignedRectangle<T>(T left_value, T right_value, T bottom_value, T top_value)` | $O(1)$ | Constructs `[left, right]` by `[bottom, top]`. |
| `wide_type<T> rectangle_union_area(const std::vector<AxisAlignedRectangle<T>>& rectangles)` | $O(N\log N)$ time and $O(N)$ memory | Returns the union area without modifying the input. |

The constructor coordinates must satisfy `left <= right` and `bottom <= top`.
This is checked when the area is calculated. Boundary inclusion does not affect
area. The sweep treats rectangles as half-open.

For integral `T` calculations use signed `__int128_t`. Floating-point inputs
use `long double`, and custom coordinate types retain their own arithmetic.
All spans, products and totals must fit that type.

## Example

```cpp
#include "geometry/rectangle_union_area.hpp"

#include <iostream>
#include <vector>

int main() {
    using Rectangle = m1une::geometry::AxisAlignedRectangle<long long>;
    std::vector<Rectangle> rectangles;
    rectangles.emplace_back(0, 4, 0, 3);
    rectangles.emplace_back(2, 6, 1, 5);

    long long area = static_cast<long long>(
        m1une::geometry::rectangle_union_area(rectangles)
    );
    std::cout << area << "\n"; // 24
}
```

## Perimeter and maximum overlap

`RectangleUnionStats<T>` has `wide_type<T> area`, `wide_type<T> perimeter`
and `int max_overlap`. Perimeter includes holes and excludes shared edges.
Maximum overlap counts multiplicities on regions of positive area, so merely
touching along an edge or corner does not increase it. Ignore zero-area
rectangles. All three fields are zero for an empty union.

Each covered run contributes two horizontal sides. At a shared x-coordinate,
apply all entering events before the leaving events. This counts exactly the
vertical sides where coverage changes. Check maximum overlap between groups
of events. Extra profile arrays are allocated only for this call. Space is $O(N)$.

| Signature | Behavior | Time |
| --- | --- | --- |
| `RectangleUnionStats<T> rectangle_union_stats(const std::vector<AxisAlignedRectangle<T>>& rectangles)` | Compute all three values without modifying the input. | $O(N\log(N+1))$ |

<!-- verify-run -->
```cpp
#include "geometry/rectangle_union_area.hpp"
#include <cassert>
int main() {
    using namespace m1une::geometry;
    std::vector<AxisAlignedRectangle<int>> boxes;
    boxes.emplace_back(0, 3, 0, 2);
    boxes.emplace_back(2, 4, 0, 2);
    boxes.emplace_back(4, 5, 0, 2);
    auto stats = rectangle_union_stats(boxes);
    assert(stats.area == 10 && stats.perimeter == 14 && stats.max_overlap == 2);
}
```
