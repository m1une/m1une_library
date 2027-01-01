---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: ds/detail/static_rectangle_coordinates.hpp
    title: ds/detail/static_rectangle_coordinates.hpp
  - icon: ':heavy_check_mark:'
    path: ds/detail/wavelet_matrix_bit_vector.hpp
    title: ds/detail/wavelet_matrix_bit_vector.hpp
  - icon: ':heavy_check_mark:'
    path: ds/wavelet_matrix/wavelet_matrix_sum.hpp
    title: Wavelet Matrix with Sums
  _extendedRequiredBy: []
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/ds/range_query/static_rectangle_sum.test.cpp
    title: verify/ds/range_query/static_rectangle_sum.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 1 \"ds/range_query/static_rectangle_sum.hpp\"\n\n\n\n#include\
    \ <cassert>\n#include <tuple>\n#include <utility>\n#include <vector>\n\n#line\
    \ 1 \"ds/detail/static_rectangle_coordinates.hpp\"\n\n\n\n#include <algorithm>\n\
    #line 9 \"ds/detail/static_rectangle_coordinates.hpp\"\n\nnamespace m1une::ds::detail\
    \ {\n\ntemplate <class X, class Y>\nclass StaticRectangleCoordinates {\n    std::vector<X>\
    \ _xs;\n    std::vector<Y> _ys;\n\n    template <class T>\n    static int rank(const\
    \ std::vector<T>& values, const T& value) {\n        return int(std::lower_bound(values.begin(),\
    \ values.end(), value) -\n                   values.begin());\n    }\n\n   public:\n\
    \    // Sort the whole records so weights stay aligned with the returned ranks.\n\
    \    template <class Point>\n    std::vector<int> build(std::vector<Point>& points)\
    \ {\n        std::sort(points.begin(), points.end(), [](const Point& a, const\
    \ Point& b) {\n            return std::get<0>(a) < std::get<0>(b);\n        });\n\
    \n        _xs.clear();\n        _ys.clear();\n        _xs.reserve(points.size());\n\
    \        _ys.reserve(points.size());\n        for (const auto& point : points)\
    \ {\n            _xs.push_back(std::get<0>(point));\n            _ys.push_back(std::get<1>(point));\n\
    \        }\n        std::sort(_ys.begin(), _ys.end());\n        auto equal = [](const\
    \ Y& a, const Y& b) {\n            return !(a < b) && !(b < a);\n        };\n\
    \        _ys.erase(std::unique(_ys.begin(), _ys.end(), equal), _ys.end());\n\n\
    \        std::vector<int> ranks;\n        ranks.reserve(points.size());\n    \
    \    for (const auto& point : points) {\n            ranks.push_back(rank(_ys,\
    \ std::get<1>(point)));\n        }\n        return ranks;\n    }\n\n    std::tuple<int,\
    \ int, int, int> bounds(\n        const X& left,\n        const X& right,\n  \
    \      const Y& lower,\n        const Y& upper\n    ) const {\n        assert(!(right\
    \ < left));\n        assert(!(upper < lower));\n        // Keep repeated x values\
    \ so both bounds land on group boundaries.\n        return {rank(_xs, left), rank(_xs,\
    \ right), rank(_ys, lower), rank(_ys, upper)};\n    }\n};\n\n}  // namespace m1une::ds::detail\n\
    \n\n#line 1 \"ds/wavelet_matrix/wavelet_matrix_sum.hpp\"\n\n\n\n#line 5 \"ds/wavelet_matrix/wavelet_matrix_sum.hpp\"\
    \n#include <bit>\n#line 7 \"ds/wavelet_matrix/wavelet_matrix_sum.hpp\"\n#include\
    \ <concepts>\n#include <cstdint>\n#include <limits>\n#include <optional>\n#include\
    \ <type_traits>\n#line 14 \"ds/wavelet_matrix/wavelet_matrix_sum.hpp\"\n\n#line\
    \ 1 \"ds/detail/wavelet_matrix_bit_vector.hpp\"\n\n\n\n#line 5 \"ds/detail/wavelet_matrix_bit_vector.hpp\"\
    \n#include <cstddef>\n#line 8 \"ds/detail/wavelet_matrix_bit_vector.hpp\"\n\n\
    #if defined(__AVX2__) || defined(__BMI2__)\n#include <immintrin.h>\n#endif\n\n\
    namespace m1une {\nnamespace ds {\nnamespace detail {\n\nstruct WaveletMatrixBitVector\
    \ {\n    std::vector<std::uint64_t> bits;\n    std::vector<int> prefix;\n\n  \
    \  WaveletMatrixBitVector() = default;\n\n    explicit WaveletMatrixBitVector(int\
    \ n)\n        : bits(((std::size_t(n) + 63) >> 6) + 1, 0),\n          prefix(bits.size(),\
    \ 0) {}\n\n    // Pack one bit from each of at most 64 keys, lowest index first.\n\
    \    template <class Word>\n    static std::uint64_t extract_bits(\n        const\
    \ Word* values,\n        int count,\n        int shift\n    ) {\n        std::uint64_t\
    \ result = 0;\n        int i = 0;\n#if defined(__AVX2__)\n        if constexpr\
    \ (sizeof(Word) == 8) {\n            __m128i left = _mm_cvtsi32_si128(63 - shift);\n\
    \            for (; i + 4 <= count; i += 4) {\n                __m256i data =\
    \ _mm256_loadu_si256(\n                    reinterpret_cast<const __m256i*>(values\
    \ + i)\n                );\n                data = _mm256_sll_epi64(data, left);\n\
    \                int mask = _mm256_movemask_pd(_mm256_castsi256_pd(data));\n \
    \               result |= std::uint64_t(mask) << i;\n            }\n        }\
    \ else if constexpr (sizeof(Word) == 4) {\n            __m128i left = _mm_cvtsi32_si128(31\
    \ - shift);\n            for (; i + 8 <= count; i += 8) {\n                __m256i\
    \ data = _mm256_loadu_si256(\n                    reinterpret_cast<const __m256i*>(values\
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
    \ detail\n}  // namespace ds\n}  // namespace m1une\n\n\n#line 16 \"ds/wavelet_matrix/wavelet_matrix_sum.hpp\"\
    \n\nnamespace m1une {\nnamespace ds {\n\n// A static wavelet matrix with additive\
    \ weights.\n// By default, each value is also used as its weight.\ntemplate <std::integral\
    \ T, typename Sum = std::conditional_t<(sizeof(T) <= 4), long long, T>>\nrequires(!std::same_as<std::remove_cv_t<T>,\
    \ bool>)\nstruct WaveletMatrixSum {\n    using value_type = T;\n    using sum_type\
    \ = Sum;\n    using unsigned_type = std::make_unsigned_t<T>;\n\n   private:\n\
    \    static constexpr int value_bit_width =\n        std::numeric_limits<unsigned_type>::digits;\n\
    \    static constexpr unsigned_type sign_mask = [] {\n        if constexpr (std::signed_integral<T>)\
    \ {\n            return unsigned_type(1) << (value_bit_width - 1);\n        }\
    \ else {\n            return unsigned_type(0);\n        }\n    }();\n\n    using\
    \ BitVector = detail::WaveletMatrixBitVector;\n\n    int _n;\n    int _log;\n\
    \    unsigned_type _base;\n    unsigned_type _min_key;\n    unsigned_type _max_key;\n\
    \    std::vector<BitVector> _matrix;\n    std::vector<int> _zero_count;\n    std::vector<std::vector<Sum>>\
    \ _zero_prefix;\n    std::vector<Sum> _original_prefix;\n    std::vector<Sum>\
    \ _final_prefix;\n\n    static unsigned_type encode(T value) {\n        unsigned_type\
    \ bits;\n        if constexpr (std::signed_integral<T>) {\n            bits =\
    \ std::bit_cast<unsigned_type>(value);\n        } else {\n            bits = value;\n\
    \        }\n        return bits ^ sign_mask;\n    }\n\n    static T decode(unsigned_type\
    \ key) {\n        unsigned_type bits = key ^ sign_mask;\n        if constexpr\
    \ (std::signed_integral<T>) {\n            return std::bit_cast<T>(bits);\n  \
    \      } else {\n            return bits;\n        }\n    }\n\n    bool bit(unsigned_type\
    \ value, int level) const {\n        return (value >> (_log - 1 - level)) & unsigned_type(1);\n\
    \    }\n\n    // Prefix indices count only zero bits in this level.\n    Sum zero_sum(int\
    \ level, int l, int r) const {\n        return _zero_prefix[level][r] - _zero_prefix[level][l];\n\
    \    }\n\n    Sum sum_less_encoded(int l, int r, unsigned_type upper) const {\n\
    \        if (_n == 0 || upper <= _min_key) return Sum{};\n        if (upper >\
    \ _max_key) {\n            return _original_prefix[r] - _original_prefix[l];\n\
    \        }\n\n        upper -= _base;\n        Sum result{};\n        for (int\
    \ level = 0; level < _log; level++) {\n            int l1 = _matrix[level].rank1(l);\n\
    \            int r1 = _matrix[level].rank1(r);\n            if (bit(upper, level))\
    \ {\n                result = result + zero_sum(level, l - l1, r - r1);\n    \
    \            l = _zero_count[level] + l1;\n                r = _zero_count[level]\
    \ + r1;\n            } else {\n                l -= l1;\n                r -=\
    \ r1;\n            }\n        }\n        return result;\n    }\n\n    int count_less_encoded(int\
    \ l, int r, unsigned_type upper) const {\n        if (_n == 0 || upper <= _min_key)\
    \ return 0;\n        if (upper > _max_key) return r - l;\n        upper -= _base;\n\
    \n        int result = 0;\n        for (int level = 0; level < _log; level++)\
    \ {\n            int l1 = _matrix[level].rank1(l);\n            int r1 = _matrix[level].rank1(r);\n\
    \            if (bit(upper, level)) {\n                result += (r - l) - (r1\
    \ - l1);\n                l = _zero_count[level] + l1;\n                r = _zero_count[level]\
    \ + r1;\n            } else {\n                l -= l1;\n                r -=\
    \ r1;\n            }\n        }\n        return result;\n    }\n\n    template\
    \ <class Weight>\n    void build(const std::vector<T>& values, const std::vector<Weight>&\
    \ weights) {\n        assert(values.size() == weights.size());\n\n        std::vector<unsigned_type>\
    \ current_keys(_n);\n        std::vector<unsigned_type> next_keys(_n);\n     \
    \   std::vector<Sum> current_weights(weights.begin(), weights.end());\n      \
    \  std::vector<Sum> next_weights(_n);\n        for (int i = 0; i < _n; i++) current_keys[i]\
    \ = encode(values[i]);\n\n        _original_prefix.assign(std::size_t(_n) + 1,\
    \ Sum{});\n        for (int i = 0; i < _n; i++) {\n            _original_prefix[i\
    \ + 1] = _original_prefix[i] + current_weights[i];\n        }\n        if (_n\
    \ == 0) {\n            _final_prefix.assign(1, Sum{});\n            return;\n\
    \        }\n\n        _min_key = current_keys[0];\n        _max_key = current_keys[0];\n\
    \        for (unsigned_type key : current_keys) {\n            if (key < _min_key)\
    \ _min_key = key;\n            if (_max_key < key) _max_key = key;\n        }\n\
    \        // Only rebase the input if doing so eliminates a level. Otherwise\n\
    \        // the low bits already encode offsets from a shared aligned base.\n\
    \        _log = int(std::bit_width(unsigned_type(_max_key - _min_key)));\n   \
    \     if (_log < int(std::bit_width(unsigned_type(_min_key ^ _max_key)))) {\n\
    \            _base = _min_key;\n            for (auto& key : current_keys) key\
    \ -= _base;\n        } else if (_log < value_bit_width) {\n            _base =\
    \ unsigned_type((_min_key >> _log) << _log);\n        }\n        _zero_count.assign(_log,\
    \ 0);\n\n        _matrix.reserve(_log);\n        _zero_prefix.reserve(_log);\n\
    \        for (int level = 0; level < _log; level++) {\n            _matrix.emplace_back(_n);\n\
    \            BitVector& bit_vector = _matrix.back();\n            int shift =\
    \ _log - 1 - level;\n            int zeros = 0;\n            for (int base = 0;\
    \ base < _n; base += 64) {\n                int count = std::min(64, _n - base);\n\
    \                std::uint64_t word = BitVector::extract_bits(\n             \
    \       current_keys.data() + base,\n                    count,\n            \
    \        shift\n                );\n                bit_vector.bits[std::size_t(base)\
    \ >> 6] = word;\n                zeros += count - std::popcount(word);\n     \
    \       }\n            bit_vector.build();\n\n            auto& prefix = _zero_prefix.emplace_back(\n\
    \                std::size_t(zeros) + 1, Sum{}\n            );\n            _zero_count[level]\
    \ = zeros;\n            int zero_pos = 0;\n            int one_pos = zeros;\n\
    \            for (int base = 0; base < _n; base += 64) {\n                int\
    \ count = std::min(64, _n - base);\n                std::uint64_t ones = bit_vector.bits[std::size_t(base)\
    \ >> 6];\n                std::uint64_t valid = count == 64\n                \
    \                          ? ~std::uint64_t(0)\n                             \
    \             : (std::uint64_t(1) << count) - 1;\n                std::uint64_t\
    \ zeroes = (~ones) & valid;\n                while (zeroes != 0) {\n         \
    \           int offset = std::countr_zero(zeroes);\n                    next_keys[zero_pos]\
    \ = current_keys[base + offset];\n                    next_weights[zero_pos] =\
    \ current_weights[base + offset];\n                    prefix[zero_pos + 1] =\
    \ prefix[zero_pos] + next_weights[zero_pos];\n                    zero_pos++;\n\
    \                    zeroes &= zeroes - 1;\n                }\n              \
    \  while (ones != 0) {\n                    int offset = std::countr_zero(ones);\n\
    \                    next_keys[one_pos] = current_keys[base + offset];\n     \
    \               next_weights[one_pos] = current_weights[base + offset];\n    \
    \                one_pos++;\n                    ones &= ones - 1;\n         \
    \       }\n            }\n            current_keys.swap(next_keys);\n        \
    \    current_weights.swap(next_weights);\n        }\n\n        _final_prefix.assign(std::size_t(_n)\
    \ + 1, Sum{});\n        for (int i = 0; i < _n; i++) {\n            _final_prefix[i\
    \ + 1] = _final_prefix[i] + current_weights[i];\n        }\n    }\n\n   public:\n\
    \    WaveletMatrixSum()\n        : _n(0),\n          _log(0),\n          _base(0),\n\
    \          _min_key(0),\n          _max_key(0),\n          _original_prefix(1,\
    \ Sum{}),\n          _final_prefix(1, Sum{}) {}\n\n    explicit WaveletMatrixSum(const\
    \ std::vector<T>& values)\n        requires std::convertible_to<T, Sum>\n    \
    \    : _n(int(values.size())),\n          _log(0),\n          _base(0),\n    \
    \      _min_key(0),\n          _max_key(0) {\n        build(values, values);\n\
    \    }\n\n    template <class Weight = Sum>\n    requires (std::same_as<Weight,\
    \ Sum> ||\n              (std::same_as<Weight, T> && sizeof(T) <= 4 &&\n     \
    \          std::same_as<Sum, long long>))\n    WaveletMatrixSum(\n        const\
    \ std::vector<T>& values,\n        const std::vector<Weight>& weights\n    ) :\
    \ _n(int(values.size())),\n        _log(0),\n        _base(0),\n        _min_key(0),\n\
    \        _max_key(0) {\n        build(values, weights);\n    }\n\n    int size()\
    \ const {\n        return _n;\n    }\n\n    bool empty() const {\n        return\
    \ _n == 0;\n    }\n\n    T access(int p) const {\n        assert(0 <= p && p <\
    \ _n);\n        unsigned_type key = 0;\n        for (int level = 0; level < _log;\
    \ level++) {\n            int ones_before = _matrix[level].rank1(p);\n       \
    \     bool one = _matrix[level].get(p);\n            if (one) {\n            \
    \    key |= unsigned_type(1) << (_log - 1 - level);\n                p = _zero_count[level]\
    \ + ones_before;\n            } else {\n                p -= ones_before;\n  \
    \          }\n        }\n        return decode(unsigned_type(key + _base));\n\
    \    }\n\n    T operator[](int p) const {\n        return access(p);\n    }\n\n\
    \    int rank(T value, int r) const {\n        assert(0 <= r && r <= _n);\n  \
    \      return rank(value, 0, r);\n    }\n\n    int rank(T value, int l, int r)\
    \ const {\n        assert(0 <= l && l <= r && r <= _n);\n        unsigned_type\
    \ key = encode(value);\n        if (_n == 0 || key < _min_key || _max_key < key)\
    \ return 0;\n        key -= _base;\n        for (int level = 0; level < _log;\
    \ level++) {\n            int l1 = _matrix[level].rank1(l);\n            int r1\
    \ = _matrix[level].rank1(r);\n            if (bit(key, level)) {\n           \
    \     l = _zero_count[level] + l1;\n                r = _zero_count[level] + r1;\n\
    \            } else {\n                l -= l1;\n                r -= r1;\n  \
    \          }\n        }\n        return r - l;\n    }\n\n    T kth_smallest(int\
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
    \ kth_smallest(l, r, count);\n    }\n\n    Sum range_sum(int l, int r) const {\n\
    \        assert(0 <= l && l <= r && r <= _n);\n        return _original_prefix[r]\
    \ - _original_prefix[l];\n    }\n\n    Sum range_sum(int l, int r, T upper) const\
    \ {\n        assert(0 <= l && l <= r && r <= _n);\n        return sum_less_encoded(l,\
    \ r, encode(upper));\n    }\n\n    Sum range_sum(int l, int r, T lower, T upper)\
    \ const {\n        assert(0 <= l && l <= r && r <= _n);\n        if (upper <=\
    \ lower) return Sum{};\n        return range_sum(l, r, upper) - range_sum(l, r,\
    \ lower);\n    }\n\n    Sum sum_k_smallest(int l, int r, int k) const {\n    \
    \    assert(0 <= l && l <= r && r <= _n);\n        assert(0 <= k && k <= r - l);\n\
    \        Sum result{};\n        for (int level = 0; level < _log; level++) {\n\
    \            int l1 = _matrix[level].rank1(l);\n            int r1 = _matrix[level].rank1(r);\n\
    \            int l0 = l - l1;\n            int r0 = r - r1;\n            int zeros\
    \ = r0 - l0;\n            if (k < zeros) {\n                l = l0;\n        \
    \        r = r0;\n            } else {\n                result = result + zero_sum(level,\
    \ l0, r0);\n                k -= zeros;\n                l = _zero_count[level]\
    \ + l1;\n                r = _zero_count[level] + r1;\n            }\n       \
    \ }\n        return result + (_final_prefix[l + k] - _final_prefix[l]);\n    }\n\
    \n    Sum sum_k_largest(int l, int r, int k) const {\n        assert(0 <= l &&\
    \ l <= r && r <= _n);\n        assert(0 <= k && k <= r - l);\n        return range_sum(l,\
    \ r) - sum_k_smallest(l, r, r - l - k);\n    }\n\n    template <class Predicate>\n\
    \    int max_count_smallest(int l, int r, Predicate predicate) const {\n     \
    \   assert(0 <= l && l <= r && r <= _n);\n        assert(predicate(Sum{}));\n\
    \        Sum result{};\n        int count = 0;\n        for (int level = 0; level\
    \ < _log; level++) {\n            int l1 = _matrix[level].rank1(l);\n        \
    \    int r1 = _matrix[level].rank1(r);\n            int l0 = l - l1;\n       \
    \     int r0 = r - r1;\n            int zeros = r0 - l0;\n            Sum zero_result\
    \ = result + zero_sum(level, l0, r0);\n            if (predicate(zero_result))\
    \ {\n                result = zero_result;\n                count += zeros;\n\
    \                l = _zero_count[level] + l1;\n                r = _zero_count[level]\
    \ + r1;\n            } else {\n                l = l0;\n                r = r0;\n\
    \            }\n        }\n\n        int low = 0;\n        int high = r - l;\n\
    \        while (low < high) {\n            int middle = low + (high - low + 1)\
    \ / 2;\n            Sum candidate =\n                result + (_final_prefix[l\
    \ + middle] - _final_prefix[l]);\n            if (predicate(candidate)) {\n  \
    \              low = middle;\n            } else {\n                high = middle\
    \ - 1;\n            }\n        }\n        return count + low;\n    }\n\n    template\
    \ <class Predicate>\n    int max_count_largest(int l, int r, Predicate predicate)\
    \ const {\n        assert(0 <= l && l <= r && r <= _n);\n        assert(predicate(Sum{}));\n\
    \        Sum result{};\n        Sum current_sum = range_sum(l, r);\n        int\
    \ count = 0;\n        for (int level = 0; level < _log; level++) {\n         \
    \   int l1 = _matrix[level].rank1(l);\n            int r1 = _matrix[level].rank1(r);\n\
    \            int l0 = l - l1;\n            int r0 = r - r1;\n            int ones\
    \ = r1 - l1;\n            Sum zero_result = zero_sum(level, l0, r0);\n       \
    \     Sum one_result = current_sum - zero_result;\n            Sum candidate =\
    \ result + one_result;\n            if (predicate(candidate)) {\n            \
    \    result = candidate;\n                count += ones;\n                current_sum\
    \ = zero_result;\n                l = l0;\n                r = r0;\n         \
    \   } else {\n                current_sum = one_result;\n                l = _zero_count[level]\
    \ + l1;\n                r = _zero_count[level] + r1;\n            }\n       \
    \ }\n\n        int low = 0;\n        int high = r - l;\n        while (low < high)\
    \ {\n            int middle = low + (high - low + 1) / 2;\n            Sum candidate\
    \ =\n                result + (_final_prefix[r] - _final_prefix[r - middle]);\n\
    \            if (predicate(candidate)) {\n                low = middle;\n    \
    \        } else {\n                high = middle - 1;\n            }\n       \
    \ }\n        return count + low;\n    }\n};\n\ntemplate <class T, class Weight>\n\
    requires (!std::same_as<T, Weight>)\nWaveletMatrixSum(\n    const std::vector<T>&,\
    \ const std::vector<Weight>&\n) -> WaveletMatrixSum<T, Weight>;\n\n}  // namespace\
    \ ds\n}  // namespace m1une\n\n\n#line 11 \"ds/range_query/static_rectangle_sum.hpp\"\
    \n\nnamespace m1une {\nnamespace ds {\n\ntemplate <class X, class Y = X, class\
    \ Sum = long long>\nclass StaticRectangleSum {\n   public:\n    using x_type =\
    \ X;\n    using y_type = Y;\n    using sum_type = Sum;\n    using weighted_point_type\
    \ = std::tuple<X, Y, Sum>;\n\n   private:\n    detail::StaticRectangleCoordinates<X,\
    \ Y> _coordinates;\n    WaveletMatrixSum<int, Sum> _matrix;\n\n   public:\n  \
    \  StaticRectangleSum() = default;\n\n    explicit StaticRectangleSum(\n     \
    \   const std::vector<weighted_point_type>& points\n    ) {\n        build(points);\n\
    \    }\n\n    StaticRectangleSum(\n        const std::vector<X>& x_coordinates,\n\
    \        const std::vector<Y>& y_coordinates,\n        const std::vector<Sum>&\
    \ weights\n    ) {\n        build(x_coordinates, y_coordinates, weights);\n  \
    \  }\n\n    void build(std::vector<weighted_point_type> points) {\n        auto\
    \ y_rank = _coordinates.build(points);\n        std::vector<Sum> weights;\n  \
    \      weights.reserve(points.size());\n        for (const auto& point : points)\
    \ {\n            weights.push_back(std::get<2>(point));\n        }\n        _matrix\
    \ = WaveletMatrixSum<int, Sum>(y_rank, weights);\n    }\n\n    void build(\n \
    \       const std::vector<X>& x_coordinates,\n        const std::vector<Y>& y_coordinates,\n\
    \        const std::vector<Sum>& weights\n    ) {\n        assert(x_coordinates.size()\
    \ == y_coordinates.size());\n        assert(x_coordinates.size() == weights.size());\n\
    \        std::vector<weighted_point_type> points;\n        points.reserve(x_coordinates.size());\n\
    \        for (int index = 0; index < int(x_coordinates.size()); index++) {\n \
    \           points.emplace_back(\n                x_coordinates[index],\n    \
    \            y_coordinates[index],\n                weights[index]\n         \
    \   );\n        }\n        build(std::move(points));\n    }\n\n    int size()\
    \ const {\n        return _matrix.size();\n    }\n\n    bool empty() const {\n\
    \        return size() == 0;\n    }\n\n    int count(\n        const X& left,\n\
    \        const X& right,\n        const Y& lower,\n        const Y& upper\n  \
    \  ) const {\n        auto [l, r, d, u] = _coordinates.bounds(left, right, lower,\
    \ upper);\n        return _matrix.range_freq(l, r, d, u);\n    }\n\n    Sum sum(\n\
    \        const X& left,\n        const X& right,\n        const Y& lower,\n  \
    \      const Y& upper\n    ) const {\n        auto [l, r, d, u] = _coordinates.bounds(left,\
    \ right, lower, upper);\n        return _matrix.range_sum(l, r, d, u);\n    }\n\
    };\n\n}  // namespace ds\n}  // namespace m1une\n\n\n"
  code: "#ifndef M1UNE_STATIC_RECTANGLE_SUM_HPP\n#define M1UNE_STATIC_RECTANGLE_SUM_HPP\
    \ 1\n\n#include <cassert>\n#include <tuple>\n#include <utility>\n#include <vector>\n\
    \n#include \"../detail/static_rectangle_coordinates.hpp\"\n#include \"../wavelet_matrix/wavelet_matrix_sum.hpp\"\
    \n\nnamespace m1une {\nnamespace ds {\n\ntemplate <class X, class Y = X, class\
    \ Sum = long long>\nclass StaticRectangleSum {\n   public:\n    using x_type =\
    \ X;\n    using y_type = Y;\n    using sum_type = Sum;\n    using weighted_point_type\
    \ = std::tuple<X, Y, Sum>;\n\n   private:\n    detail::StaticRectangleCoordinates<X,\
    \ Y> _coordinates;\n    WaveletMatrixSum<int, Sum> _matrix;\n\n   public:\n  \
    \  StaticRectangleSum() = default;\n\n    explicit StaticRectangleSum(\n     \
    \   const std::vector<weighted_point_type>& points\n    ) {\n        build(points);\n\
    \    }\n\n    StaticRectangleSum(\n        const std::vector<X>& x_coordinates,\n\
    \        const std::vector<Y>& y_coordinates,\n        const std::vector<Sum>&\
    \ weights\n    ) {\n        build(x_coordinates, y_coordinates, weights);\n  \
    \  }\n\n    void build(std::vector<weighted_point_type> points) {\n        auto\
    \ y_rank = _coordinates.build(points);\n        std::vector<Sum> weights;\n  \
    \      weights.reserve(points.size());\n        for (const auto& point : points)\
    \ {\n            weights.push_back(std::get<2>(point));\n        }\n        _matrix\
    \ = WaveletMatrixSum<int, Sum>(y_rank, weights);\n    }\n\n    void build(\n \
    \       const std::vector<X>& x_coordinates,\n        const std::vector<Y>& y_coordinates,\n\
    \        const std::vector<Sum>& weights\n    ) {\n        assert(x_coordinates.size()\
    \ == y_coordinates.size());\n        assert(x_coordinates.size() == weights.size());\n\
    \        std::vector<weighted_point_type> points;\n        points.reserve(x_coordinates.size());\n\
    \        for (int index = 0; index < int(x_coordinates.size()); index++) {\n \
    \           points.emplace_back(\n                x_coordinates[index],\n    \
    \            y_coordinates[index],\n                weights[index]\n         \
    \   );\n        }\n        build(std::move(points));\n    }\n\n    int size()\
    \ const {\n        return _matrix.size();\n    }\n\n    bool empty() const {\n\
    \        return size() == 0;\n    }\n\n    int count(\n        const X& left,\n\
    \        const X& right,\n        const Y& lower,\n        const Y& upper\n  \
    \  ) const {\n        auto [l, r, d, u] = _coordinates.bounds(left, right, lower,\
    \ upper);\n        return _matrix.range_freq(l, r, d, u);\n    }\n\n    Sum sum(\n\
    \        const X& left,\n        const X& right,\n        const Y& lower,\n  \
    \      const Y& upper\n    ) const {\n        auto [l, r, d, u] = _coordinates.bounds(left,\
    \ right, lower, upper);\n        return _matrix.range_sum(l, r, d, u);\n    }\n\
    };\n\n}  // namespace ds\n}  // namespace m1une\n\n#endif  // M1UNE_STATIC_RECTANGLE_SUM_HPP\n"
  dependsOn:
  - ds/detail/static_rectangle_coordinates.hpp
  - ds/wavelet_matrix/wavelet_matrix_sum.hpp
  - ds/detail/wavelet_matrix_bit_vector.hpp
  isVerificationFile: false
  path: ds/range_query/static_rectangle_sum.hpp
  requiredBy: []
  timestamp: '2026-12-24 23:54:53+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/ds/range_query/static_rectangle_sum.test.cpp
documentation_of: ds/range_query/static_rectangle_sum.hpp
layout: document
title: Static Rectangle Sum
---

## Overview

`StaticRectangleSum<X, Y, Sum>` stores an immutable set of weighted points and
returns the point count and total weight inside axis-aligned half-open rectangles:

$$
[x_l,x_r)\times[y_l,y_r).
$$

Points are sorted by their x-coordinate. Y-coordinates are compressed and
queried with a weighted wavelet matrix. Multiple input points may have identical
coordinates. Each contributes one to the count regardless of its weight.
For counts alone, [StaticRectangleCount](https://m1une.github.io/m1une_library/ds/range_query/static_rectangle_count.hpp)
saves memory by omitting weight prefix sums.

## Requirements

`X` and `Y` must provide a strict weak ordering through `<`. `Sum{}` must be the
additive identity, and `Sum` must support addition and subtraction. All weight
sums must fit in `Sum`.

## Interface

```cpp
template <class X, class Y = X, class Sum = long long>
class StaticRectangleSum {
public:
    using x_type = X;
    using y_type = Y;
    using sum_type = Sum;
    using weighted_point_type = std::tuple<X, Y, Sum>;

    StaticRectangleSum();

    explicit StaticRectangleSum(
        const std::vector<weighted_point_type>& points
    );

    StaticRectangleSum(
        const std::vector<X>& x_coordinates,
        const std::vector<Y>& y_coordinates,
        const std::vector<Sum>& weights
    );

    void build(std::vector<weighted_point_type> points);

    void build(
        const std::vector<X>& x_coordinates,
        const std::vector<Y>& y_coordinates,
        const std::vector<Sum>& weights
    );

    int size() const;
    bool empty() const;

    int count(
        const X& left,
        const X& right,
        const Y& lower,
        const Y& upper
    ) const;

    Sum sum(
        const X& left,
        const X& right,
        const Y& lower,
        const Y& upper
    ) const;
};
```

## Operations

| Method | Description | Complexity |
| --- | --- | --- |
| `StaticRectangleSum()` | Constructs an empty structure. | $O(1)$ |
| `explicit StaticRectangleSum(const std::vector<weighted_point_type>& points)` | Builds from `(x, y, weight)` tuples. | $O(N\log N + NB)$ |
| `StaticRectangleSum(const std::vector<X>& xs, const std::vector<Y>& ys, const std::vector<Sum>& weights)` | Builds from parallel coordinate and weight vectors. | $O(N\log N + NB)$ |
| `void build(std::vector<weighted_point_type> points)` | Replaces the stored points. | $O(N\log N + NB)$ |
| `void build(const std::vector<X>& xs, const std::vector<Y>& ys, const std::vector<Sum>& weights)` | Replaces the stored points from parallel vectors. | $O(N\log N + NB)$ |
| `int size() const` | Returns the number of input points, including duplicates. | $O(1)$ |
| `bool empty() const` | Returns whether no points are stored. | $O(1)$ |
| `int count(const X& left, const X& right, const Y& lower, const Y& upper) const` | Returns the point count in `[left,right) x [lower,upper)`. | $O(\log N+B)$ |
| `Sum sum(const X& left, const X& right, const Y& lower, const Y& upper) const` | Returns the weight sum in `[left,right) x [lower,upper)`. | $O(\log N+B)$ |

Let $B$ be the bit width of the largest compressed y-rank, counting at
least one bit in space estimates. Storage takes $O(NB)$ words. Both queries
require `left <= right` and `lower <= upper` and leave the structure unchanged.
Empty rectangles return zero points and weight `Sum{}`.

## Example

<!-- verify-run -->
```cpp
#include "ds/range_query/static_rectangle_sum.hpp"

#include <cassert>
#include <tuple>
#include <vector>

int main() {
    using Query = m1une::ds::StaticRectangleSum<int, int, long long>;
    std::vector<Query::weighted_point_type> points;
    points.emplace_back(1, 2, 5);
    points.emplace_back(3, 4, 7);
    points.emplace_back(1, 2, 11);

    Query query(points);
    assert(query.count(1, 2, 2, 3) == 2);
    assert(query.sum(1, 2, 2, 3) == 16);
    assert(query.sum(0, 4, 0, 5) == 23);
}
```
