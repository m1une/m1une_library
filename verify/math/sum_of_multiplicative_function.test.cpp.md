---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: math/modint.hpp
    title: ModInt
  - icon: ':heavy_check_mark:'
    path: math/multiplicative_function_prefix_sum.hpp
    title: Multiplicative Function Prefix Sum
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
    PROBLEM: https://judge.yosupo.jp/problem/sum_of_multiplicative_function
    links:
    - https://judge.yosupo.jp/problem/sum_of_multiplicative_function
  bundledCode: "#line 1 \"verify/math/sum_of_multiplicative_function.test.cpp\"\n\
    #define PROBLEM \"https://judge.yosupo.jp/problem/sum_of_multiplicative_function\"\
    \n\n#include <cassert>\n#include <cstdint>\n#line 1 \"utilities/fast_io.hpp\"\n\
    \n\n\n#include <algorithm>\n#include <array>\n#include <cerrno>\n#include <charconv>\n\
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
    \ m1une\n\n\n#line 7 \"verify/math/sum_of_multiplicative_function.test.cpp\"\n\
    \n#line 1 \"math/modint.hpp\"\n\n\n\n#line 7 \"math/modint.hpp\"\n#include <iostream>\n\
    #line 10 \"math/modint.hpp\"\n\nnamespace m1une {\nnamespace math {\nnamespace\
    \ modint_detail {\n\n// Some standard libraries exclude the 128-bit extension\
    \ in strict C++ mode.\ntemplate <class T>\nconcept IntegerInput = std::is_integral_v<T>\
    \ || std::is_same_v<T, __int128_t>\n                    || std::is_same_v<T, __uint128_t>;\n\
    \ntemplate <IntegerInput T>\nconstexpr uint32_t normalize(T value, uint32_t mod)\
    \ noexcept {\n    if constexpr (std::is_signed_v<T> || std::is_same_v<T, __int128_t>)\
    \ {\n        using Wide = std::conditional_t<(sizeof(T) > sizeof(int64_t)), T,\
    \ int64_t>;\n        Wide x = static_cast<Wide>(value) % static_cast<Wide>(mod);\n\
    \        if (x < 0) x += mod;\n        return static_cast<uint32_t>(x);\n    }\
    \ else {\n        return static_cast<uint32_t>(value % mod);\n    }\n}\n\n}  //\
    \ namespace modint_detail\n\ntemplate <uint32_t Modulus>\nstruct ModInt {\n  \
    \  static_assert(0 < Modulus, \"Modulus must be positive\");\n\n   private:\n\
    \    uint32_t _v;\n\n    // For moduli greater than one, zero marks a missing\
    \ inverse.\n    static constexpr uint32_t inverse_or_zero(uint32_t value) noexcept\
    \ {\n        int64_t a = Modulus, b = value, u = 0, v = 1;\n        while (b)\
    \ {\n            const int64_t t = a / b;\n            a -= t * b;\n         \
    \   std::swap(a, b);\n            u -= t * v;\n            std::swap(u, v);\n\
    \        }\n        if (a != 1) return 0;\n        if (u < 0) u += Modulus;\n\
    \        return static_cast<uint32_t>(u);\n    }\n\n    static constexpr auto\
    \ small_inverses = [] {\n        std::array<uint32_t, 16> table{};\n        for\
    \ (uint32_t i = 1; i <= table.size() && i < Modulus; ++i) {\n            table[i\
    \ - 1] = inverse_or_zero(i);\n        }\n        return table;\n    }();\n\n \
    \  public:\n    static constexpr uint32_t mod() {\n        return Modulus;\n \
    \   }\n\n    static constexpr ModInt raw(uint32_t v) noexcept {\n        ModInt\
    \ x;\n        x._v = v;\n        return x;\n    }\n\n    constexpr ModInt() noexcept\
    \ : _v(0) {}\n\n    template <modint_detail::IntegerInput Integer>\n    constexpr\
    \ ModInt(Integer v) noexcept : _v(modint_detail::normalize(v, Modulus)) {}\n\n\
    \    constexpr uint32_t val() const noexcept {\n        return _v;\n    }\n\n\
    \    constexpr ModInt& operator++() noexcept {\n        _v++;\n        if (_v\
    \ == Modulus) _v = 0;\n        return *this;\n    }\n\n    constexpr ModInt& operator--()\
    \ noexcept {\n        if (_v == 0) _v = Modulus;\n        _v--;\n        return\
    \ *this;\n    }\n\n    constexpr ModInt operator++(int) noexcept {\n        ModInt\
    \ res = *this;\n        ++*this;\n        return res;\n    }\n\n    constexpr\
    \ ModInt operator--(int) noexcept {\n        ModInt res = *this;\n        --*this;\n\
    \        return res;\n    }\n\n    constexpr ModInt& operator+=(const ModInt&\
    \ rhs) noexcept {\n        if constexpr (Modulus <= (uint32_t(1) << 31)) {\n \
    \           _v += rhs._v;\n            if (_v >= Modulus) _v -= Modulus;\n   \
    \     } else {\n            const uint64_t sum = uint64_t(_v) + rhs._v;\n    \
    \        _v = static_cast<uint32_t>(sum >= Modulus ? sum - Modulus : sum);\n \
    \       }\n        return *this;\n    }\n\n    constexpr ModInt& operator-=(const\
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
    \ math\n}  // namespace m1une\n\n\n#line 1 \"math/multiplicative_function_prefix_sum.hpp\"\
    \n\n\n\n#line 6 \"math/multiplicative_function_prefix_sum.hpp\"\n#include <cmath>\n\
    #line 8 \"math/multiplicative_function_prefix_sum.hpp\"\n#include <limits>\n#line\
    \ 11 \"math/multiplicative_function_prefix_sum.hpp\"\n\nnamespace m1une {\nnamespace\
    \ math {\n\n// Computes summatory multiplicative functions with a Min_25 sieve.\n\
    // prime_power(p, e) must return f(p^e), and prime_prefix must contain\n// sum_{p\
    \ <= x} f(p) at every x represented by quotient_values().\ntemplate <class T,\
    \ class PrimePower>\nstruct MultiplicativeFunctionPrefixSum {\n   private:\n \
    \   uint64_t _n;\n    uint64_t _sqrt_n;\n    uint64_t _large_size;\n    std::vector<int>\
    \ _primes;\n    PrimePower _prime_power;\n\n    static uint64_t integer_sqrt(uint64_t\
    \ n) {\n        uint64_t result = static_cast<uint64_t>(std::sqrt(static_cast<long\
    \ double>(n)));\n        while (result != 0 && result > n / result) result--;\n\
    \        while (result + 1 <= n / (result + 1)) result++;\n        return result;\n\
    \    }\n\n    static uint64_t validated_sqrt(uint64_t n) {\n        const uint64_t\
    \ result = integer_sqrt(n);\n        assert(result <= static_cast<uint64_t>(std::numeric_limits<int>::max()\
    \ / 2));\n        return result;\n    }\n\n    static std::vector<int> enumerate_primes(uint64_t\
    \ limit) {\n        assert(limit <= static_cast<uint64_t>(std::numeric_limits<int>::max()));\n\
    \        const int n = static_cast<int>(limit);\n        std::vector<bool> is_composite(n\
    \ + 1);\n        std::vector<int> primes;\n        for (int value = 2; value <=\
    \ n; value++) {\n            if (!is_composite[value]) primes.push_back(value);\n\
    \            for (int prime : primes) {\n                if (value > n / prime)\
    \ break;\n                is_composite[value * prime] = true;\n              \
    \  if (value % prime == 0) break;\n            }\n        }\n        return primes;\n\
    \    }\n\n    T triangular(uint64_t n) const {\n        if ((n & 1) == 0) return\
    \ T(n / 2) * T(n + 1);\n        return T(n) * T((n + 1) / 2);\n    }\n\n   public:\n\
    \    explicit MultiplicativeFunctionPrefixSum(uint64_t n, PrimePower prime_power)\n\
    \        : _n(n),\n          _sqrt_n(validated_sqrt(n)),\n          _large_size(n\
    \ == 0 ? 0 : n / _sqrt_n),\n          _primes(enumerate_primes(_sqrt_n)),\n  \
    \        _prime_power(std::move(prime_power)) {\n        if (n == 0) return;\n\
    \        while (_large_size > 1 && n / (_large_size - 1) == _sqrt_n) _large_size--;\n\
    \    }\n\n    uint64_t n() const {\n        return _n;\n    }\n\n    uint64_t\
    \ sqrt_n() const {\n        return _sqrt_n;\n    }\n\n    const std::vector<int>&\
    \ primes() const {\n        return _primes;\n    }\n\n    int table_size() const\
    \ {\n        if (_n == 0) return 0;\n        return static_cast<int>(_large_size\
    \ + _sqrt_n);\n    }\n\n    // Returns the table index representing x. The argument\
    \ must be one of the\n    // values returned by quotient_values().\n    int index(uint64_t\
    \ x) const {\n        assert(_n > 0 && 1 <= x && x <= _n);\n        if (x <= _sqrt_n)\
    \ return table_size() - static_cast<int>(x);\n        const uint64_t result =\
    \ _n / x;\n        assert(result < _large_size);\n        return static_cast<int>(result);\n\
    \    }\n\n    // table[i] represents the value at quotient_values()[i]. Index\
    \ zero is a\n    // dummy entry; the represented values occupy indices [1, table_size()).\n\
    \    std::vector<uint64_t> quotient_values() const {\n        if (_n == 0) return\
    \ {};\n        std::vector<uint64_t> result(table_size());\n        for (uint64_t\
    \ i = 1; i < _large_size; i++) result[i] = _n / i;\n        for (uint64_t value\
    \ = 1; value <= _sqrt_n; value++) {\n            result[index(value)] = value;\n\
    \        }\n        return result;\n    }\n\n    // Returns pi(x) at every represented\
    \ x.\n    std::vector<T> prime_count_table() const {\n        if (_n == 0) return\
    \ {};\n        std::vector<uint64_t> large(_large_size);\n        for (uint64_t\
    \ i = 1; i < _large_size; i++) large[i] = _n / i - 1;\n\n        std::vector<uint64_t>\
    \ small(_sqrt_n + 1);\n        for (uint64_t value = 1; value <= _sqrt_n; value++)\
    \ small[value] = value - 1;\n\n        uint64_t prime_count = 0;\n        for\
    \ (int prime_int : _primes) {\n            const uint64_t prime = static_cast<uint64_t>(prime_int);\n\
    \            const uint64_t square = prime * prime;\n            const uint64_t\
    \ end = std::min(_large_size, _n / square + 1);\n            uint64_t product\
    \ = prime;\n            for (uint64_t i = 1; i < end; i++, product += prime) {\n\
    \                const uint64_t previous = product < _large_size ? large[product]\
    \ : small[_n / product];\n                large[i] -= previous - prime_count;\n\
    \            }\n            for (uint64_t value = _sqrt_n; value >= square; value--)\
    \ {\n                small[value] -= small[value / prime] - prime_count;\n   \
    \         }\n            prime_count++;\n        }\n\n        std::vector<T> result(table_size());\n\
    \        for (uint64_t i = 0; i < _large_size; i++) result[i] = T(large[i]);\n\
    \        for (uint64_t value = 1; value <= _sqrt_n; value++) result[index(value)]\
    \ = T(small[value]);\n        return result;\n    }\n\n    // Returns sum_{p <=\
    \ x} p at every represented x.\n    std::vector<T> prime_sum_table() const {\n\
    \        if (_n == 0) return {};\n        std::vector<T> result(table_size());\n\
    \        for (uint64_t i = 1; i < _large_size; i++) result[i] = triangular(_n\
    \ / i) - T(1);\n        for (uint64_t value = 1; value <= _sqrt_n; value++) {\n\
    \            result[index(value)] = triangular(value) - T(1);\n        }\n\n \
    \       for (int prime_int : _primes) {\n            const uint64_t prime = static_cast<uint64_t>(prime_int);\n\
    \            const uint64_t square = prime * prime;\n            const T before\
    \ = result[index(prime - 1)];\n            const uint64_t end = std::min(_large_size,\
    \ _n / square + 1);\n            uint64_t product = prime;\n            for (uint64_t\
    \ i = 1; i < end; i++, product += prime) {\n                result[i] -= (result[index(_n\
    \ / product)] - before) * T(prime);\n            }\n            for (uint64_t\
    \ value = _sqrt_n; value >= square; value--) {\n                result[index(value)]\
    \ -= (result[index(value / prime)] - before) * T(prime);\n            }\n    \
    \    }\n        return result;\n    }\n\n    // Returns sum_{k=1}^x f(k) at every\
    \ represented x.\n    std::vector<T> prefix_sum_table(const std::vector<T>& prime_prefix)\
    \ const {\n        if (_n == 0) {\n            assert(prime_prefix.empty());\n\
    \            return {};\n        }\n        assert(static_cast<int>(prime_prefix.size())\
    \ == table_size());\n\n        const std::vector<uint64_t> values = quotient_values();\n\
    \        std::vector<T> result = prime_prefix;\n        std::vector<T> next =\
    \ prime_prefix;\n        for (int prime_index = static_cast<int>(_primes.size())\
    \ - 1; prime_index >= 0; prime_index--) {\n            const uint64_t prime =\
    \ static_cast<uint64_t>(_primes[prime_index]);\n            uint64_t power = prime;\n\
    \            int exponent = 1;\n            while (power <= _n / prime) {\n  \
    \              const T current_value = _prime_power(prime, exponent);\n      \
    \          const T next_value = _prime_power(prime, exponent + 1);\n         \
    \       const T primes_before = prime_prefix[index(prime)];\n                for\
    \ (int i = 1; i < table_size(); i++) {\n                    const uint64_t value\
    \ = values[i];\n                    if (value < power * prime) break;\n      \
    \              next[i] += current_value * (result[index(value / power)] - primes_before)\
    \ + next_value;\n                }\n                exponent++;\n            \
    \    power *= prime;\n            }\n            const uint64_t bound = prime\
    \ * prime;\n            const int copy_size = std::min(table_size(), index(bound)\
    \ + 1);\n            std::copy(next.begin(), next.begin() + copy_size, result.begin());\n\
    \        }\n        for (int i = 1; i < table_size(); i++) result[i] += T(1);\n\
    \        return result;\n    }\n\n    T prefix_sum(const std::vector<T>& prime_prefix)\
    \ const {\n        if (_n == 0) {\n            assert(prime_prefix.empty());\n\
    \            return T{};\n        }\n        return prefix_sum_table(prime_prefix)[index(_n)];\n\
    \    }\n};\n\n}  // namespace math\n}  // namespace m1une\n\n\n#line 10 \"verify/math/sum_of_multiplicative_function.test.cpp\"\
    \n\nusing Mint = m1une::math::ModInt<469762049>;\n\nMint solve(uint64_t n, Mint\
    \ a, Mint b) {\n    auto prime_power = [a, b](uint64_t prime, int exponent) {\n\
    \        return a * Mint(exponent) + b * Mint(prime);\n    };\n    m1une::math::MultiplicativeFunctionPrefixSum<Mint,\
    \ decltype(prime_power)> solver(n, prime_power);\n    std::vector<Mint> prime_prefix\
    \ = solver.prime_count_table();\n    const std::vector<Mint> prime_sum = solver.prime_sum_table();\n\
    \    for (int i = 0; i < solver.table_size(); i++) {\n        prime_prefix[i]\
    \ = a * prime_prefix[i] + b * prime_sum[i];\n    }\n    return solver.prefix_sum(prime_prefix);\n\
    }\n\nvoid test_small() {\n    for (uint64_t n = 0; n <= 300; n++) {\n        for\
    \ (uint32_t a = 0; a <= 3; a++) {\n            for (uint32_t b = 0; b <= 3; b++)\
    \ {\n                std::vector<Mint> function(n + 1, Mint(1));\n           \
    \     std::vector<int> min_prime(n + 1);\n                for (uint64_t value\
    \ = 2; value <= n; value++) {\n                    if (min_prime[value] == 0)\
    \ {\n                        for (uint64_t multiple = value; multiple <= n; multiple\
    \ += value) {\n                            if (min_prime[multiple] == 0) min_prime[multiple]\
    \ = static_cast<int>(value);\n                        }\n                    }\n\
    \                    uint64_t reduced = value;\n                    int exponent\
    \ = 0;\n                    while (reduced % static_cast<uint64_t>(min_prime[value])\
    \ == 0) {\n                        reduced /= static_cast<uint64_t>(min_prime[value]);\n\
    \                        exponent++;\n                    }\n                \
    \    function[value] = function[reduced] *\n                                 \
    \     (Mint(a) * Mint(exponent) + Mint(b) * Mint(min_prime[value]));\n       \
    \         }\n                Mint expected = 0;\n                for (uint64_t\
    \ value = 1; value <= n; value++) expected += function[value];\n             \
    \   assert(solve(n, Mint(a), Mint(b)) == expected);\n            }\n        }\n\
    \    }\n}\n\nint main() {\n    m1une::utilities::FastInput fast_input;\n    m1une::utilities::FastOutput\
    \ fast_output;\n\n    test_small();\n\n    int test_count;\n    fast_input >>\
    \ test_count;\n    while (test_count--) {\n        uint64_t n;\n        Mint a,\
    \ b;\n        fast_input >> n >> a >> b;\n        fast_output << solve(n, a, b)\
    \ << '\\n';\n    }\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/sum_of_multiplicative_function\"\
    \n\n#include <cassert>\n#include <cstdint>\n#include \"../../utilities/fast_io.hpp\"\
    \n#include <vector>\n\n#include \"../../math/modint.hpp\"\n#include \"../../math/multiplicative_function_prefix_sum.hpp\"\
    \n\nusing Mint = m1une::math::ModInt<469762049>;\n\nMint solve(uint64_t n, Mint\
    \ a, Mint b) {\n    auto prime_power = [a, b](uint64_t prime, int exponent) {\n\
    \        return a * Mint(exponent) + b * Mint(prime);\n    };\n    m1une::math::MultiplicativeFunctionPrefixSum<Mint,\
    \ decltype(prime_power)> solver(n, prime_power);\n    std::vector<Mint> prime_prefix\
    \ = solver.prime_count_table();\n    const std::vector<Mint> prime_sum = solver.prime_sum_table();\n\
    \    for (int i = 0; i < solver.table_size(); i++) {\n        prime_prefix[i]\
    \ = a * prime_prefix[i] + b * prime_sum[i];\n    }\n    return solver.prefix_sum(prime_prefix);\n\
    }\n\nvoid test_small() {\n    for (uint64_t n = 0; n <= 300; n++) {\n        for\
    \ (uint32_t a = 0; a <= 3; a++) {\n            for (uint32_t b = 0; b <= 3; b++)\
    \ {\n                std::vector<Mint> function(n + 1, Mint(1));\n           \
    \     std::vector<int> min_prime(n + 1);\n                for (uint64_t value\
    \ = 2; value <= n; value++) {\n                    if (min_prime[value] == 0)\
    \ {\n                        for (uint64_t multiple = value; multiple <= n; multiple\
    \ += value) {\n                            if (min_prime[multiple] == 0) min_prime[multiple]\
    \ = static_cast<int>(value);\n                        }\n                    }\n\
    \                    uint64_t reduced = value;\n                    int exponent\
    \ = 0;\n                    while (reduced % static_cast<uint64_t>(min_prime[value])\
    \ == 0) {\n                        reduced /= static_cast<uint64_t>(min_prime[value]);\n\
    \                        exponent++;\n                    }\n                \
    \    function[value] = function[reduced] *\n                                 \
    \     (Mint(a) * Mint(exponent) + Mint(b) * Mint(min_prime[value]));\n       \
    \         }\n                Mint expected = 0;\n                for (uint64_t\
    \ value = 1; value <= n; value++) expected += function[value];\n             \
    \   assert(solve(n, Mint(a), Mint(b)) == expected);\n            }\n        }\n\
    \    }\n}\n\nint main() {\n    m1une::utilities::FastInput fast_input;\n    m1une::utilities::FastOutput\
    \ fast_output;\n\n    test_small();\n\n    int test_count;\n    fast_input >>\
    \ test_count;\n    while (test_count--) {\n        uint64_t n;\n        Mint a,\
    \ b;\n        fast_input >> n >> a >> b;\n        fast_output << solve(n, a, b)\
    \ << '\\n';\n    }\n}\n"
  dependsOn:
  - utilities/fast_io.hpp
  - math/modint.hpp
  - math/multiplicative_function_prefix_sum.hpp
  isVerificationFile: true
  path: verify/math/sum_of_multiplicative_function.test.cpp
  requiredBy: []
  timestamp: '2026-12-20 13:42:25+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/math/sum_of_multiplicative_function.test.cpp
layout: document
redirect_from:
- /verify/verify/math/sum_of_multiplicative_function.test.cpp
- /verify/verify/math/sum_of_multiplicative_function.test.cpp.html
title: verify/math/sum_of_multiplicative_function.test.cpp
---
