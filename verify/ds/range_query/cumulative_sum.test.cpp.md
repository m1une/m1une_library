---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: ds/range_query/cumulative_sum.hpp
    title: Cumulative Sum (1D, 2D, 3D)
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
    PROBLEM: https://judge.yosupo.jp/problem/static_range_sum
    links:
    - https://judge.yosupo.jp/problem/static_range_sum
  bundledCode: "#line 1 \"verify/ds/range_query/cumulative_sum.test.cpp\"\n#define\
    \ PROBLEM \"https://judge.yosupo.jp/problem/static_range_sum\"\n\n#include <cassert>\n\
    #include <limits>\n#line 1 \"utilities/fast_io.hpp\"\n\n\n\n#include <algorithm>\n\
    #include <array>\n#include <cerrno>\n#include <charconv>\n#include <cstddef>\n\
    #include <cstdio>\n#include <cstdlib>\n#include <cstdint>\n#include <cstring>\n\
    #include <iterator>\n#include <string>\n#include <sys/stat.h>\n#include <type_traits>\n\
    #include <utility>\n#include <unistd.h>\n#include <vector>\n\nnamespace m1une\
    \ {\nnamespace utilities {\n\nstruct FastOutput;\n\nnamespace internal {\n\n//\
    \ Shared with the convenience helpers in template.hpp.\ninline FastOutput* standard_output_instance\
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
    \ m1une\n\n\n#line 6 \"verify/ds/range_query/cumulative_sum.test.cpp\"\n#include\
    \ <random>\n#line 9 \"verify/ds/range_query/cumulative_sum.test.cpp\"\n\n#line\
    \ 1 \"ds/range_query/cumulative_sum.hpp\"\n\n\n\n#line 8 \"ds/range_query/cumulative_sum.hpp\"\
    \n\nnamespace m1une {\nnamespace ds {\n\nnamespace detail {\n\n// Evaluate inclusion-exclusion\
    \ modulo 2^w for signed integers. Conversion\n// back to T recovers every representable\
    \ result under C++20.\ntemplate <class T>\nconstexpr decltype(auto) prefix_operand(const\
    \ T& value) {\n    if constexpr (std::is_integral_v<T> && std::is_signed_v<T>)\
    \ {\n        return static_cast<std::make_unsigned_t<T>>(value);\n    } else {\n\
    \        return (value);\n    }\n}\n\n}  // namespace detail\n\n// Static one-dimensional\
    \ cumulative sums.\ntemplate <typename T>\nstruct CumulativeSum1D {\n   private:\n\
    \    std::vector<T> _prefix;\n\n   public:\n    CumulativeSum1D() : _prefix(1,\
    \ T{}) {}\n\n    explicit CumulativeSum1D(const std::vector<T>& values)\n    \
    \    : _prefix(values.size() + 1, T{}) {\n        for (std::size_t i = 0; i <\
    \ values.size(); ++i) {\n            _prefix[i + 1] = _prefix[i] + values[i];\n\
    \        }\n    }\n\n    int size() const {\n        return int(_prefix.size()\
    \ - 1);\n    }\n\n    bool empty() const {\n        return size() == 0;\n    }\n\
    \n    // Returns the sum of [0, r).\n    T sum(int r) const {\n        assert(0\
    \ <= r && r <= size());\n        return _prefix[r];\n    }\n\n    // Returns the\
    \ sum of [l, r).\n    T sum(int l, int r) const {\n        assert(0 <= l && l\
    \ <= r && r <= size());\n        return _prefix[r] - _prefix[l];\n    }\n};\n\n\
    // The unsuffixed name is an alias for the one-dimensional structure.\ntemplate\
    \ <typename T>\nusing CumulativeSum = CumulativeSum1D<T>;\n\n// Static two-dimensional\
    \ cumulative sums over a rectangular row-major grid.\ntemplate <typename T>\n\
    struct CumulativeSum2D {\n   private:\n    int _height;\n    int _width;\n   \
    \ std::vector<T> _prefix;\n\n    std::size_t index(std::size_t y, std::size_t\
    \ x) const {\n        return y * (std::size_t(_width) + 1) + x;\n    }\n\n   public:\n\
    \    CumulativeSum2D() : _height(0), _width(0), _prefix(1, T{}) {}\n\n    explicit\
    \ CumulativeSum2D(const std::vector<std::vector<T>>& values)\n        : _height(int(values.size())),\n\
    \          _width(values.empty() ? 0 : int(values.front().size())),\n        \
    \  _prefix(\n              (std::size_t(_height) + 1) * (std::size_t(_width) +\
    \ 1), T{}\n          ) {\n        for (const auto& row : values) {\n         \
    \   assert(int(row.size()) == _width);\n        }\n\n        for (std::size_t\
    \ y = 1; y <= std::size_t(_height); ++y) {\n            for (std::size_t x = 1;\
    \ x <= std::size_t(_width); ++x) {\n                _prefix[index(y, x)] =\n \
    \                   detail::prefix_operand(values[y - 1][x - 1])\n           \
    \         + _prefix[index(y - 1, x)] + _prefix[index(y, x - 1)]\n            \
    \        - _prefix[index(y - 1, x - 1)];\n            }\n        }\n    }\n\n\
    \    int height() const {\n        return _height;\n    }\n\n    int width() const\
    \ {\n        return _width;\n    }\n\n    bool empty() const {\n        return\
    \ _height == 0 || _width == 0;\n    }\n\n    // Returns the sum of [0, y) x [0,\
    \ x).\n    T sum(int y, int x) const {\n        assert(0 <= y && y <= _height);\n\
    \        assert(0 <= x && x <= _width);\n        return _prefix[index(y, x)];\n\
    \    }\n\n    // Returns the sum of [y1, y2) x [x1, x2).\n    T sum(int y1, int\
    \ y2, int x1, int x2) const {\n        assert(0 <= y1 && y1 <= y2 && y2 <= _height);\n\
    \        assert(0 <= x1 && x1 <= x2 && x2 <= _width);\n        return detail::prefix_operand(_prefix[index(y2,\
    \ x2)]) - _prefix[index(y1, x2)]\n               - _prefix[index(y2, x1)] + _prefix[index(y1,\
    \ x1)];\n    }\n};\n\n// Static three-dimensional cumulative sums over a rectangular\
    \ z-y-x grid.\ntemplate <typename T>\nstruct CumulativeSum3D {\n   private:\n\
    \    int _depth;\n    int _height;\n    int _width;\n    std::vector<T> _prefix;\n\
    \n    std::size_t index(std::size_t z, std::size_t y, std::size_t x) const {\n\
    \        return (z * (std::size_t(_height) + 1) + y) * (std::size_t(_width) +\
    \ 1) + x;\n    }\n\n   public:\n    CumulativeSum3D()\n        : _depth(0), _height(0),\
    \ _width(0), _prefix(1, T{}) {}\n\n    explicit CumulativeSum3D(\n        const\
    \ std::vector<std::vector<std::vector<T>>>& values\n    )\n        : _depth(int(values.size())),\n\
    \          _height(values.empty() ? 0 : int(values.front().size())),\n       \
    \   _width(\n              values.empty() || values.front().empty()\n        \
    \          ? 0\n                  : int(values.front().front().size())\n     \
    \     ),\n          _prefix(\n              (std::size_t(_depth) + 1) * (std::size_t(_height)\
    \ + 1)\n                  * (std::size_t(_width) + 1),\n              T{}\n  \
    \        ) {\n        for (const auto& plane : values) {\n            assert(int(plane.size())\
    \ == _height);\n            for (const auto& row : plane) {\n                assert(int(row.size())\
    \ == _width);\n            }\n        }\n\n        for (std::size_t z = 1; z <=\
    \ std::size_t(_depth); ++z) {\n            for (std::size_t y = 1; y <= std::size_t(_height);\
    \ ++y) {\n                for (std::size_t x = 1; x <= std::size_t(_width); ++x)\
    \ {\n                    _prefix[index(z, y, x)] =\n                        detail::prefix_operand(values[z\
    \ - 1][y - 1][x - 1])\n                        + _prefix[index(z - 1, y, x)]\n\
    \                        + _prefix[index(z, y - 1, x)]\n                     \
    \   + _prefix[index(z, y, x - 1)]\n                        - _prefix[index(z -\
    \ 1, y - 1, x)]\n                        - _prefix[index(z - 1, y, x - 1)]\n \
    \                       - _prefix[index(z, y - 1, x - 1)]\n                  \
    \      + _prefix[index(z - 1, y - 1, x - 1)];\n                }\n           \
    \ }\n        }\n    }\n\n    int depth() const {\n        return _depth;\n   \
    \ }\n\n    int height() const {\n        return _height;\n    }\n\n    int width()\
    \ const {\n        return _width;\n    }\n\n    bool empty() const {\n       \
    \ return _depth == 0 || _height == 0 || _width == 0;\n    }\n\n    // Returns\
    \ the sum of [0, z) x [0, y) x [0, x).\n    T sum(int z, int y, int x) const {\n\
    \        assert(0 <= z && z <= _depth);\n        assert(0 <= y && y <= _height);\n\
    \        assert(0 <= x && x <= _width);\n        return _prefix[index(z, y, x)];\n\
    \    }\n\n    // Returns the sum of [z1, z2) x [y1, y2) x [x1, x2).\n    T sum(int\
    \ z1, int z2, int y1, int y2, int x1, int x2) const {\n        assert(0 <= z1\
    \ && z1 <= z2 && z2 <= _depth);\n        assert(0 <= y1 && y1 <= y2 && y2 <= _height);\n\
    \        assert(0 <= x1 && x1 <= x2 && x2 <= _width);\n        return detail::prefix_operand(_prefix[index(z2,\
    \ y2, x2)]) - _prefix[index(z1, y2, x2)]\n               - _prefix[index(z2, y1,\
    \ x2)] - _prefix[index(z2, y2, x1)]\n               + _prefix[index(z1, y1, x2)]\
    \ + _prefix[index(z1, y2, x1)]\n               + _prefix[index(z2, y1, x1)] -\
    \ _prefix[index(z1, y1, x1)];\n    }\n};\n\n}  // namespace ds\n}  // namespace\
    \ m1une\n\n\n#line 11 \"verify/ds/range_query/cumulative_sum.test.cpp\"\n\nvoid\
    \ test_empty() {\n    m1une::ds::CumulativeSum1D<long long> sum1;\n    m1une::ds::CumulativeSum2D<long\
    \ long> sum2;\n    m1une::ds::CumulativeSum3D<long long> sum3;\n    assert(sum1.empty());\n\
    \    assert(sum2.empty());\n    assert(sum3.empty());\n    assert(sum1.sum(0)\
    \ == 0);\n    assert(sum2.sum(0, 0) == 0);\n    assert(sum3.sum(0, 0, 0) == 0);\n\
    \    assert(sum1.sum(0, 0) == 0);\n    assert(sum2.sum(0, 0, 0, 0) == 0);\n  \
    \  assert(sum3.sum(0, 0, 0, 0, 0, 0) == 0);\n}\n\nvoid test_2d() {\n    std::mt19937\
    \ rng(123456789);\n    for (int iteration = 0; iteration < 100; ++iteration) {\n\
    \        const int height = int(rng() % 7);\n        const int width = int(rng()\
    \ % 7);\n        std::vector<std::vector<long long>> values(\n            height,\
    \ std::vector<long long>(width)\n        );\n        for (auto& row : values)\
    \ {\n            for (long long& value : row) value = int(rng() % 21) - 10;\n\
    \        }\n\n        m1une::ds::CumulativeSum2D<long long> sums(values);\n  \
    \      assert(sums.height() == height);\n        assert(sums.width() == (height\
    \ == 0 ? 0 : width));\n\n        for (int y1 = 0; y1 <= height; ++y1) {\n    \
    \        for (int y2 = y1; y2 <= height; ++y2) {\n                for (int x1\
    \ = 0; x1 <= sums.width(); ++x1) {\n                    for (int x2 = x1; x2 <=\
    \ sums.width(); ++x2) {\n                        long long expected = 0;\n   \
    \                     for (int y = y1; y < y2; ++y) {\n                      \
    \      for (int x = x1; x < x2; ++x) {\n                                expected\
    \ += values[y][x];\n                            }\n                        }\n\
    \                        assert(sums.sum(y1, y2, x1, x2) == expected);\n     \
    \               }\n                }\n            }\n        }\n    }\n}\n\nvoid\
    \ test_3d() {\n    std::mt19937 rng(987654321);\n    for (int iteration = 0; iteration\
    \ < 100; ++iteration) {\n        const int depth = int(rng() % 5);\n        const\
    \ int height = int(rng() % 5);\n        const int width = int(rng() % 5);\n  \
    \      std::vector<std::vector<std::vector<long long>>> values(\n            depth,\n\
    \            std::vector<std::vector<long long>>(\n                height, std::vector<long\
    \ long>(width)\n            )\n        );\n        for (auto& plane : values)\
    \ {\n            for (auto& row : plane) {\n                for (long long& value\
    \ : row) value = int(rng() % 21) - 10;\n            }\n        }\n\n        m1une::ds::CumulativeSum3D<long\
    \ long> sums(values);\n        assert(sums.depth() == depth);\n        assert(sums.height()\
    \ == (depth == 0 ? 0 : height));\n        assert(sums.width() == (depth == 0 ||\
    \ height == 0 ? 0 : width));\n\n        for (int query = 0; query < 200; ++query)\
    \ {\n            int z1 = int(rng() % (sums.depth() + 1));\n            int z2\
    \ = int(rng() % (sums.depth() + 1));\n            int y1 = int(rng() % (sums.height()\
    \ + 1));\n            int y2 = int(rng() % (sums.height() + 1));\n           \
    \ int x1 = int(rng() % (sums.width() + 1));\n            int x2 = int(rng() %\
    \ (sums.width() + 1));\n            if (z1 > z2) std::swap(z1, z2);\n        \
    \    if (y1 > y2) std::swap(y1, y2);\n            if (x1 > x2) std::swap(x1, x2);\n\
    \n            long long expected = 0;\n            for (int z = z1; z < z2; ++z)\
    \ {\n                for (int y = y1; y < y2; ++y) {\n                    for\
    \ (int x = x1; x < x2; ++x) {\n                        expected += values[z][y][x];\n\
    \                    }\n                }\n            }\n            assert(sums.sum(z1,\
    \ z2, y1, y2, x1, x2) == expected);\n        }\n    }\n}\n\ntemplate <class T>\n\
    void test_cancellation() {\n    using namespace m1une::ds;\n    for (T x : {std::numeric_limits<T>::max(),\
    \ std::numeric_limits<T>::lowest()}) {\n        std::vector<std::vector<T>> grid(2,\
    \ std::vector<T>(2));\n        grid[0][0] = x;\n        CumulativeSum2D<T> table(grid);\n\
    \        assert(table.sum(2, 2) == x);\n        assert(table.sum(1, 2, 1, 2) ==\
    \ 0);\n\n        std::vector<std::vector<std::vector<T>>> cube(2, grid);\n   \
    \     cube[1][0][0] = 0;\n        CumulativeSum3D<T> volume(cube);\n        assert(volume.sum(2,\
    \ 2, 2) == x);\n        assert(volume.sum(1, 2, 1, 2, 1, 2) == 0);\n    }\n  \
    \  // All prefixes and the bottom-right cell fit, even when a partial difference\
    \ does not.\n    const T high = std::numeric_limits<T>::max();\n    std::vector<std::vector<T>>\
    \ grid(2, std::vector<T>(2));\n    grid[0][0] = -high;\n    grid[1][0] = high;\n\
    \    grid[1][1] = high;\n    assert(CumulativeSum2D<T>(grid).sum(1, 2, 1, 2) ==\
    \ high);\n}\n\nint main() {\n    test_cancellation<int>();\n    test_cancellation<long\
    \ long>();\n    m1une::utilities::FastInput fast_input;\n    m1une::utilities::FastOutput\
    \ fast_output;\n\n    test_empty();\n    test_2d();\n    test_3d();\n    int n,\
    \ q;\n    if (!fast_input.read(n, q)) return 0;\n    std::vector<long long> values(n);\n\
    \    for (long long& value : values) fast_input >> value;\n\n    m1une::ds::CumulativeSum<long\
    \ long> sums(values);\n    while (q--) {\n        int l, r;\n        fast_input\
    \ >> l >> r;\n        fast_output << sums.sum(l, r) << '\\n';\n    }\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/static_range_sum\"\n\n\
    #include <cassert>\n#include <limits>\n#include \"../../../utilities/fast_io.hpp\"\
    \n#include <random>\n#include <utility>\n#include <vector>\n\n#include \"../../../ds/range_query/cumulative_sum.hpp\"\
    \n\nvoid test_empty() {\n    m1une::ds::CumulativeSum1D<long long> sum1;\n   \
    \ m1une::ds::CumulativeSum2D<long long> sum2;\n    m1une::ds::CumulativeSum3D<long\
    \ long> sum3;\n    assert(sum1.empty());\n    assert(sum2.empty());\n    assert(sum3.empty());\n\
    \    assert(sum1.sum(0) == 0);\n    assert(sum2.sum(0, 0) == 0);\n    assert(sum3.sum(0,\
    \ 0, 0) == 0);\n    assert(sum1.sum(0, 0) == 0);\n    assert(sum2.sum(0, 0, 0,\
    \ 0) == 0);\n    assert(sum3.sum(0, 0, 0, 0, 0, 0) == 0);\n}\n\nvoid test_2d()\
    \ {\n    std::mt19937 rng(123456789);\n    for (int iteration = 0; iteration <\
    \ 100; ++iteration) {\n        const int height = int(rng() % 7);\n        const\
    \ int width = int(rng() % 7);\n        std::vector<std::vector<long long>> values(\n\
    \            height, std::vector<long long>(width)\n        );\n        for (auto&\
    \ row : values) {\n            for (long long& value : row) value = int(rng()\
    \ % 21) - 10;\n        }\n\n        m1une::ds::CumulativeSum2D<long long> sums(values);\n\
    \        assert(sums.height() == height);\n        assert(sums.width() == (height\
    \ == 0 ? 0 : width));\n\n        for (int y1 = 0; y1 <= height; ++y1) {\n    \
    \        for (int y2 = y1; y2 <= height; ++y2) {\n                for (int x1\
    \ = 0; x1 <= sums.width(); ++x1) {\n                    for (int x2 = x1; x2 <=\
    \ sums.width(); ++x2) {\n                        long long expected = 0;\n   \
    \                     for (int y = y1; y < y2; ++y) {\n                      \
    \      for (int x = x1; x < x2; ++x) {\n                                expected\
    \ += values[y][x];\n                            }\n                        }\n\
    \                        assert(sums.sum(y1, y2, x1, x2) == expected);\n     \
    \               }\n                }\n            }\n        }\n    }\n}\n\nvoid\
    \ test_3d() {\n    std::mt19937 rng(987654321);\n    for (int iteration = 0; iteration\
    \ < 100; ++iteration) {\n        const int depth = int(rng() % 5);\n        const\
    \ int height = int(rng() % 5);\n        const int width = int(rng() % 5);\n  \
    \      std::vector<std::vector<std::vector<long long>>> values(\n            depth,\n\
    \            std::vector<std::vector<long long>>(\n                height, std::vector<long\
    \ long>(width)\n            )\n        );\n        for (auto& plane : values)\
    \ {\n            for (auto& row : plane) {\n                for (long long& value\
    \ : row) value = int(rng() % 21) - 10;\n            }\n        }\n\n        m1une::ds::CumulativeSum3D<long\
    \ long> sums(values);\n        assert(sums.depth() == depth);\n        assert(sums.height()\
    \ == (depth == 0 ? 0 : height));\n        assert(sums.width() == (depth == 0 ||\
    \ height == 0 ? 0 : width));\n\n        for (int query = 0; query < 200; ++query)\
    \ {\n            int z1 = int(rng() % (sums.depth() + 1));\n            int z2\
    \ = int(rng() % (sums.depth() + 1));\n            int y1 = int(rng() % (sums.height()\
    \ + 1));\n            int y2 = int(rng() % (sums.height() + 1));\n           \
    \ int x1 = int(rng() % (sums.width() + 1));\n            int x2 = int(rng() %\
    \ (sums.width() + 1));\n            if (z1 > z2) std::swap(z1, z2);\n        \
    \    if (y1 > y2) std::swap(y1, y2);\n            if (x1 > x2) std::swap(x1, x2);\n\
    \n            long long expected = 0;\n            for (int z = z1; z < z2; ++z)\
    \ {\n                for (int y = y1; y < y2; ++y) {\n                    for\
    \ (int x = x1; x < x2; ++x) {\n                        expected += values[z][y][x];\n\
    \                    }\n                }\n            }\n            assert(sums.sum(z1,\
    \ z2, y1, y2, x1, x2) == expected);\n        }\n    }\n}\n\ntemplate <class T>\n\
    void test_cancellation() {\n    using namespace m1une::ds;\n    for (T x : {std::numeric_limits<T>::max(),\
    \ std::numeric_limits<T>::lowest()}) {\n        std::vector<std::vector<T>> grid(2,\
    \ std::vector<T>(2));\n        grid[0][0] = x;\n        CumulativeSum2D<T> table(grid);\n\
    \        assert(table.sum(2, 2) == x);\n        assert(table.sum(1, 2, 1, 2) ==\
    \ 0);\n\n        std::vector<std::vector<std::vector<T>>> cube(2, grid);\n   \
    \     cube[1][0][0] = 0;\n        CumulativeSum3D<T> volume(cube);\n        assert(volume.sum(2,\
    \ 2, 2) == x);\n        assert(volume.sum(1, 2, 1, 2, 1, 2) == 0);\n    }\n  \
    \  // All prefixes and the bottom-right cell fit, even when a partial difference\
    \ does not.\n    const T high = std::numeric_limits<T>::max();\n    std::vector<std::vector<T>>\
    \ grid(2, std::vector<T>(2));\n    grid[0][0] = -high;\n    grid[1][0] = high;\n\
    \    grid[1][1] = high;\n    assert(CumulativeSum2D<T>(grid).sum(1, 2, 1, 2) ==\
    \ high);\n}\n\nint main() {\n    test_cancellation<int>();\n    test_cancellation<long\
    \ long>();\n    m1une::utilities::FastInput fast_input;\n    m1une::utilities::FastOutput\
    \ fast_output;\n\n    test_empty();\n    test_2d();\n    test_3d();\n    int n,\
    \ q;\n    if (!fast_input.read(n, q)) return 0;\n    std::vector<long long> values(n);\n\
    \    for (long long& value : values) fast_input >> value;\n\n    m1une::ds::CumulativeSum<long\
    \ long> sums(values);\n    while (q--) {\n        int l, r;\n        fast_input\
    \ >> l >> r;\n        fast_output << sums.sum(l, r) << '\\n';\n    }\n}\n"
  dependsOn:
  - utilities/fast_io.hpp
  - ds/range_query/cumulative_sum.hpp
  isVerificationFile: true
  path: verify/ds/range_query/cumulative_sum.test.cpp
  requiredBy: []
  timestamp: '2026-12-22 21:39:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/ds/range_query/cumulative_sum.test.cpp
layout: document
redirect_from:
- /verify/verify/ds/range_query/cumulative_sum.test.cpp
- /verify/verify/ds/range_query/cumulative_sum.test.cpp.html
title: verify/ds/range_query/cumulative_sum.test.cpp
---
