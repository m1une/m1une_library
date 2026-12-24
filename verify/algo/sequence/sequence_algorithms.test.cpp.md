---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: algo/sequence/inversion_count.hpp
    title: Inversion Count
  - icon: ':heavy_check_mark:'
    path: algo/sequence/lis.hpp
    title: Longest Increasing Subsequence (LIS)
  - icon: ':heavy_check_mark:'
    path: algo/sequence/run_length_encoding.hpp
    title: Run Length Encoding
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
    PROBLEM: https://judge.yosupo.jp/problem/longest_increasing_subsequence
    links:
    - https://judge.yosupo.jp/problem/longest_increasing_subsequence
  bundledCode: "#line 1 \"verify/algo/sequence/sequence_algorithms.test.cpp\"\n#define\
    \ PROBLEM \"https://judge.yosupo.jp/problem/longest_increasing_subsequence\"\n\
    \n#include <cassert>\n#include <random>\n#include <string>\n#line 1 \"utilities/fast_io.hpp\"\
    \n\n\n\n#include <algorithm>\n#include <array>\n#include <cerrno>\n#include <charconv>\n\
    #include <cstddef>\n#include <cstdio>\n#include <cstdlib>\n#include <cstdint>\n\
    #include <cstring>\n#include <iterator>\n#line 15 \"utilities/fast_io.hpp\"\n\
    #include <sys/stat.h>\n#include <type_traits>\n#include <utility>\n#include <unistd.h>\n\
    #include <vector>\n\nnamespace m1une {\nnamespace utilities {\n\nstruct FastOutput;\n\
    \nnamespace internal {\n\n// Shared with the convenience helpers in template.hpp.\n\
    inline FastOutput* standard_output_instance = nullptr;\n\n// Detect std::begin(x),\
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
    \ m1une\n\n\n#line 8 \"verify/algo/sequence/sequence_algorithms.test.cpp\"\n\n\
    #line 1 \"algo/sequence/inversion_count.hpp\"\n\n\n\n#line 8 \"algo/sequence/inversion_count.hpp\"\
    \n\nnamespace m1une {\nnamespace algo {\n\n// Returns the number of pairs (i,\
    \ j) with i < j and a[i] > a[j].\n// The vector is taken by value because merge\
    \ sort rearranges it.\ntemplate <typename T>\nlong long inversion_count(std::vector<T>\
    \ a) {\n    if (std::is_sorted(a.begin(), a.end())) return 0;\n    const int n\
    \ = int(a.size());\n    std::vector<T> temp;\n    temp.reserve(n / 2);\n\n   \
    \ auto merge_sort = [&](auto& self, int l, int r) -> long long {\n        if (r\
    \ - l <= 16) {\n            long long inv = 0;\n            for (int i = l + 1;\
    \ i < r; ++i) {\n                if (!(a[i] < a[i - 1])) continue;\n         \
    \       T value = std::move(a[i]);\n                int j = i;\n             \
    \   do {\n                    a[j] = std::move(a[j - 1]);\n                  \
    \  --j;\n                } while (j > l && value < a[j - 1]);\n              \
    \  a[j] = std::move(value);\n                inv += i - j;\n            }\n  \
    \          return inv;\n        }\n\n        const int m = l + (r - l) / 2;\n\
    \        long long inv = self(self, l, m) + self(self, m, r);\n        if (!(a[m]\
    \ < a[m - 1])) return inv;\n\n        // While the left half has unread elements,\
    \ k < j. When it runs\n        // out, k == j and the remaining right suffix is\
    \ already in place.\n        temp.assign(std::make_move_iterator(a.begin() + l),\n\
    \                    std::make_move_iterator(a.begin() + m));\n        int i =\
    \ 0, j = m, k = l;\n        while (i < m - l && j < r) {\n            if (a[j]\
    \ < temp[i]) {\n                a[k++] = std::move(a[j++]);\n                inv\
    \ += m - l - i;\n            } else {\n                a[k++] = std::move(temp[i++]);\n\
    \            }\n        }\n        std::move(temp.begin() + i, temp.end(), a.begin()\
    \ + k);\n        return inv;\n    };\n\n    return merge_sort(merge_sort, 0, n);\n\
    }\n\n}  // namespace algo\n}  // namespace m1une\n\n\n#line 1 \"algo/sequence/lis.hpp\"\
    \n\n\n\n#line 7 \"algo/sequence/lis.hpp\"\n\nnamespace m1une {\nnamespace algo\
    \ {\n\nnamespace lis_detail {\n\n// Traverse in either direction. Reversing both\
    \ the order of indices and\n// the comparison yields lengths starting at each\
    \ position without negation.\ntemplate <bool Reverse, bool Restore, class T>\n\
    std::vector<int> scan(const std::vector<T>& a, bool strict) {\n    const int n\
    \ = int(a.size());\n    std::vector<int> tails, data(n);\n    // In restoration\
    \ mode tails becomes the output. Keep its capacity\n    // proportional to the\
    \ LIS length even for a long decreasing input.\n    if constexpr (!Restore) tails.reserve(n);\n\
    \    auto less = [&](int i, int j) {\n        if constexpr (Reverse) return a[j]\
    \ < a[i];\n        else return a[i] < a[j];\n    };\n    for (int step = 0; step\
    \ < n; ++step) {\n        const int i = Reverse ? n - 1 - step : step;\n     \
    \   auto it = strict ? std::lower_bound(tails.begin(), tails.end(), i, less)\n\
    \                         : std::upper_bound(tails.begin(), tails.end(), i, less);\n\
    \        const int k = int(it - tails.begin());\n        if constexpr (Restore)\
    \ data[i] = k ? tails[k - 1] : -1;\n        else data[i] = k + 1;\n        if\
    \ (it == tails.end()) tails.push_back(i);\n        else *it = i;\n    }\n    if\
    \ constexpr (!Restore) return data;\n    if (tails.empty()) return {};\n    int\
    \ i = tails.back();\n    for (int k = int(tails.size()) - 1; k >= 0; --k) {\n\
    \        tails[k] = i;\n        i = data[i];\n    }\n    return tails;\n}\n\n\
    }  // namespace lis_detail\n\n// Returns zero-based indices. Set strict=false\
    \ to allow equal neighbors.\ntemplate <class T>\nstd::vector<int> lis(const std::vector<T>&\
    \ a, bool strict = true) {\n    return lis_detail::scan<false, true>(a, strict);\n\
    }\n\ntemplate <class T>\nstd::vector<int> lis_dp(const std::vector<T>& a, bool\
    \ strict = true) {\n    return lis_detail::scan<false, false>(a, strict);\n}\n\
    \nstruct LisInfo {\n    int length = 0;\n    std::vector<int> ending, starting;\n\
    \    std::vector<int> candidates, required;\n};\n\nnamespace lis_detail {\n\n\
    template <class T>\nLisInfo classify(const std::vector<T>& a, bool strict) {\n\
    \    LisInfo result;\n    result.ending = lis_dp(a, strict);\n    result.starting\
    \ = scan<true, false>(a, strict);\n    for (int x : result.ending) result.length\
    \ = std::max(result.length, x);\n    for (int i = 0; i < int(a.size()); ++i) {\n\
    \        if (result.ending[i] + result.starting[i] == result.length + 1) {\n \
    \           result.candidates.push_back(i);\n        }\n    }\n    return result;\n\
    }\n\n}  // namespace lis_detail\n\ntemplate <class T>\nstd::vector<int> lis_candidates(const\
    \ std::vector<T>& a, bool strict = true) {\n    return lis_detail::classify(a,\
    \ strict).candidates;\n}\n\ntemplate <class T>\nLisInfo lis_info(const std::vector<T>&\
    \ a, bool strict = true) {\n    LisInfo result = lis_detail::classify(a, strict);\n\
    \    // Every LIS uses exactly one candidate at each length.\n    std::vector<int>\
    \ count(result.length + 1);\n    for (int i : result.candidates) ++count[result.ending[i]];\n\
    \    for (int i : result.candidates) {\n        if (count[result.ending[i]] ==\
    \ 1) result.required.push_back(i);\n    }\n    return result;\n}\n\ntemplate <class\
    \ Weight>\nstruct WeightedLisResult {\n    Weight weight{};\n    std::vector<int>\
    \ indices;\n};\n\n// Fenwick prefix maxima store ending indices. Index -1 is the\
    \ empty subsequence.\ntemplate <class T, class Weight>\nWeightedLisResult<Weight>\
    \ weighted_lis(const std::vector<T>& a,\n                                    \
    \   const std::vector<Weight>& weights,\n                                    \
    \   bool strict = true) {\n    assert(a.size() == weights.size());\n    const\
    \ int n = int(a.size());\n    std::vector<T> keys = a;\n    std::sort(keys.begin(),\
    \ keys.end());\n    std::vector<int> best(n + 1, -1), parent(n);\n    std::vector<Weight>\
    \ dp(n);\n    auto better = [&](int i, int j) {\n        if (j == -1) return i;\n\
    \        if (i == -1) return Weight{} < dp[j] ? j : i;\n        return dp[i] <\
    \ dp[j] ? j : i;\n    };\n    int last = -1;\n    for (int i = 0; i < n; ++i)\
    \ {\n        const int rank = int(std::lower_bound(keys.begin(), keys.end(), a[i])\
    \ - keys.begin()) + 1;\n        int prev = -1;\n        for (int j = rank - int(strict);\
    \ j; j -= j & -j) prev = better(prev, best[j]);\n        parent[i] = prev;\n \
    \       dp[i] = prev < 0 ? weights[i] : dp[prev] + weights[i];\n        for (int\
    \ j = rank; j <= n; j += j & -j) best[j] = better(best[j], i);\n        last =\
    \ better(last, i);\n    }\n    WeightedLisResult<Weight> result;\n    if (last\
    \ != -1) result.weight = dp[last];\n    for (int i = last; i != -1; i = parent[i])\
    \ result.indices.push_back(i);\n    std::reverse(result.indices.begin(), result.indices.end());\n\
    \    return result;\n}\n\n}  // namespace algo\n}  // namespace m1une\n\n\n#line\
    \ 1 \"algo/sequence/run_length_encoding.hpp\"\n\n\n\n#line 6 \"algo/sequence/run_length_encoding.hpp\"\
    \n#include <limits>\n#line 9 \"algo/sequence/run_length_encoding.hpp\"\n\nnamespace\
    \ m1une {\nnamespace algo {\n\ntemplate <typename Container>\nauto run_length_encoding(const\
    \ Container& values) {\n    using T = typename Container::value_type;\n    std::vector<std::pair<T,\
    \ long long>> result;\n\n    auto it = std::begin(values);\n    auto last = std::end(values);\n\
    \    if (it == last) {\n        return result;\n    }\n\n    T current = *it;\n\
    \    long long count = 0;\n    for (; it != last; ++it) {\n        if (*it ==\
    \ current) {\n            ++count;\n        } else {\n            result.emplace_back(current,\
    \ count);\n            current = *it;\n            count = 1;\n        }\n   \
    \ }\n    result.emplace_back(current, count);\n    return result;\n}\n\n// Index\
    \ the original positions only when random access to runs is needed.\nclass RunLengthIndex\
    \ {\n    std::vector<int> _id;\n    std::vector<int> _start;\n\n   public:\n \
    \   template <class Sequence>\n    explicit RunLengthIndex(const Sequence& values)\
    \ {\n        assert(values.size() <= std::numeric_limits<int>::max());\n     \
    \   _id.resize(values.size());\n        for (int i = 0; i < size(); ++i) {\n \
    \           if (i == 0 || !(values[i] == values[i - 1])) _start.push_back(i);\n\
    \            _id[i] = int(_start.size()) - 1;\n        }\n        _start.push_back(size());\n\
    \    }\n\n    int size() const { return int(_id.size()); }\n    int run_count()\
    \ const { return int(_start.size() - 1); }\n\n    int run_id(int i) const {\n\
    \        assert(0 <= i && i < size());\n        return _id[i];\n    }\n\n    int\
    \ run_start(int i) const { return _start[run_id(i)]; }\n    int run_end(int i)\
    \ const { return _start[run_id(i) + 1]; }\n\n    std::pair<int, int> range(int\
    \ id) const {\n        assert(0 <= id && id < run_count());\n        return {_start[id],\
    \ _start[id + 1]};\n    }\n};\n\n}  // namespace algo\n}  // namespace m1une\n\
    \n\n#line 12 \"verify/algo/sequence/sequence_algorithms.test.cpp\"\n\nstruct LessOnly\
    \ {\n    int value;\n\n    explicit LessOnly(int value) : value(value) {}\n\n\
    \    friend bool operator<(const LessOnly& lhs, const LessOnly& rhs) {\n     \
    \   return lhs.value < rhs.value;\n    }\n};\n\ntemplate <typename T>\nvoid assert_subsequence(\n\
    \    const std::vector<T>& values,\n    const std::vector<int>& indices,\n   \
    \ bool strict\n) {\n    for (int i = 0; i < int(indices.size()); ++i) {\n    \
    \    assert(0 <= indices[i] && indices[i] < int(values.size()));\n        if (i\
    \ == 0) continue;\n        assert(indices[i - 1] < indices[i]);\n        if (strict)\
    \ {\n            assert(values[indices[i - 1]] < values[indices[i]]);\n      \
    \  } else {\n            assert(!(values[indices[i]] < values[indices[i - 1]]));\n\
    \        }\n    }\n}\n\nvoid test_lis() {\n    const std::vector<int> values =\
    \ {3, 1, 2, 2, 4};\n\n    const auto strict = m1une::algo::lis(values);\n    assert(strict.size()\
    \ == 3);\n    assert_subsequence(values, strict, true);\n\n    const auto non_decreasing\
    \ = m1une::algo::lis(values, false);\n    assert(non_decreasing.size() == 4);\n\
    \    assert_subsequence(values, non_decreasing, false);\n\n    assert(m1une::algo::lis(std::vector<int>()).empty());\n\
    }\n\nvoid test_inversion_count() {\n    assert(m1une::algo::inversion_count(std::vector<int>{2,\
    \ 4, 1, 3, 5}) == 3);\n    assert(m1une::algo::inversion_count(std::vector<int>{1,\
    \ 1, 1}) == 0);\n    assert(m1une::algo::inversion_count(std::vector<int>{3, 2,\
    \ 1}) == 3);\n\n    std::vector<LessOnly> values = {LessOnly(2), LessOnly(1),\
    \ LessOnly(1)};\n    assert(m1une::algo::inversion_count(values) == 2);\n}\n\n\
    void test_run_length_encoding() {\n    std::string s = \"aaabbc\";\n    auto runs\
    \ = m1une::algo::run_length_encoding(s);\n    assert(runs.size() == 3);\n    assert(runs[0]\
    \ == std::make_pair('a', 3LL));\n    assert(runs[1] == std::make_pair('b', 2LL));\n\
    \    assert(runs[2] == std::make_pair('c', 1LL));\n\n    std::vector<int> v =\
    \ {1, 1, 2, 2, 2, 1};\n    auto vector_runs = m1une::algo::run_length_encoding(v);\n\
    \    assert(vector_runs[0] == std::make_pair(1, 2LL));\n    assert(vector_runs[1]\
    \ == std::make_pair(2, 3LL));\n    assert(vector_runs[2] == std::make_pair(1,\
    \ 1LL));\n\n    using m1une::algo::RunLengthIndex;\n    RunLengthIndex index(s);\n\
    \    assert(index.run_count() == 3 && index.run_end(1) == 3);\n    assert(index.run_start(4)\
    \ == 3 && index.run_id(5) == 2);\n    assert(RunLengthIndex(std::string()).run_count()\
    \ == 0);\n    std::mt19937 rng(2285);\n    for (int t = 0; t < 300; ++t) {\n \
    \       int n = rng() % 90;\n        std::vector<int> a(n);\n        for (int&\
    \ x : a) x = rng() % (t % 5 + 1);\n        RunLengthIndex idx(a);\n        assert(idx.size()\
    \ == n);\n        int id = 0;\n        for (int i = 0; i < n; ++i) {\n       \
    \     int l = i, r = i + 1;\n            while (l > 0 && a[l - 1] == a[i]) --l;\n\
    \            while (r < n && a[r] == a[i]) ++r;\n            assert(idx.run_id(i)\
    \ == id && idx.range(id) == std::make_pair(l, r));\n            assert(idx.run_start(i)\
    \ == l && idx.run_end(i) == r);\n            if (r == i + 1) ++id;\n        }\n\
    \        assert(idx.run_count() == id);\n    }\n}\n\nint main() {\n    m1une::utilities::FastInput\
    \ fast_input;\n    m1une::utilities::FastOutput fast_output;\n\n    test_lis();\n\
    \    test_inversion_count();\n    test_run_length_encoding();\n\n    // A strict\
    \ LIS can select at most one position from each run.\n    int n;\n    fast_input\
    \ >> n;\n    std::vector<int> a(n);\n    for (int& x : a) fast_input >> x;\n \
    \   m1une::algo::RunLengthIndex index(a);\n    std::vector<int> compressed;\n\
    \    for (int i = 0; i < n; i = index.run_end(i)) compressed.push_back(a[i]);\n\
    \    auto chosen = m1une::algo::lis(compressed);\n    fast_output << chosen.size()\
    \ << '\\n';\n    for (int id : chosen) fast_output << index.range(id).first <<\
    \ ' ';\n    fast_output << '\\n';\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/longest_increasing_subsequence\"\
    \n\n#include <cassert>\n#include <random>\n#include <string>\n#include \"../../../utilities/fast_io.hpp\"\
    \n#include <vector>\n\n#include \"../../../algo/sequence/inversion_count.hpp\"\
    \n#include \"../../../algo/sequence/lis.hpp\"\n#include \"../../../algo/sequence/run_length_encoding.hpp\"\
    \n\nstruct LessOnly {\n    int value;\n\n    explicit LessOnly(int value) : value(value)\
    \ {}\n\n    friend bool operator<(const LessOnly& lhs, const LessOnly& rhs) {\n\
    \        return lhs.value < rhs.value;\n    }\n};\n\ntemplate <typename T>\nvoid\
    \ assert_subsequence(\n    const std::vector<T>& values,\n    const std::vector<int>&\
    \ indices,\n    bool strict\n) {\n    for (int i = 0; i < int(indices.size());\
    \ ++i) {\n        assert(0 <= indices[i] && indices[i] < int(values.size()));\n\
    \        if (i == 0) continue;\n        assert(indices[i - 1] < indices[i]);\n\
    \        if (strict) {\n            assert(values[indices[i - 1]] < values[indices[i]]);\n\
    \        } else {\n            assert(!(values[indices[i]] < values[indices[i\
    \ - 1]]));\n        }\n    }\n}\n\nvoid test_lis() {\n    const std::vector<int>\
    \ values = {3, 1, 2, 2, 4};\n\n    const auto strict = m1une::algo::lis(values);\n\
    \    assert(strict.size() == 3);\n    assert_subsequence(values, strict, true);\n\
    \n    const auto non_decreasing = m1une::algo::lis(values, false);\n    assert(non_decreasing.size()\
    \ == 4);\n    assert_subsequence(values, non_decreasing, false);\n\n    assert(m1une::algo::lis(std::vector<int>()).empty());\n\
    }\n\nvoid test_inversion_count() {\n    assert(m1une::algo::inversion_count(std::vector<int>{2,\
    \ 4, 1, 3, 5}) == 3);\n    assert(m1une::algo::inversion_count(std::vector<int>{1,\
    \ 1, 1}) == 0);\n    assert(m1une::algo::inversion_count(std::vector<int>{3, 2,\
    \ 1}) == 3);\n\n    std::vector<LessOnly> values = {LessOnly(2), LessOnly(1),\
    \ LessOnly(1)};\n    assert(m1une::algo::inversion_count(values) == 2);\n}\n\n\
    void test_run_length_encoding() {\n    std::string s = \"aaabbc\";\n    auto runs\
    \ = m1une::algo::run_length_encoding(s);\n    assert(runs.size() == 3);\n    assert(runs[0]\
    \ == std::make_pair('a', 3LL));\n    assert(runs[1] == std::make_pair('b', 2LL));\n\
    \    assert(runs[2] == std::make_pair('c', 1LL));\n\n    std::vector<int> v =\
    \ {1, 1, 2, 2, 2, 1};\n    auto vector_runs = m1une::algo::run_length_encoding(v);\n\
    \    assert(vector_runs[0] == std::make_pair(1, 2LL));\n    assert(vector_runs[1]\
    \ == std::make_pair(2, 3LL));\n    assert(vector_runs[2] == std::make_pair(1,\
    \ 1LL));\n\n    using m1une::algo::RunLengthIndex;\n    RunLengthIndex index(s);\n\
    \    assert(index.run_count() == 3 && index.run_end(1) == 3);\n    assert(index.run_start(4)\
    \ == 3 && index.run_id(5) == 2);\n    assert(RunLengthIndex(std::string()).run_count()\
    \ == 0);\n    std::mt19937 rng(2285);\n    for (int t = 0; t < 300; ++t) {\n \
    \       int n = rng() % 90;\n        std::vector<int> a(n);\n        for (int&\
    \ x : a) x = rng() % (t % 5 + 1);\n        RunLengthIndex idx(a);\n        assert(idx.size()\
    \ == n);\n        int id = 0;\n        for (int i = 0; i < n; ++i) {\n       \
    \     int l = i, r = i + 1;\n            while (l > 0 && a[l - 1] == a[i]) --l;\n\
    \            while (r < n && a[r] == a[i]) ++r;\n            assert(idx.run_id(i)\
    \ == id && idx.range(id) == std::make_pair(l, r));\n            assert(idx.run_start(i)\
    \ == l && idx.run_end(i) == r);\n            if (r == i + 1) ++id;\n        }\n\
    \        assert(idx.run_count() == id);\n    }\n}\n\nint main() {\n    m1une::utilities::FastInput\
    \ fast_input;\n    m1une::utilities::FastOutput fast_output;\n\n    test_lis();\n\
    \    test_inversion_count();\n    test_run_length_encoding();\n\n    // A strict\
    \ LIS can select at most one position from each run.\n    int n;\n    fast_input\
    \ >> n;\n    std::vector<int> a(n);\n    for (int& x : a) fast_input >> x;\n \
    \   m1une::algo::RunLengthIndex index(a);\n    std::vector<int> compressed;\n\
    \    for (int i = 0; i < n; i = index.run_end(i)) compressed.push_back(a[i]);\n\
    \    auto chosen = m1une::algo::lis(compressed);\n    fast_output << chosen.size()\
    \ << '\\n';\n    for (int id : chosen) fast_output << index.range(id).first <<\
    \ ' ';\n    fast_output << '\\n';\n}\n"
  dependsOn:
  - utilities/fast_io.hpp
  - algo/sequence/inversion_count.hpp
  - algo/sequence/lis.hpp
  - algo/sequence/run_length_encoding.hpp
  isVerificationFile: true
  path: verify/algo/sequence/sequence_algorithms.test.cpp
  requiredBy: []
  timestamp: '2026-12-24 23:54:53+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/algo/sequence/sequence_algorithms.test.cpp
layout: document
redirect_from:
- /verify/verify/algo/sequence/sequence_algorithms.test.cpp
- /verify/verify/algo/sequence/sequence_algorithms.test.cpp.html
title: verify/algo/sequence/sequence_algorithms.test.cpp
---
