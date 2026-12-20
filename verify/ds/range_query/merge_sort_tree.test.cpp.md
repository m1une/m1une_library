---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: ds/range_query/merge_sort_tree.hpp
    title: Merge Sort Tree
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
    PROBLEM: https://judge.yosupo.jp/problem/static_range_frequency
    links:
    - https://judge.yosupo.jp/problem/static_range_frequency
  bundledCode: "#line 1 \"verify/ds/range_query/merge_sort_tree.test.cpp\"\n#define\
    \ PROBLEM \"https://judge.yosupo.jp/problem/static_range_frequency\"\n\n#line\
    \ 1 \"ds/range_query/merge_sort_tree.hpp\"\n\n\n\n#include <algorithm>\n#include\
    \ <cassert>\n#include <concepts>\n#include <cstddef>\n#include <iterator>\n#include\
    \ <limits>\n#include <optional>\n#include <type_traits>\n#include <utility>\n\
    #include <vector>\n\nnamespace m1une {\nnamespace ds {\n\n// Static range counting,\
    \ sums, and order statistics for arbitrary ordered values.\ntemplate <class T,\
    \ class Sum = std::conditional_t<std::is_integral_v<T> && (sizeof(T) <= 4), long\
    \ long, T>>\nclass MergeSortTree {\n   private:\n    static constexpr bool supports_sum\
    \ = requires(Sum left, Sum right, const T& value) {\n        Sum{};\n        static_cast<Sum>(value);\n\
    \        { left + right } -> std::convertible_to<Sum>;\n        { left - right\
    \ } -> std::convertible_to<Sum>;\n    };\n\n    // Each level consists of consecutive\
    \ sorted runs of the same width,\n    // with a possibly shorter final run. Level\
    \ zero is the original input.\n    using StoredSum = std::conditional_t<supports_sum,\
    \ Sum, unsigned char>;\n    using Iterator = typename std::vector<T>::const_iterator;\n\
    \    struct Level {\n        std::vector<T> values;\n        std::vector<StoredSum>\
    \ prefix;\n    };\n\n    struct Node {\n        const Level& level;\n        int\
    \ offset, length;\n\n        Iterator begin() const { return level.values.begin()\
    \ + offset; }\n        Iterator end() const { return begin() + length; }\n\n \
    \       // Inclusive prefixes restart at each run, with no extra zero slot.\n\
    \        Sum prefix(int count) const requires(supports_sum) {\n            if\
    \ (count == 0) return Sum{};\n            if (length == 1) return static_cast<Sum>(level.values[offset]);\n\
    \            return level.prefix[offset + count - 1];\n        }\n    };\n\n \
    \   int _n;\n    std::vector<Level> _levels;\n    std::vector<T> _sorted_values;\n\
    \    std::vector<StoredSum> _original_prefix_sum;\n\n    template <class Callback>\n\
    \    void visit(int left, int right, Callback&& callback) const {\n        int\
    \ height = 0;\n        while (left < right) {\n            int width = 1 << height;\n\
    \            if (left & 1) callback(Node{_levels[height], left++ * width, width});\n\
    \            if (right & 1) callback(Node{_levels[height], --right * width, width});\n\
    \            left >>= 1;\n            right >>= 1;\n            ++height;\n  \
    \      }\n    }\n\n    static bool equivalent(const T& left, const T& right) {\n\
    \        return !(left < right) && !(right < left);\n    }\n\n   public:\n   \
    \ MergeSortTree() : MergeSortTree(std::vector<T>()) {}\n\n    explicit MergeSortTree(const\
    \ std::vector<T>& values) : _n(int(values.size())) {\n        assert(values.size()\
    \ <= std::size_t(std::numeric_limits<int>::max()));\n        if constexpr (supports_sum)\
    \ {\n            _original_prefix_sum.reserve(values.size() + 1);\n          \
    \  _original_prefix_sum.push_back(Sum{});\n            for (const T& value : values)\
    \ {\n                _original_prefix_sum.push_back(_original_prefix_sum.back()\
    \ + static_cast<Sum>(value));\n            }\n        }\n\n        const std::size_t\
    \ n = values.size();\n        // Singletons use the input values directly for\
    \ filtered sums.\n        _levels.push_back(Level{values, {}});\n        for (std::size_t\
    \ half = 1; half < n; half *= 2) {\n            const auto width = 2 * half;\n\
    \            auto& row = _levels.emplace_back();\n            const auto& prev\
    \ = _levels[_levels.size() - 2].values;\n            row.values.reserve(n);\n\
    \            for (std::size_t start = 0; start < n; start += width) {\n      \
    \          auto mid = prev.begin() + std::min(n, start + half);\n            \
    \    auto last = prev.begin() + std::min(n, start + width);\n                std::merge(prev.begin()\
    \ + start, mid, mid, last, std::back_inserter(row.values));\n            }\n \
    \           if constexpr (supports_sum) {\n                row.prefix.reserve(n);\n\
    \                for (std::size_t start = 0; start < n; start += width) {\n  \
    \                  Sum total{};\n                    const auto last = std::min(n,\
    \ start + width);\n                    for (std::size_t i = start; i < last; ++i)\
    \ {\n                        total = total + static_cast<Sum>(row.values[i]);\n\
    \                        row.prefix.push_back(total);\n                    }\n\
    \                }\n            }\n        }\n        const auto& sorted = _levels.back().values;\n\
    \        std::unique_copy(sorted.begin(), sorted.end(), std::back_inserter(_sorted_values),\
    \ equivalent);\n    }\n\n    int size() const {\n        return _n;\n    }\n\n\
    \    bool empty() const {\n        return _n == 0;\n    }\n\n    typename std::vector<T>::const_reference\
    \ get(int position) const {\n        assert(0 <= position && position < _n);\n\
    \        return _levels.front().values[position];\n    }\n\n    typename std::vector<T>::const_reference\
    \ operator[](int position) const {\n        return get(position);\n    }\n\n \
    \   int count_less(int left, int right, const T& upper) const {\n        assert(0\
    \ <= left && left <= right && right <= _n);\n        int result = 0;\n       \
    \ visit(left, right, [&](const Node& node) {\n            result += int(std::lower_bound(node.begin(),\
    \ node.end(), upper) - node.begin());\n        });\n        return result;\n \
    \   }\n\n    int count_less_equal(int left, int right, const T& upper) const {\n\
    \        assert(0 <= left && left <= right && right <= _n);\n        int result\
    \ = 0;\n        visit(left, right, [&](const Node& node) {\n            result\
    \ += int(std::upper_bound(node.begin(), node.end(), upper) - node.begin());\n\
    \        });\n        return result;\n    }\n\n    int count(int left, int right,\
    \ const T& value) const {\n        assert(0 <= left && left <= right && right\
    \ <= _n);\n        int result = 0;\n        visit(left, right, [&](const Node&\
    \ node) {\n            auto range = std::equal_range(node.begin(), node.end(),\
    \ value);\n            result += int(range.second - range.first);\n        });\n\
    \        return result;\n    }\n\n    int count(int left, int right, const T&\
    \ lower, const T& upper) const {\n        assert(0 <= left && left <= right &&\
    \ right <= _n);\n        if (!(lower < upper)) return 0;\n        int result =\
    \ 0;\n        visit(left, right, [&](const Node& node) {\n            auto first\
    \ = std::lower_bound(node.begin(), node.end(), lower);\n            auto last\
    \ = std::lower_bound(node.begin(), node.end(), upper);\n            result +=\
    \ int(last - first);\n        });\n        return result;\n    }\n\n    Sum range_sum(int\
    \ left, int right) const requires(supports_sum) {\n        assert(0 <= left &&\
    \ left <= right && right <= _n);\n        return _original_prefix_sum[right] -\
    \ _original_prefix_sum[left];\n    }\n\n    Sum sum_less(int left, int right,\
    \ const T& upper) const requires(supports_sum) {\n        assert(0 <= left &&\
    \ left <= right && right <= _n);\n        Sum result{};\n        visit(left, right,\
    \ [&](const Node& node) {\n            auto iterator = std::lower_bound(node.begin(),\
    \ node.end(), upper);\n            int position = int(iterator - node.begin());\n\
    \            result = result + node.prefix(position);\n        });\n        return\
    \ result;\n    }\n\n    Sum sum_less_equal(int left, int right, const T& upper)\
    \ const requires(supports_sum) {\n        assert(0 <= left && left <= right &&\
    \ right <= _n);\n        Sum result{};\n        visit(left, right, [&](const Node&\
    \ node) {\n            auto iterator = std::upper_bound(node.begin(), node.end(),\
    \ upper);\n            int position = int(iterator - node.begin());\n        \
    \    result = result + node.prefix(position);\n        });\n        return result;\n\
    \    }\n\n    Sum sum(int left, int right, const T& value) const requires(supports_sum)\
    \ {\n        assert(0 <= left && left <= right && right <= _n);\n        Sum result{};\n\
    \        visit(left, right, [&](const Node& node) {\n            auto range =\
    \ std::equal_range(node.begin(), node.end(), value);\n            int first =\
    \ int(range.first - node.begin());\n            int last = int(range.second -\
    \ node.begin());\n            result = result + (node.prefix(last) - node.prefix(first));\n\
    \        });\n        return result;\n    }\n\n    Sum sum(int left, int right,\
    \ const T& lower, const T& upper) const\n        requires(supports_sum) {\n  \
    \      assert(0 <= left && left <= right && right <= _n);\n        if (!(lower\
    \ < upper)) return Sum{};\n        Sum result{};\n        visit(left, right, [&](const\
    \ Node& node) {\n            auto first_iterator = std::lower_bound(node.begin(),\
    \ node.end(), lower);\n            auto last_iterator = std::lower_bound(node.begin(),\
    \ node.end(), upper);\n            int first = int(first_iterator - node.begin());\n\
    \            int last = int(last_iterator - node.begin());\n            result\
    \ = result + (node.prefix(last) - node.prefix(first));\n        });\n        return\
    \ result;\n    }\n\n    T kth_smallest(int left, int right, int k) const {\n \
    \       assert(0 <= left && left <= right && right <= _n);\n        assert(0 <=\
    \ k && k < right - left);\n        int low = 0;\n        int high = int(_sorted_values.size())\
    \ - 1;\n        while (low < high) {\n            int middle = low + (high - low)\
    \ / 2;\n            if (count_less_equal(left, right, _sorted_values[middle])\
    \ > k) {\n                high = middle;\n            } else {\n             \
    \   low = middle + 1;\n            }\n        }\n        return _sorted_values[low];\n\
    \    }\n\n    T kth_largest(int left, int right, int k) const {\n        assert(0\
    \ <= left && left <= right && right <= _n);\n        assert(0 <= k && k < right\
    \ - left);\n        return kth_smallest(left, right, right - left - 1 - k);\n\
    \    }\n\n    std::optional<T> prev_value(int left, int right, const T& upper)\
    \ const {\n        assert(0 <= left && left <= right && right <= _n);\n      \
    \  std::optional<T> result;\n        visit(left, right, [&](const Node& node)\
    \ {\n            auto iterator = std::lower_bound(node.begin(), node.end(), upper);\n\
    \            if (iterator == node.begin()) return;\n            --iterator;\n\
    \            if (!result || *result < *iterator) result = *iterator;\n       \
    \ });\n        return result;\n    }\n\n    std::optional<T> next_value(int left,\
    \ int right, const T& lower) const {\n        assert(0 <= left && left <= right\
    \ && right <= _n);\n        std::optional<T> result;\n        visit(left, right,\
    \ [&](const Node& node) {\n            auto iterator = std::lower_bound(node.begin(),\
    \ node.end(), lower);\n            if (iterator == node.end()) return;\n     \
    \       if (!result || *iterator < *result) result = *iterator;\n        });\n\
    \        return result;\n    }\n};\n\n}  // namespace ds\n}  // namespace m1une\n\
    \n\n#line 4 \"verify/ds/range_query/merge_sort_tree.test.cpp\"\n\n#line 7 \"verify/ds/range_query/merge_sort_tree.test.cpp\"\
    \n#include <cstdint>\n#line 1 \"utilities/fast_io.hpp\"\n\n\n\n#line 5 \"utilities/fast_io.hpp\"\
    \n#include <array>\n#include <cerrno>\n#include <charconv>\n#line 9 \"utilities/fast_io.hpp\"\
    \n#include <cstdio>\n#include <cstdlib>\n#line 12 \"utilities/fast_io.hpp\"\n\
    #include <cstring>\n#line 14 \"utilities/fast_io.hpp\"\n#include <string>\n#include\
    \ <sys/stat.h>\n#line 18 \"utilities/fast_io.hpp\"\n#include <unistd.h>\n#line\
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
    \        }\n        return _length != 0;\n    }\n\n    template <class T>\n  \
    \  bool read_integer_from_stream(T& value) {\n        if (!skip_spaces()) return\
    \ false;\n        int c = read_char_raw();\n\n        bool negative = false;\n\
    \        if (c == '-') {\n            negative = true;\n            c = read_char_raw();\n\
    \        }\n\n        if constexpr (internal::is_signed_v<T>) {\n            T\
    \ result = 0;\n            while ('0' <= c && c <= '9') {\n                result\
    \ = negative ? result * 10 - (c - '0')\n                                  : result\
    \ * 10 + (c - '0');\n                c = read_char_raw();\n            }\n   \
    \         value = result;\n        } else {\n            T result = 0;\n     \
    \       while ('0' <= c && c <= '9') {\n                result = result * 10 +\
    \ T(c - '0');\n                c = read_char_raw();\n            }\n         \
    \   value = negative ? T(0) - result : result;\n        }\n        return true;\n\
    \    }\n\n    bool prepare_number() {\n        if (_length - _position >= 64)\
    \ return true;\n        const int remaining = _length - _position;\n        if\
    \ (remaining > 0) std::memmove(_buffer, _buffer + _position, remaining);\n   \
    \     const int added = int(std::fread(_buffer + remaining, 1, buffer_size - remaining,\
    \ _stream));\n        _position = 0;\n        _length = remaining + added;\n \
    \       if (_length < buffer_size) _buffer[_length] = '\\0';\n        return _length\
    \ != 0;\n    }\n\n   public:\n    explicit FastInput(std::FILE* stream = stdin)\n\
    \        : _stream(stream),\n          _position(0),\n          _length(0),\n\
    \          _file_descriptor(::fileno(stream)),\n          _streaming([&] {\n \
    \             struct stat status;\n              return _file_descriptor >= 0\n\
    \                     && ::fstat(_file_descriptor, &status) == 0\n           \
    \          && !S_ISREG(status.st_mode);\n          }()) {}\n\n    FastInput(const\
    \ FastInput&) = delete;\n    FastInput& operator=(const FastInput&) = delete;\n\
    \n    int read_char_raw() {\n        if (_position == _length && !refill()) return\
    \ EOF;\n        return _buffer[_position++];\n    }\n\n    bool skip_spaces()\
    \ {\n        int c = read_char_raw();\n        while (c != EOF && c <= ' ') c\
    \ = read_char_raw();\n        if (c == EOF) return false;\n        --_position;\n\
    \        return true;\n    }\n\n    bool read(char& value) {\n        if (!skip_spaces())\
    \ return false;\n        value = char(read_char_raw());\n        return true;\n\
    \    }\n\n    bool read(std::string& value) {\n        if (!skip_spaces()) return\
    \ false;\n        value.clear();\n        while (true) {\n            const int\
    \ begin = _position;\n            while (_position < _length &&\n            \
    \       static_cast<unsigned char>(_buffer[_position]) > ' ') {\n            \
    \    ++_position;\n            }\n            value.append(_buffer + begin, _position\
    \ - begin);\n            if (_position < _length) {\n                ++_position;\n\
    \                return true;\n            }\n            if (!refill()) return\
    \ true;\n        }\n    }\n\n    bool read(bool& value) {\n        int x;\n  \
    \      if (!read(x)) return false;\n        value = x != 0;\n        return true;\n\
    \    }\n\n    template <class T>\n    std::enable_if_t<\n        internal::is_integral_v<T>\n\
    \            && !std::is_same_v<std::remove_cv_t<T>, bool>\n            && !std::is_same_v<std::remove_cv_t<T>,\
    \ char>,\n        bool\n    >\n    read(T& value) {\n        if (_streaming) return\
    \ read_integer_from_stream(value);\n        if (!prepare_number()) return false;\n\
    \        int c = static_cast<unsigned char>(_buffer[_position++]);\n        while\
    \ (c <= ' ') c = static_cast<unsigned char>(_buffer[_position++]);\n\n       \
    \ bool negative = false;\n        if (c == '-') {\n            negative = true;\n\
    \            c = static_cast<unsigned char>(_buffer[_position++]);\n        }\n\
    \n        if constexpr (internal::is_signed_v<T>) {\n            T result = 0;\n\
    \            while ('0' <= c && c <= '9') {\n                const int first =\
    \ c - '0';\n                const int second = static_cast<unsigned char>(_buffer[_position])\
    \ - '0';\n                if (0 <= second && second <= 9) {\n                \
    \    result = negative ? result * 100 - (first * 10 + second)\n              \
    \                        : result * 100 + (first * 10 + second);\n           \
    \         ++_position;\n                } else {\n                    result =\
    \ negative ? result * 10 - first : result * 10 + first;\n                }\n \
    \               c = static_cast<unsigned char>(_buffer[_position++]);\n      \
    \      }\n            value = result;\n        } else {\n            T result\
    \ = 0;\n            while ('0' <= c && c <= '9') {\n                const unsigned\
    \ first = unsigned(c - '0');\n                const int second = static_cast<unsigned\
    \ char>(_buffer[_position]) - '0';\n                if (0 <= second && second\
    \ <= 9) {\n                    result = result * 100 + T(first * 10 + unsigned(second));\n\
    \                    ++_position;\n                } else {\n                \
    \    result = result * 10 + T(first);\n                }\n                c =\
    \ static_cast<unsigned char>(_buffer[_position++]);\n            }\n         \
    \   value = negative ? T(0) - result : result;\n        }\n        if (_position\
    \ > _length) _position = _length;\n        return true;\n    }\n\n    template\
    \ <class T>\n    std::enable_if_t<std::is_floating_point_v<T>, bool>\n    read(T&\
    \ value) {\n        if (!skip_spaces()) return false;\n        int c = read_char_raw();\n\
    \        bool negative = false;\n        if (c == '-' || c == '+') {\n       \
    \     negative = c == '-';\n            c = read_char_raw();\n        }\n\n  \
    \      long double result = 0;\n        while ('0' <= c && c <= '9') {\n     \
    \       result = result * 10 + (c - '0');\n            c = read_char_raw();\n\
    \        }\n        if (c == '.') {\n            long double place = 0.1L;\n \
    \           c = read_char_raw();\n            while ('0' <= c && c <= '9') {\n\
    \                result += (c - '0') * place;\n                place *= 0.1L;\n\
    \                c = read_char_raw();\n            }\n        }\n        if (c\
    \ == 'e' || c == 'E') {\n            c = read_char_raw();\n            bool exponent_negative\
    \ = false;\n            if (c == '-' || c == '+') {\n                exponent_negative\
    \ = c == '-';\n                c = read_char_raw();\n            }\n         \
    \   int exponent = 0;\n            while ('0' <= c && c <= '9') {\n          \
    \      exponent = exponent * 10 + (c - '0');\n                c = read_char_raw();\n\
    \            }\n            long double scale = 1;\n            long double power\
    \ = 10;\n            while (exponent > 0) {\n                if (exponent & 1)\
    \ scale *= power;\n                power *= power;\n                exponent >>=\
    \ 1;\n            }\n            result = exponent_negative ? result / scale :\
    \ result * scale;\n        }\n        value = static_cast<T>(negative ? -result\
    \ : result);\n        return true;\n    }\n\n    template <class T>\n    std::enable_if_t<\n\
    \        internal::has_val_method_v<T>\n            && !internal::is_integral_v<T>\n\
    \            && !internal::is_range_v<T>,\n        bool\n    >\n    read(T& value)\
    \ {\n        long long x;\n        if (!read(x)) return false;\n        if constexpr\
    \ (internal::has_static_mod_raw_v<T>) {\n            if (x >= 0 && uint64_t(x)\
    \ < uint64_t(T::mod())) {\n                value = T::raw(uint32_t(x));\n    \
    \        } else {\n                value = T(x);\n            }\n        } else\
    \ {\n            value = T(x);\n        }\n        return true;\n    }\n\n   \
    \ template <class First, class Second>\n    bool read(std::pair<First, Second>&\
    \ value) {\n        if (!read(value.first)) return false;\n        return read(value.second);\n\
    \    }\n\n    template <class Range>\n    std::enable_if_t<\n        internal::is_range_v<Range>\n\
    \            && !internal::is_string_like_v<Range>,\n        bool\n    >\n   \
    \ read(Range& range) {\n        using StoredValue = internal::range_stored_value_t<Range>;\n\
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
    \    );\n        if (error != std::errc()) std::abort();\n        for (const char*\
    \ pointer = digits; pointer != end; pointer++) {\n            write_char(*pointer);\n\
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
    \ m1une\n\n\n#line 12 \"verify/ds/range_query/merge_sort_tree.test.cpp\"\n\nnamespace\
    \ {\n\ntemplate <class Tree>\nconcept HasSums = requires(const Tree& t) {\n  \
    \  t.range_sum(0, 0);\n    t.sum_less(0, 0, 1);\n    t.sum(0, 0, 1);\n};\n\nusing\
    \ CountTree = m1une::ds::MergeSortTree<int, void>;\nstatic_assert(!HasSums<CountTree>);\n\
    static_assert(HasSums<m1une::ds::MergeSortTree<int>>);\n\nvoid test_fixed() {\n\
    \    const std::vector<int> billion(3, 1'000'000'000);\n    m1une::ds::MergeSortTree<int>\
    \ defaults(billion);\n    assert(defaults.range_sum(0, 3) == 3'000'000'000LL);\n\
    \    assert(defaults.sum(0, 3, 1'000'000'000) == 3'000'000'000LL);\n    assert(CountTree(billion).count(0,\
    \ 3, 1'000'000'000) == 3);\n    m1une::ds::MergeSortTree<unsigned> u(std::vector<unsigned>{~0U,\
    \ ~0U});\n    assert(u.range_sum(0, 2) == 2LL * ~0U);\n\n    m1une::ds::MergeSortTree<bool>\
    \ flags(std::vector<bool>{true, false, true});\n    assert(flags.get(0) && !flags[1]);\n\
    \    assert(flags.sum_less_equal(0, 3, true) == 2);\n    assert(flags.kth_smallest(0,\
    \ 3, 0) == false);\n\n    m1une::ds::MergeSortTree<int> empty;\n    assert(empty.empty());\n\
    \    assert(empty.size() == 0);\n    assert(empty.count(0, 0, 7) == 0);\n    assert(empty.count_less(0,\
    \ 0, 7) == 0);\n    assert(empty.range_sum(0, 0) == 0);\n    assert(empty.sum_less_equal(0,\
    \ 0, 7) == 0);\n    assert(!empty.prev_value(0, 0, 7));\n    assert(!empty.next_value(0,\
    \ 0, 7));\n\n    std::vector<std::string> words = {\"pear\", \"apple\", \"pear\"\
    , \"plum\"};\n    m1une::ds::MergeSortTree<std::string> strings(words);\n    assert(strings.count(0,\
    \ 4, std::string(\"pear\")) == 2);\n    assert(strings.count(0, 4, std::string(\"\
    a\"), std::string(\"q\")) == 4);\n    assert(strings.kth_smallest(0, 4, 0) ==\
    \ \"apple\");\n    assert(strings.prev_value(0, 4, std::string(\"pear\")).value()\
    \ == \"apple\");\n    assert(strings.next_value(0, 4, std::string(\"pebble\")).value()\
    \ == \"plum\");\n\n    std::vector<int> large = {1'000'000'000, 1'000'000'000,\
    \ -1'000'000'000};\n    m1une::ds::MergeSortTree<int, long long> wide(large);\n\
    \    assert(wide.range_sum(0, 3) == 1'000'000'000LL);\n    assert(wide.sum_less_equal(0,\
    \ 3, 1'000'000'000) == 1'000'000'000LL);\n}\n\nvoid test_randomized() {\n    std::uint64_t\
    \ state = 123456789;\n    auto random = [&state]() {\n        state ^= state <<\
    \ 7;\n        state ^= state >> 9;\n        return state;\n    };\n\n    for (int\
    \ trial = 0; trial < 500; trial++) {\n        int size = int(random() % 60);\n\
    \        std::vector<int> values(size);\n        for (int& value : values) value\
    \ = int(random() % 41) - 20;\n        m1une::ds::MergeSortTree<int> tree(values);\n\
    \        CountTree counts(values);\n        assert(tree.size() == size);\n   \
    \     assert(tree.empty() == values.empty());\n        for (int i = 0; i < size;\
    \ i++) assert(tree[i] == values[i]);\n\n        for (int query = 0; query < 300;\
    \ query++) {\n            int left = int(random() % (size + 1));\n           \
    \ int right = int(random() % (size + 1));\n            if (left > right) std::swap(left,\
    \ right);\n            int lower = int(random() % 51) - 25;\n            int upper\
    \ = int(random() % 51) - 25;\n            if (lower > upper) std::swap(lower,\
    \ upper);\n\n            int less = 0;\n            int less_equal = 0;\n    \
    \        int equal = 0;\n            int between = 0;\n            int total_sum\
    \ = 0;\n            int less_sum = 0;\n            int less_equal_sum = 0;\n \
    \           int equal_sum = 0;\n            int between_sum = 0;\n           \
    \ std::optional<int> previous;\n            std::optional<int> next;\n       \
    \     std::vector<int> sorted;\n            for (int i = left; i < right; i++)\
    \ {\n                sorted.push_back(values[i]);\n                less += values[i]\
    \ < lower;\n                less_equal += values[i] <= lower;\n              \
    \  equal += values[i] == lower;\n                between += lower <= values[i]\
    \ && values[i] < upper;\n                total_sum += values[i];\n           \
    \     if (values[i] < lower) less_sum += values[i];\n                if (values[i]\
    \ <= lower) less_equal_sum += values[i];\n                if (values[i] == lower)\
    \ equal_sum += values[i];\n                if (lower <= values[i] && values[i]\
    \ < upper) between_sum += values[i];\n                if (values[i] < lower &&\
    \ (!previous || *previous < values[i])) {\n                    previous = values[i];\n\
    \                }\n                if (lower <= values[i] && (!next || values[i]\
    \ < *next)) {\n                    next = values[i];\n                }\n    \
    \        }\n            std::sort(sorted.begin(), sorted.end());\n\n         \
    \   assert(counts.count_less(left, right, lower) == less);\n            assert(counts.count_less_equal(left,\
    \ right, lower) == less_equal);\n            assert(counts.count(left, right,\
    \ lower) == equal);\n            assert(counts.count(left, right, lower, upper)\
    \ == between);\n            assert(counts.prev_value(left, right, lower) == previous);\n\
    \            assert(counts.next_value(left, right, lower) == next);\n        \
    \    assert(tree.count_less(left, right, lower) == less);\n            assert(tree.count_less_equal(left,\
    \ right, lower) == less_equal);\n            assert(tree.count(left, right, lower)\
    \ == equal);\n            assert(tree.count(left, right, lower, upper) == between);\n\
    \            assert(tree.range_sum(left, right) == total_sum);\n            assert(tree.sum_less(left,\
    \ right, lower) == less_sum);\n            assert(tree.sum_less_equal(left, right,\
    \ lower) == less_equal_sum);\n            assert(tree.sum(left, right, lower)\
    \ == equal_sum);\n            assert(tree.sum(left, right, lower, upper) == between_sum);\n\
    \            assert(tree.prev_value(left, right, lower) == previous);\n      \
    \      assert(tree.next_value(left, right, lower) == next);\n            if (!sorted.empty())\
    \ {\n                int k = int(random() % sorted.size());\n                assert(counts.kth_smallest(left,\
    \ right, k) == sorted[k]);\n                assert(counts.kth_largest(left, right,\
    \ k) == sorted[sorted.size() - 1 - k]);\n                assert(tree.kth_smallest(left,\
    \ right, k) == sorted[k]);\n                assert(tree.kth_largest(left, right,\
    \ k) == sorted[sorted.size() - 1 - k]);\n            }\n        }\n    }\n}\n\n\
    }  // namespace\n\nint main() {\n    m1une::utilities::FastInput fast_input;\n\
    \    m1une::utilities::FastOutput fast_output;\n\n    test_fixed();\n    test_randomized();\n\
    \    int n, query_count;\n    fast_input >> n >> query_count;\n    std::vector<int>\
    \ values(n);\n    for (int& value : values) fast_input >> value;\n\n    CountTree\
    \ tree(values);\n    while (query_count--) {\n        int left, right, value;\n\
    \        fast_input >> left >> right >> value;\n        fast_output << tree.count(left,\
    \ right, value) << '\\n';\n    }\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/static_range_frequency\"\
    \n\n#include \"../../../ds/range_query/merge_sort_tree.hpp\"\n\n#include <algorithm>\n\
    #include <cassert>\n#include <cstdint>\n#include \"../../../utilities/fast_io.hpp\"\
    \n#include <optional>\n#include <string>\n#include <vector>\n\nnamespace {\n\n\
    template <class Tree>\nconcept HasSums = requires(const Tree& t) {\n    t.range_sum(0,\
    \ 0);\n    t.sum_less(0, 0, 1);\n    t.sum(0, 0, 1);\n};\n\nusing CountTree =\
    \ m1une::ds::MergeSortTree<int, void>;\nstatic_assert(!HasSums<CountTree>);\n\
    static_assert(HasSums<m1une::ds::MergeSortTree<int>>);\n\nvoid test_fixed() {\n\
    \    const std::vector<int> billion(3, 1'000'000'000);\n    m1une::ds::MergeSortTree<int>\
    \ defaults(billion);\n    assert(defaults.range_sum(0, 3) == 3'000'000'000LL);\n\
    \    assert(defaults.sum(0, 3, 1'000'000'000) == 3'000'000'000LL);\n    assert(CountTree(billion).count(0,\
    \ 3, 1'000'000'000) == 3);\n    m1une::ds::MergeSortTree<unsigned> u(std::vector<unsigned>{~0U,\
    \ ~0U});\n    assert(u.range_sum(0, 2) == 2LL * ~0U);\n\n    m1une::ds::MergeSortTree<bool>\
    \ flags(std::vector<bool>{true, false, true});\n    assert(flags.get(0) && !flags[1]);\n\
    \    assert(flags.sum_less_equal(0, 3, true) == 2);\n    assert(flags.kth_smallest(0,\
    \ 3, 0) == false);\n\n    m1une::ds::MergeSortTree<int> empty;\n    assert(empty.empty());\n\
    \    assert(empty.size() == 0);\n    assert(empty.count(0, 0, 7) == 0);\n    assert(empty.count_less(0,\
    \ 0, 7) == 0);\n    assert(empty.range_sum(0, 0) == 0);\n    assert(empty.sum_less_equal(0,\
    \ 0, 7) == 0);\n    assert(!empty.prev_value(0, 0, 7));\n    assert(!empty.next_value(0,\
    \ 0, 7));\n\n    std::vector<std::string> words = {\"pear\", \"apple\", \"pear\"\
    , \"plum\"};\n    m1une::ds::MergeSortTree<std::string> strings(words);\n    assert(strings.count(0,\
    \ 4, std::string(\"pear\")) == 2);\n    assert(strings.count(0, 4, std::string(\"\
    a\"), std::string(\"q\")) == 4);\n    assert(strings.kth_smallest(0, 4, 0) ==\
    \ \"apple\");\n    assert(strings.prev_value(0, 4, std::string(\"pear\")).value()\
    \ == \"apple\");\n    assert(strings.next_value(0, 4, std::string(\"pebble\")).value()\
    \ == \"plum\");\n\n    std::vector<int> large = {1'000'000'000, 1'000'000'000,\
    \ -1'000'000'000};\n    m1une::ds::MergeSortTree<int, long long> wide(large);\n\
    \    assert(wide.range_sum(0, 3) == 1'000'000'000LL);\n    assert(wide.sum_less_equal(0,\
    \ 3, 1'000'000'000) == 1'000'000'000LL);\n}\n\nvoid test_randomized() {\n    std::uint64_t\
    \ state = 123456789;\n    auto random = [&state]() {\n        state ^= state <<\
    \ 7;\n        state ^= state >> 9;\n        return state;\n    };\n\n    for (int\
    \ trial = 0; trial < 500; trial++) {\n        int size = int(random() % 60);\n\
    \        std::vector<int> values(size);\n        for (int& value : values) value\
    \ = int(random() % 41) - 20;\n        m1une::ds::MergeSortTree<int> tree(values);\n\
    \        CountTree counts(values);\n        assert(tree.size() == size);\n   \
    \     assert(tree.empty() == values.empty());\n        for (int i = 0; i < size;\
    \ i++) assert(tree[i] == values[i]);\n\n        for (int query = 0; query < 300;\
    \ query++) {\n            int left = int(random() % (size + 1));\n           \
    \ int right = int(random() % (size + 1));\n            if (left > right) std::swap(left,\
    \ right);\n            int lower = int(random() % 51) - 25;\n            int upper\
    \ = int(random() % 51) - 25;\n            if (lower > upper) std::swap(lower,\
    \ upper);\n\n            int less = 0;\n            int less_equal = 0;\n    \
    \        int equal = 0;\n            int between = 0;\n            int total_sum\
    \ = 0;\n            int less_sum = 0;\n            int less_equal_sum = 0;\n \
    \           int equal_sum = 0;\n            int between_sum = 0;\n           \
    \ std::optional<int> previous;\n            std::optional<int> next;\n       \
    \     std::vector<int> sorted;\n            for (int i = left; i < right; i++)\
    \ {\n                sorted.push_back(values[i]);\n                less += values[i]\
    \ < lower;\n                less_equal += values[i] <= lower;\n              \
    \  equal += values[i] == lower;\n                between += lower <= values[i]\
    \ && values[i] < upper;\n                total_sum += values[i];\n           \
    \     if (values[i] < lower) less_sum += values[i];\n                if (values[i]\
    \ <= lower) less_equal_sum += values[i];\n                if (values[i] == lower)\
    \ equal_sum += values[i];\n                if (lower <= values[i] && values[i]\
    \ < upper) between_sum += values[i];\n                if (values[i] < lower &&\
    \ (!previous || *previous < values[i])) {\n                    previous = values[i];\n\
    \                }\n                if (lower <= values[i] && (!next || values[i]\
    \ < *next)) {\n                    next = values[i];\n                }\n    \
    \        }\n            std::sort(sorted.begin(), sorted.end());\n\n         \
    \   assert(counts.count_less(left, right, lower) == less);\n            assert(counts.count_less_equal(left,\
    \ right, lower) == less_equal);\n            assert(counts.count(left, right,\
    \ lower) == equal);\n            assert(counts.count(left, right, lower, upper)\
    \ == between);\n            assert(counts.prev_value(left, right, lower) == previous);\n\
    \            assert(counts.next_value(left, right, lower) == next);\n        \
    \    assert(tree.count_less(left, right, lower) == less);\n            assert(tree.count_less_equal(left,\
    \ right, lower) == less_equal);\n            assert(tree.count(left, right, lower)\
    \ == equal);\n            assert(tree.count(left, right, lower, upper) == between);\n\
    \            assert(tree.range_sum(left, right) == total_sum);\n            assert(tree.sum_less(left,\
    \ right, lower) == less_sum);\n            assert(tree.sum_less_equal(left, right,\
    \ lower) == less_equal_sum);\n            assert(tree.sum(left, right, lower)\
    \ == equal_sum);\n            assert(tree.sum(left, right, lower, upper) == between_sum);\n\
    \            assert(tree.prev_value(left, right, lower) == previous);\n      \
    \      assert(tree.next_value(left, right, lower) == next);\n            if (!sorted.empty())\
    \ {\n                int k = int(random() % sorted.size());\n                assert(counts.kth_smallest(left,\
    \ right, k) == sorted[k]);\n                assert(counts.kth_largest(left, right,\
    \ k) == sorted[sorted.size() - 1 - k]);\n                assert(tree.kth_smallest(left,\
    \ right, k) == sorted[k]);\n                assert(tree.kth_largest(left, right,\
    \ k) == sorted[sorted.size() - 1 - k]);\n            }\n        }\n    }\n}\n\n\
    }  // namespace\n\nint main() {\n    m1une::utilities::FastInput fast_input;\n\
    \    m1une::utilities::FastOutput fast_output;\n\n    test_fixed();\n    test_randomized();\n\
    \    int n, query_count;\n    fast_input >> n >> query_count;\n    std::vector<int>\
    \ values(n);\n    for (int& value : values) fast_input >> value;\n\n    CountTree\
    \ tree(values);\n    while (query_count--) {\n        int left, right, value;\n\
    \        fast_input >> left >> right >> value;\n        fast_output << tree.count(left,\
    \ right, value) << '\\n';\n    }\n}\n"
  dependsOn:
  - ds/range_query/merge_sort_tree.hpp
  - utilities/fast_io.hpp
  isVerificationFile: true
  path: verify/ds/range_query/merge_sort_tree.test.cpp
  requiredBy: []
  timestamp: '2026-12-20 19:39:40+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/ds/range_query/merge_sort_tree.test.cpp
layout: document
redirect_from:
- /verify/verify/ds/range_query/merge_sort_tree.test.cpp
- /verify/verify/ds/range_query/merge_sort_tree.test.cpp.html
title: verify/ds/range_query/merge_sort_tree.test.cpp
---
