---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: ds/detail/dynamic_array_common.hpp
    title: ds/detail/dynamic_array_common.hpp
  - icon: ':heavy_check_mark:'
    path: ds/dynamic_array/dynamic_monoid_array.hpp
    title: Dynamic Monoid Array
  - icon: ':heavy_check_mark:'
    path: monoid/add.hpp
    title: Add Monoid
  - icon: ':heavy_check_mark:'
    path: monoid/concept.hpp
    title: Monoid Concept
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
    PROBLEM: https://onlinejudge.u-aizu.ac.jp/problems/DSL_2_B
    links:
    - https://onlinejudge.u-aizu.ac.jp/problems/DSL_2_B
  bundledCode: "#line 1 \"verify/ds/dynamic_array/dynamic_monoid_array.test.cpp\"\n\
    #define PROBLEM \"https://onlinejudge.u-aizu.ac.jp/problems/DSL_2_B\"\n\n#line\
    \ 1 \"utilities/fast_io.hpp\"\n\n\n\n#include <algorithm>\n#include <array>\n\
    #include <cerrno>\n#include <charconv>\n#include <cstddef>\n#include <cstdio>\n\
    #include <cstdlib>\n#include <cstdint>\n#include <cstring>\n#include <iterator>\n\
    #include <string>\n#include <sys/stat.h>\n#include <type_traits>\n#include <utility>\n\
    #include <unistd.h>\n#include <vector>\n\nnamespace m1une {\nnamespace utilities\
    \ {\n\nstruct FastOutput;\n\nnamespace internal {\n\n// Shared with the convenience\
    \ helpers in template.hpp.\ninline FastOutput* standard_output_instance = nullptr;\n\
    \n// Detect std::begin(x), std::end(x).\ntemplate <class T, class = void>\nstruct\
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
    \ m1une\n\n\n#line 4 \"verify/ds/dynamic_array/dynamic_monoid_array.test.cpp\"\
    \n\n#include <bits/stdc++.h>\nusing namespace std;\n\n#line 1 \"ds/dynamic_array/dynamic_monoid_array.hpp\"\
    \n\n\n\n#line 6 \"ds/dynamic_array/dynamic_monoid_array.hpp\"\n#include <concepts>\n\
    #line 8 \"ds/dynamic_array/dynamic_monoid_array.hpp\"\n#include <initializer_list>\n\
    #line 11 \"ds/dynamic_array/dynamic_monoid_array.hpp\"\n\n#line 1 \"monoid/concept.hpp\"\
    \n\n\n\n#line 5 \"monoid/concept.hpp\"\n\nnamespace m1une {\nnamespace monoid\
    \ {\n\n// Concept to check if a type satisfies the requirements of a Monoid.\n\
    // A Monoid must have a `value_type`, an identity element `id()`, and an associative\
    \ binary operation `op()`.\ntemplate <typename M>\nconcept IsMonoid = requires(typename\
    \ M::value_type a, typename M::value_type b) {\n    // 1. Must define `value_type`\n\
    \    typename M::value_type;\n\n    // 2. Must have a static method `id()` returning\
    \ `value_type`\n    { M::id() } -> std::same_as<typename M::value_type>;\n\n \
    \   // 3. Must have a static method `op(a, b)` returning `value_type`\n    { M::op(a,\
    \ b) } -> std::same_as<typename M::value_type>;\n};\n\n// Concept for groups.\
    \ A type satisfying this concept must also obey the group\n// laws; concepts can\
    \ check the interface but not the algebraic properties.\ntemplate <typename M>\n\
    concept IsGroup = IsMonoid<M> && requires(typename M::value_type a) {\n    { M::inv(a)\
    \ } -> std::same_as<typename M::value_type>;\n};\n\n// Concept for commutative\
    \ groups. Commutativity is a semantic requirement and\n// cannot be checked by\
    \ a C++ concept.\ntemplate <typename M>\nconcept IsCommutativeGroup = IsGroup<M>;\n\
    \n}  // namespace monoid\n}  // namespace m1une\n\n\n#line 13 \"ds/dynamic_array/dynamic_monoid_array.hpp\"\
    \n\n#line 1 \"ds/detail/dynamic_array_common.hpp\"\n\n\n\n#line 11 \"ds/detail/dynamic_array_common.hpp\"\
    \n\nnamespace m1une {\nnamespace ds {\nnamespace detail {\n\ntemplate <class M>\n\
    inline constexpr bool array_commutative = [] {\n    if constexpr (requires { M::commutative;\
    \ }) return bool(M::commutative);\n    else return false;\n}();\n\nstruct EmptyArrayProduct\
    \ {};\n\ntemplate <class M>\nusing ArrayReverseProduct = std::conditional_t<array_commutative<M>,\
    \ EmptyArrayProduct, typename M::value_type>;\n\ntemplate <class M>\nArrayReverseProduct<M>\
    \ array_reverse_product(const typename M::value_type& value) {\n    if constexpr\
    \ (array_commutative<M>) return {};\n    else return value;\n}\n\n// Sample a\
    \ fresh rank for each join. Reusing fixed priorities would turn\n// repeated concatenation\
    \ of the same sequence into a chain.\ninline int array_random_rank(std::uint32_t&\
    \ state, int size) {\n    state ^= state << 13;\n    state ^= state >> 17;\n \
    \   state ^= state << 5;\n    return int((std::uint64_t(state) * size) >> 32);\n\
    }\n\n// An erased range is a detached tree. Reclaim one node per allocation\n\
    // without walking the entire range at erase time. Zero is the sentinel.\ntemplate\
    \ <class Node>\nclass DynamicArrayPool {\n    std::vector<Node> nodes;\n    int\
    \ free_head = 0;\n\n   public:\n    DynamicArrayPool() : nodes(1) {}\n\n    Node&\
    \ operator[](int t) { return nodes[t]; }\n    const Node& operator[](int t) const\
    \ { return nodes[t]; }\n\n    // Keep some growth room after a bulk build. Otherwise\
    \ inserting even\n    // one element can move the whole tree and briefly keep\
    \ two copies alive.\n    void reserve(std::size_t n) {\n        std::size_t extra\
    \ = n / 8;\n        if (n <= nodes.max_size() && extra <= nodes.max_size() - n)\
    \ n += extra;\n        nodes.reserve(n);\n    }\n\n    void clear() {\n      \
    \  nodes.clear();\n        nodes.emplace_back();\n        free_head = 0;\n   \
    \ }\n\n    void recycle(int root) {\n        if (!root) return;\n        // Only\
    \ detached roots use the count field as a free-list link.\n        nodes[root].count\
    \ = free_head;\n        free_head = root;\n    }\n\n    int add(Node node) {\n\
    \        if (!free_head) {\n            assert(nodes.size() < std::size_t(std::numeric_limits<int>::max()));\n\
    \            nodes.push_back(std::move(node));\n            return int(nodes.size())\
    \ - 1;\n        }\n        int t = free_head;\n        free_head = nodes[t].count;\n\
    \        recycle(nodes[t].l);\n        recycle(nodes[t].r);\n        nodes[t]\
    \ = std::move(node);\n        return t;\n    }\n};\n\n}  // namespace detail\n\
    }  // namespace ds\n}  // namespace m1une\n\n\n#line 15 \"ds/dynamic_array/dynamic_monoid_array.hpp\"\
    \n\nnamespace m1une {\nnamespace ds {\n\ntemplate <m1une::monoid::IsMonoid Monoid>\n\
    struct DynamicMonoidArray {\n    using T = typename Monoid::value_type;\n\n  \
    \ private:\n    static constexpr bool value_commutative = detail::array_commutative<Monoid>;\n\
    \    using ReverseProduct = detail::ArrayReverseProduct<Monoid>;\n\n    struct\
    \ Node {\n        T val;\n        T prod;\n        [[no_unique_address]] ReverseProduct\
    \ rprod;\n        int count;\n        int l, r;\n        bool rev;\n\n       \
    \ Node()\n            : val(Monoid::id()),\n              prod(Monoid::id()),\n\
    \              rprod(detail::array_reverse_product<Monoid>(prod)),\n         \
    \     count(0),\n              l(0),\n              r(0),\n              rev(false)\
    \ {}\n\n        explicit Node(T value)\n            : val(std::move(value)), prod(val),\
    \ rprod(detail::array_reverse_product<Monoid>(val)),\n              count(1),\
    \ l(0), r(0), rev(false) {}\n    };\n\n    detail::DynamicArrayPool<Node> pool;\n\
    \    int root;\n    std::uint32_t rng_state;\n\n    template <typename U>\n  \
    \  static T make_value(const U& value) {\n        if constexpr (requires(U x)\
    \ { Monoid::make(x); }) {\n            return Monoid::make(value);\n        }\
    \ else {\n            return static_cast<T>(value);\n        }\n    }\n\n    int\
    \ node_count(int t) const { return pool[t].count; }\n\n    int new_node(T value)\
    \ {\n        return pool.add(Node(std::move(value)));\n    }\n\n    void update(int\
    \ t) {\n        if (!t) return;\n        int l = pool[t].l;\n        int r = pool[t].r;\n\
    \        pool[t].count = 1 + pool[l].count + pool[r].count;\n        pool[t].prod\
    \ = Monoid::op(Monoid::op(pool[l].prod, pool[t].val), pool[r].prod);\n       \
    \ if constexpr (!value_commutative) {\n            pool[t].rprod = Monoid::op(Monoid::op(pool[r].rprod,\
    \ pool[t].val), pool[l].rprod);\n        }\n    }\n\n    void apply_reverse(int\
    \ t) {\n        if (!t) return;\n        pool[t].rev = !pool[t].rev;\n       \
    \ if constexpr (!value_commutative) std::swap(pool[t].prod, pool[t].rprod);\n\
    \    }\n\n    void push(int t) {\n        if (!t || !pool[t].rev) return;\n  \
    \      std::swap(pool[t].l, pool[t].r);\n        apply_reverse(pool[t].l);\n \
    \       apply_reverse(pool[t].r);\n        pool[t].rev = false;\n    }\n\n   \
    \ void split(int t, int pos, int& l, int& r) {\n        if (!t) {\n          \
    \  l = r = 0;\n            return;\n        }\n        if (pos == 0) {\n     \
    \       l = 0;\n            r = t;\n            return;\n        }\n        if\
    \ (pos == pool[t].count) {\n            l = t;\n            r = 0;\n         \
    \   return;\n        }\n        push(t);\n        int left_count = pool[pool[t].l].count;\n\
    \        if (pos == left_count) {\n            l = pool[t].l;\n            pool[t].l\
    \ = 0;\n            update(t);\n            r = t;\n            return;\n    \
    \    }\n        if (pos == left_count + 1) {\n            r = pool[t].r;\n   \
    \         pool[t].r = 0;\n            update(t);\n            l = t;\n       \
    \     return;\n        }\n        if (pos <= left_count) {\n            split(pool[t].l,\
    \ pos, l, pool[t].l);\n            r = t;\n        } else {\n            split(pool[t].r,\
    \ pos - left_count - 1, pool[t].r, r);\n            l = t;\n        }\n      \
    \  update(t);\n    }\n\n    int merge(int l, int r) {\n        if (!l || !r) return\
    \ l ? l : r;\n        int left = node_count(l);\n        if (detail::array_random_rank(rng_state,\
    \ left + node_count(r)) < left) {\n            push(l);\n            if (pool[l].r)\
    \ {\n                pool[l].r = merge(pool[l].r, r);\n            } else {\n\
    \                pool[l].r = r;\n            }\n            update(l);\n     \
    \       return l;\n        } else {\n            push(r);\n            if (pool[r].l)\
    \ {\n                pool[r].l = merge(l, pool[r].l);\n            } else {\n\
    \                pool[r].l = l;\n            }\n            update(r);\n     \
    \       return r;\n        }\n    }\n\n    int insert_node(int t, int pos, int\
    \ node) {\n        if (!t) return node;\n        if (detail::array_random_rank(rng_state,\
    \ node_count(t) + 1) == 0) {\n            split(t, pos, pool[node].l, pool[node].r);\n\
    \            update(node);\n            return node;\n        }\n        push(t);\n\
    \        int left_count = pool[pool[t].l].count;\n        if (pos <= left_count)\
    \ {\n            pool[t].l = insert_node(pool[t].l, pos, node);\n        } else\
    \ {\n            pool[t].r = insert_node(pool[t].r, pos - left_count - 1, node);\n\
    \        }\n        update(t);\n        return t;\n    }\n\n    int erase_node(int\
    \ t, int pos) {\n        push(t);\n        int left_count = pool[pool[t].l].count;\n\
    \        if (pos < left_count) {\n            pool[t].l = erase_node(pool[t].l,\
    \ pos);\n            update(t);\n            return t;\n        }\n        if\
    \ (pos == left_count) {\n            int result = merge(pool[t].l, pool[t].r);\n\
    \            pool[t].l = pool[t].r = 0;\n            pool.recycle(t);\n      \
    \      return result;\n        }\n        pool[t].r = erase_node(pool[t].r, pos\
    \ - left_count - 1);\n        update(t);\n        return t;\n    }\n\n    void\
    \ set_node(int t, int pos, T value) {\n        push(t);\n        int left_count\
    \ = pool[pool[t].l].count;\n        if (pos < left_count) {\n            set_node(pool[t].l,\
    \ pos, std::move(value));\n        } else if (pos == left_count) {\n         \
    \   pool[t].val = std::move(value);\n        } else {\n            set_node(pool[t].r,\
    \ pos - left_count - 1, std::move(value));\n        }\n        update(t);\n  \
    \  }\n\n    int find_node(int t, int pos) {\n        while (t) {\n           \
    \ push(t);\n            int left_count = pool[pool[t].l].count;\n            if\
    \ (pos < left_count) {\n                t = pool[t].l;\n            } else if\
    \ (pos == left_count) {\n                return t;\n            } else {\n   \
    \             pos -= left_count + 1;\n                t = pool[t].r;\n       \
    \     }\n        }\n        return 0;\n    }\n\n    int find_node(int t, int pos,\
    \ bool reversed) const {\n        while (t) {\n            bool cur_reversed =\
    \ reversed ^ pool[t].rev;\n            int l = cur_reversed ? pool[t].r : pool[t].l;\n\
    \            int r = cur_reversed ? pool[t].l : pool[t].r;\n            int left_count\
    \ = pool[l].count;\n            if (pos < left_count) {\n                t = l;\n\
    \                reversed = cur_reversed;\n            } else if (pos == left_count)\
    \ {\n                return t;\n            } else {\n                pos -= left_count\
    \ + 1;\n                t = r;\n                reversed = cur_reversed;\n   \
    \         }\n        }\n        return 0;\n    }\n\n    T prod_dfs(int t, int\
    \ l, int r, bool reversed = false) const {\n        const Node& node = pool[t];\n\
    \        if (l == 0 && r == node.count) {\n            if constexpr (!value_commutative)\
    \ {\n                if (reversed) return node.rprod;\n            }\n       \
    \     return node.prod;\n        }\n        reversed ^= node.rev;\n        int\
    \ left = reversed ? node.r : node.l;\n        int right = reversed ? node.l :\
    \ node.r;\n        int mid = pool[left].count;\n        if (r <= mid) return prod_dfs(left,\
    \ l, r, reversed);\n        if (l > mid) return prod_dfs(right, l - mid - 1, r\
    \ - mid - 1, reversed);\n        T res = node.val;\n        if (l < mid) res =\
    \ Monoid::op(prod_dfs(left, l, mid, reversed), res);\n        if (r > mid + 1)\
    \ res = Monoid::op(res, prod_dfs(right, 0, r - mid - 1, reversed));\n        return\
    \ res;\n    }\n\n    void dump_dfs(int t, std::vector<T>& res, bool reversed =\
    \ false) const {\n        if (!t) return;\n        bool cur_reversed = reversed\
    \ ^ pool[t].rev;\n        int l = cur_reversed ? pool[t].r : pool[t].l;\n    \
    \    int r = cur_reversed ? pool[t].l : pool[t].r;\n        dump_dfs(l, res, cur_reversed);\n\
    \        res.push_back(pool[t].val);\n        dump_dfs(r, res, cur_reversed);\n\
    \    }\n\n    void dump_range_dfs(int t, int ql, int qr, int offset, std::vector<T>&\
    \ res, bool reversed = false) const {\n        if (!t || qr <= offset || offset\
    \ + pool[t].count <= ql) return;\n        bool cur_reversed = reversed ^ pool[t].rev;\n\
    \        int l = cur_reversed ? pool[t].r : pool[t].l;\n        int r = cur_reversed\
    \ ? pool[t].l : pool[t].r;\n        int left_count = pool[l].count;\n        int\
    \ node_pos = offset + left_count;\n        dump_range_dfs(l, ql, qr, offset, res,\
    \ cur_reversed);\n        if (ql <= node_pos && node_pos < qr) {\n           \
    \ res.push_back(pool[t].val);\n        }\n        dump_range_dfs(r, ql, qr, node_pos\
    \ + 1, res, cur_reversed);\n    }\n\n    int clone_subtree_from(const DynamicMonoidArray&\
    \ other, int t) {\n        if (!t) return 0;\n        int res = pool.add(other.pool[t]);\n\
    \        pool[res].l = clone_subtree_from(other, other.pool[t].l);\n        pool[res].r\
    \ = clone_subtree_from(other, other.pool[t].r);\n        return res;\n    }\n\n\
    \    // Build directly from returned ids, including reused noncontiguous slots.\n\
    \    template <class Get>\n    int build(int first, int last, const Get& get)\
    \ {\n        if (first == last) return 0;\n        int mid = first + (last - first)\
    \ / 2;\n        int l = build(first, mid, get);\n        int t = new_node(get(mid));\n\
    \        int r = build(mid + 1, last, get);\n        pool[t].l = l;\n        pool[t].r\
    \ = r;\n        update(t);\n        return t;\n    }\n\n    void reset_to_empty()\
    \ {\n        pool.clear();\n        root = 0;\n    }\n\n   public:\n    DynamicMonoidArray()\n\
    \        : root(0), rng_state(std::uint32_t(std::chrono::steady_clock::now().time_since_epoch().count()))\
    \ {\n        if (rng_state == 0) rng_state = 1;\n    }\n\n    DynamicMonoidArray(const\
    \ DynamicMonoidArray& other)\n        : pool(other.pool), root(other.root), rng_state(other.rng_state)\
    \ {}\n\n    DynamicMonoidArray(DynamicMonoidArray&& other) noexcept\n        :\
    \ pool(std::move(other.pool)), root(other.root), rng_state(other.rng_state) {\n\
    \        other.reset_to_empty();\n    }\n\n    DynamicMonoidArray& operator=(const\
    \ DynamicMonoidArray& other) {\n        if (this != &other) {\n            pool\
    \ = other.pool;\n            root = other.root;\n            rng_state = other.rng_state;\n\
    \        }\n        return *this;\n    }\n\n    DynamicMonoidArray& operator=(DynamicMonoidArray&&\
    \ other) noexcept {\n        if (this != &other) {\n            pool = std::move(other.pool);\n\
    \            root = other.root;\n            rng_state = other.rng_state;\n  \
    \          other.reset_to_empty();\n        }\n        return *this;\n    }\n\n\
    \    explicit DynamicMonoidArray(int n) : DynamicMonoidArray(n, Monoid::id())\
    \ {}\n\n    DynamicMonoidArray(int n, const T& value) : DynamicMonoidArray() {\n\
    \        assert(0 <= n);\n        pool.reserve(n + 1);\n        root = build(0,\
    \ n, [&](int) { return value; });\n    }\n\n    explicit DynamicMonoidArray(const\
    \ std::vector<T>& v) : DynamicMonoidArray() {\n        pool.reserve(v.size() +\
    \ 1);\n        root = build(0, int(v.size()), [&](int i) { return v[i]; });\n\
    \    }\n\n    explicit DynamicMonoidArray(std::vector<T>&& v) : DynamicMonoidArray()\
    \ {\n        pool.reserve(v.size() + 1);\n        root = build(0, int(v.size()),\
    \ [&](int i) { return std::move(v[i]); });\n    }\n\n    template <typename U>\n\
    \        requires(!std::same_as<U, T>) && (requires(U x) { Monoid::make(x); }\
    \ || std::convertible_to<U, T>)\n    explicit DynamicMonoidArray(const std::vector<U>&\
    \ v) : DynamicMonoidArray() {\n        pool.reserve(v.size() + 1);\n        root\
    \ = build(0, int(v.size()), [&](int i) { return make_value(v[i]); });\n    }\n\
    \n    DynamicMonoidArray(std::initializer_list<T> init) : DynamicMonoidArray()\
    \ {\n        pool.reserve(init.size() + 1);\n        root = build(0, int(init.size()),\
    \ [&](int i) { return init.begin()[i]; });\n    }\n\n    int size() const {\n\
    \        return pool[root].count;\n    }\n\n    bool empty() const {\n       \
    \ return size() == 0;\n    }\n\n    void clear() {\n        reset_to_empty();\n\
    \    }\n\n    void insert(int pos, T value) {\n        assert(0 <= pos && pos\
    \ <= size());\n        root = insert_node(root, pos, new_node(std::move(value)));\n\
    \    }\n\n    void insert(int pos, const std::vector<T>& v) {\n        assert(0\
    \ <= pos && pos <= size());\n        int mid = build(0, int(v.size()), [&](int\
    \ i) { return v[i]; });\n        int l, r;\n        split(root, pos, l, r);\n\
    \        root = merge(merge(l, mid), r);\n    }\n\n    void insert(int pos, std::vector<T>&&\
    \ v) {\n        assert(0 <= pos && pos <= size());\n        int mid = build(0,\
    \ int(v.size()), [&](int i) { return std::move(v[i]); });\n        int l, r;\n\
    \        split(root, pos, l, r);\n        root = merge(merge(l, mid), r);\n  \
    \  }\n\n    void insert(int pos, std::initializer_list<T> init) {\n        insert(pos,\
    \ std::vector<T>(init));\n    }\n\n    void insert(int pos, const DynamicMonoidArray&\
    \ other) {\n        assert(0 <= pos && pos <= size());\n        if (other.empty())\
    \ return;\n        int mid = clone_subtree_from(other, other.root);\n        int\
    \ l, r;\n        split(root, pos, l, r);\n        root = merge(merge(l, mid),\
    \ r);\n    }\n\n    void push_back(T value) {\n        insert(size(), std::move(value));\n\
    \    }\n\n    void push_front(T value) {\n        insert(0, std::move(value));\n\
    \    }\n\n    void append(const std::vector<T>& v) {\n        insert(size(), v);\n\
    \    }\n\n    void append(std::vector<T>&& v) {\n        insert(size(), std::move(v));\n\
    \    }\n\n    void append(const DynamicMonoidArray& other) {\n        insert(size(),\
    \ other);\n    }\n\n    void erase(int pos) {\n        assert(0 <= pos && pos\
    \ < size());\n        root = erase_node(root, pos);\n    }\n\n    void erase(int\
    \ l, int r) {\n        assert(0 <= l && l <= r && r <= size());\n        if (l\
    \ == r) return;\n        int a, b, c;\n        split(root, l, a, b);\n       \
    \ split(b, r - l, b, c);\n        pool.recycle(b);\n        root = merge(a, c);\n\
    \    }\n\n    void pop_back() {\n        assert(!empty());\n        erase(size()\
    \ - 1);\n    }\n\n    void pop_front() {\n        assert(!empty());\n        erase(0);\n\
    \    }\n\n    T get(int pos) const {\n        assert(0 <= pos && pos < size());\n\
    \        return pool[find_node(root, pos, false)].val;\n    }\n\n    T operator[](int\
    \ pos) const {\n        return get(pos);\n    }\n\n    T front() const {\n   \
    \     assert(!empty());\n        return get(0);\n    }\n\n    T back() const {\n\
    \        assert(!empty());\n        return get(size() - 1);\n    }\n\n    void\
    \ set(int pos, T value) {\n        assert(0 <= pos && pos < size());\n       \
    \ set_node(root, pos, std::move(value));\n    }\n\n    void reverse(int l, int\
    \ r) {\n        assert(0 <= l && l <= r && r <= size());\n        if (l == r)\
    \ return;\n        int a, b, c;\n        split(root, l, a, b);\n        split(b,\
    \ r - l, b, c);\n        apply_reverse(b);\n        root = merge(merge(a, b),\
    \ c);\n    }\n\n    void reverse() {\n        apply_reverse(root);\n    }\n\n\
    \    void rotate(int l, int m, int r) {\n        assert(0 <= l && l <= m && m\
    \ <= r && r <= size());\n        if (l == m || m == r) return;\n        int a,\
    \ b, c, d;\n        split(root, l, a, b);\n        split(b, m - l, b, c);\n  \
    \      split(c, r - m, c, d);\n        root = merge(merge(a, c), merge(b, d));\n\
    \    }\n\n    T prod(int l, int r) const {\n        assert(0 <= l && l <= r &&\
    \ r <= size());\n        if (l == r) return Monoid::id();\n        return prod_dfs(root,\
    \ l, r);\n    }\n\n    T all_prod() const {\n        return pool[root].prod;\n\
    \    }\n\n    std::vector<T> to_vector() const {\n        std::vector<T> res;\n\
    \        res.reserve(size());\n        dump_dfs(root, res);\n        return res;\n\
    \    }\n\n    std::vector<T> to_vector(int l, int r) const {\n        assert(0\
    \ <= l && l <= r && r <= size());\n        std::vector<T> res;\n        res.reserve(r\
    \ - l);\n        dump_range_dfs(root, l, r, 0, res);\n        return res;\n  \
    \  }\n\n    DynamicMonoidArray split_off(int pos) {\n        assert(0 <= pos &&\
    \ pos <= size());\n        int l, r;\n        split(root, pos, l, r);\n      \
    \  root = l;\n\n        DynamicMonoidArray res;\n        res.pool.reserve(pool[r].count\
    \ + 1);\n        res.root = res.clone_subtree_from(*this, r);\n        pool.recycle(r);\n\
    \        return res;\n    }\n};\n\n}  // namespace ds\n}  // namespace m1une\n\
    \n\n#line 1 \"monoid/add.hpp\"\n\n\n\nnamespace m1une {\nnamespace monoid {\n\n\
    // Monoid for addition (Range Sum).\ntemplate <typename T>\nstruct Add {\n   \
    \ using value_type = T;\n    static constexpr bool commutative = true;\n\n   \
    \ // Returns the identity element for addition, which is 0.\n    static constexpr\
    \ T id() {\n        return T(0);\n    }\n\n    // Returns the sum of a and b.\n\
    \    static constexpr T op(const T& a, const T& b) {\n        return a + b;\n\
    \    }\n\n    static constexpr T inv(const T& x) {\n        return -x;\n    }\n\
    };\n\n}  // namespace monoid\n}  // namespace m1une\n\n\n#line 10 \"verify/ds/dynamic_array/dynamic_monoid_array.test.cpp\"\
    \n\nstruct Concat {\n    using value_type = std::string;\n    static value_type\
    \ id() { return {}; }\n    static value_type op(const value_type& a, const value_type&\
    \ b) { return a + b; }\n};\n\nint main() {\n    {\n        m1une::ds::DynamicMonoidArray<Concat>\
    \ words({\"a\", \"b\", \"c\", \"d\", \"e\"});\n        words.reverse(1, 5);\n\
    \        words.reverse();\n        const auto& view = words;\n        const std::string\
    \ expected = \"bcdea\";\n        for (int l = 0; l <= 5; ++l) {\n            for\
    \ (int r = l; r <= 5; ++r) {\n                assert(view.prod(l, r) == expected.substr(l,\
    \ r - l));\n            }\n        }\n        assert(view.all_prod() == expected);\n\
    \    }\n\n    m1une::utilities::FastInput fast_input;\n    m1une::utilities::FastOutput\
    \ fast_output;\n\n    int n, q;\n    fast_input >> n >> q;\n    using Monoid =\
    \ m1une::monoid::Add<int>;\n    using Array = m1une::ds::DynamicMonoidArray<Monoid>;\n\
    \    Array a(n);\n    while (q--) {\n        int com, x, y;\n        fast_input\
    \ >> com >> x >> y;\n        if (com == 0) {\n            --x;\n            a.set(x,\
    \ a.get(x) + y);\n        } else {\n            --x;\n            fast_output\
    \ << a.prod(x, y) << '\\n';\n        }\n    }\n}\n"
  code: "#define PROBLEM \"https://onlinejudge.u-aizu.ac.jp/problems/DSL_2_B\"\n\n\
    #include \"../../../utilities/fast_io.hpp\"\n\n#include <bits/stdc++.h>\nusing\
    \ namespace std;\n\n#include \"../../../ds/dynamic_array/dynamic_monoid_array.hpp\"\
    \n#include \"../../../monoid/add.hpp\"\n\nstruct Concat {\n    using value_type\
    \ = std::string;\n    static value_type id() { return {}; }\n    static value_type\
    \ op(const value_type& a, const value_type& b) { return a + b; }\n};\n\nint main()\
    \ {\n    {\n        m1une::ds::DynamicMonoidArray<Concat> words({\"a\", \"b\"\
    , \"c\", \"d\", \"e\"});\n        words.reverse(1, 5);\n        words.reverse();\n\
    \        const auto& view = words;\n        const std::string expected = \"bcdea\"\
    ;\n        for (int l = 0; l <= 5; ++l) {\n            for (int r = l; r <= 5;\
    \ ++r) {\n                assert(view.prod(l, r) == expected.substr(l, r - l));\n\
    \            }\n        }\n        assert(view.all_prod() == expected);\n    }\n\
    \n    m1une::utilities::FastInput fast_input;\n    m1une::utilities::FastOutput\
    \ fast_output;\n\n    int n, q;\n    fast_input >> n >> q;\n    using Monoid =\
    \ m1une::monoid::Add<int>;\n    using Array = m1une::ds::DynamicMonoidArray<Monoid>;\n\
    \    Array a(n);\n    while (q--) {\n        int com, x, y;\n        fast_input\
    \ >> com >> x >> y;\n        if (com == 0) {\n            --x;\n            a.set(x,\
    \ a.get(x) + y);\n        } else {\n            --x;\n            fast_output\
    \ << a.prod(x, y) << '\\n';\n        }\n    }\n}\n"
  dependsOn:
  - utilities/fast_io.hpp
  - ds/dynamic_array/dynamic_monoid_array.hpp
  - monoid/concept.hpp
  - ds/detail/dynamic_array_common.hpp
  - monoid/add.hpp
  isVerificationFile: true
  path: verify/ds/dynamic_array/dynamic_monoid_array.test.cpp
  requiredBy: []
  timestamp: '2026-12-20 19:03:22+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/ds/dynamic_array/dynamic_monoid_array.test.cpp
layout: document
redirect_from:
- /verify/verify/ds/dynamic_array/dynamic_monoid_array.test.cpp
- /verify/verify/ds/dynamic_array/dynamic_monoid_array.test.cpp.html
title: verify/ds/dynamic_array/dynamic_monoid_array.test.cpp
---
