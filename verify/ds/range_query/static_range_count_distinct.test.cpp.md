---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: algo/sequence/distinct_subarray.hpp
    title: Maximal Distinct Subarrays
  - icon: ':heavy_check_mark:'
    path: ds/detail/wavelet_matrix_bit_vector.hpp
    title: ds/detail/wavelet_matrix_bit_vector.hpp
  - icon: ':heavy_check_mark:'
    path: ds/range_query/static_range_count_distinct.hpp
    title: Static Range Count Distinct
  - icon: ':heavy_check_mark:'
    path: ds/wavelet_matrix/wavelet_matrix.hpp
    title: Wavelet Matrix
  - icon: ':heavy_check_mark:'
    path: utilities/compressor.hpp
    title: Compressor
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
    PROBLEM: https://judge.yosupo.jp/problem/static_range_count_distinct
    links:
    - https://judge.yosupo.jp/problem/static_range_count_distinct
  bundledCode: "#line 1 \"verify/ds/range_query/static_range_count_distinct.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/static_range_count_distinct\"\
    \n\n#line 1 \"algo/sequence/distinct_subarray.hpp\"\n\n\n\n#include <algorithm>\n\
    #include <array>\n#include <cassert>\n#include <limits>\n#include <numeric>\n\
    #include <type_traits>\n#include <vector>\n\nnamespace m1une::algo {\n\nnamespace\
    \ detail {\n\n// Fold each repeated key's boundary into the running limit in scan\
    \ order.\ntemplate <bool Start, class Position>\nstd::vector<int> scan_distinct_limits(int\
    \ n, Position position) {\n    std::vector<int> limit(n + 1, Start ? 0 : n);\n\
    \    if constexpr (Start) {\n        for (int i = 0; i < n; ++i) {\n         \
    \   int& last = position(i);\n            limit[i + 1] = std::max(limit[i], last);\n\
    \            last = i + 1;\n        }\n    } else {\n        for (int i = n; i--\
    \ > 0;) {\n            int& next = position(i);\n            limit[i] = std::min(limit[i\
    \ + 1], next);\n            next = i;\n        }\n    }\n    return limit;\n}\n\
    \ntemplate <bool Start, class Sequence>\nstd::vector<int> dense_distinct_limits(const\
    \ Sequence& a, int alphabet_size) {\n    assert(a.size() < std::numeric_limits<int>::max()\
    \ && alphabet_size >= 0);\n    const int n = int(a.size());\n    std::vector<int>\
    \ pos(alphabet_size, Start ? 0 : n);\n    return scan_distinct_limits<Start>(n,\
    \ [&](int i) -> int& {\n        assert(a[i] >= 0 && static_cast<std::size_t>(a[i])\
    \ < pos.size());\n        return pos[a[i]];\n    });\n}\n\n// Link each position\
    \ to the next equal key in one stable tie order.\ntemplate <class Sequence, bool\
    \ Start>\nstd::vector<int> distinct_limits(const Sequence& a) {\n    assert(a.size()\
    \ < std::numeric_limits<int>::max());\n    int n = int(a.size());\n    using Key\
    \ = std::remove_cvref_t<decltype(a[0])>;\n    if constexpr (std::is_integral_v<Key>\
    \ && sizeof(Key) == 1) {\n        std::array<int, 256> pos;\n        pos.fill(Start\
    \ ? 0 : n);\n        return scan_distinct_limits<Start>(n, [&](int i) -> int&\
    \ {\n            return pos[static_cast<unsigned char>(a[i])];\n        });\n\
    \    }\n    std::vector<int> order(n), limit(n + 1, Start ? 0 : n);\n    std::iota(order.begin(),\
    \ order.end(), 0);\n    std::sort(order.begin(), order.end(), [&](int i, int j)\
    \ {\n        if (a[i] < a[j]) return true;\n        if (a[j] < a[i]) return false;\n\
    \        return i < j;\n    });\n    for (int k = 1; k < n; ++k) {\n        int\
    \ i = order[k - 1], j = order[k];\n        if (a[i] < a[j]) continue;\n      \
    \  if constexpr (Start) limit[j + 1] = i + 1;\n        else limit[i] = j;\n  \
    \  }\n    if constexpr (Start) {\n        for (int r = 1; r <= n; ++r) limit[r]\
    \ = std::max(limit[r], limit[r - 1]);\n    } else {\n        for (int l = n; l--\
    \ > 0;) limit[l] = std::min(limit[l], limit[l + 1]);\n    }\n    return limit;\n\
    }\n\n}  // namespace detail\n\ntemplate <class Sequence>\nstd::vector<int> distinct_subarray_ends(const\
    \ Sequence& a) {\n    return detail::distinct_limits<Sequence, false>(a);\n}\n\
    \ntemplate <class Sequence>\nstd::vector<int> distinct_subarray_starts(const Sequence&\
    \ a) {\n    return detail::distinct_limits<Sequence, true>(a);\n}\n\ntemplate\
    \ <class Sequence>\nstd::vector<int> distinct_subarray_ends(const Sequence& a,\
    \ int alphabet_size) {\n    return detail::dense_distinct_limits<false>(a, alphabet_size);\n\
    }\n\ntemplate <class Sequence>\nstd::vector<int> distinct_subarray_starts(const\
    \ Sequence& a, int alphabet_size) {\n    return detail::dense_distinct_limits<true>(a,\
    \ alphabet_size);\n}\n\n}  // namespace m1une::algo\n\n\n#line 1 \"ds/range_query/static_range_count_distinct.hpp\"\
    \n\n\n\n#line 1 \"utilities/compressor.hpp\"\n\n\n\n#line 6 \"utilities/compressor.hpp\"\
    \n#include <functional>\n#include <initializer_list>\n#include <optional>\n#include\
    \ <stdexcept>\n#include <utility>\n#line 12 \"utilities/compressor.hpp\"\n\nnamespace\
    \ m1une {\nnamespace utilities {\n\ntemplate <typename T, class Compare = std::less<T>>\n\
    struct Compressor {\n   private:\n    std::vector<T> _values;\n    [[no_unique_address]]\
    \ Compare _compare;\n    bool _built = true;\n\n   public:\n    Compressor() =\
    \ default;\n\n    explicit Compressor(Compare compare) : _compare(std::move(compare))\
    \ {}\n\n    explicit Compressor(std::vector<T> values, Compare compare = Compare{})\n\
    \        : _values(std::move(values)), _compare(std::move(compare)) {\n      \
    \  build();\n    }\n\n    Compressor(std::initializer_list<T> values, Compare\
    \ compare = Compare{})\n        : _values(values), _compare(std::move(compare))\
    \ {\n        build();\n    }\n\n    template <typename Iterator>\n    Compressor(Iterator\
    \ first, Iterator last, Compare compare = Compare{})\n        : _values(first,\
    \ last), _compare(std::move(compare)) {\n        build();\n    }\n\n    void reserve(int\
    \ n) {\n        assert(n >= 0);\n        _values.reserve(n);\n    }\n\n    void\
    \ add(const T& value) {\n        _values.push_back(value);\n        _built = false;\n\
    \    }\n\n    void build() {\n        std::sort(_values.begin(), _values.end(),\
    \ _compare);\n        auto equivalent = [this](const T& a, const T& b) {\n   \
    \         return !_compare(a, b) && !_compare(b, a);\n        };\n        _values.erase(std::unique(_values.begin(),\
    \ _values.end(), equivalent), _values.end());\n        _built = true;\n    }\n\
    \n    std::optional<int> get_if(const T& value) const {\n        const int i =\
    \ lower_bound(value);\n        if (i == size() || _compare(value, _values[i]))\
    \ return std::nullopt;\n        return i;\n    }\n\n    int get(const T& value)\
    \ const {\n        auto index = get_if(value);\n        if (!index) throw std::out_of_range(\"\
    value is not contained in Compressor\");\n        return *index;\n    }\n\n  \
    \  std::vector<int> compress(const std::vector<T>& values) const {\n        assert(_built);\n\
    \        std::vector<int> result;\n        result.reserve(values.size());\n  \
    \      for (const T& value : values) result.push_back(get(value));\n        return\
    \ result;\n    }\n\n    int lower_bound(const T& value) const {\n        assert(_built);\n\
    \        auto it = std::lower_bound(_values.begin(), _values.end(), value, _compare);\n\
    \        return static_cast<int>(it - _values.begin());\n    }\n\n    int upper_bound(const\
    \ T& value) const {\n        assert(_built);\n        auto it = std::upper_bound(_values.begin(),\
    \ _values.end(), value, _compare);\n        return static_cast<int>(it - _values.begin());\n\
    \    }\n\n    bool contains(const T& value) const {\n        return get_if(value).has_value();\n\
    \    }\n\n    typename std::vector<T>::const_reference operator[](int index) const\
    \ {\n        assert(_built);\n        return _values.at(index);\n    }\n\n   \
    \ const std::vector<T>& values() const {\n        assert(_built);\n        return\
    \ _values;\n    }\n\n    int size() const {\n        return static_cast<int>(_values.size());\n\
    \    }\n\n    bool empty() const {\n        return _values.empty();\n    }\n};\n\
    \n}  // namespace utilities\n}  // namespace m1une\n\n\n#line 1 \"ds/wavelet_matrix/wavelet_matrix.hpp\"\
    \n\n\n\n#line 5 \"ds/wavelet_matrix/wavelet_matrix.hpp\"\n#include <bit>\n#line\
    \ 7 \"ds/wavelet_matrix/wavelet_matrix.hpp\"\n#include <concepts>\n#include <cstdint>\n\
    #line 14 \"ds/wavelet_matrix/wavelet_matrix.hpp\"\n\n#line 1 \"ds/detail/wavelet_matrix_bit_vector.hpp\"\
    \n\n\n\n#line 5 \"ds/detail/wavelet_matrix_bit_vector.hpp\"\n#include <cstddef>\n\
    #line 8 \"ds/detail/wavelet_matrix_bit_vector.hpp\"\n\n#if defined(__AVX2__) ||\
    \ defined(__BMI2__)\n#include <immintrin.h>\n#endif\n\nnamespace m1une {\nnamespace\
    \ ds {\nnamespace detail {\n\nstruct WaveletMatrixBitVector {\n    std::vector<std::uint64_t>\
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
    \ m1une\n\n\n#line 6 \"ds/range_query/static_range_count_distinct.hpp\"\n\n#line\
    \ 9 \"ds/range_query/static_range_count_distinct.hpp\"\n\nnamespace m1une {\n\
    namespace ds {\n\n// Counts distinct values in static half-open ranges.\ntemplate\
    \ <class T>\nstruct StaticRangeCountDistinct {\n   private:\n    int _n;\n   \
    \ WaveletMatrix<int> _previous;\n\n   public:\n    StaticRangeCountDistinct()\
    \ : _n(0), _previous() {}\n\n    explicit StaticRangeCountDistinct(const std::vector<T>&\
    \ values)\n        : _n(int(values.size())), _previous() {\n        if (_n ==\
    \ 0) return;\n\n        const utilities::Compressor<T> compressed(values);\n \
    \       std::vector<int> last(compressed.size(), -1);\n        std::vector<int>\
    \ previous(_n);\n        for (int i = 0; i < _n; i++) {\n            int rank\
    \ = compressed.lower_bound(values[i]);\n            previous[i] = last[rank];\n\
    \            last[rank] = i;\n        }\n        _previous = WaveletMatrix<int>(previous);\n\
    \    }\n\n    int size() const {\n        return _n;\n    }\n\n    bool empty()\
    \ const {\n        return _n == 0;\n    }\n\n    int query(int left, int right)\
    \ const {\n        assert(0 <= left && left <= right && right <= _n);\n      \
    \  if (left == right) return 0;\n        return _previous.range_freq(left, right,\
    \ left);\n    }\n\n    int count_distinct(int left, int right) const {\n     \
    \   return query(left, right);\n    }\n};\n\n}  // namespace ds\n}  // namespace\
    \ m1une\n\n\n#line 1 \"utilities/fast_io.hpp\"\n\n\n\n#line 6 \"utilities/fast_io.hpp\"\
    \n#include <cerrno>\n#include <charconv>\n#line 9 \"utilities/fast_io.hpp\"\n\
    #include <cstdio>\n#include <cstdlib>\n#line 12 \"utilities/fast_io.hpp\"\n#include\
    \ <cstring>\n#include <iterator>\n#include <string>\n#include <sys/stat.h>\n#line\
    \ 18 \"utilities/fast_io.hpp\"\n#include <unistd.h>\n#line 20 \"utilities/fast_io.hpp\"\
    \n\nnamespace m1une {\nnamespace utilities {\n\nstruct FastOutput;\n\nnamespace\
    \ internal {\n\n// Shared with the convenience helpers in template.hpp.\ninline\
    \ FastOutput* standard_output_instance = nullptr;\n\n// Detect std::begin(x),\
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
    \ m1une\n\n\n#line 6 \"verify/ds/range_query/static_range_count_distinct.test.cpp\"\
    \n\n#line 11 \"verify/ds/range_query/static_range_count_distinct.test.cpp\"\n\
    #include <string_view>\n#line 13 \"verify/ds/range_query/static_range_count_distinct.test.cpp\"\
    \n\nnamespace {\n\nint brute(const std::vector<int>& values, int left, int right)\
    \ {\n    std::vector<int> distinct(values.begin() + left, values.begin() + right);\n\
    \    std::sort(distinct.begin(), distinct.end());\n    return int(std::unique(distinct.begin(),\
    \ distinct.end()) - distinct.begin());\n}\n\nvoid test_randomized() {\n    struct\
    \ Key {\n        int value;\n        bool operator<(const Key& other) const {\
    \ return value < other.value; }\n    };\n    std::vector<Key> keys = {Key{2},\
    \ Key{2}, Key{1}};\n    assert(m1une::ds::StaticRangeCountDistinct<Key>(keys).query(0,\
    \ 3) == 2);\n    m1une::ds::StaticRangeCountDistinct<int> empty;\n    assert(empty.empty());\n\
    \    assert(empty.size() == 0);\n    assert(empty.query(0, 0) == 0);\n\n    std::uint64_t\
    \ state = 1618033988ULL;\n    auto random = [&]() {\n        state ^= state <<\
    \ 7;\n        state ^= state >> 9;\n        return state;\n    };\n\n    for (int\
    \ trial = 0; trial < 500; trial++) {\n        int n = int(random() % 80);\n  \
    \      std::vector<int> values(n);\n        for (int& value : values) value =\
    \ int(random() % 21) - 10;\n        m1une::ds::StaticRangeCountDistinct<int> structure(values);\n\
    \        assert(structure.size() == n);\n        auto ends = m1une::algo::distinct_subarray_ends(values);\n\
    \        auto starts = m1une::algo::distinct_subarray_starts(values);\n      \
    \  assert(ends[n] == n && starts[0] == 0);\n        std::vector<int> dense(n);\n\
    \        std::string bytes(n, '\\0');\n        for (int i = 0; i < n; ++i) {\n\
    \            dense[i] = values[i] + 10;\n            bytes[i] = char(values[i]);\n\
    \        }\n        assert(ends == m1une::algo::distinct_subarray_ends(dense,\
    \ 21));\n        assert(starts == m1une::algo::distinct_subarray_starts(dense,\
    \ 21));\n        assert(ends == m1une::algo::distinct_subarray_ends(bytes));\n\
    \        assert(starts == m1une::algo::distinct_subarray_starts(std::string_view(bytes)));\n\
    \n        for (int query = 0; query < 500; query++) {\n            int left =\
    \ int(random() % std::uint64_t(n + 1));\n            int right = int(random()\
    \ % std::uint64_t(n + 1));\n            if (right < left) std::swap(left, right);\n\
    \            int expected = brute(values, left, right);\n            assert((ends[left]\
    \ >= right) == (expected == right - left));\n            assert((starts[right]\
    \ <= left) == (expected == right - left));\n            assert(structure.query(left,\
    \ right) == expected);\n            assert(structure.count_distinct(left, right)\
    \ == expected);\n        }\n    }\n}\n\n}  // namespace\n\nint main() {\n    test_randomized();\n\
    \n    m1une::utilities::FastInput input;\n    m1une::utilities::FastOutput output;\n\
    \n    int n = 0, query_count = 0;\n    input.read(n, query_count);\n    std::vector<int>\
    \ values(n);\n    for (int& value : values) input.read(value);\n\n    m1une::ds::StaticRangeCountDistinct<int>\
    \ structure(values);\n    auto ends = m1une::algo::distinct_subarray_ends(values);\n\
    \    while (query_count--) {\n        int left = 0, right = 0;\n        input.read(left,\
    \ right);\n        output.println(right <= ends[left] ? right - left : structure.query(left,\
    \ right));\n    }\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/static_range_count_distinct\"\
    \n\n#include \"../../../algo/sequence/distinct_subarray.hpp\"\n#include \"../../../ds/range_query/static_range_count_distinct.hpp\"\
    \n#include \"../../../utilities/fast_io.hpp\"\n\n#include <algorithm>\n#include\
    \ <cassert>\n#include <cstdint>\n#include <string>\n#include <string_view>\n#include\
    \ <vector>\n\nnamespace {\n\nint brute(const std::vector<int>& values, int left,\
    \ int right) {\n    std::vector<int> distinct(values.begin() + left, values.begin()\
    \ + right);\n    std::sort(distinct.begin(), distinct.end());\n    return int(std::unique(distinct.begin(),\
    \ distinct.end()) - distinct.begin());\n}\n\nvoid test_randomized() {\n    struct\
    \ Key {\n        int value;\n        bool operator<(const Key& other) const {\
    \ return value < other.value; }\n    };\n    std::vector<Key> keys = {Key{2},\
    \ Key{2}, Key{1}};\n    assert(m1une::ds::StaticRangeCountDistinct<Key>(keys).query(0,\
    \ 3) == 2);\n    m1une::ds::StaticRangeCountDistinct<int> empty;\n    assert(empty.empty());\n\
    \    assert(empty.size() == 0);\n    assert(empty.query(0, 0) == 0);\n\n    std::uint64_t\
    \ state = 1618033988ULL;\n    auto random = [&]() {\n        state ^= state <<\
    \ 7;\n        state ^= state >> 9;\n        return state;\n    };\n\n    for (int\
    \ trial = 0; trial < 500; trial++) {\n        int n = int(random() % 80);\n  \
    \      std::vector<int> values(n);\n        for (int& value : values) value =\
    \ int(random() % 21) - 10;\n        m1une::ds::StaticRangeCountDistinct<int> structure(values);\n\
    \        assert(structure.size() == n);\n        auto ends = m1une::algo::distinct_subarray_ends(values);\n\
    \        auto starts = m1une::algo::distinct_subarray_starts(values);\n      \
    \  assert(ends[n] == n && starts[0] == 0);\n        std::vector<int> dense(n);\n\
    \        std::string bytes(n, '\\0');\n        for (int i = 0; i < n; ++i) {\n\
    \            dense[i] = values[i] + 10;\n            bytes[i] = char(values[i]);\n\
    \        }\n        assert(ends == m1une::algo::distinct_subarray_ends(dense,\
    \ 21));\n        assert(starts == m1une::algo::distinct_subarray_starts(dense,\
    \ 21));\n        assert(ends == m1une::algo::distinct_subarray_ends(bytes));\n\
    \        assert(starts == m1une::algo::distinct_subarray_starts(std::string_view(bytes)));\n\
    \n        for (int query = 0; query < 500; query++) {\n            int left =\
    \ int(random() % std::uint64_t(n + 1));\n            int right = int(random()\
    \ % std::uint64_t(n + 1));\n            if (right < left) std::swap(left, right);\n\
    \            int expected = brute(values, left, right);\n            assert((ends[left]\
    \ >= right) == (expected == right - left));\n            assert((starts[right]\
    \ <= left) == (expected == right - left));\n            assert(structure.query(left,\
    \ right) == expected);\n            assert(structure.count_distinct(left, right)\
    \ == expected);\n        }\n    }\n}\n\n}  // namespace\n\nint main() {\n    test_randomized();\n\
    \n    m1une::utilities::FastInput input;\n    m1une::utilities::FastOutput output;\n\
    \n    int n = 0, query_count = 0;\n    input.read(n, query_count);\n    std::vector<int>\
    \ values(n);\n    for (int& value : values) input.read(value);\n\n    m1une::ds::StaticRangeCountDistinct<int>\
    \ structure(values);\n    auto ends = m1une::algo::distinct_subarray_ends(values);\n\
    \    while (query_count--) {\n        int left = 0, right = 0;\n        input.read(left,\
    \ right);\n        output.println(right <= ends[left] ? right - left : structure.query(left,\
    \ right));\n    }\n}\n"
  dependsOn:
  - algo/sequence/distinct_subarray.hpp
  - ds/range_query/static_range_count_distinct.hpp
  - utilities/compressor.hpp
  - ds/wavelet_matrix/wavelet_matrix.hpp
  - ds/detail/wavelet_matrix_bit_vector.hpp
  - utilities/fast_io.hpp
  isVerificationFile: true
  path: verify/ds/range_query/static_range_count_distinct.test.cpp
  requiredBy: []
  timestamp: '2026-12-24 23:54:53+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/ds/range_query/static_range_count_distinct.test.cpp
layout: document
redirect_from:
- /verify/verify/ds/range_query/static_range_count_distinct.test.cpp
- /verify/verify/ds/range_query/static_range_count_distinct.test.cpp.html
title: verify/ds/range_query/static_range_count_distinct.test.cpp
---
