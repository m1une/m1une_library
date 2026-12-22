---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: ds/detail/wavelet_matrix_bit_vector.hpp
    title: ds/detail/wavelet_matrix_bit_vector.hpp
  - icon: ':heavy_check_mark:'
    path: ds/range_query/range_lis_query.hpp
    title: Static Range LIS Query
  - icon: ':heavy_check_mark:'
    path: ds/wavelet_matrix/wavelet_matrix.hpp
    title: Wavelet Matrix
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
    PROBLEM: https://judge.yosupo.jp/problem/static_range_lis_query
    links:
    - https://judge.yosupo.jp/problem/static_range_lis_query
  bundledCode: "#line 1 \"verify/ds/range_query/range_lis_query.test.cpp\"\n#define\
    \ PROBLEM \"https://judge.yosupo.jp/problem/static_range_lis_query\"\n\n#line\
    \ 1 \"ds/range_query/range_lis_query.hpp\"\n\n\n\n#line 1 \"ds/wavelet_matrix/wavelet_matrix.hpp\"\
    \n\n\n\n#include <algorithm>\n#include <bit>\n#include <cassert>\n#include <concepts>\n\
    #include <cstdint>\n#include <limits>\n#include <optional>\n#include <type_traits>\n\
    #include <utility>\n#include <vector>\n\n#line 1 \"ds/detail/wavelet_matrix_bit_vector.hpp\"\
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
    \    unsigned_type _key_prefix;\n    unsigned_type _min_key;\n    unsigned_type\
    \ _max_key;\n    std::vector<BitVector> _matrix;\n    std::vector<int> _zero_count;\n\
    \n    static unsigned_type encode(T value) {\n        unsigned_type bits;\n  \
    \      if constexpr (std::signed_integral<T>) {\n            bits = std::bit_cast<unsigned_type>(value);\n\
    \        } else {\n            bits = value;\n        }\n        return bits ^\
    \ sign_mask;\n    }\n\n    static T decode(unsigned_type key) {\n        unsigned_type\
    \ bits = key ^ sign_mask;\n        if constexpr (std::signed_integral<T>) {\n\
    \            return std::bit_cast<T>(bits);\n        } else {\n            return\
    \ bits;\n        }\n    }\n\n    bool bit(unsigned_type value, int level) const\
    \ {\n        return (value >> (_log - 1 - level)) & unsigned_type(1);\n    }\n\
    \n    int count_less_encoded(int l, int r, unsigned_type upper) const {\n    \
    \    if (_n == 0 || upper <= _min_key) return 0;\n        if (upper > _max_key)\
    \ return r - l;\n\n        int result = 0;\n        for (int level = 0; level\
    \ < _log; level++) {\n            int l1 = _matrix[level].rank1(l);\n        \
    \    int r1 = _matrix[level].rank1(r);\n            if (bit(upper, level)) {\n\
    \                result += (r - l) - (r1 - l1);\n                l = _zero_count[level]\
    \ + l1;\n                r = _zero_count[level] + r1;\n            } else {\n\
    \                l -= l1;\n                r -= r1;\n            }\n        }\n\
    \        return result;\n    }\n\n   public:\n    WaveletMatrix()\n        : _n(0),\n\
    \          _log(0),\n          _key_prefix(0),\n          _min_key(0),\n     \
    \     _max_key(0) {}\n\n    explicit WaveletMatrix(const std::vector<T>& values)\n\
    \        : _n(int(values.size())),\n          _log(0),\n          _key_prefix(0),\n\
    \          _min_key(0),\n          _max_key(0) {\n        std::vector<unsigned_type>\
    \ current(_n);\n        std::vector<unsigned_type> next(_n);\n        for (int\
    \ i = 0; i < _n; i++) current[i] = encode(values[i]);\n        if (_n == 0) return;\n\
    \n        _min_key = current[0];\n        _max_key = current[0];\n        for\
    \ (unsigned_type key : current) {\n            if (key < _min_key) _min_key =\
    \ key;\n            if (_max_key < key) _max_key = key;\n        }\n        _log\
    \ = int(std::bit_width(unsigned_type(_min_key ^ _max_key)));\n        if (_log\
    \ != value_bit_width) {\n            _key_prefix = unsigned_type((_min_key >>\
    \ _log) << _log);\n        }\n        _zero_count.assign(_log, 0);\n\n       \
    \ _matrix.reserve(_log);\n        for (int level = 0; level < _log; level++) {\n\
    \            _matrix.emplace_back(_n);\n            BitVector& bit_vector = _matrix.back();\n\
    \            int shift = _log - 1 - level;\n            int zeros = 0;\n     \
    \       for (int base = 0; base < _n; base += 64) {\n                int count\
    \ = std::min(64, _n - base);\n                std::uint64_t word = BitVector::extract_bits(\n\
    \                    current.data() + base,\n                    count,\n    \
    \                shift\n                );\n                bit_vector.bits[std::size_t(base)\
    \ >> 6] = word;\n                zeros += count - std::popcount(word);\n     \
    \       }\n            bit_vector.build();\n\n            _zero_count[level] =\
    \ zeros;\n            int zero_pos = 0;\n            int one_pos = zeros;\n  \
    \          for (int base = 0; base < _n; base += 64) {\n                int count\
    \ = std::min(64, _n - base);\n                std::uint64_t ones = bit_vector.bits[std::size_t(base)\
    \ >> 6];\n                std::uint64_t valid = count == 64\n                \
    \                          ? ~std::uint64_t(0)\n                             \
    \             : (std::uint64_t(1) << count) - 1;\n                std::uint64_t\
    \ zeroes = (~ones) & valid;\n                while (zeroes != 0) {\n         \
    \           int offset = std::countr_zero(zeroes);\n                    next[zero_pos++]\
    \ = current[base + offset];\n                    zeroes &= zeroes - 1;\n     \
    \           }\n                while (ones != 0) {\n                    int offset\
    \ = std::countr_zero(ones);\n                    next[one_pos++] = current[base\
    \ + offset];\n                    ones &= ones - 1;\n                }\n     \
    \       }\n            current.swap(next);\n        }\n    }\n\n    int size()\
    \ const {\n        return _n;\n    }\n\n    bool empty() const {\n        return\
    \ _n == 0;\n    }\n\n    T access(int p) const {\n        assert(0 <= p && p <\
    \ _n);\n        unsigned_type key = _key_prefix;\n        for (int level = 0;\
    \ level < _log; level++) {\n            int ones_before = _matrix[level].rank1(p);\n\
    \            bool one = _matrix[level].get(p);\n            if (one) {\n     \
    \           key |= unsigned_type(1) << (_log - 1 - level);\n                p\
    \ = _zero_count[level] + ones_before;\n            } else {\n                p\
    \ -= ones_before;\n            }\n        }\n        return decode(key);\n   \
    \ }\n\n    T operator[](int p) const {\n        return access(p);\n    }\n\n \
    \   int rank(T value, int r) const {\n        assert(0 <= r && r <= _n);\n   \
    \     return rank(value, 0, r);\n    }\n\n    int rank(T value, int l, int r)\
    \ const {\n        assert(0 <= l && l <= r && r <= _n);\n        unsigned_type\
    \ key = encode(value);\n        if (_n == 0 || key < _min_key || _max_key < key)\
    \ return 0;\n        for (int level = 0; level < _log; level++) {\n          \
    \  int l1 = _matrix[level].rank1(l);\n            int r1 = _matrix[level].rank1(r);\n\
    \            if (bit(key, level)) {\n                l = _zero_count[level] +\
    \ l1;\n                r = _zero_count[level] + r1;\n            } else {\n  \
    \              l -= l1;\n                r -= r1;\n            }\n        }\n\
    \        return r - l;\n    }\n\n    T kth_smallest(int l, int r, int k) const\
    \ {\n        assert(0 <= l && l <= r && r <= _n);\n        assert(0 <= k && k\
    \ < r - l);\n        unsigned_type key = _key_prefix;\n        for (int level\
    \ = 0; level < _log; level++) {\n            int l1 = _matrix[level].rank1(l);\n\
    \            int r1 = _matrix[level].rank1(r);\n            int l0 = l - l1;\n\
    \            int r0 = r - r1;\n            int zeros = r0 - l0;\n            if\
    \ (k < zeros) {\n                l = l0;\n                r = r0;\n          \
    \  } else {\n                k -= zeros;\n                key |= unsigned_type(1)\
    \ << (_log - 1 - level);\n                l = _zero_count[level] + l1;\n     \
    \           r = _zero_count[level] + r1;\n            }\n        }\n        return\
    \ decode(key);\n    }\n\n    T kth_largest(int l, int r, int k) const {\n    \
    \    assert(0 <= l && l <= r && r <= _n);\n        assert(0 <= k && k < r - l);\n\
    \        return kth_smallest(l, r, r - l - 1 - k);\n    }\n\n    int range_freq(int\
    \ l, int r, T upper) const {\n        assert(0 <= l && l <= r && r <= _n);\n \
    \       return count_less_encoded(l, r, encode(upper));\n    }\n\n    int range_freq(int\
    \ l, int r, T lower, T upper) const {\n        assert(0 <= l && l <= r && r <=\
    \ _n);\n        if (upper <= lower) return 0;\n        return range_freq(l, r,\
    \ upper) - range_freq(l, r, lower);\n    }\n\n    std::optional<T> prev_value(int\
    \ l, int r, T upper) const {\n        assert(0 <= l && l <= r && r <= _n);\n \
    \       int count = range_freq(l, r, upper);\n        if (count == 0) return std::nullopt;\n\
    \        return kth_smallest(l, r, count - 1);\n    }\n\n    std::optional<T>\
    \ next_value(int l, int r, T lower) const {\n        assert(0 <= l && l <= r &&\
    \ r <= _n);\n        int count = range_freq(l, r, lower);\n        if (count ==\
    \ r - l) return std::nullopt;\n        return kth_smallest(l, r, count);\n   \
    \ }\n};\n\n}  // namespace ds\n}  // namespace m1une\n\n\n#line 5 \"ds/range_query/range_lis_query.hpp\"\
    \n\n#line 8 \"ds/range_query/range_lis_query.hpp\"\n#include <numeric>\n#line\
    \ 11 \"ds/range_query/range_lis_query.hpp\"\n\nnamespace m1une {\nnamespace ds\
    \ {\n\nnamespace range_lis_query_internal {\n\nconstexpr int none = -1;\nusing\
    \ Permutation = std::vector<int>;\nusing Iterator = Permutation::iterator;\n\n\
    inline Permutation inverse(const Permutation& permutation) {\n    int n = int(permutation.size());\n\
    \    Permutation result(n, none);\n    for (int i = 0; i < n; i++) {\n       \
    \ if (permutation[i] != none) result[permutation[i]] = i;\n    }\n    return result;\n\
    }\n\n// Distance multiplication of two unit-Monge matrices, represented by their\n\
    // permutations. `workspace` must have the size used by subunit_monge_product.\n\
    inline void unit_monge_product(\n    int n,\n    Iterator workspace,\n    Iterator\
    \ first,\n    Iterator second\n) {\n    if (n == 1) {\n        workspace[0] =\
    \ 0;\n        return;\n    }\n\n    Iterator result_row = workspace;\n    workspace\
    \ += n;\n    Iterator result_column = workspace;\n    workspace += n;\n\n    auto\
    \ map_half = [=](int length, const auto& belongs, const auto& map) {\n       \
    \ Iterator first_half = workspace;\n        Iterator first_position = workspace\
    \ + length;\n        Iterator second_half = workspace + 2 * length;\n        Iterator\
    \ second_position = workspace + 3 * length;\n\n        auto split = [=](Iterator\
    \ source, Iterator half, Iterator position) {\n            for (int i = 0; i <\
    \ n; i++) {\n                if (belongs(source[i])) {\n                    *half++\
    \ = map(source[i]);\n                    *position++ = i;\n                }\n\
    \            }\n        };\n        split(first, first_half, first_position);\n\
    \        split(second, second_half, second_position);\n\n        Iterator product\
    \ = workspace + 4 * length;\n        unit_monge_product(\n            length,\n\
    \            product,\n            first_half,\n            second_half\n    \
    \    );\n        for (int i = 0; i < length; i++) {\n            int row = first_position[i];\n\
    \            int column = second_position[product[i]];\n            result_row[row]\
    \ = column;\n            result_column[column] = row;\n        }\n    };\n\n \
    \   int middle = n / 2;\n    map_half(\n        middle,\n        [middle](int\
    \ value) { return value < middle; },\n        [](int value) { return value; }\n\
    \    );\n    map_half(\n        n - middle,\n        [middle](int value) { return\
    \ value >= middle; },\n        [middle](int value) { return value - middle; }\n\
    \    );\n\n    struct DiagonalIterator {\n        int delta = 0;\n        int\
    \ column = 0;\n    };\n\n    int row = n;\n    auto move_right = [&](DiagonalIterator&\
    \ iterator) {\n        if (second[iterator.column] < middle) {\n            if\
    \ (result_column[iterator.column] >= row) iterator.delta++;\n        } else {\n\
    \            if (result_column[iterator.column] < row) iterator.delta++;\n   \
    \     }\n        iterator.column++;\n    };\n    auto move_up = [&](DiagonalIterator&\
    \ iterator) {\n        if (first[row] < middle) {\n            if (result_row[row]\
    \ >= iterator.column) iterator.delta--;\n        } else {\n            if (result_row[row]\
    \ < iterator.column) iterator.delta--;\n        }\n    };\n\n    DiagonalIterator\
    \ negative;\n    DiagonalIterator positive;\n    while (row != 0) {\n        while\
    \ (positive.column != n) {\n            DiagonalIterator next = positive;\n  \
    \          move_right(next);\n            if (next.delta != 0) break;\n      \
    \      positive = next;\n        }\n        row--;\n        move_up(negative);\n\
    \        move_up(positive);\n        while (negative.delta != 0) move_right(negative);\n\
    \        if (negative.column > positive.column) {\n            result_row[row]\
    \ = positive.column;\n        }\n    }\n}\n\ninline int workspace_size(int n)\
    \ {\n    int result = 1;\n    while (n > 1) {\n        result += 2 * n;\n    \
    \    n = (n + 1) / 2;\n        result += 4 * n;\n    }\n    return result;\n}\n\
    \ninline Permutation subunit_monge_product(\n    Permutation first,\n    Permutation\
    \ second\n) {\n    int n = int(first.size());\n    Permutation first_inverse =\
    \ inverse(first);\n    Permutation second_inverse = inverse(second);\n    std::swap(second,\
    \ second_inverse);\n\n    Permutation first_map;\n    Permutation second_map;\n\
    \    for (int i = n - 1; i >= 0; i--) {\n        if (first[i] != none) {\n   \
    \         first_map.push_back(i);\n            first[n - int(first_map.size())]\
    \ = first[i];\n        }\n    }\n    std::reverse(first_map.begin(), first_map.end());\n\
    \n    int missing = 0;\n    for (int i = 0; i < n; i++) {\n        if (first_inverse[i]\
    \ == none) first[missing++] = i;\n    }\n    for (int i = 0; i < n; i++) {\n \
    \       if (second[i] != none) {\n            second[int(second_map.size())] =\
    \ second[i];\n            second_map.push_back(i);\n        }\n    }\n    missing\
    \ = int(second_map.size());\n    for (int i = 0; i < n; i++) {\n        if (second_inverse[i]\
    \ == none) second[missing++] = i;\n    }\n\n    Permutation workspace(workspace_size(n));\n\
    \    unit_monge_product(\n        n,\n        workspace.begin(),\n        first.begin(),\n\
    \        second.begin()\n    );\n\n    Permutation result(n, none);\n    int first_count\
    \ = int(first_map.size());\n    int second_count = int(second_map.size());\n \
    \   for (int i = 0; i < first_count; i++) {\n        int mapped = workspace[n\
    \ - first_count + i];\n        if (mapped < second_count) {\n            result[first_map[i]]\
    \ = second_map[mapped];\n        }\n    }\n    return result;\n}\n\ninline Permutation\
    \ seaweed_doubling(const Permutation& permutation) {\n    int n = int(permutation.size());\n\
    \    if (n == 1) return Permutation(1, none);\n\n    int middle = n / 2;\n   \
    \ Permutation lower;\n    Permutation upper;\n    Permutation lower_map;\n   \
    \ Permutation upper_map;\n    for (int i = 0; i < n; i++) {\n        int value\
    \ = permutation[i];\n        if (value < middle) {\n            lower.push_back(value);\n\
    \            lower_map.push_back(i);\n        } else {\n            upper.push_back(value\
    \ - middle);\n            upper_map.push_back(i);\n        }\n    }\n\n    lower\
    \ = seaweed_doubling(lower);\n    upper = seaweed_doubling(upper);\n    Permutation\
    \ lower_padded(n);\n    Permutation upper_padded(n);\n    std::iota(lower_padded.begin(),\
    \ lower_padded.end(), 0);\n    std::iota(upper_padded.begin(), upper_padded.end(),\
    \ 0);\n\n    for (int i = 0; i < middle; i++) {\n        lower_padded[lower_map[i]]\
    \ =\n            lower[i] == none ? none : lower_map[lower[i]];\n    }\n    for\
    \ (int i = 0; middle + i < n; i++) {\n        upper_padded[upper_map[i]] =\n \
    \           upper[i] == none ? none : upper_map[upper[i]];\n    }\n    return\
    \ subunit_monge_product(\n        std::move(lower_padded),\n        std::move(upper_padded)\n\
    \    );\n}\n\ntemplate <class T>\nPermutation make_permutation(const std::vector<T>&\
    \ values) {\n    int n = int(values.size());\n    Permutation order(n);\n    std::iota(order.begin(),\
    \ order.end(), 0);\n    std::sort(order.begin(), order.end(), [&](int first, int\
    \ second) {\n        if (values[first] < values[second]) return true;\n      \
    \  if (values[second] < values[first]) return false;\n        return first > second;\n\
    \    });\n\n    Permutation permutation(n);\n    for (int rank = 0; rank < n;\
    \ rank++) {\n        permutation[order[rank]] = rank;\n    }\n    return permutation;\n\
    }\n\n}  // namespace range_lis_query_internal\n\n// Static strict-LIS lengths\
    \ for arbitrary subarrays.\ntemplate <class T>\nstruct RangeLisQuery {\n   private:\n\
    \    int _n;\n    WaveletMatrix<int> _seaweed;\n\n   public:\n    RangeLisQuery()\
    \ : _n(0), _seaweed() {}\n\n    explicit RangeLisQuery(const std::vector<T>& values)\n\
    \        : _n(int(values.size())), _seaweed() {\n        if (_n == 0) return;\n\
    \        std::vector<int> row = range_lis_query_internal::seaweed_doubling(\n\
    \            range_lis_query_internal::make_permutation(values)\n        );\n\
    \        for (int& value : row) {\n            if (value == range_lis_query_internal::none)\
    \ value = _n;\n        }\n        _seaweed = WaveletMatrix<int>(row);\n    }\n\
    \n    int size() const {\n        return _n;\n    }\n\n    bool empty() const\
    \ {\n        return _n == 0;\n    }\n\n    // Returns the strict LIS length of\
    \ values[left, right).\n    int query(int left, int right) const {\n        assert(0\
    \ <= left && left <= right && right <= _n);\n        if (left == right) return\
    \ 0;\n        return right - left - _seaweed.range_freq(left, _n, right);\n  \
    \  }\n\n    int lis_length(int left, int right) const {\n        return query(left,\
    \ right);\n    }\n};\n\n}  // namespace ds\n}  // namespace m1une\n\n\n#line 1\
    \ \"utilities/fast_io.hpp\"\n\n\n\n#line 5 \"utilities/fast_io.hpp\"\n#include\
    \ <array>\n#include <cerrno>\n#include <charconv>\n#line 9 \"utilities/fast_io.hpp\"\
    \n#include <cstdio>\n#include <cstdlib>\n#line 12 \"utilities/fast_io.hpp\"\n\
    #include <cstring>\n#include <iterator>\n#include <string>\n#include <sys/stat.h>\n\
    #line 18 \"utilities/fast_io.hpp\"\n#include <unistd.h>\n#line 20 \"utilities/fast_io.hpp\"\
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
    \ m1une\n\n\n#line 5 \"verify/ds/range_query/range_lis_query.test.cpp\"\n\n#line\
    \ 10 \"verify/ds/range_query/range_lis_query.test.cpp\"\n\nnamespace {\n\nint\
    \ brute(const std::vector<int>& values, int left, int right) {\n    std::vector<int>\
    \ tails;\n    for (int i = left; i < right; i++) {\n        auto position = std::lower_bound(\n\
    \            tails.begin(),\n            tails.end(),\n            values[i]\n\
    \        );\n        if (position == tails.end()) {\n            tails.push_back(values[i]);\n\
    \        } else {\n            *position = values[i];\n        }\n    }\n    return\
    \ int(tails.size());\n}\n\nvoid test_randomized() {\n    m1une::ds::RangeLisQuery<int>\
    \ empty(std::vector<int>{});\n    assert(empty.empty());\n    assert(empty.query(0,\
    \ 0) == 0);\n\n    std::uint64_t state = 3141592653ULL;\n    auto random = [&]()\
    \ {\n        state ^= state << 7;\n        state ^= state >> 9;\n        return\
    \ state;\n    };\n\n    for (int trial = 0; trial < 500; trial++) {\n        int\
    \ n = int(random() % 36);\n        std::vector<int> values(n);\n        for (int&\
    \ value : values) value = int(random() % 11) - 5;\n        m1une::ds::RangeLisQuery<int>\
    \ structure(values);\n        assert(structure.size() == n);\n        assert(structure.empty()\
    \ == (n == 0));\n\n        for (int left = 0; left <= n; left++) {\n         \
    \   for (int right = left; right <= n; right++) {\n                int expected\
    \ = brute(values, left, right);\n                assert(structure.query(left,\
    \ right) == expected);\n                assert(structure.lis_length(left, right)\
    \ == expected);\n            }\n        }\n    }\n}\n\n}  // namespace\n\nint\
    \ main() {\n    test_randomized();\n\n    m1une::utilities::FastInput input;\n\
    \    m1une::utilities::FastOutput output;\n\n    int n = 0, query_count = 0;\n\
    \    input.read(n, query_count);\n    std::vector<int> permutation(n);\n    for\
    \ (int& value : permutation) input.read(value);\n\n    m1une::ds::RangeLisQuery<int>\
    \ structure(permutation);\n    while (query_count--) {\n        int left = 0,\
    \ right = 0;\n        input.read(left, right);\n        output.println(structure.query(left,\
    \ right));\n    }\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/static_range_lis_query\"\
    \n\n#include \"../../../ds/range_query/range_lis_query.hpp\"\n#include \"../../../utilities/fast_io.hpp\"\
    \n\n#include <algorithm>\n#include <cassert>\n#include <cstdint>\n#include <vector>\n\
    \nnamespace {\n\nint brute(const std::vector<int>& values, int left, int right)\
    \ {\n    std::vector<int> tails;\n    for (int i = left; i < right; i++) {\n \
    \       auto position = std::lower_bound(\n            tails.begin(),\n      \
    \      tails.end(),\n            values[i]\n        );\n        if (position ==\
    \ tails.end()) {\n            tails.push_back(values[i]);\n        } else {\n\
    \            *position = values[i];\n        }\n    }\n    return int(tails.size());\n\
    }\n\nvoid test_randomized() {\n    m1une::ds::RangeLisQuery<int> empty(std::vector<int>{});\n\
    \    assert(empty.empty());\n    assert(empty.query(0, 0) == 0);\n\n    std::uint64_t\
    \ state = 3141592653ULL;\n    auto random = [&]() {\n        state ^= state <<\
    \ 7;\n        state ^= state >> 9;\n        return state;\n    };\n\n    for (int\
    \ trial = 0; trial < 500; trial++) {\n        int n = int(random() % 36);\n  \
    \      std::vector<int> values(n);\n        for (int& value : values) value =\
    \ int(random() % 11) - 5;\n        m1une::ds::RangeLisQuery<int> structure(values);\n\
    \        assert(structure.size() == n);\n        assert(structure.empty() == (n\
    \ == 0));\n\n        for (int left = 0; left <= n; left++) {\n            for\
    \ (int right = left; right <= n; right++) {\n                int expected = brute(values,\
    \ left, right);\n                assert(structure.query(left, right) == expected);\n\
    \                assert(structure.lis_length(left, right) == expected);\n    \
    \        }\n        }\n    }\n}\n\n}  // namespace\n\nint main() {\n    test_randomized();\n\
    \n    m1une::utilities::FastInput input;\n    m1une::utilities::FastOutput output;\n\
    \n    int n = 0, query_count = 0;\n    input.read(n, query_count);\n    std::vector<int>\
    \ permutation(n);\n    for (int& value : permutation) input.read(value);\n\n \
    \   m1une::ds::RangeLisQuery<int> structure(permutation);\n    while (query_count--)\
    \ {\n        int left = 0, right = 0;\n        input.read(left, right);\n    \
    \    output.println(structure.query(left, right));\n    }\n}\n"
  dependsOn:
  - ds/range_query/range_lis_query.hpp
  - ds/wavelet_matrix/wavelet_matrix.hpp
  - ds/detail/wavelet_matrix_bit_vector.hpp
  - utilities/fast_io.hpp
  isVerificationFile: true
  path: verify/ds/range_query/range_lis_query.test.cpp
  requiredBy: []
  timestamp: '2026-12-22 20:41:11+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/ds/range_query/range_lis_query.test.cpp
layout: document
redirect_from:
- /verify/verify/ds/range_query/range_lis_query.test.cpp
- /verify/verify/ds/range_query/range_lis_query.test.cpp.html
title: verify/ds/range_query/range_lis_query.test.cpp
---
