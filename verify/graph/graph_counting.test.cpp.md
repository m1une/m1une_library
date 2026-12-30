---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: graph/counting.hpp
    title: Graph Counting
  - icon: ':heavy_check_mark:'
    path: math/combinatorics.hpp
    title: Combinatorics
  - icon: ':heavy_check_mark:'
    path: math/combinatorics.hpp
    title: Combinatorics
  - icon: ':heavy_check_mark:'
    path: math/fps/convolution.hpp
    title: Convolution
  - icon: ':heavy_check_mark:'
    path: math/fps/convolution.hpp
    title: Convolution
  - icon: ':heavy_check_mark:'
    path: math/fps/exponential_generating_function.hpp
    title: Exponential Generating Functions and Binomial Convolution
  - icon: ':heavy_check_mark:'
    path: math/fps/formal_power_series.hpp
    title: Formal Power Series
  - icon: ':heavy_check_mark:'
    path: math/fps/formal_power_series.hpp
    title: Formal Power Series
  - icon: ':heavy_check_mark:'
    path: math/fps/internal/ntt998_faster.hpp
    title: math/fps/internal/ntt998_faster.hpp
  - icon: ':heavy_check_mark:'
    path: math/modint.hpp
    title: ModInt
  - icon: ':heavy_check_mark:'
    path: math/modint.hpp
    title: ModInt
  - icon: ':heavy_check_mark:'
    path: math/modular_square_root.hpp
    title: Modular Square Root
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
    PROBLEM: https://judge.yosupo.jp/problem/aplusb
    links:
    - https://judge.yosupo.jp/problem/aplusb
  bundledCode: "#line 1 \"verify/graph/graph_counting.test.cpp\"\n#define PROBLEM\
    \ \"https://judge.yosupo.jp/problem/aplusb\"\n\n#include <algorithm>\n#include\
    \ <cassert>\n#line 1 \"utilities/fast_io.hpp\"\n\n\n\n#line 5 \"utilities/fast_io.hpp\"\
    \n#include <array>\n#include <cerrno>\n#include <charconv>\n#include <cstddef>\n\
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
    \ m1une\n\n\n#line 6 \"verify/graph/graph_counting.test.cpp\"\n#include <numeric>\n\
    #line 8 \"verify/graph/graph_counting.test.cpp\"\n\n#line 1 \"graph/counting.hpp\"\
    \n\n\n\n#line 6 \"graph/counting.hpp\"\n#include <optional>\n#line 9 \"graph/counting.hpp\"\
    \n\n#line 1 \"math/fps/convolution.hpp\"\n\n\n\n#line 9 \"math/fps/convolution.hpp\"\
    \n#include <new>\n#line 13 \"math/fps/convolution.hpp\"\n\n#if defined(__GNUC__)\
    \ && !defined(__clang__) && \\\n    (defined(__x86_64__) || defined(__i386__))\
    \ && \\\n    !defined(M1UNE_FPS_DISABLE_X86_SIMD)\n#include <immintrin.h>\n#define\
    \ M1UNE_FPS_HAS_X86_SIMD 1\n// Defer target selection until compilation. The documentation\
    \ bundler uses\n// -fpreprocessed -dD, where a target pragma can inject extra\
    \ macro lines.\n#pragma GCC push_options\n_Pragma(\"GCC target(\\\"avx2,bmi\\\"\
    )\")\n#endif\n\n#line 1 \"math/fps/internal/ntt998_faster.hpp\"\n\n\n\n#ifdef\
    \ M1UNE_FPS_HAS_X86_SIMD\n\n#line 9 \"math/fps/internal/ntt998_faster.hpp\"\n\n\
    #include <immintrin.h>\n\nnamespace m1une {\nnamespace fps {\nnamespace internal\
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
    #endif\n\n#line 1 \"math/modint.hpp\"\n\n\n\n#line 7 \"math/modint.hpp\"\n#include\
    \ <iostream>\n#line 10 \"math/modint.hpp\"\n\nnamespace m1une {\nnamespace math\
    \ {\nnamespace modint_detail {\n\n// Some standard libraries exclude the 128-bit\
    \ extension in strict C++ mode.\ntemplate <class T>\nconcept IntegerInput = std::is_integral_v<T>\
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
    #undef M1UNE_FPS_HAS_X86_SIMD\n#endif\n\n\n#line 1 \"math/fps/exponential_generating_function.hpp\"\
    \n\n\n\n#line 9 \"math/fps/exponential_generating_function.hpp\"\n\n#line 1 \"\
    math/combinatorics.hpp\"\n\n\n\n#line 7 \"math/combinatorics.hpp\"\n\nnamespace\
    \ m1une {\nnamespace math {\n\ntemplate <class Mint>\nstruct Combinatorics {\n\
    \   private:\n    std::vector<Mint> _factorial;\n    std::vector<Mint> _inverse_factorial;\n\
    \n   public:\n    explicit Combinatorics(int maximum = 0) : _factorial(1, Mint(1)),\
    \ _inverse_factorial(1, Mint(1)) {\n        ensure(maximum);\n    }\n\n    int\
    \ maximum() const {\n        return int(_factorial.size()) - 1;\n    }\n\n   \
    \ void ensure(int maximum) {\n        assert(maximum >= 0);\n        assert(static_cast<uint64_t>(maximum)\
    \ < Mint::mod());\n        if (maximum <= this->maximum()) return;\n\n       \
    \ const int old_maximum = this->maximum();\n        _factorial.resize(maximum\
    \ + 1);\n        _inverse_factorial.resize(maximum + 1);\n        for (int i =\
    \ old_maximum + 1; i <= maximum; i++) {\n            _factorial[i] = _factorial[i\
    \ - 1] * Mint(i);\n        }\n        _inverse_factorial[maximum] = _factorial[maximum].inv();\n\
    \        for (int i = maximum; i > old_maximum; i--) {\n            _inverse_factorial[i\
    \ - 1] = _inverse_factorial[i] * Mint(i);\n        }\n    }\n\n    const std::vector<Mint>&\
    \ factorials() const {\n        return _factorial;\n    }\n\n    const std::vector<Mint>&\
    \ inverse_factorials() const {\n        return _inverse_factorial;\n    }\n\n\
    \    Mint factorial(int n) const {\n        assert(0 <= n && n <= maximum());\n\
    \        return _factorial[n];\n    }\n\n    Mint inverse_factorial(int n) const\
    \ {\n        assert(0 <= n && n <= maximum());\n        return _inverse_factorial[n];\n\
    \    }\n\n    Mint inverse(int n) const {\n        assert(1 <= n && n <= maximum());\n\
    \        return _factorial[n - 1] * _inverse_factorial[n];\n    }\n\n    Mint\
    \ binom(int n, int k) const {\n        if (k < 0 || k > n) return Mint(0);\n \
    \       assert(n <= maximum());\n        return _factorial[n] * _inverse_factorial[k]\
    \ * _inverse_factorial[n - k];\n    }\n\n    Mint perm(int n, int k) const {\n\
    \        if (k < 0 || k > n) return Mint(0);\n        assert(n <= maximum());\n\
    \        return _factorial[n] * _inverse_factorial[n - k];\n    }\n\n    Mint\
    \ multiset(int types, int count) const {\n        if (types < 0 || count < 0)\
    \ return Mint(0);\n        if (types == 0) return Mint(count == 0);\n        const\
    \ long long total = static_cast<long long>(types) + count - 1;\n        assert(total\
    \ <= maximum());\n        return binom(static_cast<int>(total), count);\n    }\n\
    \n    Mint catalan(int n) const {\n        assert(n >= 0);\n        const long\
    \ long doubled = 2LL * n;\n        assert(doubled <= maximum());\n        return\
    \ binom(int(doubled), n) - binom(int(doubled), n + 1);\n    }\n};\n\n}  // namespace\
    \ math\n}  // namespace m1une\n\n\n#line 1 \"math/fps/formal_power_series.hpp\"\
    \n\n\n\n#line 10 \"math/fps/formal_power_series.hpp\"\n\n#line 1 \"math/modular_square_root.hpp\"\
    \n\n\n\n#include <bit>\n#line 8 \"math/modular_square_root.hpp\"\n\nnamespace\
    \ m1une {\nnamespace math {\n\nnamespace internal {\n\ninline uint64_t modular_square_root_multiply(uint64_t\
    \ lhs, uint64_t rhs, uint64_t mod) {\n    return static_cast<uint64_t>(static_cast<unsigned\
    \ __int128>(lhs) * rhs % mod);\n}\n\ninline uint64_t modular_square_root_power(uint64_t\
    \ base, uint64_t exponent, uint64_t mod) {\n    uint64_t result = 1 % mod;\n \
    \   while (exponent > 0) {\n        if (exponent & 1) result = modular_square_root_multiply(result,\
    \ base, mod);\n        base = modular_square_root_multiply(base, base, mod);\n\
    \        exponent >>= 1;\n    }\n    return result;\n}\n\n}  // namespace internal\n\
    \n// Returns x such that x * x = value (mod prime), or nullopt when no such x\
    \ exists.\n// The modulus must be prime.\ninline std::optional<uint64_t> modular_square_root(uint64_t\
    \ value, uint64_t prime) {\n    assert(prime >= 2);\n    value %= prime;\n   \
    \ if (value == 0 || prime == 2) return value;\n\n    if (internal::modular_square_root_power(value,\
    \ (prime - 1) / 2, prime) != 1) {\n        return std::nullopt;\n    }\n    if\
    \ (prime % 4 == 3) {\n        return internal::modular_square_root_power(value,\
    \ prime / 4 + 1, prime);\n    }\n\n    const int power_of_two = std::countr_zero(prime\
    \ - 1);\n    const uint64_t odd_part = (prime - 1) >> power_of_two;\n\n    uint64_t\
    \ non_residue = 2;\n    while (internal::modular_square_root_power(non_residue,\
    \ (prime - 1) / 2, prime) == 1) {\n        non_residue++;\n    }\n\n    uint64_t\
    \ c = internal::modular_square_root_power(non_residue, odd_part, prime);\n   \
    \ uint64_t root = internal::modular_square_root_power(value, odd_part / 2 + 1,\
    \ prime);\n    uint64_t remainder = internal::modular_square_root_power(value,\
    \ odd_part, prime);\n    int remaining_power = power_of_two;\n\n    while (remainder\
    \ != 1) {\n        int exponent = 1;\n        uint64_t squared = internal::modular_square_root_multiply(remainder,\
    \ remainder, prime);\n        while (squared != 1) {\n            squared = internal::modular_square_root_multiply(squared,\
    \ squared, prime);\n            exponent++;\n        }\n\n        uint64_t correction\
    \ = c;\n        for (int i = 0; i < remaining_power - exponent - 1; i++) {\n \
    \           correction = internal::modular_square_root_multiply(correction, correction,\
    \ prime);\n        }\n        root = internal::modular_square_root_multiply(root,\
    \ correction, prime);\n        c = internal::modular_square_root_multiply(correction,\
    \ correction, prime);\n        remainder = internal::modular_square_root_multiply(remainder,\
    \ c, prime);\n        remaining_power = exponent;\n    }\n    return root;\n}\n\
    \ntemplate <class Mint>\nstd::optional<Mint> modular_square_root(Mint value) {\n\
    \    auto root = modular_square_root(static_cast<uint64_t>(value.val()),\n   \
    \                                 static_cast<uint64_t>(Mint::mod()));\n    if\
    \ (!root.has_value()) return std::nullopt;\n    return Mint(*root);\n}\n\n}  //\
    \ namespace math\n}  // namespace m1une\n\n\n#line 13 \"math/fps/formal_power_series.hpp\"\
    \n\nnamespace m1une {\nnamespace fps {\n\ntemplate <class Mint>\nusing SparseFormalPowerSeries\
    \ = std::vector<std::pair<int, Mint>>;\n\nnamespace internal {\n\ntemplate <class\
    \ Mint>\nvoid assert_valid_sparse_fps(const SparseFormalPowerSeries<Mint>& terms)\
    \ {\n#ifndef NDEBUG\n    int previous = -1;\n    for (const auto& [degree, coefficient]\
    \ : terms) {\n        assert(previous < degree && coefficient != Mint(0));\n \
    \       previous = degree;\n    }\n#else\n    (void)terms;\n#endif\n}\n\n}  //\
    \ namespace internal\n\ntemplate <class Mint>\nstruct FormalPowerSeries : std::vector<Mint>\
    \ {\n    using std::vector<Mint>::vector;\n    using Fps = FormalPowerSeries;\n\
    \n    FormalPowerSeries() = default;\n    FormalPowerSeries(const std::vector<Mint>&\
    \ values) : std::vector<Mint>(values) {}\n    FormalPowerSeries(std::vector<Mint>&&\
    \ values) : std::vector<Mint>(std::move(values)) {}\n\n    Fps& shrink() {\n \
    \       while (!this->empty() && this->back() == Mint(0)) this->pop_back();\n\
    \        return *this;\n    }\n\n    Fps pre(int degree) const {\n        assert(degree\
    \ >= 0);\n        Fps result(this->begin(), this->begin() + std::min<int>(degree,\
    \ this->size()));\n        result.resize(degree);\n        return result;\n  \
    \  }\n\n    // Multiply modulo x^degree. Clip both operands before sizing the\
    \ transform.\n    Fps mul_trunc(const Fps& rhs, int degree = -1) const {\n   \
    \     assert(degree >= -1);\n        if (degree == -1) degree = int(this->size());\n\
    \        const int n = std::min(degree, int(this->size()));\n        const int\
    \ m = std::min(degree, int(rhs.size()));\n        if (!n || !m) return Fps(degree);\n\
    \        if (std::min(n, m) <= 32) {\n            Fps result(degree);\n      \
    \      for (int i = 0; i < n; ++i) {\n                for (int j = 0; j < std::min(m,\
    \ degree - i); ++j) {\n                    result[i + j] += (*this)[i] * rhs[j];\n\
    \                }\n            }\n            return result;\n        }\n   \
    \     Fps left, right;\n        if (n < int(this->size())) left = pre(n);\n  \
    \      if (this != &rhs && m < int(rhs.size())) right = rhs.pre(m);\n        const\
    \ Fps& a = left.empty() ? *this : left;\n        const Fps& b = this == &rhs ?\
    \ a : (right.empty() ? rhs : right);\n        Fps result = convolution(a, b);\n\
    \        result.resize(degree);\n        return result;\n    }\n\n    // Unlike\
    \ polynomial operator/, this computes the quotient at x = 0.\n    Fps div_series(const\
    \ Fps& rhs, int degree = -1) const {\n        assert(degree >= -1);\n        if\
    \ (degree == -1) degree = int(this->size());\n        if (!degree) return {};\n\
    \        assert(!rhs.empty() && rhs[0] != Mint(0));\n        if (this->empty())\
    \ return Fps(degree);\n        if (rhs.size() == 1) return pre(degree) / rhs[0];\n\
    \        return mul_trunc(rhs.inv(degree), degree);\n    }\n\n    // The following\
    \ updates keep the current precision. Descending order\n    // reads the original\
    \ coefficients, ascending order reads the quotient.\n    Fps& mul_sparse(const\
    \ SparseFormalPowerSeries<Mint>& terms) {\n        internal::assert_valid_sparse_fps(terms);\n\
    \        for (int i = int(this->size()) - 1; i >= 0; --i) {\n            Mint\
    \ value = 0;\n            for (const auto& [d, c] : terms) {\n               \
    \ if (d > i) break;\n                value += c * (*this)[i - d];\n          \
    \  }\n            (*this)[i] = value;\n        }\n        return *this;\n    }\n\
    \n    Fps& div_sparse(const SparseFormalPowerSeries<Mint>& terms) {\n        internal::assert_valid_sparse_fps(terms);\n\
    \        if (this->empty()) return *this;\n        assert(!terms.empty() && terms[0].first\
    \ == 0);\n        const Mint inverse = terms[0].second.inv();\n        for (int\
    \ i = 0; i < int(this->size()); ++i) {\n            Mint value = (*this)[i];\n\
    \            for (int j = 1; j < int(terms.size()) && terms[j].first <= i; ++j)\
    \ {\n                value -= terms[j].second * (*this)[i - terms[j].first];\n\
    \            }\n            (*this)[i] = value * inverse;\n        }\n       \
    \ return *this;\n    }\n\n    // Multiply or divide by 1 + a*x^k.\n    Fps& mul_binomial(int\
    \ k, Mint a = 1) {\n        assert(k >= 0);\n        if (!k) return *this *= Mint(1)\
    \ + a;\n        for (int i = int(this->size()) - 1; i >= k; --i) (*this)[i] +=\
    \ a * (*this)[i - k];\n        return *this;\n    }\n\n    Fps& div_binomial(int\
    \ k, Mint a = 1) {\n        assert(k >= 0);\n        if (!k && !this->empty())\
    \ return *this /= Mint(1) + a;\n        for (int i = k; i < int(this->size());\
    \ ++i) (*this)[i] -= a * (*this)[i - k];\n        return *this;\n    }\n\n   \
    \ Fps reversed(int size = -1) const {\n        Fps result = *this;\n        if\
    \ (size >= 0) result.resize(size);\n        std::reverse(result.begin(), result.end());\n\
    \        return result;\n    }\n\n    Fps& operator+=(const Fps& rhs) {\n    \
    \    if (this->size() < rhs.size()) this->resize(rhs.size());\n        for (int\
    \ i = 0; i < int(rhs.size()); i++) (*this)[i] += rhs[i];\n        return *this;\n\
    \    }\n\n    Fps& operator-=(const Fps& rhs) {\n        if (this->size() < rhs.size())\
    \ this->resize(rhs.size());\n        for (int i = 0; i < int(rhs.size()); i++)\
    \ (*this)[i] -= rhs[i];\n        return *this;\n    }\n\n    Fps& operator*=(const\
    \ Fps& rhs) {\n        std::vector<Mint> lhs(this->begin(), this->end());\n  \
    \      *this = convolution(lhs, rhs);\n        return *this;\n    }\n\n    Fps&\
    \ operator*=(Mint rhs) {\n        for (Mint& value : *this) value *= rhs;\n  \
    \      return *this;\n    }\n\n    Fps& operator/=(Mint rhs) {\n        return\
    \ *this *= rhs.inv();\n    }\n\n    Fps& operator<<=(int shift) {\n        assert(shift\
    \ >= 0);\n        this->insert(this->begin(), shift, Mint(0));\n        return\
    \ *this;\n    }\n\n    Fps& operator>>=(int shift) {\n        assert(shift >=\
    \ 0);\n        if (shift >= int(this->size())) {\n            this->clear();\n\
    \        } else {\n            this->erase(this->begin(), this->begin() + shift);\n\
    \        }\n        return *this;\n    }\n\n    Fps operator+() const {\n    \
    \    return *this;\n    }\n\n    Fps operator-() const {\n        Fps result =\
    \ *this;\n        for (Mint& value : result) value = Mint(0) - value;\n      \
    \  return result;\n    }\n\n    friend Fps operator+(Fps lhs, const Fps& rhs)\
    \ {\n        return lhs += rhs;\n    }\n\n    friend Fps operator-(Fps lhs, const\
    \ Fps& rhs) {\n        return lhs -= rhs;\n    }\n\n    friend Fps operator*(Fps\
    \ lhs, const Fps& rhs) {\n        return lhs *= rhs;\n    }\n\n    friend Fps\
    \ operator*(Fps lhs, Mint rhs) {\n        return lhs *= rhs;\n    }\n\n    friend\
    \ Fps operator*(Mint lhs, Fps rhs) {\n        return rhs *= lhs;\n    }\n\n  \
    \  friend Fps operator/(Fps lhs, Mint rhs) {\n        return lhs /= rhs;\n   \
    \ }\n\n    friend Fps operator<<(Fps lhs, int shift) {\n        return lhs <<=\
    \ shift;\n    }\n\n    friend Fps operator>>(Fps lhs, int shift) {\n        return\
    \ lhs >>= shift;\n    }\n\n    Fps derivative() const {\n        if (this->empty())\
    \ return {};\n        Fps result(this->size() - 1);\n        for (int i = 1; i\
    \ < int(this->size()); i++) result[i - 1] = (*this)[i] * Mint(i);\n        return\
    \ result;\n    }\n\n    Fps integral() const {\n        Fps result(this->size()\
    \ + 1);\n        if (this->empty()) return result;\n        assert(this->size()\
    \ < Mint::mod());\n\n        std::vector<Mint> inverse(this->size() + 1);\n  \
    \      inverse[1] = 1;\n        for (int i = 2; i <= int(this->size()); i++) {\n\
    \            inverse[i] = Mint(0) - Mint(Mint::mod() / uint32_t(i)) * inverse[Mint::mod()\
    \ % uint32_t(i)];\n        }\n        for (int i = 0; i < int(this->size()); i++)\
    \ result[i + 1] = (*this)[i] * inverse[i + 1];\n        return result;\n    }\n\
    \n    Mint evaluate(Mint x) const {\n        Mint result = 0;\n        for (auto\
    \ it = this->rbegin(); it != this->rend(); ++it) result = result * x + *it;\n\
    \        return result;\n    }\n\n    Fps inv(int degree = -1) const {\n     \
    \   if (degree < 0) degree = int(this->size());\n        assert(degree >= 0);\n\
    \        if (degree == 0) return {};\n        assert(!this->empty() && (*this)[0]\
    \ != Mint(0));\n\n        Fps result(1, (*this)[0].inv());\n        for (int size\
    \ = 1; size < degree; size <<= 1) {\n            const int next_size = std::min(size\
    \ << 1, degree);\n            const int transform_size = size << 1;\n        \
    \    if (size >= 32 && (Mint::mod() - 1) % uint32_t(transform_size) == 0) {\n\
    \                // Newton's g <- g(2-fg), restricted to the newly determined\n\
    \                // half.  Keeping g in the frequency domain avoids two general\n\
    \                // convolutions and their 2x larger padding.\n              \
    \  std::vector<Mint> transformed_f(transform_size);\n                std::copy_n(this->begin(),\
    \ std::min<int>(this->size(), next_size),\n                            transformed_f.begin());\n\
    \                std::vector<Mint> transformed_g(transform_size);\n          \
    \      std::copy(result.begin(), result.end(), transformed_g.begin());\n     \
    \           internal::ntt(transformed_f, false);\n                internal::ntt(transformed_g,\
    \ false);\n\n                std::vector<Mint> error(transform_size);\n      \
    \          for (int i = 0; i < transform_size; i++)\n                    error[i]\
    \ = transformed_f[i] * transformed_g[i];\n                internal::ntt(error,\
    \ true);\n                std::fill(error.begin(), error.begin() + size, Mint(0));\n\
    \                internal::ntt(error, false);\n                for (int i = 0;\
    \ i < transform_size; i++) error[i] *= transformed_g[i];\n                internal::ntt(error,\
    \ true);\n\n                result.resize(next_size);\n                for (int\
    \ i = size; i < next_size; i++) result[i] = Mint(0) - error[i];\n            \
    \    continue;\n            }\n            Fps product = this->pre(next_size)\
    \ * result;\n            product.resize(next_size);\n            for (Mint& value\
    \ : product) value = Mint(0) - value;\n            product[0] += Mint(2);\n  \
    \          result = (result * product).pre(next_size);\n        }\n        return\
    \ result.pre(degree);\n    }\n\n    Fps log(int degree = -1) const {\n       \
    \ if (degree < 0) degree = int(this->size());\n        assert(degree >= 0);\n\
    \        if (degree == 0) return {};\n        assert(!this->empty() && (*this)[0]\
    \ == Mint(1));\n        return derivative().div_series(*this, degree - 1).integral();\n\
    \    }\n\n    Fps exp(int degree = -1) const {\n        if (degree < 0) degree\
    \ = int(this->size());\n        assert(degree >= 0);\n        if (degree == 0)\
    \ return {};\n        assert(this->empty() || (*this)[0] == Mint(0));\n\n    \
    \    Fps result(1, Mint(1));\n        for (int size = 1; size < degree; size <<=\
    \ 1) {\n            const int next_size = std::min(size << 1, degree);\n     \
    \       Fps correction = this->pre(next_size) - result.log(next_size);\n     \
    \       correction[0] += Mint(1);\n            result = (result * correction).pre(next_size);\n\
    \        }\n        return result.pre(degree);\n    }\n\n    Fps pow(long long\
    \ exponent, int degree = -1) const {\n        if (degree < 0) degree = int(this->size());\n\
    \        assert(exponent >= 0 && degree >= 0);\n        if (degree == 0) return\
    \ {};\n        if (exponent == 0) {\n            Fps result(degree);\n       \
    \     result[0] = 1;\n            return result;\n        }\n\n        int first\
    \ = 0;\n        while (first < int(this->size()) && (*this)[first] == Mint(0))\
    \ first++;\n        if (first == int(this->size()) || first > (degree - 1) / exponent)\
    \ return Fps(degree);\n\n        const int shift = int(first * exponent);\n  \
    \      const Mint leading = (*this)[first];\n        Fps normalized = (*this >>\
    \ first) / leading;\n        Fps result = (normalized.log(degree - shift) * Mint(exponent)).exp(degree\
    \ - shift);\n        result *= leading.pow(exponent);\n        result <<= shift;\n\
    \        result.resize(degree);\n        return result;\n    }\n\n    std::optional<Fps>\
    \ sqrt(int degree = -1) const {\n        if (degree < 0) degree = int(this->size());\n\
    \        assert(degree >= 0);\n        if (degree == 0) return Fps();\n\n    \
    \    int first = 0;\n        while (first < int(this->size()) && (*this)[first]\
    \ == Mint(0)) first++;\n        if (first == int(this->size())) return Fps(degree);\n\
    \        if (first >= degree) return Fps(degree);\n        if (first & 1) return\
    \ std::nullopt;\n\n        const int shift = first / 2;\n        auto leading_root\
    \ = m1une::math::modular_square_root((*this)[first]);\n        if (!leading_root.has_value())\
    \ return std::nullopt;\n\n        const int result_degree = degree - shift;\n\
    \        Fps normalized = (*this >> first) / (*this)[first];\n        Fps result\
    \ = (normalized.log(result_degree) / Mint(2)).exp(result_degree);\n        result\
    \ *= *leading_root;\n        result <<= shift;\n        result.resize(degree);\n\
    \        return result;\n    }\n\n    std::pair<Fps, Fps> divmod(const Fps& divisor)\
    \ const {\n        Fps dividend = *this;\n        Fps normalized_divisor = divisor;\n\
    \        dividend.shrink();\n        normalized_divisor.shrink();\n        assert(!normalized_divisor.empty());\n\
    \n        if (dividend.size() < normalized_divisor.size()) return std::make_pair(Fps(),\
    \ dividend);\n        const int quotient_size = int(dividend.size() - normalized_divisor.size()\
    \ + 1);\n        Fps quotient =\n            (dividend.reversed().pre(quotient_size)\
    \ * normalized_divisor.reversed().inv(quotient_size))\n                .pre(quotient_size)\n\
    \                .reversed();\n        quotient.shrink();\n        Fps remainder\
    \ = dividend - normalized_divisor * quotient;\n        remainder.resize(normalized_divisor.size()\
    \ - 1);\n        remainder.shrink();\n        return std::make_pair(std::move(quotient),\
    \ std::move(remainder));\n    }\n\n    Fps& operator/=(const Fps& rhs) {\n   \
    \     *this = divmod(rhs).first;\n        return *this;\n    }\n\n    Fps& operator%=(const\
    \ Fps& rhs) {\n        *this = divmod(rhs).second;\n        return *this;\n  \
    \  }\n\n    friend Fps operator/(Fps lhs, const Fps& rhs) {\n        return lhs\
    \ /= rhs;\n    }\n\n    friend Fps operator%(Fps lhs, const Fps& rhs) {\n    \
    \    return lhs %= rhs;\n    }\n\n    Fps taylor_shift(Mint shift) const {\n \
    \       const int n = int(this->size());\n        if (n == 0) return {};\n   \
    \     assert(uint32_t(n) < Mint::mod());\n\n        std::vector<Mint> factorial(n,\
    \ Mint(1));\n        std::vector<Mint> inverse_factorial(n, Mint(1));\n      \
    \  for (int i = 1; i < n; i++) factorial[i] = factorial[i - 1] * Mint(i);\n  \
    \      inverse_factorial[n - 1] = factorial[n - 1].inv();\n        for (int i\
    \ = n - 1; i > 0; i--) inverse_factorial[i - 1] = inverse_factorial[i] * Mint(i);\n\
    \n        Fps left(n);\n        Fps right(n);\n        Mint power = 1;\n     \
    \   for (int i = 0; i < n; i++) {\n            left[n - 1 - i] = (*this)[i] *\
    \ factorial[i];\n            right[i] = power * inverse_factorial[i];\n      \
    \      power *= shift;\n        }\n        Fps product = left * right;\n     \
    \   Fps result(n);\n        for (int i = 0; i < n; i++) result[i] = product[n\
    \ - 1 - i] * inverse_factorial[i];\n        return result;\n    }\n};\n\n}  //\
    \ namespace fps\n}  // namespace m1une\n\n\n#line 12 \"math/fps/exponential_generating_function.hpp\"\
    \n\nnamespace m1une::fps {\n\n// Change between a sequence a[n] and the ordinary\
    \ coefficients of its\n// exponential generating function sum a[n] x^n / n!.\n\
    template <class Mint>\nFormalPowerSeries<Mint> to_egf(std::vector<Mint> values,\n\
    \                               const math::Combinatorics<Mint>& comb) {\n   \
    \ assert(values.size() <= std::size_t(comb.maximum()) + 1);\n    for (int i =\
    \ 0; i < int(values.size()); ++i) values[i] *= comb.inverse_factorial(i);\n  \
    \  return FormalPowerSeries<Mint>(std::move(values));\n}\n\ntemplate <class Mint>\n\
    FormalPowerSeries<Mint> to_egf(std::vector<Mint> values) {\n    assert(values.size()\
    \ <= Mint::mod());\n    Mint factorial = 1;\n    for (int i = 2; i < int(values.size());\
    \ ++i) factorial *= Mint(i);\n    Mint inverse = factorial.inv();\n    for (int\
    \ i = int(values.size()) - 1; i >= 2; --i) {\n        values[i] *= inverse;\n\
    \        inverse *= Mint(i);\n    }\n    return FormalPowerSeries<Mint>(std::move(values));\n\
    }\n\ntemplate <class Mint>\nstd::vector<Mint> from_egf(std::vector<Mint> coefficients,\n\
    \                           const math::Combinatorics<Mint>& comb) {\n    assert(coefficients.size()\
    \ <= std::size_t(comb.maximum()) + 1);\n    for (int i = 0; i < int(coefficients.size());\
    \ ++i) coefficients[i] *= comb.factorial(i);\n    return coefficients;\n}\n\n\
    template <class Mint>\nstd::vector<Mint> from_egf(std::vector<Mint> coefficients)\
    \ {\n    assert(coefficients.size() <= Mint::mod());\n    Mint factorial = 1;\n\
    \    for (int i = 2; i < int(coefficients.size()); ++i) {\n        factorial *=\
    \ Mint(i);\n        coefficients[i] *= factorial;\n    }\n    return coefficients;\n\
    }\n\n// c[k] = sum_i binom(k,i) a[i] b[k-i].\ntemplate <class Mint>\nstd::vector<Mint>\
    \ binomial_convolution(std::vector<Mint> a, std::vector<Mint> b) {\n    if (a.empty()\
    \ || b.empty()) return {};\n    assert(a.size() + b.size() - 1 <= Mint::mod());\n\
    \    auto left = to_egf(std::move(a));\n    auto right = to_egf(std::move(b));\n\
    \    return from_egf(m1une::fps::convolution(left, right));\n}\n\n// b[n] = sum_i\
    \ binom(n,i) a[i] shift^(n-i). Multiply the EGF by exp(shift*x).\ntemplate <class\
    \ Mint>\nstd::vector<Mint> binomial_transform(std::vector<Mint> values,\n    \
    \                                  std::type_identity_t<Mint> shift = 1) {\n \
    \   assert(values.size() <= Mint::mod());\n    if (values.size() < 2 || shift\
    \ == Mint(0)) return values;\n    std::vector<Mint> powers(values.size(), Mint(1));\n\
    \    for (int i = 1; i < int(powers.size()); ++i) powers[i] = powers[i - 1] *\
    \ shift;\n    auto f = to_egf(std::move(values));\n    return from_egf(f.mul_trunc(to_egf(std::move(powers))));\n\
    }\n\ntemplate <class Mint>\nstd::vector<Mint> inverse_binomial_transform(std::vector<Mint>\
    \ values,\n                                              std::type_identity_t<Mint>\
    \ shift = 1) {\n    return binomial_transform(std::move(values), Mint(0) - shift);\n\
    }\n\n}  // namespace m1une::fps\n\n\n#line 14 \"graph/counting.hpp\"\n\nnamespace\
    \ m1une {\nnamespace graph {\n\nnamespace graph_counting_detail {\n\ntemplate\
    \ <class Mint>\nusing Fps = fps::FormalPowerSeries<Mint>;\n\ntemplate <class Mint>\n\
    void assert_maximum(int maximum) {\n    assert(maximum >= 0);\n    assert(static_cast<uint64_t>(maximum)\
    \ < Mint::mod());\n}\n\ntemplate <class Mint>\nMint inverse_two() {\n    assert(Mint::mod()\
    \ != 2);\n    return Mint(2).inv();\n}\n\ntemplate <class Mint>\nstd::vector<Mint>\
    \ two_to_binom2(int maximum) {\n    std::vector<Mint> result(maximum + 1);\n \
    \   result[0] = 1;\n    Mint multiplier = 1;\n    for (int n = 1; n <= maximum;\
    \ n++) {\n        result[n] = result[n - 1] * multiplier;\n        multiplier\
    \ += multiplier;\n    }\n    return result;\n}\n\ntemplate <class Mint>\nFps<Mint>\
    \ colored_bipartite_egf(\n    int maximum,\n    const math::Combinatorics<Mint>&\
    \ combinations\n) {\n    const Mint half = inverse_two<Mint>();\n\n    Fps<Mint>\
    \ kernel(maximum + 1);\n    kernel[0] = 1;\n    Mint multiplier = 1;\n    for\
    \ (int i = 1; i <= maximum; i++) {\n        kernel[i] = kernel[i - 1] * multiplier;\n\
    \        multiplier *= half;\n    }\n    for (int i = 0; i <= maximum; i++) {\n\
    \        kernel[i] *= combinations.inverse_factorial(i);\n    }\n\n    Fps<Mint>\
    \ result = (kernel * kernel).pre(maximum + 1);\n    std::vector<Mint> edge_powers\
    \ = two_to_binom2<Mint>(maximum);\n    for (int i = 0; i <= maximum; i++) result[i]\
    \ *= edge_powers[i];\n    return result;\n}\n\n}  // namespace graph_counting_detail\n\
    \ntemplate <class Mint>\nstd::vector<Mint> count_labeled_undirected_graphs(int\
    \ maximum) {\n    graph_counting_detail::assert_maximum<Mint>(maximum);\n    return\
    \ graph_counting_detail::two_to_binom2<Mint>(maximum);\n}\n\ntemplate <class Mint>\n\
    std::vector<Mint> count_labeled_connected_graphs(int maximum) {\n    graph_counting_detail::assert_maximum<Mint>(maximum);\n\
    \    math::Combinatorics<Mint> combinations(maximum);\n\n    graph_counting_detail::Fps<Mint>\
    \ egf =\n        fps::to_egf(count_labeled_undirected_graphs<Mint>(maximum), combinations);\n\
    \    egf = egf.log(maximum + 1);\n    return fps::from_egf(std::move(egf), combinations);\n\
    }\n\ntemplate <class Mint>\nstd::vector<Mint> count_labeled_trees(int maximum)\
    \ {\n    graph_counting_detail::assert_maximum<Mint>(maximum);\n\n    std::vector<Mint>\
    \ result(maximum + 1);\n    for (int n = 1; n <= maximum; n++) {\n        result[n]\
    \ = (n == 1 ? Mint(1) : Mint(n).pow(n - 2));\n    }\n    return result;\n}\n\n\
    template <class Mint>\nstd::vector<Mint> count_labeled_forests(int maximum) {\n\
    \    graph_counting_detail::assert_maximum<Mint>(maximum);\n    math::Combinatorics<Mint>\
    \ combinations(maximum);\n\n    graph_counting_detail::Fps<Mint> egf =\n     \
    \   fps::to_egf(count_labeled_trees<Mint>(maximum), combinations);\n    egf =\
    \ egf.exp(maximum + 1);\n    return fps::from_egf(std::move(egf), combinations);\n\
    }\n\ntemplate <class Mint>\nstd::vector<Mint> count_labeled_unicyclic_connected_graphs(int\
    \ maximum) {\n    graph_counting_detail::assert_maximum<Mint>(maximum);\n    math::Combinatorics<Mint>\
    \ combinations(maximum);\n    using Fps = graph_counting_detail::Fps<Mint>;\n\n\
    \    Fps rooted_tree_egf(maximum + 1);\n    for (int n = 1; n <= maximum; n++)\
    \ {\n        rooted_tree_egf[n] =\n            Mint(n).pow(n - 1) * combinations.inverse_factorial(n);\n\
    \    }\n\n    Fps one_minus_rooted(maximum + 1);\n    one_minus_rooted[0] = 1;\n\
    \    for (int i = 1; i <= maximum; i++) {\n        one_minus_rooted[i] = Mint(0)\
    \ - rooted_tree_egf[i];\n    }\n\n    Fps egf = one_minus_rooted.log(maximum +\
    \ 1);\n    for (Mint& coefficient : egf) coefficient = Mint(0) - coefficient;\n\
    \    egf -= rooted_tree_egf;\n    egf -= ((rooted_tree_egf * rooted_tree_egf).pre(maximum\
    \ + 1) *\n            graph_counting_detail::inverse_two<Mint>());\n    egf *=\
    \ graph_counting_detail::inverse_two<Mint>();\n    return fps::from_egf(std::move(egf),\
    \ combinations);\n}\n\ntemplate <class Mint>\nstd::vector<Mint> count_labeled_connected_eulerian_graphs(int\
    \ maximum) {\n    graph_counting_detail::assert_maximum<Mint>(maximum);\n    math::Combinatorics<Mint>\
    \ combinations(maximum);\n\n    std::vector<Mint> all_even(maximum + 1);\n   \
    \ all_even[0] = 1;\n    if (maximum >= 1) {\n        std::vector<Mint> shifted\
    \ = count_labeled_undirected_graphs<Mint>(maximum - 1);\n        for (int n =\
    \ 1; n <= maximum; n++) all_even[n] = shifted[n - 1];\n    }\n\n    graph_counting_detail::Fps<Mint>\
    \ egf =\n        fps::to_egf(std::move(all_even), combinations);\n    egf = egf.log(maximum\
    \ + 1);\n    return fps::from_egf(std::move(egf), combinations);\n}\n\ntemplate\
    \ <class Mint>\nstd::vector<Mint> count_labeled_connected_bipartite_graphs(int\
    \ maximum) {\n    graph_counting_detail::assert_maximum<Mint>(maximum);\n    math::Combinatorics<Mint>\
    \ combinations(maximum);\n\n    graph_counting_detail::Fps<Mint> egf =\n     \
    \   graph_counting_detail::colored_bipartite_egf(maximum, combinations).log(maximum\
    \ + 1);\n    egf *= graph_counting_detail::inverse_two<Mint>();\n    return fps::from_egf(std::move(egf),\
    \ combinations);\n}\n\ntemplate <class Mint>\nstd::vector<Mint> count_labeled_bipartite_graphs(int\
    \ maximum) {\n    graph_counting_detail::assert_maximum<Mint>(maximum);\n    math::Combinatorics<Mint>\
    \ combinations(maximum);\n\n    std::optional<graph_counting_detail::Fps<Mint>>\
    \ egf =\n        graph_counting_detail::colored_bipartite_egf(maximum, combinations).sqrt(maximum\
    \ + 1);\n    assert(egf.has_value());\n    return fps::from_egf(std::move(*egf),\
    \ combinations);\n}\n\ntemplate <class Mint>\nstd::vector<Mint> count_labeled_directed_graphs(int\
    \ maximum) {\n    graph_counting_detail::assert_maximum<Mint>(maximum);\n\n  \
    \  std::vector<Mint> result(maximum + 1);\n    result[0] = 1;\n    Mint multiplier\
    \ = 1;\n    const Mint four = 4;\n    for (int n = 1; n <= maximum; n++) {\n \
    \       result[n] = result[n - 1] * multiplier;\n        multiplier *= four;\n\
    \    }\n    return result;\n}\n\ntemplate <class Mint>\nstd::vector<Mint> count_labeled_dags(int\
    \ maximum) {\n    graph_counting_detail::assert_maximum<Mint>(maximum);\n    math::Combinatorics<Mint>\
    \ combinations(maximum);\n    using Fps = graph_counting_detail::Fps<Mint>;\n\n\
    \    Fps denominator(maximum + 1);\n    Mint multiplier = 1;\n    const Mint half\
    \ = graph_counting_detail::inverse_two<Mint>();\n    denominator[0] = 1;\n   \
    \ for (int n = 1; n <= maximum; n++) {\n        denominator[n] = denominator[n\
    \ - 1] * multiplier;\n        multiplier *= half;\n    }\n    for (int n = 0;\
    \ n <= maximum; n++) {\n        denominator[n] *= combinations.inverse_factorial(n);\n\
    \        if (n & 1) denominator[n] = Mint(0) - denominator[n];\n    }\n\n    Fps\
    \ egf = denominator.inv(maximum + 1);\n    std::vector<Mint> edge_powers = graph_counting_detail::two_to_binom2<Mint>(maximum);\n\
    \    for (int n = 0; n <= maximum; n++) {\n        egf[n] *= combinations.factorial(n)\
    \ * edge_powers[n];\n    }\n    return egf;\n}\n\ntemplate <class Mint>\nstd::vector<Mint>\
    \ count_labeled_strongly_connected_digraphs(int maximum) {\n    graph_counting_detail::assert_maximum<Mint>(maximum);\n\
    \    math::Combinatorics<Mint> combinations(maximum);\n\n    graph_counting_detail::Fps<Mint>\
    \ egf(maximum + 1);\n    std::vector<Mint> edge_powers = graph_counting_detail::two_to_binom2<Mint>(maximum);\n\
    \    for (int n = 0; n <= maximum; n++) {\n        egf[n] = edge_powers[n] * combinations.inverse_factorial(n);\n\
    \    }\n\n    egf = egf.inv(maximum + 1);\n    for (int n = 0; n <= maximum; n++)\
    \ egf[n] *= edge_powers[n];\n    egf = egf.log(maximum + 1);\n    for (int n =\
    \ 0; n <= maximum; n++) {\n        egf[n] = Mint(0) - egf[n] * combinations.factorial(n);\n\
    \    }\n    return egf;\n}\n\ntemplate <class Mint>\nstd::vector<Mint> count_labeled_tournaments(int\
    \ maximum) {\n    return count_labeled_undirected_graphs<Mint>(maximum);\n}\n\n\
    template <class Mint>\nstd::vector<Mint> count_labeled_strongly_connected_tournaments(int\
    \ maximum) {\n    graph_counting_detail::assert_maximum<Mint>(maximum);\n    math::Combinatorics<Mint>\
    \ combinations(maximum);\n\n    graph_counting_detail::Fps<Mint> egf =\n     \
    \   fps::to_egf(count_labeled_tournaments<Mint>(maximum), combinations);\n   \
    \ egf = egf.inv(maximum + 1);\n    if (!egf.empty()) egf[0] = 0;\n    for (int\
    \ n = 0; n <= maximum; n++) {\n        egf[n] = Mint(0) - egf[n] * combinations.factorial(n);\n\
    \    }\n    return egf;\n}\n\ntemplate <class Mint>\nstd::vector<Mint> count_unlabeled_rooted_trees(int\
    \ maximum) {\n    graph_counting_detail::assert_maximum<Mint>(maximum);\n\n  \
    \  std::vector<Mint> result(maximum + 1);\n    if (maximum == 0) return result;\n\
    \n    std::vector<Mint> divisor_sum(maximum + 1);\n    result[1] = 1;\n    for\
    \ (int multiple = 1; multiple <= maximum; multiple++) {\n        divisor_sum[multiple]\
    \ += result[1];\n    }\n\n    for (int n = 1; n < maximum; n++) {\n        Mint\
    \ sum = 0;\n        for (int i = 1; i <= n; i++) {\n            sum += divisor_sum[i]\
    \ * result[n - i + 1];\n        }\n        result[n + 1] = sum / Mint(n);\n\n\
    \        const int size = n + 1;\n        const Mint contribution = Mint(size)\
    \ * result[size];\n        for (int multiple = size; multiple <= maximum; multiple\
    \ += size) {\n            divisor_sum[multiple] += contribution;\n        }\n\
    \    }\n    return result;\n}\n\ntemplate <class Mint>\nstd::vector<Mint> count_unlabeled_trees(int\
    \ maximum) {\n    graph_counting_detail::assert_maximum<Mint>(maximum);\n    using\
    \ Fps = graph_counting_detail::Fps<Mint>;\n\n    Fps rooted = count_unlabeled_rooted_trees<Mint>(maximum);\n\
    \    Fps rooted_square = (rooted * rooted).pre(maximum + 1);\n    const Mint half\
    \ = graph_counting_detail::inverse_two<Mint>();\n\n    std::vector<Mint> result(maximum\
    \ + 1);\n    for (int n = 1; n <= maximum; n++) {\n        result[n] = rooted[n]\
    \ - rooted_square[n] * half;\n        if ((n & 1) == 0) result[n] += rooted[n\
    \ / 2] * half;\n    }\n    return result;\n}\n\n}  // namespace graph\n}  // namespace\
    \ m1une\n\n\n#line 11 \"verify/graph/graph_counting.test.cpp\"\n\nusing mint =\
    \ m1une::math::modint998244353;\n\nvoid assert_prefix(const std::vector<mint>&\
    \ actual, const std::vector<long long>& expected) {\n    assert(int(actual.size())\
    \ >= int(expected.size()));\n    for (int i = 0; i < int(expected.size()); i++)\
    \ {\n        assert(actual[i] == mint(expected[i]));\n    }\n}\n\nstruct Dsu {\n\
    \    std::vector<int> parent;\n\n    explicit Dsu(int n) : parent(n) {\n     \
    \   std::iota(parent.begin(), parent.end(), 0);\n    }\n\n    int leader(int v)\
    \ {\n        if (parent[v] == v) return v;\n        return parent[v] = leader(parent[v]);\n\
    \    }\n\n    bool merge(int a, int b) {\n        a = leader(a);\n        b =\
    \ leader(b);\n        if (a == b) return false;\n        parent[b] = a;\n    \
    \    return true;\n    }\n};\n\nstruct UndirectedBrute {\n    long long all =\
    \ 0;\n    long long connected = 0;\n    long long tree = 0;\n    long long forest\
    \ = 0;\n    long long unicyclic_connected = 0;\n    long long connected_eulerian\
    \ = 0;\n    long long bipartite = 0;\n    long long connected_bipartite = 0;\n\
    };\n\nbool is_bipartite(int n, const std::vector<std::vector<int>>& adjacency)\
    \ {\n    std::vector<int> color(n, -1);\n    for (int start = 0; start < n; start++)\
    \ {\n        if (color[start] != -1) continue;\n        color[start] = 0;\n  \
    \      std::vector<int> stack;\n        stack.push_back(start);\n        while\
    \ (!stack.empty()) {\n            int v = stack.back();\n            stack.pop_back();\n\
    \            for (int to : adjacency[v]) {\n                if (color[to] == -1)\
    \ {\n                    color[to] = color[v] ^ 1;\n                    stack.push_back(to);\n\
    \                } else if (color[to] == color[v]) {\n                    return\
    \ false;\n                }\n            }\n        }\n    }\n    return true;\n\
    }\n\nUndirectedBrute brute_undirected(int n) {\n    std::vector<std::pair<int,\
    \ int>> edges;\n    for (int i = 0; i < n; i++) {\n        for (int j = i + 1;\
    \ j < n; j++) edges.emplace_back(i, j);\n    }\n\n    UndirectedBrute result;\n\
    \    const int total = 1 << int(edges.size());\n    for (int mask = 0; mask <\
    \ total; mask++) {\n        result.all++;\n\n        Dsu dsu(n);\n        std::vector<int>\
    \ degree(n);\n        std::vector<std::vector<int>> adjacency(n);\n        bool\
    \ acyclic = true;\n        int edge_count = 0;\n        for (int bit = 0; bit\
    \ < int(edges.size()); bit++) {\n            if (((mask >> bit) & 1) == 0) continue;\n\
    \            const auto [u, v] = edges[bit];\n            edge_count++;\n    \
    \        degree[u]++;\n            degree[v]++;\n            adjacency[u].push_back(v);\n\
    \            adjacency[v].push_back(u);\n            if (!dsu.merge(u, v)) acyclic\
    \ = false;\n        }\n\n        int components = n;\n        for (int i = 0;\
    \ i < n; i++) {\n            if (dsu.leader(i) != i) components--;\n        }\n\
    \        const bool connected = n > 0 && components == 1;\n        const bool\
    \ bipartite = is_bipartite(n, adjacency);\n        const bool all_even =\n   \
    \         std::all_of(degree.begin(), degree.end(), [](int x) { return x % 2 ==\
    \ 0; });\n\n        if (connected) result.connected++;\n        if (n > 0 && connected\
    \ && edge_count == n - 1) result.tree++;\n        if (acyclic) result.forest++;\n\
    \        if (connected && edge_count == n) result.unicyclic_connected++;\n   \
    \     if (connected && all_even) result.connected_eulerian++;\n        if (bipartite)\
    \ result.bipartite++;\n        if (connected && bipartite) result.connected_bipartite++;\n\
    \    }\n    return result;\n}\n\nstruct DirectedBrute {\n    long long all = 0;\n\
    \    long long dag = 0;\n    long long strongly_connected = 0;\n};\n\nDirectedBrute\
    \ brute_directed(int n) {\n    std::vector<std::pair<int, int>> edges;\n    for\
    \ (int i = 0; i < n; i++) {\n        for (int j = 0; j < n; j++) {\n         \
    \   if (i != j) edges.emplace_back(i, j);\n        }\n    }\n\n    DirectedBrute\
    \ result;\n    const int total = 1 << int(edges.size());\n    for (int mask =\
    \ 0; mask < total; mask++) {\n        result.all++;\n        std::vector<std::vector<int>>\
    \ reach(n, std::vector<int>(n));\n        for (int bit = 0; bit < int(edges.size());\
    \ bit++) {\n            if (((mask >> bit) & 1) == 0) continue;\n            const\
    \ auto [from, to] = edges[bit];\n            reach[from][to] = 1;\n        }\n\
    \n        for (int k = 0; k < n; k++) {\n            for (int i = 0; i < n; i++)\
    \ {\n                if (!reach[i][k]) continue;\n                for (int j =\
    \ 0; j < n; j++) reach[i][j] = reach[i][j] || reach[k][j];\n            }\n  \
    \      }\n\n        bool dag = true;\n        for (int i = 0; i < n; i++) dag\
    \ = dag && !reach[i][i];\n\n        bool strongly_connected = n > 0;\n       \
    \ for (int i = 0; i < n; i++) {\n            for (int j = 0; j < n; j++) {\n \
    \               if (i != j && !reach[i][j]) strongly_connected = false;\n    \
    \        }\n        }\n\n        if (dag) result.dag++;\n        if (strongly_connected)\
    \ result.strongly_connected++;\n    }\n    return result;\n}\n\nstruct TournamentBrute\
    \ {\n    long long all = 0;\n    long long strongly_connected = 0;\n};\n\nTournamentBrute\
    \ brute_tournament(int n) {\n    std::vector<std::pair<int, int>> pairs;\n   \
    \ for (int i = 0; i < n; i++) {\n        for (int j = i + 1; j < n; j++) pairs.emplace_back(i,\
    \ j);\n    }\n\n    TournamentBrute result;\n    const int total = 1 << int(pairs.size());\n\
    \    for (int mask = 0; mask < total; mask++) {\n        result.all++;\n     \
    \   std::vector<std::vector<int>> reach(n, std::vector<int>(n));\n        for\
    \ (int bit = 0; bit < int(pairs.size()); bit++) {\n            const auto [u,\
    \ v] = pairs[bit];\n            if ((mask >> bit) & 1) {\n                reach[u][v]\
    \ = 1;\n            } else {\n                reach[v][u] = 1;\n            }\n\
    \        }\n        for (int k = 0; k < n; k++) {\n            for (int i = 0;\
    \ i < n; i++) {\n                if (!reach[i][k]) continue;\n               \
    \ for (int j = 0; j < n; j++) reach[i][j] = reach[i][j] || reach[k][j];\n    \
    \        }\n        }\n\n        bool strongly_connected = n > 0;\n        for\
    \ (int i = 0; i < n; i++) {\n            for (int j = 0; j < n; j++) {\n     \
    \           if (i != j && !reach[i][j]) strongly_connected = false;\n        \
    \    }\n        }\n        if (strongly_connected) result.strongly_connected++;\n\
    \    }\n    return result;\n}\n\nvoid test_undirected_counts() {\n    const int\
    \ maximum = 5;\n    const auto all = m1une::graph::count_labeled_undirected_graphs<mint>(maximum);\n\
    \    const auto connected = m1une::graph::count_labeled_connected_graphs<mint>(maximum);\n\
    \    const auto trees = m1une::graph::count_labeled_trees<mint>(maximum);\n  \
    \  const auto forests = m1une::graph::count_labeled_forests<mint>(maximum);\n\
    \    const auto unicyclic =\n        m1une::graph::count_labeled_unicyclic_connected_graphs<mint>(maximum);\n\
    \    const auto eulerian =\n        m1une::graph::count_labeled_connected_eulerian_graphs<mint>(maximum);\n\
    \    const auto bipartite = m1une::graph::count_labeled_bipartite_graphs<mint>(maximum);\n\
    \    const auto connected_bipartite =\n        m1une::graph::count_labeled_connected_bipartite_graphs<mint>(maximum);\n\
    \n    for (int n = 0; n <= maximum; n++) {\n        const UndirectedBrute brute\
    \ = brute_undirected(n);\n        assert(all[n] == mint(brute.all));\n       \
    \ assert(connected[n] == mint(brute.connected));\n        assert(trees[n] == mint(brute.tree));\n\
    \        assert(forests[n] == mint(brute.forest));\n        assert(unicyclic[n]\
    \ == mint(brute.unicyclic_connected));\n        assert(eulerian[n] == mint(brute.connected_eulerian));\n\
    \        assert(bipartite[n] == mint(brute.bipartite));\n        assert(connected_bipartite[n]\
    \ == mint(brute.connected_bipartite));\n    }\n\n    assert_prefix(connected,\
    \ std::vector<long long>{0, 1, 1, 4, 38, 728});\n    assert_prefix(forests, std::vector<long\
    \ long>{1, 1, 2, 7, 38, 291});\n    assert_prefix(unicyclic, std::vector<long\
    \ long>{0, 0, 0, 1, 15, 222});\n    assert_prefix(eulerian, std::vector<long long>{0,\
    \ 1, 0, 1, 3, 38});\n    assert_prefix(bipartite, std::vector<long long>{1, 1,\
    \ 2, 7, 41, 376});\n    assert_prefix(connected_bipartite, std::vector<long long>{0,\
    \ 1, 1, 3, 19, 195});\n}\n\nvoid test_directed_counts() {\n    const int maximum\
    \ = 4;\n    const auto all = m1une::graph::count_labeled_directed_graphs<mint>(maximum);\n\
    \    const auto dags = m1une::graph::count_labeled_dags<mint>(maximum);\n    const\
    \ auto strongly_connected =\n        m1une::graph::count_labeled_strongly_connected_digraphs<mint>(maximum);\n\
    \n    for (int n = 0; n <= maximum; n++) {\n        const DirectedBrute brute\
    \ = brute_directed(n);\n        assert(all[n] == mint(brute.all));\n        assert(dags[n]\
    \ == mint(brute.dag));\n        assert(strongly_connected[n] == mint(brute.strongly_connected));\n\
    \    }\n\n    assert_prefix(all, std::vector<long long>{1, 1, 4, 64, 4096});\n\
    \    assert_prefix(dags, std::vector<long long>{1, 1, 3, 25, 543});\n    assert_prefix(strongly_connected,\
    \ std::vector<long long>{0, 1, 1, 18, 1606});\n}\n\nvoid test_tournament_counts()\
    \ {\n    const int maximum = 5;\n    const auto all = m1une::graph::count_labeled_tournaments<mint>(maximum);\n\
    \    const auto strongly_connected =\n        m1une::graph::count_labeled_strongly_connected_tournaments<mint>(maximum);\n\
    \n    for (int n = 0; n <= maximum; n++) {\n        const TournamentBrute brute\
    \ = brute_tournament(n);\n        assert(all[n] == mint(brute.all));\n       \
    \ assert(strongly_connected[n] == mint(brute.strongly_connected));\n    }\n\n\
    \    assert_prefix(all, std::vector<long long>{1, 1, 2, 8, 64, 1024});\n    assert_prefix(strongly_connected,\
    \ std::vector<long long>{0, 1, 0, 2, 24, 544});\n}\n\nvoid test_unlabeled_trees()\
    \ {\n    const auto rooted = m1une::graph::count_unlabeled_rooted_trees<mint>(12);\n\
    \    const auto unrooted = m1une::graph::count_unlabeled_trees<mint>(12);\n\n\
    \    assert_prefix(rooted, std::vector<long long>{0, 1, 1, 2, 4, 9, 20, 48, 115});\n\
    \    assert_prefix(unrooted, std::vector<long long>{0, 1, 1, 1, 2, 3, 6, 11, 23,\
    \ 47, 106});\n}\n\nint main() {\n    m1une::utilities::FastInput fast_input;\n\
    \    m1une::utilities::FastOutput fast_output;\n\n    test_undirected_counts();\n\
    \    test_directed_counts();\n    test_tournament_counts();\n    test_unlabeled_trees();\n\
    \n    long long a, b;\n    fast_input >> a >> b;\n    fast_output << a + b <<\
    \ '\\n';\n    return 0;\n}\n\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/aplusb\"\n\n#include <algorithm>\n\
    #include <cassert>\n#include \"../../utilities/fast_io.hpp\"\n#include <numeric>\n\
    #include <vector>\n\n#include \"../../graph/counting.hpp\"\n#include \"../../math/modint.hpp\"\
    \n\nusing mint = m1une::math::modint998244353;\n\nvoid assert_prefix(const std::vector<mint>&\
    \ actual, const std::vector<long long>& expected) {\n    assert(int(actual.size())\
    \ >= int(expected.size()));\n    for (int i = 0; i < int(expected.size()); i++)\
    \ {\n        assert(actual[i] == mint(expected[i]));\n    }\n}\n\nstruct Dsu {\n\
    \    std::vector<int> parent;\n\n    explicit Dsu(int n) : parent(n) {\n     \
    \   std::iota(parent.begin(), parent.end(), 0);\n    }\n\n    int leader(int v)\
    \ {\n        if (parent[v] == v) return v;\n        return parent[v] = leader(parent[v]);\n\
    \    }\n\n    bool merge(int a, int b) {\n        a = leader(a);\n        b =\
    \ leader(b);\n        if (a == b) return false;\n        parent[b] = a;\n    \
    \    return true;\n    }\n};\n\nstruct UndirectedBrute {\n    long long all =\
    \ 0;\n    long long connected = 0;\n    long long tree = 0;\n    long long forest\
    \ = 0;\n    long long unicyclic_connected = 0;\n    long long connected_eulerian\
    \ = 0;\n    long long bipartite = 0;\n    long long connected_bipartite = 0;\n\
    };\n\nbool is_bipartite(int n, const std::vector<std::vector<int>>& adjacency)\
    \ {\n    std::vector<int> color(n, -1);\n    for (int start = 0; start < n; start++)\
    \ {\n        if (color[start] != -1) continue;\n        color[start] = 0;\n  \
    \      std::vector<int> stack;\n        stack.push_back(start);\n        while\
    \ (!stack.empty()) {\n            int v = stack.back();\n            stack.pop_back();\n\
    \            for (int to : adjacency[v]) {\n                if (color[to] == -1)\
    \ {\n                    color[to] = color[v] ^ 1;\n                    stack.push_back(to);\n\
    \                } else if (color[to] == color[v]) {\n                    return\
    \ false;\n                }\n            }\n        }\n    }\n    return true;\n\
    }\n\nUndirectedBrute brute_undirected(int n) {\n    std::vector<std::pair<int,\
    \ int>> edges;\n    for (int i = 0; i < n; i++) {\n        for (int j = i + 1;\
    \ j < n; j++) edges.emplace_back(i, j);\n    }\n\n    UndirectedBrute result;\n\
    \    const int total = 1 << int(edges.size());\n    for (int mask = 0; mask <\
    \ total; mask++) {\n        result.all++;\n\n        Dsu dsu(n);\n        std::vector<int>\
    \ degree(n);\n        std::vector<std::vector<int>> adjacency(n);\n        bool\
    \ acyclic = true;\n        int edge_count = 0;\n        for (int bit = 0; bit\
    \ < int(edges.size()); bit++) {\n            if (((mask >> bit) & 1) == 0) continue;\n\
    \            const auto [u, v] = edges[bit];\n            edge_count++;\n    \
    \        degree[u]++;\n            degree[v]++;\n            adjacency[u].push_back(v);\n\
    \            adjacency[v].push_back(u);\n            if (!dsu.merge(u, v)) acyclic\
    \ = false;\n        }\n\n        int components = n;\n        for (int i = 0;\
    \ i < n; i++) {\n            if (dsu.leader(i) != i) components--;\n        }\n\
    \        const bool connected = n > 0 && components == 1;\n        const bool\
    \ bipartite = is_bipartite(n, adjacency);\n        const bool all_even =\n   \
    \         std::all_of(degree.begin(), degree.end(), [](int x) { return x % 2 ==\
    \ 0; });\n\n        if (connected) result.connected++;\n        if (n > 0 && connected\
    \ && edge_count == n - 1) result.tree++;\n        if (acyclic) result.forest++;\n\
    \        if (connected && edge_count == n) result.unicyclic_connected++;\n   \
    \     if (connected && all_even) result.connected_eulerian++;\n        if (bipartite)\
    \ result.bipartite++;\n        if (connected && bipartite) result.connected_bipartite++;\n\
    \    }\n    return result;\n}\n\nstruct DirectedBrute {\n    long long all = 0;\n\
    \    long long dag = 0;\n    long long strongly_connected = 0;\n};\n\nDirectedBrute\
    \ brute_directed(int n) {\n    std::vector<std::pair<int, int>> edges;\n    for\
    \ (int i = 0; i < n; i++) {\n        for (int j = 0; j < n; j++) {\n         \
    \   if (i != j) edges.emplace_back(i, j);\n        }\n    }\n\n    DirectedBrute\
    \ result;\n    const int total = 1 << int(edges.size());\n    for (int mask =\
    \ 0; mask < total; mask++) {\n        result.all++;\n        std::vector<std::vector<int>>\
    \ reach(n, std::vector<int>(n));\n        for (int bit = 0; bit < int(edges.size());\
    \ bit++) {\n            if (((mask >> bit) & 1) == 0) continue;\n            const\
    \ auto [from, to] = edges[bit];\n            reach[from][to] = 1;\n        }\n\
    \n        for (int k = 0; k < n; k++) {\n            for (int i = 0; i < n; i++)\
    \ {\n                if (!reach[i][k]) continue;\n                for (int j =\
    \ 0; j < n; j++) reach[i][j] = reach[i][j] || reach[k][j];\n            }\n  \
    \      }\n\n        bool dag = true;\n        for (int i = 0; i < n; i++) dag\
    \ = dag && !reach[i][i];\n\n        bool strongly_connected = n > 0;\n       \
    \ for (int i = 0; i < n; i++) {\n            for (int j = 0; j < n; j++) {\n \
    \               if (i != j && !reach[i][j]) strongly_connected = false;\n    \
    \        }\n        }\n\n        if (dag) result.dag++;\n        if (strongly_connected)\
    \ result.strongly_connected++;\n    }\n    return result;\n}\n\nstruct TournamentBrute\
    \ {\n    long long all = 0;\n    long long strongly_connected = 0;\n};\n\nTournamentBrute\
    \ brute_tournament(int n) {\n    std::vector<std::pair<int, int>> pairs;\n   \
    \ for (int i = 0; i < n; i++) {\n        for (int j = i + 1; j < n; j++) pairs.emplace_back(i,\
    \ j);\n    }\n\n    TournamentBrute result;\n    const int total = 1 << int(pairs.size());\n\
    \    for (int mask = 0; mask < total; mask++) {\n        result.all++;\n     \
    \   std::vector<std::vector<int>> reach(n, std::vector<int>(n));\n        for\
    \ (int bit = 0; bit < int(pairs.size()); bit++) {\n            const auto [u,\
    \ v] = pairs[bit];\n            if ((mask >> bit) & 1) {\n                reach[u][v]\
    \ = 1;\n            } else {\n                reach[v][u] = 1;\n            }\n\
    \        }\n        for (int k = 0; k < n; k++) {\n            for (int i = 0;\
    \ i < n; i++) {\n                if (!reach[i][k]) continue;\n               \
    \ for (int j = 0; j < n; j++) reach[i][j] = reach[i][j] || reach[k][j];\n    \
    \        }\n        }\n\n        bool strongly_connected = n > 0;\n        for\
    \ (int i = 0; i < n; i++) {\n            for (int j = 0; j < n; j++) {\n     \
    \           if (i != j && !reach[i][j]) strongly_connected = false;\n        \
    \    }\n        }\n        if (strongly_connected) result.strongly_connected++;\n\
    \    }\n    return result;\n}\n\nvoid test_undirected_counts() {\n    const int\
    \ maximum = 5;\n    const auto all = m1une::graph::count_labeled_undirected_graphs<mint>(maximum);\n\
    \    const auto connected = m1une::graph::count_labeled_connected_graphs<mint>(maximum);\n\
    \    const auto trees = m1une::graph::count_labeled_trees<mint>(maximum);\n  \
    \  const auto forests = m1une::graph::count_labeled_forests<mint>(maximum);\n\
    \    const auto unicyclic =\n        m1une::graph::count_labeled_unicyclic_connected_graphs<mint>(maximum);\n\
    \    const auto eulerian =\n        m1une::graph::count_labeled_connected_eulerian_graphs<mint>(maximum);\n\
    \    const auto bipartite = m1une::graph::count_labeled_bipartite_graphs<mint>(maximum);\n\
    \    const auto connected_bipartite =\n        m1une::graph::count_labeled_connected_bipartite_graphs<mint>(maximum);\n\
    \n    for (int n = 0; n <= maximum; n++) {\n        const UndirectedBrute brute\
    \ = brute_undirected(n);\n        assert(all[n] == mint(brute.all));\n       \
    \ assert(connected[n] == mint(brute.connected));\n        assert(trees[n] == mint(brute.tree));\n\
    \        assert(forests[n] == mint(brute.forest));\n        assert(unicyclic[n]\
    \ == mint(brute.unicyclic_connected));\n        assert(eulerian[n] == mint(brute.connected_eulerian));\n\
    \        assert(bipartite[n] == mint(brute.bipartite));\n        assert(connected_bipartite[n]\
    \ == mint(brute.connected_bipartite));\n    }\n\n    assert_prefix(connected,\
    \ std::vector<long long>{0, 1, 1, 4, 38, 728});\n    assert_prefix(forests, std::vector<long\
    \ long>{1, 1, 2, 7, 38, 291});\n    assert_prefix(unicyclic, std::vector<long\
    \ long>{0, 0, 0, 1, 15, 222});\n    assert_prefix(eulerian, std::vector<long long>{0,\
    \ 1, 0, 1, 3, 38});\n    assert_prefix(bipartite, std::vector<long long>{1, 1,\
    \ 2, 7, 41, 376});\n    assert_prefix(connected_bipartite, std::vector<long long>{0,\
    \ 1, 1, 3, 19, 195});\n}\n\nvoid test_directed_counts() {\n    const int maximum\
    \ = 4;\n    const auto all = m1une::graph::count_labeled_directed_graphs<mint>(maximum);\n\
    \    const auto dags = m1une::graph::count_labeled_dags<mint>(maximum);\n    const\
    \ auto strongly_connected =\n        m1une::graph::count_labeled_strongly_connected_digraphs<mint>(maximum);\n\
    \n    for (int n = 0; n <= maximum; n++) {\n        const DirectedBrute brute\
    \ = brute_directed(n);\n        assert(all[n] == mint(brute.all));\n        assert(dags[n]\
    \ == mint(brute.dag));\n        assert(strongly_connected[n] == mint(brute.strongly_connected));\n\
    \    }\n\n    assert_prefix(all, std::vector<long long>{1, 1, 4, 64, 4096});\n\
    \    assert_prefix(dags, std::vector<long long>{1, 1, 3, 25, 543});\n    assert_prefix(strongly_connected,\
    \ std::vector<long long>{0, 1, 1, 18, 1606});\n}\n\nvoid test_tournament_counts()\
    \ {\n    const int maximum = 5;\n    const auto all = m1une::graph::count_labeled_tournaments<mint>(maximum);\n\
    \    const auto strongly_connected =\n        m1une::graph::count_labeled_strongly_connected_tournaments<mint>(maximum);\n\
    \n    for (int n = 0; n <= maximum; n++) {\n        const TournamentBrute brute\
    \ = brute_tournament(n);\n        assert(all[n] == mint(brute.all));\n       \
    \ assert(strongly_connected[n] == mint(brute.strongly_connected));\n    }\n\n\
    \    assert_prefix(all, std::vector<long long>{1, 1, 2, 8, 64, 1024});\n    assert_prefix(strongly_connected,\
    \ std::vector<long long>{0, 1, 0, 2, 24, 544});\n}\n\nvoid test_unlabeled_trees()\
    \ {\n    const auto rooted = m1une::graph::count_unlabeled_rooted_trees<mint>(12);\n\
    \    const auto unrooted = m1une::graph::count_unlabeled_trees<mint>(12);\n\n\
    \    assert_prefix(rooted, std::vector<long long>{0, 1, 1, 2, 4, 9, 20, 48, 115});\n\
    \    assert_prefix(unrooted, std::vector<long long>{0, 1, 1, 1, 2, 3, 6, 11, 23,\
    \ 47, 106});\n}\n\nint main() {\n    m1une::utilities::FastInput fast_input;\n\
    \    m1une::utilities::FastOutput fast_output;\n\n    test_undirected_counts();\n\
    \    test_directed_counts();\n    test_tournament_counts();\n    test_unlabeled_trees();\n\
    \n    long long a, b;\n    fast_input >> a >> b;\n    fast_output << a + b <<\
    \ '\\n';\n    return 0;\n}\n\n"
  dependsOn:
  - utilities/fast_io.hpp
  - graph/counting.hpp
  - math/fps/convolution.hpp
  - math/fps/internal/ntt998_faster.hpp
  - math/modint.hpp
  - math/fps/exponential_generating_function.hpp
  - math/combinatorics.hpp
  - math/fps/formal_power_series.hpp
  - math/modular_square_root.hpp
  - math/fps/convolution.hpp
  - math/fps/formal_power_series.hpp
  - math/combinatorics.hpp
  - math/modint.hpp
  isVerificationFile: true
  path: verify/graph/graph_counting.test.cpp
  requiredBy: []
  timestamp: '2026-12-30 22:09:21+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/graph/graph_counting.test.cpp
layout: document
redirect_from:
- /verify/verify/graph/graph_counting.test.cpp
- /verify/verify/graph/graph_counting.test.cpp.html
title: verify/graph/graph_counting.test.cpp
---
