---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: math/combinatorics.hpp
    title: Combinatorics
  - icon: ':heavy_check_mark:'
    path: math/fps/all.hpp
    title: Formal Power Series All
  - icon: ':heavy_check_mark:'
    path: math/fps/bivariate_formal_power_series.hpp
    title: Bivariate Formal Power Series Inverse
  - icon: ':heavy_check_mark:'
    path: math/fps/composition.hpp
    title: Formal Power Series Composition
  - icon: ':heavy_check_mark:'
    path: math/fps/compositional_inverse.hpp
    title: Compositional Inverse of Formal Power Series
  - icon: ':heavy_check_mark:'
    path: math/fps/convolution.hpp
    title: Convolution
  - icon: ':heavy_check_mark:'
    path: math/fps/convolution.hpp
    title: Convolution
  - icon: ':heavy_check_mark:'
    path: math/fps/convolution_ll.hpp
    title: Long Long Convolution
  - icon: ':heavy_check_mark:'
    path: math/fps/exponential_generating_function.hpp
    title: Exponential Generating Functions and Binomial Convolution
  - icon: ':heavy_check_mark:'
    path: math/fps/floating_point_convolution.hpp
    title: Floating-Point Convolution
  - icon: ':heavy_check_mark:'
    path: math/fps/formal_power_series.hpp
    title: Formal Power Series
  - icon: ':heavy_check_mark:'
    path: math/fps/formal_power_series.hpp
    title: Formal Power Series
  - icon: ':heavy_check_mark:'
    path: math/fps/geometric_sequence_evaluation.hpp
    title: Geometric-Sequence Polynomial Evaluation and Interpolation
  - icon: ':heavy_check_mark:'
    path: math/fps/half_gcd.hpp
    title: Polynomial Half-GCD
  - icon: ':heavy_check_mark:'
    path: math/fps/internal/ntt998_faster.hpp
    title: math/fps/internal/ntt998_faster.hpp
  - icon: ':heavy_check_mark:'
    path: math/fps/internal/online_convolution.hpp
    title: math/fps/internal/online_convolution.hpp
  - icon: ':heavy_check_mark:'
    path: math/fps/lagrange_interpolation.hpp
    title: Lagrange Interpolation on an Arithmetic Progression
  - icon: ':heavy_check_mark:'
    path: math/fps/lagrange_inversion.hpp
    title: Lagrange Inversion Formula
  - icon: ':heavy_check_mark:'
    path: math/fps/linear_recurrence.hpp
    title: Linear Recurrences and Bostan-Mori
  - icon: ':heavy_check_mark:'
    path: math/fps/middle_product.hpp
    title: Middle Product
  - icon: ':heavy_check_mark:'
    path: math/fps/multipoint_evaluation.hpp
    title: Multipoint Evaluation and Interpolation
  - icon: ':heavy_check_mark:'
    path: math/fps/polynomial_factorization.hpp
    title: Polynomial Factorization
  - icon: ':heavy_check_mark:'
    path: math/fps/polynomial_pow_mod.hpp
    title: Polynomial Modular Exponentiation
  - icon: ':heavy_check_mark:'
    path: math/fps/polynomial_roots.hpp
    title: Polynomial Roots over a Finite Field
  - icon: ':heavy_check_mark:'
    path: math/fps/power_projection.hpp
    title: Power Projection
  - icon: ':heavy_check_mark:'
    path: math/fps/product_of_polynomials.hpp
    title: Product of Polynomial Sequence
  - icon: ':heavy_check_mark:'
    path: math/fps/rational_function.hpp
    title: Sums of Rational Functions and Weighted Power Sums
  - icon: ':heavy_check_mark:'
    path: math/fps/relaxed_convolution.hpp
    title: Relaxed Convolution
  - icon: ':heavy_check_mark:'
    path: math/fps/semi_relaxed_convolution.hpp
    title: Semi-Relaxed Convolution
  - icon: ':heavy_check_mark:'
    path: math/fps/shift_sampling_points.hpp
    title: Shift of Sampling Points of a Polynomial
  - icon: ':heavy_check_mark:'
    path: math/fps/solve_fps_equation.hpp
    title: Solve Formal Power Series Equation
  - icon: ':heavy_check_mark:'
    path: math/fps/sparse_formal_power_series.hpp
    title: Sparse Formal Power Series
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
    path: math/newton_method.hpp
    title: Newton Method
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
    PROBLEM: https://judge.yosupo.jp/problem/division_of_polynomials
    links:
    - https://judge.yosupo.jp/problem/division_of_polynomials
  bundledCode: "#line 1 \"verify/math/fps/fps_algorithms.test.cpp\"\n#define PROBLEM\
    \ \"https://judge.yosupo.jp/problem/division_of_polynomials\"\n\n#include <cassert>\n\
    #include <cstdint>\n#line 1 \"utilities/fast_io.hpp\"\n\n\n\n#include <algorithm>\n\
    #include <array>\n#include <cerrno>\n#include <charconv>\n#include <cstddef>\n\
    #include <cstdio>\n#include <cstdlib>\n#line 12 \"utilities/fast_io.hpp\"\n#include\
    \ <cstring>\n#include <iterator>\n#include <string>\n#include <sys/stat.h>\n#include\
    \ <type_traits>\n#include <utility>\n#include <unistd.h>\n#include <vector>\n\n\
    namespace m1une {\nnamespace utilities {\n\nstruct FastOutput;\n\nnamespace internal\
    \ {\n\n// Shared with the convenience helpers in template.hpp.\ninline FastOutput*\
    \ standard_output_instance = nullptr;\n\n// Detect std::begin(x), std::end(x).\n\
    template <class T, class = void>\nstruct is_range : std::false_type {};\n\ntemplate\
    \ <class T>\nstruct is_range<T, std::void_t<\n    decltype(std::begin(std::declval<T&>())),\n\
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
    \ m1une\n\n\n#line 6 \"verify/math/fps/fps_algorithms.test.cpp\"\n#include <random>\n\
    #line 9 \"verify/math/fps/fps_algorithms.test.cpp\"\n\n#line 1 \"math/fps/all.hpp\"\
    \n\n\n\n#line 1 \"math/fps/bivariate_formal_power_series.hpp\"\n\n\n\n#line 5\
    \ \"math/fps/bivariate_formal_power_series.hpp\"\n#include <bit>\n#line 9 \"math/fps/bivariate_formal_power_series.hpp\"\
    \n\n#line 1 \"math/fps/formal_power_series.hpp\"\n\n\n\n#line 7 \"math/fps/formal_power_series.hpp\"\
    \n#include <optional>\n#line 10 \"math/fps/formal_power_series.hpp\"\n\n#line\
    \ 1 \"math/modular_square_root.hpp\"\n\n\n\n#line 8 \"math/modular_square_root.hpp\"\
    \n\nnamespace m1une {\nnamespace math {\n\nnamespace internal {\n\ninline uint64_t\
    \ modular_square_root_multiply(uint64_t lhs, uint64_t rhs, uint64_t mod) {\n \
    \   return static_cast<uint64_t>(static_cast<unsigned __int128>(lhs) * rhs % mod);\n\
    }\n\ninline uint64_t modular_square_root_power(uint64_t base, uint64_t exponent,\
    \ uint64_t mod) {\n    uint64_t result = 1 % mod;\n    while (exponent > 0) {\n\
    \        if (exponent & 1) result = modular_square_root_multiply(result, base,\
    \ mod);\n        base = modular_square_root_multiply(base, base, mod);\n     \
    \   exponent >>= 1;\n    }\n    return result;\n}\n\n}  // namespace internal\n\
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
    \ namespace math\n}  // namespace m1une\n\n\n#line 1 \"math/fps/convolution.hpp\"\
    \n\n\n\n#line 9 \"math/fps/convolution.hpp\"\n#include <new>\n#line 13 \"math/fps/convolution.hpp\"\
    \n\n#if defined(__GNUC__) && !defined(__clang__) && \\\n    (defined(__x86_64__)\
    \ || defined(__i386__)) && \\\n    !defined(M1UNE_FPS_DISABLE_X86_SIMD)\n#include\
    \ <immintrin.h>\n#define M1UNE_FPS_HAS_X86_SIMD 1\n// Defer target selection until\
    \ compilation. The documentation bundler uses\n// -fpreprocessed -dD, where a\
    \ target pragma can inject extra macro lines.\n#pragma GCC push_options\n_Pragma(\"\
    GCC target(\\\"avx2,bmi\\\")\")\n#endif\n\n#line 1 \"math/fps/internal/ntt998_faster.hpp\"\
    \n\n\n\n#ifdef M1UNE_FPS_HAS_X86_SIMD\n\n#line 9 \"math/fps/internal/ntt998_faster.hpp\"\
    \n\n#include <immintrin.h>\n\nnamespace m1une {\nnamespace fps {\nnamespace internal\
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
    #undef M1UNE_FPS_HAS_X86_SIMD\n#endif\n\n\n#line 13 \"math/fps/formal_power_series.hpp\"\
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
    \ namespace fps\n}  // namespace m1une\n\n\n#line 11 \"math/fps/bivariate_formal_power_series.hpp\"\
    \n\nnamespace m1une::fps {\n\n// Invert f[i][j] = [x^i y^j] f modulo (x^n, y^m).\n\
    template <class Mint>\nstd::vector<std::vector<Mint>> bivariate_fps_inv(const\
    \ std::vector<std::vector<Mint>>& f) {\n    assert(!f.empty() && !f[0].empty()\
    \ && f[0][0] != Mint(0));\n    assert(f.size() <= (1u << 30) && f[0].size() <=\
    \ (1u << 30));\n    const int n = int(f.size()), m = int(f[0].size());\n    for\
    \ ([[maybe_unused]] const auto& row : f) assert(int(row.size()) == m);\n    using\
    \ Fps = FormalPowerSeries<Mint>;\n    using Row = std::vector<Mint>;\n    std::vector<Row>\
    \ g;\n    g.reserve(n);\n    if (m == 1) {\n        Fps column(n);\n        for\
    \ (int i = 0; i < n; ++i) column[i] = f[i][0];\n        for (Mint x : column.inv())\
    \ g.emplace_back(1, x);\n        return g;\n    }\n    g.push_back(Fps(f[0]).inv());\n\
    \n    // Padding keeps products in y from carrying into the next x degree.\n \
    \   const std::size_t stride = 2 * std::size_t(m) - 1;\n    assert(n == 1 || n\
    \ * stride <= (1u << 29));\n    for (int h = 1; h < n; h *= 2) {\n        const\
    \ int end = std::min(2 * h, n);\n        const std::size_t length = end * stride;\n\
    \        const std::size_t transform = std::bit_ceil(length);\n        const bool\
    \ cyclic = transform >= 64 && (Mint::mod() - 1) % transform == 0;\n        Row\
    \ a(cyclic ? transform : length), b(cyclic ? transform : h * stride);\n      \
    \  for (int i = 0; i < end; ++i) {\n            std::copy_n(f[i].begin(), m, a.begin()\
    \ + i * stride);\n        }\n        for (int i = 0; i < h; ++i) {\n         \
    \   std::copy_n(g[i].begin(), m, b.begin() + i * stride);\n        }\n       \
    \ // Only rows [h,end) are needed in both products. With a cyclic\n        //\
    \ transform of length >= end*stride, every wrapped term lands below h.\n     \
    \   if (cyclic) internal::ntt(b, false);\n        auto multiply_by_g = [&] {\n\
    \            if (cyclic) {\n                internal::ntt(a, false);\n       \
    \         for (std::size_t i = 0; i < transform; ++i) a[i] *= b[i];\n        \
    \        internal::ntt(a, true);\n            } else {\n                a = m1une::fps::convolution(a,\
    \ b);\n                a.resize(length);\n            }\n        };\n        multiply_by_g();\n\
    \        // g <- g - (fg - 1)g. The low h rows of fg - 1 are already zero.\n \
    \       std::fill_n(a.begin(), h * stride, Mint(0));\n        for (int i = h;\
    \ i < end; ++i) {\n            std::fill(a.begin() + i * stride + m, a.begin()\
    \ + (i + 1) * stride, Mint(0));\n        }\n        std::fill(a.begin() + length,\
    \ a.end(), Mint(0));\n        multiply_by_g();\n        for (int i = h; i < end;\
    \ ++i) {\n            auto& row = g.emplace_back(m);\n            for (int j =\
    \ 0; j < m; ++j) row[j] = Mint(0) - a[i * stride + j];\n        }\n    }\n   \
    \ return g;\n}\n\n}  // namespace m1une::fps\n\n\n#line 1 \"math/fps/composition.hpp\"\
    \n\n\n\n#line 10 \"math/fps/composition.hpp\"\n\n#line 1 \"math/fps/middle_product.hpp\"\
    \n\n\n\n#line 9 \"math/fps/middle_product.hpp\"\n\n#line 11 \"math/fps/middle_product.hpp\"\
    \n\nnamespace m1une::fps {\n\n// All complete windows, in order: result[i] = sum_j\
    \ values[i+j] * kernel[j].\ntemplate <class Mint>\nstd::vector<Mint> middle_product(const\
    \ std::vector<Mint>& values,\n                                 const std::vector<Mint>&\
    \ kernel) {\n    if (kernel.size() > values.size()) return {};\n    if (kernel.empty())\
    \ return std::vector<Mint>(values.size() + 1);\n    assert(values.size() <= (1u\
    \ << 30));\n    const int n = int(values.size()), m = int(kernel.size());\n  \
    \  const int count = n - m + 1;\n    if (std::min(count, m) <= 32) {\n       \
    \ std::vector<Mint> result(count);\n        for (int i = 0; i < count; ++i) {\n\
    \            for (int j = 0; j < m; ++j) result[i] += values[i + j] * kernel[j];\n\
    \        }\n        return result;\n    }\n\n    // Only positions [m-1,n) of\
    \ the product with the reversed kernel matter.\n    // A cyclic transform of length\
    \ >= n wraps into [0,m-1) exclusively.\n    if constexpr (internal::has_static_modulus<Mint>::value)\
    \ {\n        const auto length = std::bit_ceil(unsigned(n));\n        if ((Mint::mod()\
    \ - 1) % length == 0) {\n            std::vector<Mint> a(length), b(length);\n\
    \            std::copy(values.begin(), values.end(), a.begin());\n           \
    \ std::reverse_copy(kernel.begin(), kernel.end(), b.begin());\n            internal::ntt(a,\
    \ false);\n            internal::ntt(b, false);\n            for (unsigned i =\
    \ 0; i < length; ++i) a[i] *= b[i];\n            internal::ntt(a, true);\n   \
    \         return std::vector<Mint>(a.begin() + m - 1, a.begin() + n);\n      \
    \  }\n    }\n    const std::vector<Mint> reversed(kernel.rbegin(), kernel.rend());\n\
    \    const auto product = m1une::fps::convolution(values, reversed);\n    return\
    \ std::vector<Mint>(product.begin() + m - 1, product.begin() + n);\n}\n\n}  //\
    \ namespace m1une::fps\n\n\n#line 13 \"math/fps/composition.hpp\"\n\nnamespace\
    \ m1une {\nnamespace fps {\n\nnamespace internal {\n\ntemplate <class Mint>\n\
    using CompositionMatrix = std::vector<std::vector<Mint>>;\n\ntemplate <class Mint>\n\
    CompositionMatrix<Mint> composition_convolution_2d(const CompositionMatrix<Mint>&\
    \ lhs,\n                                                   const CompositionMatrix<Mint>&\
    \ rhs) {\n    const int lhs_height = int(lhs.size());\n    const int rhs_height\
    \ = int(rhs.size());\n    const int lhs_width = int(lhs[0].size());\n    const\
    \ int rhs_width = int(rhs[0].size());\n    const int height = lhs_height + rhs_height\
    \ - 1;\n    const int width = lhs_width + rhs_width - 1;\n\n    std::vector<Mint>\
    \ flattened_lhs(std::size_t(lhs_height) * width);\n    std::vector<Mint> flattened_rhs(std::size_t(rhs_height)\
    \ * width);\n    for (int i = 0; i < lhs_height; i++) {\n        std::copy(lhs[i].begin(),\
    \ lhs[i].end(),\n                  flattened_lhs.begin() + std::size_t(i) * width);\n\
    \    }\n    for (int i = 0; i < rhs_height; i++) {\n        std::copy(rhs[i].begin(),\
    \ rhs[i].end(),\n                  flattened_rhs.begin() + std::size_t(i) * width);\n\
    \    }\n\n    std::vector<Mint> flattened_result = convolution(flattened_lhs,\
    \ flattened_rhs);\n    CompositionMatrix<Mint> result(height, std::vector<Mint>(width));\n\
    \    for (int i = 0; i < height; i++) {\n        std::copy_n(flattened_result.begin()\
    \ + std::size_t(i) * width, width,\n                    result[i].begin());\n\
    \    }\n    return result;\n}\n\n}  // namespace internal\n\n// Returns outer(inner(x))\
    \ modulo x^degree. Formal composition requires inner(0) = 0.\ntemplate <class\
    \ Mint>\nFormalPowerSeries<Mint> compose(const FormalPowerSeries<Mint>& outer,\n\
    \                                const FormalPowerSeries<Mint>& inner, int degree\
    \ = -1) {\n    using Matrix = internal::CompositionMatrix<Mint>;\n    if (degree\
    \ < 0) degree = int(outer.size());\n    assert(degree >= 0);\n    if (degree ==\
    \ 0) return {};\n    assert(inner.empty() || inner[0] == Mint(0));\n\n    FormalPowerSeries<Mint>\
    \ coefficients = outer.pre(degree);\n    FormalPowerSeries<Mint> argument = inner.pre(degree);\n\
    \n    auto transpose_power_projection = [&](auto&& self, Matrix denominator) ->\
    \ Matrix {\n        const int x_degree = int(denominator.size()) - 1;\n      \
    \  const int y_degree = int(denominator[0].size()) - 1;\n        if (x_degree\
    \ == 0) {\n            Matrix result(1, std::vector<Mint>(y_degree + 1));\n  \
    \          std::copy(coefficients.begin(), coefficients.end(), result[0].begin());\n\
    \            return result;\n        }\n\n        Matrix conjugate = denominator;\n\
    \        for (int i = 1; i <= x_degree; i += 2) {\n            for (Mint& value\
    \ : conjugate[i]) value = Mint(0) - value;\n        }\n        Matrix reduced\
    \ = internal::composition_convolution_2d(denominator, conjugate);\n        for\
    \ (int i = 1; i <= x_degree / 2; i++) reduced[i] = std::move(reduced[i << 1]);\n\
    \        reduced.resize(x_degree / 2 + 1);\n        Matrix().swap(denominator);\n\
    \n        Matrix projected = self(self, std::move(reduced));\n        const int\
    \ block_width = 2 * y_degree + 1;\n        std::vector<Mint> expanded(std::size_t(2)\
    \ * (x_degree + 1) * block_width - 1);\n        for (int i = 0; i < int(projected.size());\
    \ i++) {\n            for (int j = 0; j < int(projected[i].size()); j++) {\n \
    \               const int row = 2 * i + (x_degree & 1);\n                expanded[std::size_t(row)\
    \ * block_width + j] = projected[i][j];\n            }\n        }\n\n        std::vector<Mint>\
    \ flattened_conjugate(std::size_t(x_degree + 1) * block_width);\n        for (int\
    \ i = 0; i <= x_degree; i++) {\n            std::copy(conjugate[i].begin(), conjugate[i].end(),\n\
    \                      flattened_conjugate.begin() + std::size_t(i) * block_width);\n\
    \        }\n        std::vector<Mint> middle =\n            middle_product(expanded,\
    \ flattened_conjugate);\n\n        Matrix result(x_degree + 1, std::vector<Mint>(y_degree\
    \ + 1));\n        for (int i = 0; i <= x_degree; i++) {\n            std::copy_n(middle.begin()\
    \ + std::size_t(i) * block_width, y_degree + 1,\n                        result[i].begin());\n\
    \        }\n        return result;\n    };\n\n    Matrix denominator(degree, std::vector<Mint>(2));\n\
    \    denominator[0][0] = Mint(1);\n    for (int i = 0; i < degree; i++) denominator[i][1]\
    \ = Mint(0) - argument[i];\n    Matrix transposed =\n        transpose_power_projection(transpose_power_projection,\
    \ std::move(denominator));\n\n    FormalPowerSeries<Mint> result(degree);\n  \
    \  for (int i = 0; i < degree; i++) result[i] = transposed[i][0];\n    std::reverse(result.begin(),\
    \ result.end());\n    return result;\n}\n\n}  // namespace fps\n}  // namespace\
    \ m1une\n\n\n#line 1 \"math/fps/compositional_inverse.hpp\"\n\n\n\n#line 7 \"\
    math/fps/compositional_inverse.hpp\"\n\n#line 1 \"math/fps/power_projection.hpp\"\
    \n\n\n\n#line 9 \"math/fps/power_projection.hpp\"\n\n#line 11 \"math/fps/power_projection.hpp\"\
    \n\nnamespace m1une {\nnamespace fps {\n\n// Returns [x^degree] g(x) f(x)^k for\
    \ 0 <= k < count.\ntemplate <class Mint>\nFormalPowerSeries<Mint> power_projection(const\
    \ FormalPowerSeries<Mint>& f,\n                                         const\
    \ FormalPowerSeries<Mint>& g,\n                                         int degree,\
    \ int count = -1) {\n    using Fps = FormalPowerSeries<Mint>;\n    assert(degree\
    \ >= 0 && count >= -1);\n    if (count == -1) count = degree + 1;\n    if (count\
    \ == 0) return {};\n    if (degree == 0 || f.size() <= 1 || g.empty() || count\
    \ == 1) {\n        Fps result(count);\n        if (degree < int(g.size())) result[0]\
    \ = g[degree];\n        if (!f.empty() && result[0] != Mint(0)) {\n          \
    \  for (int k = 1; k < count; k++) result[k] = result[k - 1] * f[0];\n       \
    \ }\n        return result;\n    }\n\n    // Extract [x^degree] P(x,y)/(1-y R(x,y)),\
    \ initially P=g, R=f.\n    // Pack each y coefficient into a block padded for\
    \ multiplication in x.\n    int blocks = 1;\n    std::size_t stride = 2 * (std::size_t(degree)\
    \ + 1);\n    std::vector<Mint> p(stride), r(stride);\n    std::copy_n(g.begin(),\
    \ std::min<int>(g.size(), degree + 1), p.begin());\n    std::copy_n(f.begin(),\
    \ std::min<int>(f.size(), degree + 1), r.begin());\n\n    while (degree > 0) {\n\
    \        // Multiply both parts by 1-y R(-x,y). The denominator becomes even\n\
    \        // in x, so keep only terms of P with the requested parity.\n       \
    \ std::vector<Mint> conjugate = r;\n        for (std::size_t i = 1; i < conjugate.size();\
    \ i += 2) {\n            conjugate[i] = Mint(0) - conjugate[i];\n        }\n \
    \       auto pr = convolution(p, conjugate);\n        auto rr = convolution(r,\
    \ conjugate);\n        const int next_blocks = std::min(2 * blocks, count);\n\
    \        const std::size_t next_stride = 2 * (degree / 2 + 1);\n        std::vector<Mint>\
    \ next_p(next_stride * next_blocks), next_r(next_stride * next_blocks);\n    \
    \    for (int j = 0; j < next_blocks; j++) {\n            for (int i = 0; i <=\
    \ degree / 2; i++) {\n                const std::size_t dst = j * next_stride\
    \ + i;\n                const std::size_t src = j * stride + 2 * i;\n        \
    \        if (j < blocks) {\n                    next_p[dst] = p[src + (degree\
    \ & 1)];\n                    next_r[dst] = r[src] + r[src];\n               \
    \ }\n                if (j > 0) {\n                    next_p[dst] -= pr[src -\
    \ stride + (degree & 1)];\n                    next_r[dst] -= rr[src - stride];\n\
    \                }\n            }\n        }\n        p = std::move(next_p);\n\
    \        r = std::move(next_r);\n        stride = next_stride;\n        blocks\
    \ = next_blocks;\n        degree >>= 1;\n    }\n\n    // Only x^0 remains. When\
    \ f(0)=0 the denominator is already 1.\n    Fps result(count);\n    for (int j\
    \ = 0; j < blocks; j++) result[j] = p[j * stride];\n    if (f[0] == Mint(0)) return\
    \ result;\n    Fps denominator(count);\n    denominator[0] = 1;\n    for (int\
    \ j = 0; j < blocks && j + 1 < count; j++) denominator[j + 1] -= r[j * stride];\n\
    \    return (result * denominator.inv(count)).pre(count);\n}\n\ntemplate <class\
    \ Mint>\nFormalPowerSeries<Mint> power_projection(const FormalPowerSeries<Mint>&\
    \ f,\n                                         int degree, int count = -1) {\n\
    \    return power_projection(f, FormalPowerSeries<Mint>{1}, degree, count);\n\
    }\n\n}  // namespace fps\n}  // namespace m1une\n\n\n#line 10 \"math/fps/compositional_inverse.hpp\"\
    \n\nnamespace m1une {\nnamespace fps {\n\ntemplate <class Mint>\nFormalPowerSeries<Mint>\
    \ compositional_inverse(const FormalPowerSeries<Mint>& f,\n                  \
    \                            int degree = -1) {\n    using Fps = FormalPowerSeries<Mint>;\n\
    \    if (degree < 0) degree = int(f.size());\n    assert(degree >= 0);\n    if\
    \ (degree == 0) return {};\n    assert(f.size() >= 2 && f[0] == Mint(0) && f[1]\
    \ != Mint(0));\n    if (degree == 1) return Fps(1);\n\n    const int limit = std::min<int>(degree,\
    \ f.size());\n    if (std::all_of(f.begin() + 2, f.begin() + limit, [](Mint x)\
    \ { return x == Mint(0); })) {\n        Fps result(degree);\n        result[1]\
    \ = f[1].inv();\n        return result;\n    }\n\n    const int d = degree - 1;\n\
    \    if (uint32_t(d) < Mint::mod()) {\n        // For g = inverse(f), Lagrange\
    \ inversion gives\n        // [x^d] f(x)^k / k = [x^(d-k)] (x/g(x))^d / d.\n \
    \       Fps projected = power_projection(f, d);\n        projected >>= 1;\n  \
    \      Fps h = projected.integral();  // Divide the k-th projection by k.\n  \
    \      std::reverse(h.begin(), h.end());\n        h.pop_back();\n\n        //\
    \ Normalize to h = (x / (f[1] * g(x)))^d, so h(0) = 1.\n        h /= h[0];\n \
    \       Fps result = (h.log(d) / Mint(-d)).exp(d);\n        result /= f[1];\n\
    \        result <<= 1;\n        return result;\n    }\n\n    // Division by 1,...,d\
    \ is unavailable in small characteristic.\n    // Newton lifting only needs the\
    \ inverse of the linear coefficient.\n    Fps result(2);\n    result[1] = f[1].inv();\n\
    \n    for (int size = 2; size < degree;) {\n        const int next_size = std::min(size\
    \ << 1, degree);\n        Fps composed = compose(f.pre(next_size), result, next_size);\n\
    \        const int correction_size = next_size - size;\n        Fps inverse_derivative\
    \ = composed.derivative().inv(correction_size);\n        composed[1] -= Mint(1);\n\
    \        Fps inverse_jacobian =\n            (result.derivative().pre(correction_size)\
    \ * inverse_derivative)\n                .pre(correction_size);\n        Fps correction\
    \ = ((composed >> size) * inverse_jacobian).pre(correction_size);\n        correction\
    \ <<= size;\n\n        result = result.pre(next_size) - correction;\n        result.resize(next_size);\n\
    \        size = next_size;\n    }\n    return result;\n}\n\n}  // namespace fps\n\
    }  // namespace m1une\n\n\n#line 1 \"math/fps/convolution_ll.hpp\"\n\n\n\n#line\
    \ 6 \"math/fps/convolution_ll.hpp\"\n#include <limits>\n#line 8 \"math/fps/convolution_ll.hpp\"\
    \n\n#line 11 \"math/fps/convolution_ll.hpp\"\n\nnamespace m1une {\nnamespace fps\
    \ {\n\n// Exact convolution of signed 64-bit coefficients.\n// Every result coefficient\
    \ must fit in long long.\ninline std::vector<long long> convolution_ll(\n    const\
    \ std::vector<long long>& first,\n    const std::vector<long long>& second\n)\
    \ {\n    if (first.empty() || second.empty()) return {};\n    std::size_t result_size\
    \ = first.size() + second.size() - 1;\n    assert(result_size <= (std::size_t(1)\
    \ << 24));\n\n    using Mint1 = math::ModInt<167772161>;\n    using Mint2 = math::ModInt<469762049>;\n\
    \    using Mint3 = math::ModInt<754974721>;\n\n    auto convolve = [&]<class Mint>()\
    \ {\n        std::vector<Mint> converted_first(first.size());\n        std::vector<Mint>\
    \ converted_second(second.size());\n        for (int index = 0; index < int(first.size());\
    \ index++) {\n            converted_first[index] = Mint(first[index]);\n     \
    \   }\n        for (int index = 0; index < int(second.size()); index++) {\n  \
    \          converted_second[index] = Mint(second[index]);\n        }\n       \
    \ return convolution(converted_first, converted_second);\n    };\n\n    std::vector<Mint1>\
    \ result1 = convolve.template operator()<Mint1>();\n    std::vector<Mint2> result2\
    \ = convolve.template operator()<Mint2>();\n    std::vector<Mint3> result3 = convolve.template\
    \ operator()<Mint3>();\n\n    static const std::uint64_t inverse_mod1_mod2 =\n\
    \        Mint2(Mint1::mod()).inv().val();\n    static const std::uint64_t mod1_mod2\
    \ =\n        std::uint64_t(Mint1::mod()) * Mint2::mod();\n    static const std::uint64_t\
    \ inverse_mod1_mod2_mod3 =\n        Mint3(mod1_mod2 % Mint3::mod()).inv().val();\n\
    \    static const unsigned __int128 crt_modulus =\n        static_cast<unsigned\
    \ __int128>(mod1_mod2) * Mint3::mod();\n\n    std::vector<long long> result(result_size);\n\
    \    for (int index = 0; index < int(result_size); index++) {\n        std::uint64_t\
    \ residue1 = result1[index].val();\n        std::uint64_t residue2 = result2[index].val();\n\
    \        std::uint64_t residue3 = result3[index].val();\n\n        std::uint64_t\
    \ second_digit =\n            (residue2 + Mint2::mod() - residue1 % Mint2::mod())\
    \ %\n            Mint2::mod();\n        second_digit = second_digit * inverse_mod1_mod2\
    \ % Mint2::mod();\n        std::uint64_t first_two =\n            residue1 + std::uint64_t(Mint1::mod())\
    \ * second_digit;\n\n        std::uint64_t third_digit =\n            (residue3\
    \ + Mint3::mod() - first_two % Mint3::mod()) %\n            Mint3::mod();\n  \
    \      third_digit =\n            third_digit * inverse_mod1_mod2_mod3 % Mint3::mod();\n\
    \n        unsigned __int128 reconstructed =\n            first_two + static_cast<unsigned\
    \ __int128>(mod1_mod2) * third_digit;\n        __int128 centered = reconstructed\
    \ <= crt_modulus / 2\n                                ? static_cast<__int128>(reconstructed)\n\
    \                                : -static_cast<__int128>(crt_modulus - reconstructed);\n\
    \        assert(std::numeric_limits<long long>::min() <= centered);\n        assert(centered\
    \ <= std::numeric_limits<long long>::max());\n        result[index] = static_cast<long\
    \ long>(centered);\n    }\n    return result;\n}\n\n}  // namespace fps\n}  //\
    \ namespace m1une\n\n\n#line 1 \"math/fps/exponential_generating_function.hpp\"\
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
    \ math\n}  // namespace m1une\n\n\n#line 12 \"math/fps/exponential_generating_function.hpp\"\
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
    }\n\n}  // namespace m1une::fps\n\n\n#line 1 \"math/fps/floating_point_convolution.hpp\"\
    \n\n\n\n#line 6 \"math/fps/floating_point_convolution.hpp\"\n#include <cmath>\n\
    #include <complex>\n#include <concepts>\n#include <numbers>\n#line 12 \"math/fps/floating_point_convolution.hpp\"\
    \n\nnamespace m1une {\nnamespace fps {\n\nnamespace floating_point_convolution_detail\
    \ {\n\ntemplate <std::floating_point Real>\nvoid fft(std::vector<std::complex<Real>>&\
    \ values, bool inverse) {\n    int size = int(values.size());\n    for (int index\
    \ = 1, reversed = 0; index < size; ++index) {\n        int bit = size >> 1;\n\
    \        while (reversed & bit) {\n            reversed ^= bit;\n            bit\
    \ >>= 1;\n        }\n        reversed ^= bit;\n        if (index < reversed) std::swap(values[index],\
    \ values[reversed]);\n    }\n\n    for (int length = 2; length <= size; length\
    \ <<= 1) {\n        Real angle = Real(2) * std::numbers::pi_v<Real> / Real(length);\n\
    \        if (inverse) angle = -angle;\n        std::complex<Real> step(std::cos(angle),\
    \ std::sin(angle));\n        int half = length >> 1;\n        for (int offset\
    \ = 0; offset < size; offset += length) {\n            std::complex<Real> root(1,\
    \ 0);\n            for (int index = 0; index < half; ++index) {\n            \
    \    std::complex<Real> even = values[offset + index];\n                std::complex<Real>\
    \ odd = values[offset + index + half] * root;\n                values[offset +\
    \ index] = even + odd;\n                values[offset + index + half] = even -\
    \ odd;\n                root *= step;\n            }\n        }\n    }\n\n   \
    \ if (inverse) {\n        Real inverse_size = Real(1) / Real(size);\n        for\
    \ (auto& value : values) value *= inverse_size;\n    }\n}\n\ntemplate <std::floating_point\
    \ Real>\nstd::vector<std::complex<Real>> complex_convolution(const std::vector<std::complex<Real>>&\
    \ first,\n                                                    const std::vector<std::complex<Real>>&\
    \ second) {\n    if (first.empty() || second.empty()) return {};\n    std::size_t\
    \ result_size = first.size() + second.size() - 1;\n    std::size_t size = std::bit_ceil(result_size);\n\
    \    std::vector<std::complex<Real>> transformed_first(size);\n    std::vector<std::complex<Real>>\
    \ transformed_second(size);\n    std::copy(first.begin(), first.end(), transformed_first.begin());\n\
    \    std::copy(second.begin(), second.end(), transformed_second.begin());\n\n\
    \    fft(transformed_first, false);\n    fft(transformed_second, false);\n   \
    \ for (std::size_t index = 0; index < size; ++index) {\n        transformed_first[index]\
    \ *= transformed_second[index];\n    }\n    fft(transformed_first, true);\n  \
    \  transformed_first.resize(result_size);\n    return transformed_first;\n}\n\n\
    }  // namespace floating_point_convolution_detail\n\n// Convolution of complex\
    \ floating-point coefficients.\ntemplate <std::floating_point Real>\nstd::vector<std::complex<Real>>\
    \ convolution_fft(const std::vector<std::complex<Real>>& first,\n            \
    \                                    const std::vector<std::complex<Real>>& second)\
    \ {\n    return floating_point_convolution_detail::complex_convolution(first,\
    \ second);\n}\n\n// Convolution of real floating-point coefficients.\ntemplate\
    \ <std::floating_point Real>\nstd::vector<Real> convolution_fft(const std::vector<Real>&\
    \ first, const std::vector<Real>& second) {\n    if (first.empty() || second.empty())\
    \ return {};\n    std::vector<std::complex<Real>> complex_first(first.size());\n\
    \    std::vector<std::complex<Real>> complex_second(second.size());\n    for (std::size_t\
    \ index = 0; index < first.size(); ++index) {\n        complex_first[index] =\
    \ std::complex<Real>(first[index], 0);\n    }\n    for (std::size_t index = 0;\
    \ index < second.size(); ++index) {\n        complex_second[index] = std::complex<Real>(second[index],\
    \ 0);\n    }\n    auto result = floating_point_convolution_detail::complex_convolution(complex_first,\
    \ complex_second);\n    std::vector<Real> real_result(result.size());\n    for\
    \ (std::size_t index = 0; index < result.size(); ++index) {\n        real_result[index]\
    \ = result[index].real();\n    }\n    return real_result;\n}\n\n// Uses long-double\
    \ FFT and rounds each coefficient to the nearest integer.\ntemplate <std::integral\
    \ Integer>\nstd::vector<Integer> convolution_round(const std::vector<Integer>&\
    \ first, const std::vector<Integer>& second) {\n    if (first.empty() || second.empty())\
    \ return {};\n    std::vector<long double> real_first(first.begin(), first.end());\n\
    \    std::vector<long double> real_second(second.begin(), second.end());\n   \
    \ std::vector<long double> real_result = convolution_fft(real_first, real_second);\n\
    \    std::vector<Integer> result(real_result.size());\n    for (std::size_t index\
    \ = 0; index < result.size(); ++index) {\n        result[index] = static_cast<Integer>(std::round(real_result[index]));\n\
    \    }\n    return result;\n}\n\n}  // namespace fps\n}  // namespace m1une\n\n\
    \n#line 1 \"math/fps/geometric_sequence_evaluation.hpp\"\n\n\n\n#line 8 \"math/fps/geometric_sequence_evaluation.hpp\"\
    \n\n#line 11 \"math/fps/geometric_sequence_evaluation.hpp\"\n\nnamespace m1une\
    \ {\nnamespace fps {\n\nnamespace internal {\n\ntemplate <class Mint>\nstd::vector<Mint>\
    \ geometric_triangular_powers(Mint ratio, int count) {\n    assert(count >= 0);\n\
    \    std::vector<Mint> result(count);\n    if (count == 0) return result;\n  \
    \  result[0] = Mint(1);\n    Mint power = Mint(1);\n    for (int i = 0; i + 1\
    \ < count; ++i) {\n        result[i + 1] = result[i] * power;\n        power *=\
    \ ratio;\n    }\n    return result;\n}\n\ntemplate <class Mint>\nstd::vector<Mint>\
    \ geometric_batch_inverse(const std::vector<Mint>& values) {\n    const int count\
    \ = int(values.size());\n    std::vector<Mint> prefix(count + 1, Mint(1));\n \
    \   for (int i = 0; i < count; ++i) {\n        assert(values[i] != Mint(0));\n\
    \        prefix[i + 1] = prefix[i] * values[i];\n    }\n\n    std::vector<Mint>\
    \ result(count);\n    Mint inverse_suffix = prefix[count].inv();\n    for (int\
    \ i = count - 1; i >= 0; --i) {\n        result[i] = prefix[i] * inverse_suffix;\n\
    \        inverse_suffix *= values[i];\n    }\n    return result;\n}\n\n}  // namespace\
    \ internal\n\ntemplate <class Mint>\nstd::vector<Mint> multipoint_evaluate_geometric(\n\
    \    const FormalPowerSeries<Mint>& polynomial, Mint initial, Mint ratio, int\
    \ count) {\n    assert(count >= 0);\n    if (count == 0) return {};\n    if (polynomial.empty())\
    \ return std::vector<Mint>(count);\n    if (initial == Mint(0)) return std::vector<Mint>(count,\
    \ polynomial[0]);\n    if (ratio == Mint(0)) {\n        std::vector<Mint> result(count,\
    \ polynomial[0]);\n        result[0] = polynomial.evaluate(initial);\n       \
    \ return result;\n    }\n\n    const int coefficient_count = int(polynomial.size());\n\
    \    std::vector<Mint> scaled(polynomial.begin(), polynomial.end());\n    Mint\
    \ initial_power = Mint(1);\n    for (Mint& coefficient : scaled) {\n        coefficient\
    \ *= initial_power;\n        initial_power *= initial;\n    }\n\n    const std::vector<Mint>\
    \ chirp = internal::geometric_triangular_powers(\n        ratio, coefficient_count\
    \ + count - 1);\n    const std::vector<Mint> inverse_chirp = internal::geometric_triangular_powers(\n\
    \        ratio.inv(), std::max(coefficient_count, count));\n    for (int i = 0;\
    \ i < coefficient_count; ++i) scaled[i] *= inverse_chirp[i];\n    auto result\
    \ = middle_product(chirp, scaled);\n    for (int i = 0; i < count; ++i) result[i]\
    \ *= inverse_chirp[i];\n    return result;\n}\n\ntemplate <class Mint>\nFormalPowerSeries<Mint>\
    \ polynomial_interpolate_geometric(\n    const std::vector<Mint>& values, Mint\
    \ initial, Mint ratio) {\n    using Fps = FormalPowerSeries<Mint>;\n    const\
    \ int count = int(values.size());\n    if (count == 0) return {};\n    if (count\
    \ == 1) return Fps(1, values[0]);\n    assert(initial != Mint(0));\n    assert(ratio\
    \ != Mint(0));\n\n    std::vector<Mint> ratio_power(2 * count - 1, Mint(1));\n\
    \    std::vector<Mint> chirp(2 * count - 1, Mint(1));\n    for (int i = 0; i +\
    \ 1 < int(ratio_power.size()); ++i) {\n        ratio_power[i + 1] = ratio_power[i]\
    \ * ratio;\n        chirp[i + 1] = chirp[i] * ratio_power[i];\n    }\n    const\
    \ std::vector<Mint> inverse_chirp =\n        internal::geometric_triangular_powers(ratio.inv(),\
    \ count);\n\n    std::vector<Mint> difference_product(count, Mint(1));\n    for\
    \ (int i = 1; i < count; ++i) {\n        assert(ratio_power[i] != Mint(1));\n\
    \        difference_product[i] =\n            difference_product[i - 1] * (Mint(1)\
    \ - ratio_power[i]);\n    }\n    const std::vector<Mint> inverse_difference =\n\
    \        internal::geometric_batch_inverse(difference_product);\n    const Mint\
    \ complete_product =\n        difference_product[count - 1] * (Mint(1) - ratio_power[count]);\n\
    \n    std::vector<Mint> weighted = values;\n    for (int i = 0; i < count; ++i)\
    \ {\n        weighted[i] *= chirp[count - 1 - i] * inverse_chirp[count - 1] *\n\
    \                       inverse_difference[i] * inverse_difference[count - 1 -\
    \ i];\n        if (i & 1) weighted[i] = Mint(0) - weighted[i];\n        weighted[i]\
    \ *= inverse_chirp[i];\n    }\n\n    std::vector<Mint> coefficients =\n      \
    \  middle_product(chirp, weighted);\n    for (int i = 0; i < count; ++i) coefficients[i]\
    \ *= inverse_chirp[i];\n\n    std::vector<Mint> product_polynomial(count);\n \
    \   product_polynomial[0] = Mint(1);\n    for (int i = 1; i < count; ++i) {\n\
    \        product_polynomial[i] = chirp[i] * complete_product * inverse_difference[i]\
    \ *\n                                inverse_difference[count - i];\n        if\
    \ (i & 1) product_polynomial[i] = Mint(0) - product_polynomial[i];\n    }\n  \
    \  coefficients = convolution(coefficients, product_polynomial);\n    coefficients.resize(count);\n\
    \n    std::reverse(coefficients.begin(), coefficients.end());\n    const Mint\
    \ inverse_initial = initial.inv();\n    Mint inverse_initial_power = Mint(1);\n\
    \    for (Mint& coefficient : coefficients) {\n        coefficient *= inverse_initial_power;\n\
    \        inverse_initial_power *= inverse_initial;\n    }\n    return Fps(std::move(coefficients));\n\
    }\n\n}  // namespace fps\n}  // namespace m1une\n\n\n#line 1 \"math/fps/half_gcd.hpp\"\
    \n\n\n\n#line 7 \"math/fps/half_gcd.hpp\"\n\n#line 9 \"math/fps/half_gcd.hpp\"\
    \n\nnamespace m1une {\nnamespace fps {\n\ntemplate <class Mint>\nstruct PolynomialMatrix2x2\
    \ {\n    using Fps = FormalPowerSeries<Mint>;\n\n    Fps a00;\n    Fps a01;\n\
    \    Fps a10;\n    Fps a11;\n\n    static PolynomialMatrix2x2 identity() {\n \
    \       return PolynomialMatrix2x2{Fps(1, Mint(1)), Fps(), Fps(), Fps(1, Mint(1))};\n\
    \    }\n\n    std::pair<Fps, Fps> apply(const Fps& first, const Fps& second) const\
    \ {\n        Fps result_first = a00 * first + a01 * second;\n        Fps result_second\
    \ = a10 * first + a11 * second;\n        result_first.shrink();\n        result_second.shrink();\n\
    \        return std::make_pair(std::move(result_first), std::move(result_second));\n\
    \    }\n\n    friend PolynomialMatrix2x2 operator*(const PolynomialMatrix2x2&\
    \ lhs,\n                                          const PolynomialMatrix2x2& rhs)\
    \ {\n        PolynomialMatrix2x2 result;\n        result.a00 = lhs.a00 * rhs.a00\
    \ + lhs.a01 * rhs.a10;\n        result.a01 = lhs.a00 * rhs.a01 + lhs.a01 * rhs.a11;\n\
    \        result.a10 = lhs.a10 * rhs.a00 + lhs.a11 * rhs.a10;\n        result.a11\
    \ = lhs.a10 * rhs.a01 + lhs.a11 * rhs.a11;\n        result.a00.shrink();\n   \
    \     result.a01.shrink();\n        result.a10.shrink();\n        result.a11.shrink();\n\
    \        return result;\n    }\n};\n\nnamespace internal {\n\ntemplate <class\
    \ Mint>\nvoid polynomial_euclidean_step(PolynomialMatrix2x2<Mint>& matrix,\n \
    \                              std::pair<FormalPowerSeries<Mint>,\n          \
    \                               FormalPowerSeries<Mint>>& values) {\n    using\
    \ Fps = FormalPowerSeries<Mint>;\n    assert(!values.second.empty());\n\n    auto\
    \ division = values.first.divmod(values.second);\n    Fps next_a10 = matrix.a00\
    \ - matrix.a10 * division.first;\n    Fps next_a11 = matrix.a01 - matrix.a11 *\
    \ division.first;\n    next_a10.shrink();\n    next_a11.shrink();\n\n    matrix.a00\
    \ = std::move(matrix.a10);\n    matrix.a01 = std::move(matrix.a11);\n    matrix.a10\
    \ = std::move(next_a10);\n    matrix.a11 = std::move(next_a11);\n    values.first\
    \ = std::move(values.second);\n    values.second = std::move(division.second);\n\
    }\n\ntemplate <class Mint>\nPolynomialMatrix2x2<Mint> half_gcd_impl(\n    std::pair<FormalPowerSeries<Mint>,\
    \ FormalPowerSeries<Mint>> values) {\n    using Matrix = PolynomialMatrix2x2<Mint>;\n\
    \n    const int first_size = int(values.first.size());\n    const int half_size\
    \ = (first_size + 1) / 2;\n    if (int(values.second.size()) <= half_size) return\
    \ Matrix::identity();\n\n    Matrix first_matrix =\n        half_gcd_impl<Mint>(std::make_pair(values.first\
    \ >> half_size, values.second >> half_size));\n    values = first_matrix.apply(values.first,\
    \ values.second);\n    if (int(values.second.size()) <= half_size) return first_matrix;\n\
    \n    polynomial_euclidean_step(first_matrix, values);\n    if (int(values.second.size())\
    \ <= half_size) return first_matrix;\n\n    const int first_degree = int(values.first.size())\
    \ - 1;\n    const int shift = 2 * half_size - first_degree;\n    assert(shift\
    \ >= 0);\n    values.first >>= shift;\n    values.second >>= shift;\n    return\
    \ half_gcd_impl<Mint>(std::move(values)) * first_matrix;\n}\n\ntemplate <class\
    \ Mint>\nPolynomialMatrix2x2<Mint> polynomial_gcd_matrix(FormalPowerSeries<Mint>\
    \ first,\n                                                FormalPowerSeries<Mint>\
    \ second) {\n    using Matrix = PolynomialMatrix2x2<Mint>;\n    first.shrink();\n\
    \    second.shrink();\n\n    if (first.size() < second.size()) {\n        Matrix\
    \ result = polynomial_gcd_matrix(std::move(second), std::move(first));\n     \
    \   std::swap(result.a00, result.a01);\n        std::swap(result.a10, result.a11);\n\
    \        return result;\n    }\n\n    std::pair<FormalPowerSeries<Mint>, FormalPowerSeries<Mint>>\
    \ values(\n        std::move(first), std::move(second));\n    Matrix result =\
    \ Matrix::identity();\n    while (true) {\n        Matrix block = half_gcd_impl<Mint>(values);\n\
    \        values = block.apply(values.first, values.second);\n        if (values.second.empty())\
    \ return block * result;\n\n        polynomial_euclidean_step(block, values);\n\
    \        if (values.second.empty()) return block * result;\n        result = block\
    \ * result;\n    }\n}\n\n}  // namespace internal\n\ntemplate <class Mint>\nPolynomialMatrix2x2<Mint>\
    \ half_gcd(FormalPowerSeries<Mint> first,\n                                  \
    \ FormalPowerSeries<Mint> second) {\n    first.shrink();\n    second.shrink();\n\
    \    assert(first.size() >= second.size());\n    return internal::half_gcd_impl<Mint>(std::make_pair(std::move(first),\
    \ std::move(second)));\n}\n\ntemplate <class Mint>\nstruct PolynomialExtendedGcdResult\
    \ {\n    FormalPowerSeries<Mint> gcd;\n    FormalPowerSeries<Mint> x;\n    FormalPowerSeries<Mint>\
    \ y;\n};\n\ntemplate <class Mint>\nPolynomialExtendedGcdResult<Mint> polynomial_extended_gcd(\n\
    \    const FormalPowerSeries<Mint>& first, const FormalPowerSeries<Mint>& second)\
    \ {\n    PolynomialMatrix2x2<Mint> matrix = internal::polynomial_gcd_matrix(first,\
    \ second);\n    auto values = matrix.apply(first, second);\n\n    if (!values.first.empty())\
    \ {\n        const Mint inverse_leading = values.first.back().inv();\n       \
    \ values.first *= inverse_leading;\n        matrix.a00 *= inverse_leading;\n \
    \       matrix.a01 *= inverse_leading;\n    }\n    return PolynomialExtendedGcdResult<Mint>{std::move(values.first),\
    \ std::move(matrix.a00),\n                                             std::move(matrix.a01)};\n\
    }\n\ntemplate <class Mint>\nFormalPowerSeries<Mint> polynomial_gcd(const FormalPowerSeries<Mint>&\
    \ first,\n                                       const FormalPowerSeries<Mint>&\
    \ second) {\n    return polynomial_extended_gcd(first, second).gcd;\n}\n\ntemplate\
    \ <class Mint>\nstd::optional<FormalPowerSeries<Mint>> polynomial_inv_mod(\n \
    \   const FormalPowerSeries<Mint>& polynomial, FormalPowerSeries<Mint> modulus)\
    \ {\n    modulus.shrink();\n    assert(!modulus.empty());\n    auto result = polynomial_extended_gcd(polynomial,\
    \ modulus);\n    if (result.gcd.size() != 1) return std::nullopt;\n    return\
    \ result.x % modulus;\n}\n\n}  // namespace fps\n}  // namespace m1une\n\n\n#line\
    \ 1 \"math/fps/lagrange_interpolation.hpp\"\n\n\n\n#line 8 \"math/fps/lagrange_interpolation.hpp\"\
    \n\n#line 10 \"math/fps/lagrange_interpolation.hpp\"\n\nnamespace m1une::fps {\n\
    \nnamespace internal {\n\n// Reuse the samples as prefix-product storage. The\
    \ backward pass includes\n// the sign (-1)^(d-i) of the denominator in the suffix\
    \ product.\ntemplate <class Mint>\nMint lagrange_at_consecutive(std::vector<Mint>&\
    \ values, Mint x,\n                             const math::Combinatorics<Mint>&\
    \ comb) {\n    const int d = int(values.size()) - 1;\n    assert(d >= 0 && comb.maximum()\
    \ >= d);\n    if (x.val() < values.size()) return values[x.val()];\n    Mint prefix\
    \ = 1;\n    for (int i = 0; i <= d; ++i) {\n        values[i] *= prefix * comb.inverse_factorial(i)\
    \ * comb.inverse_factorial(d - i);\n        prefix *= x - Mint(i);\n    }\n  \
    \  Mint result = 0, suffix = 1;\n    for (int i = d; i >= 0; --i) {\n        result\
    \ += suffix * values[i];\n        suffix *= Mint(i) - x;\n    }\n    return result;\n\
    }\n\n}  // namespace internal\n\n// Given values[i] = f(start + i*step), return\
    \ f(x) for deg f < values.size().\ntemplate <class Mint>\nMint lagrange_interpolate(const\
    \ std::vector<Mint>& values, std::type_identity_t<Mint> x,\n                 \
    \         std::type_identity_t<Mint> start = 0,\n                          std::type_identity_t<Mint>\
    \ step = 1) {\n    assert(!values.empty() && values.size() <= Mint::mod());\n\
    \    if (values.size() == 1) return values[0];\n    assert(step != Mint(0));\n\
    \    x -= start;\n    if (step != Mint(1)) x /= step;\n    if (x.val() < values.size())\
    \ return values[x.val()];\n    math::Combinatorics<Mint> comb(int(values.size())\
    \ - 1);\n    auto work = values;\n    return internal::lagrange_at_consecutive(work,\
    \ x, comb);\n}\n\n}  // namespace m1une::fps\n\n\n#line 1 \"math/fps/lagrange_inversion.hpp\"\
    \n\n\n\n#line 7 \"math/fps/lagrange_inversion.hpp\"\n\n#line 9 \"math/fps/lagrange_inversion.hpp\"\
    \n\nnamespace m1une {\nnamespace fps {\n\ntemplate <class Mint>\nMint lagrange_inversion_coefficient(const\
    \ FormalPowerSeries<Mint>& phi, int degree) {\n    assert(1 <= degree && uint32_t(degree)\
    \ < Mint::mod());\n    assert(!phi.empty() && phi[0] != Mint(0));\n\n    FormalPowerSeries<Mint>\
    \ power = phi.pre(degree).pow(degree, degree);\n    return power[degree - 1] /\
    \ Mint(degree);\n}\n\ntemplate <class Mint>\nMint lagrange_burmann_coefficient(const\
    \ FormalPowerSeries<Mint>& phi,\n                                  const FormalPowerSeries<Mint>&\
    \ outer, int degree) {\n    assert(0 <= degree && uint32_t(degree) < Mint::mod());\n\
    \    if (degree == 0) return outer.empty() ? Mint(0) : outer[0];\n    assert(!phi.empty()\
    \ && phi[0] != Mint(0));\n\n    FormalPowerSeries<Mint> power = phi.pre(degree).pow(degree,\
    \ degree);\n    Mint result = 0;\n    int limit = std::min(degree, int(outer.size())\
    \ - 1);\n    for (int i = 1; i <= limit; i++) {\n        result += Mint(i) * outer[i]\
    \ * power[degree - i];\n    }\n    return result / Mint(degree);\n}\n\ntemplate\
    \ <class Mint>\nMint compositional_inverse_coefficient(const FormalPowerSeries<Mint>&\
    \ f, int degree) {\n    assert(0 <= degree && uint32_t(degree) < Mint::mod());\n\
    \    assert(2 <= int(f.size()) && f[0] == Mint(0) && f[1] != Mint(0));\n    if\
    \ (degree == 0) return Mint(0);\n\n    FormalPowerSeries<Mint> divided(degree);\n\
    \    for (int i = 0; i < degree && i + 1 < int(f.size()); i++) divided[i] = f[i\
    \ + 1];\n    FormalPowerSeries<Mint> phi = divided.inv(degree);\n    return lagrange_inversion_coefficient(phi,\
    \ degree);\n}\n\n}  // namespace fps\n}  // namespace m1une\n\n\n#line 1 \"math/fps/linear_recurrence.hpp\"\
    \n\n\n\n#line 10 \"math/fps/linear_recurrence.hpp\"\n\n#line 12 \"math/fps/linear_recurrence.hpp\"\
    \n\nnamespace m1une {\nnamespace fps {\n\n// Returns a shortest linear recurrence\
    \ satisfied by the observed sequence.\n// The returned coefficients use\n// a[n]\
    \ = recurrence[0] * a[n - 1] + ... + recurrence[d - 1] * a[n - d].\ntemplate <class\
    \ Mint>\nstd::vector<Mint> berlekamp_massey(const std::vector<Mint>& sequence)\
    \ {\n    std::vector<Mint> connection(1, Mint(1));\n    std::vector<Mint> previous(1,\
    \ Mint(1));\n    int order = 0;\n    int shift = 1;\n    Mint previous_discrepancy\
    \ = Mint(1);\n\n    for (int index = 0; index < int(sequence.size()); index++)\
    \ {\n        Mint discrepancy = sequence[index];\n        for (int i = 1; i <=\
    \ order; i++) {\n            discrepancy += connection[i] * sequence[index - i];\n\
    \        }\n        if (discrepancy == Mint(0)) {\n            shift++;\n    \
    \        continue;\n        }\n\n        const Mint scale = discrepancy / previous_discrepancy;\n\
    \        std::vector<Mint> old_connection = connection;\n        if (connection.size()\
    \ < previous.size() + std::size_t(shift)) {\n            connection.resize(previous.size()\
    \ + std::size_t(shift));\n        }\n        for (int i = 0; i < int(previous.size());\
    \ i++) {\n            connection[i + shift] -= scale * previous[i];\n        }\n\
    \n        if (2 * order <= index) {\n            order = index + 1 - order;\n\
    \            previous = std::move(old_connection);\n            previous_discrepancy\
    \ = discrepancy;\n            shift = 1;\n        } else {\n            shift++;\n\
    \        }\n    }\n\n    std::vector<Mint> recurrence(order);\n    for (int i\
    \ = 0; i < order; i++) recurrence[i] = Mint(0) - connection[i + 1];\n    return\
    \ recurrence;\n}\n\ntemplate <class Mint>\nMint coefficient_of_rational(FormalPowerSeries<Mint>\
    \ numerator,\n                             FormalPowerSeries<Mint> denominator,\
    \ uint64_t index) {\n    using Fps = FormalPowerSeries<Mint>;\n    assert(!denominator.empty()\
    \ && denominator[0] != Mint(0));\n\n    while (index > 0) {\n        Fps denominator_negative\
    \ = denominator;\n        for (int i = 1; i < int(denominator_negative.size());\
    \ i += 2) {\n            denominator_negative[i] = Mint(0) - denominator_negative[i];\n\
    \        }\n\n        Fps numerator_product = numerator * denominator_negative;\n\
    \        Fps denominator_product = denominator * denominator_negative;\n     \
    \   Fps next_numerator;\n        Fps next_denominator;\n        next_numerator.reserve((numerator_product.size()\
    \ + 1) / 2);\n        next_denominator.reserve((denominator_product.size() + 1)\
    \ / 2);\n        for (int i = int(index & 1); i < int(numerator_product.size());\
    \ i += 2) {\n            next_numerator.emplace_back(numerator_product[i]);\n\
    \        }\n        for (int i = 0; i < int(denominator_product.size()); i +=\
    \ 2) {\n            next_denominator.emplace_back(denominator_product[i]);\n \
    \       }\n        numerator = std::move(next_numerator);\n        denominator\
    \ = std::move(next_denominator);\n        index >>= 1;\n    }\n    return numerator.empty()\
    \ ? Mint(0) : numerator[0] / denominator[0];\n}\n\ntemplate <class Mint>\nMint\
    \ linear_recurrence_kth(const std::vector<Mint>& initial,\n                  \
    \         const std::vector<Mint>& recurrence, uint64_t index) {\n    using Fps\
    \ = FormalPowerSeries<Mint>;\n    assert(!initial.empty() && initial.size() ==\
    \ recurrence.size());\n    if (index < initial.size()) return initial[index];\n\
    \n    const int order = int(recurrence.size());\n    Fps denominator(order + 1);\n\
    \    denominator[0] = 1;\n    for (int i = 0; i < order; i++) denominator[i +\
    \ 1] = Mint(0) - recurrence[i];\n    Fps numerator = (Fps(initial) * denominator).pre(order);\n\
    \    return coefficient_of_rational(std::move(numerator), std::move(denominator),\
    \ index);\n}\n\n// Return a[index], ..., a[index+count-1] without advancing index\
    \ + count\n// in the integer type. Reduce the shift operator modulo the characteristic\n\
    // polynomial once, then apply it to every output by one correlation.\ntemplate\
    \ <class Mint>\nstd::vector<Mint> linear_recurrence_terms(const std::vector<Mint>&\
    \ initial,\n                                         const std::vector<Mint>&\
    \ recurrence,\n                                         uint64_t index, int count)\
    \ {\n    using Fps = FormalPowerSeries<Mint>;\n    assert(!initial.empty() &&\
    \ initial.size() == recurrence.size());\n    assert(count >= 0 && initial.size()\
    \ <= std::size_t(std::numeric_limits<int>::max() - count));\n    if (!count) return\
    \ {};\n    const int d = int(initial.size());\n    if (index < initial.size()\
    \ && count <= d - int(index)) {\n        auto first = initial.begin() + int(index);\n\
    \        return std::vector<Mint>(first, first + count);\n    }\n    if (count\
    \ == 1) return {linear_recurrence_kth(initial, recurrence, index)};\n\n    //\
    \ Q(x) = 1 - c[0] x - ... - c[d-1] x^d. The first d+count-1\n    // terms suffice\
    \ since the reduced shift has degree less than d.\n    Fps q(d + 1);\n    q[0]\
    \ = 1;\n    for (int i = 0; i < d; ++i) q[i + 1] = Mint(0) - recurrence[i];\n\
    \    const int length = d + count - 1;\n    const Fps inverse = q.inv(length);\n\
    \    const Fps prefix = ((Fps(initial) * q).pre(d) * inverse).pre(length);\n \
    \   if (index < initial.size()) {\n        auto first = prefix.begin() + int(index);\n\
    \        return std::vector<Mint>(first, first + count);\n    }\n\n    // Start\
    \ from the longest prefix of the bits of index that fits below d.\n    // Reversing\
    \ each polynomial division turns it into multiplication by 1/Q.\n    const Fps\
    \ characteristic = q.reversed();\n    const Fps reciprocal = inverse.pre(d);\n\
    \    int bits = 0;\n    uint64_t exponent = index;\n    while (exponent >= initial.size())\
    \ {\n        exponent >>= 1;\n        ++bits;\n    }\n    Fps shift(d);\n    shift[exponent]\
    \ = 1;\n    while (bits > 0) {\n        const int bit = int((index >> --bits)\
    \ & 1);\n        Fps square = shift * shift;\n        if (bit) square <<= 1;\n\
    \        const int high = int(square.size()) - d;\n        if (high > 0) {\n \
    \           Fps quotient = (square.reversed().pre(high) * reciprocal).pre(high).reversed();\n\
    \            square -= quotient * characteristic;\n        }\n        square.resize(d);\n\
    \        shift = std::move(square);\n    }\n    const Fps product = shift.reversed()\
    \ * prefix;\n    return std::vector<Mint>(product.begin() + d - 1, product.begin()\
    \ + length);\n}\n\n}  // namespace fps\n}  // namespace m1une\n\n\n#line 1 \"\
    math/fps/multipoint_evaluation.hpp\"\n\n\n\n#line 7 \"math/fps/multipoint_evaluation.hpp\"\
    \n\n#line 10 \"math/fps/multipoint_evaluation.hpp\"\n\nnamespace m1une {\nnamespace\
    \ fps {\n\ntemplate <class Mint>\nstruct SubproductTree {\n    using Fps = FormalPowerSeries<Mint>;\n\
    \n   private:\n    int point_count_;\n    int leaf_count_;\n    std::vector<Mint>\
    \ points_;\n    std::vector<Fps> product_;\n\n   public:\n    explicit SubproductTree(const\
    \ std::vector<Mint>& points)\n        : point_count_(points.size()), leaf_count_(1),\
    \ points_(points) {\n        while (leaf_count_ < point_count_) leaf_count_ <<=\
    \ 1;\n        product_.resize(leaf_count_ << 1);\n        for (int i = 0; i <\
    \ leaf_count_; i++) {\n            if (i < point_count_) {\n                product_[leaf_count_\
    \ + i].resize(2);\n                product_[leaf_count_ + i][0] = Mint(0) - points_[i];\n\
    \                product_[leaf_count_ + i][1] = Mint(1);\n            } else {\n\
    \                product_[leaf_count_ + i].resize(1, Mint(1));\n            }\n\
    \        }\n        for (int node = leaf_count_ - 1; node > 0; node--) {\n   \
    \         product_[node] = product_[node << 1] * product_[node << 1 | 1];\n  \
    \      }\n    }\n\n    int size() const {\n        return point_count_;\n    }\n\
    \n    const Fps& product() const {\n        return product_[1];\n    }\n\n   \
    \ std::vector<Mint> evaluate(const Fps& polynomial) const {\n        std::vector<Mint>\
    \ result(point_count_);\n        if (point_count_ == 0) return result;\n\n   \
    \     std::vector<Fps> remainder(leaf_count_ << 1);\n        remainder[1] = polynomial\
    \ % product_[1];\n        for (int node = 1; node < leaf_count_; node++) {\n \
    \           remainder[node << 1] = remainder[node] % product_[node << 1];\n  \
    \          remainder[node << 1 | 1] = remainder[node] % product_[node << 1 | 1];\n\
    \        }\n        for (int i = 0; i < point_count_; i++) {\n            const\
    \ Fps& value = remainder[leaf_count_ + i];\n            result[i] = value.empty()\
    \ ? Mint(0) : value[0];\n        }\n        return result;\n    }\n\n    Fps interpolate(const\
    \ std::vector<Mint>& values) const {\n        assert(int(values.size()) == point_count_);\n\
    \        if (point_count_ == 0) return {};\n\n        std::vector<Mint> derivative_values\
    \ = evaluate(product_[1].derivative());\n        std::vector<Fps> polynomial(leaf_count_\
    \ << 1);\n        for (int i = 0; i < leaf_count_; i++) {\n            polynomial[leaf_count_\
    \ + i].resize(1);\n            if (i < point_count_) {\n                assert(derivative_values[i]\
    \ != Mint(0));\n                polynomial[leaf_count_ + i][0] = values[i] / derivative_values[i];\n\
    \            }\n        }\n        for (int node = leaf_count_ - 1; node > 0;\
    \ node--) {\n            polynomial[node] = polynomial[node << 1] * product_[node\
    \ << 1 | 1] +\n                               polynomial[node << 1 | 1] * product_[node\
    \ << 1];\n        }\n        polynomial[1].resize(point_count_);\n        return\
    \ polynomial[1];\n    }\n\n    // b_i = [t^(n-1-i)] rev(f) / product_{j<=i} (1\
    \ - points[j] t).\n    // Start with all factors in the denominator. For a left\
    \ child cancel\n    // its right sibling's factors. The right child is already\
    \ correct.\n    std::vector<Mint> monomial_to_newton(const std::vector<Mint>&\
    \ coefficients) const {\n        assert(int(coefficients.size()) == size());\n\
    \        if (!size()) return {};\n        Fps reversed(coefficients.rbegin(),\
    \ coefficients.rend());\n        auto result = reversed.div_series(product().reversed()).reversed();\n\
    \        auto visit = [&](auto&& self, int node, int first, int count) -> void\
    \ {\n            if (count <= 32) {\n                for (int last = first + count\
    \ - 1; last > first; --last) {\n                    for (int i = first; i < last;\
    \ ++i) {\n                        result[i] -= points_[last] * result[i + 1];\n\
    \                    }\n                }\n                return;\n         \
    \   }\n            const int left = int(product_[2 * node].size()) - 1;\n    \
    \        if (left < count) {\n                auto begin = result.begin() + first;\n\
    \                auto low = middle_product(std::vector<Mint>(begin, begin + count),\n\
    \                                          product_[2 * node + 1].reversed());\n\
    \                std::copy(low.begin(), low.end(), begin);\n                self(self,\
    \ 2 * node + 1, first + left, count - left);\n            }\n            self(self,\
    \ 2 * node, first, left);\n        };\n        visit(visit, 1, 0, size());\n \
    \       return result;\n    }\n\n    Fps newton_to_monomial(const std::vector<Mint>&\
    \ coefficients) const {\n        assert(int(coefficients.size()) == size());\n\
    \        if (!size()) return {};\n        auto build = [&](auto&& self, int node,\
    \ int first, int count) -> Fps {\n            if (count <= 32) {\n           \
    \     Fps result(count);\n                for (int i = count - 1; i >= 0; --i)\
    \ {\n                    Mint a = points_[first + i];\n                    for\
    \ (int j = count - 1 - i; j > 0; --j) {\n                        result[j] = result[j\
    \ - 1] - a * result[j];\n                    }\n                    result[0]\
    \ = coefficients[first + i] - a * result[0];\n                }\n            \
    \    return result;\n            }\n            const int left = int(product_[2\
    \ * node].size()) - 1;\n            Fps low = self(self, 2 * node, first, left);\n\
    \            if (left == count) return low;\n            Fps high = self(self,\
    \ 2 * node + 1, first + left, count - left);\n            Fps result = convolution(product_[2\
    \ * node], high);\n            result += low;\n            return result;\n  \
    \      };\n        return build(build, 1, 0, size());\n    }\n};\n\ntemplate <class\
    \ Mint>\nstd::vector<Mint> multipoint_evaluate(const FormalPowerSeries<Mint>&\
    \ polynomial,\n                                      const std::vector<Mint>&\
    \ points) {\n    return SubproductTree<Mint>(points).evaluate(polynomial);\n}\n\
    \ntemplate <class Mint>\nFormalPowerSeries<Mint> polynomial_interpolate(const\
    \ std::vector<Mint>& points,\n                                               const\
    \ std::vector<Mint>& values) {\n    return SubproductTree<Mint>(points).interpolate(values);\n\
    }\n\nnamespace internal {\n\ntemplate <class Mint>\nSubproductTree<Mint> falling_factorial_tree(int\
    \ n) {\n    std::vector<Mint> nodes(n);\n    for (int i = 0; i < n; ++i) nodes[i]\
    \ = Mint(i);\n    return SubproductTree<Mint>(nodes);\n}\n\n}  // namespace internal\n\
    \ntemplate <class Mint>\nstd::vector<Mint> monomial_to_newton(const std::vector<Mint>&\
    \ coefficients,\n                                      const std::vector<Mint>&\
    \ nodes) {\n    return SubproductTree<Mint>(nodes).monomial_to_newton(coefficients);\n\
    }\n\ntemplate <class Mint>\nstd::vector<Mint> monomial_to_newton(const std::vector<Mint>&\
    \ coefficients) {\n    return internal::falling_factorial_tree<Mint>(int(coefficients.size()))\n\
    \        .monomial_to_newton(coefficients);\n}\n\ntemplate <class Mint>\nFormalPowerSeries<Mint>\
    \ newton_to_monomial(const std::vector<Mint>& coefficients,\n                \
    \                            const std::vector<Mint>& nodes) {\n    return SubproductTree<Mint>(nodes).newton_to_monomial(coefficients);\n\
    }\n\ntemplate <class Mint>\nFormalPowerSeries<Mint> newton_to_monomial(const std::vector<Mint>&\
    \ coefficients) {\n    return internal::falling_factorial_tree<Mint>(int(coefficients.size()))\n\
    \        .newton_to_monomial(coefficients);\n}\n\n}  // namespace fps\n}  // namespace\
    \ m1une\n\n\n#line 1 \"math/fps/polynomial_factorization.hpp\"\n\n\n\n#line 9\
    \ \"math/fps/polynomial_factorization.hpp\"\n\n#line 11 \"math/fps/polynomial_factorization.hpp\"\
    \n\nnamespace m1une {\nnamespace fps {\n\ntemplate <class Mint>\nstruct PolynomialFactor\
    \ {\n    FormalPowerSeries<Mint> polynomial;\n    int multiplicity;\n};\n\ntemplate\
    \ <class Mint>\nstruct PolynomialFactorization {\n    Mint leading_coefficient;\n\
    \    std::vector<PolynomialFactor<Mint>> factors;\n};\n\nnamespace internal {\n\
    \ntemplate <class Mint>\nFormalPowerSeries<Mint> factorization_monic(FormalPowerSeries<Mint>\
    \ polynomial) {\n    polynomial.shrink();\n    if (polynomial.empty()) return\
    \ polynomial;\n    polynomial /= polynomial.back();\n    return polynomial;\n\
    }\n\ntemplate <class Mint>\nFormalPowerSeries<Mint> factorization_multiply(\n\
    \    const FormalPowerSeries<Mint>& first,\n    const FormalPowerSeries<Mint>&\
    \ second\n) {\n    if (first.empty() || second.empty()) return {};\n    FormalPowerSeries<Mint>\
    \ result(first.size() + second.size() - 1);\n    for (int i = 0; i < int(first.size());\
    \ i++) {\n        for (int j = 0; j < int(second.size()); j++) {\n           \
    \ result[i + j] += first[i] * second[j];\n        }\n    }\n    result.shrink();\n\
    \    return result;\n}\n\ntemplate <class Mint>\nstd::pair<FormalPowerSeries<Mint>,\
    \ FormalPowerSeries<Mint>> factorization_divmod(\n    FormalPowerSeries<Mint>\
    \ dividend,\n    FormalPowerSeries<Mint> divisor\n) {\n    dividend.shrink();\n\
    \    divisor.shrink();\n    assert(!divisor.empty());\n    if (dividend.size()\
    \ < divisor.size()) return std::make_pair(FormalPowerSeries<Mint>(), dividend);\n\
    \n    FormalPowerSeries<Mint> quotient(dividend.size() - divisor.size() + 1);\n\
    \    const Mint inverse_leading = divisor.back().inv();\n    for (int i = int(dividend.size())\
    \ - 1; i >= int(divisor.size()) - 1; i--) {\n        const Mint coefficient =\
    \ dividend[i] * inverse_leading;\n        const int shift = i - int(divisor.size())\
    \ + 1;\n        quotient[shift] = coefficient;\n        if (coefficient == Mint(0))\
    \ continue;\n        for (int j = 0; j < int(divisor.size()); j++) {\n       \
    \     dividend[shift + j] -= coefficient * divisor[j];\n        }\n    }\n   \
    \ quotient.shrink();\n    dividend.resize(divisor.size() - 1);\n    dividend.shrink();\n\
    \    return std::make_pair(std::move(quotient), std::move(dividend));\n}\n\ntemplate\
    \ <class Mint>\nFormalPowerSeries<Mint> factorization_gcd(\n    FormalPowerSeries<Mint>\
    \ first,\n    FormalPowerSeries<Mint> second\n) {\n    first.shrink();\n    second.shrink();\n\
    \    while (!second.empty()) {\n        FormalPowerSeries<Mint> remainder =\n\
    \            factorization_divmod(std::move(first), second).second;\n        first\
    \ = std::move(second);\n        second = std::move(remainder);\n    }\n    return\
    \ factorization_monic(std::move(first));\n}\n\ntemplate <class Mint>\nFormalPowerSeries<Mint>\
    \ factorization_multiply_mod(\n    const FormalPowerSeries<Mint>& first,\n   \
    \ const FormalPowerSeries<Mint>& second,\n    const FormalPowerSeries<Mint>& modulus\n\
    ) {\n    return factorization_divmod(factorization_multiply(first, second), modulus).second;\n\
    }\n\ntemplate <class Mint>\nFormalPowerSeries<Mint> factorization_power_mod(\n\
    \    FormalPowerSeries<Mint> base,\n    uint64_t exponent,\n    const FormalPowerSeries<Mint>&\
    \ modulus\n) {\n    FormalPowerSeries<Mint> result(1, Mint(1));\n    result =\
    \ factorization_divmod(std::move(result), modulus).second;\n    base = factorization_divmod(std::move(base),\
    \ modulus).second;\n    while (exponent > 0) {\n        if (exponent & 1) result\
    \ = factorization_multiply_mod(result, base, modulus);\n        exponent >>= 1;\n\
    \        if (exponent > 0) base = factorization_multiply_mod(base, base, modulus);\n\
    \    }\n    return result;\n}\n\nstruct PolynomialFactorizationRandom {\n    uint64_t\
    \ state;\n\n    uint64_t operator()() {\n        state ^= state << 7;\n      \
    \  state ^= state >> 9;\n        return state;\n    }\n};\n\ntemplate <class Mint>\n\
    FormalPowerSeries<Mint> factorization_random_polynomial(\n    int coefficient_count,\n\
    \    PolynomialFactorizationRandom& random\n) {\n    FormalPowerSeries<Mint> result(coefficient_count);\n\
    \    const uint64_t mod = Mint::mod();\n    for (Mint& coefficient : result) coefficient\
    \ = Mint(random() % mod);\n    result.shrink();\n    return result;\n}\n\ntemplate\
    \ <class Mint>\nFormalPowerSeries<Mint> equal_degree_separator_odd(\n    const\
    \ FormalPowerSeries<Mint>& random_polynomial,\n    int factor_degree,\n    const\
    \ FormalPowerSeries<Mint>& modulus\n) {\n    FormalPowerSeries<Mint> power = factorization_power_mod(\n\
    \        random_polynomial, (uint64_t(Mint::mod()) - 1) / 2, modulus);\n    FormalPowerSeries<Mint>\
    \ result(1, Mint(1));\n    for (int i = 0; i < factor_degree; i++) {\n       \
    \ result = factorization_multiply_mod(result, power, modulus);\n        if (i\
    \ + 1 < factor_degree) {\n            power = factorization_power_mod(power, Mint::mod(),\
    \ modulus);\n        }\n    }\n    if (result.empty()) result.resize(1);\n   \
    \ result[0] -= Mint(1);\n    result.shrink();\n    return result;\n}\n\ntemplate\
    \ <class Mint>\nFormalPowerSeries<Mint> equal_degree_separator_two(\n    const\
    \ FormalPowerSeries<Mint>& random_polynomial,\n    int factor_degree,\n    const\
    \ FormalPowerSeries<Mint>& modulus\n) {\n    FormalPowerSeries<Mint> power =\n\
    \        factorization_divmod(random_polynomial, modulus).second;\n    FormalPowerSeries<Mint>\
    \ result;\n    for (int i = 0; i < factor_degree; i++) {\n        result += power;\n\
    \        result.shrink();\n        if (i + 1 < factor_degree) {\n            power\
    \ = factorization_multiply_mod(power, power, modulus);\n        }\n    }\n   \
    \ return result;\n}\n\ntemplate <class Mint>\nstd::vector<FormalPowerSeries<Mint>>\
    \ equal_degree_factorization(\n    FormalPowerSeries<Mint> polynomial,\n    int\
    \ factor_degree,\n    PolynomialFactorizationRandom& random\n) {\n    using Fps\
    \ = FormalPowerSeries<Mint>;\n    polynomial = factorization_monic(std::move(polynomial));\n\
    \    std::vector<Fps> queue(1, std::move(polynomial));\n    std::vector<Fps> result;\n\
    \    for (int head = 0; head < int(queue.size()); head++) {\n        Fps current\
    \ = factorization_monic(std::move(queue[head]));\n        const int degree = int(current.size())\
    \ - 1;\n        if (degree == factor_degree) {\n            result.push_back(std::move(current));\n\
    \            continue;\n        }\n\n        Fps divisor;\n        do {\n    \
    \        Fps random_polynomial =\n                factorization_random_polynomial<Mint>(degree,\
    \ random);\n            Fps separator = Mint::mod() == 2\n                ? equal_degree_separator_two(random_polynomial,\
    \ factor_degree, current)\n                : equal_degree_separator_odd(random_polynomial,\
    \ factor_degree, current);\n            divisor = factorization_gcd(current, std::move(separator));\n\
    \        } while (divisor.size() <= 1 || divisor.size() == current.size());\n\n\
    \        Fps quotient = factorization_divmod(current, divisor).first;\n      \
    \  queue.push_back(std::move(divisor));\n        queue.push_back(std::move(quotient));\n\
    \    }\n    return result;\n}\n\n}  // namespace internal\n\ntemplate <class Mint>\n\
    PolynomialFactorization<Mint> polynomial_factorize(\n    FormalPowerSeries<Mint>\
    \ polynomial,\n    uint64_t seed = 88172645463325252ULL\n) {\n    using Fps =\
    \ FormalPowerSeries<Mint>;\n    polynomial.shrink();\n    assert(!polynomial.empty());\n\
    \n    const Mint leading_coefficient = polynomial.back();\n    polynomial /= leading_coefficient;\n\
    \    std::vector<PolynomialFactor<Mint>> factors;\n    if (polynomial.size() ==\
    \ 1) return {leading_coefficient, std::move(factors)};\n\n    if (seed == 0) seed\
    \ = 88172645463325252ULL;\n    internal::PolynomialFactorizationRandom random{seed};\n\
    \    const Fps x = Fps({Mint(0), Mint(1)});\n    Fps frobenius = x;\n    for (int\
    \ degree = 1;\n         polynomial.size() > 1 && 2 * degree <= int(polynomial.size())\
    \ - 1;\n         degree++) {\n        frobenius = internal::factorization_power_mod(\n\
    \            std::move(frobenius), Mint::mod(), polynomial);\n        Fps difference\
    \ = frobenius - x;\n        difference.shrink();\n        Fps product = internal::factorization_gcd(polynomial,\
    \ std::move(difference));\n        if (product.size() <= 1) continue;\n\n    \
    \    std::vector<Fps> distinct = internal::equal_degree_factorization(\n     \
    \       std::move(product), degree, random);\n        for (Fps& factor : distinct)\
    \ {\n            int multiplicity = 0;\n            while (factor.size() <= polynomial.size())\
    \ {\n                auto division = internal::factorization_divmod(polynomial,\
    \ factor);\n                if (!division.second.empty()) break;\n           \
    \     polynomial = std::move(division.first);\n                multiplicity++;\n\
    \            }\n            assert(multiplicity > 0);\n            factors.push_back({std::move(factor),\
    \ multiplicity});\n        }\n    }\n    if (polynomial.size() > 1) {\n      \
    \  factors.push_back({internal::factorization_monic(std::move(polynomial)), 1});\n\
    \    }\n\n    auto less = [](const PolynomialFactor<Mint>& first,\n          \
    \         const PolynomialFactor<Mint>& second) {\n        if (first.polynomial.size()\
    \ != second.polynomial.size()) {\n            return first.polynomial.size() <\
    \ second.polynomial.size();\n        }\n        for (int i = int(first.polynomial.size())\
    \ - 1; i >= 0; i--) {\n            if (first.polynomial[i].val() != second.polynomial[i].val())\
    \ {\n                return first.polynomial[i].val() < second.polynomial[i].val();\n\
    \            }\n        }\n        return false;\n    };\n    std::sort(factors.begin(),\
    \ factors.end(), less);\n\n    std::vector<PolynomialFactor<Mint>> merged;\n \
    \   for (PolynomialFactor<Mint>& factor : factors) {\n        if (!merged.empty()\
    \ && merged.back().polynomial == factor.polynomial) {\n            merged.back().multiplicity\
    \ += factor.multiplicity;\n        } else {\n            merged.push_back(std::move(factor));\n\
    \        }\n    }\n    return {leading_coefficient, std::move(merged)};\n}\n\n\
    }  // namespace fps\n}  // namespace m1une\n\n\n#line 1 \"math/fps/polynomial_pow_mod.hpp\"\
    \n\n\n\n#line 9 \"math/fps/polynomial_pow_mod.hpp\"\n\n#line 11 \"math/fps/polynomial_pow_mod.hpp\"\
    \n\nnamespace m1une::fps {\n\n// Remainder of base^exponent modulo modulus, with\
    \ trailing zeroes removed.\ntemplate <class Mint>\nFormalPowerSeries<Mint> polynomial_pow_mod(FormalPowerSeries<Mint>\
    \ base,\n                                           std::uint64_t exponent,\n\
    \                                           FormalPowerSeries<Mint> modulus) {\n\
    \    using Fps = FormalPowerSeries<Mint>;\n    modulus.shrink();\n    assert(!modulus.empty());\n\
    \    const int d = int(modulus.size()) - 1;\n    if (!d) return {};\n    if (!exponent)\
    \ return Fps{Mint(1)};\n    base.shrink();\n    const Mint inverse_leading = modulus.back().inv();\n\
    \    Fps reciprocal;\n    auto reduce = [&](Fps value) {\n        const int high\
    \ = int(value.size()) - d;\n        if (high <= 0) return value;\n        if (std::min(high,\
    \ d) <= 32) {\n            for (int i = high - 1; i >= 0; --i) {\n           \
    \     Mint scale = value[d + i] * inverse_leading;\n                for (int j\
    \ = 0; j < d; ++j) value[i + j] -= scale * modulus[j];\n            }\n      \
    \  } else {\n            // The first reduction may have a long dividend. All\
    \ later\n            // products have degree at most 2d-2 and share this reciprocal.\n\
    \            if (reciprocal.empty()) reciprocal = modulus.reversed().inv(std::max(high,\
    \ d - 1));\n            Fps top(value.rbegin(), value.rbegin() + high);\n    \
    \        Fps quotient = top.mul_trunc(reciprocal, high);\n            std::reverse(quotient.begin(),\
    \ quotient.end());\n            auto low = quotient.mul_trunc(modulus, d);\n \
    \           for (int i = 0; i < d; ++i) value[i] -= low[i];\n        }\n     \
    \   value.resize(d);\n        value.shrink();\n        return value;\n    };\n\
    \    base = reduce(std::move(base));\n    if (base.empty() || exponent == 1) return\
    \ base;\n    Fps result = base;\n    for (int bit = int(std::bit_width(exponent))\
    \ - 2; bit >= 0; --bit) {\n        result = reduce(m1une::fps::convolution(result,\
    \ result));\n        if ((exponent >> bit) & 1) result = reduce(m1une::fps::convolution(result,\
    \ base));\n        if (result.empty()) break;\n    }\n    return result;\n}\n\n\
    }  // namespace m1une::fps\n\n\n#line 1 \"math/fps/polynomial_roots.hpp\"\n\n\n\
    \n#line 9 \"math/fps/polynomial_roots.hpp\"\n\n#line 12 \"math/fps/polynomial_roots.hpp\"\
    \n\nnamespace m1une {\nnamespace fps {\n\nnamespace internal {\n\nstruct PolynomialRootsRandom\
    \ {\n    uint64_t state;\n\n    uint64_t operator()() {\n        state ^= state\
    \ << 7;\n        state ^= state >> 9;\n        return state;\n    }\n};\n\n} \
    \ // namespace internal\n\ntemplate <class Mint>\nstd::vector<Mint> polynomial_roots(\n\
    \    FormalPowerSeries<Mint> polynomial,\n    uint64_t seed = 88172645463325252ULL)\
    \ {\n    using Fps = FormalPowerSeries<Mint>;\n    polynomial.shrink();\n    assert(!polynomial.empty());\n\
    \    if (polynomial.size() == 1) return {};\n\n    const uint64_t modulus = Mint::mod();\n\
    \    if (modulus == 2) {\n        std::vector<Mint> result;\n        if (polynomial.evaluate(Mint(0))\
    \ == Mint(0)) result.push_back(Mint(0));\n        if (polynomial.evaluate(Mint(1))\
    \ == Mint(0)) result.push_back(Mint(1));\n        return result;\n    }\n    assert(modulus\
    \ & 1);\n\n    Fps x(2);\n    x[1] = Mint(1);\n    Fps frobenius = polynomial_pow_mod(x,\
    \ modulus, polynomial);\n    frobenius -= x;\n    frobenius.shrink();\n    Fps\
    \ linear_part = polynomial_gcd(polynomial, frobenius);\n    if (linear_part.size()\
    \ <= 1) return {};\n\n    if (seed == 0) seed = 88172645463325252ULL;\n    internal::PolynomialRootsRandom\
    \ random{seed};\n    std::vector<Mint> result;\n    auto split = [&](auto&& self,\
    \ Fps current) -> void {\n        current.shrink();\n        if (current.size()\
    \ <= 1) return;\n        if (current.size() == 2) {\n            result.push_back((Mint(0)\
    \ - current[0]) / current[1]);\n            return;\n        }\n\n        Fps\
    \ divisor;\n        do {\n            Fps shifted_x(2);\n            shifted_x[0]\
    \ = Mint(random() % modulus);\n            shifted_x[1] = Mint(1);\n         \
    \   Fps separator = polynomial_pow_mod(\n                std::move(shifted_x),\
    \ (modulus - 1) / 2, current);\n            if (separator.empty()) separator.resize(1);\n\
    \            separator[0] -= Mint(1);\n            separator.shrink();\n     \
    \       divisor = polynomial_gcd(current, separator);\n        } while (divisor.size()\
    \ <= 1 || divisor.size() == current.size());\n\n        auto division = current.divmod(divisor);\n\
    \        assert(division.second.empty());\n        self(self, std::move(divisor));\n\
    \        self(self, std::move(division.first));\n    };\n    split(split, std::move(linear_part));\n\
    \n    std::sort(result.begin(), result.end(), [](Mint lhs, Mint rhs) {\n     \
    \   return lhs.val() < rhs.val();\n    });\n    result.erase(std::unique(result.begin(),\
    \ result.end()), result.end());\n    return result;\n}\n\n}  // namespace fps\n\
    }  // namespace m1une\n\n\n#line 1 \"math/fps/product_of_polynomials.hpp\"\n\n\
    \n\n#line 6 \"math/fps/product_of_polynomials.hpp\"\n#include <queue>\n#line 9\
    \ \"math/fps/product_of_polynomials.hpp\"\n\n#line 11 \"math/fps/product_of_polynomials.hpp\"\
    \n\nnamespace m1une::fps {\n\n// Multiply shortest factors first. A nonnegative\
    \ limit includes that degree.\n// Pass std::move(polys) to consume the input buffers.\n\
    template <class Polynomial>\nPolynomial product_of_polynomials(std::vector<Polynomial>\
    \ polys, int degree_limit = -1) {\n    assert(degree_limit >= -1);\n    using\
    \ Mint = typename Polynomial::value_type;\n    const auto truncate = [&](Polynomial&\
    \ poly) {\n        if (degree_limit >= 0 && poly.size() > std::size_t(degree_limit)\
    \ + 1) {\n            poly.resize(std::size_t(degree_limit) + 1);\n        }\n\
    \    };\n    Mint scalar = 1;\n    std::vector<std::size_t> indices;\n    indices.reserve(polys.size());\n\
    \    for (std::size_t i = 0; i < polys.size(); ++i) {\n        if (polys[i].empty())\
    \ return {};\n        truncate(polys[i]);\n        if (polys[i].size() == 1) scalar\
    \ *= polys[i][0];\n        else indices.push_back(i);\n    }\n    if (indices.empty())\
    \ return Polynomial{scalar};\n\n    auto longer = [&](std::size_t i, std::size_t\
    \ j) { return polys[i].size() > polys[j].size(); };\n    std::priority_queue<std::size_t,\
    \ std::vector<std::size_t>, decltype(longer)>\n        queue(longer, std::move(indices));\n\
    \    while (queue.size() > 1) {\n        const auto i = queue.top();\n       \
    \ queue.pop();\n        const auto j = queue.top();\n        queue.pop();\n  \
    \      polys[i] = convolution(polys[i], polys[j]);\n        polys[j] = Polynomial();\n\
    \        truncate(polys[i]);\n        queue.push(i);\n    }\n    auto& result\
    \ = polys[queue.top()];\n    if (scalar != Mint(1)) for (auto& x : result) x *=\
    \ scalar;\n    return std::move(result);\n}\n\n}  // namespace m1une::fps\n\n\n\
    #line 1 \"math/fps/rational_function.hpp\"\n\n\n\n#line 10 \"math/fps/rational_function.hpp\"\
    \n\n#line 12 \"math/fps/rational_function.hpp\"\n\nnamespace m1une::fps {\n\n\
    // Exact numerator and product denominator. No coprimality or nonzero\n// constant\
    \ term is required, and common factors are not cancelled.\ntemplate <class Mint>\n\
    std::pair<FormalPowerSeries<Mint>, FormalPowerSeries<Mint>> sum_of_rational_functions(\n\
    \    std::vector<std::pair<FormalPowerSeries<Mint>, FormalPowerSeries<Mint>>>\
    \ terms\n) {\n    using Fps = FormalPowerSeries<Mint>;\n    if (terms.empty())\
    \ return {Fps(), Fps{1}};\n    // The sum of the leaf sizes bounds both degrees\
    \ after a merge. Combine\n    // the two lightest groups first to avoid repeated\
    \ large products.\n    using Item = std::pair<std::size_t, std::size_t>;\n   \
    \ std::vector<Item> items;\n    items.reserve(terms.size());\n    for (std::size_t\
    \ i = 0; i < terms.size(); ++i) {\n        auto& [p, q] = terms[i];\n        p.shrink();\n\
    \        q.shrink();\n        assert(!q.empty());\n        items.emplace_back(std::max(p.size(),\
    \ q.size()), i);\n    }\n    auto greater = [](Item a, Item b) { return a > b;\
    \ };\n    std::priority_queue<Item, std::vector<Item>, decltype(greater)> queue(greater,\
    \ std::move(items));\n    while (queue.size() > 1) {\n        auto [a, i] = queue.top();\n\
    \        queue.pop();\n        auto [b, j] = queue.top();\n        queue.pop();\n\
    \        auto& [p, q] = terms[i];\n        const auto& [r, s] = terms[j];\n  \
    \      p = convolution(p, s);\n        p += Fps(convolution(r, q));\n        p.shrink();\n\
    \        q = convolution(q, s);\n        terms[j] = {};\n        queue.emplace(a\
    \ + b, i);\n    }\n    return std::move(terms[queue.top().second]);\n}\n\n// [x^k]\
    \ sum_i weights[i]/(1 - bases[i]*x), for k in [0,count).\ntemplate <class Mint>\n\
    std::vector<Mint> weighted_power_sums(const std::vector<Mint>& bases,\n      \
    \                                const std::vector<Mint>& weights, int count)\
    \ {\n    assert(bases.size() == weights.size() && count >= 0);\n    using Fps\
    \ = FormalPowerSeries<Mint>;\n    std::vector<Mint> result(count);\n    if (!count)\
    \ return result;\n    if (count <= 32 || bases.size() <= 32) {\n        for (std::size_t\
    \ i = 0; i < bases.size(); ++i) {\n            Mint term = weights[i];\n     \
    \       for (auto& value : result) {\n                value += term;\n       \
    \         term *= bases[i];\n            }\n        }\n        return result;\n\
    \    }\n    // A short requested prefix should not require a denominator as long\n\
    \    // as the entire input. Each block contributes its own prefix.\n    for (std::size_t\
    \ first = 0; first < bases.size(); first += count) {\n        const std::size_t\
    \ end = std::min(bases.size(), first + count);\n        std::vector<std::pair<Fps,\
    \ Fps>> terms;\n        terms.reserve(end - first);\n        for (std::size_t\
    \ i = first; i < end; ++i) {\n            if (weights[i] != Mint(0)) terms.emplace_back(Fps{weights[i]},\
    \ Fps{1, -bases[i]});\n        }\n        if (terms.empty()) continue;\n     \
    \   auto [p, q] = sum_of_rational_functions(std::move(terms));\n        auto block\
    \ = p.div_series(q, count);\n        for (int k = 0; k < count; ++k) result[k]\
    \ += block[k];\n    }\n    return result;\n}\n\n}  // namespace m1une::fps\n\n\
    \n#line 1 \"math/fps/relaxed_convolution.hpp\"\n\n\n\n#line 7 \"math/fps/relaxed_convolution.hpp\"\
    \n#include <span>\n#line 9 \"math/fps/relaxed_convolution.hpp\"\n\n#line 1 \"\
    math/fps/internal/online_convolution.hpp\"\n\n\n\n#line 6 \"math/fps/internal/online_convolution.hpp\"\
    \n\n#line 8 \"math/fps/internal/online_convolution.hpp\"\n\nnamespace m1une::fps::internal\
    \ {\n\n// Direct products stay cheaper for longer when convolution needs CRT.\n\
    template <class Mint>\ninline constexpr int online_convolution_block = [] {\n\
    \    if constexpr (has_static_modulus<Mint>::value) {\n        if ((Mint::mod()\
    \ - 1) % 64 == 0) return 32;\n    }\n    return 256;\n}();\n\ntemplate <class\
    \ Mint>\nstd::vector<Mint> ntt_tail(const std::vector<Mint>& values, int w) {\n\
    \    std::vector<Mint> f(2 * w);\n    std::copy(values.end() - w, values.end(),\
    \ f.begin());\n    ntt(f, false);\n    return f;\n}\n\n}  // namespace m1une::fps::internal\n\
    \n\n#line 12 \"math/fps/relaxed_convolution.hpp\"\n\nnamespace m1une::fps {\n\n\
    // Online Cauchy product. The next input pair can depend on all earlier outputs.\n\
    template <class Mint>\nclass RelaxedConvolution {\n    using Poly = std::vector<Mint>;\n\
    \    static constexpr int block = internal::online_convolution_block<Mint>;\n\n\
    \    Poly _a, _b, _c;\n    // Level k stores the transformed prefixes of length\
    \ block * 2^k.\n    // Equal prefixes share a transform, even if the streams later\
    \ diverge.\n    struct Prefix {\n        Poly a, b;\n        const Poly& second()\
    \ const { return b.empty() ? a : b; }\n    };\n    std::vector<Prefix> _prefix;\n\
    \n    // At a power of two, circular convolution folds the high half onto\n  \
    \  // the already known low half. Keep the transforms for later blocks.\n    void\
    \ extend_ntt(int n) {\n        auto& p = _prefix.emplace_back();\n        p.a\
    \ = _a;\n        internal::ntt(p.a, false);\n        if (_a != _b) {\n       \
    \     p.b = _b;\n            internal::ntt(p.b, false);\n        }\n        Poly\
    \ product(n);\n        const auto& b = p.second();\n        for (int i = 0; i\
    \ < n; ++i) product[i] = p.a[i] * b[i];\n        internal::ntt(product, true);\n\
    \        for (int i = 0; i < n; ++i) _c[n + i] = product[i] - _c[i];\n    }\n\n\
    \    // Multiply the last w entries by the opposite prefix of length 2w.\n   \
    \ // In a cyclic product of length 2w only the discarded low half wraps.\n   \
    \ void add_middle_ntt(int n, int w) {\n        const int level = std::countr_zero(unsigned(2\
    \ * w / block));\n        const auto& p = _prefix[level];\n        auto x = internal::ntt_tail(_a,\
    \ w);\n        if (p.b.empty() && std::equal(_a.end() - w, _a.end(), _b.end()\
    \ - w)) {\n            for (int i = 0; i < 2 * w; ++i) x[i] *= p.a[i] + p.a[i];\n\
    \        } else {\n            auto y = internal::ntt_tail(_b, w);\n         \
    \   const auto& b = p.second();\n            for (int i = 0; i < 2 * w; ++i) x[i]\
    \ = x[i] * b[i] + y[i] * p.a[i];\n        }\n        internal::ntt(x, true);\n\
    \        for (int i = 0; i < w; ++i) _c[n + i] += x[w + i];\n    }\n\n    // Account\
    \ for terms with max(i,j) in [n-w,n) and i+j in [n,n+w).\n    // Each pair in\
    \ different blocks has exactly one such dyadic split.\n    // When n > w the other\
    \ index is below 2w <= n-w.\n    void prepare(int n) {\n        const int w =\
    \ n & -n;\n        if (n == w) _c.resize(2 * n);\n        if constexpr (internal::has_static_modulus<Mint>::value)\
    \ {\n            if ((Mint::mod() - 1) % (n == w ? n : 2 * w) == 0) {\n      \
    \          if (n == w) extend_ntt(n);\n                else add_middle_ntt(n,\
    \ w);\n                return;\n            }\n        }\n\n        // Let the\
    \ ordinary convolution choose its CRT or blocked fallback.\n        if (n == w)\
    \ {\n            auto product = m1une::fps::convolution(_a, _b);\n           \
    \ std::copy(product.begin() + n, product.end(), _c.begin() + n);\n        } else\
    \ {\n            auto add = [&](const Poly& a, const Poly& b) {\n            \
    \    auto product = m1une::fps::convolution(\n                    Poly(a.end()\
    \ - w, a.end()), Poly(b.begin(), b.begin() + 2 * w));\n                for (int\
    \ i = 0; i < w; ++i) _c[n + i] += product[w + i];\n            };\n          \
    \  add(_a, _b);\n            add(_b, _a);\n        }\n    }\n\n   public:\n  \
    \  RelaxedConvolution() = default;\n    explicit RelaxedConvolution(int capacity)\
    \ { reserve(capacity); }\n\n    int size() const { return int(_a.size()); }\n\
    \    bool empty() const { return _a.empty(); }\n\n    void reserve(int capacity)\
    \ {\n        assert(0 <= capacity && capacity <= (1 << 30));\n        _a.reserve(capacity);\n\
    \        _b.reserve(capacity);\n        _c.reserve(std::bit_ceil(unsigned(capacity)));\n\
    \    }\n\n    void clear() {\n        _a.clear();\n        _b.clear();\n     \
    \   _c.clear();\n        _prefix.clear();\n    }\n\n    // Append a[n], b[n] and\
    \ return the now final coefficient c[n].\n    Mint push(Mint a, Mint b) {\n  \
    \      const int n = size();\n        assert(n < (1 << 30));\n        if (n >=\
    \ block && n % block == 0) prepare(n);\n        _a.push_back(a);\n        _b.push_back(b);\n\
    \        // Only terms with the later input in the current block remain.\n   \
    \     if (n < block) {\n            Mint value = 0;\n            for (int i =\
    \ 0; i <= n; ++i) value += _a[i] * _b[n - i];\n            _c.push_back(value);\n\
    \        } else {\n            Mint value = _c[n];\n            for (int i = 0;\
    \ i <= n % block; ++i) {\n                value += _a[i] * _b[n - i] + _b[i] *\
    \ _a[n - i];\n            }\n            _c[n] = value;\n        }\n        return\
    \ _c[n];\n    }\n\n    Mint operator[](int i) const {\n        assert(0 <= i &&\
    \ i < size());\n        return _c[i];\n    }\n\n    std::span<const Mint> coefficients()\
    \ const { return {_c.data(), _a.size()}; }\n};\n\n}  // namespace m1une::fps\n\
    \n\n#line 1 \"math/fps/semi_relaxed_convolution.hpp\"\n\n\n\n#line 10 \"math/fps/semi_relaxed_convolution.hpp\"\
    \n\n#line 13 \"math/fps/semi_relaxed_convolution.hpp\"\n\nnamespace m1une::fps\
    \ {\n\n// Online product of a fixed, zero-extended kernel and a growing stream.\n\
    template <class Mint>\nclass SemiRelaxedConvolution {\n    using Poly = std::vector<Mint>;\n\
    \    static constexpr int block = internal::online_convolution_block<Mint>;\n\
    \    Poly _kernel, _input, _output;\n    std::vector<Poly> _prefix;\n    int _max_width;\n\
    \n    // At the split n, transfer contributions from [n-w,n) into [n,n+w).\n \
    \   // Once w covers the kernel, no still earlier input can reach this block.\n\
    \    void prepare(int n) {\n        const int w = std::min(n & -n, _max_width);\n\
    \        const int len = std::min(2 * w, int(_kernel.size()));\n        if (int(_output.size())\
    \ < n + w) _output.resize(n + w);\n        if constexpr (internal::has_static_modulus<Mint>::value)\
    \ {\n            if ((Mint::mod() - 1) % (2 * w) == 0) {\n                const\
    \ int level = std::countr_zero(unsigned(w / block));\n                if (level\
    \ == int(_prefix.size())) {\n                    auto& p = _prefix.emplace_back(2\
    \ * w);\n                    std::copy_n(_kernel.begin(), len, p.begin());\n \
    \                   internal::ntt(p, false);\n                }\n            \
    \    // Only the low half of this cyclic product can wrap.\n                auto\
    \ a = internal::ntt_tail(_input, w);\n                const auto& p = _prefix[level];\n\
    \                for (int i = 0; i < 2 * w; ++i) a[i] *= p[i];\n             \
    \   internal::ntt(a, true);\n                for (int i = 0; i < w; ++i) _output[n\
    \ + i] += a[w + i];\n                return;\n            }\n        }\n     \
    \   auto product = m1une::fps::convolution(\n            Poly(_input.end() - w,\
    \ _input.end()), Poly(_kernel.begin(), _kernel.begin() + len));\n        for (int\
    \ i = 0; i < std::min(w, len - 1); ++i) _output[n + i] += product[w + i];\n  \
    \  }\n\n   public:\n    explicit SemiRelaxedConvolution(std::vector<Mint> kernel,\
    \ int capacity = 0)\n        : _kernel(std::move(kernel)) {\n        assert(_kernel.size()\
    \ <= (1u << 30));\n        _max_width = int(std::bit_ceil(unsigned(_kernel.size())));\n\
    \        reserve(capacity);\n    }\n\n    int size() const { return int(_input.size());\
    \ }\n    bool empty() const { return _input.empty(); }\n    const std::vector<Mint>&\
    \ kernel() const { return _kernel; }\n\n    void reserve(int capacity) {\n   \
    \     assert(0 <= capacity && capacity <= (1 << 30));\n        _input.reserve(capacity);\n\
    \        _output.reserve(std::bit_ceil(unsigned(capacity)));\n    }\n\n    //\
    \ The kernel and its transforms are valid for the next stream as well.\n    void\
    \ clear() {\n        _input.clear();\n        _output.clear();\n    }\n\n    Mint\
    \ push(Mint value) {\n        const int n = size();\n        assert(n < (1 <<\
    \ 30));\n        const bool small = _kernel.size() <= block;\n        if (!small\
    \ && n && n % block == 0) prepare(n);\n        _input.push_back(value);\n    \
    \    if (int(_output.size()) == n) _output.emplace_back();\n        const int\
    \ count = small ? std::min(n + 1, int(_kernel.size())) : n % block + 1;\n    \
    \    Mint result = _output[n];\n        for (int i = 0; i < count; ++i) result\
    \ += _kernel[i] * _input[n - i];\n        return _output[n] = result;\n    }\n\
    \n    Mint operator[](int i) const {\n        assert(0 <= i && i < size());\n\
    \        return _output[i];\n    }\n\n    std::span<const Mint> coefficients()\
    \ const { return {_output.data(), _input.size()}; }\n};\n\n}  // namespace m1une::fps\n\
    \n\n#line 1 \"math/fps/shift_sampling_points.hpp\"\n\n\n\n#line 9 \"math/fps/shift_sampling_points.hpp\"\
    \n\n#line 13 \"math/fps/shift_sampling_points.hpp\"\n\nnamespace m1une {\nnamespace\
    \ fps {\n\n// Given f(0), ..., f(n-1), return f(start), ..., f(start+count-1).\n\
    template <class Mint>\nstd::vector<Mint> shift_sampling_points(const std::vector<Mint>&\
    \ values,\n                                        std::type_identity_t<Mint>\
    \ start, int count) {\n    assert(!values.empty() && values.size() <= Mint::mod());\n\
    \    assert(count >= 0 && values.size() <= std::size_t(std::numeric_limits<int>::max()\
    \ - count));\n    const int n = int(values.size());\n    if (!count) return {};\n\
    \    if (n == 1) return std::vector<Mint>(count, values[0]);\n    if (count ==\
    \ 1) return {lagrange_interpolate(values, start)};\n    if (start.val() < values.size()\
    \ && count <= n - int(start.val())) {\n        auto first = values.begin() + start.val();\n\
    \        return std::vector<Mint>(first, first + count);\n    }\n\n    math::Combinatorics<Mint>\
    \ comb(n - 1);\n    std::vector<Mint> weighted(n);\n    for (int j = 0; j < n;\
    \ ++j) {\n        Mint w = values[j] * comb.inverse_factorial(j) * comb.inverse_factorial(n\
    \ - 1 - j);\n        weighted[n - 1 - j] = (n - 1 - j) & 1 ? Mint(0) - w : w;\n\
    \    }\n\n    // Batch-invert all nonzero differences. Omit zero factors from\
    \ the\n    // sliding product and copy known samples directly at coincident points.\n\
    \    const int length = n + count - 1;\n    const Mint first = start - Mint(n\
    \ - 1);\n    std::vector<Mint> inverse(length);\n    Mint product = 1, window\
    \ = 1;\n    for (int i = 0; i < length; ++i) {\n        inverse[i] = product;\n\
    \        const Mint x = first + Mint(i);\n        if (x != Mint(0)) product *=\
    \ x;\n        if (i == n - 1) window = product;\n    }\n    Mint suffix = product.inv();\n\
    \    for (int i = length - 1; i >= 0; --i) {\n        const Mint x = first + Mint(i);\n\
    \        if (x == Mint(0)) inverse[i] = 0;\n        else {\n            inverse[i]\
    \ *= suffix;\n            suffix *= x;\n        }\n    }\n    const auto sums\
    \ = middle_product(inverse, weighted);\n    std::vector<Mint> result(count);\n\
    \    for (int i = 0; i < count; ++i) {\n        const Mint x = start + Mint(i);\n\
    \        result[i] = x.val() < values.size() ? values[x.val()] : window * sums[i];\n\
    \        if (inverse[i] != Mint(0)) window *= inverse[i];\n        if (x + Mint(1)\
    \ != Mint(0)) window *= x + Mint(1);\n    }\n    return result;\n}\n\n}  // namespace\
    \ fps\n}  // namespace m1une\n\n\n#line 1 \"math/fps/solve_fps_equation.hpp\"\n\
    \n\n\n#line 6 \"math/fps/solve_fps_equation.hpp\"\n\n#line 1 \"math/newton_method.hpp\"\
    \n\n\n\n#line 5 \"math/newton_method.hpp\"\n\n#line 7 \"math/newton_method.hpp\"\
    \n\nnamespace m1une {\nnamespace math {\n\nnamespace newton_method_detail {\n\n\
    template <class T>\nstruct DefaultQuotient {\n    template <class Numerator, class\
    \ Denominator>\n    auto operator()(\n        const Numerator& numerator,\n  \
    \      const Denominator& denominator\n    ) const {\n        return numerator\
    \ / denominator;\n    }\n};\n\ntemplate <class Mint>\nstruct DefaultQuotient<fps::FormalPowerSeries<Mint>>\
    \ {\n    using Fps = fps::FormalPowerSeries<Mint>;\n\n    int degree;\n\n    Fps\
    \ operator()(const Fps& numerator, const Fps& denominator) const {\n        return\
    \ (numerator.pre(degree) * denominator.inv(degree)).pre(degree);\n    }\n};\n\n\
    template <class T>\nDefaultQuotient<T> make_default_quotient(const T&) {\n   \
    \ return {};\n}\n\ntemplate <class Mint>\nDefaultQuotient<fps::FormalPowerSeries<Mint>>\
    \ make_default_quotient(\n    const fps::FormalPowerSeries<Mint>& value\n) {\n\
    \    return {int(value.size())};\n}\n\n}  // namespace newton_method_detail\n\n\
    template <class T, class F, class Derivative, class Quotient>\nT newton_method(\n\
    \    T initial,\n    F function,\n    Derivative derivative,\n    int iterations,\n\
    \    Quotient quotient\n) {\n    assert(iterations >= 0);\n    for (int iteration\
    \ = 0; iteration < iterations; iteration++) {\n        auto numerator = function(initial);\n\
    \        auto denominator = derivative(initial);\n        initial -= quotient(numerator,\
    \ denominator);\n    }\n    return initial;\n}\n\ntemplate <class T, class F,\
    \ class Derivative>\nT newton_method(\n    T initial,\n    F function,\n    Derivative\
    \ derivative,\n    int iterations\n) {\n    auto quotient = newton_method_detail::make_default_quotient(initial);\n\
    \    return newton_method(initial, function, derivative, iterations, quotient);\n\
    }\n\n}  // namespace math\n}  // namespace m1une\n\n\n#line 8 \"math/fps/solve_fps_equation.hpp\"\
    \n\nnamespace m1une {\nnamespace fps {\n\n// Extends a solution modulo x^initial.size()\
    \ to a solution modulo x^degree.\n// Both callbacks receive the precision currently\
    \ requested by Newton lifting.\ntemplate <class Mint, class Function, class Derivative>\n\
    FormalPowerSeries<Mint> solve_fps_equation(\n    FormalPowerSeries<Mint> initial,\n\
    \    int degree,\n    Function function,\n    Derivative derivative\n) {\n   \
    \ using Fps = FormalPowerSeries<Mint>;\n    assert(degree >= 0);\n    if (degree\
    \ == 0) return {};\n    assert(!initial.empty());\n    if (int(initial.size())\
    \ >= degree) return initial.pre(degree);\n\n    while (int(initial.size()) < degree)\
    \ {\n        const int next_degree = std::min(int(initial.size()) << 1, degree);\n\
    \        initial.resize(next_degree);\n\n        auto truncated_function = [&](const\
    \ Fps& value) {\n            return function(value, next_degree).pre(next_degree);\n\
    \        };\n        auto truncated_derivative = [&](const Fps& value) {\n   \
    \         return derivative(value, next_degree).pre(next_degree);\n        };\n\
    \        initial = math::newton_method(\n            initial, truncated_function,\
    \ truncated_derivative, 1\n        );\n    }\n    return initial;\n}\n\n// Starts\
    \ Newton lifting from a solution modulo x.\ntemplate <class Mint, class Function,\
    \ class Derivative>\nFormalPowerSeries<Mint> solve_fps_equation(\n    int degree,\n\
    \    Mint constant_solution,\n    Function function,\n    Derivative derivative\n\
    ) {\n    assert(degree >= 0);\n    if (degree == 0) return {};\n    return solve_fps_equation(\n\
    \        FormalPowerSeries<Mint>(1, constant_solution),\n        degree,\n   \
    \     function,\n        derivative\n    );\n}\n\n}  // namespace fps\n}  // namespace\
    \ m1une\n\n\n#line 1 \"math/fps/sparse_formal_power_series.hpp\"\n\n\n\n#line\
    \ 9 \"math/fps/sparse_formal_power_series.hpp\"\n\n#line 11 \"math/fps/sparse_formal_power_series.hpp\"\
    \n\nnamespace m1une {\nnamespace fps {\n\nnamespace internal {\n\ntemplate <class\
    \ Mint>\nvoid assert_valid_sparse_fps(const SparseFormalPowerSeries<Mint>& terms,\
    \ int degree) {\n    assert_valid_sparse_fps(terms);\n    assert(terms.empty()\
    \ || terms.back().first < degree);\n    (void)degree;\n}\n\ntemplate <class Mint>\n\
    std::vector<Mint> sparse_integer_inverses(int degree) {\n    assert(degree >=\
    \ 0 && uint32_t(degree) < Mint::mod());\n    std::vector<Mint> inverse(degree);\n\
    \    if (degree <= 1) return inverse;\n    inverse[1] = Mint(1);\n    for (int\
    \ i = 2; i < degree; i++) {\n        const uint32_t quotient = Mint::mod() / uint32_t(i);\n\
    \        const uint32_t remainder = Mint::mod() % uint32_t(i);\n        inverse[i]\
    \ = Mint(0) - Mint(quotient) * inverse[remainder];\n    }\n    return inverse;\n\
    }\n\ntemplate <class Mint>\nFormalPowerSeries<Mint> sparse_unit_pow(const SparseFormalPowerSeries<Mint>&\
    \ terms,\n                                        Mint exponent, int degree) {\n\
    \    assert(degree > 0 && !terms.empty());\n    assert(terms[0].first == 0 &&\
    \ terms[0].second == Mint(1));\n    std::vector<Mint> inverse = sparse_integer_inverses<Mint>(degree);\n\
    \    FormalPowerSeries<Mint> result(degree);\n    result[0] = Mint(1);\n    for\
    \ (int n = 1; n < degree; n++) {\n        Mint coefficient = 0;\n        for (int\
    \ i = 1; i < int(terms.size()) && terms[i].first <= n; i++) {\n            const\
    \ auto& [d, value] = terms[i];\n            coefficient += value * result[n -\
    \ d] *\n                           (exponent * Mint(d) - Mint(n - d));\n     \
    \   }\n        result[n] = coefficient * inverse[n];\n    }\n    return result;\n\
    }\n\n}  // namespace internal\n\ntemplate <class Mint>\nFormalPowerSeries<Mint>\
    \ sparse_fps_inv(const SparseFormalPowerSeries<Mint>& terms,\n               \
    \                        int degree) {\n    assert(degree >= 0);\n    if (degree\
    \ == 0) return {};\n    assert(!terms.empty() && terms.back().first < degree);\n\
    \    FormalPowerSeries<Mint> result(degree);\n    result[0] = 1;\n    result.div_sparse(terms);\n\
    \    return result;\n}\n\ntemplate <class Mint>\nFormalPowerSeries<Mint> sparse_fps_log(const\
    \ SparseFormalPowerSeries<Mint>& terms,\n                                    \
    \   int degree) {\n    assert(degree >= 0);\n    if (degree == 0) return {};\n\
    \    assert(uint32_t(degree) < Mint::mod());\n    internal::assert_valid_sparse_fps(terms,\
    \ degree);\n    assert(!terms.empty() && terms[0].first == 0 && terms[0].second\
    \ == Mint(1));\n\n    std::vector<Mint> inverse = internal::sparse_integer_inverses<Mint>(degree);\n\
    \    FormalPowerSeries<Mint> result(degree);\n    for (int n = 0; n + 1 < degree;\
    \ n++) {\n        Mint derivative_quotient = 0;\n        for (int i = 1; i < int(terms.size())\
    \ && terms[i].first <= n + 1; i++) {\n            const auto& [d, value] = terms[i];\n\
    \            if (d == n + 1) derivative_quotient += Mint(d) * value;\n       \
    \     if (d <= n) {\n                derivative_quotient -=\n                \
    \    value * Mint(n - d + 1) * result[n - d + 1];\n            }\n        }\n\
    \        result[n + 1] = derivative_quotient * inverse[n + 1];\n    }\n    return\
    \ result;\n}\n\ntemplate <class Mint>\nFormalPowerSeries<Mint> sparse_fps_exp(const\
    \ SparseFormalPowerSeries<Mint>& terms,\n                                    \
    \   int degree) {\n    assert(degree >= 0);\n    if (degree == 0) return {};\n\
    \    assert(uint32_t(degree) < Mint::mod());\n    internal::assert_valid_sparse_fps(terms,\
    \ degree);\n    assert(terms.empty() || terms[0].first > 0);\n\n    std::vector<Mint>\
    \ inverse = internal::sparse_integer_inverses<Mint>(degree);\n    FormalPowerSeries<Mint>\
    \ result(degree);\n    result[0] = Mint(1);\n    for (int n = 1; n < degree; n++)\
    \ {\n        Mint coefficient = 0;\n        for (const auto& [d, value] : terms)\
    \ {\n            if (d > n) break;\n            coefficient += Mint(d) * value\
    \ * result[n - d];\n        }\n        result[n] = coefficient * inverse[n];\n\
    \    }\n    return result;\n}\n\ntemplate <class Mint>\nFormalPowerSeries<Mint>\
    \ sparse_fps_pow(const SparseFormalPowerSeries<Mint>& terms,\n               \
    \                        long long exponent, int degree) {\n    assert(exponent\
    \ >= 0 && degree >= 0);\n    if (degree == 0) return {};\n    assert(uint32_t(degree)\
    \ < Mint::mod());\n    internal::assert_valid_sparse_fps(terms, degree);\n   \
    \ if (exponent == 0) {\n        FormalPowerSeries<Mint> result(degree);\n    \
    \    result[0] = Mint(1);\n        return result;\n    }\n    if (terms.empty())\
    \ return FormalPowerSeries<Mint>(degree);\n\n    const int leading_degree = terms[0].first;\n\
    \    if (leading_degree > 0 && exponent > (degree - 1) / leading_degree) {\n \
    \       return FormalPowerSeries<Mint>(degree);\n    }\n    const int offset =\
    \ int(leading_degree * exponent);\n    const int normalized_degree = degree -\
    \ offset;\n    const Mint leading = terms[0].second;\n    const Mint inverse_leading\
    \ = leading.inv();\n    SparseFormalPowerSeries<Mint> normalized;\n    normalized.reserve(terms.size());\n\
    \    for (const auto& [d, value] : terms) {\n        if (d - leading_degree >=\
    \ normalized_degree) break;\n        normalized.emplace_back(d - leading_degree,\
    \ value * inverse_leading);\n    }\n\n    FormalPowerSeries<Mint> unit =\n   \
    \     internal::sparse_unit_pow(normalized, Mint(exponent), normalized_degree);\n\
    \    const Mint scale = leading.pow(exponent);\n    FormalPowerSeries<Mint> result(degree);\n\
    \    for (int i = 0; i < normalized_degree; i++) result[offset + i] = unit[i]\
    \ * scale;\n    return result;\n}\n\ntemplate <class Mint>\nstd::optional<FormalPowerSeries<Mint>>\
    \ sparse_fps_sqrt(\n    const SparseFormalPowerSeries<Mint>& terms, int degree)\
    \ {\n    assert(degree >= 0);\n    if (degree == 0) return FormalPowerSeries<Mint>();\n\
    \    assert(uint32_t(degree) < Mint::mod());\n    internal::assert_valid_sparse_fps(terms,\
    \ degree);\n    assert(Mint(2) != Mint(0));\n    if (terms.empty()) return FormalPowerSeries<Mint>(degree);\n\
    \n    const int leading_degree = terms[0].first;\n    if (leading_degree & 1)\
    \ return std::nullopt;\n    auto leading_root = m1une::math::modular_square_root(terms[0].second);\n\
    \    if (!leading_root.has_value()) return std::nullopt;\n\n    const int normalized_degree\
    \ = degree - leading_degree;\n    const Mint inverse_leading = terms[0].second.inv();\n\
    \    SparseFormalPowerSeries<Mint> normalized;\n    normalized.reserve(terms.size());\n\
    \    for (const auto& [d, value] : terms) {\n        normalized.emplace_back(d\
    \ - leading_degree, value * inverse_leading);\n    }\n    FormalPowerSeries<Mint>\
    \ unit = internal::sparse_unit_pow(\n        normalized, Mint(2).inv(), normalized_degree);\n\
    \n    FormalPowerSeries<Mint> result(degree);\n    const int offset = leading_degree\
    \ / 2;\n    for (int i = 0; i < normalized_degree; i++) {\n        result[offset\
    \ + i] = unit[i] * *leading_root;\n    }\n    return result;\n}\n\n}  // namespace\
    \ fps\n}  // namespace m1une\n\n\n#line 30 \"math/fps/all.hpp\"\n\n\n#line 12\
    \ \"verify/math/fps/fps_algorithms.test.cpp\"\n\nusing mint = m1une::math::modint998244353;\n\
    using mint1e9 = m1une::math::modint1000000007;\nusing Fps = m1une::fps::FormalPowerSeries<mint>;\n\
    \ntemplate <class Mint>\nvoid assert_equal(const std::vector<Mint>& lhs, const\
    \ std::vector<Mint>& rhs) {\n    assert(lhs.size() == rhs.size());\n    for (int\
    \ i = 0; i < int(lhs.size()); i++) assert(lhs[i] == rhs[i]);\n}\n\ntemplate <class\
    \ Mint>\nbool has_recurrence_of_order(const std::vector<Mint>& sequence, int order)\
    \ {\n    assert(0 <= order && order <= int(sequence.size()));\n    const int equation_count\
    \ = int(sequence.size()) - order;\n    std::vector<std::vector<Mint>> matrix(\n\
    \        equation_count, std::vector<Mint>(order + 1)\n    );\n    for (int row\
    \ = 0; row < equation_count; row++) {\n        const int index = order + row;\n\
    \        for (int i = 0; i < order; i++) {\n            matrix[row][i] = sequence[index\
    \ - i - 1];\n        }\n        matrix[row][order] = sequence[index];\n    }\n\
    \n    int pivot_row = 0;\n    for (int column = 0; column < order && pivot_row\
    \ < equation_count; column++) {\n        int pivot = pivot_row;\n        while\
    \ (pivot < equation_count && matrix[pivot][column] == Mint(0)) pivot++;\n    \
    \    if (pivot == equation_count) continue;\n        std::swap(matrix[pivot_row],\
    \ matrix[pivot]);\n\n        const Mint inverse = Mint(1) / matrix[pivot_row][column];\n\
    \        for (int j = column; j <= order; j++) matrix[pivot_row][j] *= inverse;\n\
    \        for (int row = pivot_row + 1; row < equation_count; row++) {\n      \
    \      const Mint scale = matrix[row][column];\n            if (scale == Mint(0))\
    \ continue;\n            for (int j = column; j <= order; j++) {\n           \
    \     matrix[row][j] -= scale * matrix[pivot_row][j];\n            }\n       \
    \ }\n        pivot_row++;\n    }\n\n    for (int row = pivot_row; row < equation_count;\
    \ row++) {\n        bool all_zero = true;\n        for (int column = 0; column\
    \ < order; column++) {\n            if (matrix[row][column] != Mint(0)) all_zero\
    \ = false;\n        }\n        if (all_zero && matrix[row][order] != Mint(0))\
    \ return false;\n    }\n    return true;\n}\n\ntemplate <class Mint>\nvoid assert_recurrence(const\
    \ std::vector<Mint>& sequence,\n                       const std::vector<Mint>&\
    \ recurrence) {\n    const int order = int(recurrence.size());\n    for (int index\
    \ = order; index < int(sequence.size()); index++) {\n        Mint expected = 0;\n\
    \        for (int i = 0; i < order; i++) {\n            expected += recurrence[i]\
    \ * sequence[index - i - 1];\n        }\n        assert(sequence[index] == expected);\n\
    \    }\n    for (int smaller = 0; smaller < order; smaller++) {\n        assert(!has_recurrence_of_order(sequence,\
    \ smaller));\n    }\n}\n\nvoid test_convolution() {\n    std::mt19937 rng(712367);\n\
    \    for (int iteration = 0; iteration < 30; iteration++) {\n        int n = 33\
    \ + int(rng() % 70);\n        int m = 33 + int(rng() % 70);\n        std::vector<mint>\
    \ a(n), b(m);\n        for (mint& value : a) value = mint(static_cast<uint32_t>(rng()));\n\
    \        for (mint& value : b) value = mint(static_cast<uint32_t>(rng()));\n \
    \       assert_equal(m1une::fps::convolution(a, b), m1une::fps::convolution_naive(a,\
    \ b));\n        assert_equal(m1une::fps::convolution(a, a), m1une::fps::convolution_naive(a,\
    \ a));\n        assert_equal(m1une::fps::internal::convolution_998244353_blocked(a,\
    \ b, 64),\n                     m1une::fps::convolution_naive(a, b));\n    }\n\
    \n    std::vector<mint1e9> a(70), b(65);\n    for (mint1e9& value : a) value =\
    \ mint1e9(static_cast<uint32_t>(rng()));\n    for (mint1e9& value : b) value =\
    \ mint1e9(static_cast<uint32_t>(rng()));\n    assert_equal(m1une::fps::convolution(a,\
    \ b), m1une::fps::convolution_naive(a, b));\n}\n\ntemplate <class T>\nvoid test_truncated_arithmetic()\
    \ {\n    using Series = m1une::fps::FormalPowerSeries<T>;\n    std::mt19937 rng(362123);\n\
    \    assert(Series().div_series({}, 0).empty());\n    for (int trial = 0; trial\
    \ < 90; ++trial) {\n        int n = int(rng() % 150);\n        Series f(rng()\
    \ % 175), g(1 + rng() % 155);\n        for (auto& x : f) x = rng();\n        for\
    \ (auto& x : g) x = rng();\n        if (trial % 10 == 0) g.resize(1);\n      \
    \  if (g[0] == T(0)) g[0] = 1;\n\n        auto naive = [&](const Series& a, const\
    \ Series& b) {\n            Series result = m1une::fps::convolution_naive(a, b);\n\
    \            result.resize(n);\n            return result;\n        };\n     \
    \   assert(f.mul_trunc(g, n) == naive(f, g));\n        assert(f.mul_trunc(f, n)\
    \ == naive(f, f));\n        auto q = f.div_series(g, n);\n        assert(int(q.size())\
    \ == n && naive(q, g) == f.pre(n));\n        assert(f.div_series(g).mul_trunc(g)\
    \ == f);\n    }\n}\n\nvoid test_series_functions() {\n    Fps f(96);\n    f[0]\
    \ = 1;\n    for (int i = 1; i < int(f.size()); i++) f[i] = mint(i * i + 7);\n\n\
    \    Fps inverse = f.inv();\n    Fps identity = (f * inverse).pre(int(f.size()));\n\
    \    assert(identity[0] == mint(1));\n    for (int i = 1; i < int(identity.size());\
    \ i++) assert(identity[i] == mint(0));\n\n    Fps logarithm = f.log();\n    assert_equal(logarithm.exp(),\
    \ f);\n    assert_equal(f.derivative().integral().pre(int(f.size())) + Fps(1,\
    \ f[0]), f);\n\n    Fps cube = f.pow(3);\n    assert_equal(cube, ((f * f) * f).pre(int(f.size())));\n\
    \n    Fps shifted(40);\n    shifted[4] = 9;\n    for (int i = 5; i < int(shifted.size());\
    \ i++) shifted[i] = mint(i + 11);\n    auto root = (shifted * shifted).pre(70).sqrt(70);\n\
    \    assert(root.has_value());\n    assert_equal(((*root) * (*root)).pre(70),\
    \ (shifted * shifted).pre(70));\n\n    Fps beyond_precision(8);\n    beyond_precision[5]\
    \ = 1;\n    auto zero_root = beyond_precision.sqrt(5);\n    assert(zero_root.has_value());\n\
    \    assert_equal(*zero_root, Fps(5));\n\n    Fps odd_leading(8);\n    odd_leading[3]\
    \ = 1;\n    assert(!odd_leading.sqrt(8).has_value());\n\n    Fps zero(20);\n \
    \   Fps one(20);\n    one[0] = 1;\n    assert_equal(zero.pow(0), one);\n    assert_equal(zero.pow(7),\
    \ zero);\n}\n\nvoid test_polynomial_operations() {\n    Fps dividend(80), divisor(35);\n\
    \    for (int i = 0; i < int(dividend.size()); i++) dividend[i] = mint(i * 17\
    \ + 3);\n    for (int i = 0; i < int(divisor.size()); i++) divisor[i] = mint(i\
    \ * 5 + 1);\n    auto division = dividend.divmod(divisor);\n    Fps restored =\
    \ division.first * divisor + division.second;\n    restored.resize(dividend.size());\n\
    \    assert_equal(restored, dividend);\n    assert(division.second.size() < divisor.size());\n\
    \n    mint shift = 12345;\n    Fps translated = dividend.taylor_shift(shift);\n\
    \    for (int x = 0; x < 10; x++) {\n        assert(translated.evaluate(mint(x))\
    \ == dividend.evaluate(mint(x) + shift));\n    }\n}\n\nvoid test_multipoint_and_recurrence()\
    \ {\n    Fps polynomial(70);\n    for (int i = 0; i < int(polynomial.size());\
    \ i++) polynomial[i] = mint(i * i * 13 + 5);\n    std::vector<mint> points(70);\n\
    \    for (int i = 0; i < int(points.size()); i++) points[i] = mint(i * 3 + 1);\n\
    \n    std::vector<mint> values = m1une::fps::multipoint_evaluate(polynomial, points);\n\
    \    for (int i = 0; i < int(points.size()); i++) assert(values[i] == polynomial.evaluate(points[i]));\n\
    \    Fps interpolated = m1une::fps::polynomial_interpolate(points, values);\n\
    \    assert_equal(interpolated, polynomial);\n    std::vector<mint> one_point(1,\
    \ mint(42));\n    std::vector<mint> one_value(1, mint(314));\n    assert_equal(m1une::fps::polynomial_interpolate(one_point,\
    \ one_value), Fps(1, mint(314)));\n    assert(m1une::fps::multipoint_evaluate(Fps(),\
    \ std::vector<mint>()).empty());\n\n    std::vector<mint> initial(2);\n    std::vector<mint>\
    \ recurrence(2);\n    initial[0] = 0;\n    initial[1] = 1;\n    recurrence[0]\
    \ = 1;\n    recurrence[1] = 1;\n    mint previous = 0;\n    mint current = 1;\n\
    \    for (uint64_t index = 0; index < 200; index++) {\n        mint expected =\
    \ index == 0 ? previous : current;\n        assert(m1une::fps::linear_recurrence_kth(initial,\
    \ recurrence, index) == expected);\n        if (index > 0) {\n            mint\
    \ next = previous + current;\n            previous = current;\n            current\
    \ = next;\n        }\n    }\n\n    assert(m1une::fps::berlekamp_massey(std::vector<mint>()).empty());\n\
    \    assert(m1une::fps::berlekamp_massey(std::vector<mint>(20)).empty());\n\n\
    \    std::vector<mint> fibonacci = {0, 1};\n    for (int i = 2; i < 30; i++) {\n\
    \        fibonacci.push_back(fibonacci[i - 1] + fibonacci[i - 2]);\n    }\n  \
    \  std::vector<mint> fibonacci_recurrence =\n        m1une::fps::berlekamp_massey(fibonacci);\n\
    \    assert_equal(fibonacci_recurrence, std::vector<mint>{1, 1});\n\n    std::vector<mint>\
    \ suffix_zero = {1, 0, 0, 0, 0, 0};\n    std::vector<mint> suffix_zero_recurrence\
    \ =\n        m1une::fps::berlekamp_massey(suffix_zero);\n    assert_equal(suffix_zero_recurrence,\
    \ std::vector<mint>{0});\n\n    std::mt19937 recurrence_rng(2481632);\n    for\
    \ (int iteration = 0; iteration < 300; iteration++) {\n        const int size\
    \ = int(recurrence_rng() % 17);\n        std::vector<mint> sequence(size);\n \
    \       for (mint& value : sequence) value = mint(recurrence_rng() % 11);\n  \
    \      std::vector<mint> found = m1une::fps::berlekamp_massey(sequence);\n   \
    \     assert_recurrence(sequence, found);\n    }\n}\n\nint main() {\n    m1une::utilities::FastInput\
    \ fast_input;\n    m1une::utilities::FastOutput fast_output;\n\n    test_convolution();\n\
    \    test_truncated_arithmetic<mint>();\n    test_truncated_arithmetic<mint1e9>();\n\
    \    test_series_functions();\n    test_polynomial_operations();\n    test_multipoint_and_recurrence();\n\
    \n    int n, m;\n    fast_input >> n >> m;\n    Fps f(n), g(m);\n    for (auto*\
    \ poly : {&f, &g}) {\n        for (mint& x : *poly) {\n            int a;\n  \
    \          fast_input >> a;\n            x = a;\n        }\n    }\n    auto [q,\
    \ r] = f.divmod(g);\n    fast_output << q.size() << ' ' << r.size() << '\\n';\n\
    \    for (const auto* poly : {&q, &r}) {\n        for (int i = 0; i < int(poly->size());\
    \ ++i) {\n            if (i) fast_output << ' ';\n            fast_output << (*poly)[i].val();\n\
    \        }\n        fast_output << '\\n';\n    }\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/division_of_polynomials\"\
    \n\n#include <cassert>\n#include <cstdint>\n#include \"../../../utilities/fast_io.hpp\"\
    \n#include <random>\n#include <utility>\n#include <vector>\n\n#include \"../../../math/fps/all.hpp\"\
    \n#include \"../../../math/modint.hpp\"\n\nusing mint = m1une::math::modint998244353;\n\
    using mint1e9 = m1une::math::modint1000000007;\nusing Fps = m1une::fps::FormalPowerSeries<mint>;\n\
    \ntemplate <class Mint>\nvoid assert_equal(const std::vector<Mint>& lhs, const\
    \ std::vector<Mint>& rhs) {\n    assert(lhs.size() == rhs.size());\n    for (int\
    \ i = 0; i < int(lhs.size()); i++) assert(lhs[i] == rhs[i]);\n}\n\ntemplate <class\
    \ Mint>\nbool has_recurrence_of_order(const std::vector<Mint>& sequence, int order)\
    \ {\n    assert(0 <= order && order <= int(sequence.size()));\n    const int equation_count\
    \ = int(sequence.size()) - order;\n    std::vector<std::vector<Mint>> matrix(\n\
    \        equation_count, std::vector<Mint>(order + 1)\n    );\n    for (int row\
    \ = 0; row < equation_count; row++) {\n        const int index = order + row;\n\
    \        for (int i = 0; i < order; i++) {\n            matrix[row][i] = sequence[index\
    \ - i - 1];\n        }\n        matrix[row][order] = sequence[index];\n    }\n\
    \n    int pivot_row = 0;\n    for (int column = 0; column < order && pivot_row\
    \ < equation_count; column++) {\n        int pivot = pivot_row;\n        while\
    \ (pivot < equation_count && matrix[pivot][column] == Mint(0)) pivot++;\n    \
    \    if (pivot == equation_count) continue;\n        std::swap(matrix[pivot_row],\
    \ matrix[pivot]);\n\n        const Mint inverse = Mint(1) / matrix[pivot_row][column];\n\
    \        for (int j = column; j <= order; j++) matrix[pivot_row][j] *= inverse;\n\
    \        for (int row = pivot_row + 1; row < equation_count; row++) {\n      \
    \      const Mint scale = matrix[row][column];\n            if (scale == Mint(0))\
    \ continue;\n            for (int j = column; j <= order; j++) {\n           \
    \     matrix[row][j] -= scale * matrix[pivot_row][j];\n            }\n       \
    \ }\n        pivot_row++;\n    }\n\n    for (int row = pivot_row; row < equation_count;\
    \ row++) {\n        bool all_zero = true;\n        for (int column = 0; column\
    \ < order; column++) {\n            if (matrix[row][column] != Mint(0)) all_zero\
    \ = false;\n        }\n        if (all_zero && matrix[row][order] != Mint(0))\
    \ return false;\n    }\n    return true;\n}\n\ntemplate <class Mint>\nvoid assert_recurrence(const\
    \ std::vector<Mint>& sequence,\n                       const std::vector<Mint>&\
    \ recurrence) {\n    const int order = int(recurrence.size());\n    for (int index\
    \ = order; index < int(sequence.size()); index++) {\n        Mint expected = 0;\n\
    \        for (int i = 0; i < order; i++) {\n            expected += recurrence[i]\
    \ * sequence[index - i - 1];\n        }\n        assert(sequence[index] == expected);\n\
    \    }\n    for (int smaller = 0; smaller < order; smaller++) {\n        assert(!has_recurrence_of_order(sequence,\
    \ smaller));\n    }\n}\n\nvoid test_convolution() {\n    std::mt19937 rng(712367);\n\
    \    for (int iteration = 0; iteration < 30; iteration++) {\n        int n = 33\
    \ + int(rng() % 70);\n        int m = 33 + int(rng() % 70);\n        std::vector<mint>\
    \ a(n), b(m);\n        for (mint& value : a) value = mint(static_cast<uint32_t>(rng()));\n\
    \        for (mint& value : b) value = mint(static_cast<uint32_t>(rng()));\n \
    \       assert_equal(m1une::fps::convolution(a, b), m1une::fps::convolution_naive(a,\
    \ b));\n        assert_equal(m1une::fps::convolution(a, a), m1une::fps::convolution_naive(a,\
    \ a));\n        assert_equal(m1une::fps::internal::convolution_998244353_blocked(a,\
    \ b, 64),\n                     m1une::fps::convolution_naive(a, b));\n    }\n\
    \n    std::vector<mint1e9> a(70), b(65);\n    for (mint1e9& value : a) value =\
    \ mint1e9(static_cast<uint32_t>(rng()));\n    for (mint1e9& value : b) value =\
    \ mint1e9(static_cast<uint32_t>(rng()));\n    assert_equal(m1une::fps::convolution(a,\
    \ b), m1une::fps::convolution_naive(a, b));\n}\n\ntemplate <class T>\nvoid test_truncated_arithmetic()\
    \ {\n    using Series = m1une::fps::FormalPowerSeries<T>;\n    std::mt19937 rng(362123);\n\
    \    assert(Series().div_series({}, 0).empty());\n    for (int trial = 0; trial\
    \ < 90; ++trial) {\n        int n = int(rng() % 150);\n        Series f(rng()\
    \ % 175), g(1 + rng() % 155);\n        for (auto& x : f) x = rng();\n        for\
    \ (auto& x : g) x = rng();\n        if (trial % 10 == 0) g.resize(1);\n      \
    \  if (g[0] == T(0)) g[0] = 1;\n\n        auto naive = [&](const Series& a, const\
    \ Series& b) {\n            Series result = m1une::fps::convolution_naive(a, b);\n\
    \            result.resize(n);\n            return result;\n        };\n     \
    \   assert(f.mul_trunc(g, n) == naive(f, g));\n        assert(f.mul_trunc(f, n)\
    \ == naive(f, f));\n        auto q = f.div_series(g, n);\n        assert(int(q.size())\
    \ == n && naive(q, g) == f.pre(n));\n        assert(f.div_series(g).mul_trunc(g)\
    \ == f);\n    }\n}\n\nvoid test_series_functions() {\n    Fps f(96);\n    f[0]\
    \ = 1;\n    for (int i = 1; i < int(f.size()); i++) f[i] = mint(i * i + 7);\n\n\
    \    Fps inverse = f.inv();\n    Fps identity = (f * inverse).pre(int(f.size()));\n\
    \    assert(identity[0] == mint(1));\n    for (int i = 1; i < int(identity.size());\
    \ i++) assert(identity[i] == mint(0));\n\n    Fps logarithm = f.log();\n    assert_equal(logarithm.exp(),\
    \ f);\n    assert_equal(f.derivative().integral().pre(int(f.size())) + Fps(1,\
    \ f[0]), f);\n\n    Fps cube = f.pow(3);\n    assert_equal(cube, ((f * f) * f).pre(int(f.size())));\n\
    \n    Fps shifted(40);\n    shifted[4] = 9;\n    for (int i = 5; i < int(shifted.size());\
    \ i++) shifted[i] = mint(i + 11);\n    auto root = (shifted * shifted).pre(70).sqrt(70);\n\
    \    assert(root.has_value());\n    assert_equal(((*root) * (*root)).pre(70),\
    \ (shifted * shifted).pre(70));\n\n    Fps beyond_precision(8);\n    beyond_precision[5]\
    \ = 1;\n    auto zero_root = beyond_precision.sqrt(5);\n    assert(zero_root.has_value());\n\
    \    assert_equal(*zero_root, Fps(5));\n\n    Fps odd_leading(8);\n    odd_leading[3]\
    \ = 1;\n    assert(!odd_leading.sqrt(8).has_value());\n\n    Fps zero(20);\n \
    \   Fps one(20);\n    one[0] = 1;\n    assert_equal(zero.pow(0), one);\n    assert_equal(zero.pow(7),\
    \ zero);\n}\n\nvoid test_polynomial_operations() {\n    Fps dividend(80), divisor(35);\n\
    \    for (int i = 0; i < int(dividend.size()); i++) dividend[i] = mint(i * 17\
    \ + 3);\n    for (int i = 0; i < int(divisor.size()); i++) divisor[i] = mint(i\
    \ * 5 + 1);\n    auto division = dividend.divmod(divisor);\n    Fps restored =\
    \ division.first * divisor + division.second;\n    restored.resize(dividend.size());\n\
    \    assert_equal(restored, dividend);\n    assert(division.second.size() < divisor.size());\n\
    \n    mint shift = 12345;\n    Fps translated = dividend.taylor_shift(shift);\n\
    \    for (int x = 0; x < 10; x++) {\n        assert(translated.evaluate(mint(x))\
    \ == dividend.evaluate(mint(x) + shift));\n    }\n}\n\nvoid test_multipoint_and_recurrence()\
    \ {\n    Fps polynomial(70);\n    for (int i = 0; i < int(polynomial.size());\
    \ i++) polynomial[i] = mint(i * i * 13 + 5);\n    std::vector<mint> points(70);\n\
    \    for (int i = 0; i < int(points.size()); i++) points[i] = mint(i * 3 + 1);\n\
    \n    std::vector<mint> values = m1une::fps::multipoint_evaluate(polynomial, points);\n\
    \    for (int i = 0; i < int(points.size()); i++) assert(values[i] == polynomial.evaluate(points[i]));\n\
    \    Fps interpolated = m1une::fps::polynomial_interpolate(points, values);\n\
    \    assert_equal(interpolated, polynomial);\n    std::vector<mint> one_point(1,\
    \ mint(42));\n    std::vector<mint> one_value(1, mint(314));\n    assert_equal(m1une::fps::polynomial_interpolate(one_point,\
    \ one_value), Fps(1, mint(314)));\n    assert(m1une::fps::multipoint_evaluate(Fps(),\
    \ std::vector<mint>()).empty());\n\n    std::vector<mint> initial(2);\n    std::vector<mint>\
    \ recurrence(2);\n    initial[0] = 0;\n    initial[1] = 1;\n    recurrence[0]\
    \ = 1;\n    recurrence[1] = 1;\n    mint previous = 0;\n    mint current = 1;\n\
    \    for (uint64_t index = 0; index < 200; index++) {\n        mint expected =\
    \ index == 0 ? previous : current;\n        assert(m1une::fps::linear_recurrence_kth(initial,\
    \ recurrence, index) == expected);\n        if (index > 0) {\n            mint\
    \ next = previous + current;\n            previous = current;\n            current\
    \ = next;\n        }\n    }\n\n    assert(m1une::fps::berlekamp_massey(std::vector<mint>()).empty());\n\
    \    assert(m1une::fps::berlekamp_massey(std::vector<mint>(20)).empty());\n\n\
    \    std::vector<mint> fibonacci = {0, 1};\n    for (int i = 2; i < 30; i++) {\n\
    \        fibonacci.push_back(fibonacci[i - 1] + fibonacci[i - 2]);\n    }\n  \
    \  std::vector<mint> fibonacci_recurrence =\n        m1une::fps::berlekamp_massey(fibonacci);\n\
    \    assert_equal(fibonacci_recurrence, std::vector<mint>{1, 1});\n\n    std::vector<mint>\
    \ suffix_zero = {1, 0, 0, 0, 0, 0};\n    std::vector<mint> suffix_zero_recurrence\
    \ =\n        m1une::fps::berlekamp_massey(suffix_zero);\n    assert_equal(suffix_zero_recurrence,\
    \ std::vector<mint>{0});\n\n    std::mt19937 recurrence_rng(2481632);\n    for\
    \ (int iteration = 0; iteration < 300; iteration++) {\n        const int size\
    \ = int(recurrence_rng() % 17);\n        std::vector<mint> sequence(size);\n \
    \       for (mint& value : sequence) value = mint(recurrence_rng() % 11);\n  \
    \      std::vector<mint> found = m1une::fps::berlekamp_massey(sequence);\n   \
    \     assert_recurrence(sequence, found);\n    }\n}\n\nint main() {\n    m1une::utilities::FastInput\
    \ fast_input;\n    m1une::utilities::FastOutput fast_output;\n\n    test_convolution();\n\
    \    test_truncated_arithmetic<mint>();\n    test_truncated_arithmetic<mint1e9>();\n\
    \    test_series_functions();\n    test_polynomial_operations();\n    test_multipoint_and_recurrence();\n\
    \n    int n, m;\n    fast_input >> n >> m;\n    Fps f(n), g(m);\n    for (auto*\
    \ poly : {&f, &g}) {\n        for (mint& x : *poly) {\n            int a;\n  \
    \          fast_input >> a;\n            x = a;\n        }\n    }\n    auto [q,\
    \ r] = f.divmod(g);\n    fast_output << q.size() << ' ' << r.size() << '\\n';\n\
    \    for (const auto* poly : {&q, &r}) {\n        for (int i = 0; i < int(poly->size());\
    \ ++i) {\n            if (i) fast_output << ' ';\n            fast_output << (*poly)[i].val();\n\
    \        }\n        fast_output << '\\n';\n    }\n}\n"
  dependsOn:
  - utilities/fast_io.hpp
  - math/fps/all.hpp
  - math/fps/bivariate_formal_power_series.hpp
  - math/fps/formal_power_series.hpp
  - math/modular_square_root.hpp
  - math/fps/convolution.hpp
  - math/fps/internal/ntt998_faster.hpp
  - math/modint.hpp
  - math/fps/composition.hpp
  - math/fps/middle_product.hpp
  - math/fps/compositional_inverse.hpp
  - math/fps/power_projection.hpp
  - math/fps/convolution_ll.hpp
  - math/fps/exponential_generating_function.hpp
  - math/combinatorics.hpp
  - math/fps/floating_point_convolution.hpp
  - math/fps/geometric_sequence_evaluation.hpp
  - math/fps/half_gcd.hpp
  - math/fps/lagrange_interpolation.hpp
  - math/fps/lagrange_inversion.hpp
  - math/fps/linear_recurrence.hpp
  - math/fps/multipoint_evaluation.hpp
  - math/fps/polynomial_factorization.hpp
  - math/fps/polynomial_pow_mod.hpp
  - math/fps/polynomial_roots.hpp
  - math/fps/product_of_polynomials.hpp
  - math/fps/rational_function.hpp
  - math/fps/relaxed_convolution.hpp
  - math/fps/internal/online_convolution.hpp
  - math/fps/convolution.hpp
  - math/fps/semi_relaxed_convolution.hpp
  - math/fps/shift_sampling_points.hpp
  - math/fps/solve_fps_equation.hpp
  - math/newton_method.hpp
  - math/fps/formal_power_series.hpp
  - math/fps/sparse_formal_power_series.hpp
  - math/modint.hpp
  isVerificationFile: true
  path: verify/math/fps/fps_algorithms.test.cpp
  requiredBy: []
  timestamp: '2026-12-30 22:09:21+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/math/fps/fps_algorithms.test.cpp
layout: document
redirect_from:
- /verify/verify/math/fps/fps_algorithms.test.cpp
- /verify/verify/math/fps/fps_algorithms.test.cpp.html
title: verify/math/fps/fps_algorithms.test.cpp
---
