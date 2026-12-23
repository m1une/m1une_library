---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: math/mod_of_linear.hpp
    title: Mod of Linear
  - icon: ':heavy_check_mark:'
    path: math/number_theory.hpp
    title: Number Theory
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
    PROBLEM: https://judge.yosupo.jp/problem/min_of_mod_of_linear
    links:
    - https://judge.yosupo.jp/problem/min_of_mod_of_linear
  bundledCode: "#line 1 \"verify/math/mod_of_linear.test.cpp\"\n#define PROBLEM \"\
    https://judge.yosupo.jp/problem/min_of_mod_of_linear\"\n\n#line 1 \"math/mod_of_linear.hpp\"\
    \n\n\n\n#include <algorithm>\n#include <cassert>\n#include <cstdint>\n\n#line\
    \ 1 \"math/number_theory.hpp\"\n\n\n\n#line 6 \"math/number_theory.hpp\"\n#include\
    \ <limits>\n#include <tuple>\n#include <utility>\n#include <vector>\n\nnamespace\
    \ m1une {\nnamespace math {\n\nnamespace internal {\n\ninline long long safe_mod(long\
    \ long x, long long mod) {\n    x %= mod;\n    if (x < 0) x += mod;\n    return\
    \ x;\n}\n\ninline unsigned __int128 floor_sum_unsigned(unsigned long long n, unsigned\
    \ long long mod, unsigned long long a,\n                                     \
    \       unsigned long long b) {\n    unsigned __int128 answer = 0;\n    while\
    \ (true) {\n        if (a >= mod) {\n            answer += static_cast<unsigned\
    \ __int128>(n) * (n - 1) / 2 * (a / mod);\n            a %= mod;\n        }\n\
    \        if (b >= mod) {\n            answer += static_cast<unsigned __int128>(n)\
    \ * (b / mod);\n            b %= mod;\n        }\n\n        const unsigned __int128\
    \ y_max = static_cast<unsigned __int128>(a) * n + b;\n        if (y_max < mod)\
    \ break;\n        n = static_cast<unsigned long long>(y_max / mod);\n        b\
    \ = static_cast<unsigned long long>(y_max % mod);\n        unsigned long long\
    \ tmp = mod;\n        mod = a;\n        a = tmp;\n    }\n    return answer;\n\
    }\n\n}  // namespace internal\n\n// Returns (g, x, y), where g = gcd(a, b) is\
    \ nonnegative and\n// a * x + b * y = g. Returns (0, 0, 0) when a = b = 0.\ninline\
    \ std::tuple<long long, long long, long long> extended_gcd(long long a,\n    \
    \                                                           long long b) {\n \
    \   using i128 = __int128;\n    if (a == 0 && b == 0) return {0, 0, 0};\n\n  \
    \  i128 old_remainder = a;\n    i128 remainder = b;\n    if (old_remainder < 0)\
    \ old_remainder = -old_remainder;\n    if (remainder < 0) remainder = -remainder;\n\
    \    i128 old_x = 1;\n    i128 x = 0;\n    i128 old_y = 0;\n    i128 y = 1;\n\n\
    \    while (remainder != 0) {\n        i128 quotient = old_remainder / remainder;\n\
    \n        i128 next = old_remainder - quotient * remainder;\n        old_remainder\
    \ = remainder;\n        remainder = next;\n\n        next = old_x - quotient *\
    \ x;\n        old_x = x;\n        x = next;\n\n        next = old_y - quotient\
    \ * y;\n        old_y = y;\n        y = next;\n    }\n\n    if (a < 0) old_x =\
    \ -old_x;\n    if (b < 0) old_y = -old_y;\n\n#ifndef NDEBUG\n    const i128 minimum\
    \ = std::numeric_limits<long long>::min();\n    const i128 maximum = std::numeric_limits<long\
    \ long>::max();\n    assert(old_remainder <= maximum);\n    assert(minimum <=\
    \ old_x && old_x <= maximum);\n    assert(minimum <= old_y && old_y <= maximum);\n\
    #endif\n    return {static_cast<long long>(old_remainder), static_cast<long long>(old_x),\n\
    \            static_cast<long long>(old_y)};\n}\n\ninline long long pow_mod(long\
    \ long x, unsigned long long exponent, long long mod) {\n    assert(mod >= 1);\n\
    \    if (mod == 1) return 0;\n\n    unsigned long long base = static_cast<unsigned\
    \ long long>(internal::safe_mod(x, mod));\n    unsigned long long result = 1;\n\
    \    const unsigned long long unsigned_mod = static_cast<unsigned long long>(mod);\n\
    \    while (exponent > 0) {\n        if (exponent & 1) {\n            result =\
    \ static_cast<unsigned long long>(static_cast<unsigned __int128>(result) * base\
    \ % unsigned_mod);\n        }\n        base = static_cast<unsigned long long>(static_cast<unsigned\
    \ __int128>(base) * base % unsigned_mod);\n        exponent >>= 1;\n    }\n  \
    \  return static_cast<long long>(result);\n}\n\n// Returns gcd(a, mod) and x such\
    \ that a * x is congruent to gcd(a, mod)\n// modulo mod. The returned x is in\
    \ [0, mod / gcd(a, mod)).\ninline std::pair<long long, long long> inv_gcd(long\
    \ long a, long long mod) {\n    assert(mod >= 1);\n    a = internal::safe_mod(a,\
    \ mod);\n    if (a == 0) return {mod, 0};\n\n    long long s = mod;\n    long\
    \ long t = a;\n    long long m0 = 0;\n    long long m1 = 1;\n    while (t > 0)\
    \ {\n        const long long quotient = s / t;\n        s -= t * quotient;\n \
    \       m0 -= m1 * quotient;\n\n        long long tmp = s;\n        s = t;\n \
    \       t = tmp;\n        tmp = m0;\n        m0 = m1;\n        m1 = tmp;\n   \
    \ }\n    if (m0 < 0) m0 += mod / s;\n    return {s, m0};\n}\n\ninline long long\
    \ inv_mod(long long x, long long mod) {\n    const auto result = inv_gcd(x, mod);\n\
    \    assert(result.first == 1);\n    return result.second;\n}\n\n// Returns the\
    \ smallest nonnegative solution and the least common multiple of\n// the moduli.\
    \ Returns {0, 0} when the system is inconsistent.\ninline std::pair<long long,\
    \ long long> crt(const std::vector<long long>& remainders,\n                 \
    \                          const std::vector<long long>& moduli) {\n    assert(remainders.size()\
    \ == moduli.size());\n\n    long long r0 = 0;\n    long long m0 = 1;\n    for\
    \ (int i = 0; i < int(remainders.size()); i++) {\n        assert(moduli[i] >=\
    \ 1);\n        long long r1 = internal::safe_mod(remainders[i], moduli[i]);\n\
    \        long long m1 = moduli[i];\n\n        if (m0 < m1) {\n            long\
    \ long tmp = r0;\n            r0 = r1;\n            r1 = tmp;\n            tmp\
    \ = m0;\n            m0 = m1;\n            m1 = tmp;\n        }\n        if (m0\
    \ % m1 == 0) {\n            if (r0 % m1 != r1) return {0, 0};\n            continue;\n\
    \        }\n\n        const auto inverse = inv_gcd(m0, m1);\n        const long\
    \ long gcd = inverse.first;\n        const long long reduced_modulus = m1 / gcd;\n\
    \        const __int128 difference = static_cast<__int128>(r1) - r0;\n       \
    \ if (difference % gcd != 0) return {0, 0};\n\n        __int128 multiplier = difference\
    \ / gcd % reduced_modulus;\n        multiplier = multiplier * inverse.second %\
    \ reduced_modulus;\n        if (multiplier < 0) multiplier += reduced_modulus;\n\
    \n        const __int128 new_modulus = static_cast<__int128>(m0) * reduced_modulus;\n\
    \        assert(new_modulus <= std::numeric_limits<long long>::max());\n     \
    \   __int128 new_remainder = static_cast<__int128>(r0) + multiplier * m0;\n  \
    \      new_remainder %= new_modulus;\n        if (new_remainder < 0) new_remainder\
    \ += new_modulus;\n        r0 = static_cast<long long>(new_remainder);\n     \
    \   m0 = static_cast<long long>(new_modulus);\n    }\n    return {r0, m0};\n}\n\
    \n// Returns sum_{i=0}^{n-1} floor((a * i + b) / mod).\ninline long long floor_sum(long\
    \ long n, long long mod, long long a, long long b) {\n    assert(n >= 0);\n  \
    \  assert(mod >= 1);\n\n    const long long normalized_a = internal::safe_mod(a,\
    \ mod);\n    const long long normalized_b = internal::safe_mod(b, mod);\n    __int128\
    \ answer = (static_cast<__int128>(a) - normalized_a) / mod * n * (n - 1) / 2;\n\
    \    answer += (static_cast<__int128>(b) - normalized_b) / mod * n;\n    answer\
    \ += internal::floor_sum_unsigned(static_cast<unsigned long long>(n), static_cast<unsigned\
    \ long long>(mod),\n                                           static_cast<unsigned\
    \ long long>(normalized_a),\n                                           static_cast<unsigned\
    \ long long>(normalized_b));\n\n    assert(answer >= std::numeric_limits<long\
    \ long>::min());\n    assert(answer <= std::numeric_limits<long long>::max());\n\
    \    return static_cast<long long>(answer);\n}\n\n}  // namespace math\n}  //\
    \ namespace m1une\n\n\n#line 9 \"math/mod_of_linear.hpp\"\n\nnamespace m1une::math\
    \ {\n\nnamespace mod_of_linear_detail {\n\n// a and b are canonical residues.\
    \ For each positive quotient q, the first\n// term in its block has remainder\
    \ (b - q * m) mod a. Visit the quotients\n// in descending order to get step m\
    \ mod a, as in Euclid's algorithm.\ninline long long minimum(long long n, long\
    \ long m, long long a, long long b) {\n    long long best = b;\n    while (best\
    \ && a) {\n        const __int128_t end = __int128_t(a) * (n - 1) + b;\n     \
    \   if (end < m) break;\n        n = static_cast<long long>(end / m);\n      \
    \  b = static_cast<long long>(end % m) % a;\n        best = std::min(best, b);\n\
    \        const long long next = m % a;\n        m = a;\n        a = next;\n  \
    \  }\n    return best;\n}\n\n// Reachable residues have the form b % g + j*g.\
    \ Their earliest indices\n// form another modular progression, this time modulo\
    \ the period m/g.\ninline long long first(long long n, long long m, long long\
    \ a, long long b,\n                       long long l, long long r) {\n    if\
    \ (n == 0 || l == r) return -1;\n    if (l <= b && b < r) return 0;\n    const\
    \ auto [g, inv] = inv_gcd(a, m);\n    auto below = [&](long long x) { return x\
    \ / g + (x % g > b % g); };\n    const long long lo = below(l), hi = below(r);\n\
    \    if (lo == hi) return -1;\n    const long long period = m / g;\n    const\
    \ auto start = static_cast<long long>(__int128_t(lo - b / g) * inv % period);\n\
    \    const long long i = minimum(hi - lo, period, inv, internal::safe_mod(start,\
    \ period));\n    return i < n ? i : -1;\n}\n\n}  // namespace mod_of_linear_detail\n\
    \n// All functions use indices 0 <= i < n and least nonnegative residues.\ninline\
    \ long long min_of_mod_of_linear(long long n, long long m, long long a, long long\
    \ b) {\n    assert(n > 0 && m > 0);\n    return mod_of_linear_detail::minimum(n,\
    \ m, internal::safe_mod(a, m), internal::safe_mod(b, m));\n}\n\ninline long long\
    \ max_of_mod_of_linear(long long n, long long m, long long a, long long b) {\n\
    \    assert(n > 0 && m > 0);\n    // Reflect each residue y to m-1-y without negating\
    \ LLONG_MIN.\n    return m - 1 - mod_of_linear_detail::minimum(\n        n, m,\
    \ internal::safe_mod(-(a % m), m), m - 1 - internal::safe_mod(b, m));\n}\n\ninline\
    \ long long first_mod_of_linear(long long n, long long m, long long a, long long\
    \ b,\n                                     long long l, long long r) {\n    assert(n\
    \ >= 0 && m > 0 && 0 <= l && l <= r && r <= m);\n    return mod_of_linear_detail::first(n,\
    \ m, internal::safe_mod(a, m), internal::safe_mod(b, m), l, r);\n}\n\ninline long\
    \ long last_mod_of_linear(long long n, long long m, long long a, long long b,\n\
    \                                    long long l, long long r) {\n    assert(n\
    \ >= 0 && m > 0 && 0 <= l && l <= r && r <= m);\n    if (n == 0) return -1;\n\
    \    const auto end = static_cast<long long>((__int128_t(a) * (n - 1) + b) % m);\n\
    \    const long long i = first_mod_of_linear(n, m, -(a % m), end, l, r);\n   \
    \ return i < 0 ? -1 : n - 1 - i;\n}\n\ninline long long argmin_of_mod_of_linear(long\
    \ long n, long long m, long long a, long long b) {\n    const long long x = min_of_mod_of_linear(n,\
    \ m, a, b);\n    return first_mod_of_linear(n, m, a, b, x, x + 1);\n}\n\ninline\
    \ long long argmax_of_mod_of_linear(long long n, long long m, long long a, long\
    \ long b) {\n    const long long x = max_of_mod_of_linear(n, m, a, b);\n    return\
    \ first_mod_of_linear(n, m, a, b, x, x + 1);\n}\n\ninline __int128_t sum_of_mod_of_linear(long\
    \ long n, long long m, long long a, long long b) {\n    assert(n >= 0 && m > 0);\n\
    \    if (n == 0) return 0;\n    a = internal::safe_mod(a, m);\n    b = internal::safe_mod(b,\
    \ m);\n    // Both terms may exceed 128 bits. Their difference lies in [0, n*m),\n\
    \    // so computing modulo 2^128 recovers the exact sum.\n    const __uint128_t\
    \ raw = __uint128_t(n) * (n - 1) / 2 * a + __uint128_t(n) * b;\n    return __int128_t(raw\
    \ - internal::floor_sum_unsigned(n, m, a, b) * m);\n}\n\ninline long long count_mod_of_linear(long\
    \ long n, long long m, long long a, long long b,\n                           \
    \          long long l, long long r) {\n    assert(n >= 0 && m > 0 && 0 <= l &&\
    \ l <= r && r <= m);\n    if (n == 0 || l == r) return 0;\n    a = internal::safe_mod(a,\
    \ m);\n    const auto base = static_cast<unsigned long long>(internal::safe_mod(b,\
    \ m)) + m;\n    // Shifting by m-x adds one to the quotient exactly for residues\
    \ >= x.\n    return static_cast<long long>(internal::floor_sum_unsigned(n, m,\
    \ a, base - l)\n                                - internal::floor_sum_unsigned(n,\
    \ m, a, base - r));\n}\n\ninline long long kth_smallest_mod_of_linear(long long\
    \ n, long long m, long long a, long long b,\n                                \
    \            long long k) {\n    assert(m > 0 && 0 <= k && k < n);\n    a = internal::safe_mod(a,\
    \ m);\n    b = internal::safe_mod(b, m);\n    const auto base = internal::floor_sum_unsigned(n,\
    \ m, a, b);\n    long long lo = 0, hi = m - 1;\n    while (lo < hi) {\n      \
    \  const long long mid = lo + (hi - lo) / 2;\n        const auto shift = static_cast<unsigned\
    \ long long>(b) + (m - 1 - mid);\n        const auto greater = internal::floor_sum_unsigned(n,\
    \ m, a, shift) - base;\n        if (greater < __uint128_t(n - k)) hi = mid;\n\
    \        else lo = mid + 1;\n    }\n    return lo;\n}\n\n}  // namespace m1une::math\n\
    \n\n#line 1 \"utilities/fast_io.hpp\"\n\n\n\n#line 5 \"utilities/fast_io.hpp\"\
    \n#include <array>\n#include <cerrno>\n#include <charconv>\n#include <cstddef>\n\
    #include <cstdio>\n#include <cstdlib>\n#line 12 \"utilities/fast_io.hpp\"\n#include\
    \ <cstring>\n#include <iterator>\n#include <string>\n#include <sys/stat.h>\n#include\
    \ <type_traits>\n#line 18 \"utilities/fast_io.hpp\"\n#include <unistd.h>\n#line\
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
    \     int c = read_char_raw();\n        bool negative = false;\n        if (c\
    \ == '-' || c == '+') {\n            negative = c == '-';\n            c = read_char_raw();\n\
    \        }\n\n        long double result = 0;\n        while ('0' <= c && c <=\
    \ '9') {\n            result = result * 10 + (c - '0');\n            c = read_char_raw();\n\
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
    \ m1une\n\n\n#line 5 \"verify/math/mod_of_linear.test.cpp\"\n\n#line 8 \"verify/math/mod_of_linear.test.cpp\"\
    \n#include <climits>\n#include <random>\n#line 11 \"verify/math/mod_of_linear.test.cpp\"\
    \n\nusing namespace m1une::math;\nusing ll = long long;\n\nvoid check(int n, ll\
    \ m, ll a, ll b, ll l, ll r) {\n    std::vector<ll> values;\n    __int128_t sum\
    \ = 0;\n    int count = 0, first = -1, last = -1;\n    for (int i = 0; i < n;\
    \ ++i) {\n        ll x = (__int128_t(i) * a + b) % m;\n        if (x < 0) x +=\
    \ m;\n        values.push_back(x);\n        sum += x;\n        if (l <= x && x\
    \ < r) {\n            ++count;\n            if (first == -1) first = i;\n    \
    \        last = i;\n        }\n    }\n    assert(sum_of_mod_of_linear(n, m, a,\
    \ b) == sum);\n    assert(count_mod_of_linear(n, m, a, b, l, r) == count);\n \
    \   assert(first_mod_of_linear(n, m, a, b, l, r) == first);\n    assert(last_mod_of_linear(n,\
    \ m, a, b, l, r) == last);\n    if (!n) return;\n    auto lo = std::min_element(values.begin(),\
    \ values.end());\n    auto hi = std::max_element(values.begin(), values.end());\n\
    \    assert(min_of_mod_of_linear(n, m, a, b) == *lo);\n    assert(max_of_mod_of_linear(n,\
    \ m, a, b) == *hi);\n    assert(argmin_of_mod_of_linear(n, m, a, b) == lo - values.begin());\n\
    \    assert(argmax_of_mod_of_linear(n, m, a, b) == hi - values.begin());\n   \
    \ std::sort(values.begin(), values.end());\n    for (int k = 0; k < n; ++k) {\n\
    \        assert(kth_smallest_mod_of_linear(n, m, a, b, k) == values[k]);\n   \
    \ }\n}\n\nvoid test_mod_of_linear() {\n    for (int m = 1; m <= 7; ++m) {\n  \
    \      for (int a = 0; a < m; ++a) for (int b = 0; b < m; ++b) {\n           \
    \ for (int n = 0; n <= m + 2; ++n) {\n                for (int l = 0; l <= m;\
    \ ++l) for (int r = l; r <= m; ++r) {\n                    check(n, m, a, b, l,\
    \ r);\n                }\n            }\n        }\n    }\n    std::mt19937_64\
    \ rng(213);\n    for (int t = 0; t < 300; ++t) {\n        const ll m = t % 2 ?\
    \ ll(rng() % LLONG_MAX) + 1 : ll(rng() % 100 + 1);\n        ll l = rng() % m,\
    \ r = rng() % m;\n        if (l > r) std::swap(l, r);\n        check(rng() % 20,\
    \ m, ll(rng()), ll(rng()), l, r + 1);\n    }\n    const ll m = LLONG_MAX;\n  \
    \  check(29, m, LLONG_MIN, LLONG_MIN, 0, m);\n    check(10, m, 0, LLONG_MIN, m\
    \ - 1, m);\n    check(30, m - 1, LLONG_MIN, LLONG_MAX, 1, m - 2);\n    // One\
    \ full descending period. The unreduced arithmetic sum exceeds 128 bits.\n   \
    \ assert(sum_of_mod_of_linear(m, m, -1, -1) == __int128_t(m) * (m - 1) / 2);\n\
    \    assert(argmin_of_mod_of_linear(m, m, -1, -1) == m - 1);\n    assert(first_mod_of_linear(m,\
    \ m, -1, -1, 0, 2) == m - 2);\n    assert(last_mod_of_linear(m, m, -1, -1, 0,\
    \ 2) == m - 1);\n    assert(count_mod_of_linear(m, m, -1, -1, 1, m) == m - 1);\n\
    \    assert(kth_smallest_mod_of_linear(m, m, -1, -1, m - 1) == m - 1);\n}\n\n\
    int main() {\n    test_mod_of_linear();\n    m1une::utilities::FastInput in;\n\
    \    m1une::utilities::FastOutput out;\n    int t;\n    in >> t;\n    while (t--)\
    \ {\n        ll n, m, a, b;\n        in >> n >> m >> a >> b;\n        out << min_of_mod_of_linear(n,\
    \ m, a, b) << '\\n';\n    }\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/min_of_mod_of_linear\"\n\
    \n#include \"../../math/mod_of_linear.hpp\"\n#include \"../../utilities/fast_io.hpp\"\
    \n\n#include <algorithm>\n#include <cassert>\n#include <climits>\n#include <random>\n\
    #include <vector>\n\nusing namespace m1une::math;\nusing ll = long long;\n\nvoid\
    \ check(int n, ll m, ll a, ll b, ll l, ll r) {\n    std::vector<ll> values;\n\
    \    __int128_t sum = 0;\n    int count = 0, first = -1, last = -1;\n    for (int\
    \ i = 0; i < n; ++i) {\n        ll x = (__int128_t(i) * a + b) % m;\n        if\
    \ (x < 0) x += m;\n        values.push_back(x);\n        sum += x;\n        if\
    \ (l <= x && x < r) {\n            ++count;\n            if (first == -1) first\
    \ = i;\n            last = i;\n        }\n    }\n    assert(sum_of_mod_of_linear(n,\
    \ m, a, b) == sum);\n    assert(count_mod_of_linear(n, m, a, b, l, r) == count);\n\
    \    assert(first_mod_of_linear(n, m, a, b, l, r) == first);\n    assert(last_mod_of_linear(n,\
    \ m, a, b, l, r) == last);\n    if (!n) return;\n    auto lo = std::min_element(values.begin(),\
    \ values.end());\n    auto hi = std::max_element(values.begin(), values.end());\n\
    \    assert(min_of_mod_of_linear(n, m, a, b) == *lo);\n    assert(max_of_mod_of_linear(n,\
    \ m, a, b) == *hi);\n    assert(argmin_of_mod_of_linear(n, m, a, b) == lo - values.begin());\n\
    \    assert(argmax_of_mod_of_linear(n, m, a, b) == hi - values.begin());\n   \
    \ std::sort(values.begin(), values.end());\n    for (int k = 0; k < n; ++k) {\n\
    \        assert(kth_smallest_mod_of_linear(n, m, a, b, k) == values[k]);\n   \
    \ }\n}\n\nvoid test_mod_of_linear() {\n    for (int m = 1; m <= 7; ++m) {\n  \
    \      for (int a = 0; a < m; ++a) for (int b = 0; b < m; ++b) {\n           \
    \ for (int n = 0; n <= m + 2; ++n) {\n                for (int l = 0; l <= m;\
    \ ++l) for (int r = l; r <= m; ++r) {\n                    check(n, m, a, b, l,\
    \ r);\n                }\n            }\n        }\n    }\n    std::mt19937_64\
    \ rng(213);\n    for (int t = 0; t < 300; ++t) {\n        const ll m = t % 2 ?\
    \ ll(rng() % LLONG_MAX) + 1 : ll(rng() % 100 + 1);\n        ll l = rng() % m,\
    \ r = rng() % m;\n        if (l > r) std::swap(l, r);\n        check(rng() % 20,\
    \ m, ll(rng()), ll(rng()), l, r + 1);\n    }\n    const ll m = LLONG_MAX;\n  \
    \  check(29, m, LLONG_MIN, LLONG_MIN, 0, m);\n    check(10, m, 0, LLONG_MIN, m\
    \ - 1, m);\n    check(30, m - 1, LLONG_MIN, LLONG_MAX, 1, m - 2);\n    // One\
    \ full descending period. The unreduced arithmetic sum exceeds 128 bits.\n   \
    \ assert(sum_of_mod_of_linear(m, m, -1, -1) == __int128_t(m) * (m - 1) / 2);\n\
    \    assert(argmin_of_mod_of_linear(m, m, -1, -1) == m - 1);\n    assert(first_mod_of_linear(m,\
    \ m, -1, -1, 0, 2) == m - 2);\n    assert(last_mod_of_linear(m, m, -1, -1, 0,\
    \ 2) == m - 1);\n    assert(count_mod_of_linear(m, m, -1, -1, 1, m) == m - 1);\n\
    \    assert(kth_smallest_mod_of_linear(m, m, -1, -1, m - 1) == m - 1);\n}\n\n\
    int main() {\n    test_mod_of_linear();\n    m1une::utilities::FastInput in;\n\
    \    m1une::utilities::FastOutput out;\n    int t;\n    in >> t;\n    while (t--)\
    \ {\n        ll n, m, a, b;\n        in >> n >> m >> a >> b;\n        out << min_of_mod_of_linear(n,\
    \ m, a, b) << '\\n';\n    }\n}\n"
  dependsOn:
  - math/mod_of_linear.hpp
  - math/number_theory.hpp
  - utilities/fast_io.hpp
  isVerificationFile: true
  path: verify/math/mod_of_linear.test.cpp
  requiredBy: []
  timestamp: '2026-12-23 15:15:07+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/math/mod_of_linear.test.cpp
layout: document
redirect_from:
- /verify/verify/math/mod_of_linear.test.cpp
- /verify/verify/math/mod_of_linear.test.cpp.html
title: verify/math/mod_of_linear.test.cpp
---
