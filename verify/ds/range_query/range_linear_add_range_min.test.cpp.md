---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: ds/range_query/range_linear_add_range_min.hpp
    title: Range Linear Add Range Min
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
    PROBLEM: https://judge.yosupo.jp/problem/range_linear_add_range_min
    links:
    - https://judge.yosupo.jp/problem/range_linear_add_range_min
  bundledCode: "#line 1 \"verify/ds/range_query/range_linear_add_range_min.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/range_linear_add_range_min\"\
    \n\n#line 1 \"ds/range_query/range_linear_add_range_min.hpp\"\n\n\n\n#include\
    \ <cassert>\n#include <concepts>\n#include <limits>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace m1une::ds {\n\n// Segment tree of lower hulls. Only the\
    \ edge crossing each split is stored.\ntemplate <std::signed_integral T = long\
    \ long>\nclass RangeLinearAddRangeMin {\n    static_assert(sizeof(T) <= 8);\n\
    \    using Wide = __int128_t;\n\n    static T narrow(Wide x) {\n        assert(std::numeric_limits<T>::lowest()\
    \ <= x && x <= std::numeric_limits<T>::max());\n        return T(x);\n    }\n\n\
    \    struct Line {\n        Wide slope = 0, intercept = 0;\n\n        void add(Line\
    \ f) {\n            slope += f.slope;\n            intercept += f.intercept;\n\
    \        }\n\n        T apply(int i, T y) const { return narrow(y + slope * i\
    \ + intercept); }\n    };\n\n    struct Point {\n        int x;\n        T y;\n\
    \    };\n\n    struct Node {\n        // Coordinates before this node's lazy addition.\n\
    \        Point a, b;\n        Line lazy;\n    };\n\n    // A non-leaf [l,r) is\
    \ identified by its unique split m in [1,n).\n    struct Range {\n        int\
    \ l, r;\n        bool leaf() const { return r - l == 1; }\n        int mid() const\
    \ { return l + (r - l) / 2; }\n        Range left() const { return {l, mid()};\
    \ }\n        Range right() const { return {mid(), r}; }\n    };\n\n    std::vector<T>\
    \ _values;\n    std::vector<Node> _nodes;\n\n    // A cursor on a child hull,\
    \ with all inherited additions included.\n    struct Cursor {\n        Range range;\n\
    \        Line shift;\n        Point a, b;\n    };\n\n    void load(Cursor& cur,\
    \ Range range) const {\n        cur.range = range;\n        if (range.leaf())\
    \ {\n            int i = range.l;\n            cur.a = cur.b = {i, cur.shift.apply(i,\
    \ _values[i])};\n            return;\n        }\n        const auto& node = _nodes[range.mid()];\n\
    \        cur.shift.add(node.lazy);\n        cur.a = {node.a.x, cur.shift.apply(node.a.x,\
    \ node.a.y)};\n        cur.b = {node.b.x, cur.shift.apply(node.b.x, node.b.y)};\n\
    \    }\n\n    // Positive if c lies above the oriented line ab.\n    static Wide\
    \ turn(Point a, Point b, Point c) {\n        return (Wide(c.y) - a.y) * (b.x -\
    \ a.x) - (Wide(b.y) - a.y) * (c.x - a.x);\n    }\n\n    // Rebuild after pushing.\
    \ Descend one of the two hulls at each step\n    // until the two remaining points\
    \ form their lower common tangent.\n    void pull(Range range) {\n        const\
    \ int m = range.mid();\n        Cursor left, right;\n        load(left, range.left());\n\
    \        load(right, range.right());\n        while (!left.range.leaf() || !right.range.leaf())\
    \ {\n            const auto a = left.a, b = left.b, c = right.a, d = right.b;\n\
    \            const Wide gap = turn(a, b, c);\n            if (gap < 0) {\n   \
    \             load(left, left.range.left());\n            } else if (turn(b, c,\
    \ d) < 0) {\n                load(right, right.range.right());\n            }\
    \ else if (left.range.leaf()) {\n                load(right, right.range.left());\n\
    \            } else if (right.range.leaf()) {\n                load(left, left.range.right());\n\
    \            } else {\n                // The supporting lines meet between b\
    \ and c (or coincide).\n                // Compare their heights at x=m, using\
    \ integer interpolation\n                // of the signed vertical gaps at c and\
    \ d.\n                if (gap * (d.x - m) > turn(a, b, d) * (c.x - m)) {\n   \
    \                 load(left, left.range.right());\n                } else {\n\
    \                    load(right, right.range.left());\n                }\n   \
    \         }\n        }\n        _nodes[m].a = left.a;\n        _nodes[m].b = right.a;\n\
    \    }\n\n    void build(Range range) {\n        if (range.leaf()) return;\n \
    \       build(range.left());\n        build(range.right());\n        pull(range);\n\
    \    }\n\n    void apply(Range range, Line f) {\n        if (range.leaf()) _values[range.l]\
    \ = f.apply(range.l, _values[range.l]);\n        else _nodes[range.mid()].lazy.add(f);\n\
    \    }\n\n    void update(Range range, int l, int r, Line f) {\n        if (l\
    \ <= range.l && range.r <= r) {\n            apply(range, f);\n            return;\n\
    \        }\n        const int m = range.mid();\n        auto& lazy = _nodes[m].lazy;\n\
    \        if (lazy.slope || lazy.intercept) {\n            apply(range.left(),\
    \ lazy);\n            apply(range.right(), lazy);\n            lazy = {};\n  \
    \      }\n        if (l < m) update(range.left(), l, r, f);\n        if (m < r)\
    \ update(range.right(), l, r, f);\n        pull(range);\n    }\n\n    // A horizontal\
    \ or ascending bridge puts the leftmost minimum on\n    // the left. Only the\
    \ slope affects this choice.\n    Point minimum(Range range, int l, int r, Line\
    \ shift) const {\n        while (!range.leaf()) {\n            int m = range.mid();\n\
    \            const auto& node = _nodes[m];\n            shift.add(node.lazy);\n\
    \            if (l <= range.l && range.r <= r) {\n                Wide dy = Wide(node.b.y)\
    \ - node.a.y + shift.slope * (node.b.x - node.a.x);\n                range = dy\
    \ < 0 ? range.right() : range.left();\n            } else if (r <= m) {\n    \
    \            range = range.left();\n            } else if (l >= m) {\n       \
    \         range = range.right();\n            } else {\n                Point\
    \ a = minimum(range.left(), l, r, shift);\n                Point b = minimum(range.right(),\
    \ l, r, shift);\n                return a.y <= b.y ? a : b;\n            }\n \
    \       }\n        return {range.l, shift.apply(range.l, _values[range.l])};\n\
    \    }\n\n    Point minimum(int l, int r) const {\n        assert(0 <= l && l\
    \ < r && r <= size());\n        return minimum({0, size()}, l, r, {});\n    }\n\
    \n   public:\n    explicit RangeLinearAddRangeMin(std::vector<T> values) : _values(std::move(values))\
    \ {\n        assert(_values.size() <= std::numeric_limits<int>::max());\n    \
    \    if (empty()) return;\n        _nodes.resize(size());\n        build({0, size()});\n\
    \    }\n\n    int size() const { return int(_values.size()); }\n    bool empty()\
    \ const { return _values.empty(); }\n\n    T get(int i) const {\n        assert(0\
    \ <= i && i < size());\n        return minimum(i, i + 1).y;\n    }\n\n    void\
    \ set(int i, T value) {\n        assert(0 <= i && i < size());\n        update({0,\
    \ size()}, i, i + 1, {0, Wide(value) - get(i)});\n    }\n\n    // Add a*i + b\
    \ using the original, zero-based index.\n    void add(int l, int r, T a, T b)\
    \ {\n        assert(0 <= l && l <= r && r <= size());\n        if (l != r) update({0,\
    \ size()}, l, r, {a, b});\n    }\n\n    T min(int l, int r) const { return minimum(l,\
    \ r).y; }\n    int argmin(int l, int r) const { return minimum(l, r).x; }\n};\n\
    \n}  // namespace m1une::ds\n\n\n#line 1 \"utilities/fast_io.hpp\"\n\n\n\n#include\
    \ <algorithm>\n#include <array>\n#include <cerrno>\n#include <charconv>\n#include\
    \ <cstddef>\n#include <cstdio>\n#include <cstdlib>\n#include <cstdint>\n#include\
    \ <cstring>\n#include <iterator>\n#include <string>\n#include <sys/stat.h>\n#include\
    \ <type_traits>\n#line 18 \"utilities/fast_io.hpp\"\n#include <unistd.h>\n#line\
    \ 20 \"utilities/fast_io.hpp\"\n\nnamespace m1une {\nnamespace utilities {\n\n\
    struct FastOutput;\n\nnamespace internal {\n\n// Shared with the convenience helpers\
    \ in template.hpp.\ninline FastOutput* standard_output_instance = nullptr;\n\n\
    // Detect std::begin(x), std::end(x).\ntemplate <class T, class = void>\nstruct\
    \ is_range : std::false_type {};\n\ntemplate <class T>\nstruct is_range<T, std::void_t<\n\
    \    decltype(std::begin(std::declval<T&>())),\n    decltype(std::end(std::declval<T&>()))\n\
    >> : std::true_type {};\n\ntemplate <class T>\ninline constexpr bool is_range_v\
    \ = is_range<T>::value;\n\ntemplate <class T>\nusing range_reference_t = decltype(*std::begin(std::declval<T&>()));\n\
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
    \ m1une\n\n\n#line 5 \"verify/ds/range_query/range_linear_add_range_min.test.cpp\"\
    \n\n#line 8 \"verify/ds/range_query/range_linear_add_range_min.test.cpp\"\n#include\
    \ <climits>\n#include <random>\n#line 11 \"verify/ds/range_query/range_linear_add_range_min.test.cpp\"\
    \n\nusing m1une::ds::RangeLinearAddRangeMin;\n\ntemplate <class T>\nvoid check_ranges(const\
    \ RangeLinearAddRangeMin<T>& tree, const std::vector<T>& a) {\n    assert(tree.size()\
    \ == int(a.size()));\n    for (int l = 0; l < tree.size(); ++l) {\n        assert(tree.get(l)\
    \ == a[l]);\n        int best = l;\n        for (int r = l + 1; r <= tree.size();\
    \ ++r) {\n            if (a[r - 1] < a[best]) best = r - 1;\n            assert(tree.argmin(l,\
    \ r) == best && tree.min(l, r) == a[best]);\n        }\n    }\n}\n\nvoid check()\
    \ {\n    RangeLinearAddRangeMin<> empty({});\n    assert(empty.empty());\n   \
    \ empty.add(0, 0, 1, -1);\n    RangeLinearAddRangeMin<> wide({LLONG_MAX, LLONG_MIN,\
    \ LLONG_MAX, LLONG_MIN});\n    assert(wide.argmin(0, 4) == 1 && wide.argmin(2,\
    \ 3) == 2);\n    wide.add(3, 4, LLONG_MAX, -LLONG_MAX);\n    assert(wide.get(3)\
    \ == LLONG_MAX - 1);\n    wide.set(1, LLONG_MAX);\n    wide.set(2, LLONG_MIN);\n\
    \    check_ranges<long long>(wide, {LLONG_MAX, LLONG_MAX, LLONG_MIN, LLONG_MAX\
    \ - 1});\n    RangeLinearAddRangeMin<> large({LLONG_MAX, 0, -LLONG_MAX});\n  \
    \  large.add(0, 3, LLONG_MAX, -LLONG_MAX);\n    assert(large.min(0, 3) == 0 &&\
    \ large.argmin(0, 3) == 0);\n    large.add(0, 3, LLONG_MAX, -LLONG_MAX);\n   \
    \ assert(large.min(0, 3) == -LLONG_MAX);\n    large.set(1, 7);\n    assert(large.get(2)\
    \ == LLONG_MAX);\n\n    std::mt19937 rng(711);\n    for (int n = 1; n <= 40; ++n)\
    \ for (int shape = 0; shape < 5; ++shape) {\n        std::vector<long long> a(n);\n\
    \        for (int i = 0; i < n; ++i) {\n            if (shape == 1) a[i] = i *\
    \ i;\n            if (shape == 2) a[i] = -i * i;\n            if (shape == 3)\
    \ a[i] = int(rng() % 5);\n            if (shape == 4) a[i] = 7 * i - 5;\n    \
    \    }\n        RangeLinearAddRangeMin tree(a);\n        check_ranges(tree, a);\n\
    \        for (int t = 0; t < 250; ++t) {\n            int l = rng() % n, r = rng()\
    \ % n;\n            if (l > r) std::swap(l, r);\n            ++r;\n          \
    \  if (t % 7 == 0) l = 0, r = n;\n            int x = int(rng() % 41) - 20, y\
    \ = int(rng() % 91) - 45;\n            if (t % 11 == 0) tree.set(l, a[l] = y);\n\
    \            else if (t % 2 == 0) {\n                tree.add(l, r, x, y);\n \
    \               for (int i = l; i < r; ++i) a[i] += x * i + y;\n            }\n\
    \            const int best = int(std::min_element(a.begin() + l, a.begin() +\
    \ r) - a.begin());\n            assert(tree.min(l, r) == a[best] && tree.argmin(l,\
    \ r) == best);\n            assert(tree.get(l) == a[l]);\n        }\n        check_ranges(tree,\
    \ a);\n    }\n\n    // Collinear bridges at several heights, including a non-power-of-two\
    \ size.\n    std::vector<int> flat(65);\n    RangeLinearAddRangeMin tree(flat);\n\
    \    for (int i = 0; i < 65; ++i) {\n        tree.add(0, 65, 1, -32);\n      \
    \  tree.add(i, i, INT_MAX, INT_MIN);\n        tree.add(i, i + 1, 0, -1);\n   \
    \     tree.set(i, i - 32);\n        tree.add(0, 65, -1, 32);\n        check_ranges(tree,\
    \ flat);\n    }\n}\n\nint main() {\n    check();\n    m1une::utilities::FastInput\
    \ in;\n    m1une::utilities::FastOutput out;\n    int n, q;\n    if (!in.read(n,\
    \ q)) return 0;\n    std::vector<long long> a(n);\n    in.read(a);\n    RangeLinearAddRangeMin\
    \ tree(std::move(a));\n    while (q--) {\n        int t, l, r;\n        in >>\
    \ t >> l >> r;\n        if (t == 0) {\n            long long x, y;\n         \
    \   in >> x >> y;\n            tree.add(l, r, x, y);\n        } else out.println(tree.min(l,\
    \ r));\n    }\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/range_linear_add_range_min\"\
    \n\n#include \"../../../ds/range_query/range_linear_add_range_min.hpp\"\n#include\
    \ \"../../../utilities/fast_io.hpp\"\n\n#include <algorithm>\n#include <cassert>\n\
    #include <climits>\n#include <random>\n#include <vector>\n\nusing m1une::ds::RangeLinearAddRangeMin;\n\
    \ntemplate <class T>\nvoid check_ranges(const RangeLinearAddRangeMin<T>& tree,\
    \ const std::vector<T>& a) {\n    assert(tree.size() == int(a.size()));\n    for\
    \ (int l = 0; l < tree.size(); ++l) {\n        assert(tree.get(l) == a[l]);\n\
    \        int best = l;\n        for (int r = l + 1; r <= tree.size(); ++r) {\n\
    \            if (a[r - 1] < a[best]) best = r - 1;\n            assert(tree.argmin(l,\
    \ r) == best && tree.min(l, r) == a[best]);\n        }\n    }\n}\n\nvoid check()\
    \ {\n    RangeLinearAddRangeMin<> empty({});\n    assert(empty.empty());\n   \
    \ empty.add(0, 0, 1, -1);\n    RangeLinearAddRangeMin<> wide({LLONG_MAX, LLONG_MIN,\
    \ LLONG_MAX, LLONG_MIN});\n    assert(wide.argmin(0, 4) == 1 && wide.argmin(2,\
    \ 3) == 2);\n    wide.add(3, 4, LLONG_MAX, -LLONG_MAX);\n    assert(wide.get(3)\
    \ == LLONG_MAX - 1);\n    wide.set(1, LLONG_MAX);\n    wide.set(2, LLONG_MIN);\n\
    \    check_ranges<long long>(wide, {LLONG_MAX, LLONG_MAX, LLONG_MIN, LLONG_MAX\
    \ - 1});\n    RangeLinearAddRangeMin<> large({LLONG_MAX, 0, -LLONG_MAX});\n  \
    \  large.add(0, 3, LLONG_MAX, -LLONG_MAX);\n    assert(large.min(0, 3) == 0 &&\
    \ large.argmin(0, 3) == 0);\n    large.add(0, 3, LLONG_MAX, -LLONG_MAX);\n   \
    \ assert(large.min(0, 3) == -LLONG_MAX);\n    large.set(1, 7);\n    assert(large.get(2)\
    \ == LLONG_MAX);\n\n    std::mt19937 rng(711);\n    for (int n = 1; n <= 40; ++n)\
    \ for (int shape = 0; shape < 5; ++shape) {\n        std::vector<long long> a(n);\n\
    \        for (int i = 0; i < n; ++i) {\n            if (shape == 1) a[i] = i *\
    \ i;\n            if (shape == 2) a[i] = -i * i;\n            if (shape == 3)\
    \ a[i] = int(rng() % 5);\n            if (shape == 4) a[i] = 7 * i - 5;\n    \
    \    }\n        RangeLinearAddRangeMin tree(a);\n        check_ranges(tree, a);\n\
    \        for (int t = 0; t < 250; ++t) {\n            int l = rng() % n, r = rng()\
    \ % n;\n            if (l > r) std::swap(l, r);\n            ++r;\n          \
    \  if (t % 7 == 0) l = 0, r = n;\n            int x = int(rng() % 41) - 20, y\
    \ = int(rng() % 91) - 45;\n            if (t % 11 == 0) tree.set(l, a[l] = y);\n\
    \            else if (t % 2 == 0) {\n                tree.add(l, r, x, y);\n \
    \               for (int i = l; i < r; ++i) a[i] += x * i + y;\n            }\n\
    \            const int best = int(std::min_element(a.begin() + l, a.begin() +\
    \ r) - a.begin());\n            assert(tree.min(l, r) == a[best] && tree.argmin(l,\
    \ r) == best);\n            assert(tree.get(l) == a[l]);\n        }\n        check_ranges(tree,\
    \ a);\n    }\n\n    // Collinear bridges at several heights, including a non-power-of-two\
    \ size.\n    std::vector<int> flat(65);\n    RangeLinearAddRangeMin tree(flat);\n\
    \    for (int i = 0; i < 65; ++i) {\n        tree.add(0, 65, 1, -32);\n      \
    \  tree.add(i, i, INT_MAX, INT_MIN);\n        tree.add(i, i + 1, 0, -1);\n   \
    \     tree.set(i, i - 32);\n        tree.add(0, 65, -1, 32);\n        check_ranges(tree,\
    \ flat);\n    }\n}\n\nint main() {\n    check();\n    m1une::utilities::FastInput\
    \ in;\n    m1une::utilities::FastOutput out;\n    int n, q;\n    if (!in.read(n,\
    \ q)) return 0;\n    std::vector<long long> a(n);\n    in.read(a);\n    RangeLinearAddRangeMin\
    \ tree(std::move(a));\n    while (q--) {\n        int t, l, r;\n        in >>\
    \ t >> l >> r;\n        if (t == 0) {\n            long long x, y;\n         \
    \   in >> x >> y;\n            tree.add(l, r, x, y);\n        } else out.println(tree.min(l,\
    \ r));\n    }\n}\n"
  dependsOn:
  - ds/range_query/range_linear_add_range_min.hpp
  - utilities/fast_io.hpp
  isVerificationFile: true
  path: verify/ds/range_query/range_linear_add_range_min.test.cpp
  requiredBy: []
  timestamp: '2026-12-25 01:10:31+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/ds/range_query/range_linear_add_range_min.test.cpp
layout: document
redirect_from:
- /verify/verify/ds/range_query/range_linear_add_range_min.test.cpp
- /verify/verify/ds/range_query/range_linear_add_range_min.test.cpp.html
title: verify/ds/range_query/range_linear_add_range_min.test.cpp
---
