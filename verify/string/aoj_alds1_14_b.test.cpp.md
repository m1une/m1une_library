---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: monoid/rolling_hash.hpp
    title: Rolling Hash Monoid
  - icon: ':heavy_check_mark:'
    path: string/detail/symbols.hpp
    title: string/detail/symbols.hpp
  - icon: ':heavy_check_mark:'
    path: string/rolling_hash.hpp
    title: Static Rolling Hash
  - icon: ':heavy_check_mark:'
    path: string/rolling_hash.hpp
    title: Static Rolling Hash
  - icon: ':heavy_check_mark:'
    path: string/trie.hpp
    title: Trie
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
    PROBLEM: https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=ALDS1_14_B
    links:
    - https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=ALDS1_14_B
  bundledCode: "#line 1 \"verify/string/aoj_alds1_14_b.test.cpp\"\n#define PROBLEM\
    \ \"https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=ALDS1_14_B\"\n\n\
    #line 1 \"string/rolling_hash.hpp\"\n\n\n\n#include <algorithm>\n#include <cassert>\n\
    #include <concepts>\n#include <string>\n#include <utility>\n#include <vector>\n\
    \nnamespace m1une {\nnamespace string {\n\n// Standard Rolling Hash for static\
    \ strings.\n// Precomputes hashes to answer substring queries in O(1).\n// Provides\
    \ advanced operations like LCP, lexicographical comparison, and string repetition\
    \ in O(log N).\ntemplate <long long Base = 10007, long long Mod = (1LL << 61)\
    \ - 1>\nstruct RollingHash {\n    std::string s;\n    std::vector<long long> hash;\n\
    \    std::vector<long long> power;\n\n    RollingHash() : RollingHash(std::string())\
    \ {}\n\n    // Constructs the rolling hash table for the given string.\n    explicit\
    \ RollingHash(const std::string& str) : s(str) {\n        int n = s.size();\n\
    \        hash.assign(n + 1, 0);\n        power.assign(n + 1, 1);\n        for\
    \ (int i = 0; i < n; ++i) {\n            // Use __int128_t to prevent overflow\
    \ during multiplication\n            hash[i + 1] = (static_cast<__int128_t>(hash[i])\
    \ * Base + static_cast<unsigned char>(s[i])) % Mod;\n            power[i + 1]\
    \ = (static_cast<__int128_t>(power[i]) * Base) % Mod;\n        }\n    }\n\n  \
    \  // Returns the hash of the substring S[l..r) in O(1).\n    long long get(int\
    \ l, int r) const {\n        assert(0 <= l && l <= r && r <= int(s.size()));\n\
    \        long long res = hash[r] - (static_cast<__int128_t>(hash[l]) * power[r\
    \ - l]) % Mod;\n        if (res < 0) res += Mod;\n        return res;\n    }\n\
    \n    // Returns the hash of the concatenated substrings S[l1..r1) and S[l2..r2).\n\
    \    long long concat(int l1, int r1, int l2, int r2) const {\n        long long\
    \ h1 = get(l1, r1);\n        long long h2 = get(l2, r2);\n        return combine(h1,\
    \ h2, power[r2 - l2]);\n    }\n\n    // Calculates the Longest Common Prefix (LCP)\
    \ length of S[l1..r1) and S[l2..r2) in O(log N).\n    int lcp(int l1, int r1,\
    \ int l2, int r2) const {\n        int len = std::min(r1 - l1, r2 - l2);\n   \
    \     int low = 0, high = len + 1;\n        while (high - low > 1) {\n       \
    \     int mid = low + (high - low) / 2;\n            if (get(l1, l1 + mid) ==\
    \ get(l2, l2 + mid)) {\n                low = mid;\n            } else {\n   \
    \             high = mid;\n            }\n        }\n        return low;\n   \
    \ }\n\n    // Lexicographically compares S[l1..r1) and S[l2..r2) in O(log N).\n\
    \    // Returns -1 if S[l1..r1) < S[l2..r2), 0 if equal, and 1 if S[l1..r1) >\
    \ S[l2..r2).\n    int compare(int l1, int r1, int l2, int r2) const {\n      \
    \  int l = lcp(l1, r1, l2, r2);\n        bool end1 = (l1 + l == r1);\n       \
    \ bool end2 = (l2 + l == r2);\n        if (end1 && end2) return 0;\n        if\
    \ (end1) return -1;\n        if (end2) return 1;\n        return std::char_traits<char>::lt(s[l1\
    \ + l], s[l2 + l]) ? -1 : 1;\n    }\n\n    // Returns the hash of the substring\
    \ S[l..r) repeated 'k' times.\n    long long repeat(int l, int r, long long k)\
    \ const {\n        long long h = get(l, r);\n        long long p = power[r - l];\n\
    \        return repeat_hash(h, p, k);\n    }\n\n    // --- Static Helpers for\
    \ dynamic processing and Monoid integration ---\n\n    // Computes the hash of\
    \ a single string in O(N) time and O(1) space.\n    static long long compute_hash(const\
    \ std::string& str) {\n        long long h = 0;\n        for (unsigned char c\
    \ : str) {\n            h = (static_cast<__int128_t>(h) * Base + c) % Mod;\n \
    \       }\n        return h;\n    }\n\n    // Combines two hashes. Equivalent\
    \ to concatenating string 'b' to the right of string 'a'.\n    static constexpr\
    \ long long combine(long long h1, long long h2, long long base_power2) {\n   \
    \     return (static_cast<__int128_t>(h1) * base_power2 + h2) % Mod;\n    }\n\n\
    \    // Returns the hash of a string (with hash 'h' and base_power 'p') repeated\
    \ 'k' times.\n    static constexpr long long repeat_hash(long long h, long long\
    \ p, long long k) {\n        long long res_h = 0;\n        long long res_p = 1;\n\
    \        long long cur_h = h;\n        long long cur_p = p;\n        while (k\
    \ > 0) {\n            if (k & 1) {\n                res_h = combine(res_h, cur_h,\
    \ cur_p);\n                res_p = (static_cast<__int128_t>(res_p) * cur_p) %\
    \ Mod;\n            }\n            cur_h = combine(cur_h, cur_h, cur_p);\n   \
    \         cur_p = (static_cast<__int128_t>(cur_p) * cur_p) % Mod;\n          \
    \  k >>= 1;\n        }\n        return res_h;\n    }\n\n    // Creates the state\
    \ pair {hash_value, base_power} for a single character.\n    static constexpr\
    \ std::pair<long long, long long> make_single(std::same_as<char> auto c) {\n \
    \       return make_single(static_cast<unsigned char>(c));\n    }\n\n    static\
    \ constexpr std::pair<long long, long long> make_single(long long c) {\n     \
    \   return {c % Mod, Base % Mod};\n    }\n};\n\n}  // namespace string\n}  //\
    \ namespace m1une\n\n\n#line 1 \"utilities/fast_io.hpp\"\n\n\n\n#line 5 \"utilities/fast_io.hpp\"\
    \n#include <array>\n#include <cerrno>\n#include <charconv>\n#include <cstddef>\n\
    #include <cstdio>\n#include <cstdlib>\n#include <cstdint>\n#include <cstring>\n\
    #include <iterator>\n#line 15 \"utilities/fast_io.hpp\"\n#include <sys/stat.h>\n\
    #include <type_traits>\n#line 18 \"utilities/fast_io.hpp\"\n#include <unistd.h>\n\
    #line 20 \"utilities/fast_io.hpp\"\n\nnamespace m1une {\nnamespace utilities {\n\
    \nstruct FastOutput;\n\nnamespace internal {\n\n// Shared with the convenience\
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
    \ m1une\n\n\n#line 1 \"monoid/rolling_hash.hpp\"\n\n\n\n#line 6 \"monoid/rolling_hash.hpp\"\
    \n\n#line 8 \"monoid/rolling_hash.hpp\"\n\nnamespace m1une {\nnamespace monoid\
    \ {\n\n// Monoid for Dynamic Rolling Hash (String Concatenation).\n// Acts as\
    \ a clean wrapper around the mathematical logic defined in string::RollingHash.\n\
    //\n// [Important Usage Note for Contests]\n// To initialize a leaf node for a\
    \ single character S[i], use the `make` method:\n//\n// Example:\n//   std::vector<RH::value_type>\
    \ init_data(N);\n//   for (int i = 0; i < N; ++i) {\n//       init_data[i] = RH::make(S[i]);\n\
    //   }\n//   Segtree<RH> seg(init_data);\ntemplate <long long Base = 10007, long\
    \ long Mod = (1LL << 61) - 1>\nstruct RollingHash {\n    using StringRH = m1une::string::RollingHash<Base,\
    \ Mod>;\n    using value_type = std::pair<long long, long long>;\n    static constexpr\
    \ bool commutative = false;\n\n    // The identity element represents an empty\
    \ string.\n    static constexpr value_type id() {\n        return {0LL, 1LL};\n\
    \    }\n\n    // Combines two hashes by delegating to string::RollingHash.\n \
    \   static constexpr value_type op(const value_type& a, const value_type& b) {\n\
    \        return {StringRH::combine(a.first, b.first, b.second), (static_cast<__int128_t>(a.second)\
    \ * b.second) % Mod};\n    }\n\n    // Helper to securely create a monoid element\
    \ from a single character (or integer).\n    // Delegates to string::RollingHash\
    \ to hide the base/mod mechanics.\n    static constexpr value_type make(std::same_as<char>\
    \ auto c) {\n        return StringRH::make_single(c);\n    }\n\n    static constexpr\
    \ value_type make(long long c) {\n        return StringRH::make_single(c);\n \
    \   }\n};\n\n}  // namespace monoid\n}  // namespace m1une\n\n\n#line 1 \"string/trie.hpp\"\
    \n\n\n\n#line 7 \"string/trie.hpp\"\n#include <limits>\n#line 9 \"string/trie.hpp\"\
    \n\n#line 1 \"string/detail/symbols.hpp\"\n\n\n\n#line 6 \"string/detail/symbols.hpp\"\
    \n#include <string_view>\n#line 8 \"string/detail/symbols.hpp\"\n\nnamespace m1une::string::detail\
    \ {\n\ntemplate <class Sequence>\nconstexpr const Sequence& symbols(const Sequence&\
    \ sequence) {\n    return sequence;\n}\n\n// A literal includes a trailing null\
    \ in its array extent. Keep embedded nulls\n// and all characters in non-terminated\
    \ buffers.\ntemplate <std::size_t N>\nconstexpr std::string_view symbols(const\
    \ char (&text)[N]) {\n    return {text, N - (text[N - 1] == '\\0')};\n}\n\ntemplate\
    \ <int FirstCharacter, class Symbol>\nconstexpr int symbol_code(const Symbol&\
    \ symbol) {\n    if constexpr (FirstCharacter >= 0 && std::is_same_v<Symbol, char>)\
    \ {\n        return static_cast<unsigned char>(symbol);\n    } else {\n      \
    \  return int(symbol);\n    }\n}\n\ntemplate <class Sequence>\ninline constexpr\
    \ bool is_byte_string = std::is_same_v<Sequence, std::string> ||\n           \
    \                            std::is_same_v<Sequence, std::string_view>;\n\n//\
    \ Match std::string and suffix_array for byte strings. Generic sequences\n// retain\
    \ their element ordering, including vectors of signed characters.\ntemplate <class\
    \ Sequence>\nconstexpr bool symbol_less(const Sequence& text, std::size_t i, std::size_t\
    \ j) {\n    if constexpr (is_byte_string<Sequence>) {\n        return static_cast<unsigned\
    \ char>(text[i]) < static_cast<unsigned char>(text[j]);\n    } else {\n      \
    \  return text[i] < text[j];\n    }\n}\n\n}  // namespace m1une::string::detail\n\
    \n\n#line 11 \"string/trie.hpp\"\n\nnamespace m1une {\nnamespace string {\n\n\
    // A multiset trie for a contiguous character alphabet.\ntemplate <int AlphabetSize\
    \ = 26, int FirstCharacter = 'a', bool ReuseNodes = true>\nstruct Trie {\n   \
    \ static_assert(0 < AlphabetSize);\n\n    using node_id = int;\n    static constexpr\
    \ node_id null_node = -1;\n\n    struct Node {\n        std::array<node_id, AlphabetSize>\
    \ child;\n        int subtree_count;\n        int terminal_count;\n\n        Node()\
    \ : subtree_count(0), terminal_count(0) {\n            child.fill(null_node);\n\
    \        }\n    };\n\n   private:\n    std::vector<Node> _nodes;\n    int _distinct_size;\n\
    \    node_id _free_head = null_node;\n\n    template <class Symbol>\n    static\
    \ int symbol_index(const Symbol& symbol) {\n        int index = detail::symbol_code<FirstCharacter>(symbol)\
    \ - FirstCharacter;\n        assert(0 <= index && index < AlphabetSize);\n   \
    \     return index;\n    }\n\n    node_id new_node() {\n        if constexpr (ReuseNodes)\
    \ {\n            if (_free_head != null_node) {\n                const node_id\
    \ id = _free_head;\n                _free_head = _nodes[id].terminal_count;\n\
    \                _nodes[id].terminal_count = 0;\n                return id;\n\
    \            }\n        }\n        assert(_nodes.size() < std::size_t(std::numeric_limits<int>::max()));\n\
    \        _nodes.emplace_back();\n        return int(_nodes.size()) - 1;\n    }\n\
    \n    template <class Sequence>\n    node_id find_node(const Sequence& sequence)\
    \ const {\n        node_id node = 0;\n        for (const auto& symbol : detail::symbols(sequence))\
    \ {\n            node = _nodes[node].child[symbol_index(symbol)];\n          \
    \  if (node == null_node || _nodes[node].subtree_count == 0) {\n             \
    \   return null_node;\n            }\n        }\n        return node;\n    }\n\
    \n    template <class Sequence>\n    int erase_impl(const Sequence& sequence,\
    \ bool all) {\n        const node_id end = find_node(sequence);\n        if (end\
    \ == null_node || _nodes[end].terminal_count == 0) return 0;\n        const int\
    \ removed = all ? _nodes[end].terminal_count : 1;\n        _nodes[end].terminal_count\
    \ -= removed;\n        if (_nodes[end].terminal_count == 0) --_distinct_size;\n\
    \n        // Empty nodes form a suffix of this path. Detach them in one pass,\n\
    \        // using the unused terminal counts as links until the next insertion.\n\
    \        node_id node = root();\n        _nodes[node].subtree_count -= removed;\n\
    \        for (const auto& symbol : detail::symbols(sequence)) {\n            const\
    \ int index = symbol_index(symbol);\n            const node_id child = _nodes[node].child[index];\n\
    \            _nodes[child].subtree_count -= removed;\n            if constexpr\
    \ (ReuseNodes) {\n                if (_nodes[child].subtree_count == 0) {\n  \
    \                  _nodes[node].child[index] = null_node;\n                  \
    \  _nodes[child].terminal_count = _free_head;\n                    _free_head\
    \ = child;\n                }\n            }\n            node = child;\n    \
    \    }\n        return removed;\n    }\n\n   public:\n    Trie() : _nodes(1),\
    \ _distinct_size(0) {}\n\n    int size() const {\n        return _nodes[0].subtree_count;\n\
    \    }\n\n    int distinct_size() const {\n        return _distinct_size;\n  \
    \  }\n\n    bool empty() const {\n        return size() == 0;\n    }\n\n    node_id\
    \ root() const {\n        return 0;\n    }\n\n    const Node& node(node_id id)\
    \ const {\n        assert(0 <= id && std::size_t(id) < _nodes.size());\n     \
    \   if constexpr (ReuseNodes) assert(id == root() || _nodes[id].subtree_count\
    \ > 0);\n        return _nodes[id];\n    }\n\n    template <class Sequence>\n\
    \    node_id find(const Sequence& sequence) const {\n        return find_node(sequence);\n\
    \    }\n\n    std::size_t node_count() const {\n        return _nodes.size();\n\
    \    }\n\n    void reserve(std::size_t node_capacity) {\n        _nodes.reserve(node_capacity);\n\
    \    }\n\n    void clear() {\n        _nodes.clear();\n        _nodes.emplace_back();\n\
    \        _distinct_size = 0;\n        _free_head = null_node;\n    }\n\n    template\
    \ <class Sequence>\n    node_id insert(const Sequence& sequence, int multiplicity\
    \ = 1) {\n        assert(0 < multiplicity);\n        node_id node = 0;\n     \
    \   _nodes[node].subtree_count += multiplicity;\n        for (const auto& symbol\
    \ : detail::symbols(sequence)) {\n            int index = symbol_index(symbol);\n\
    \            node_id child = _nodes[node].child[index];\n            if (child\
    \ == null_node) {\n                child = new_node();\n                _nodes[node].child[index]\
    \ = child;\n            }\n            node = child;\n            _nodes[node].subtree_count\
    \ += multiplicity;\n        }\n        if (_nodes[node].terminal_count == 0) _distinct_size++;\n\
    \        _nodes[node].terminal_count += multiplicity;\n        return node;\n\
    \    }\n\n    template <class Sequence>\n    int count(const Sequence& sequence)\
    \ const {\n        node_id node = find_node(sequence);\n        return node ==\
    \ null_node ? 0 : _nodes[node].terminal_count;\n    }\n\n    template <class Sequence>\n\
    \    bool contains(const Sequence& sequence) const {\n        return count(sequence)\
    \ != 0;\n    }\n\n    // Returns the number of stored strings beginning with prefix.\n\
    \    template <class Sequence>\n    int prefix_count(const Sequence& prefix) const\
    \ {\n        node_id node = find_node(prefix);\n        return node == null_node\
    \ ? 0 : _nodes[node].subtree_count;\n    }\n\n    template <class Sequence>\n\
    \    bool starts_with(const Sequence& prefix) const {\n        return prefix_count(prefix)\
    \ != 0;\n    }\n\n    template <class Sequence>\n    bool erase_one(const Sequence&\
    \ sequence) {\n        return erase_impl(sequence, false) != 0;\n    }\n\n   \
    \ template <class Sequence>\n    bool erase(const Sequence& sequence) {\n    \
    \    return erase_one(sequence);\n    }\n\n    template <class Sequence>\n   \
    \ int erase_all(const Sequence& sequence) {\n        return erase_impl(sequence,\
    \ true);\n    }\n\n    // Calls callback(length, multiplicity) for every stored\
    \ prefix.\n    // The empty prefix is reported with length 0 when it is stored.\n\
    \    template <class Sequence, class Callback>\n    void for_each_prefix(const\
    \ Sequence& sequence, Callback callback) const {\n        int node = 0;\n    \
    \    if (_nodes[node].terminal_count != 0) {\n            callback(0, _nodes[node].terminal_count);\n\
    \        }\n\n        int length = 0;\n        for (const auto& symbol : detail::symbols(sequence))\
    \ {\n            node = _nodes[node].child[symbol_index(symbol)];\n          \
    \  if (node == null_node || _nodes[node].subtree_count == 0) return;\n       \
    \     length++;\n            if (_nodes[node].terminal_count != 0) {\n       \
    \         callback(length, _nodes[node].terminal_count);\n            }\n    \
    \    }\n    }\n\n    // Returns the length of the longest stored string that is\
    \ a prefix.\n    // Returns -1 when no stored prefix exists.\n    template <class\
    \ Sequence>\n    int longest_prefix(const Sequence& sequence) const {\n      \
    \  int result = _nodes[0].terminal_count == 0 ? -1 : 0;\n        for_each_prefix(sequence,\
    \ [&result](int length, int) {\n            result = length;\n        });\n  \
    \      return result;\n    }\n};\n\n}  // namespace string\n}  // namespace m1une\n\
    \n\n#line 10 \"verify/string/aoj_alds1_14_b.test.cpp\"\n\nusing RH = m1une::string::RollingHash<10007,\
    \ 2305843009213693951LL>;\n\nvoid test_bytes() {\n    using M = m1une::monoid::RollingHash<>;\n\
    \    assert(RH().get(0, 0) == 0);\n    std::string bytes;\n    for (int i = 0;\
    \ i < 256; ++i) bytes += char(i);\n    RH rh(bytes);\n    auto state = M::id();\n\
    \    for (int i = 0; i < 256; ++i) {\n        const auto one = M::make(bytes[i]);\n\
    \        assert(one.first == i && rh.get(i, i + 1) == i);\n        assert(RH::compute_hash(bytes.substr(i,\
    \ 1)) == i);\n        state = M::op(state, one);\n        assert(state.first ==\
    \ rh.get(0, i + 1));\n        assert(rh.concat(0, i, i, i + 1) == state.first);\n\
    \        if (i) assert(rh.compare(i - 1, i, i, i + 1) < 0);\n    }\n    assert(RH::compute_hash(bytes)\
    \ == state.first);\n    assert(M::make(-1).first == -1);\n    m1une::string::Trie<256,\
    \ 0> trie;\n    trie.insert(bytes);\n    assert(trie.count(std::vector<unsigned\
    \ char>(bytes.begin(), bytes.end())) == 1);\n    m1une::string::Trie<3, -1> signed_trie;\n\
    \    signed_trie.insert(std::vector<int>{-1, 0, 1});\n    assert(signed_trie.count(std::vector<signed\
    \ char>{-1, 0, 1}) == 1);\n}\n\nint main() {\n    test_bytes();\n    m1une::utilities::FastInput\
    \ fast_input;\n    m1une::utilities::FastOutput fast_output;\n\n    std::string\
    \ T, P;\n    fast_input >> T >> P;\n\n    if (T.size() < P.size()) return 0;\n\
    \n    RH rh(T);\n\n    long long p_hash = RH::compute_hash(P);\n\n    int n =\
    \ T.size(), m = P.size();\n    for (int i = 0; i <= n - m; ++i) {\n        if\
    \ (rh.get(i, i + m) == p_hash) {\n            fast_output << i << \"\\n\";\n \
    \       }\n    }\n\n    return 0;\n}\n"
  code: "#define PROBLEM \"https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=ALDS1_14_B\"\
    \n\n#include \"../../string/rolling_hash.hpp\"\n#include \"../../utilities/fast_io.hpp\"\
    \n#include \"../../monoid/rolling_hash.hpp\"\n#include \"../../string/trie.hpp\"\
    \n#include <cassert>\n#include <string>\n#include <vector>\n\nusing RH = m1une::string::RollingHash<10007,\
    \ 2305843009213693951LL>;\n\nvoid test_bytes() {\n    using M = m1une::monoid::RollingHash<>;\n\
    \    assert(RH().get(0, 0) == 0);\n    std::string bytes;\n    for (int i = 0;\
    \ i < 256; ++i) bytes += char(i);\n    RH rh(bytes);\n    auto state = M::id();\n\
    \    for (int i = 0; i < 256; ++i) {\n        const auto one = M::make(bytes[i]);\n\
    \        assert(one.first == i && rh.get(i, i + 1) == i);\n        assert(RH::compute_hash(bytes.substr(i,\
    \ 1)) == i);\n        state = M::op(state, one);\n        assert(state.first ==\
    \ rh.get(0, i + 1));\n        assert(rh.concat(0, i, i, i + 1) == state.first);\n\
    \        if (i) assert(rh.compare(i - 1, i, i, i + 1) < 0);\n    }\n    assert(RH::compute_hash(bytes)\
    \ == state.first);\n    assert(M::make(-1).first == -1);\n    m1une::string::Trie<256,\
    \ 0> trie;\n    trie.insert(bytes);\n    assert(trie.count(std::vector<unsigned\
    \ char>(bytes.begin(), bytes.end())) == 1);\n    m1une::string::Trie<3, -1> signed_trie;\n\
    \    signed_trie.insert(std::vector<int>{-1, 0, 1});\n    assert(signed_trie.count(std::vector<signed\
    \ char>{-1, 0, 1}) == 1);\n}\n\nint main() {\n    test_bytes();\n    m1une::utilities::FastInput\
    \ fast_input;\n    m1une::utilities::FastOutput fast_output;\n\n    std::string\
    \ T, P;\n    fast_input >> T >> P;\n\n    if (T.size() < P.size()) return 0;\n\
    \n    RH rh(T);\n\n    long long p_hash = RH::compute_hash(P);\n\n    int n =\
    \ T.size(), m = P.size();\n    for (int i = 0; i <= n - m; ++i) {\n        if\
    \ (rh.get(i, i + m) == p_hash) {\n            fast_output << i << \"\\n\";\n \
    \       }\n    }\n\n    return 0;\n}\n"
  dependsOn:
  - string/rolling_hash.hpp
  - utilities/fast_io.hpp
  - monoid/rolling_hash.hpp
  - string/rolling_hash.hpp
  - string/trie.hpp
  - string/detail/symbols.hpp
  isVerificationFile: true
  path: verify/string/aoj_alds1_14_b.test.cpp
  requiredBy: []
  timestamp: '2026-12-24 16:05:29+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/string/aoj_alds1_14_b.test.cpp
layout: document
redirect_from:
- /verify/verify/string/aoj_alds1_14_b.test.cpp
- /verify/verify/string/aoj_alds1_14_b.test.cpp.html
title: verify/string/aoj_alds1_14_b.test.cpp
---
