---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: ds/range_query/linear_rmq.hpp
    title: Linear RMQ
  - icon: ':heavy_check_mark:'
    path: string/detail/symbols.hpp
    title: string/detail/symbols.hpp
  - icon: ':heavy_check_mark:'
    path: string/manacher.hpp
    title: Manacher Algorithm
  - icon: ':heavy_check_mark:'
    path: string/manacher.hpp
    title: Manacher Algorithm
  - icon: ':heavy_check_mark:'
    path: string/range_longest_palindrome.hpp
    title: Longest palindrome in a range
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
    PROBLEM: https://judge.yosupo.jp/problem/enumerate_palindromes
    links:
    - https://judge.yosupo.jp/problem/enumerate_palindromes
  bundledCode: "#line 1 \"verify/string/manacher.test.cpp\"\n#define PROBLEM \"https://judge.yosupo.jp/problem/enumerate_palindromes\"\
    \n\n#line 1 \"string/manacher.hpp\"\n\n\n\n#include <algorithm>\n#include <cassert>\n\
    #include <vector>\n\n#line 1 \"string/detail/symbols.hpp\"\n\n\n\n#include <cstddef>\n\
    #include <string>\n#include <string_view>\n#include <type_traits>\n\nnamespace\
    \ m1une::string::detail {\n\ntemplate <class Sequence>\nconstexpr const Sequence&\
    \ symbols(const Sequence& sequence) {\n    return sequence;\n}\n\n// A literal\
    \ includes a trailing null in its array extent. Keep embedded nulls\n// and all\
    \ characters in non-terminated buffers.\ntemplate <std::size_t N>\nconstexpr std::string_view\
    \ symbols(const char (&text)[N]) {\n    return {text, N - (text[N - 1] == '\\\
    0')};\n}\n\ntemplate <int FirstCharacter, class Symbol>\nconstexpr int symbol_code(const\
    \ Symbol& symbol) {\n    if constexpr (FirstCharacter >= 0 && std::is_same_v<Symbol,\
    \ char>) {\n        return static_cast<unsigned char>(symbol);\n    } else {\n\
    \        return int(symbol);\n    }\n}\n\ntemplate <class Sequence>\ninline constexpr\
    \ bool is_byte_string = std::is_same_v<Sequence, std::string> ||\n           \
    \                            std::is_same_v<Sequence, std::string_view>;\n\n//\
    \ Match std::string and suffix_array for byte strings. Generic sequences\n// retain\
    \ their element ordering, including vectors of signed characters.\ntemplate <class\
    \ Sequence>\nconstexpr bool symbol_less(const Sequence& text, std::size_t i, std::size_t\
    \ j) {\n    if constexpr (is_byte_string<Sequence>) {\n        return static_cast<unsigned\
    \ char>(text[i]) < static_cast<unsigned char>(text[j]);\n    } else {\n      \
    \  return text[i] < text[j];\n    }\n}\n\n}  // namespace m1une::string::detail\n\
    \n\n#line 9 \"string/manacher.hpp\"\n\nnamespace m1une {\nnamespace string {\n\
    \nstruct ManacherResult {\n    // odd[i] is the radius including center i.\n \
    \   // The palindrome is [i - odd[i] + 1, i + odd[i]).\n    std::vector<int> odd;\n\
    \n    // even[i] is the radius centered between i - 1 and i.\n    // The palindrome\
    \ is [i - even[i], i + even[i]).\n    std::vector<int> even;\n\n    int size()\
    \ const {\n        return int(odd.size());\n    }\n\n    bool empty() const {\n\
    \        return odd.empty();\n    }\n\n    bool is_palindrome(int left, int right)\
    \ const {\n        int n = size();\n        assert(0 <= left && left <= right\
    \ && right <= n);\n        int length = right - left;\n        if (length == 0)\
    \ return true;\n        if (length & 1) {\n            int center = (left + right)\
    \ / 2;\n            return length / 2 + 1 <= odd[center];\n        }\n       \
    \ int center = (left + right) / 2;\n        return length / 2 <= even[center];\n\
    \    }\n\n    int longest_length() const {\n        int result = 0;\n        for\
    \ (int radius : odd) result = std::max(result, 2 * radius - 1);\n        for (int\
    \ radius : even) result = std::max(result, 2 * radius);\n        return result;\n\
    \    }\n};\n\ntemplate <class Sequence>\nManacherResult manacher(const Sequence&\
    \ sequence) {\n    int n = int(detail::symbols(sequence).size());\n    ManacherResult\
    \ result;\n    result.odd.assign(n, 0);\n    result.even.assign(n, 0);\n\n   \
    \ int left = 0;\n    int right = -1;\n    for (int i = 0; i < n; i++) {\n    \
    \    int radius = i > right ? 1 : std::min(result.odd[left + right - i], right\
    \ - i + 1);\n        while (\n            0 <= i - radius &&\n            i +\
    \ radius < n &&\n            sequence[i - radius] == sequence[i + radius]\n  \
    \      ) {\n            radius++;\n        }\n        result.odd[i] = radius;\n\
    \        if (right < i + radius - 1) {\n            left = i - radius + 1;\n \
    \           right = i + radius - 1;\n        }\n    }\n\n    left = 0;\n    right\
    \ = -1;\n    for (int i = 0; i < n; i++) {\n        int radius = i > right ? 0\
    \ : std::min(result.even[left + right - i + 1], right - i + 1);\n        while\
    \ (\n            0 <= i - radius - 1 &&\n            i + radius < n &&\n     \
    \       sequence[i - radius - 1] == sequence[i + radius]\n        ) {\n      \
    \      radius++;\n        }\n        result.even[i] = radius;\n        if (right\
    \ < i + radius - 1) {\n            left = i - radius;\n            right = i +\
    \ radius - 1;\n        }\n    }\n    return result;\n}\n\n}  // namespace string\n\
    }  // namespace m1une\n\n\n#line 1 \"string/range_longest_palindrome.hpp\"\n\n\
    \n\n#line 5 \"string/range_longest_palindrome.hpp\"\n#include <array>\n#include\
    \ <bit>\n#line 8 \"string/range_longest_palindrome.hpp\"\n#include <limits>\n\
    #include <utility>\n#line 11 \"string/range_longest_palindrome.hpp\"\n\n#line\
    \ 1 \"ds/range_query/linear_rmq.hpp\"\n\n\n\n#line 9 \"ds/range_query/linear_rmq.hpp\"\
    \n\nnamespace m1une::ds {\n\ntemplate <class T>\nclass LinearRMQ {\n    std::vector<T>\
    \ _values;\n    std::vector<unsigned> _mask;\n    std::vector<std::vector<int>>\
    \ _table;\n    int _width = 1;\n\n    // Candidates are passed in interval order.\
    \ Keep the first on ties.\n    int better(int a, int b) const {\n        return\
    \ _values[b] < _values[a] ? b : a;\n    }\n\n    // The stack at r contains exactly\
    \ the suffix minima of its block up to r.\n    int within(int base, int l, int\
    \ r) const {\n        return base + std::countr_zero(_mask[r] & (~0u << (l - base)));\n\
    \    }\n\n   public:\n    LinearRMQ() = default;\n\n    explicit LinearRMQ(std::vector<T>\
    \ values) : _values(std::move(values)) {\n        assert(_values.size() <= std::numeric_limits<int>::max());\n\
    \        if (empty()) return;\n        const int n = size();\n        _width =\
    \ std::bit_width(unsigned(n));\n        _mask.resize(n);\n        const int blocks\
    \ = (n - 1) / _width + 1;\n        const int levels = std::bit_width(unsigned(blocks));\n\
    \        _table.reserve(levels);\n        auto& minima = _table.emplace_back();\n\
    \        minima.reserve(blocks);\n        for (int base = 0; base < n; ) {\n \
    \           unsigned stack = 0;\n            int i = base;\n            for (;\
    \ i < n && i - base < _width; ++i) {\n                while (stack) {\n      \
    \              const int top = int(std::bit_width(stack)) - 1;\n             \
    \       if (!(_values[i] < _values[base + top])) break;\n                    stack\
    \ ^= 1u << top;\n                }\n                stack |= 1u << (i - base);\n\
    \                _mask[i] = stack;\n            }\n            minima.push_back(base\
    \ + std::countr_zero(stack));\n            base = i;\n        }\n        // A\
    \ sparse table over O(n / log n) block minima takes O(n) words.\n        for (int\
    \ k = 1; k < levels; ++k) {\n            const int half = 1 << (k - 1);\n    \
    \        const int count = blocks - (1 << k) + 1;\n            const auto& prev\
    \ = _table[k - 1];\n            auto& row = _table.emplace_back();\n         \
    \   row.reserve(count);\n            for (int i = 0; i < count; ++i) {\n     \
    \           row.push_back(better(prev[i], prev[i + half]));\n            }\n \
    \       }\n    }\n\n    int size() const { return int(_values.size()); }\n   \
    \ bool empty() const { return _values.empty(); }\n\n    const std::vector<T>&\
    \ values() const { return _values; }\n\n    int argmin(int l, int r) const {\n\
    \        assert(0 <= l && l < r && r <= size());\n        const int a = l / _width,\
    \ b = (r - 1) / _width;\n        if (a == b) return within(a * _width, l, r -\
    \ 1);\n        int best = within(a * _width, l, (a + 1) * _width - 1);\n     \
    \   if (a + 1 < b) {\n            const int k = int(std::bit_width(unsigned(b\
    \ - a - 1))) - 1;\n            const auto& row = _table[k];\n            best\
    \ = better(best, better(row[a + 1], row[b - (1 << k)]));\n        }\n        return\
    \ better(best, within(b * _width, b * _width, r - 1));\n    }\n\n    T prod(int\
    \ l, int r) const { return _values[argmin(l, r)]; }\n};\n\n}  // namespace m1une::ds\n\
    \n\n#line 14 \"string/range_longest_palindrome.hpp\"\n\nnamespace m1une::string\
    \ {\n\nclass RangeLongestPalindrome {\n    // Palindromic suffix lengths, grouped\
    \ by equal differences. A group\n    // represents length, length-step, ... down\
    \ to base. At base we\n    // continue in the series at next, possibly partway\
    \ through it.\n    struct Series {\n        int length = 0, step = 0, base = 0,\
    \ next = 0, table = 0;\n    };\n\n    class Suffixes {\n        // The step is\
    \ the least period p. A border of length >= 2p\n        // still has least period\
    \ p, so changing step cuts the length\n        // below 2/3 of the old one. Share\
    \ a directory within a bucket.\n        static constexpr int digits = (std::numeric_limits<int>::digits\
    \ - 1) / 5;\n        using Directory = std::array<int, digits>;\n        std::vector<Series>\
    \ groups;\n        std::vector<Directory> jumps;\n\n        static int bucket(int\
    \ length) {\n            return length ? (int(std::bit_width(unsigned(length)))\
    \ - 1) / 5 : 0;\n        }\n\n        void set(int id, int length, int step, int\
    \ base, int next) {\n            int table = groups[next].table;\n           \
    \ int high = bucket(base), low = bucket(groups[next].base);\n            if (high\
    \ > low) {\n                Directory row = jumps[table];\n                //\
    \ Slot j skips all bases at or above 32^(j+1).\n                for (int j = low;\
    \ j < high; ++j) row[j] = next;\n                table = int(jumps.size());\n\
    \                jumps.push_back(row);\n            }\n            groups[id]\
    \ = {length, step, base, next, table};\n        }\n\n        // Find the first\
    \ base below limit. Skip all higher buckets\n        // at once, leaving only\
    \ a bounded number of groups.\n        int locate(int id, int limit) const {\n\
    \            int b = bucket(limit);\n            if (b < digits) {\n         \
    \       int jump = jumps[groups[id].table][b];\n                if (jump) id =\
    \ jump;\n            }\n            while (groups[id].base >= limit) id = groups[id].next;\n\
    \            return id;\n        }\n\n       public:\n        Suffixes(const std::vector<int>&\
    \ lengths, bool reverse)\n            : groups(lengths.size() / 2 + 1), jumps(1)\
    \ {\n            int n = int(lengths.size() / 2);\n            // Centers are\
    \ doubled. Once a center expires it can never\n            // end a palindrome\
    \ again, so both cursors only move right.\n            int first = 1, second =\
    \ 2;\n            for (int r = 1; r <= n; ++r) {\n                auto expired\
    \ = [&](int c) {\n                    return -lengths[reverse ? 2 * n - c : c]\
    \ < 2 * r - c;\n                };\n                while (expired(first)) ++first;\n\
    \                second = std::max(second, first + 1);\n                while\
    \ (second < 2 * r && expired(second)) ++second;\n                int length =\
    \ 2 * r - first, shorter = 2 * r - second;\n                int step = length\
    \ - shorter;\n                // The second suffix is also a prefix of the longest.\n\
    \                // Reuse its already indexed occurrence ending at r-step.\n \
    \               int id = shorter ? locate(r - step, shorter) : 0;\n          \
    \      const Series& s = groups[id];\n                if (step == s.step) {\n\
    \                    set(r, length, step, s.base, s.next);\n                }\
    \ else {\n                    set(r, length, step, shorter, id);\n           \
    \     }\n            }\n        }\n\n        int longest(int r, int limit) const\
    \ {\n            if (groups[r].length <= limit) return groups[r].length;\n   \
    \         const Series& s = groups[locate(r, limit)];\n            return s.base\
    \ + (limit - s.base) / s.step * s.step;\n        }\n    };\n\n    // At doubled\
    \ center c = left + right, store the negative maximum\n    // length. The leftmost\
    \ minimum gives the tie-breaking rule for free.\n    ds::LinearRMQ<int> centers;\n\
    \    Suffixes suffix, prefix;\n\n    static std::vector<int> lengths(ManacherResult\
    \ radii) {\n        int n = radii.size();\n        assert(n <= std::numeric_limits<int>::max()\
    \ / 2 && int(radii.even.size()) == n);\n        std::vector<int> result(2 * n);\n\
    \        for (int i = 0; i < n; ++i) {\n            result[2 * i] = -2 * radii.even[i];\n\
    \            result[2 * i + 1] = 1 - 2 * radii.odd[i];\n        }\n        return\
    \ result;\n    }\n\n   public:\n    template <class Sequence>\n    explicit RangeLongestPalindrome(const\
    \ Sequence& text)\n        : RangeLongestPalindrome(manacher(text)) {}\n\n   \
    \ explicit RangeLongestPalindrome(ManacherResult radii)\n        : centers(lengths(std::move(radii))),\n\
    \          suffix(centers.values(), false),\n          prefix(centers.values(),\
    \ true) {}\n\n    int size() const { return centers.size() / 2; }\n\n    bool\
    \ is_palindrome(int l, int r) const {\n        assert(0 <= l && l <= r && r <=\
    \ size());\n        return l == r || -centers.values()[l + r] >= r - l;\n    }\n\
    \n    std::pair<int, int> longest(int l, int r) const {\n        assert(0 <= l\
    \ && l <= r && r <= size());\n        if (is_palindrome(l, r)) return {l, r};\n\
    \        int a = prefix.longest(size() - l, r - l), b = suffix.longest(r, r -\
    \ l);\n        // Between these two centers every maximal palindrome fits.\n \
    \       // Extending past either boundary would give a longer prefix/suffix.\n\
    \        int left = 2 * l + a, right = 2 * r - b;\n        if (left + 1 < right)\
    \ {\n            int c = centers.argmin(left + 1, right);\n            int len\
    \ = -centers.values()[c];\n            if (len > a && len >= b) return {(c - len)\
    \ / 2, (c + len) / 2};\n        }\n        return a >= b ? std::pair(l, l + a)\
    \ : std::pair(r - b, r);\n    }\n};\n\n}  // namespace m1une::string\n\n\n#line\
    \ 1 \"utilities/fast_io.hpp\"\n\n\n\n#line 6 \"utilities/fast_io.hpp\"\n#include\
    \ <cerrno>\n#include <charconv>\n#line 9 \"utilities/fast_io.hpp\"\n#include <cstdio>\n\
    #include <cstdlib>\n#include <cstdint>\n#include <cstring>\n#include <iterator>\n\
    #line 15 \"utilities/fast_io.hpp\"\n#include <sys/stat.h>\n#line 18 \"utilities/fast_io.hpp\"\
    \n#include <unistd.h>\n#line 20 \"utilities/fast_io.hpp\"\n\nnamespace m1une {\n\
    namespace utilities {\n\nstruct FastOutput;\n\nnamespace internal {\n\n// Shared\
    \ with the convenience helpers in template.hpp.\ninline FastOutput* standard_output_instance\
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
    \ m1une\n\n\n#line 6 \"verify/string/manacher.test.cpp\"\n\n#include <random>\n\
    #line 9 \"verify/string/manacher.test.cpp\"\n\nvoid test_range() {\n    std::mt19937\
    \ rng(2241);\n    // Repeated palindromic prefixes cross several series and digit\
    \ boundaries.\n    std::string text = \"a\";\n    for (int k = 0; k < 10; ++k)\
    \ text = text + char('b' + k) + text;\n    auto radii = m1une::string::manacher(text);\n\
    \    const m1une::string::RangeLongestPalindrome index(radii);\n    for (int t\
    \ = 0; t < 500; ++t) {\n        int l = int(rng() % text.size()), r = int(rng()\
    \ % text.size()) + 1;\n        if (l > r) std::swap(l, r);\n        int left =\
    \ l, best = 0;\n        for (int c = 2 * l + 1; c < 2 * r; ++c) {\n          \
    \  int len = c % 2 ? 2 * radii.odd[c / 2] - 1 : 2 * radii.even[c / 2];\n     \
    \       len = std::min({len, c - 2 * l, 2 * r - c});\n            if (len > best)\
    \ best = len, left = (c - len) / 2;\n        }\n        assert(index.longest(l,\
    \ r) == std::pair(left, left + best));\n    }\n    for (int t = 0; t < 250; ++t)\
    \ {\n        int n = t % 22;\n        std::vector<int> a(n);\n        for (int&\
    \ x : a) x = rng() % (1 + t % 4);\n        m1une::string::RangeLongestPalindrome\
    \ index(a);\n        for (int l = 0; l <= n; ++l) {\n            for (int r =\
    \ l; r <= n; ++r) {\n                int left = l, length = 0;\n             \
    \   for (int i = l; i < r; ++i) {\n                    for (int j = i + length\
    \ + 1; j <= r; ++j) {\n                        bool ok = true;\n             \
    \           for (int k = 0; k < (j - i) / 2; ++k) ok &= a[i + k] == a[j - k -\
    \ 1];\n                        if (ok) left = i, length = j - i;\n           \
    \         }\n                }\n                assert(index.longest(l, r) ==\
    \ std::pair(left, left + length));\n                assert(index.is_palindrome(l,\
    \ r) == (length == r - l));\n            }\n        }\n    }\n}\n\nint main()\
    \ {\n    test_range();\n    m1une::utilities::FastInput fast_input;\n    m1une::utilities::FastOutput\
    \ fast_output;\n\n    std::string text;\n    fast_input >> text;\n    m1une::string::ManacherResult\
    \ result = m1une::string::manacher(text);\n\n#ifndef NDEBUG\n    m1une::string::RangeLongestPalindrome\
    \ index(result);\n    auto [l, r] = index.longest(0, result.size());\n    assert(r\
    \ - l == result.longest_length() && result.is_palindrome(l, r));\n#endif\n   \
    \ for (int center = 0; center < 2 * int(text.size()) - 1; center++) {\n      \
    \  if (center != 0) fast_output << ' ';\n        if (center & 1) {\n         \
    \   fast_output << 2 * result.even[(center + 1) / 2];\n        } else {\n    \
    \        fast_output << 2 * result.odd[center / 2] - 1;\n        }\n    }\n  \
    \  fast_output << '\\n';\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/enumerate_palindromes\"\
    \n\n#include \"../../string/manacher.hpp\"\n#include \"../../string/range_longest_palindrome.hpp\"\
    \n#include \"../../utilities/fast_io.hpp\"\n\n#include <random>\n#include <string>\n\
    \nvoid test_range() {\n    std::mt19937 rng(2241);\n    // Repeated palindromic\
    \ prefixes cross several series and digit boundaries.\n    std::string text =\
    \ \"a\";\n    for (int k = 0; k < 10; ++k) text = text + char('b' + k) + text;\n\
    \    auto radii = m1une::string::manacher(text);\n    const m1une::string::RangeLongestPalindrome\
    \ index(radii);\n    for (int t = 0; t < 500; ++t) {\n        int l = int(rng()\
    \ % text.size()), r = int(rng() % text.size()) + 1;\n        if (l > r) std::swap(l,\
    \ r);\n        int left = l, best = 0;\n        for (int c = 2 * l + 1; c < 2\
    \ * r; ++c) {\n            int len = c % 2 ? 2 * radii.odd[c / 2] - 1 : 2 * radii.even[c\
    \ / 2];\n            len = std::min({len, c - 2 * l, 2 * r - c});\n          \
    \  if (len > best) best = len, left = (c - len) / 2;\n        }\n        assert(index.longest(l,\
    \ r) == std::pair(left, left + best));\n    }\n    for (int t = 0; t < 250; ++t)\
    \ {\n        int n = t % 22;\n        std::vector<int> a(n);\n        for (int&\
    \ x : a) x = rng() % (1 + t % 4);\n        m1une::string::RangeLongestPalindrome\
    \ index(a);\n        for (int l = 0; l <= n; ++l) {\n            for (int r =\
    \ l; r <= n; ++r) {\n                int left = l, length = 0;\n             \
    \   for (int i = l; i < r; ++i) {\n                    for (int j = i + length\
    \ + 1; j <= r; ++j) {\n                        bool ok = true;\n             \
    \           for (int k = 0; k < (j - i) / 2; ++k) ok &= a[i + k] == a[j - k -\
    \ 1];\n                        if (ok) left = i, length = j - i;\n           \
    \         }\n                }\n                assert(index.longest(l, r) ==\
    \ std::pair(left, left + length));\n                assert(index.is_palindrome(l,\
    \ r) == (length == r - l));\n            }\n        }\n    }\n}\n\nint main()\
    \ {\n    test_range();\n    m1une::utilities::FastInput fast_input;\n    m1une::utilities::FastOutput\
    \ fast_output;\n\n    std::string text;\n    fast_input >> text;\n    m1une::string::ManacherResult\
    \ result = m1une::string::manacher(text);\n\n#ifndef NDEBUG\n    m1une::string::RangeLongestPalindrome\
    \ index(result);\n    auto [l, r] = index.longest(0, result.size());\n    assert(r\
    \ - l == result.longest_length() && result.is_palindrome(l, r));\n#endif\n   \
    \ for (int center = 0; center < 2 * int(text.size()) - 1; center++) {\n      \
    \  if (center != 0) fast_output << ' ';\n        if (center & 1) {\n         \
    \   fast_output << 2 * result.even[(center + 1) / 2];\n        } else {\n    \
    \        fast_output << 2 * result.odd[center / 2] - 1;\n        }\n    }\n  \
    \  fast_output << '\\n';\n}\n"
  dependsOn:
  - string/manacher.hpp
  - string/detail/symbols.hpp
  - string/range_longest_palindrome.hpp
  - ds/range_query/linear_rmq.hpp
  - string/manacher.hpp
  - utilities/fast_io.hpp
  isVerificationFile: true
  path: verify/string/manacher.test.cpp
  requiredBy: []
  timestamp: '2026-12-25 01:10:31+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/string/manacher.test.cpp
layout: document
redirect_from:
- /verify/verify/string/manacher.test.cpp
- /verify/verify/string/manacher.test.cpp.html
title: verify/string/manacher.test.cpp
---
