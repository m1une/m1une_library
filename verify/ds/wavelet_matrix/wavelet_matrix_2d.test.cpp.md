---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: ds/detail/wavelet_matrix_bit_vector.hpp
    title: ds/detail/wavelet_matrix_bit_vector.hpp
  - icon: ':heavy_check_mark:'
    path: ds/wavelet_matrix/wavelet_matrix_2d.hpp
    title: Wavelet Matrix 2D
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
    PROBLEM: https://judge.yosupo.jp/problem/range_kth_smallest
    links:
    - https://judge.yosupo.jp/problem/range_kth_smallest
  bundledCode: "#line 1 \"verify/ds/wavelet_matrix/wavelet_matrix_2d.test.cpp\"\n\
    #define PROBLEM \"https://judge.yosupo.jp/problem/range_kth_smallest\"\n\n#line\
    \ 1 \"ds/wavelet_matrix/wavelet_matrix_2d.hpp\"\n\n\n\n#include <algorithm>\n\
    #include <bit>\n#include <cassert>\n#include <cstdint>\n#include <utility>\n#include\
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
    \ detail\n}  // namespace ds\n}  // namespace m1une\n\n\n#line 12 \"ds/wavelet_matrix/wavelet_matrix_2d.hpp\"\
    \n\nnamespace m1une {\nnamespace ds {\n\n// A static wavelet matrix for a sequence\
    \ of pairs.\n//\n// Besides the index range, queries can restrict the first component\
    \ and count\n// or select by the second component. This corresponds to orthogonal\
    \ queries in\n// the three dimensions (index, first, second).\ntemplate <class\
    \ X, class Y = X>\nclass WaveletMatrix2D {\n   public:\n    using first_type =\
    \ X;\n    using second_type = Y;\n    using value_type = std::pair<X, Y>;\n\n\
    \   private:\n    using BitVector = detail::WaveletMatrixBitVector;\n\n    class\
    \ RankWaveletMatrix {\n       private:\n        int _n = 0;\n        int _alphabet_size\
    \ = 0;\n        int _log = 0;\n        std::vector<BitVector> _matrix;\n     \
    \   std::vector<int> _zero_count;\n\n        bool bit(int value, int level) const\
    \ {\n            return (value >> (_log - 1 - level)) & 1;\n        }\n\n    \
    \    int count_less(int l, int r, int upper) const {\n            if (upper <=\
    \ 0) return 0;\n            if (upper >= _alphabet_size) return r - l;\n\n   \
    \         int result = 0;\n            for (int level = 0; level < _log; level++)\
    \ {\n                int l1 = _matrix[level].rank1(l);\n                int r1\
    \ = _matrix[level].rank1(r);\n                if (bit(upper, level)) {\n     \
    \               result += (r - l) - (r1 - l1);\n                    l = _zero_count[level]\
    \ + l1;\n                    r = _zero_count[level] + r1;\n                } else\
    \ {\n                    l -= l1;\n                    r -= r1;\n            \
    \    }\n            }\n            return result;\n        }\n\n        void build_owned(std::vector<int>\
    \ current, int alphabet_size) {\n            assert(alphabet_size >= 0);\n   \
    \         _n = int(current.size());\n            _alphabet_size = alphabet_size;\n\
    \            _log = alphabet_size == 0\n                       ? 0\n         \
    \              : std::max(\n                             1,\n                \
    \             int(std::bit_width(unsigned(alphabet_size - 1)))\n             \
    \            );\n\n            _matrix.clear();\n            _matrix.reserve(_log);\n\
    \            _zero_count.assign(_log, 0);\n            std::vector<int> next(_n);\n\
    \            for (int value : current) {\n                assert(0 <= value &&\
    \ value < alphabet_size);\n                (void)value;\n            }\n\n   \
    \         for (int level = 0; level < _log; level++) {\n                _matrix.emplace_back(_n);\n\
    \                BitVector& bit_vector = _matrix.back();\n                int\
    \ shift = _log - 1 - level;\n                int zeros = 0;\n                for\
    \ (int base = 0; base < _n; base += 64) {\n                    int count = std::min(64,\
    \ _n - base);\n                    std::uint64_t word = BitVector::extract_bits(\n\
    \                        current.data() + base,\n                        count,\n\
    \                        shift\n                    );\n                    bit_vector.bits[std::size_t(base)\
    \ >> 6] = word;\n                    zeros += count - std::popcount(word);\n \
    \               }\n                bit_vector.build();\n\n                _zero_count[level]\
    \ = zeros;\n                int zero_position = 0;\n                int one_position\
    \ = zeros;\n                for (int base = 0; base < _n; base += 64) {\n    \
    \                int count = std::min(64, _n - base);\n                    std::uint64_t\
    \ ones =\n                        bit_vector.bits[std::size_t(base) >> 6];\n \
    \                   std::uint64_t valid = count == 64\n                      \
    \                        ? ~std::uint64_t(0)\n                               \
    \               : (std::uint64_t(1) << count) - 1;\n                    std::uint64_t\
    \ zeroes = (~ones) & valid;\n                    while (zeroes != 0) {\n     \
    \                   int offset = std::countr_zero(zeroes);\n                 \
    \       next[zero_position++] = current[base + offset];\n                    \
    \    zeroes &= zeroes - 1;\n                    }\n                    while (ones\
    \ != 0) {\n                        int offset = std::countr_zero(ones);\n    \
    \                    next[one_position++] = current[base + offset];\n        \
    \                ones &= ones - 1;\n                    }\n                }\n\
    \                current.swap(next);\n            }\n        }\n\n       public:\n\
    \        RankWaveletMatrix() = default;\n\n        RankWaveletMatrix(\n      \
    \      const std::vector<int>& values,\n            int alphabet_size\n      \
    \  ) {\n            build(values, alphabet_size);\n        }\n\n        RankWaveletMatrix(\n\
    \            std::vector<int>&& values,\n            int alphabet_size\n     \
    \   ) {\n            build(std::move(values), alphabet_size);\n        }\n\n \
    \       void build(const std::vector<int>& values, int alphabet_size) {\n    \
    \        build_owned(values, alphabet_size);\n        }\n\n        void build(std::vector<int>&&\
    \ values, int alphabet_size) {\n            build_owned(std::move(values), alphabet_size);\n\
    \        }\n\n        int range_freq(int l, int r, int lower, int upper) const\
    \ {\n            assert(0 <= l && l <= r && r <= _n);\n            if (upper <=\
    \ lower) return 0;\n            return count_less(l, r, upper) - count_less(l,\
    \ r, lower);\n        }\n    };\n\n    int _n = 0;\n    int _log = 0;\n    std::vector<value_type>\
    \ _values;\n    std::vector<X> _first_coordinates;\n    std::vector<Y> _second_coordinates;\n\
    \    RankWaveletMatrix _first_matrix;\n    std::vector<BitVector> _matrix;\n \
    \   std::vector<int> _zero_count;\n    std::vector<RankWaveletMatrix> _zero_first_matrix;\n\
    \n    template <class T>\n    static bool equal(const T& first, const T& second)\
    \ {\n        return !(first < second) && !(second < first);\n    }\n\n    template\
    \ <class T>\n    static void sort_unique(std::vector<T>& values) {\n        std::sort(values.begin(),\
    \ values.end());\n        values.erase(\n            std::unique(\n          \
    \      values.begin(),\n                values.end(),\n                [](const\
    \ T& first, const T& second) {\n                    return equal(first, second);\n\
    \                }\n            ),\n            values.end()\n        );\n   \
    \ }\n\n    bool bit(int value, int level) const {\n        return (value >> (_log\
    \ - 1 - level)) & 1;\n    }\n\n    int first_lower_bound(const X& value) const\
    \ {\n        return int(\n            std::lower_bound(\n                _first_coordinates.begin(),\n\
    \                _first_coordinates.end(),\n                value\n          \
    \  ) - _first_coordinates.begin()\n        );\n    }\n\n    int second_lower_bound(const\
    \ Y& value) const {\n        return int(\n            std::lower_bound(\n    \
    \            _second_coordinates.begin(),\n                _second_coordinates.end(),\n\
    \                value\n            ) - _second_coordinates.begin()\n        );\n\
    \    }\n\n    int count_first_rank(\n        int l,\n        int r,\n        int\
    \ first_lower,\n        int first_upper\n    ) const {\n        return _first_matrix.range_freq(l,\
    \ r, first_lower, first_upper);\n    }\n\n    int count_second_less(\n       \
    \ int l,\n        int r,\n        int first_lower,\n        int first_upper,\n\
    \        int second_upper\n    ) const {\n        if (second_upper <= 0) return\
    \ 0;\n        if (second_upper >= int(_second_coordinates.size())) {\n       \
    \     return count_first_rank(l, r, first_lower, first_upper);\n        }\n\n\
    \        int result = 0;\n        for (int level = 0; level < _log; level++) {\n\
    \            int l1 = _matrix[level].rank1(l);\n            int r1 = _matrix[level].rank1(r);\n\
    \            int l0 = l - l1;\n            int r0 = r - r1;\n            if (bit(second_upper,\
    \ level)) {\n                result += _zero_first_matrix[level].range_freq(\n\
    \                    l0,\n                    r0,\n                    first_lower,\n\
    \                    first_upper\n                );\n                l = _zero_count[level]\
    \ + l1;\n                r = _zero_count[level] + r1;\n            } else {\n\
    \                l = l0;\n                r = r0;\n            }\n        }\n\
    \        return result;\n    }\n\n   public:\n    WaveletMatrix2D() = default;\n\
    \n    explicit WaveletMatrix2D(const std::vector<value_type>& values) {\n    \
    \    build(values);\n    }\n\n    explicit WaveletMatrix2D(std::vector<value_type>&&\
    \ values) {\n        build(std::move(values));\n    }\n\n    WaveletMatrix2D(\n\
    \        const std::vector<X>& first,\n        const std::vector<Y>& second\n\
    \    ) {\n        build(first, second);\n    }\n\n    void build(std::vector<value_type>\
    \ values) {\n        _values = std::move(values);\n        _n = int(_values.size());\n\
    \n        _first_coordinates.clear();\n        _second_coordinates.clear();\n\
    \        _first_coordinates.reserve(_n);\n        _second_coordinates.reserve(_n);\n\
    \        for (const auto& value : _values) {\n            _first_coordinates.push_back(value.first);\n\
    \            _second_coordinates.push_back(value.second);\n        }\n       \
    \ sort_unique(_first_coordinates);\n        sort_unique(_second_coordinates);\n\
    \n        if (_n == 0) {\n            _log = 0;\n            _first_matrix = RankWaveletMatrix();\n\
    \            _matrix.clear();\n            _zero_count.clear();\n            _zero_first_matrix.clear();\n\
    \            return;\n        }\n\n        std::vector<int> current_first(_n);\n\
    \        std::vector<int> current_second(_n);\n        std::vector<int> next_first(_n);\n\
    \        std::vector<int> next_second(_n);\n        for (int i = 0; i < _n; i++)\
    \ {\n            current_first[i] = first_lower_bound(_values[i].first);\n   \
    \         current_second[i] = second_lower_bound(_values[i].second);\n       \
    \ }\n\n        int first_size = int(_first_coordinates.size());\n        int second_size\
    \ = int(_second_coordinates.size());\n        _first_matrix.build(current_first,\
    \ first_size);\n        _log = std::max(\n            1,\n            int(std::bit_width(unsigned(second_size\
    \ - 1)))\n        );\n        _matrix.clear();\n        _matrix.reserve(_log);\n\
    \        _zero_count.assign(_log, 0);\n        _zero_first_matrix.clear();\n \
    \       _zero_first_matrix.reserve(_log);\n\n        for (int level = 0; level\
    \ < _log; level++) {\n            _matrix.emplace_back(_n);\n            BitVector&\
    \ bit_vector = _matrix.back();\n            int shift = _log - 1 - level;\n  \
    \          int zeros = 0;\n            for (int base = 0; base < _n; base += 64)\
    \ {\n                int count = std::min(64, _n - base);\n                std::uint64_t\
    \ word = BitVector::extract_bits(\n                    current_second.data() +\
    \ base,\n                    count,\n                    shift\n             \
    \   );\n                bit_vector.bits[std::size_t(base) >> 6] = word;\n    \
    \            zeros += count - std::popcount(word);\n            }\n          \
    \  bit_vector.build();\n\n            _zero_count[level] = zeros;\n          \
    \  int zero_position = 0;\n            int one_position = zeros;\n           \
    \ for (int base = 0; base < _n; base += 64) {\n                int count = std::min(64,\
    \ _n - base);\n                std::uint64_t ones = bit_vector.bits[std::size_t(base)\
    \ >> 6];\n                std::uint64_t valid = count == 64\n                \
    \                          ? ~std::uint64_t(0)\n                             \
    \             : (std::uint64_t(1) << count) - 1;\n                std::uint64_t\
    \ zeroes = (~ones) & valid;\n                while (zeroes != 0) {\n         \
    \           int offset = std::countr_zero(zeroes);\n                    next_first[zero_position]\
    \ = current_first[base + offset];\n                    next_second[zero_position]\
    \ = current_second[base + offset];\n                    zero_position++;\n   \
    \                 zeroes &= zeroes - 1;\n                }\n                while\
    \ (ones != 0) {\n                    int offset = std::countr_zero(ones);\n  \
    \                  next_first[one_position] = current_first[base + offset];\n\
    \                    next_second[one_position] = current_second[base + offset];\n\
    \                    one_position++;\n                    ones &= ones - 1;\n\
    \                }\n            }\n\n            std::vector<int> zero_first(\n\
    \                next_first.begin(),\n                next_first.begin() + zeros\n\
    \            );\n            _zero_first_matrix.emplace_back(std::move(zero_first),\
    \ first_size);\n            current_first.swap(next_first);\n            current_second.swap(next_second);\n\
    \        }\n    }\n\n    void build(\n        const std::vector<X>& first,\n \
    \       const std::vector<Y>& second\n    ) {\n        assert(first.size() ==\
    \ second.size());\n        std::vector<value_type> values;\n        values.reserve(first.size());\n\
    \        for (int i = 0; i < int(first.size()); i++) {\n            values.emplace_back(first[i],\
    \ second[i]);\n        }\n        build(std::move(values));\n    }\n\n    int\
    \ size() const {\n        return _n;\n    }\n\n    bool empty() const {\n    \
    \    return _n == 0;\n    }\n\n    const value_type& access(int p) const {\n \
    \       assert(0 <= p && p < _n);\n        return _values[p];\n    }\n\n    const\
    \ value_type& operator[](int p) const {\n        return access(p);\n    }\n\n\
    \    int count(\n        int l,\n        int r,\n        const X& first_lower,\n\
    \        const X& first_upper,\n        const Y& second_lower,\n        const\
    \ Y& second_upper\n    ) const {\n        assert(0 <= l && l <= r && r <= _n);\n\
    \        assert(!(first_upper < first_lower));\n        assert(!(second_upper\
    \ < second_lower));\n        int first_l = first_lower_bound(first_lower);\n \
    \       int first_r = first_lower_bound(first_upper);\n        int second_l =\
    \ second_lower_bound(second_lower);\n        int second_r = second_lower_bound(second_upper);\n\
    \        return count_second_less(l, r, first_l, first_r, second_r) -\n      \
    \         count_second_less(l, r, first_l, first_r, second_l);\n    }\n\n    Y\
    \ quantile(\n        int l,\n        int r,\n        const X& first_lower,\n \
    \       const X& first_upper,\n        int k\n    ) const {\n        assert(0\
    \ <= l && l <= r && r <= _n);\n        assert(!(first_upper < first_lower));\n\
    \        int first_l = first_lower_bound(first_lower);\n        int first_r =\
    \ first_lower_bound(first_upper);\n        int candidates = count_first_rank(l,\
    \ r, first_l, first_r);\n        assert(0 <= k && k < candidates);\n        (void)candidates;\n\
    \n        int second_rank = 0;\n        for (int level = 0; level < _log; level++)\
    \ {\n            int l1 = _matrix[level].rank1(l);\n            int r1 = _matrix[level].rank1(r);\n\
    \            int l0 = l - l1;\n            int r0 = r - r1;\n            int zeros\
    \ = _zero_first_matrix[level].range_freq(\n                l0,\n             \
    \   r0,\n                first_l,\n                first_r\n            );\n \
    \           if (k < zeros) {\n                l = l0;\n                r = r0;\n\
    \            } else {\n                k -= zeros;\n                second_rank\
    \ |= 1 << (_log - 1 - level);\n                l = _zero_count[level] + l1;\n\
    \                r = _zero_count[level] + r1;\n            }\n        }\n    \
    \    return _second_coordinates[second_rank];\n    }\n};\n\n}  // namespace ds\n\
    }  // namespace m1une\n\n\n#line 4 \"verify/ds/wavelet_matrix/wavelet_matrix_2d.test.cpp\"\
    \n\n#line 1 \"utilities/fast_io.hpp\"\n\n\n\n#line 5 \"utilities/fast_io.hpp\"\
    \n#include <array>\n#include <cerrno>\n#include <charconv>\n#line 9 \"utilities/fast_io.hpp\"\
    \n#include <cstdio>\n#include <cstdlib>\n#line 12 \"utilities/fast_io.hpp\"\n\
    #include <cstring>\n#include <iterator>\n#include <string>\n#include <sys/stat.h>\n\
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
    \ m1une\n\n\n#line 11 \"verify/ds/wavelet_matrix/wavelet_matrix_2d.test.cpp\"\n\
    \nnamespace {\n\nusing Matrix = m1une::ds::WaveletMatrix2D<int, int>;\n\n#ifndef\
    \ NDEBUG\nvoid randomized_test() {\n    Matrix empty;\n    assert(empty.empty());\n\
    \    assert(empty.size() == 0);\n    assert(empty.count(0, 0, -10, 10, -10, 10)\
    \ == 0);\n\n    std::uint64_t state = 20260713;\n    auto random = [&state]()\
    \ {\n        state ^= state << 7;\n        state ^= state >> 9;\n        return\
    \ state;\n    };\n\n    for (int trial = 0; trial < 80; trial++) {\n        int\
    \ n = int(random() % 40);\n        std::vector<Matrix::value_type> values;\n \
    \       std::vector<int> first;\n        std::vector<int> second;\n        values.reserve(n);\n\
    \        first.reserve(n);\n        second.reserve(n);\n        for (int i = 0;\
    \ i < n; i++) {\n            int x = int(random() % 21) - 10;\n            int\
    \ y = int(random() % 21) - 10;\n            values.emplace_back(x, y);\n     \
    \       first.push_back(x);\n            second.push_back(y);\n        }\n\n \
    \       Matrix matrix(values);\n        Matrix parallel(first, second);\n    \
    \    assert(matrix.size() == n);\n        assert(matrix.empty() == (n == 0));\n\
    \        for (int i = 0; i < n; i++) {\n            assert(matrix[i] == values[i]);\n\
    \            assert(parallel.access(i) == values[i]);\n        }\n\n        for\
    \ (int query = 0; query < 150; query++) {\n            int l = int(random() %\
    \ std::uint64_t(n + 1));\n            int r = int(random() % std::uint64_t(n +\
    \ 1));\n            if (r < l) std::swap(l, r);\n            int first_lower =\
    \ int(random() % 31) - 15;\n            int first_upper = int(random() % 31) -\
    \ 15;\n            int second_lower = int(random() % 31) - 15;\n            int\
    \ second_upper = int(random() % 31) - 15;\n            if (first_upper < first_lower)\
    \ {\n                std::swap(first_lower, first_upper);\n            }\n   \
    \         if (second_upper < second_lower) {\n                std::swap(second_lower,\
    \ second_upper);\n            }\n\n            int expected_count = 0;\n     \
    \       std::vector<int> selected;\n            for (int i = l; i < r; i++) {\n\
    \                if (first_lower <= values[i].first &&\n                    values[i].first\
    \ < first_upper) {\n                    selected.push_back(values[i].second);\n\
    \                    if (second_lower <= values[i].second &&\n               \
    \         values[i].second < second_upper) {\n                        expected_count++;\n\
    \                    }\n                }\n            }\n            std::sort(selected.begin(),\
    \ selected.end());\n\n            assert(\n                matrix.count(\n   \
    \                 l,\n                    r,\n                    first_lower,\n\
    \                    first_upper,\n                    second_lower,\n       \
    \             second_upper\n                ) == expected_count\n            );\n\
    \            assert(\n                parallel.count(\n                    l,\n\
    \                    r,\n                    first_lower,\n                  \
    \  first_upper,\n                    second_lower,\n                    second_upper\n\
    \                ) == expected_count\n            );\n            for (int k =\
    \ 0; k < int(selected.size()); k++) {\n                assert(\n             \
    \       matrix.quantile(\n                        l,\n                       \
    \ r,\n                        first_lower,\n                        first_upper,\n\
    \                        k\n                    ) == selected[k]\n           \
    \     );\n            }\n        }\n    }\n\n    std::vector<Matrix::value_type>\
    \ equal_values(20, Matrix::value_type(4, 7));\n    Matrix equal_matrix(equal_values);\n\
    \    assert(equal_matrix.count(3, 18, 4, 5, 7, 8) == 15);\n    assert(equal_matrix.quantile(3,\
    \ 18, 4, 5, 14) == 7);\n}\n#endif\n\n}  // namespace\n\nint main() {\n    m1une::utilities::FastInput\
    \ fast_input;\n    m1une::utilities::FastOutput fast_output;\n\n#ifndef NDEBUG\n\
    \    randomized_test();\n#endif\n    int n, query_count;\n    fast_input >> n\
    \ >> query_count;\n    std::vector<std::pair<int, long long>> values(n);\n   \
    \ for (auto& value : values) {\n        value.first = 0;\n        fast_input >>\
    \ value.second;\n    }\n\n    m1une::ds::WaveletMatrix2D<int, long long> matrix(values);\n\
    \    while (query_count--) {\n        int l, r, k;\n        fast_input >> l >>\
    \ r >> k;\n        fast_output << matrix.quantile(l, r, 0, 1, k) << '\\n';\n \
    \   }\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/range_kth_smallest\"\n\n\
    #include \"../../../ds/wavelet_matrix/wavelet_matrix_2d.hpp\"\n\n#include <algorithm>\n\
    #include <cassert>\n#include <cstdint>\n#include \"../../../utilities/fast_io.hpp\"\
    \n#include <utility>\n#include <vector>\n\nnamespace {\n\nusing Matrix = m1une::ds::WaveletMatrix2D<int,\
    \ int>;\n\n#ifndef NDEBUG\nvoid randomized_test() {\n    Matrix empty;\n    assert(empty.empty());\n\
    \    assert(empty.size() == 0);\n    assert(empty.count(0, 0, -10, 10, -10, 10)\
    \ == 0);\n\n    std::uint64_t state = 20260713;\n    auto random = [&state]()\
    \ {\n        state ^= state << 7;\n        state ^= state >> 9;\n        return\
    \ state;\n    };\n\n    for (int trial = 0; trial < 80; trial++) {\n        int\
    \ n = int(random() % 40);\n        std::vector<Matrix::value_type> values;\n \
    \       std::vector<int> first;\n        std::vector<int> second;\n        values.reserve(n);\n\
    \        first.reserve(n);\n        second.reserve(n);\n        for (int i = 0;\
    \ i < n; i++) {\n            int x = int(random() % 21) - 10;\n            int\
    \ y = int(random() % 21) - 10;\n            values.emplace_back(x, y);\n     \
    \       first.push_back(x);\n            second.push_back(y);\n        }\n\n \
    \       Matrix matrix(values);\n        Matrix parallel(first, second);\n    \
    \    assert(matrix.size() == n);\n        assert(matrix.empty() == (n == 0));\n\
    \        for (int i = 0; i < n; i++) {\n            assert(matrix[i] == values[i]);\n\
    \            assert(parallel.access(i) == values[i]);\n        }\n\n        for\
    \ (int query = 0; query < 150; query++) {\n            int l = int(random() %\
    \ std::uint64_t(n + 1));\n            int r = int(random() % std::uint64_t(n +\
    \ 1));\n            if (r < l) std::swap(l, r);\n            int first_lower =\
    \ int(random() % 31) - 15;\n            int first_upper = int(random() % 31) -\
    \ 15;\n            int second_lower = int(random() % 31) - 15;\n            int\
    \ second_upper = int(random() % 31) - 15;\n            if (first_upper < first_lower)\
    \ {\n                std::swap(first_lower, first_upper);\n            }\n   \
    \         if (second_upper < second_lower) {\n                std::swap(second_lower,\
    \ second_upper);\n            }\n\n            int expected_count = 0;\n     \
    \       std::vector<int> selected;\n            for (int i = l; i < r; i++) {\n\
    \                if (first_lower <= values[i].first &&\n                    values[i].first\
    \ < first_upper) {\n                    selected.push_back(values[i].second);\n\
    \                    if (second_lower <= values[i].second &&\n               \
    \         values[i].second < second_upper) {\n                        expected_count++;\n\
    \                    }\n                }\n            }\n            std::sort(selected.begin(),\
    \ selected.end());\n\n            assert(\n                matrix.count(\n   \
    \                 l,\n                    r,\n                    first_lower,\n\
    \                    first_upper,\n                    second_lower,\n       \
    \             second_upper\n                ) == expected_count\n            );\n\
    \            assert(\n                parallel.count(\n                    l,\n\
    \                    r,\n                    first_lower,\n                  \
    \  first_upper,\n                    second_lower,\n                    second_upper\n\
    \                ) == expected_count\n            );\n            for (int k =\
    \ 0; k < int(selected.size()); k++) {\n                assert(\n             \
    \       matrix.quantile(\n                        l,\n                       \
    \ r,\n                        first_lower,\n                        first_upper,\n\
    \                        k\n                    ) == selected[k]\n           \
    \     );\n            }\n        }\n    }\n\n    std::vector<Matrix::value_type>\
    \ equal_values(20, Matrix::value_type(4, 7));\n    Matrix equal_matrix(equal_values);\n\
    \    assert(equal_matrix.count(3, 18, 4, 5, 7, 8) == 15);\n    assert(equal_matrix.quantile(3,\
    \ 18, 4, 5, 14) == 7);\n}\n#endif\n\n}  // namespace\n\nint main() {\n    m1une::utilities::FastInput\
    \ fast_input;\n    m1une::utilities::FastOutput fast_output;\n\n#ifndef NDEBUG\n\
    \    randomized_test();\n#endif\n    int n, query_count;\n    fast_input >> n\
    \ >> query_count;\n    std::vector<std::pair<int, long long>> values(n);\n   \
    \ for (auto& value : values) {\n        value.first = 0;\n        fast_input >>\
    \ value.second;\n    }\n\n    m1une::ds::WaveletMatrix2D<int, long long> matrix(values);\n\
    \    while (query_count--) {\n        int l, r, k;\n        fast_input >> l >>\
    \ r >> k;\n        fast_output << matrix.quantile(l, r, 0, 1, k) << '\\n';\n \
    \   }\n}\n"
  dependsOn:
  - ds/wavelet_matrix/wavelet_matrix_2d.hpp
  - ds/detail/wavelet_matrix_bit_vector.hpp
  - utilities/fast_io.hpp
  isVerificationFile: true
  path: verify/ds/wavelet_matrix/wavelet_matrix_2d.test.cpp
  requiredBy: []
  timestamp: '2026-12-22 20:41:11+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/ds/wavelet_matrix/wavelet_matrix_2d.test.cpp
layout: document
redirect_from:
- /verify/verify/ds/wavelet_matrix/wavelet_matrix_2d.test.cpp
- /verify/verify/ds/wavelet_matrix/wavelet_matrix_2d.test.cpp.html
title: verify/ds/wavelet_matrix/wavelet_matrix_2d.test.cpp
---
