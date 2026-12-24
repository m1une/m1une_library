---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: algo/dp/knapsack.hpp
    title: Knapsack Helpers
  - icon: ':heavy_check_mark:'
    path: utilities/detail/bit_shift.hpp
    title: utilities/detail/bit_shift.hpp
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
    PROBLEM: https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=ALDS1_5_A
    links:
    - https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=ALDS1_5_A
  bundledCode: "#line 1 \"verify/algo/dp/knapsack.test.cpp\"\n#define PROBLEM \"https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=ALDS1_5_A\"\
    \n\n#include <algorithm>\n#include <cassert>\n#include <climits>\n#include <random>\n\
    #line 1 \"utilities/fast_io.hpp\"\n\n\n\n#line 5 \"utilities/fast_io.hpp\"\n#include\
    \ <array>\n#include <cerrno>\n#include <charconv>\n#include <cstddef>\n#include\
    \ <cstdio>\n#include <cstdlib>\n#include <cstdint>\n#include <cstring>\n#include\
    \ <iterator>\n#include <string>\n#include <sys/stat.h>\n#include <type_traits>\n\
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
    \ m1une\n\n\n#line 8 \"verify/algo/dp/knapsack.test.cpp\"\n#include <limits>\n\
    #line 10 \"verify/algo/dp/knapsack.test.cpp\"\n\n#line 1 \"algo/dp/knapsack.hpp\"\
    \n\n\n\n#line 5 \"algo/dp/knapsack.hpp\"\n#include <bit>\n#line 8 \"algo/dp/knapsack.hpp\"\
    \n#include <deque>\n#line 10 \"algo/dp/knapsack.hpp\"\n#include <optional>\n#line\
    \ 14 \"algo/dp/knapsack.hpp\"\n\n#line 1 \"utilities/detail/bit_shift.hpp\"\n\n\
    \n\n#line 10 \"utilities/detail/bit_shift.hpp\"\n\nnamespace m1une {\nnamespace\
    \ utilities {\nnamespace detail {\n\n// Shift packed unsigned words in place.\
    \ The caller masks the last word.\n// An optional callback observes only newly\
    \ set bits of an OR shift.\ntemplate <bool Merge, class Word, class OnNew = std::nullptr_t>\n\
    void shift_left_blocks(std::vector<Word>& blocks, int k, OnNew on_new = nullptr)\
    \ {\n    constexpr int width = std::numeric_limits<Word>::digits;\n    assert(k\
    \ >= 0);\n    const std::size_t offset = k / width;\n    const int shift = k %\
    \ width;\n    assert(offset <= blocks.size());\n    // Descending writes preserve\
    \ every source, including when offset == 0.\n    for (std::size_t i = blocks.size();\
    \ i > offset;) {\n        const std::size_t src = --i - offset;\n        Word\
    \ value = blocks[src] << shift;\n        if (shift && src) value |= blocks[src\
    \ - 1] >> (width - shift);\n        if constexpr (Merge) {\n            if constexpr\
    \ (!std::is_same_v<OnNew, std::nullptr_t>) {\n                const Word fresh\
    \ = value & ~blocks[i];\n                if (fresh) on_new(i, fresh);\n      \
    \      }\n            blocks[i] |= value;\n        } else {\n            blocks[i]\
    \ = value;\n        }\n    }\n    if constexpr (!Merge) std::fill_n(blocks.begin(),\
    \ offset, Word(0));\n}\n\n}  // namespace detail\n}  // namespace utilities\n\
    }  // namespace m1une\n\n\n#line 16 \"algo/dp/knapsack.hpp\"\n\nnamespace m1une\
    \ {\nnamespace algo {\n\nnamespace internal {\n\nusing SubsetSumWord = unsigned\
    \ long long;\n\ninline std::vector<SubsetSumWord> subset_sum_reachability_bits(\n\
    \    const std::vector<int>& weights,\n    int limit\n) {\n    assert(0 <= limit);\n\
    \    using Word = SubsetSumWord;\n    constexpr int word_bits = std::numeric_limits<Word>::digits;\n\
    \n    const std::size_t bit_count = std::size_t(limit) + 1;\n    std::vector<Word>\
    \ bits((bit_count + word_bits - 1) / word_bits, Word(0));\n    bits[0] = Word(1);\n\
    \n    auto trim = [&]() {\n        const int extra = int(bit_count % word_bits);\n\
    \        if (extra != 0) {\n            bits.back() &= (Word(1) << extra) - Word(1);\n\
    \        }\n    };\n\n    for (int weight : weights) {\n        assert(0 <= weight);\n\
    \        if (weight == 0 || limit < weight) continue;\n\n        utilities::detail::shift_left_blocks<true>(bits,\
    \ weight);\n        trim();\n    }\n    return bits;\n}\n\n}  // namespace internal\n\
    \ninline std::vector<char> subset_sum_reachable(const std::vector<int>& weights,\
    \ int limit) {\n    using Word = internal::SubsetSumWord;\n    constexpr int word_bits\
    \ = std::numeric_limits<Word>::digits;\n    const std::vector<Word> bits =\n \
    \       internal::subset_sum_reachability_bits(weights, limit);\n\n    std::vector<char>\
    \ reachable(std::size_t(limit) + 1, 0);\n    for (std::size_t sum = 0; sum < reachable.size();\
    \ ++sum) {\n        reachable[sum] = char((bits[sum / word_bits] >> (sum % word_bits))\
    \ & Word(1));\n    }\n    return reachable;\n}\n\n// Returns the maximum subset\
    \ sum not exceeding limit.\ninline int subset_sum_max_value(const std::vector<int>&\
    \ weights, int limit) {\n    using Word = internal::SubsetSumWord;\n    constexpr\
    \ int word_bits = std::numeric_limits<Word>::digits;\n    const std::vector<Word>\
    \ bits =\n        internal::subset_sum_reachability_bits(weights, limit);\n\n\
    \    for (std::size_t i = bits.size(); i-- > 0;) {\n        if (bits[i] != Word(0))\
    \ {\n            return int(i * word_bits + std::bit_width(bits[i]) - 1);\n  \
    \      }\n    }\n    return 0;\n}\n\nnamespace internal {\n\n// The ordinary APIs\
    \ keep one row. The table APIs save each item prefix,\n// including repeated rows\
    \ for items that cannot improve the answer.\ntemplate <bool KeepRows, class T,\
    \ class Update>\nauto knapsack_rows(std::size_t count, std::vector<T> dp, Update\
    \ update) {\n    if constexpr (KeepRows) {\n        std::vector<std::vector<T>>\
    \ rows;\n        rows.reserve(count + 1);\n        for (std::size_t item = 0;\
    \ item < count; ++item) {\n            rows.push_back(dp);\n            update(item,\
    \ dp);\n        }\n        rows.push_back(std::move(dp));\n        return rows;\n\
    \    } else {\n        for (std::size_t item = 0; item < count; ++item) update(item,\
    \ dp);\n        return dp;\n    }\n}\n\ntemplate <class Value>\nvoid knapsack_add_item(std::vector<Value>&\
    \ dp, int weight, Value value) {\n    assert(0 <= weight);\n    if (!(Value{}\
    \ < value)) return;\n    for (int c = int(dp.size() - 1); weight <= c; --c) {\n\
    \        dp[c] = std::max(dp[c], Value(dp[c - weight] + value));\n    }\n}\n\n\
    template <bool KeepRows, typename Value>\nauto zero_one_knapsack_max_value_impl(\n\
    \    const std::vector<int>& weights,\n    const std::vector<Value>& values,\n\
    \    int capacity\n) {\n    assert(weights.size() == values.size());\n    assert(0\
    \ <= capacity);\n\n    // Every capacity admits the empty subset. No sentinel\
    \ is needed.\n    std::vector<Value> initial(std::size_t(capacity) + 1, Value{});\n\
    \    auto update = [&](std::size_t item, std::vector<Value>& dp) {\n        knapsack_add_item<Value>(dp,\
    \ weights[item], values[item]);\n    };\n    return knapsack_rows<KeepRows>(weights.size(),\
    \ std::move(initial), update);\n}\n\ntemplate <class Value>\nvoid bounded_knapsack_add_item(\n\
    \    std::vector<Value>& dp, int weight, Value value, int count,\n    std::deque<std::pair<int,\
    \ Value>>& candidates\n) {\n    const int capacity = int(dp.size() - 1);\n   \
    \ assert(0 <= weight && 0 <= count);\n    if (count == 0 || capacity < weight\
    \ || !(Value{} < value)) return;\n\n    if (weight == 0) {\n        const Value\
    \ gain = value * Value(count);\n        for (Value& current : dp) current += gain;\n\
    \        return;\n    }\n\n    for (int residue = 0; residue < weight; ++residue)\
    \ {\n        candidates.clear();\n        for (int current = residue, k = 0;;\
    \ current += weight, ++k) {\n            // Keep old dp entries in decreasing\
    \ order of dp[j] - j * value.\n            // Evaluate only feasible gains, so\
    \ even k * value need not fit.\n            auto score = [&](const auto& entry)\
    \ -> Value {\n                return entry.second + Value(k - entry.first) * value;\n\
    \            };\n            if (!candidates.empty() && candidates.front().first\
    \ < k - count) {\n                candidates.pop_front();\n            }\n   \
    \         while (!candidates.empty() && score(candidates.back()) <= dp[current])\
    \ {\n                candidates.pop_back();\n            }\n            candidates.emplace_back(k,\
    \ dp[current]);\n            dp[current] = score(candidates.front());\n      \
    \      if (capacity - current < weight) break;\n        }\n    }\n}\n\ntemplate\
    \ <bool KeepRows, typename Value>\nauto bounded_knapsack_max_value_impl(\n   \
    \ const std::vector<int>& weights,\n    const std::vector<Value>& values,\n  \
    \  const std::vector<int>& counts,\n    int capacity\n) {\n    assert(weights.size()\
    \ == values.size());\n    assert(weights.size() == counts.size());\n    assert(0\
    \ <= capacity);\n\n    std::vector<Value> initial(std::size_t(capacity) + 1, Value{});\n\
    \    std::deque<std::pair<int, Value>> candidates;\n    auto update = [&](std::size_t\
    \ item, std::vector<Value>& dp) {\n        bounded_knapsack_add_item<Value>(\n\
    \            dp, weights[item], values[item], counts[item], candidates);\n   \
    \ };\n    return knapsack_rows<KeepRows>(weights.size(), std::move(initial), update);\n\
    }\n\ntemplate <class Weight>\nbool knapsack_weight_fits(Weight a, Weight b) {\n\
    \    if constexpr (std::numeric_limits<Weight>::is_integer) {\n        return\
    \ b <= std::numeric_limits<Weight>::max() - a;\n    }\n    return true;\n}\n\n\
    template <class Weight>\nvoid knapsack_add_cost(std::vector<Weight>& dp, std::vector<char>&\
    \ reachable, Weight weight, int value) {\n    assert(Weight{} <= weight && 0 <=\
    \ value);\n    for (int v = int(dp.size() - 1); value <= v; --v) {\n        const\
    \ int from = v - value;\n        if (!reachable[from] || !knapsack_weight_fits<Weight>(dp[from],\
    \ weight)) continue;\n        const Weight cost = dp[from] + weight;\n       \
    \ if (!reachable[v] || cost < dp[v]) {\n            dp[v] = cost;\n          \
    \  reachable[v] = 1;\n        }\n    }\n}\n\ntemplate <bool KeepRows, typename\
    \ Weight>\nauto zero_one_knapsack_min_weight_for_value_impl(\n    const std::vector<Weight>&\
    \ weights,\n    const std::vector<int>& values,\n    int value_limit,\n    Weight\
    \ inf\n) {\n    assert(weights.size() == values.size());\n    assert(0 <= value_limit);\n\
    \n    std::vector<Weight> initial(std::size_t(value_limit) + 1, inf);\n    //\
    \ A valid cost can equal or exceed the caller's unreachable marker.\n    std::vector<char>\
    \ reachable(initial.size());\n    reachable[0] = 1;\n    initial[0] = Weight{};\n\
    \    auto update = [&](std::size_t item, std::vector<Weight>& dp) {\n        knapsack_add_cost<Weight>(dp,\
    \ reachable, weights[item], values[item]);\n    };\n    return knapsack_rows<KeepRows>(weights.size(),\
    \ std::move(initial), update);\n}\n\ntemplate <class Weight>\nstruct KnapsackCosts\
    \ {\n    std::vector<Weight> cost;\n    std::vector<char> reachable;\n\n    KnapsackCosts(const\
    \ std::vector<Weight>& weights, const std::vector<int>& values,\n            \
    \      int l, int r, int target)\n        : cost(std::size_t(target) + 1), reachable(cost.size())\
    \ {\n        reachable[0] = 1;\n        for (int i = l; i < r; ++i) knapsack_add_cost<Weight>(cost,\
    \ reachable, weights[i], values[i]);\n    }\n};\n\n}  // namespace internal\n\n\
    // Row i uses only weights[0, i). Column s denotes the exact sum.\ninline std::vector<std::vector<char>>\
    \ subset_sum_reachable_dp(\n    const std::vector<int>& weights,\n    int limit\n\
    ) {\n    assert(0 <= limit);\n    std::vector<char> initial(std::size_t(limit)\
    \ + 1);\n    initial[0] = 1;\n    return internal::knapsack_rows<true>(weights.size(),\
    \ std::move(initial),\n        [&](std::size_t item, std::vector<char>& dp) {\n\
    \            const int weight = weights[item];\n            assert(0 <= weight);\n\
    \            for (int s = limit; s >= weight; --s) dp[s] |= dp[s - weight];\n\
    \        });\n}\n\ntemplate <typename Value = long long>\nstd::vector<Value> zero_one_knapsack_max_value(\n\
    \    const std::vector<int>& weights,\n    const std::vector<Value>& values,\n\
    \    int capacity,\n    [[maybe_unused]] Value neg_inf = std::numeric_limits<Value>::lowest()\
    \ / Value(4)\n) {\n    return internal::zero_one_knapsack_max_value_impl<false>(weights,\
    \ values, capacity);\n}\n\ntemplate <typename Value = long long>\nstd::vector<std::vector<Value>>\
    \ zero_one_knapsack_max_value_dp(\n    const std::vector<int>& weights,\n    const\
    \ std::vector<Value>& values,\n    int capacity\n) {\n    return internal::zero_one_knapsack_max_value_impl<true>(weights,\
    \ values, capacity);\n}\n\ntemplate <typename Value = long long>\nstd::vector<Value>\
    \ bounded_knapsack_max_value(\n    const std::vector<int>& weights,\n    const\
    \ std::vector<Value>& values,\n    const std::vector<int>& counts,\n    int capacity,\n\
    \    [[maybe_unused]] Value neg_inf = std::numeric_limits<Value>::lowest() / Value(4)\n\
    ) {\n    return internal::bounded_knapsack_max_value_impl<false>(weights, values,\
    \ counts, capacity);\n}\n\ntemplate <typename Value = long long>\nstd::vector<std::vector<Value>>\
    \ bounded_knapsack_max_value_dp(\n    const std::vector<int>& weights,\n    const\
    \ std::vector<Value>& values,\n    const std::vector<int>& counts,\n    int capacity\n\
    ) {\n    return internal::bounded_knapsack_max_value_impl<true>(weights, values,\
    \ counts, capacity);\n}\n\ntemplate <typename Weight = long long>\nstd::vector<Weight>\
    \ zero_one_knapsack_min_weight_for_value(\n    const std::vector<Weight>& weights,\n\
    \    const std::vector<int>& values,\n    int value_limit,\n    Weight inf = std::numeric_limits<Weight>::max()\
    \ / Weight(4)\n) {\n    return internal::zero_one_knapsack_min_weight_for_value_impl<false>(weights,\
    \ values, value_limit, inf);\n}\n\ntemplate <typename Weight = long long>\nstd::vector<std::vector<Weight>>\
    \ zero_one_knapsack_min_weight_for_value_dp(\n    const std::vector<Weight>& weights,\n\
    \    const std::vector<int>& values,\n    int value_limit,\n    Weight inf = std::numeric_limits<Weight>::max()\
    \ / Weight(4)\n) {\n    return internal::zero_one_knapsack_min_weight_for_value_impl<true>(weights,\
    \ values, value_limit, inf);\n}\n\ntemplate <class Value, class Weight = int>\n\
    struct KnapsackResult {\n    Value value{};\n    Weight weight{};\n    std::vector<int>\
    \ indices;\n};\n\ntemplate <class Value>\nstruct BoundedKnapsackResult {\n   \
    \ Value value{};\n    int weight = 0;\n    std::vector<int> counts;\n};\n\ntemplate\
    \ <class Value>\nBoundedKnapsackResult<Value> bounded_knapsack_with_restore(\n\
    \    const std::vector<int>& weights, const std::vector<Value>& values,\n    const\
    \ std::vector<int>& counts, int capacity\n) {\n    assert(weights.size() == values.size()\
    \ && weights.size() == counts.size());\n    assert(weights.size() <= std::numeric_limits<int>::max()\
    \ && capacity >= 0);\n    BoundedKnapsackResult<Value> result;\n    result.counts.resize(weights.size());\n\
    \    std::deque<std::pair<int, Value>> candidates;\n    auto split = [&](int l,\
    \ int mid, int r, int cap) {\n        std::vector<Value> left(std::size_t(cap)\
    \ + 1), right(left.size());\n        for (int i = l; i < r; ++i) {\n         \
    \   internal::bounded_knapsack_add_item<Value>(\n                i < mid ? left\
    \ : right, weights[i], values[i], counts[i], candidates);\n        }\n       \
    \ int best = 0;\n        for (int c = cap; c > 0; --c) {\n            if (left[best]\
    \ + right[cap - best] < left[c] + right[cap - c]) best = c;\n        }\n     \
    \   return best;\n    };\n    auto restore = [&](auto& self, int l, int r, int\
    \ cap) -> void {\n        if (!cap || r - l <= 1) {\n            for (int i =\
    \ l; i < r; ++i) {\n                assert(weights[i] >= 0 && counts[i] >= 0);\n\
    \                if (!(Value{} < values[i])) continue;\n                int k\
    \ = weights[i] ? std::min(counts[i], cap / weights[i]) : counts[i];\n        \
    \        result.counts[i] = k;\n                result.weight += k * weights[i];\n\
    \                result.value += Value(k) * values[i];\n            }\n      \
    \      return;\n        }\n        int mid = l + (r - l) / 2;\n        int c =\
    \ split(l, mid, r, cap);\n        self(self, l, mid, c);\n        self(self, mid,\
    \ r, cap - c);\n    };\n    restore(restore, 0, int(weights.size()), capacity);\n\
    \    return result;\n}\n\n// Split the capacity between two disjoint item ranges.\
    \ The rows are local\n// to split(), so they are released before either child\
    \ is visited.\ntemplate <class Value>\nKnapsackResult<Value> zero_one_knapsack_with_restore(\n\
    \    const std::vector<int>& weights, const std::vector<Value>& values, int capacity\n\
    ) {\n    assert(weights.size() == values.size() && weights.size() <= std::numeric_limits<int>::max());\n\
    \    assert(capacity >= 0);\n    KnapsackResult<Value> result;\n    auto split\
    \ = [&](int l, int mid, int r, int cap) {\n        std::vector<Value> left(std::size_t(cap)\
    \ + 1), right(left.size());\n        for (int i = l; i < mid; ++i) internal::knapsack_add_item<Value>(left,\
    \ weights[i], values[i]);\n        for (int i = mid; i < r; ++i) internal::knapsack_add_item<Value>(right,\
    \ weights[i], values[i]);\n        int best = 0;\n        for (int c = cap; c\
    \ > 0; --c) {\n            if (left[best] + right[cap - best] < left[c] + right[cap\
    \ - c]) best = c;\n        }\n        return best;\n    };\n    auto restore =\
    \ [&](auto& self, int l, int r, int cap) -> void {\n        if (!cap || r - l\
    \ <= 1) {\n            // A zero capacity can still select every profitable free\
    \ item.\n            for (int i = l; i < r; ++i) {\n                assert(weights[i]\
    \ >= 0);\n                if (weights[i] <= cap && Value{} < values[i]) {\n  \
    \                  result.indices.push_back(i);\n                    result.weight\
    \ += weights[i];\n                    result.value += values[i];\n           \
    \     }\n            }\n            return;\n        }\n        const int mid\
    \ = l + (r - l) / 2;\n        const int c = split(l, mid, r, cap);\n        self(self,\
    \ l, mid, c);\n        self(self, mid, r, cap - c);\n    };\n    restore(restore,\
    \ 0, int(weights.size()), capacity);\n    return result;\n}\n\n// Minimum weight\
    \ for an exact target. Keep reachability separate so a\n// representable optimum\
    \ equal to numeric_limits<Weight>::max() is valid.\ntemplate <class Weight>\n\
    std::optional<KnapsackResult<int, Weight>> zero_one_knapsack_min_weight_for_value_with_restore(\n\
    \    const std::vector<Weight>& weights, const std::vector<int>& values, int target\n\
    ) {\n    assert(weights.size() == values.size() && weights.size() <= std::numeric_limits<int>::max());\n\
    \    assert(target >= 0);\n    for (int i = 0; i < int(weights.size()); ++i) assert(Weight{}\
    \ <= weights[i] && values[i] >= 0);\n    KnapsackResult<int, Weight> result;\n\
    \    result.value = target;\n    auto split = [&](int l, int mid, int r, int goal)\
    \ {\n        internal::KnapsackCosts<Weight> left(weights, values, l, mid, goal);\n\
    \        internal::KnapsackCosts<Weight> right(weights, values, mid, r, goal);\n\
    \        int best = -1;\n        Weight minimum{};\n        for (int v = goal;\
    \ v >= 0; --v) {\n            if (!left.reachable[v] || !right.reachable[goal\
    \ - v]) continue;\n            const Weight a = left.cost[v], b = right.cost[goal\
    \ - v];\n            if (!internal::knapsack_weight_fits(a, b)) continue;\n  \
    \          if (best == -1 || a + b < minimum) {\n                best = v;\n \
    \               minimum = a + b;\n            }\n        }\n        return best;\n\
    \    };\n    auto restore = [&](auto& self, int l, int r, int goal) -> bool {\n\
    \        if (!goal) return true;\n        if (r - l <= 1) {\n            if (l\
    \ == r || values[l] != goal) return false;\n            result.indices.push_back(l);\n\
    \            result.weight += weights[l];\n            return true;\n        }\n\
    \        const int mid = l + (r - l) / 2;\n        const int v = split(l, mid,\
    \ r, goal);\n        return v >= 0 && self(self, l, mid, v) && self(self, mid,\
    \ r, goal - v);\n    };\n    if (!restore(restore, 0, int(weights.size()), target))\
    \ return std::nullopt;\n    return result;\n}\n\n// Maximize value with a large\
    \ capacity and a small total value.\ntemplate <class Weight>\nKnapsackResult<int,\
    \ Weight> zero_one_knapsack_by_value_with_restore(\n    const std::vector<Weight>&\
    \ weights, const std::vector<int>& values,\n    std::type_identity_t<Weight> capacity\n\
    ) {\n    assert(weights.size() == values.size() && weights.size() <= std::numeric_limits<int>::max());\n\
    \    assert(Weight{} <= capacity);\n    int target = 0;\n    for (int v : values)\
    \ {\n        assert(0 <= v && v <= std::numeric_limits<int>::max() - target);\n\
    \        target += v;\n    }\n    {\n        internal::KnapsackCosts<Weight> row(weights,\
    \ values, 0, int(weights.size()), target);\n        while (!row.reachable[target]\
    \ || capacity < row.cost[target]) --target;\n    }\n    auto result = zero_one_knapsack_min_weight_for_value_with_restore(weights,\
    \ values, target);\n    assert(result);\n    return std::move(*result);\n}\n\n\
    }  // namespace algo\n}  // namespace m1une\n\n\n#line 12 \"verify/algo/dp/knapsack.test.cpp\"\
    \n\nstd::vector<char> naive_subset_sum(const std::vector<int>& weights, int limit)\
    \ {\n    std::vector<char> reachable(limit + 1, 0);\n    reachable[0] = 1;\n \
    \   for (int weight : weights) {\n        for (int sum = limit; weight <= sum;\
    \ --sum) {\n            if (reachable[sum - weight]) reachable[sum] = 1;\n   \
    \     }\n    }\n    return reachable;\n}\n\nint naive_subset_sum_max_value(const\
    \ std::vector<int>& weights, int limit) {\n    const std::vector<char> reachable\
    \ = naive_subset_sum(weights, limit);\n    for (int sum = limit; 0 <= sum; --sum)\
    \ {\n        if (reachable[sum]) return sum;\n    }\n    return 0;\n}\n\nstd::vector<long\
    \ long> naive_zero_one_max_value(\n    const std::vector<int>& weights,\n    const\
    \ std::vector<long long>& values,\n    int capacity\n) {\n    std::vector<long\
    \ long> result(capacity + 1, 0);\n    const int n = int(weights.size());\n   \
    \ for (int mask = 0; mask < (1 << n); ++mask) {\n        int weight = 0;\n   \
    \     long long value = 0;\n        for (int i = 0; i < n; ++i) {\n          \
    \  if ((mask >> i) & 1) {\n                weight += weights[i];\n           \
    \     value += values[i];\n            }\n        }\n        if (weight <= capacity)\
    \ {\n            for (int current = weight; current <= capacity; ++current) {\n\
    \                result[current] = std::max(result[current], value);\n       \
    \     }\n        }\n    }\n    return result;\n}\n\nstd::vector<long long> naive_bounded_max_value(\n\
    \    const std::vector<int>& weights,\n    const std::vector<long long>& values,\n\
    \    const std::vector<int>& counts,\n    int capacity\n) {\n    std::vector<long\
    \ long> result(capacity + 1, 0);\n    const int n = int(weights.size());\n\n \
    \   auto dfs = [&](auto& self, int item, int weight, long long value) -> void\
    \ {\n        if (item == n) {\n            if (weight <= capacity) {\n       \
    \         for (int current = weight; current <= capacity; ++current) {\n     \
    \               result[current] = std::max(result[current], value);\n        \
    \        }\n            }\n            return;\n        }\n        for (int take\
    \ = 0; take <= counts[item]; ++take) {\n            self(self, item + 1, weight\
    \ + weights[item] * take, value + values[item] * take);\n        }\n    };\n \
    \   dfs(dfs, 0, 0, 0);\n    return result;\n}\n\nstd::vector<long long> naive_min_weight_for_value(\n\
    \    const std::vector<long long>& weights,\n    const std::vector<int>& values,\n\
    \    int value_limit\n) {\n    const long long inf = std::numeric_limits<long\
    \ long>::max() / 4;\n    std::vector<long long> result(value_limit + 1, inf);\n\
    \    const int n = int(weights.size());\n    for (int mask = 0; mask < (1 << n);\
    \ ++mask) {\n        long long weight = 0;\n        int value = 0;\n        for\
    \ (int i = 0; i < n; ++i) {\n            if ((mask >> i) & 1) {\n            \
    \    weight += weights[i];\n                value += values[i];\n            }\n\
    \        }\n        if (value <= value_limit) {\n            result[value] = std::min(result[value],\
    \ weight);\n        }\n    }\n    return result;\n}\n\nvoid test_subset_sum()\
    \ {\n    const std::vector<int> limits = {0, 1, 30, 63, 64, 65, 127, 128, 129};\n\
    \    for (int limit : limits) {\n        for (int n = 0; n <= 8; ++n) {\n    \
    \        std::vector<int> weights(n);\n            for (int seed = 0; seed < 60;\
    \ ++seed) {\n                for (int i = 0; i < n; ++i) {\n                 \
    \   weights[i] = (seed * 13 + i * 67) % 140;\n                }\n            \
    \    const std::vector<char> expected = naive_subset_sum(weights, limit);\n  \
    \              assert(m1une::algo::subset_sum_reachable(weights, limit) == expected);\n\
    \                assert(\n                    m1une::algo::subset_sum_max_value(weights,\
    \ limit) ==\n                    naive_subset_sum_max_value(weights, limit)\n\
    \                );\n            }\n        }\n    }\n}\n\nvoid test_zero_one_knapsack()\
    \ {\n    std::vector<int> weights = {2, 3, 4, 5};\n    std::vector<long long>\
    \ values = {4, 5, 7, 8};\n    assert(\n        m1une::algo::zero_one_knapsack_max_value(weights,\
    \ values, 10)\n        == naive_zero_one_max_value(weights, values, 10)\n    );\n\
    }\n\nvoid test_bounded_knapsack() {\n    std::vector<int> weights = {0, 2, 3};\n\
    \    std::vector<long long> values = {5, 3, 4};\n    std::vector<int> counts =\
    \ {2, 3, 2};\n    assert(\n        m1une::algo::bounded_knapsack_max_value(weights,\
    \ values, counts, 10)\n        == naive_bounded_max_value(weights, values, counts,\
    \ 10)\n    );\n}\n\nvoid test_min_weight_for_value() {\n    std::vector<long long>\
    \ weights = {3, 2, 5, 7};\n    std::vector<int> values = {4, 3, 6, 8};\n    assert(\n\
    \        m1une::algo::zero_one_knapsack_min_weight_for_value(weights, values,\
    \ 20)\n        == naive_min_weight_for_value(weights, values, 20)\n    );\n}\n\
    \nvoid test_extremes() {\n    using namespace m1une::algo;\n    assert(zero_one_knapsack_max_value<unsigned>({1},\
    \ {7}, 1)[1] == 7);\n    assert(bounded_knapsack_max_value<unsigned>({1}, {7},\
    \ {1}, 1)[1] == 7);\n    assert(bounded_knapsack_max_value<int>({INT_MAX}, {5},\
    \ {1}, 1)[1] == 0);\n    assert(bounded_knapsack_max_value<int>({1, 1}, {0, 1500000000},\
    \ {2, 1}, 2)[2] == 1500000000);\n    assert(bounded_knapsack_max_value<long long>({1},\
    \ {LLONG_MAX}, {1}, 3)[3] == LLONG_MAX);\n    assert(bounded_knapsack_max_value<unsigned\
    \ long long>({1}, {ULLONG_MAX}, {1}, 3)[3] == ULLONG_MAX);\n    assert(zero_one_knapsack_min_weight_for_value<int>({600000000},\
    \ {1}, 1)[1] == 600000000);\n    const auto costs = zero_one_knapsack_min_weight_for_value<int>(\n\
    \        {5, 3, INT_MAX}, {1, 2, 4}, 6, 5\n    );\n    assert(costs[3] == 8 &&\
    \ costs[4] == INT_MAX && costs[5] == 5);\n    const auto large = zero_one_knapsack_min_weight_for_value<unsigned>(\n\
    \        {UINT_MAX, 1, 7}, {1, 1, 2}, 2\n    );\n    assert(large[2] == 7);\n\
    }\n\nvoid test_randomized() {\n    using namespace m1une::algo;\n    std::mt19937\
    \ rng(314159);\n    for (int trial = 0; trial < 300; ++trial) {\n        const\
    \ int n = rng() % 8, limit = rng() % 18;\n        std::vector<int> weights(n),\
    \ counts(n), scores(n);\n        std::vector<long long> values(n);\n        for\
    \ (int i = 0; i < n; ++i) {\n            weights[i] = rng() % 9;\n           \
    \ counts[i] = rng() % 4;\n            scores[i] = rng() % 9;\n            values[i]\
    \ = int(rng() % 20) - 6;\n        }\n        assert(zero_one_knapsack_max_value(weights,\
    \ values, limit) ==\n               naive_zero_one_max_value(weights, values,\
    \ limit));\n        assert(bounded_knapsack_max_value(weights, values, counts,\
    \ limit) ==\n               naive_bounded_max_value(weights, values, counts, limit));\n\
    \        const std::vector<long long> costs(weights.begin(), weights.end());\n\
    \        assert(zero_one_knapsack_min_weight_for_value(costs, scores, limit) ==\n\
    \               naive_min_weight_for_value(costs, scores, limit));\n        const\
    \ auto sums = subset_sum_reachable_dp(weights, limit);\n        const auto single\
    \ = zero_one_knapsack_max_value_dp(weights, values, limit);\n        const auto\
    \ bounded = bounded_knapsack_max_value_dp(weights, values, counts, limit);\n \
    \       const auto minimum = zero_one_knapsack_min_weight_for_value_dp(costs,\
    \ scores, limit);\n        assert(int(sums.size()) == n + 1 && sums.size() ==\
    \ single.size());\n        assert(sums.size() == bounded.size() && sums.size()\
    \ == minimum.size());\n        for (int i = 0; i <= n; i++) {\n            std::vector<int>\
    \ w(weights.begin(), weights.begin() + i);\n            std::vector<int> c(counts.begin(),\
    \ counts.begin() + i);\n            std::vector<int> s(scores.begin(), scores.begin()\
    \ + i);\n            std::vector<long long> v(values.begin(), values.begin() +\
    \ i);\n            std::vector<long long> cost(costs.begin(), costs.begin() +\
    \ i);\n            assert(sums[i] == naive_subset_sum(w, limit));\n          \
    \  assert(single[i] == naive_zero_one_max_value(w, v, limit));\n            assert(bounded[i]\
    \ == naive_bounded_max_value(w, v, c, limit));\n            assert(minimum[i]\
    \ == naive_min_weight_for_value(cost, s, limit));\n        }\n        const std::vector<unsigned>\
    \ positive(scores.begin(), scores.end());\n        values.assign(scores.begin(),\
    \ scores.end());\n        const auto result = bounded_knapsack_max_value(weights,\
    \ positive, counts, limit);\n        const auto expected = naive_bounded_max_value(weights,\
    \ values, counts, limit);\n        assert(std::equal(result.begin(), result.end(),\
    \ expected.begin()));\n    }\n}\n\nint main() {\n    test_extremes();\n    test_randomized();\n\
    \    m1une::utilities::FastInput fast_input;\n    m1une::utilities::FastOutput\
    \ fast_output;\n\n    test_subset_sum();\n    test_zero_one_knapsack();\n    test_bounded_knapsack();\n\
    \    test_min_weight_for_value();\n\n    int n;\n    fast_input >> n;\n    std::vector<int>\
    \ weights(n);\n    for (int& weight : weights) fast_input >> weight;\n\n    int\
    \ query_count;\n    fast_input >> query_count;\n    while (query_count--) {\n\
    \        int target;\n        fast_input >> target;\n        const bool reachable\
    \ =\n            m1une::algo::subset_sum_max_value(weights, target) == target;\n\
    \        fast_output << (reachable ? \"yes\" : \"no\") << '\\n';\n    }\n}\n"
  code: "#define PROBLEM \"https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=ALDS1_5_A\"\
    \n\n#include <algorithm>\n#include <cassert>\n#include <climits>\n#include <random>\n\
    #include \"../../../utilities/fast_io.hpp\"\n#include <limits>\n#include <vector>\n\
    \n#include \"../../../algo/dp/knapsack.hpp\"\n\nstd::vector<char> naive_subset_sum(const\
    \ std::vector<int>& weights, int limit) {\n    std::vector<char> reachable(limit\
    \ + 1, 0);\n    reachable[0] = 1;\n    for (int weight : weights) {\n        for\
    \ (int sum = limit; weight <= sum; --sum) {\n            if (reachable[sum - weight])\
    \ reachable[sum] = 1;\n        }\n    }\n    return reachable;\n}\n\nint naive_subset_sum_max_value(const\
    \ std::vector<int>& weights, int limit) {\n    const std::vector<char> reachable\
    \ = naive_subset_sum(weights, limit);\n    for (int sum = limit; 0 <= sum; --sum)\
    \ {\n        if (reachable[sum]) return sum;\n    }\n    return 0;\n}\n\nstd::vector<long\
    \ long> naive_zero_one_max_value(\n    const std::vector<int>& weights,\n    const\
    \ std::vector<long long>& values,\n    int capacity\n) {\n    std::vector<long\
    \ long> result(capacity + 1, 0);\n    const int n = int(weights.size());\n   \
    \ for (int mask = 0; mask < (1 << n); ++mask) {\n        int weight = 0;\n   \
    \     long long value = 0;\n        for (int i = 0; i < n; ++i) {\n          \
    \  if ((mask >> i) & 1) {\n                weight += weights[i];\n           \
    \     value += values[i];\n            }\n        }\n        if (weight <= capacity)\
    \ {\n            for (int current = weight; current <= capacity; ++current) {\n\
    \                result[current] = std::max(result[current], value);\n       \
    \     }\n        }\n    }\n    return result;\n}\n\nstd::vector<long long> naive_bounded_max_value(\n\
    \    const std::vector<int>& weights,\n    const std::vector<long long>& values,\n\
    \    const std::vector<int>& counts,\n    int capacity\n) {\n    std::vector<long\
    \ long> result(capacity + 1, 0);\n    const int n = int(weights.size());\n\n \
    \   auto dfs = [&](auto& self, int item, int weight, long long value) -> void\
    \ {\n        if (item == n) {\n            if (weight <= capacity) {\n       \
    \         for (int current = weight; current <= capacity; ++current) {\n     \
    \               result[current] = std::max(result[current], value);\n        \
    \        }\n            }\n            return;\n        }\n        for (int take\
    \ = 0; take <= counts[item]; ++take) {\n            self(self, item + 1, weight\
    \ + weights[item] * take, value + values[item] * take);\n        }\n    };\n \
    \   dfs(dfs, 0, 0, 0);\n    return result;\n}\n\nstd::vector<long long> naive_min_weight_for_value(\n\
    \    const std::vector<long long>& weights,\n    const std::vector<int>& values,\n\
    \    int value_limit\n) {\n    const long long inf = std::numeric_limits<long\
    \ long>::max() / 4;\n    std::vector<long long> result(value_limit + 1, inf);\n\
    \    const int n = int(weights.size());\n    for (int mask = 0; mask < (1 << n);\
    \ ++mask) {\n        long long weight = 0;\n        int value = 0;\n        for\
    \ (int i = 0; i < n; ++i) {\n            if ((mask >> i) & 1) {\n            \
    \    weight += weights[i];\n                value += values[i];\n            }\n\
    \        }\n        if (value <= value_limit) {\n            result[value] = std::min(result[value],\
    \ weight);\n        }\n    }\n    return result;\n}\n\nvoid test_subset_sum()\
    \ {\n    const std::vector<int> limits = {0, 1, 30, 63, 64, 65, 127, 128, 129};\n\
    \    for (int limit : limits) {\n        for (int n = 0; n <= 8; ++n) {\n    \
    \        std::vector<int> weights(n);\n            for (int seed = 0; seed < 60;\
    \ ++seed) {\n                for (int i = 0; i < n; ++i) {\n                 \
    \   weights[i] = (seed * 13 + i * 67) % 140;\n                }\n            \
    \    const std::vector<char> expected = naive_subset_sum(weights, limit);\n  \
    \              assert(m1une::algo::subset_sum_reachable(weights, limit) == expected);\n\
    \                assert(\n                    m1une::algo::subset_sum_max_value(weights,\
    \ limit) ==\n                    naive_subset_sum_max_value(weights, limit)\n\
    \                );\n            }\n        }\n    }\n}\n\nvoid test_zero_one_knapsack()\
    \ {\n    std::vector<int> weights = {2, 3, 4, 5};\n    std::vector<long long>\
    \ values = {4, 5, 7, 8};\n    assert(\n        m1une::algo::zero_one_knapsack_max_value(weights,\
    \ values, 10)\n        == naive_zero_one_max_value(weights, values, 10)\n    );\n\
    }\n\nvoid test_bounded_knapsack() {\n    std::vector<int> weights = {0, 2, 3};\n\
    \    std::vector<long long> values = {5, 3, 4};\n    std::vector<int> counts =\
    \ {2, 3, 2};\n    assert(\n        m1une::algo::bounded_knapsack_max_value(weights,\
    \ values, counts, 10)\n        == naive_bounded_max_value(weights, values, counts,\
    \ 10)\n    );\n}\n\nvoid test_min_weight_for_value() {\n    std::vector<long long>\
    \ weights = {3, 2, 5, 7};\n    std::vector<int> values = {4, 3, 6, 8};\n    assert(\n\
    \        m1une::algo::zero_one_knapsack_min_weight_for_value(weights, values,\
    \ 20)\n        == naive_min_weight_for_value(weights, values, 20)\n    );\n}\n\
    \nvoid test_extremes() {\n    using namespace m1une::algo;\n    assert(zero_one_knapsack_max_value<unsigned>({1},\
    \ {7}, 1)[1] == 7);\n    assert(bounded_knapsack_max_value<unsigned>({1}, {7},\
    \ {1}, 1)[1] == 7);\n    assert(bounded_knapsack_max_value<int>({INT_MAX}, {5},\
    \ {1}, 1)[1] == 0);\n    assert(bounded_knapsack_max_value<int>({1, 1}, {0, 1500000000},\
    \ {2, 1}, 2)[2] == 1500000000);\n    assert(bounded_knapsack_max_value<long long>({1},\
    \ {LLONG_MAX}, {1}, 3)[3] == LLONG_MAX);\n    assert(bounded_knapsack_max_value<unsigned\
    \ long long>({1}, {ULLONG_MAX}, {1}, 3)[3] == ULLONG_MAX);\n    assert(zero_one_knapsack_min_weight_for_value<int>({600000000},\
    \ {1}, 1)[1] == 600000000);\n    const auto costs = zero_one_knapsack_min_weight_for_value<int>(\n\
    \        {5, 3, INT_MAX}, {1, 2, 4}, 6, 5\n    );\n    assert(costs[3] == 8 &&\
    \ costs[4] == INT_MAX && costs[5] == 5);\n    const auto large = zero_one_knapsack_min_weight_for_value<unsigned>(\n\
    \        {UINT_MAX, 1, 7}, {1, 1, 2}, 2\n    );\n    assert(large[2] == 7);\n\
    }\n\nvoid test_randomized() {\n    using namespace m1une::algo;\n    std::mt19937\
    \ rng(314159);\n    for (int trial = 0; trial < 300; ++trial) {\n        const\
    \ int n = rng() % 8, limit = rng() % 18;\n        std::vector<int> weights(n),\
    \ counts(n), scores(n);\n        std::vector<long long> values(n);\n        for\
    \ (int i = 0; i < n; ++i) {\n            weights[i] = rng() % 9;\n           \
    \ counts[i] = rng() % 4;\n            scores[i] = rng() % 9;\n            values[i]\
    \ = int(rng() % 20) - 6;\n        }\n        assert(zero_one_knapsack_max_value(weights,\
    \ values, limit) ==\n               naive_zero_one_max_value(weights, values,\
    \ limit));\n        assert(bounded_knapsack_max_value(weights, values, counts,\
    \ limit) ==\n               naive_bounded_max_value(weights, values, counts, limit));\n\
    \        const std::vector<long long> costs(weights.begin(), weights.end());\n\
    \        assert(zero_one_knapsack_min_weight_for_value(costs, scores, limit) ==\n\
    \               naive_min_weight_for_value(costs, scores, limit));\n        const\
    \ auto sums = subset_sum_reachable_dp(weights, limit);\n        const auto single\
    \ = zero_one_knapsack_max_value_dp(weights, values, limit);\n        const auto\
    \ bounded = bounded_knapsack_max_value_dp(weights, values, counts, limit);\n \
    \       const auto minimum = zero_one_knapsack_min_weight_for_value_dp(costs,\
    \ scores, limit);\n        assert(int(sums.size()) == n + 1 && sums.size() ==\
    \ single.size());\n        assert(sums.size() == bounded.size() && sums.size()\
    \ == minimum.size());\n        for (int i = 0; i <= n; i++) {\n            std::vector<int>\
    \ w(weights.begin(), weights.begin() + i);\n            std::vector<int> c(counts.begin(),\
    \ counts.begin() + i);\n            std::vector<int> s(scores.begin(), scores.begin()\
    \ + i);\n            std::vector<long long> v(values.begin(), values.begin() +\
    \ i);\n            std::vector<long long> cost(costs.begin(), costs.begin() +\
    \ i);\n            assert(sums[i] == naive_subset_sum(w, limit));\n          \
    \  assert(single[i] == naive_zero_one_max_value(w, v, limit));\n            assert(bounded[i]\
    \ == naive_bounded_max_value(w, v, c, limit));\n            assert(minimum[i]\
    \ == naive_min_weight_for_value(cost, s, limit));\n        }\n        const std::vector<unsigned>\
    \ positive(scores.begin(), scores.end());\n        values.assign(scores.begin(),\
    \ scores.end());\n        const auto result = bounded_knapsack_max_value(weights,\
    \ positive, counts, limit);\n        const auto expected = naive_bounded_max_value(weights,\
    \ values, counts, limit);\n        assert(std::equal(result.begin(), result.end(),\
    \ expected.begin()));\n    }\n}\n\nint main() {\n    test_extremes();\n    test_randomized();\n\
    \    m1une::utilities::FastInput fast_input;\n    m1une::utilities::FastOutput\
    \ fast_output;\n\n    test_subset_sum();\n    test_zero_one_knapsack();\n    test_bounded_knapsack();\n\
    \    test_min_weight_for_value();\n\n    int n;\n    fast_input >> n;\n    std::vector<int>\
    \ weights(n);\n    for (int& weight : weights) fast_input >> weight;\n\n    int\
    \ query_count;\n    fast_input >> query_count;\n    while (query_count--) {\n\
    \        int target;\n        fast_input >> target;\n        const bool reachable\
    \ =\n            m1une::algo::subset_sum_max_value(weights, target) == target;\n\
    \        fast_output << (reachable ? \"yes\" : \"no\") << '\\n';\n    }\n}\n"
  dependsOn:
  - utilities/fast_io.hpp
  - algo/dp/knapsack.hpp
  - utilities/detail/bit_shift.hpp
  isVerificationFile: true
  path: verify/algo/dp/knapsack.test.cpp
  requiredBy: []
  timestamp: '2026-12-24 16:05:29+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/algo/dp/knapsack.test.cpp
layout: document
redirect_from:
- /verify/verify/algo/dp/knapsack.test.cpp
- /verify/verify/algo/dp/knapsack.test.cpp.html
title: verify/algo/dp/knapsack.test.cpp
---
