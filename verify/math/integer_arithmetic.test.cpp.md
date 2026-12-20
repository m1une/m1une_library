---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: math/integer_arithmetic.hpp
    title: Integer Roots and Powers
  - icon: ':heavy_check_mark:'
    path: math/integer_division.hpp
    title: Integer Division and Remainders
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
    PROBLEM: https://judge.yosupo.jp/problem/kth_root_integer
    links:
    - https://judge.yosupo.jp/problem/kth_root_integer
  bundledCode: "#line 1 \"verify/math/integer_arithmetic.test.cpp\"\n#define PROBLEM\
    \ \"https://judge.yosupo.jp/problem/kth_root_integer\"\n\n#line 1 \"math/integer_arithmetic.hpp\"\
    \n\n\n\n#include <bit>\n#include <cassert>\n#include <cmath>\n#include <concepts>\n\
    #include <limits>\n#include <optional>\n#include <type_traits>\n\n#line 1 \"math/integer_division.hpp\"\
    \n\n\n\n#line 7 \"math/integer_division.hpp\"\n#include <utility>\n\nnamespace\
    \ m1une {\nnamespace math {\n\n// The remainder has the sign of the divisor, or\
    \ is zero.\ntemplate <class T>\nconstexpr std::pair<T, T> floor_divmod(T x, T\
    \ y) {\n    static_assert(std::numeric_limits<T>::is_integer && !std::is_same_v<T,\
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
    utilities/fast_io.hpp\"\n\n\n\n#include <algorithm>\n#include <array>\n#include\
    \ <cerrno>\n#include <charconv>\n#include <cstddef>\n#include <cstdio>\n#include\
    \ <cstdlib>\n#include <cstdint>\n#include <cstring>\n#include <iterator>\n#include\
    \ <string>\n#include <sys/stat.h>\n#line 18 \"utilities/fast_io.hpp\"\n#include\
    \ <unistd.h>\n#include <vector>\n\nnamespace m1une {\nnamespace utilities {\n\n\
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
    \ m1une\n\n\n#line 5 \"verify/math/integer_arithmetic.test.cpp\"\n\n#line 11 \"\
    verify/math/integer_arithmetic.test.cpp\"\n#include <random>\n\nnamespace {\n\n\
    void test_division() {\n    using m1une::math::ceil_div;\n    using m1une::math::floor_div;\n\
    \    using m1une::math::floor_divmod;\n    static_assert(floor_div(-5, 2) == -3\
    \ && ceil_div(-5, 2) == -2);\n    static_assert(floor_divmod(5, -2).second ==\
    \ -1);\n    static_assert(ceil_div(~0ULL, 2ULL) == (1ULL << 63));\n    static_assert(floor_divmod(__int128_t(1)\
    \ << 100, __int128_t(-3)).second == -2);\n    auto check = [](long long x, long\
    \ long y) {\n        if (!y || (x == std::numeric_limits<long long>::min() &&\
    \ y == -1)) return;\n        auto [q, r] = floor_divmod(x, y);\n        assert(__int128_t(q)\
    \ * y + r == x);\n        assert(y > 0 ? (0 <= r && r < y) : (y < r && r <= 0));\n\
    \        assert(floor_div(x, y) == q);\n        assert(ceil_div(x, y) == q + (r\
    \ != 0));\n    };\n    constexpr long long lo = std::numeric_limits<long long>::min();\n\
    \    constexpr long long hi = std::numeric_limits<long long>::max();\n    for\
    \ (auto x : {lo, lo + 1, -1LL, 0LL, 1LL, hi}) {\n        for (auto y : {lo, -3LL,\
    \ -1LL, 1LL, 3LL, hi}) check(x, y);\n    }\n    std::mt19937_64 random(41);\n\
    \    for (int i = 0; i < 10000; ++i) check(random(), random());\n}\n\ntemplate\
    \ <class T>\nvoid test_square_roots() {\n    using U = std::make_unsigned_t<T>;\n\
    \    U limit = std::min<std::uint64_t>(std::numeric_limits<T>::max(), 100000);\n\
    \    for (U value = 0;; ++value) {\n        T input = static_cast<T>(value);\n\
    \        [[maybe_unused]] T floor = m1une::math::isqrt(input);\n        [[maybe_unused]]\
    \ T ceiling = m1une::math::ceil_sqrt(input);\n        assert(floor <= input /\
    \ (floor == 0 ? 1 : floor));\n        assert(floor == 0 || floor + 1 > input /\
    \ (floor + 1));\n        assert(ceiling == floor || ceiling == floor + 1);\n \
    \       assert(\n            ceiling == floor\n            ? floor * floor ==\
    \ input\n            : floor * floor < input\n        );\n        if (value ==\
    \ limit) break;\n    }\n}\n\ntemplate <class T>\nvoid check_root(T value) {\n\
    \    [[maybe_unused]] const T r = m1une::math::isqrt(value);\n    assert(r >=\
    \ 0 && r < std::numeric_limits<T>::max());\n    assert(r == 0 || r <= value /\
    \ r);\n    assert(r + 1 > value / (r + 1));\n    assert(m1une::math::ceil_sqrt(value)\
    \ == r + (r * r != value));\n    assert(m1une::math::floor_sqrt(value) == r);\n\
    \    assert(m1une::math::floor_kth_root(value, 2) == r);\n}\n\ntemplate <class\
    \ T>\nvoid check_square(T root) {\n    if (root != 0) check_root(root * root -\
    \ 1);\n    check_root(root * root);\n    check_root(root * root + 1);\n}\n\nvoid\
    \ test_large_square_roots() {\n    // The floating-point estimate can round up\
    \ across a square boundary.\n    check_square(1000000000LL);\n    check_square(3037000499LL);\n\
    \    check_square(4294967295ULL);\n    check_root(std::numeric_limits<long long>::max());\n\
    \    check_root(std::numeric_limits<unsigned long long>::max());\n    std::mt19937_64\
    \ rng(20261219);\n    for (int i = 0; i < 10000; ++i) {\n        check_root(rng());\n\
    \        check_square(rng() >> 32);\n    }\n}\n\n#if defined(__SIZEOF_INT128__)\n\
    void test_wide_square_roots() {\n    using I = __int128_t;\n    using U = __uint128_t;\n\
    \    constexpr U max_root = (U(1) << 64) - 1;\n    constexpr U maximum = std::numeric_limits<U>::max();\n\
    \    static_assert(m1une::math::isqrt(maximum) == max_root);\n    static_assert(m1une::math::ceil_sqrt(maximum)\
    \ == max_root + 1);\n\n    check_square(U(1) << 32);\n    check_square(I(1) <<\
    \ 63);\n    constexpr I signed_root = m1une::math::isqrt(std::numeric_limits<I>::max());\n\
    \    check_square(signed_root);\n    check_square(max_root);\n    check_root(std::numeric_limits<I>::max());\n\
    \    check_root(maximum);\n    std::mt19937_64 rng(1234567);\n    for (int i =\
    \ 0; i < 10000; ++i) {\n        const U value = (U(rng()) << 64) | rng();\n  \
    \      check_root(value);\n        check_root(static_cast<I>(value >> 1));\n \
    \       check_square(U(rng()));\n    }\n}\n#endif\n\nvoid test_boundaries() {\n\
    \    constexpr std::uint64_t maximum =\n        std::numeric_limits<std::uint64_t>::max();\n\
    \    constexpr std::uint64_t root = 4294967295ULL;\n    static_assert(m1une::math::isqrt(maximum)\
    \ == root);\n    static_assert(m1une::math::ceil_sqrt(maximum) == root + 1);\n\
    \    static_assert(m1une::math::isqrt(root * root) == root);\n\n    constexpr\
    \ long long signed_maximum =\n        std::numeric_limits<long long>::max();\n\
    \    static_assert(m1une::math::isqrt(signed_maximum) == 3037000499LL);\n    static_assert(m1une::math::ceil_sqrt(signed_maximum)\
    \ == 3037000500LL);\n}\n\ntemplate <class T>\nvoid test_kth_root_boundaries()\
    \ {\n    using m1une::math::floor_kth_root;\n    constexpr T maximum = std::numeric_limits<T>::max();\n\
    \    constexpr int bits = std::numeric_limits<T>::digits;\n    std::mt19937_64\
    \ rng(498231);\n    for (int k = 3; k <= bits; ++k) {\n        // Independent\
    \ of the checked binary exponentiation in floor_kth_root.\n        auto fits =\
    \ [k](T base, T n) {\n            const T limit = n / base;\n            T product\
    \ = 1;\n            for (int i = 0; i < k; ++i) {\n                if (product\
    \ > limit) return false;\n                product *= base;\n            }\n  \
    \          return true;\n        };\n        const T largest = floor_kth_root(maximum,\
    \ k);\n        assert(fits(largest, maximum) && !fits(largest + 1, maximum));\n\
    \        for (int i = 0; i < 32; ++i) {\n            const T base = i == 0 ? largest\
    \ : T(1 + rng() % largest);\n            T power = 1;\n            for (int j\
    \ = 0; j < k; ++j) power *= base;\n            assert(floor_kth_root(T(power -\
    \ 1), k) == base - 1);\n            assert(floor_kth_root(power, k) == base);\n\
    \            if (power < maximum) assert(floor_kth_root(T(power + 1), k) == base);\n\
    \        }\n    }\n}\n\nvoid test_kth_roots() {\n    using m1une::math::checked_ipow;\n\
    \    using m1une::math::floor_kth_root;\n    constexpr std::uint64_t maximum =\n\
    \        std::numeric_limits<std::uint64_t>::max();\n\n    static_assert(floor_kth_root(0ULL,\
    \ 1) == 0);\n    static_assert(floor_kth_root(1ULL, 64) == 1);\n    static_assert(floor_kth_root(7ULL,\
    \ 3) == 1);\n    static_assert(floor_kth_root(8ULL, 3) == 2);\n    static_assert(floor_kth_root(80ULL,\
    \ 4) == 2);\n    static_assert(floor_kth_root(81ULL, 4) == 3);\n    static_assert(floor_kth_root(maximum,\
    \ 1) == maximum);\n    static_assert(floor_kth_root(maximum, 2) == 4294967295ULL);\n\
    \    static_assert(floor_kth_root(maximum, 3) == 2642245ULL);\n    static_assert(floor_kth_root(maximum,\
    \ 64) == 1);\n    static_assert(floor_kth_root(maximum, maximum) == 1);\n    static_assert(floor_kth_root(81,\
    \ 4) == 3);\n    static_assert(floor_kth_root(243, 5) == 3);\n    test_kth_root_boundaries<unsigned\
    \ char>();\n    test_kth_root_boundaries<long long>();\n    test_kth_root_boundaries<unsigned\
    \ long long>();\n#if defined(__SIZEOF_INT128__)\n    test_kth_root_boundaries<__int128_t>();\n\
    \    test_kth_root_boundaries<__uint128_t>();\n#endif\n    static_assert(\n  \
    \      floor_kth_root(std::numeric_limits<long long>::max(), 3U)\n        == 2097151LL\n\
    \    );\n\n    for (std::uint64_t value = 0; value <= 10000; value++) {\n    \
    \    for (unsigned degree = 1; degree <= 16; degree++) {\n            std::uint64_t\
    \ root = floor_kth_root(value, degree);\n            std::optional<std::uint64_t>\
    \ power = checked_ipow(root, degree);\n            assert(power.has_value() &&\
    \ *power <= value);\n\n            std::optional<std::uint64_t> next_power =\n\
    \                checked_ipow(root + 1, degree);\n            assert(!next_power.has_value()\
    \ || value < *next_power);\n        }\n    }\n}\n\nvoid test_powers() {\n    using\
    \ m1une::math::checked_ipow;\n    using m1une::math::ipow;\n\n    static_assert(ipow(0LL,\
    \ 0U) == 1);\n    static_assert(ipow(2LL, 10U) == 1024);\n    static_assert(ipow(-3LL,\
    \ 3U) == -27);\n    static_assert(ipow(-3LL, 4U) == 81);\n    static_assert(\n\
    \        ipow(-2LL, 63U) == std::numeric_limits<long long>::min()\n    );\n  \
    \  static_assert(!checked_ipow(2LL, 63U).has_value());\n    static_assert(!checked_ipow(-2LL,\
    \ 64U).has_value());\n    static_assert(!checked_ipow(10ULL, 20U).has_value());\n\
    \    static_assert(checked_ipow(10ULL, 19U) == std::optional(10000000000000000000ULL));\n\
    \    static_assert(\n        checked_ipow(std::numeric_limits<long long>::min(),\
    \ 1U)\n        == std::optional(std::numeric_limits<long long>::min())\n    );\n\
    \    static_assert(\n        !checked_ipow(std::numeric_limits<long long>::min(),\
    \ 2U).has_value()\n    );\n\n    for (long long base = -20; base <= 20; ++base)\
    \ {\n        [[maybe_unused]] long long expected = 1;\n        for (unsigned exponent\
    \ = 0; exponent <= 8; ++exponent) {\n            assert(ipow(base, exponent) ==\
    \ expected);\n            expected *= base;\n        }\n    }\n}\n\n}  // namespace\n\
    \nint main() {\n    m1une::utilities::FastInput fast_input;\n    m1une::utilities::FastOutput\
    \ fast_output;\n\n    test_division();\n    test_square_roots<signed char>();\n\
    \    test_square_roots<unsigned char>();\n    test_square_roots<short>();\n  \
    \  test_square_roots<unsigned short>();\n    test_square_roots<int>();\n    test_square_roots<unsigned\
    \ int>();\n    test_square_roots<long long>();\n    test_square_roots<unsigned\
    \ long long>();\n    test_large_square_roots();\n#if defined(__SIZEOF_INT128__)\n\
    \    test_wide_square_roots();\n#endif\n    test_boundaries();\n    test_kth_roots();\n\
    \    test_powers();\n\n    int test_count;\n    fast_input >> test_count;\n  \
    \  while (test_count--) {\n        std::uint64_t value;\n        int degree;\n\
    \        fast_input >> value >> degree;\n        fast_output << m1une::math::floor_kth_root(value,\
    \ degree) << '\\n';\n    }\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/kth_root_integer\"\n\n\
    #include \"../../math/integer_arithmetic.hpp\"\n#include \"../../utilities/fast_io.hpp\"\
    \n\n#include <algorithm>\n#include <cassert>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <random>\n\nnamespace {\n\nvoid test_division()\
    \ {\n    using m1une::math::ceil_div;\n    using m1une::math::floor_div;\n   \
    \ using m1une::math::floor_divmod;\n    static_assert(floor_div(-5, 2) == -3 &&\
    \ ceil_div(-5, 2) == -2);\n    static_assert(floor_divmod(5, -2).second == -1);\n\
    \    static_assert(ceil_div(~0ULL, 2ULL) == (1ULL << 63));\n    static_assert(floor_divmod(__int128_t(1)\
    \ << 100, __int128_t(-3)).second == -2);\n    auto check = [](long long x, long\
    \ long y) {\n        if (!y || (x == std::numeric_limits<long long>::min() &&\
    \ y == -1)) return;\n        auto [q, r] = floor_divmod(x, y);\n        assert(__int128_t(q)\
    \ * y + r == x);\n        assert(y > 0 ? (0 <= r && r < y) : (y < r && r <= 0));\n\
    \        assert(floor_div(x, y) == q);\n        assert(ceil_div(x, y) == q + (r\
    \ != 0));\n    };\n    constexpr long long lo = std::numeric_limits<long long>::min();\n\
    \    constexpr long long hi = std::numeric_limits<long long>::max();\n    for\
    \ (auto x : {lo, lo + 1, -1LL, 0LL, 1LL, hi}) {\n        for (auto y : {lo, -3LL,\
    \ -1LL, 1LL, 3LL, hi}) check(x, y);\n    }\n    std::mt19937_64 random(41);\n\
    \    for (int i = 0; i < 10000; ++i) check(random(), random());\n}\n\ntemplate\
    \ <class T>\nvoid test_square_roots() {\n    using U = std::make_unsigned_t<T>;\n\
    \    U limit = std::min<std::uint64_t>(std::numeric_limits<T>::max(), 100000);\n\
    \    for (U value = 0;; ++value) {\n        T input = static_cast<T>(value);\n\
    \        [[maybe_unused]] T floor = m1une::math::isqrt(input);\n        [[maybe_unused]]\
    \ T ceiling = m1une::math::ceil_sqrt(input);\n        assert(floor <= input /\
    \ (floor == 0 ? 1 : floor));\n        assert(floor == 0 || floor + 1 > input /\
    \ (floor + 1));\n        assert(ceiling == floor || ceiling == floor + 1);\n \
    \       assert(\n            ceiling == floor\n            ? floor * floor ==\
    \ input\n            : floor * floor < input\n        );\n        if (value ==\
    \ limit) break;\n    }\n}\n\ntemplate <class T>\nvoid check_root(T value) {\n\
    \    [[maybe_unused]] const T r = m1une::math::isqrt(value);\n    assert(r >=\
    \ 0 && r < std::numeric_limits<T>::max());\n    assert(r == 0 || r <= value /\
    \ r);\n    assert(r + 1 > value / (r + 1));\n    assert(m1une::math::ceil_sqrt(value)\
    \ == r + (r * r != value));\n    assert(m1une::math::floor_sqrt(value) == r);\n\
    \    assert(m1une::math::floor_kth_root(value, 2) == r);\n}\n\ntemplate <class\
    \ T>\nvoid check_square(T root) {\n    if (root != 0) check_root(root * root -\
    \ 1);\n    check_root(root * root);\n    check_root(root * root + 1);\n}\n\nvoid\
    \ test_large_square_roots() {\n    // The floating-point estimate can round up\
    \ across a square boundary.\n    check_square(1000000000LL);\n    check_square(3037000499LL);\n\
    \    check_square(4294967295ULL);\n    check_root(std::numeric_limits<long long>::max());\n\
    \    check_root(std::numeric_limits<unsigned long long>::max());\n    std::mt19937_64\
    \ rng(20261219);\n    for (int i = 0; i < 10000; ++i) {\n        check_root(rng());\n\
    \        check_square(rng() >> 32);\n    }\n}\n\n#if defined(__SIZEOF_INT128__)\n\
    void test_wide_square_roots() {\n    using I = __int128_t;\n    using U = __uint128_t;\n\
    \    constexpr U max_root = (U(1) << 64) - 1;\n    constexpr U maximum = std::numeric_limits<U>::max();\n\
    \    static_assert(m1une::math::isqrt(maximum) == max_root);\n    static_assert(m1une::math::ceil_sqrt(maximum)\
    \ == max_root + 1);\n\n    check_square(U(1) << 32);\n    check_square(I(1) <<\
    \ 63);\n    constexpr I signed_root = m1une::math::isqrt(std::numeric_limits<I>::max());\n\
    \    check_square(signed_root);\n    check_square(max_root);\n    check_root(std::numeric_limits<I>::max());\n\
    \    check_root(maximum);\n    std::mt19937_64 rng(1234567);\n    for (int i =\
    \ 0; i < 10000; ++i) {\n        const U value = (U(rng()) << 64) | rng();\n  \
    \      check_root(value);\n        check_root(static_cast<I>(value >> 1));\n \
    \       check_square(U(rng()));\n    }\n}\n#endif\n\nvoid test_boundaries() {\n\
    \    constexpr std::uint64_t maximum =\n        std::numeric_limits<std::uint64_t>::max();\n\
    \    constexpr std::uint64_t root = 4294967295ULL;\n    static_assert(m1une::math::isqrt(maximum)\
    \ == root);\n    static_assert(m1une::math::ceil_sqrt(maximum) == root + 1);\n\
    \    static_assert(m1une::math::isqrt(root * root) == root);\n\n    constexpr\
    \ long long signed_maximum =\n        std::numeric_limits<long long>::max();\n\
    \    static_assert(m1une::math::isqrt(signed_maximum) == 3037000499LL);\n    static_assert(m1une::math::ceil_sqrt(signed_maximum)\
    \ == 3037000500LL);\n}\n\ntemplate <class T>\nvoid test_kth_root_boundaries()\
    \ {\n    using m1une::math::floor_kth_root;\n    constexpr T maximum = std::numeric_limits<T>::max();\n\
    \    constexpr int bits = std::numeric_limits<T>::digits;\n    std::mt19937_64\
    \ rng(498231);\n    for (int k = 3; k <= bits; ++k) {\n        // Independent\
    \ of the checked binary exponentiation in floor_kth_root.\n        auto fits =\
    \ [k](T base, T n) {\n            const T limit = n / base;\n            T product\
    \ = 1;\n            for (int i = 0; i < k; ++i) {\n                if (product\
    \ > limit) return false;\n                product *= base;\n            }\n  \
    \          return true;\n        };\n        const T largest = floor_kth_root(maximum,\
    \ k);\n        assert(fits(largest, maximum) && !fits(largest + 1, maximum));\n\
    \        for (int i = 0; i < 32; ++i) {\n            const T base = i == 0 ? largest\
    \ : T(1 + rng() % largest);\n            T power = 1;\n            for (int j\
    \ = 0; j < k; ++j) power *= base;\n            assert(floor_kth_root(T(power -\
    \ 1), k) == base - 1);\n            assert(floor_kth_root(power, k) == base);\n\
    \            if (power < maximum) assert(floor_kth_root(T(power + 1), k) == base);\n\
    \        }\n    }\n}\n\nvoid test_kth_roots() {\n    using m1une::math::checked_ipow;\n\
    \    using m1une::math::floor_kth_root;\n    constexpr std::uint64_t maximum =\n\
    \        std::numeric_limits<std::uint64_t>::max();\n\n    static_assert(floor_kth_root(0ULL,\
    \ 1) == 0);\n    static_assert(floor_kth_root(1ULL, 64) == 1);\n    static_assert(floor_kth_root(7ULL,\
    \ 3) == 1);\n    static_assert(floor_kth_root(8ULL, 3) == 2);\n    static_assert(floor_kth_root(80ULL,\
    \ 4) == 2);\n    static_assert(floor_kth_root(81ULL, 4) == 3);\n    static_assert(floor_kth_root(maximum,\
    \ 1) == maximum);\n    static_assert(floor_kth_root(maximum, 2) == 4294967295ULL);\n\
    \    static_assert(floor_kth_root(maximum, 3) == 2642245ULL);\n    static_assert(floor_kth_root(maximum,\
    \ 64) == 1);\n    static_assert(floor_kth_root(maximum, maximum) == 1);\n    static_assert(floor_kth_root(81,\
    \ 4) == 3);\n    static_assert(floor_kth_root(243, 5) == 3);\n    test_kth_root_boundaries<unsigned\
    \ char>();\n    test_kth_root_boundaries<long long>();\n    test_kth_root_boundaries<unsigned\
    \ long long>();\n#if defined(__SIZEOF_INT128__)\n    test_kth_root_boundaries<__int128_t>();\n\
    \    test_kth_root_boundaries<__uint128_t>();\n#endif\n    static_assert(\n  \
    \      floor_kth_root(std::numeric_limits<long long>::max(), 3U)\n        == 2097151LL\n\
    \    );\n\n    for (std::uint64_t value = 0; value <= 10000; value++) {\n    \
    \    for (unsigned degree = 1; degree <= 16; degree++) {\n            std::uint64_t\
    \ root = floor_kth_root(value, degree);\n            std::optional<std::uint64_t>\
    \ power = checked_ipow(root, degree);\n            assert(power.has_value() &&\
    \ *power <= value);\n\n            std::optional<std::uint64_t> next_power =\n\
    \                checked_ipow(root + 1, degree);\n            assert(!next_power.has_value()\
    \ || value < *next_power);\n        }\n    }\n}\n\nvoid test_powers() {\n    using\
    \ m1une::math::checked_ipow;\n    using m1une::math::ipow;\n\n    static_assert(ipow(0LL,\
    \ 0U) == 1);\n    static_assert(ipow(2LL, 10U) == 1024);\n    static_assert(ipow(-3LL,\
    \ 3U) == -27);\n    static_assert(ipow(-3LL, 4U) == 81);\n    static_assert(\n\
    \        ipow(-2LL, 63U) == std::numeric_limits<long long>::min()\n    );\n  \
    \  static_assert(!checked_ipow(2LL, 63U).has_value());\n    static_assert(!checked_ipow(-2LL,\
    \ 64U).has_value());\n    static_assert(!checked_ipow(10ULL, 20U).has_value());\n\
    \    static_assert(checked_ipow(10ULL, 19U) == std::optional(10000000000000000000ULL));\n\
    \    static_assert(\n        checked_ipow(std::numeric_limits<long long>::min(),\
    \ 1U)\n        == std::optional(std::numeric_limits<long long>::min())\n    );\n\
    \    static_assert(\n        !checked_ipow(std::numeric_limits<long long>::min(),\
    \ 2U).has_value()\n    );\n\n    for (long long base = -20; base <= 20; ++base)\
    \ {\n        [[maybe_unused]] long long expected = 1;\n        for (unsigned exponent\
    \ = 0; exponent <= 8; ++exponent) {\n            assert(ipow(base, exponent) ==\
    \ expected);\n            expected *= base;\n        }\n    }\n}\n\n}  // namespace\n\
    \nint main() {\n    m1une::utilities::FastInput fast_input;\n    m1une::utilities::FastOutput\
    \ fast_output;\n\n    test_division();\n    test_square_roots<signed char>();\n\
    \    test_square_roots<unsigned char>();\n    test_square_roots<short>();\n  \
    \  test_square_roots<unsigned short>();\n    test_square_roots<int>();\n    test_square_roots<unsigned\
    \ int>();\n    test_square_roots<long long>();\n    test_square_roots<unsigned\
    \ long long>();\n    test_large_square_roots();\n#if defined(__SIZEOF_INT128__)\n\
    \    test_wide_square_roots();\n#endif\n    test_boundaries();\n    test_kth_roots();\n\
    \    test_powers();\n\n    int test_count;\n    fast_input >> test_count;\n  \
    \  while (test_count--) {\n        std::uint64_t value;\n        int degree;\n\
    \        fast_input >> value >> degree;\n        fast_output << m1une::math::floor_kth_root(value,\
    \ degree) << '\\n';\n    }\n}\n"
  dependsOn:
  - math/integer_arithmetic.hpp
  - math/integer_division.hpp
  - utilities/fast_io.hpp
  isVerificationFile: true
  path: verify/math/integer_arithmetic.test.cpp
  requiredBy: []
  timestamp: '2026-12-20 17:36:51+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/math/integer_arithmetic.test.cpp
layout: document
redirect_from:
- /verify/verify/math/integer_arithmetic.test.cpp
- /verify/verify/math/integer_arithmetic.test.cpp.html
title: verify/math/integer_arithmetic.test.cpp
---
