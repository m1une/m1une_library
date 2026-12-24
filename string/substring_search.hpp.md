---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: ds/detail/wavelet_matrix_bit_vector.hpp
    title: ds/detail/wavelet_matrix_bit_vector.hpp
  - icon: ':heavy_check_mark:'
    path: ds/range_query/linear_rmq.hpp
    title: Linear RMQ
  - icon: ':heavy_check_mark:'
    path: ds/wavelet_matrix/wavelet_matrix.hpp
    title: Wavelet Matrix
  - icon: ':heavy_check_mark:'
    path: string/detail/symbols.hpp
    title: string/detail/symbols.hpp
  - icon: ':heavy_check_mark:'
    path: string/longest_common_extension.hpp
    title: Longest Common Extension
  - icon: ':heavy_check_mark:'
    path: string/suffix_array.hpp
    title: Suffix Array and LCP Array
  _extendedRequiredBy:
  - icon: ':heavy_check_mark:'
    path: string/all.hpp
    title: String Algorithms Bundle
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/string/string_algorithms.test.cpp
    title: verify/string/string_algorithms.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/string/substring_search.test.cpp
    title: verify/string/substring_search.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 1 \"string/substring_search.hpp\"\n\n\n\n#include <cassert>\n\
    #include <string>\n#include <utility>\n\n#line 1 \"ds/wavelet_matrix/wavelet_matrix.hpp\"\
    \n\n\n\n#include <algorithm>\n#include <bit>\n#line 7 \"ds/wavelet_matrix/wavelet_matrix.hpp\"\
    \n#include <concepts>\n#include <cstdint>\n#include <limits>\n#include <optional>\n\
    #include <type_traits>\n#line 13 \"ds/wavelet_matrix/wavelet_matrix.hpp\"\n#include\
    \ <vector>\n\n#line 1 \"ds/detail/wavelet_matrix_bit_vector.hpp\"\n\n\n\n#line\
    \ 5 \"ds/detail/wavelet_matrix_bit_vector.hpp\"\n#include <cstddef>\n#line 8 \"\
    ds/detail/wavelet_matrix_bit_vector.hpp\"\n\n#if defined(__AVX2__) || defined(__BMI2__)\n\
    #include <immintrin.h>\n#endif\n\nnamespace m1une {\nnamespace ds {\nnamespace\
    \ detail {\n\nstruct WaveletMatrixBitVector {\n    std::vector<std::uint64_t>\
    \ bits;\n    std::vector<int> prefix;\n\n    WaveletMatrixBitVector() = default;\n\
    \n    explicit WaveletMatrixBitVector(int n)\n        : bits(((std::size_t(n)\
    \ + 63) >> 6) + 1, 0),\n          prefix(bits.size(), 0) {}\n\n    // Pack one\
    \ bit from each of at most 64 keys, lowest index first.\n    template <class Word>\n\
    \    static std::uint64_t extract_bits(\n        const Word* values,\n       \
    \ int count,\n        int shift\n    ) {\n        std::uint64_t result = 0;\n\
    \        int i = 0;\n#if defined(__AVX2__)\n        if constexpr (sizeof(Word)\
    \ == 8) {\n            __m128i left = _mm_cvtsi32_si128(63 - shift);\n       \
    \     for (; i + 4 <= count; i += 4) {\n                __m256i data = _mm256_loadu_si256(\n\
    \                    reinterpret_cast<const __m256i*>(values + i)\n          \
    \      );\n                data = _mm256_sll_epi64(data, left);\n            \
    \    int mask = _mm256_movemask_pd(_mm256_castsi256_pd(data));\n             \
    \   result |= std::uint64_t(mask) << i;\n            }\n        } else if constexpr\
    \ (sizeof(Word) == 4) {\n            __m128i left = _mm_cvtsi32_si128(31 - shift);\n\
    \            for (; i + 8 <= count; i += 8) {\n                __m256i data =\
    \ _mm256_loadu_si256(\n                    reinterpret_cast<const __m256i*>(values\
    \ + i)\n                );\n                data = _mm256_sll_epi32(data, left);\n\
    \                int mask = _mm256_movemask_ps(_mm256_castsi256_ps(data));\n \
    \               result |= std::uint64_t(mask) << i;\n            }\n        }\n\
    #endif\n        for (; i < count; i++) {\n            result |= std::uint64_t((values[i]\
    \ >> shift) & Word(1))\n                      << i;\n        }\n        return\
    \ result;\n    }\n\n    void build() {\n        for (std::size_t i = 0; i + 1\
    \ < bits.size(); i++) {\n            prefix[i + 1] = prefix[i] + std::popcount(bits[i]);\n\
    \        }\n    }\n\n    bool get(int p) const {\n        return (bits[std::size_t(p)\
    \ >> 6] >> (p & 63)) & 1;\n    }\n\n    int rank1(int r) const {\n        std::size_t\
    \ word = std::size_t(r) >> 6;\n        int offset = r & 63;\n        int result\
    \ = prefix[word];\n#if defined(__BMI2__)\n        result += std::popcount(\n \
    \           _bzhi_u64(bits[word], static_cast<unsigned int>(offset))\n       \
    \ );\n#else\n        if (offset != 0) {\n            result += std::popcount(\n\
    \                bits[word] & ((std::uint64_t(1) << offset) - 1)\n           \
    \ );\n        }\n#endif\n        return result;\n    }\n};\n\n}  // namespace\
    \ detail\n}  // namespace ds\n}  // namespace m1une\n\n\n#line 16 \"ds/wavelet_matrix/wavelet_matrix.hpp\"\
    \n\nnamespace m1une {\nnamespace ds {\n\n// A static wavelet matrix for integral\
    \ values.\ntemplate <std::integral T>\nrequires(!std::same_as<std::remove_cv_t<T>,\
    \ bool>)\nstruct WaveletMatrix {\n    using value_type = T;\n    using unsigned_type\
    \ = std::make_unsigned_t<T>;\n\n   private:\n    static constexpr int value_bit_width\
    \ =\n        std::numeric_limits<unsigned_type>::digits;\n    static constexpr\
    \ unsigned_type sign_mask = [] {\n        if constexpr (std::signed_integral<T>)\
    \ {\n            return unsigned_type(1) << (value_bit_width - 1);\n        }\
    \ else {\n            return unsigned_type(0);\n        }\n    }();\n\n    using\
    \ BitVector = detail::WaveletMatrixBitVector;\n\n    int _n;\n    int _log;\n\
    \    unsigned_type _base;\n    unsigned_type _min_key;\n    unsigned_type _max_key;\n\
    \    std::vector<BitVector> _matrix;\n    std::vector<int> _zero_count;\n\n  \
    \  static unsigned_type encode(T value) {\n        unsigned_type bits;\n     \
    \   if constexpr (std::signed_integral<T>) {\n            bits = std::bit_cast<unsigned_type>(value);\n\
    \        } else {\n            bits = value;\n        }\n        return bits ^\
    \ sign_mask;\n    }\n\n    static T decode(unsigned_type key) {\n        unsigned_type\
    \ bits = key ^ sign_mask;\n        if constexpr (std::signed_integral<T>) {\n\
    \            return std::bit_cast<T>(bits);\n        } else {\n            return\
    \ bits;\n        }\n    }\n\n    bool bit(unsigned_type value, int level) const\
    \ {\n        return (value >> (_log - 1 - level)) & unsigned_type(1);\n    }\n\
    \n    int count_less_encoded(int l, int r, unsigned_type upper) const {\n    \
    \    if (_n == 0 || upper <= _min_key) return 0;\n        if (upper > _max_key)\
    \ return r - l;\n        upper -= _base;\n\n        int result = 0;\n        for\
    \ (int level = 0; level < _log; level++) {\n            int l1 = _matrix[level].rank1(l);\n\
    \            int r1 = _matrix[level].rank1(r);\n            if (bit(upper, level))\
    \ {\n                result += (r - l) - (r1 - l1);\n                l = _zero_count[level]\
    \ + l1;\n                r = _zero_count[level] + r1;\n            } else {\n\
    \                l -= l1;\n                r -= r1;\n            }\n        }\n\
    \        return result;\n    }\n\n   public:\n    WaveletMatrix()\n        : _n(0),\n\
    \          _log(0),\n          _base(0),\n          _min_key(0),\n          _max_key(0)\
    \ {}\n\n    explicit WaveletMatrix(const std::vector<T>& values)\n        : _n(int(values.size())),\n\
    \          _log(0),\n          _base(0),\n          _min_key(0),\n          _max_key(0)\
    \ {\n        std::vector<unsigned_type> current(_n);\n        std::vector<unsigned_type>\
    \ next(_n);\n        for (int i = 0; i < _n; i++) current[i] = encode(values[i]);\n\
    \        if (_n == 0) return;\n\n        _min_key = current[0];\n        _max_key\
    \ = current[0];\n        for (unsigned_type key : current) {\n            if (key\
    \ < _min_key) _min_key = key;\n            if (_max_key < key) _max_key = key;\n\
    \        }\n        // Only rebase the input if doing so eliminates a level. Otherwise\n\
    \        // the low bits already encode offsets from a shared aligned base.\n\
    \        _log = int(std::bit_width(unsigned_type(_max_key - _min_key)));\n   \
    \     if (_log < int(std::bit_width(unsigned_type(_min_key ^ _max_key)))) {\n\
    \            _base = _min_key;\n            for (auto& key : current) key -= _base;\n\
    \        } else if (_log < value_bit_width) {\n            _base = unsigned_type((_min_key\
    \ >> _log) << _log);\n        }\n        _zero_count.assign(_log, 0);\n\n    \
    \    _matrix.reserve(_log);\n        for (int level = 0; level < _log; level++)\
    \ {\n            _matrix.emplace_back(_n);\n            BitVector& bit_vector\
    \ = _matrix.back();\n            int shift = _log - 1 - level;\n            int\
    \ zeros = 0;\n            for (int base = 0; base < _n; base += 64) {\n      \
    \          int count = std::min(64, _n - base);\n                std::uint64_t\
    \ word = BitVector::extract_bits(\n                    current.data() + base,\n\
    \                    count,\n                    shift\n                );\n \
    \               bit_vector.bits[std::size_t(base) >> 6] = word;\n            \
    \    zeros += count - std::popcount(word);\n            }\n            bit_vector.build();\n\
    \n            _zero_count[level] = zeros;\n            int zero_pos = 0;\n   \
    \         int one_pos = zeros;\n            for (int base = 0; base < _n; base\
    \ += 64) {\n                int count = std::min(64, _n - base);\n           \
    \     std::uint64_t ones = bit_vector.bits[std::size_t(base) >> 6];\n        \
    \        std::uint64_t valid = count == 64\n                                 \
    \         ? ~std::uint64_t(0)\n                                          : (std::uint64_t(1)\
    \ << count) - 1;\n                std::uint64_t zeroes = (~ones) & valid;\n  \
    \              while (zeroes != 0) {\n                    int offset = std::countr_zero(zeroes);\n\
    \                    next[zero_pos++] = current[base + offset];\n            \
    \        zeroes &= zeroes - 1;\n                }\n                while (ones\
    \ != 0) {\n                    int offset = std::countr_zero(ones);\n        \
    \            next[one_pos++] = current[base + offset];\n                    ones\
    \ &= ones - 1;\n                }\n            }\n            current.swap(next);\n\
    \        }\n    }\n\n    int size() const {\n        return _n;\n    }\n\n   \
    \ bool empty() const {\n        return _n == 0;\n    }\n\n    T access(int p)\
    \ const {\n        assert(0 <= p && p < _n);\n        unsigned_type key = 0;\n\
    \        for (int level = 0; level < _log; level++) {\n            int ones_before\
    \ = _matrix[level].rank1(p);\n            bool one = _matrix[level].get(p);\n\
    \            if (one) {\n                key |= unsigned_type(1) << (_log - 1\
    \ - level);\n                p = _zero_count[level] + ones_before;\n         \
    \   } else {\n                p -= ones_before;\n            }\n        }\n  \
    \      return decode(unsigned_type(key + _base));\n    }\n\n    T operator[](int\
    \ p) const {\n        return access(p);\n    }\n\n    int rank(T value, int r)\
    \ const {\n        assert(0 <= r && r <= _n);\n        return rank(value, 0, r);\n\
    \    }\n\n    int rank(T value, int l, int r) const {\n        assert(0 <= l &&\
    \ l <= r && r <= _n);\n        unsigned_type key = encode(value);\n        if\
    \ (_n == 0 || key < _min_key || _max_key < key) return 0;\n        key -= _base;\n\
    \        for (int level = 0; level < _log; level++) {\n            int l1 = _matrix[level].rank1(l);\n\
    \            int r1 = _matrix[level].rank1(r);\n            if (bit(key, level))\
    \ {\n                l = _zero_count[level] + l1;\n                r = _zero_count[level]\
    \ + r1;\n            } else {\n                l -= l1;\n                r -=\
    \ r1;\n            }\n        }\n        return r - l;\n    }\n\n    T kth_smallest(int\
    \ l, int r, int k) const {\n        assert(0 <= l && l <= r && r <= _n);\n   \
    \     assert(0 <= k && k < r - l);\n        unsigned_type key = 0;\n        for\
    \ (int level = 0; level < _log; level++) {\n            int l1 = _matrix[level].rank1(l);\n\
    \            int r1 = _matrix[level].rank1(r);\n            int l0 = l - l1;\n\
    \            int r0 = r - r1;\n            int zeros = r0 - l0;\n            if\
    \ (k < zeros) {\n                l = l0;\n                r = r0;\n          \
    \  } else {\n                k -= zeros;\n                key |= unsigned_type(1)\
    \ << (_log - 1 - level);\n                l = _zero_count[level] + l1;\n     \
    \           r = _zero_count[level] + r1;\n            }\n        }\n        return\
    \ decode(unsigned_type(key + _base));\n    }\n\n    T kth_largest(int l, int r,\
    \ int k) const {\n        assert(0 <= l && l <= r && r <= _n);\n        assert(0\
    \ <= k && k < r - l);\n        return kth_smallest(l, r, r - l - 1 - k);\n   \
    \ }\n\n    int range_freq(int l, int r, T upper) const {\n        assert(0 <=\
    \ l && l <= r && r <= _n);\n        return count_less_encoded(l, r, encode(upper));\n\
    \    }\n\n    int range_freq(int l, int r, T lower, T upper) const {\n       \
    \ assert(0 <= l && l <= r && r <= _n);\n        if (upper <= lower) return 0;\n\
    \        return range_freq(l, r, upper) - range_freq(l, r, lower);\n    }\n\n\
    \    std::optional<T> prev_value(int l, int r, T upper) const {\n        assert(0\
    \ <= l && l <= r && r <= _n);\n        int count = range_freq(l, r, upper);\n\
    \        if (count == 0) return std::nullopt;\n        return kth_smallest(l,\
    \ r, count - 1);\n    }\n\n    std::optional<T> next_value(int l, int r, T lower)\
    \ const {\n        assert(0 <= l && l <= r && r <= _n);\n        int count = range_freq(l,\
    \ r, lower);\n        if (count == r - l) return std::nullopt;\n        return\
    \ kth_smallest(l, r, count);\n    }\n};\n\n}  // namespace ds\n}  // namespace\
    \ m1une\n\n\n#line 1 \"string/longest_common_extension.hpp\"\n\n\n\n#line 10 \"\
    string/longest_common_extension.hpp\"\n\n#line 1 \"ds/range_query/linear_rmq.hpp\"\
    \n\n\n\n#line 9 \"ds/range_query/linear_rmq.hpp\"\n\nnamespace m1une::ds {\n\n\
    template <class T>\nclass LinearRMQ {\n    std::vector<T> _values;\n    std::vector<unsigned>\
    \ _mask;\n    std::vector<std::vector<int>> _table;\n    int _width = 1;\n\n \
    \   // Candidates are passed in interval order. Keep the first on ties.\n    int\
    \ better(int a, int b) const {\n        return _values[b] < _values[a] ? b : a;\n\
    \    }\n\n    // The stack at r contains exactly the suffix minima of its block\
    \ up to r.\n    int within(int base, int l, int r) const {\n        return base\
    \ + std::countr_zero(_mask[r] & (~0u << (l - base)));\n    }\n\n   public:\n \
    \   LinearRMQ() = default;\n\n    explicit LinearRMQ(std::vector<T> values) :\
    \ _values(std::move(values)) {\n        assert(_values.size() <= std::numeric_limits<int>::max());\n\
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
    \n\n#line 1 \"string/suffix_array.hpp\"\n\n\n\n#line 7 \"string/suffix_array.hpp\"\
    \n#include <numeric>\n#line 9 \"string/suffix_array.hpp\"\n#include <string_view>\n\
    #line 13 \"string/suffix_array.hpp\"\n\n#line 1 \"string/detail/symbols.hpp\"\n\
    \n\n\n#line 8 \"string/detail/symbols.hpp\"\n\nnamespace m1une::string::detail\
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
    \n\n#line 15 \"string/suffix_array.hpp\"\n\nnamespace m1une {\nnamespace string\
    \ {\nnamespace detail {\n\n// Input ends in a unique 0. All other symbols lie\
    \ in [1, alphabet).\ninline std::vector<int> induced_suffix_array(const std::vector<int>&\
    \ s, int alphabet) {\n    assert(s.size() <= std::numeric_limits<int>::max());\n\
    \    const int n = int(s.size());\n    std::vector<int> sa(n);\n    if (n <= 40)\
    \ {\n        std::iota(sa.begin(), sa.end(), 0);\n        if (n <= 10) {\n   \
    \         std::sort(sa.begin(), sa.end(), [&](int a, int b) {\n              \
    \  if (a == b) return false;\n                while (s[a] == s[b]) ++a, ++b;\n\
    \                return s[a] < s[b];\n            });\n            return sa;\n\
    \        }\n        std::vector<int> rank = s, next(n);\n        for (int width\
    \ = 1; width < n; width *= 2) {\n            auto key = [&](int i) {\n       \
    \         return std::pair(rank[i], i + width < n ? rank[i + width] : -1);\n \
    \           };\n            std::sort(sa.begin(), sa.end(), [&](int a, int b)\
    \ { return key(a) < key(b); });\n            next[sa[0]] = 0;\n            for\
    \ (int i = 1; i < n; ++i) {\n                next[sa[i]] = next[sa[i - 1]] + (key(sa[i])\
    \ != key(sa[i - 1]));\n            }\n            rank.swap(next);\n         \
    \   if (rank[sa.back()] == n - 1) break;\n        }\n        return sa;\n    }\n\
    \n    std::vector<unsigned char> small(n);\n    small.back() = 1;\n    for (int\
    \ i = n - 2; i >= 0; --i) {\n        small[i] = s[i] == s[i + 1] ? small[i + 1]\
    \ : s[i] < s[i + 1];\n    }\n    auto is_lms = [&](int i) { return i > 0 && small[i]\
    \ && !small[i - 1]; };\n    std::vector<int> lms;\n    lms.reserve(n / 2);\n \
    \   for (int i = 1; i < n; ++i) {\n        if (is_lms(i)) lms.push_back(i);\n\
    \    }\n    std::vector<int> end(alphabet), cursor(alphabet);\n    for (int c\
    \ : s) ++end[c];\n    std::partial_sum(end.begin(), end.end(), end.begin());\n\
    \    auto induce = [&](const std::vector<int>& seeds) {\n        std::fill(sa.begin(),\
    \ sa.end(), -1);\n        cursor = end;\n        for (auto it = seeds.rbegin();\
    \ it != seeds.rend(); ++it) {\n            sa[--cursor[s[*it]]] = *it;\n     \
    \   }\n        // Induce L predecessors at bucket heads and S predecessors at\
    \ tails.\n        cursor[0] = 0;\n        std::copy(end.begin(), end.end() - 1,\
    \ cursor.begin() + 1);\n        for (int i = 0; i < n; ++i) {\n            int\
    \ j = sa[i] - 1;\n            if (j >= 0 && !small[j]) sa[cursor[s[j]]++] = j;\n\
    \        }\n        cursor = end;\n        for (int i = n - 1; i >= 0; --i) {\n\
    \            int j = sa[i] - 1;\n            if (j >= 0 && small[j]) sa[--cursor[s[j]]]\
    \ = j;\n        }\n    };\n    induce(lms);\n\n    // Each LMS substring includes\
    \ the next LMS position. Adjacent comparisons\n    // scan each substring at most\
    \ twice. LMS positions are never adjacent.\n    const int m = int(lms.size());\n\
    \    std::vector<int> sorted;\n    sorted.reserve(m);\n    for (int i : sa) {\n\
    \        if (is_lms(i)) sorted.push_back(i);\n    }\n    auto equal = [&](int\
    \ a, int b) {\n        for (int k = 0; ; ++k) {\n            if (s[a + k] != s[b\
    \ + k] || small[a + k] != small[b + k]) return false;\n            if (k && (is_lms(a\
    \ + k) || is_lms(b + k))) return is_lms(a + k) && is_lms(b + k);\n        }\n\
    \    };\n    std::vector<int> name(n / 2);\n    int classes = 1;\n    for (int\
    \ i = 0; i < m; ++i) {\n        if (i && !equal(sorted[i - 1], sorted[i])) ++classes;\n\
    \        name[(sorted[i] - 1) / 2] = classes - 1;\n    }\n    if (classes < m)\
    \ {\n        std::vector<int> reduced(m);\n        for (int i = 0; i < m; ++i)\
    \ reduced[i] = name[(lms[i] - 1) / 2];\n        auto order = induced_suffix_array(reduced,\
    \ classes);\n        for (int i = 0; i < m; ++i) sorted[i] = lms[order[i]];\n\
    \    }\n    induce(sorted);\n    return sa;\n}\n\ninline std::vector<int> suffixes_without_sentinel(const\
    \ std::vector<int>& keys, int alphabet) {\n    auto sa = induced_suffix_array(keys,\
    \ alphabet);\n    sa.erase(sa.begin());\n    return sa;\n}\n\n}  // namespace\
    \ detail\n\n// Dense integer alphabet [0, upper], with no coordinate compression.\n\
    inline std::vector<int> suffix_array(const std::vector<int>& sequence, int upper)\
    \ {\n    assert(0 <= upper && upper <= std::numeric_limits<int>::max() - 2);\n\
    \    std::vector<int> keys(sequence.size() + 1);\n    for (std::size_t i = 0;\
    \ i < sequence.size(); ++i) {\n        assert(0 <= sequence[i] && sequence[i]\
    \ <= upper);\n        keys[i] = sequence[i] + 1;\n    }\n    return detail::suffixes_without_sentinel(keys,\
    \ upper + 2);\n}\n\ntemplate <class Sequence>\nstd::vector<int> suffix_array(const\
    \ Sequence& sequence) {\n    using Value = std::remove_cvref_t<decltype(sequence[0])>;\n\
    \    std::vector<Value> sorted(sequence.begin(), sequence.end());\n    std::sort(sorted.begin(),\
    \ sorted.end());\n    sorted.erase(std::unique(sorted.begin(), sorted.end()),\
    \ sorted.end());\n    std::vector<int> keys(sequence.size() + 1);\n    for (std::size_t\
    \ i = 0; i < sequence.size(); ++i) {\n        auto it = std::lower_bound(sorted.begin(),\
    \ sorted.end(), sequence[i]);\n        keys[i] = int(it - sorted.begin()) + 1;\n\
    \    }\n    return detail::suffixes_without_sentinel(keys, int(sorted.size())\
    \ + 1);\n}\n\ninline std::vector<int> suffix_array(std::string_view text) {\n\
    \    std::vector<int> keys(text.size() + 1);\n    for (std::size_t i = 0; i <\
    \ text.size(); ++i) keys[i] = static_cast<unsigned char>(text[i]) + 1;\n    return\
    \ detail::suffixes_without_sentinel(keys, 257);\n}\n\ninline std::vector<int>\
    \ suffix_array(const std::string& text) {\n    return suffix_array(std::string_view(text));\n\
    }\n\ntemplate <std::size_t N>\nstd::vector<int> suffix_array(const char (&text)[N])\
    \ {\n    return suffix_array(detail::symbols(text));\n}\n\ntemplate <class Sequence>\n\
    std::vector<int> lcp_array(const Sequence& sequence, const std::vector<int>& suffixes)\
    \ {\n    int n = int(detail::symbols(sequence).size());\n    assert(int(suffixes.size())\
    \ == n);\n    if (n == 0) return {};\n\n    std::vector<int> rank(n);\n    for\
    \ (int i = 0; i < n; i++) {\n        assert(0 <= suffixes[i] && suffixes[i] <\
    \ n);\n        rank[suffixes[i]] = i;\n    }\n\n    std::vector<int> lcp(n - 1);\n\
    \    int common = 0;\n    for (int i = 0; i < n; i++) {\n        int position\
    \ = rank[i];\n        if (position == n - 1) {\n            common = 0;\n    \
    \        continue;\n        }\n        int j = suffixes[position + 1];\n     \
    \   while (\n            i + common < n &&\n            j + common < n &&\n  \
    \          sequence[i + common] == sequence[j + common]\n        ) {\n       \
    \     common++;\n        }\n        lcp[position] = common;\n        if (common\
    \ > 0) common--;\n    }\n    return lcp;\n}\n\n}  // namespace string\n}  // namespace\
    \ m1une\n\n\n#line 13 \"string/longest_common_extension.hpp\"\n\nnamespace m1une\
    \ {\nnamespace string {\n\ntemplate <class Sequence = std::string>\nstruct LongestCommonExtension\
    \ {\n   private:\n    Sequence _sequence;\n    std::vector<int> _suffix_array;\n\
    \    std::vector<int> _rank;\n    m1une::ds::LinearRMQ<int> _lcp;\n\n    void\
    \ build() {\n        int n = int(_sequence.size());\n        _suffix_array = m1une::string::suffix_array(_sequence);\n\
    \        _rank.assign(n, 0);\n        for (int i = 0; i < n; i++) {\n        \
    \    _rank[_suffix_array[i]] = i;\n        }\n\n        _lcp = m1une::ds::LinearRMQ<int>(m1une::string::lcp_array(_sequence,\
    \ _suffix_array));\n    }\n\n   public:\n    LongestCommonExtension() = default;\n\
    \n    explicit LongestCommonExtension(const Sequence& sequence) : _sequence(sequence)\
    \ {\n        build();\n    }\n\n    explicit LongestCommonExtension(Sequence&&\
    \ sequence) : _sequence(std::move(sequence)) {\n        build();\n    }\n\n  \
    \  int size() const {\n        return int(_sequence.size());\n    }\n\n    bool\
    \ empty() const {\n        return _sequence.empty();\n    }\n\n    const Sequence&\
    \ sequence() const {\n        return _sequence;\n    }\n\n    const std::vector<int>&\
    \ suffix_array() const {\n        return _suffix_array;\n    }\n\n    const std::vector<int>&\
    \ rank() const {\n        return _rank;\n    }\n\n    const std::vector<int>&\
    \ lcp_array() const {\n        return _lcp.values();\n    }\n\n    int longest_common_extension(int\
    \ i, int j) const {\n        int n = size();\n        assert(0 <= i && i <= n);\n\
    \        assert(0 <= j && j <= n);\n        if (i == j) return n - i;\n      \
    \  if (i == n || j == n) return 0;\n\n        int left = _rank[i];\n        int\
    \ right = _rank[j];\n        if (left > right) std::swap(left, right);\n     \
    \   return _lcp.prod(left, right);\n    }\n\n    int longest_common_extension(int\
    \ i, int j, int limit) const {\n        assert(0 <= limit);\n        return std::min(longest_common_extension(i,\
    \ j), limit);\n    }\n\n    int lcp(int i, int j) const {\n        return longest_common_extension(i,\
    \ j);\n    }\n\n    int operator()(int i, int j) const {\n        return longest_common_extension(i,\
    \ j);\n    }\n\n    // Suffix-array ranks whose suffix starts with pattern. Reuse\
    \ the best\n    // match so that at most |pattern| successful symbol comparisons\
    \ are made.\n    template <class Pattern>\n    std::pair<int, int> equal_range(const\
    \ Pattern& pattern) const {\n        const auto& key = detail::symbols(pattern);\n\
    \        const int m = int(key.size()), n = size();\n        if (m == 0) return\
    \ {0, n};\n        // Both equality and insertion order use the suffix array's\
    \ alphabet.\n        // Keep wider numeric patterns intact, including out-of-range\
    \ keys.\n        auto symbol = [](const auto& s, int i) -> decltype(auto) {\n\
    \            using T = std::remove_cvref_t<decltype(s[i])>;\n            if constexpr\
    \ (detail::is_byte_string<Sequence> && std::is_same_v<T, char>) {\n          \
    \      return static_cast<unsigned char>(s[i]);\n            } else {\n      \
    \          return s[i];\n            }\n        };\n        int l = 0, r = n,\
    \ best = -1, matched = 0;\n        while (l < r) {\n            const int mid\
    \ = l + (r - l) / 2;\n            const int pos = _suffix_array[mid];\n      \
    \      if (matched && lcp(pos, _suffix_array[best]) < matched) {\n           \
    \     // The suffixes differ before the best match ends. Hence the\n         \
    \       // order of these suffixes also orders mid relative to key.\n        \
    \        if (mid < best) l = mid + 1;\n                else r = mid;\n       \
    \         continue;\n            }\n            while (matched < m && matched\
    \ < n - pos &&\n                   symbol(_sequence, pos + matched) == symbol(key,\
    \ matched)) {\n                ++matched;\n            }\n            best = mid;\n\
    \            if (matched == m) {\n                // Expand to the whole LCP interval\
    \ without reading key again.\n                int hi = mid;\n                while\
    \ (l < hi) {\n                    const int k = l + (hi - l) / 2;\n          \
    \          if (lcp(pos, _suffix_array[k]) >= m) hi = k;\n                    else\
    \ l = k + 1;\n                }\n                int lo = mid + 1;\n         \
    \       while (lo < r) {\n                    const int k = lo + (r - lo) / 2;\n\
    \                    if (lcp(pos, _suffix_array[k]) >= m) lo = k + 1;\n      \
    \              else r = k;\n                }\n                return {l, r};\n\
    \            }\n            if (matched == n - pos || symbol(_sequence, pos +\
    \ matched) < symbol(key, matched)) l = mid + 1;\n            else r = mid;\n \
    \       }\n        return {l, l};\n    }\n\n    template <class Pattern>\n   \
    \ int count_occurrences(const Pattern& pattern) const {\n        if (detail::symbols(pattern).size()\
    \ == 0) return size() + 1;\n        auto [l, r] = equal_range(pattern);\n    \
    \    return r - l;\n    }\n\n    int compare_suffix(int i, int j) const {\n  \
    \      int n = size();\n        assert(0 <= i && i <= n);\n        assert(0 <=\
    \ j && j <= n);\n        if (i == j) return 0;\n        if (i == n) return -1;\n\
    \        if (j == n) return 1;\n        return _rank[i] < _rank[j] ? -1 : 1;\n\
    \    }\n\n    int compare(int l1, int r1, int l2, int r2) const {\n        int\
    \ n = size();\n        assert(0 <= l1 && l1 <= r1 && r1 <= n);\n        assert(0\
    \ <= l2 && l2 <= r2 && r2 <= n);\n        int len1 = r1 - l1;\n        int len2\
    \ = r2 - l2;\n        int common = longest_common_extension(l1, l2, std::min(len1,\
    \ len2));\n        if (common == len1 && common == len2) return 0;\n        if\
    \ (common == len1) return -1;\n        if (common == len2) return 1;\n       \
    \ // A mismatch inside both ranges has the same order as the full suffixes.\n\
    \        return _rank[l1] < _rank[l2] ? -1 : 1;\n    }\n};\n\n}  // namespace\
    \ string\n}  // namespace m1une\n\n\n#line 10 \"string/substring_search.hpp\"\n\
    \nnamespace m1une::string {\n\n// Index the suffix starts by rank for occurrences\
    \ fully contained in [l, r).\ntemplate <class Sequence = std::string>\nclass SubstringSearch\
    \ {\n    LongestCommonExtension<Sequence> _lce;\n    m1une::ds::WaveletMatrix<int>\
    \ _starts;\n\n   public:\n    explicit SubstringSearch(Sequence sequence)\n  \
    \      : _lce(std::move(sequence)), _starts(_lce.suffix_array()) {}\n\n    int\
    \ size() const { return _lce.size(); }\n    const LongestCommonExtension<Sequence>&\
    \ lce() const { return _lce; }\n\n    template <class Pattern>\n    std::pair<int,\
    \ int> equal_range(const Pattern& pattern) const {\n        return _lce.equal_range(pattern);\n\
    \    }\n\n    template <class Pattern>\n    int count_occurrences(const Pattern&\
    \ pattern) const {\n        return _lce.count_occurrences(pattern);\n    }\n\n\
    \    template <class Pattern>\n    int count_occurrences(const Pattern& pattern,\
    \ int l, int r) const {\n        assert(0 <= l && l <= r && r <= size());\n  \
    \      const int m = int(detail::symbols(pattern).size());\n        if (!m) return\
    \ r - l + 1;\n        if (m > r - l) return 0;\n        auto [a, b] = equal_range(pattern);\n\
    \        return _starts.range_freq(a, b, l, r - m + 1);\n    }\n\n    // k is\
    \ zero-based in text order, including overlapping matches.\n    template <class\
    \ Pattern>\n    int kth_occurrence(const Pattern& pattern, int l, int r, int k)\
    \ const {\n        assert(0 <= l && l <= r && r <= size() && k >= 0);\n      \
    \  const int m = int(detail::symbols(pattern).size());\n        if (m > r - l\
    \ || k > r - l - m) return -1;\n        if (!m) return l + k;\n        auto [a,\
    \ b] = equal_range(pattern);\n        const int before = _starts.range_freq(a,\
    \ b, l);\n        if (k >= b - a - before) return -1;\n        const int pos =\
    \ _starts.kth_smallest(a, b, before + k);\n        return pos <= r - m ? pos :\
    \ -1;\n    }\n\n    template <class Pattern>\n    int first_occurrence(const Pattern&\
    \ pattern, int l, int r) const {\n        return kth_occurrence(pattern, l, r,\
    \ 0);\n    }\n};\n\nSubstringSearch(const char*) -> SubstringSearch<std::string>;\n\
    \n}  // namespace m1une::string\n\n\n"
  code: "#ifndef M1UNE_STRING_SUBSTRING_SEARCH_HPP\n#define M1UNE_STRING_SUBSTRING_SEARCH_HPP\
    \ 1\n\n#include <cassert>\n#include <string>\n#include <utility>\n\n#include \"\
    ../ds/wavelet_matrix/wavelet_matrix.hpp\"\n#include \"longest_common_extension.hpp\"\
    \n\nnamespace m1une::string {\n\n// Index the suffix starts by rank for occurrences\
    \ fully contained in [l, r).\ntemplate <class Sequence = std::string>\nclass SubstringSearch\
    \ {\n    LongestCommonExtension<Sequence> _lce;\n    m1une::ds::WaveletMatrix<int>\
    \ _starts;\n\n   public:\n    explicit SubstringSearch(Sequence sequence)\n  \
    \      : _lce(std::move(sequence)), _starts(_lce.suffix_array()) {}\n\n    int\
    \ size() const { return _lce.size(); }\n    const LongestCommonExtension<Sequence>&\
    \ lce() const { return _lce; }\n\n    template <class Pattern>\n    std::pair<int,\
    \ int> equal_range(const Pattern& pattern) const {\n        return _lce.equal_range(pattern);\n\
    \    }\n\n    template <class Pattern>\n    int count_occurrences(const Pattern&\
    \ pattern) const {\n        return _lce.count_occurrences(pattern);\n    }\n\n\
    \    template <class Pattern>\n    int count_occurrences(const Pattern& pattern,\
    \ int l, int r) const {\n        assert(0 <= l && l <= r && r <= size());\n  \
    \      const int m = int(detail::symbols(pattern).size());\n        if (!m) return\
    \ r - l + 1;\n        if (m > r - l) return 0;\n        auto [a, b] = equal_range(pattern);\n\
    \        return _starts.range_freq(a, b, l, r - m + 1);\n    }\n\n    // k is\
    \ zero-based in text order, including overlapping matches.\n    template <class\
    \ Pattern>\n    int kth_occurrence(const Pattern& pattern, int l, int r, int k)\
    \ const {\n        assert(0 <= l && l <= r && r <= size() && k >= 0);\n      \
    \  const int m = int(detail::symbols(pattern).size());\n        if (m > r - l\
    \ || k > r - l - m) return -1;\n        if (!m) return l + k;\n        auto [a,\
    \ b] = equal_range(pattern);\n        const int before = _starts.range_freq(a,\
    \ b, l);\n        if (k >= b - a - before) return -1;\n        const int pos =\
    \ _starts.kth_smallest(a, b, before + k);\n        return pos <= r - m ? pos :\
    \ -1;\n    }\n\n    template <class Pattern>\n    int first_occurrence(const Pattern&\
    \ pattern, int l, int r) const {\n        return kth_occurrence(pattern, l, r,\
    \ 0);\n    }\n};\n\nSubstringSearch(const char*) -> SubstringSearch<std::string>;\n\
    \n}  // namespace m1une::string\n\n#endif  // M1UNE_STRING_SUBSTRING_SEARCH_HPP\n"
  dependsOn:
  - ds/wavelet_matrix/wavelet_matrix.hpp
  - ds/detail/wavelet_matrix_bit_vector.hpp
  - string/longest_common_extension.hpp
  - ds/range_query/linear_rmq.hpp
  - string/suffix_array.hpp
  - string/detail/symbols.hpp
  isVerificationFile: false
  path: string/substring_search.hpp
  requiredBy:
  - string/all.hpp
  timestamp: '2026-12-24 23:54:53+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/string/string_algorithms.test.cpp
  - verify/string/substring_search.test.cpp
documentation_of: string/substring_search.hpp
layout: document
title: Substring Search in a Text Interval
---

## Overview

`m1une::string::SubstringSearch<Sequence>` counts overlapping matches fully
contained in a half-open text interval and locates a match in **text order**.
It indexes the suffix starts with a
[wavelet matrix](https://m1une.github.io/m1une_library/ds/wavelet_matrix/wavelet_matrix.hpp).
For global counts and suffix ranks alone,
[LongestCommonExtension](https://m1une.github.io/m1une_library/string/longest_common_extension.hpp#pattern-search)
provides the same pattern search with less preprocessing.

## Requirements and behavior

`Sequence` defaults to `std::string`. It must support random access, iteration
and `size()`. Symbols need consistent equality and ordering. Use the same
alphabet for the pattern. Strings and string views use unsigned byte order
and support patterns of `std::vector<unsigned char>` with the same byte values.
Character-array patterns omit one trailing null, preserving embedded nulls.
A `std::string_view` text must remain valid and unchanged during use.

For text length $N$ and pattern length $M$, use `0 <= l <= r <= N`.
A nonempty match at `i` requires `l <= i` and `i + M <= r`. An empty pattern
matches all $r-l+1$ boundaries, including `r`. Suffix ranks refer only to the
$N$ nonempty suffixes, so `equal_range("")` returns `[0, N)`.

## Methods

Construction uses $O(N)$ words plus $O(N\log N)$ bits for the wavelet matrix.
All queries use constant extra space and leave the index unchanged.

| Method | Result | Time |
| --- | --- | --- |
| `explicit SubstringSearch(Sequence sequence)` | Builds an index on the supplied text. | $O(N\log N)$ |
| `int size() const` | Text length. | $O(1)$ |
| `const LongestCommonExtension<Sequence>& lce() const` | Gives access to the suffix array, ranks, LCP array and LCE queries. | $O(1)$ |
| `template <class Pattern> std::pair<int, int> equal_range(const Pattern& pattern) const` | Half-open range of matching suffix ranks, empty on a miss. | $O(M+\log N)$ |
| `template <class Pattern> int count_occurrences(const Pattern& pattern) const` | Count in the whole text. | $O(M+\log N)$ |
| `template <class Pattern> int count_occurrences(const Pattern& pattern, int l, int r) const` | Count in `[l, r)`. | $O(M+\log N)$ |
| `template <class Pattern> int first_occurrence(const Pattern& pattern, int l, int r) const` | Leftmost starting position, or `-1`. | $O(M+\log N)$ |
| `template <class Pattern> int kth_occurrence(const Pattern& pattern, int l, int r, int k) const` | Zero-based `k`-th starting position, or `-1` if absent. Requires `k >= 0`. | $O(M+\log N)$ |

## Example

<!-- verify-run -->
```cpp
#include "string/substring_search.hpp"
#include <cassert>
#include <vector>

int main() {
    m1une::string::SubstringSearch text("banana");
    assert(text.count_occurrences("ana") == 2);
    assert(text.count_occurrences("ana", 0, 5) == 1);
    assert(text.first_occurrence("ana", 2, 6) == 3);
    assert(text.kth_occurrence("ana", 0, 6, 1) == 3);
    auto [l, r] = text.equal_range("ana");
    assert(r - l == 2 && text.lce().suffix_array()[l] == 3);

    m1une::string::SubstringSearch numbers(std::vector<int>{2, -1, 2, -1});
    assert(numbers.first_occurrence(std::vector<int>{2, -1}, 1, 4) == 2);
}
```
