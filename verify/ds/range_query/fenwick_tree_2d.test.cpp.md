---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: ds/detail/fenwick_value.hpp
    title: ds/detail/fenwick_value.hpp
  - icon: ':heavy_check_mark:'
    path: ds/range_query/dense_fenwick_tree_2d.hpp
    title: Dense Fenwick Tree 2D
  - icon: ':heavy_check_mark:'
    path: ds/range_query/fenwick_tree_2d.hpp
    title: Fenwick Tree 2D
  - icon: ':heavy_check_mark:'
    path: utilities/fast_io.hpp
    title: Fast IO
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/point_add_rectangle_sum
    links:
    - https://judge.yosupo.jp/problem/point_add_rectangle_sum
  bundledCode: "#line 1 \"verify/ds/range_query/fenwick_tree_2d.test.cpp\"\n#define\
    \ PROBLEM \"https://judge.yosupo.jp/problem/point_add_rectangle_sum\"\n\n#include\
    \ <algorithm>\n#include <limits>\n#include <random>\n#line 1 \"ds/range_query/dense_fenwick_tree_2d.hpp\"\
    \n\n\n\n#include <cassert>\n#include <cstddef>\n#include <vector>\n\n#line 1 \"\
    ds/detail/fenwick_value.hpp\"\n\n\n\n#include <type_traits>\n\nnamespace m1une::ds::detail\
    \ {\n\n// Signed Fenwick cells and partial sums can exceed T before cancellation.\n\
    // Compute modulo 2^w and convert back to T only at the public boundary.\ntemplate\
    \ <class T, bool = std::is_integral_v<T> && std::is_signed_v<T>>\nstruct FenwickValue\
    \ {\n    using type = T;\n};\n\ntemplate <class T>\nstruct FenwickValue<T, true>\
    \ {\n    using type = std::make_unsigned_t<T>;\n};\n\n}  // namespace m1une::ds::detail\n\
    \n\n#line 9 \"ds/range_query/dense_fenwick_tree_2d.hpp\"\n\nnamespace m1une::ds\
    \ {\n\n// Online point additions and half-open rectangle sums on a dense grid.\n\
    template <class T>\nclass DenseFenwickTree2D {\n    using Cell = typename detail::FenwickValue<T>::type;\n\
    \    int _h = 0, _w = 0;\n    std::vector<Cell> _data;\n\n    std::size_t row(int\
    \ i) const { return std::size_t(i) * _w; }\n\n    Cell prefix(int x, int y) const\
    \ {\n        Cell result{};\n        for (int i = x; i; i &= i - 1) {\n      \
    \      for (int j = y; j; j &= j - 1) result += _data[row(i - 1) + j - 1];\n \
    \       }\n        return result;\n    }\n\n   public:\n    using value_type =\
    \ T;\n\n    DenseFenwickTree2D() = default;\n\n    DenseFenwickTree2D(int h, int\
    \ w) : _h(h), _w(w) {\n        assert(h >= 0 && w >= 0);\n        assert(!w ||\
    \ std::size_t(h) <= _data.max_size() / w);\n        _data.resize(row(h));\n  \
    \  }\n\n    explicit DenseFenwickTree2D(const std::vector<std::vector<T>>& a)\n\
    \        : DenseFenwickTree2D(int(a.size()), a.empty() ? 0 : int(a[0].size()))\
    \ {\n        // Finish the horizontal Fenwick transform before propagating rows.\n\
    \        for (int i = 0; i < _h; ++i) {\n            assert(a[i].size() == std::size_t(_w));\n\
    \            for (int j = 0; j < _w; ++j) {\n                _data[row(i) + j]\
    \ += a[i][j];\n                int parent = j | (j + 1);\n                if (parent\
    \ < _w) _data[row(i) + parent] += _data[row(i) + j];\n            }\n        }\n\
    \        for (int i = 0; i < _h; ++i) {\n            int parent = i | (i + 1);\n\
    \            if (parent >= _h) continue;\n            for (int j = 0; j < _w;\
    \ ++j) _data[row(parent) + j] += _data[row(i) + j];\n        }\n    }\n\n    int\
    \ height() const { return _h; }\n    int width() const { return _w; }\n    bool\
    \ empty() const { return _data.empty(); }\n\n    void add(int x, int y, const\
    \ T& delta) {\n        assert(0 <= x && x < _h && 0 <= y && y < _w);\n       \
    \ for (int i = x; i < _h; i |= i + 1) {\n            for (int j = y; j < _w; j\
    \ |= j + 1) _data[row(i) + j] += delta;\n        }\n    }\n\n    T sum(int x,\
    \ int y) const {\n        assert(0 <= x && x <= _h && 0 <= y && y <= _w);\n  \
    \      return prefix(x, y);\n    }\n\n    T sum(int x1, int x2, int y1, int y2)\
    \ const {\n        assert(0 <= x1 && x1 <= x2 && x2 <= _h);\n        assert(0\
    \ <= y1 && y1 <= y2 && y2 <= _w);\n        return prefix(x2, y2) - prefix(x1,\
    \ y2) - prefix(x2, y1) + prefix(x1, y1);\n    }\n};\n\n}  // namespace m1une::ds\n\
    \n\n#line 1 \"ds/range_query/fenwick_tree_2d.hpp\"\n\n\n\n#line 7 \"ds/range_query/fenwick_tree_2d.hpp\"\
    \n#include <numeric>\n#include <tuple>\n#line 10 \"ds/range_query/fenwick_tree_2d.hpp\"\
    \n#include <utility>\n#line 12 \"ds/range_query/fenwick_tree_2d.hpp\"\n\n#line\
    \ 14 \"ds/range_query/fenwick_tree_2d.hpp\"\n\nnamespace m1une {\nnamespace ds\
    \ {\n\ntemplate <class T, class X = int, class Y = X>\nclass FenwickTree2D {\n\
    \   public:\n    using value_type = T;\n    using point_type = std::pair<X, Y>;\n\
    \    using weighted_point_type = std::tuple<X, Y, T>;\n\n   private:\n    using\
    \ Cell = typename detail::FenwickValue<T>::type;\n    std::vector<point_type>\
    \ _points;\n    std::vector<X> _xs;\n    std::vector<std::vector<Y>> _ys;\n  \
    \  std::vector<std::vector<Cell>> _data;\n\n    static std::vector<point_type>\
    \ normalize_points(\n        std::vector<point_type> points\n    ) {\n       \
    \ std::sort(points.begin(), points.end());\n        points.erase(std::unique(points.begin(),\
    \ points.end()), points.end());\n        return points;\n    }\n\n    template\
    \ <class Point>\n    void build_rows(const std::vector<Point>& points) {\n   \
    \     _xs.clear();\n        for (const auto& point : _points) {\n            if\
    \ (_xs.empty() || _xs.back() != point.first) _xs.push_back(point.first);\n   \
    \     }\n        const std::size_t n = _xs.size();\n        _ys.assign(n + 1,\
    \ {});\n        _data.assign(n + 1, {});\n        std::vector<std::size_t> order(points.size());\n\
    \        std::iota(order.begin(), order.end(), std::size_t(0));\n        std::sort(order.begin(),\
    \ order.end(), [&](std::size_t i, std::size_t j) {\n            return std::get<1>(points[i])\
    \ < std::get<1>(points[j]);\n        });\n\n        // All rows receive their\
    \ y-coordinates in sorted order. Count each\n        // distinct y once per row\
    \ so duplicate-heavy inputs stay compact.\n        std::vector<std::size_t> row(points.size()),\
    \ count(n + 1), last(n + 1, points.size());\n        for (auto i : order) {\n\
    \            const auto& x = std::get<0>(points[i]);\n            row[i] = std::lower_bound(_xs.begin(),\
    \ _xs.end(), x) - _xs.begin() + 1;\n            for (auto k = row[i]; k <= n;\
    \ k += k & -k) {\n                if (last[k] != points.size() &&\n          \
    \          std::get<1>(points[last[k]]) == std::get<1>(points[i])) break;\n  \
    \              ++count[k];\n                last[k] = i;\n            }\n    \
    \    }\n        for (std::size_t k = 1; k <= n; ++k) {\n            _ys[k].reserve(count[k]);\n\
    \            _data[k].assign(count[k] + 1, Cell{});\n        }\n        for (auto\
    \ i : order) {\n            const auto& y = std::get<1>(points[i]);\n        \
    \    for (auto k = row[i]; k <= n; k += k & -k) {\n                auto& ys =\
    \ _ys[k];\n                if (ys.empty() || ys.back() != y) ys.push_back(y);\n\
    \                if constexpr (std::is_same_v<Point, weighted_point_type>) {\n\
    \                    _data[k][ys.size()] += std::get<2>(points[i]);\n        \
    \        }\n            }\n        }\n        if constexpr (std::is_same_v<Point,\
    \ weighted_point_type>) {\n            // Linear Fenwick build in every row.\n\
    \            for (auto& data : _data) {\n                for (std::size_t j =\
    \ 1; j < data.size(); ++j) {\n                    auto parent = j + (j & -j);\n\
    \                    if (parent < data.size()) data[parent] += data[j];\n    \
    \            }\n            }\n        }\n    }\n\n    Cell prefix_sum_by_x_count(std::size_t\
    \ x_count, const Y& y_upper) const {\n        Cell result{};\n        for (std::size_t\
    \ x_index = x_count; x_index > 0; x_index -= x_index & -x_index) {\n         \
    \   const std::vector<Y>& ys = _ys[x_index];\n            std::size_t y_index\
    \ = std::size_t(\n                std::lower_bound(ys.begin(), ys.end(), y_upper)\
    \ - ys.begin()\n            );\n            const std::vector<Cell>& data = _data[x_index];\n\
    \            while (y_index > 0) {\n                result += data[y_index];\n\
    \                y_index -= y_index & -y_index;\n            }\n        }\n  \
    \      return result;\n    }\n\n    Cell prefix_sum(const X& x_upper, const Y&\
    \ y_upper) const {\n        const std::size_t x_count = std::size_t(\n       \
    \     std::lower_bound(_xs.begin(), _xs.end(), x_upper) - _xs.begin()\n      \
    \  );\n        return prefix_sum_by_x_count(x_count, y_upper);\n    }\n\n   public:\n\
    \    FenwickTree2D() : _ys(1), _data(1) {}\n\n    explicit FenwickTree2D(std::vector<point_type>\
    \ points) {\n        build(std::move(points));\n    }\n\n    explicit FenwickTree2D(\n\
    \        const std::vector<weighted_point_type>& points\n    ) {\n        build(points);\n\
    \    }\n\n    void build(std::vector<point_type> points) {\n        _points =\
    \ normalize_points(std::move(points));\n        build_rows(_points);\n    }\n\n\
    \    void build(const std::vector<weighted_point_type>& points) {\n        std::vector<point_type>\
    \ coordinates;\n        coordinates.reserve(points.size());\n        for (const\
    \ auto& [x, y, value] : points) {\n            (void)value;\n            coordinates.emplace_back(x,\
    \ y);\n        }\n        _points = normalize_points(std::move(coordinates));\n\
    \        build_rows(points);\n    }\n\n    int size() const {\n        return\
    \ int(_points.size());\n    }\n\n    bool empty() const {\n        return _points.empty();\n\
    \    }\n\n    int x_size() const {\n        return int(_xs.size());\n    }\n\n\
    \    const std::vector<X>& xs() const {\n        return _xs;\n    }\n\n    bool\
    \ contains_point(const X& x, const Y& y) const {\n        return std::binary_search(_points.begin(),\
    \ _points.end(), point_type(x, y));\n    }\n\n    void add(const X& x, const Y&\
    \ y, const T& value) {\n        assert(contains_point(x, y));\n        std::size_t\
    \ x_index = std::size_t(\n            std::lower_bound(_xs.begin(), _xs.end(),\
    \ x) - _xs.begin()\n        ) + 1;\n        while (x_index <= _xs.size()) {\n\
    \            const std::vector<Y>& ys = _ys[x_index];\n            std::size_t\
    \ y_index = std::size_t(\n                std::lower_bound(ys.begin(), ys.end(),\
    \ y) - ys.begin()\n            ) + 1;\n            std::vector<Cell>& data = _data[x_index];\n\
    \            while (y_index < data.size()) {\n                data[y_index] +=\
    \ value;\n                y_index += y_index & -y_index;\n            }\n    \
    \        x_index += x_index & -x_index;\n        }\n    }\n\n    T sum(const X&\
    \ x_upper, const Y& y_upper) const {\n        return prefix_sum(x_upper, y_upper);\n\
    \    }\n\n    T sum(\n        const X& x_lower,\n        const X& x_upper,\n \
    \       const Y& y_lower,\n        const Y& y_upper\n    ) const {\n        assert(!(x_upper\
    \ < x_lower));\n        assert(!(y_upper < y_lower));\n        return prefix_sum(x_upper,\
    \ y_upper) -\n               prefix_sum(x_lower, y_upper) -\n               prefix_sum(x_upper,\
    \ y_lower) +\n               prefix_sum(x_lower, y_lower);\n    }\n};\n\n}  //\
    \ namespace ds\n}  // namespace m1une\n\n\n#line 8 \"verify/ds/range_query/fenwick_tree_2d.test.cpp\"\
    \n\n#line 10 \"verify/ds/range_query/fenwick_tree_2d.test.cpp\"\n#include <cstdint>\n\
    #line 1 \"utilities/fast_io.hpp\"\n\n\n\n#line 5 \"utilities/fast_io.hpp\"\n#include\
    \ <array>\n#include <cerrno>\n#include <charconv>\n#line 9 \"utilities/fast_io.hpp\"\
    \n#include <cstdio>\n#include <cstdlib>\n#line 12 \"utilities/fast_io.hpp\"\n\
    #include <cstring>\n#include <iterator>\n#include <string>\n#include <sys/stat.h>\n\
    #line 18 \"utilities/fast_io.hpp\"\n#include <unistd.h>\n#line 20 \"utilities/fast_io.hpp\"\
    \n\nnamespace m1une {\nnamespace utilities {\n\nstruct FastOutput;\n\nnamespace\
    \ internal {\n\n// Shared with the convenience helpers in template.hpp.\ninline\
    \ FastOutput* standard_output_instance = nullptr;\n\n// Detect std::begin(x),\
    \ std::end(x).\ntemplate <class T, class = void>\nstruct is_range : std::false_type\
    \ {};\n\ntemplate <class T>\nstruct is_range<T, std::void_t<\n    decltype(std::begin(std::declval<T&>())),\n\
    \    decltype(std::end(std::declval<T&>()))\n>> : std::true_type {};\n\ntemplate\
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
    \ m1une\n\n\n#line 12 \"verify/ds/range_query/fenwick_tree_2d.test.cpp\"\n#include\
    \ <map>\n#line 16 \"verify/ds/range_query/fenwick_tree_2d.test.cpp\"\n\nnamespace\
    \ {\n\nusing Point = std::pair<int, int>;\n\nlong long rectangle_sum(\n    const\
    \ std::map<Point, long long>& values,\n    int x_lower,\n    int x_upper,\n  \
    \  int y_lower,\n    int y_upper\n) {\n    long long result = 0;\n    for (const\
    \ auto& [point, value] : values) {\n        if (x_lower <= point.first && point.first\
    \ < x_upper &&\n            y_lower <= point.second && point.second < y_upper)\
    \ {\n            result += value;\n        }\n    }\n    return result;\n}\n\n\
    void test_dense() {\n    using Tree = m1une::ds::DenseFenwickTree2D<long long>;\n\
    \    assert(Tree().empty() && Tree(0, 3).sum(0, 3) == 0);\n    std::mt19937 random(2273);\n\
    \    for (int trial = 0; trial < 150; ++trial) {\n        int h = 1 + random()\
    \ % 17, w = 1 + random() % 20;\n        std::vector<std::vector<long long>> a(h,\
    \ std::vector<long long>(w));\n        for (auto& row : a) for (auto& x : row)\
    \ x = int(random() % 21) - 10;\n        Tree f(a);\n        assert(f.height()\
    \ == h && f.width() == w);\n        for (int t = 0; t < 120; ++t) {\n        \
    \    int i = random() % h, j = random() % w;\n            int v = int(random()\
    \ % 21) - 10;\n            f.add(i, j, v);\n            a[i][j] += v;\n      \
    \      int x = random() % (h + 1), y = random() % (w + 1);\n            if (i\
    \ > x) std::swap(i, x);\n            if (j > y) std::swap(j, y);\n           \
    \ long long sum = 0;\n            for (int r = i; r < x; ++r) for (int c = j;\
    \ c < y; ++c) sum += a[r][c];\n            assert(f.sum(i, x, j, y) == sum);\n\
    \        }\n    }\n}\n\nvoid test_edge_cases() {\n    m1une::ds::FenwickTree2D<long\
    \ long> empty;\n    assert(empty.empty());\n    assert(empty.size() == 0);\n \
    \   assert(empty.sum(10, 20) == 0);\n    assert(empty.sum(-10, 10, -20, 20) ==\
    \ 0);\n\n    std::vector<std::tuple<int, int, long long>> weighted{\n        {2,\
    \ 3, 4},\n        {2, 3, 5},\n        {-1, 7, 6}\n    };\n    m1une::ds::FenwickTree2D<long\
    \ long> fenwick(weighted);\n    assert(fenwick.size() == 2);\n    assert(fenwick.x_size()\
    \ == 2);\n    assert(fenwick.contains_point(2, 3));\n    assert(!fenwick.contains_point(2,\
    \ 4));\n    assert(fenwick.sum(2, 3, 3, 4) == 9);\n    assert(fenwick.sum(100,\
    \ 100) == 15);\n}\n\nvoid test_randomized() {\n    std::uint64_t state = 0xc75b921e4a630df8ULL;\n\
    \    auto random = [&state]() {\n        state ^= state << 7;\n        state ^=\
    \ state >> 9;\n        return state;\n    };\n\n    for (int trial = 0; trial\
    \ < 200; trial++) {\n        std::vector<Point> points;\n        for (int index\
    \ = 0; index < 50; index++) {\n            points.emplace_back(int(random() %\
    \ 21) - 10, int(random() % 21) - 10);\n        }\n        m1une::ds::FenwickTree2D<long\
    \ long> fenwick(points);\n        std::map<Point, long long> expected;\n     \
    \   for (const Point& point : points) expected[point] = 0;\n        if (trial\
    \ % 2) {\n            std::vector<std::tuple<int, int, long long>> weighted;\n\
    \            for (auto [x, y] : points) {\n                int value = int(random()\
    \ % 101) - 50;\n                weighted.emplace_back(x, y, value);\n        \
    \        expected[{x, y}] += value;\n            }\n            fenwick.build(weighted);\n\
    \        }\n        assert(fenwick.size() == int(expected.size()));\n\n      \
    \  std::vector<Point> distinct_points;\n        for (const auto& [point, value]\
    \ : expected) {\n            (void)value;\n            distinct_points.push_back(point);\n\
    \        }\n\n        for (int operation = 0; operation < 500; operation++) {\n\
    \            if ((random() & 1) == 0) {\n                const Point point =\n\
    \                    distinct_points[std::size_t(random() % distinct_points.size())];\n\
    \                const long long value = static_cast<long long>(random() % 101)\
    \ - 50;\n                fenwick.add(point.first, point.second, value);\n    \
    \            expected[point] += value;\n            } else {\n               \
    \ int x_lower = int(random() % 25) - 12;\n                int x_upper = int(random()\
    \ % 25) - 12;\n                int y_lower = int(random() % 25) - 12;\n      \
    \          int y_upper = int(random() % 25) - 12;\n                if (x_upper\
    \ < x_lower) std::swap(x_lower, x_upper);\n                if (y_upper < y_lower)\
    \ std::swap(y_lower, y_upper);\n                assert(\n                    fenwick.sum(x_lower,\
    \ x_upper, y_lower, y_upper) ==\n                    rectangle_sum(expected, x_lower,\
    \ x_upper, y_lower, y_upper)\n                );\n                assert(\n  \
    \                  fenwick.sum(x_upper, y_upper) ==\n                    rectangle_sum(expected,\
    \ -100, x_upper, -100, y_upper)\n                );\n            }\n        }\n\
    \    }\n}\n\nstruct Query {\n    int type;\n    int first;\n    int second;\n\
    \    int third;\n    int fourth;\n    long long value;\n};\n\n}  // namespace\n\
    \ntemplate <class T>\nvoid test_cancellation() {\n    using Tree = m1une::ds::FenwickTree2D<T>;\n\
    \    const T hi = std::numeric_limits<T>::max();\n    std::vector<typename Tree::weighted_point_type>\
    \ points;\n    points.emplace_back(0, 0, -hi);\n    points.emplace_back(0, 1,\
    \ hi);\n    points.emplace_back(1, 1, hi);\n    Tree tree(points);\n    assert(tree.sum(1,\
    \ 2, 1, 2) == hi);\n    m1une::ds::DenseFenwickTree2D<T> dense(2, 2);\n    for\
    \ (auto [x, y, w] : points) dense.add(x, y, w);\n    assert(dense.sum(1, 2, 1,\
    \ 2) == hi && dense.sum(2, 2) == hi);\n    tree.add(0, 0, hi);\n    assert(tree.sum(1,\
    \ 2, 1, 2) == hi && tree.sum(0, 1, 1, 2) == hi);\n}\n\nint main() {\n    test_cancellation<int>();\n\
    \    test_cancellation<long long>();\n    m1une::utilities::FastInput fast_input;\n\
    \    m1une::utilities::FastOutput fast_output;\n\n    test_dense();\n    test_edge_cases();\n\
    \    test_randomized();\n\n    int point_count, query_count;\n    fast_input >>\
    \ point_count >> query_count;\n    std::vector<std::tuple<int, int, long long>>\
    \ initial(\n        static_cast<std::size_t>(point_count)\n    );\n    std::vector<Point>\
    \ points;\n    points.reserve(static_cast<std::size_t>(point_count + query_count));\n\
    \    for (auto& [x, y, weight] : initial) {\n        fast_input >> x >> y >> weight;\n\
    \        points.emplace_back(x, y);\n    }\n\n    std::vector<Query> queries(static_cast<std::size_t>(query_count));\n\
    \    for (Query& query : queries) {\n        fast_input >> query.type;\n     \
    \   if (query.type == 0) {\n            fast_input >> query.first >> query.second\
    \ >> query.value;\n            query.third = query.fourth = 0;\n            points.emplace_back(query.first,\
    \ query.second);\n        } else {\n            fast_input >> query.first >> query.second\
    \ >> query.third >> query.fourth;\n            query.value = 0;\n        }\n \
    \   }\n\n    // Check both trees on every official case that fits a dense grid\
    \ after compression.\n    std::vector<int> xs, ys;\n    for (auto [x, y] : points)\
    \ {\n        xs.push_back(x);\n        ys.push_back(y);\n    }\n    for (auto*\
    \ axis : {&xs, &ys}) {\n        std::sort(axis->begin(), axis->end());\n     \
    \   axis->erase(std::unique(axis->begin(), axis->end()), axis->end());\n    }\n\
    \    auto X = [&](int x) { return int(std::lower_bound(xs.begin(), xs.end(), x)\
    \ - xs.begin()); };\n    auto Y = [&](int y) { return int(std::lower_bound(ys.begin(),\
    \ ys.end(), y) - ys.begin()); };\n    m1une::ds::DenseFenwickTree2D<long long>\
    \ dense;\n    if (1LL * xs.size() * ys.size() <= 2000000) {\n        dense = m1une::ds::DenseFenwickTree2D<long\
    \ long>(int(xs.size()), int(ys.size()));\n        for (auto [x, y, w] : initial)\
    \ dense.add(X(x), Y(y), w);\n    }\n    m1une::ds::FenwickTree2D<long long> fenwick(std::move(points));\n\
    \    for (const auto& [x, y, weight] : initial) fenwick.add(x, y, weight);\n\n\
    \    for (const Query& query : queries) {\n        if (query.type == 0) {\n  \
    \          fenwick.add(query.first, query.second, query.value);\n            if\
    \ (!dense.empty()) dense.add(X(query.first), Y(query.second), query.value);\n\
    \        } else {\n            long long ans = fenwick.sum(\n                query.first,\n\
    \                query.third,\n                query.second,\n               \
    \ query.fourth\n            );\n            if (!dense.empty()) {\n          \
    \      assert(ans == dense.sum(X(query.first), X(query.third), Y(query.second),\
    \ Y(query.fourth)));\n            }\n            fast_output.println(ans);\n \
    \       }\n    }\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/point_add_rectangle_sum\"\
    \n\n#include <algorithm>\n#include <limits>\n#include <random>\n#include \"../../../ds/range_query/dense_fenwick_tree_2d.hpp\"\
    \n#include \"../../../ds/range_query/fenwick_tree_2d.hpp\"\n\n#include <cassert>\n\
    #include <cstdint>\n#include \"../../../utilities/fast_io.hpp\"\n#include <map>\n\
    #include <tuple>\n#include <utility>\n#include <vector>\n\nnamespace {\n\nusing\
    \ Point = std::pair<int, int>;\n\nlong long rectangle_sum(\n    const std::map<Point,\
    \ long long>& values,\n    int x_lower,\n    int x_upper,\n    int y_lower,\n\
    \    int y_upper\n) {\n    long long result = 0;\n    for (const auto& [point,\
    \ value] : values) {\n        if (x_lower <= point.first && point.first < x_upper\
    \ &&\n            y_lower <= point.second && point.second < y_upper) {\n     \
    \       result += value;\n        }\n    }\n    return result;\n}\n\nvoid test_dense()\
    \ {\n    using Tree = m1une::ds::DenseFenwickTree2D<long long>;\n    assert(Tree().empty()\
    \ && Tree(0, 3).sum(0, 3) == 0);\n    std::mt19937 random(2273);\n    for (int\
    \ trial = 0; trial < 150; ++trial) {\n        int h = 1 + random() % 17, w = 1\
    \ + random() % 20;\n        std::vector<std::vector<long long>> a(h, std::vector<long\
    \ long>(w));\n        for (auto& row : a) for (auto& x : row) x = int(random()\
    \ % 21) - 10;\n        Tree f(a);\n        assert(f.height() == h && f.width()\
    \ == w);\n        for (int t = 0; t < 120; ++t) {\n            int i = random()\
    \ % h, j = random() % w;\n            int v = int(random() % 21) - 10;\n     \
    \       f.add(i, j, v);\n            a[i][j] += v;\n            int x = random()\
    \ % (h + 1), y = random() % (w + 1);\n            if (i > x) std::swap(i, x);\n\
    \            if (j > y) std::swap(j, y);\n            long long sum = 0;\n   \
    \         for (int r = i; r < x; ++r) for (int c = j; c < y; ++c) sum += a[r][c];\n\
    \            assert(f.sum(i, x, j, y) == sum);\n        }\n    }\n}\n\nvoid test_edge_cases()\
    \ {\n    m1une::ds::FenwickTree2D<long long> empty;\n    assert(empty.empty());\n\
    \    assert(empty.size() == 0);\n    assert(empty.sum(10, 20) == 0);\n    assert(empty.sum(-10,\
    \ 10, -20, 20) == 0);\n\n    std::vector<std::tuple<int, int, long long>> weighted{\n\
    \        {2, 3, 4},\n        {2, 3, 5},\n        {-1, 7, 6}\n    };\n    m1une::ds::FenwickTree2D<long\
    \ long> fenwick(weighted);\n    assert(fenwick.size() == 2);\n    assert(fenwick.x_size()\
    \ == 2);\n    assert(fenwick.contains_point(2, 3));\n    assert(!fenwick.contains_point(2,\
    \ 4));\n    assert(fenwick.sum(2, 3, 3, 4) == 9);\n    assert(fenwick.sum(100,\
    \ 100) == 15);\n}\n\nvoid test_randomized() {\n    std::uint64_t state = 0xc75b921e4a630df8ULL;\n\
    \    auto random = [&state]() {\n        state ^= state << 7;\n        state ^=\
    \ state >> 9;\n        return state;\n    };\n\n    for (int trial = 0; trial\
    \ < 200; trial++) {\n        std::vector<Point> points;\n        for (int index\
    \ = 0; index < 50; index++) {\n            points.emplace_back(int(random() %\
    \ 21) - 10, int(random() % 21) - 10);\n        }\n        m1une::ds::FenwickTree2D<long\
    \ long> fenwick(points);\n        std::map<Point, long long> expected;\n     \
    \   for (const Point& point : points) expected[point] = 0;\n        if (trial\
    \ % 2) {\n            std::vector<std::tuple<int, int, long long>> weighted;\n\
    \            for (auto [x, y] : points) {\n                int value = int(random()\
    \ % 101) - 50;\n                weighted.emplace_back(x, y, value);\n        \
    \        expected[{x, y}] += value;\n            }\n            fenwick.build(weighted);\n\
    \        }\n        assert(fenwick.size() == int(expected.size()));\n\n      \
    \  std::vector<Point> distinct_points;\n        for (const auto& [point, value]\
    \ : expected) {\n            (void)value;\n            distinct_points.push_back(point);\n\
    \        }\n\n        for (int operation = 0; operation < 500; operation++) {\n\
    \            if ((random() & 1) == 0) {\n                const Point point =\n\
    \                    distinct_points[std::size_t(random() % distinct_points.size())];\n\
    \                const long long value = static_cast<long long>(random() % 101)\
    \ - 50;\n                fenwick.add(point.first, point.second, value);\n    \
    \            expected[point] += value;\n            } else {\n               \
    \ int x_lower = int(random() % 25) - 12;\n                int x_upper = int(random()\
    \ % 25) - 12;\n                int y_lower = int(random() % 25) - 12;\n      \
    \          int y_upper = int(random() % 25) - 12;\n                if (x_upper\
    \ < x_lower) std::swap(x_lower, x_upper);\n                if (y_upper < y_lower)\
    \ std::swap(y_lower, y_upper);\n                assert(\n                    fenwick.sum(x_lower,\
    \ x_upper, y_lower, y_upper) ==\n                    rectangle_sum(expected, x_lower,\
    \ x_upper, y_lower, y_upper)\n                );\n                assert(\n  \
    \                  fenwick.sum(x_upper, y_upper) ==\n                    rectangle_sum(expected,\
    \ -100, x_upper, -100, y_upper)\n                );\n            }\n        }\n\
    \    }\n}\n\nstruct Query {\n    int type;\n    int first;\n    int second;\n\
    \    int third;\n    int fourth;\n    long long value;\n};\n\n}  // namespace\n\
    \ntemplate <class T>\nvoid test_cancellation() {\n    using Tree = m1une::ds::FenwickTree2D<T>;\n\
    \    const T hi = std::numeric_limits<T>::max();\n    std::vector<typename Tree::weighted_point_type>\
    \ points;\n    points.emplace_back(0, 0, -hi);\n    points.emplace_back(0, 1,\
    \ hi);\n    points.emplace_back(1, 1, hi);\n    Tree tree(points);\n    assert(tree.sum(1,\
    \ 2, 1, 2) == hi);\n    m1une::ds::DenseFenwickTree2D<T> dense(2, 2);\n    for\
    \ (auto [x, y, w] : points) dense.add(x, y, w);\n    assert(dense.sum(1, 2, 1,\
    \ 2) == hi && dense.sum(2, 2) == hi);\n    tree.add(0, 0, hi);\n    assert(tree.sum(1,\
    \ 2, 1, 2) == hi && tree.sum(0, 1, 1, 2) == hi);\n}\n\nint main() {\n    test_cancellation<int>();\n\
    \    test_cancellation<long long>();\n    m1une::utilities::FastInput fast_input;\n\
    \    m1une::utilities::FastOutput fast_output;\n\n    test_dense();\n    test_edge_cases();\n\
    \    test_randomized();\n\n    int point_count, query_count;\n    fast_input >>\
    \ point_count >> query_count;\n    std::vector<std::tuple<int, int, long long>>\
    \ initial(\n        static_cast<std::size_t>(point_count)\n    );\n    std::vector<Point>\
    \ points;\n    points.reserve(static_cast<std::size_t>(point_count + query_count));\n\
    \    for (auto& [x, y, weight] : initial) {\n        fast_input >> x >> y >> weight;\n\
    \        points.emplace_back(x, y);\n    }\n\n    std::vector<Query> queries(static_cast<std::size_t>(query_count));\n\
    \    for (Query& query : queries) {\n        fast_input >> query.type;\n     \
    \   if (query.type == 0) {\n            fast_input >> query.first >> query.second\
    \ >> query.value;\n            query.third = query.fourth = 0;\n            points.emplace_back(query.first,\
    \ query.second);\n        } else {\n            fast_input >> query.first >> query.second\
    \ >> query.third >> query.fourth;\n            query.value = 0;\n        }\n \
    \   }\n\n    // Check both trees on every official case that fits a dense grid\
    \ after compression.\n    std::vector<int> xs, ys;\n    for (auto [x, y] : points)\
    \ {\n        xs.push_back(x);\n        ys.push_back(y);\n    }\n    for (auto*\
    \ axis : {&xs, &ys}) {\n        std::sort(axis->begin(), axis->end());\n     \
    \   axis->erase(std::unique(axis->begin(), axis->end()), axis->end());\n    }\n\
    \    auto X = [&](int x) { return int(std::lower_bound(xs.begin(), xs.end(), x)\
    \ - xs.begin()); };\n    auto Y = [&](int y) { return int(std::lower_bound(ys.begin(),\
    \ ys.end(), y) - ys.begin()); };\n    m1une::ds::DenseFenwickTree2D<long long>\
    \ dense;\n    if (1LL * xs.size() * ys.size() <= 2000000) {\n        dense = m1une::ds::DenseFenwickTree2D<long\
    \ long>(int(xs.size()), int(ys.size()));\n        for (auto [x, y, w] : initial)\
    \ dense.add(X(x), Y(y), w);\n    }\n    m1une::ds::FenwickTree2D<long long> fenwick(std::move(points));\n\
    \    for (const auto& [x, y, weight] : initial) fenwick.add(x, y, weight);\n\n\
    \    for (const Query& query : queries) {\n        if (query.type == 0) {\n  \
    \          fenwick.add(query.first, query.second, query.value);\n            if\
    \ (!dense.empty()) dense.add(X(query.first), Y(query.second), query.value);\n\
    \        } else {\n            long long ans = fenwick.sum(\n                query.first,\n\
    \                query.third,\n                query.second,\n               \
    \ query.fourth\n            );\n            if (!dense.empty()) {\n          \
    \      assert(ans == dense.sum(X(query.first), X(query.third), Y(query.second),\
    \ Y(query.fourth)));\n            }\n            fast_output.println(ans);\n \
    \       }\n    }\n}\n"
  dependsOn:
  - ds/range_query/dense_fenwick_tree_2d.hpp
  - ds/detail/fenwick_value.hpp
  - ds/range_query/fenwick_tree_2d.hpp
  - utilities/fast_io.hpp
  isVerificationFile: true
  path: verify/ds/range_query/fenwick_tree_2d.test.cpp
  requiredBy: []
  timestamp: '2026-12-25 01:10:31+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/ds/range_query/fenwick_tree_2d.test.cpp
layout: document
redirect_from:
- /verify/verify/ds/range_query/fenwick_tree_2d.test.cpp
- /verify/verify/ds/range_query/fenwick_tree_2d.test.cpp.html
title: verify/ds/range_query/fenwick_tree_2d.test.cpp
---
