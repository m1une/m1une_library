---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: math/integer_arithmetic.hpp
    title: Integer Roots and Powers
  - icon: ':heavy_check_mark:'
    path: math/integer_arithmetic.hpp
    title: Integer Roots and Powers
  - icon: ':heavy_check_mark:'
    path: math/integer_division.hpp
    title: Integer Division and Remainders
  - icon: ':heavy_check_mark:'
    path: math/prime_factorization.hpp
    title: 64-bit Prime Factorization
  - icon: ':heavy_check_mark:'
    path: math/two_square_sum.hpp
    title: Sum of Two Squares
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
    PROBLEM: https://judge.yosupo.jp/problem/two_square_sum
    links:
    - https://judge.yosupo.jp/problem/two_square_sum
  bundledCode: "#line 1 \"verify/math/two_square_sum.test.cpp\"\n#define PROBLEM \"\
    https://judge.yosupo.jp/problem/two_square_sum\"\n\n#include <algorithm>\n#include\
    \ <cassert>\n#include <cstdint>\n#line 1 \"utilities/fast_io.hpp\"\n\n\n\n#line\
    \ 5 \"utilities/fast_io.hpp\"\n#include <array>\n#include <cerrno>\n#include <charconv>\n\
    #include <cstddef>\n#include <cstdio>\n#include <cstdlib>\n#line 12 \"utilities/fast_io.hpp\"\
    \n#include <cstring>\n#include <iterator>\n#include <string>\n#include <sys/stat.h>\n\
    #include <type_traits>\n#include <utility>\n#include <unistd.h>\n#include <vector>\n\
    \nnamespace m1une {\nnamespace utilities {\n\nstruct FastOutput;\n\nnamespace\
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
    \ m1une\n\n\n#line 9 \"verify/math/two_square_sum.test.cpp\"\n\n#line 1 \"math/integer_arithmetic.hpp\"\
    \n\n\n\n#include <bit>\n#line 6 \"math/integer_arithmetic.hpp\"\n#include <cmath>\n\
    #include <concepts>\n#include <limits>\n#include <optional>\n#line 11 \"math/integer_arithmetic.hpp\"\
    \n\n#line 1 \"math/integer_division.hpp\"\n\n\n\n#line 8 \"math/integer_division.hpp\"\
    \n\nnamespace m1une {\nnamespace math {\n\n// The remainder has the sign of the\
    \ divisor, or is zero.\ntemplate <class T>\nconstexpr std::pair<T, T> floor_divmod(T\
    \ x, T y) {\n    static_assert(std::numeric_limits<T>::is_integer && !std::is_same_v<T,\
    \ bool>);\n    assert(y != 0);\n    assert(!(std::numeric_limits<T>::is_signed\
    \ && x == std::numeric_limits<T>::min() && y == T(-1)));\n    T q = x / y, r =\
    \ x % y;\n    if (r != 0 && (r < 0) != (y < 0)) {\n        --q;\n        r +=\
    \ y;\n    }\n    return {q, r};\n}\n\ntemplate <class T>\nconstexpr T floor_div(T\
    \ x, T y) {\n    return floor_divmod(x, y).first;\n}\n\ntemplate <class T>\nconstexpr\
    \ T ceil_div(T x, T y) {\n    auto [q, r] = floor_divmod(x, y);\n    return q\
    \ + (r != 0);\n}\n\n}  // namespace math\n}  // namespace m1une\n\n\n#line 13\
    \ \"math/integer_arithmetic.hpp\"\n\nnamespace m1une {\nnamespace math {\n\nnamespace\
    \ integer_arithmetic_detail {\n\ntemplate <std::integral T>\nrequires(!std::same_as<std::remove_cv_t<T>,\
    \ bool>)\nconstexpr std::optional<T> checked_multiply(T first, T second) {\n \
    \   constexpr T minimum = std::numeric_limits<T>::min();\n    constexpr T maximum\
    \ = std::numeric_limits<T>::max();\n\n    if constexpr (std::unsigned_integral<T>)\
    \ {\n        if (second != 0 && maximum / second < first) return std::nullopt;\n\
    \    } else {\n        if (0 < first) {\n            if (0 < second) {\n     \
    \           if (maximum / second < first) return std::nullopt;\n            }\
    \ else if (second < minimum / first) {\n                return std::nullopt;\n\
    \            }\n        } else if (first < 0) {\n            if (0 < second) {\n\
    \                if (first < minimum / second) return std::nullopt;\n        \
    \    } else if (second < maximum / first) {\n                return std::nullopt;\n\
    \            }\n        }\n    }\n    return T(first * second);\n}\n\n// U is\
    \ an unsigned working type with 64 or 128 bits.\ntemplate <std::unsigned_integral\
    \ U>\nU runtime_isqrt(U n) {\n    using Word = unsigned long long;\n    constexpr\
    \ int bits = std::numeric_limits<U>::digits;\n    constexpr U max_root = (U(1)\
    \ << (bits / 2)) - 1;\n    U r = static_cast<U>(std::sqrt(static_cast<double>(n)));\n\
    \n    if constexpr (bits == 128) {\n        // A double estimate can miss by thousands\
    \ near 2^128.\n        // Approximate the Newton correction |n - r^2| / (2r) by\n\
    \        // shifting both operands down 32 bits before a 64-bit division.\n  \
    \      if (r >= (1ULL << 32)) {\n            if (r > max_root) r = max_root;\n\
    \            const U square = r * r;\n            const U error = square > n ?\
    \ square - n : n - square;\n            const Word step = Word(error >> 32) /\
    \ Word(r >> 31);\n            r = square > n ? r - step : r + step;\n        }\n\
    \    }\n    // The estimate can round up to 2^32 or 2^64.\n    while (r > max_root\
    \ || r * r > n) --r;\n    // (r + 1)^2 <= n without overflowing at the largest\
    \ root.\n    while (n - r * r > 2 * r) ++r;\n    return r;\n}\n\n}  // namespace\
    \ integer_arithmetic_detail\n\n// Returns floor(sqrt(value)) exactly.\ntemplate\
    \ <std::integral T>\nrequires(!std::same_as<std::remove_cv_t<T>, bool>)\nconstexpr\
    \ T isqrt(T value) {\n    if constexpr (std::signed_integral<T>) assert(0 <= value);\n\
    \    if (value <= 1) return value;\n\n    using Unsigned = std::make_unsigned_t<T>;\n\
    \    constexpr int bits = std::numeric_limits<Unsigned>::digits;\n    if constexpr\
    \ (bits <= 64 || bits == 128) {\n        if (!std::is_constant_evaluated()) {\n\
    \            using U = std::conditional_t<bits == 128, Unsigned, unsigned long\
    \ long>;\n            return static_cast<T>(integer_arithmetic_detail::runtime_isqrt<U>(value));\n\
    \        }\n    }\n\n    T low = 1;\n    T high = value / 2 + 1;\n    while (low\
    \ < high) {\n        T middle = low + (high - low + 1) / 2;\n        if (middle\
    \ <= value / middle) {\n            low = middle;\n        } else {\n        \
    \    high = middle - 1;\n        }\n    }\n    return low;\n}\n\ntemplate <std::integral\
    \ T>\nrequires(!std::same_as<std::remove_cv_t<T>, bool>)\nconstexpr T floor_sqrt(T\
    \ value) {\n    return isqrt(value);\n}\n\n// Returns ceil(sqrt(value)) exactly.\n\
    template <std::integral T>\nrequires(!std::same_as<std::remove_cv_t<T>, bool>)\n\
    constexpr T ceil_sqrt(T value) {\n    const T result = isqrt(value);\n    // The\
    \ floor root squared is at most value.\n    return result + (result * result !=\
    \ value);\n}\n\n// Returns base^exponent, or nullopt when the result does not\
    \ fit in T.\ntemplate <std::integral T, std::unsigned_integral Exponent>\nrequires(\n\
    \    !std::same_as<std::remove_cv_t<T>, bool>\n    && !std::same_as<std::remove_cv_t<Exponent>,\
    \ bool>\n)\nconstexpr std::optional<T> checked_ipow(T base, Exponent exponent)\
    \ {\n    T result = 1;\n    while (exponent != 0) {\n        if (exponent & 1)\
    \ {\n            auto product =\n                integer_arithmetic_detail::checked_multiply(result,\
    \ base);\n            if (!product.has_value()) return std::nullopt;\n       \
    \     result = *product;\n        }\n        exponent >>= 1;\n        if (exponent\
    \ != 0) {\n            auto square =\n                integer_arithmetic_detail::checked_multiply(base,\
    \ base);\n            if (!square.has_value()) return std::nullopt;\n        \
    \    base = *square;\n        }\n    }\n    return result;\n}\n\n// Returns floor(value^(1\
    \ / degree)) exactly.\ntemplate <std::integral T, std::integral Degree>\nrequires(\n\
    \    !std::same_as<std::remove_cv_t<T>, bool>\n    && !std::same_as<std::remove_cv_t<Degree>,\
    \ bool>\n)\nconstexpr T floor_kth_root(T value, Degree degree) {\n    if constexpr\
    \ (std::signed_integral<T>) {\n        assert(0 <= value);\n        if (value\
    \ < 0) return T();\n    }\n    assert(0 < degree);\n    if (degree <= 0) return\
    \ T();\n    if (value <= 1 || degree == 1) return value;\n    if (degree == 2)\
    \ return isqrt(value);\n\n    using U = std::make_unsigned_t<T>;\n    using UDegree\
    \ = std::make_unsigned_t<Degree>;\n    const U n = static_cast<U>(value);\n  \
    \  const unsigned width = std::bit_width(n);\n    if (static_cast<UDegree>(degree)\
    \ >= width) return T(1);\n    const unsigned k = static_cast<unsigned>(degree);\n\
    \    auto fits = [=](U base) {\n        const auto power = checked_ipow(base,\
    \ k);\n        return power && *power <= n;\n    };\n\n    // Here 2^k <= n. If\
    \ n < 4^k, only 2 and 3 are possible.\n    if (2 * k >= width) {\n        // 3^(2k)\
    \ > 2^(3k), so this can rule out 3 without a power.\n        if (3 * k >= 2 *\
    \ width) return T(2);\n        return fits(3) ? T(3) : T(2);\n    }\n\n    if\
    \ constexpr (std::numeric_limits<U>::digits <= 128) {\n        // When the answer\
    \ is in [4, 7], two integer checks suffice.\n        if (!std::is_constant_evaluated()\
    \ && 3 * k < width) {\n            if constexpr (std::numeric_limits<U>::digits\
    \ <= 64) {\n                if (std::has_single_bit(k)) {\n                  \
    \  // Repeated floor square roots give the exact 2^j-th root.\n              \
    \      for (unsigned d = k; d > 1; d >>= 1) value = isqrt(value);\n          \
    \          return value;\n                }\n            }\n            const\
    \ double x = static_cast<double>(n);\n            U r = static_cast<U>(k == 3\
    \ ? std::cbrt(x) : std::pow(x, 1.0 / k));\n            // Correct rounding on\
    \ either side of a perfect power.\n            while (!fits(r)) --r;\n       \
    \     while (fits(r + 1)) ++r;\n            return static_cast<T>(r);\n      \
    \  }\n    }\n\n    const unsigned root_bits = (width + k - 1) / k;\n    U low\
    \ = U(1) << (root_bits - 1);\n    U high = U(1) << root_bits;\n    while (high\
    \ - low > 1) {\n        const U middle = low + (high - low) / 2;\n        if (fits(middle))\
    \ low = middle;\n        else high = middle;\n    }\n    return static_cast<T>(low);\n\
    }\n\ntemplate <std::integral T, std::unsigned_integral Exponent>\nrequires(\n\
    \    !std::same_as<std::remove_cv_t<T>, bool>\n    && !std::same_as<std::remove_cv_t<Exponent>,\
    \ bool>\n)\nconstexpr std::optional<T> checked_integer_pow(T base, Exponent exponent)\
    \ {\n    return checked_ipow(base, exponent);\n}\n\n// Returns base^exponent.\
    \ The result must be representable by T.\ntemplate <std::integral T, std::unsigned_integral\
    \ Exponent>\nrequires(\n    !std::same_as<std::remove_cv_t<T>, bool>\n    && !std::same_as<std::remove_cv_t<Exponent>,\
    \ bool>\n)\nconstexpr T ipow(T base, Exponent exponent) {\n    std::optional<T>\
    \ result = checked_ipow(base, exponent);\n    assert(result.has_value());\n  \
    \  return result.value_or(T());\n}\n\ntemplate <std::integral T, std::unsigned_integral\
    \ Exponent>\nrequires(\n    !std::same_as<std::remove_cv_t<T>, bool>\n    && !std::same_as<std::remove_cv_t<Exponent>,\
    \ bool>\n)\nconstexpr T integer_pow(T base, Exponent exponent) {\n    return ipow(base,\
    \ exponent);\n}\n\n}  // namespace math\n}  // namespace m1une\n\n\n#line 1 \"\
    math/two_square_sum.hpp\"\n\n\n\n#line 9 \"math/two_square_sum.hpp\"\n\n#line\
    \ 1 \"math/prime_factorization.hpp\"\n\n\n\n#line 8 \"math/prime_factorization.hpp\"\
    \n#include <numeric>\n#line 11 \"math/prime_factorization.hpp\"\n\nnamespace m1une\
    \ {\nnamespace math {\n\nnamespace internal {\n\ninline uint64_t multiply_mod(uint64_t\
    \ a, uint64_t b, uint64_t mod) {\n    return static_cast<uint64_t>(static_cast<unsigned\
    \ __int128>(a) * b % mod);\n}\n\ninline uint64_t power_mod(uint64_t base, uint64_t\
    \ exponent, uint64_t mod) {\n    uint64_t result = 1;\n    while (exponent > 0)\
    \ {\n        if (exponent & 1) result = multiply_mod(result, base, mod);\n   \
    \     base = multiply_mod(base, base, mod);\n        exponent >>= 1;\n    }\n\
    \    return result;\n}\n\ninline uint64_t pollard_random() {\n    static uint64_t\
    \ state = 0x123456789abcdef0ULL;\n    state += 0x9e3779b97f4a7c15ULL;\n    uint64_t\
    \ value = state;\n    value = (value ^ (value >> 30)) * 0xbf58476d1ce4e5b9ULL;\n\
    \    value = (value ^ (value >> 27)) * 0x94d049bb133111ebULL;\n    return value\
    \ ^ (value >> 31);\n}\n\n}  // namespace internal\n\ninline bool is_prime(uint64_t\
    \ value) {\n    if (value < 2) return false;\n    for (uint64_t prime : {2ULL,\
    \ 3ULL, 5ULL, 7ULL, 11ULL, 13ULL, 17ULL, 19ULL, 23ULL, 29ULL, 31ULL, 37ULL}) {\n\
    \        if (value % prime == 0) return value == prime;\n    }\n\n    const int\
    \ power_of_two = std::countr_zero(value - 1);\n    const uint64_t odd_part = (value\
    \ - 1) >> power_of_two;\n\n    for (uint64_t base : {2ULL, 325ULL, 9375ULL, 28178ULL,\
    \ 450775ULL, 9780504ULL, 1795265022ULL}) {\n        if (base % value == 0) continue;\n\
    \        uint64_t x = internal::power_mod(base % value, odd_part, value);\n  \
    \      if (x == 1 || x == value - 1) continue;\n\n        bool composite = true;\n\
    \        for (int i = 1; i < power_of_two; i++) {\n            x = internal::multiply_mod(x,\
    \ x, value);\n            if (x == value - 1) {\n                composite = false;\n\
    \                break;\n            }\n        }\n        if (composite) return\
    \ false;\n    }\n    return true;\n}\n\nnamespace internal {\n\ninline uint64_t\
    \ pollard_rho(uint64_t value) {\n    for (uint64_t prime : {2ULL, 3ULL, 5ULL,\
    \ 7ULL, 11ULL, 13ULL, 17ULL, 19ULL, 23ULL, 29ULL, 31ULL, 37ULL}) {\n        if\
    \ (value % prime == 0) return prime;\n    }\n\n    while (true) {\n        const\
    \ uint64_t constant = pollard_random() % (value - 1) + 1;\n        uint64_t y\
    \ = pollard_random() % (value - 1) + 1;\n        uint64_t x = 0;\n        uint64_t\
    \ saved_y = 0;\n        uint64_t gcd = 1;\n        uint64_t segment_length = 1;\n\
    \n        auto advance = [&](uint64_t current) {\n            return static_cast<uint64_t>(\n\
    \                (static_cast<unsigned __int128>(multiply_mod(current, current,\
    \ value)) + constant) % value);\n        };\n\n        while (gcd == 1) {\n  \
    \          x = y;\n            for (uint64_t i = 0; i < segment_length; i++) y\
    \ = advance(y);\n\n            for (uint64_t offset = 0; offset < segment_length\
    \ && gcd == 1; offset += 128) {\n                saved_y = y;\n              \
    \  uint64_t product = 1;\n                const uint64_t block = std::min<uint64_t>(128,\
    \ segment_length - offset);\n                for (uint64_t i = 0; i < block; i++)\
    \ {\n                    y = advance(y);\n                    const uint64_t difference\
    \ = x > y ? x - y : y - x;\n                    product = multiply_mod(product,\
    \ difference, value);\n                }\n                gcd = std::gcd(product,\
    \ value);\n            }\n            segment_length <<= 1;\n        }\n\n   \
    \     if (gcd == value) {\n            do {\n                saved_y = advance(saved_y);\n\
    \                const uint64_t difference = x > saved_y ? x - saved_y : saved_y\
    \ - x;\n                gcd = std::gcd(difference, value);\n            } while\
    \ (gcd == 1);\n        }\n        if (gcd != value) return gcd;\n    }\n}\n\n\
    inline void factor_recursively(uint64_t value, std::vector<uint64_t>& factors)\
    \ {\n    if (value == 1) return;\n    if (is_prime(value)) {\n        factors.push_back(value);\n\
    \        return;\n    }\n    const uint64_t divisor = pollard_rho(value);\n  \
    \  factor_recursively(divisor, factors);\n    factor_recursively(value / divisor,\
    \ factors);\n}\n\n}  // namespace internal\n\ninline std::vector<uint64_t> prime_factors(uint64_t\
    \ value) {\n    assert(value >= 1);\n    std::vector<uint64_t> result;\n    internal::factor_recursively(value,\
    \ result);\n    std::sort(result.begin(), result.end());\n    return result;\n\
    }\n\ninline std::vector<std::pair<uint64_t, int>> prime_factorize(uint64_t value)\
    \ {\n    std::vector<uint64_t> factors = prime_factors(value);\n    std::vector<std::pair<uint64_t,\
    \ int>> result;\n    for (uint64_t prime : factors) {\n        if (result.empty()\
    \ || result.back().first != prime) {\n            result.emplace_back(prime, 1);\n\
    \        } else {\n            result.back().second++;\n        }\n    }\n   \
    \ return result;\n}\n\ninline std::vector<uint64_t> divisors(uint64_t value) {\n\
    \    std::vector<uint64_t> result = {1};\n    for (const auto& factor : prime_factorize(value))\
    \ {\n        const int current_size = int(result.size());\n        uint64_t power\
    \ = 1;\n        for (int exponent = 1; exponent <= factor.second; exponent++)\
    \ {\n            power *= factor.first;\n            for (int i = 0; i < current_size;\
    \ i++) {\n                result.push_back(result[i] * power);\n            }\n\
    \        }\n    }\n    std::sort(result.begin(), result.end());\n    return result;\n\
    }\n\ninline uint64_t euler_phi(uint64_t value) {\n    assert(value >= 1);\n  \
    \  uint64_t result = value;\n    for (const auto& factor : prime_factorize(value))\
    \ {\n        result = result / factor.first * (factor.first - 1);\n    }\n   \
    \ return result;\n}\n\ninline int mobius(uint64_t value) {\n    assert(value >=\
    \ 1);\n    int result = 1;\n    for (const auto& factor : prime_factorize(value))\
    \ {\n        if (factor.second >= 2) return 0;\n        result = -result;\n  \
    \  }\n    return result;\n}\n\n}  // namespace math\n}  // namespace m1une\n\n\
    \n#line 12 \"math/two_square_sum.hpp\"\n\nnamespace m1une {\nnamespace math {\n\
    \nnamespace two_square_sum_detail {\n\nstruct GaussianInteger {\n    __int128_t\
    \ real;\n    __int128_t imaginary;\n};\n\ninline GaussianInteger multiply(GaussianInteger\
    \ first, GaussianInteger second) {\n    return GaussianInteger{first.real * second.real\
    \ - first.imaginary * second.imaginary,\n                           first.real\
    \ * second.imaginary + first.imaginary * second.real};\n}\n\ninline GaussianInteger\
    \ power(GaussianInteger base, int exponent) {\n    GaussianInteger result{1, 0};\n\
    \    while (exponent > 0) {\n        if ((exponent & 1) != 0) result = multiply(result,\
    \ base);\n        exponent >>= 1;\n        if (exponent != 0) base = multiply(base,\
    \ base);\n    }\n    return result;\n}\n\ninline uint64_t absolute_value(__int128_t\
    \ value) {\n    return static_cast<uint64_t>(value < 0 ? -value : value);\n}\n\
    \ninline uint64_t pow_uint64(uint64_t base, int exponent) {\n    uint64_t result\
    \ = 1;\n    while (exponent > 0) {\n        if ((exponent & 1) != 0) result *=\
    \ base;\n        exponent >>= 1;\n        if (exponent != 0) base *= base;\n \
    \   }\n    return result;\n}\n\ninline GaussianInteger prime_one_mod_four_representation(uint64_t\
    \ prime) {\n    assert(prime % 4 == 1);\n    uint64_t non_residue = 2;\n    while\
    \ (internal::power_mod(non_residue, (prime - 1) / 2, prime) != prime - 1) {\n\
    \        non_residue++;\n    }\n\n    uint64_t root = internal::power_mod(non_residue,\
    \ (prime - 1) / 4, prime);\n    uint64_t previous = prime;\n    uint64_t current\
    \ = root;\n    while (static_cast<__uint128_t>(current) * current > prime) {\n\
    \        uint64_t next = previous % current;\n        previous = current;\n  \
    \      current = next;\n    }\n\n    const uint64_t real = current;\n    const\
    \ uint64_t remaining = prime - real * real;\n    const uint64_t imaginary = isqrt(remaining);\n\
    \    assert(imaginary * imaginary == remaining);\n    return GaussianInteger{static_cast<__int128_t>(real),\
    \ static_cast<__int128_t>(imaginary)};\n}\n\ninline std::vector<GaussianInteger>\
    \ prime_power_choices(GaussianInteger factor, int exponent) {\n    GaussianInteger\
    \ conjugate{factor.real, -factor.imaginary};\n\n    std::vector<GaussianInteger>\
    \ positive_powers(exponent + 1);\n    std::vector<GaussianInteger> negative_powers(exponent\
    \ + 1);\n    positive_powers[0] = GaussianInteger{1, 0};\n    negative_powers[0]\
    \ = GaussianInteger{1, 0};\n    for (int i = 0; i < exponent; i++) {\n       \
    \ positive_powers[i + 1] = multiply(positive_powers[i], factor);\n        negative_powers[i\
    \ + 1] = multiply(negative_powers[i], conjugate);\n    }\n\n    std::vector<GaussianInteger>\
    \ result;\n    result.reserve(exponent + 1);\n    for (int take_positive = 0;\
    \ take_positive <= exponent; take_positive++) {\n        result.push_back(multiply(positive_powers[take_positive],\
    \ negative_powers[exponent - take_positive]));\n    }\n    return result;\n}\n\
    \ninline void add_nonnegative_pairs(std::vector<std::pair<uint64_t, uint64_t>>&\
    \ result, GaussianInteger value,\n                                  uint64_t scale)\
    \ {\n    const uint64_t first = absolute_value(value.real) * scale;\n    const\
    \ uint64_t second = absolute_value(value.imaginary) * scale;\n    result.emplace_back(first,\
    \ second);\n    result.emplace_back(second, first);\n}\n\n}  // namespace two_square_sum_detail\n\
    \ninline std::vector<std::pair<uint64_t, uint64_t>> two_square_sum(uint64_t value)\
    \ {\n    using two_square_sum_detail::GaussianInteger;\n\n    if (value == 0)\
    \ return std::vector<std::pair<uint64_t, uint64_t>>{std::pair<uint64_t, uint64_t>(0,\
    \ 0)};\n\n    uint64_t real_scale = 1;\n    std::vector<std::vector<GaussianInteger>>\
    \ choices_by_prime;\n    for (const auto& factor : prime_factorize(value)) {\n\
    \        const uint64_t prime = factor.first;\n        const int exponent = factor.second;\n\
    \n        if (prime % 4 == 3) {\n            if ((exponent & 1) != 0) return {};\n\
    \            real_scale *= two_square_sum_detail::pow_uint64(prime, exponent /\
    \ 2);\n            continue;\n        }\n\n        GaussianInteger gaussian_factor;\n\
    \        if (prime == 2) {\n            gaussian_factor = GaussianInteger{1, 1};\n\
    \        } else {\n            gaussian_factor = two_square_sum_detail::prime_one_mod_four_representation(prime);\n\
    \        }\n        choices_by_prime.push_back(two_square_sum_detail::prime_power_choices(gaussian_factor,\
    \ exponent));\n    }\n\n    std::vector<GaussianInteger> values;\n    values.push_back(GaussianInteger{1,\
    \ 0});\n    for (const std::vector<GaussianInteger>& choices : choices_by_prime)\
    \ {\n        std::vector<GaussianInteger> next;\n        next.reserve(values.size()\
    \ * choices.size());\n        for (GaussianInteger value_so_far : values) {\n\
    \            for (GaussianInteger choice : choices) {\n                next.push_back(two_square_sum_detail::multiply(value_so_far,\
    \ choice));\n            }\n        }\n        values.swap(next);\n    }\n\n \
    \   std::vector<std::pair<uint64_t, uint64_t>> result;\n    result.reserve(values.size()\
    \ * 2);\n    for (GaussianInteger gaussian : values) {\n        two_square_sum_detail::add_nonnegative_pairs(result,\
    \ gaussian, real_scale);\n    }\n\n    std::sort(result.begin(), result.end());\n\
    \    result.erase(std::unique(result.begin(), result.end()), result.end());\n\
    \    return result;\n}\n\ninline std::vector<std::pair<uint64_t, uint64_t>> represent_as_two_square_sum(uint64_t\
    \ value) {\n    return two_square_sum(value);\n}\n\ninline bool is_two_square_sum(uint64_t\
    \ value) {\n    if (value == 0) return true;\n    for (const auto& factor : prime_factorize(value))\
    \ {\n        if (factor.first % 4 == 3 && (factor.second & 1) != 0) return false;\n\
    \    }\n    return true;\n}\n\n}  // namespace math\n}  // namespace m1une\n\n\
    \n#line 12 \"verify/math/two_square_sum.test.cpp\"\n\nstd::vector<std::pair<uint64_t,\
    \ uint64_t>> brute_two_square_sum(uint64_t value) {\n    std::vector<std::pair<uint64_t,\
    \ uint64_t>> result;\n    for (uint64_t a = 0; a <= value / std::max<uint64_t>(a,\
    \ 1); a++) {\n        const uint64_t remaining = value - a * a;\n        const\
    \ uint64_t b = m1une::math::isqrt(remaining);\n        if (b * b == remaining)\
    \ result.emplace_back(a, b);\n    }\n    return result;\n}\n\nvoid check_two_square_sum(uint64_t\
    \ value) {\n    std::vector<std::pair<uint64_t, uint64_t>> expected =\n      \
    \  brute_two_square_sum(value);\n    std::vector<std::pair<uint64_t, uint64_t>>\
    \ actual =\n        m1une::math::two_square_sum(value);\n\n    std::sort(expected.begin(),\
    \ expected.end());\n    std::sort(actual.begin(), actual.end());\n    assert(actual\
    \ == expected);\n    assert(m1une::math::represent_as_two_square_sum(value) ==\
    \ actual);\n    assert(m1une::math::is_two_square_sum(value) == !expected.empty());\n\
    \n    for (const auto& pair : actual) {\n        const uint64_t first = pair.first;\n\
    \        const uint64_t second = pair.second;\n        assert(first * first +\
    \ second * second == value);\n    }\n}\n\nvoid test_small_values() {\n    for\
    \ (uint64_t value = 0; value <= 1000; value++) {\n        check_two_square_sum(value);\n\
    \    }\n}\n\nvoid test_selected_large_values() {\n    check_two_square_sum(1000000007ULL);\n\
    \    check_two_square_sum(1000000009ULL);\n    check_two_square_sum(9999999967ULL);\n\
    }\n\nint main() {\n    m1une::utilities::FastInput fast_input;\n    m1une::utilities::FastOutput\
    \ fast_output;\n\n    test_small_values();\n    test_selected_large_values();\n\
    \    int query_count;\n    fast_input >> query_count;\n    while (query_count--)\
    \ {\n        uint64_t value;\n        fast_input >> value;\n        const std::vector<std::pair<uint64_t,\
    \ uint64_t>> pairs =\n            m1une::math::two_square_sum(value);\n\n    \
    \    fast_output << pairs.size() << '\\n';\n        for (const auto& pair : pairs)\
    \ {\n            fast_output << pair.first << ' ' << pair.second << '\\n';\n \
    \       }\n    }\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/two_square_sum\"\n\n#include\
    \ <algorithm>\n#include <cassert>\n#include <cstdint>\n#include \"../../utilities/fast_io.hpp\"\
    \n#include <utility>\n#include <vector>\n\n#include \"math/integer_arithmetic.hpp\"\
    \n#include \"math/two_square_sum.hpp\"\n\nstd::vector<std::pair<uint64_t, uint64_t>>\
    \ brute_two_square_sum(uint64_t value) {\n    std::vector<std::pair<uint64_t,\
    \ uint64_t>> result;\n    for (uint64_t a = 0; a <= value / std::max<uint64_t>(a,\
    \ 1); a++) {\n        const uint64_t remaining = value - a * a;\n        const\
    \ uint64_t b = m1une::math::isqrt(remaining);\n        if (b * b == remaining)\
    \ result.emplace_back(a, b);\n    }\n    return result;\n}\n\nvoid check_two_square_sum(uint64_t\
    \ value) {\n    std::vector<std::pair<uint64_t, uint64_t>> expected =\n      \
    \  brute_two_square_sum(value);\n    std::vector<std::pair<uint64_t, uint64_t>>\
    \ actual =\n        m1une::math::two_square_sum(value);\n\n    std::sort(expected.begin(),\
    \ expected.end());\n    std::sort(actual.begin(), actual.end());\n    assert(actual\
    \ == expected);\n    assert(m1une::math::represent_as_two_square_sum(value) ==\
    \ actual);\n    assert(m1une::math::is_two_square_sum(value) == !expected.empty());\n\
    \n    for (const auto& pair : actual) {\n        const uint64_t first = pair.first;\n\
    \        const uint64_t second = pair.second;\n        assert(first * first +\
    \ second * second == value);\n    }\n}\n\nvoid test_small_values() {\n    for\
    \ (uint64_t value = 0; value <= 1000; value++) {\n        check_two_square_sum(value);\n\
    \    }\n}\n\nvoid test_selected_large_values() {\n    check_two_square_sum(1000000007ULL);\n\
    \    check_two_square_sum(1000000009ULL);\n    check_two_square_sum(9999999967ULL);\n\
    }\n\nint main() {\n    m1une::utilities::FastInput fast_input;\n    m1une::utilities::FastOutput\
    \ fast_output;\n\n    test_small_values();\n    test_selected_large_values();\n\
    \    int query_count;\n    fast_input >> query_count;\n    while (query_count--)\
    \ {\n        uint64_t value;\n        fast_input >> value;\n        const std::vector<std::pair<uint64_t,\
    \ uint64_t>> pairs =\n            m1une::math::two_square_sum(value);\n\n    \
    \    fast_output << pairs.size() << '\\n';\n        for (const auto& pair : pairs)\
    \ {\n            fast_output << pair.first << ' ' << pair.second << '\\n';\n \
    \       }\n    }\n}\n"
  dependsOn:
  - utilities/fast_io.hpp
  - math/integer_arithmetic.hpp
  - math/integer_division.hpp
  - math/two_square_sum.hpp
  - math/integer_arithmetic.hpp
  - math/prime_factorization.hpp
  isVerificationFile: true
  path: verify/math/two_square_sum.test.cpp
  requiredBy: []
  timestamp: '2026-12-20 17:36:51+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/math/two_square_sum.test.cpp
layout: document
redirect_from:
- /verify/verify/math/two_square_sum.test.cpp
- /verify/verify/math/two_square_sum.test.cpp.html
title: verify/math/two_square_sum.test.cpp
---
