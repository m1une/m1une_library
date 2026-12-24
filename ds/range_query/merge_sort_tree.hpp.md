---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: ds/detail/wavelet_matrix_bit_vector.hpp
    title: ds/detail/wavelet_matrix_bit_vector.hpp
  _extendedRequiredBy: []
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/ds/range_query/merge_sort_tree.test.cpp
    title: verify/ds/range_query/merge_sort_tree.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/ds/range_query/merge_sort_tree_sum.test.cpp
    title: verify/ds/range_query/merge_sort_tree_sum.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 1 \"ds/range_query/merge_sort_tree.hpp\"\n\n\n\n#include <algorithm>\n\
    #include <cassert>\n#include <concepts>\n#include <cstddef>\n#include <cstdint>\n\
    #include <iterator>\n#include <limits>\n#include <optional>\n#include <type_traits>\n\
    #include <utility>\n#include <vector>\n\n#line 1 \"ds/detail/wavelet_matrix_bit_vector.hpp\"\
    \n\n\n\n#include <bit>\n#line 8 \"ds/detail/wavelet_matrix_bit_vector.hpp\"\n\n\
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
    \ detail\n}  // namespace ds\n}  // namespace m1une\n\n\n#line 17 \"ds/range_query/merge_sort_tree.hpp\"\
    \n\nnamespace m1une {\nnamespace ds {\n\n// Static range counting, sums, and order\
    \ statistics for arbitrary ordered values.\ntemplate <class T, class Sum = std::conditional_t<std::is_integral_v<T>\
    \ && (sizeof(T) <= 4), long long, T>>\nclass MergeSortTree {\n   private:\n  \
    \  static constexpr bool supports_sum = requires(Sum left, Sum right, const T&\
    \ value) {\n        Sum{};\n        static_cast<Sum>(value);\n        { left +\
    \ right } -> std::convertible_to<Sum>;\n        { left - right } -> std::convertible_to<Sum>;\n\
    \    };\n\n    // Each level consists of consecutive sorted runs of the same width,\n\
    \    // with a possibly shorter final run. Level zero is the original input.\n\
    \    using StoredSum = std::conditional_t<supports_sum, Sum, unsigned char>;\n\
    \    using Iterator = typename std::vector<T>::const_iterator;\n    struct Level\
    \ {\n        std::vector<T> values;\n        std::vector<StoredSum> prefix;\n\
    \        detail::WaveletMatrixBitVector from_right;\n    };\n\n    struct Node\
    \ {\n        const Level& level;\n        int offset, length;\n\n        Iterator\
    \ begin() const { return level.values.begin() + offset; }\n\n        // Inclusive\
    \ prefixes restart at each run, with no extra zero slot.\n        Sum prefix(int\
    \ count) const requires(supports_sum) {\n            if (count == 0) return Sum{};\n\
    \            if (length == 1) return static_cast<Sum>(level.values[offset]);\n\
    \            return level.prefix[offset + count - 1];\n        }\n    };\n\n \
    \   int _n;\n    std::vector<Level> _levels;\n    std::vector<T> _sorted_values;\n\
    \    std::vector<StoredSum> _original_prefix_sum;\n\n    int lower_rank(const\
    \ T& value) const {\n        const auto& row = _levels.back().values;\n      \
    \  return int(std::lower_bound(row.begin(), row.end(), value) - row.begin());\n\
    \    }\n\n    int upper_rank(const T& value) const {\n        const auto& row\
    \ = _levels.back().values;\n        return int(std::upper_bound(row.begin(), row.end(),\
    \ value) - row.begin());\n    }\n\n    // [lo, hi) is a slice of the current sorted\
    \ run. Rank on the merge\n    // bits maps it to both children without another\
    \ binary search.\n    template <class Callback>\n    void visit(int left, int\
    \ right, int lo, int hi, Callback callback) const {\n        if (left == right\
    \ || lo == hi) return;\n        auto descend = [&](auto&& self, int h, int start,\
    \ int end, int a, int b) -> void {\n            if (a == b) return;\n        \
    \    const auto& row = _levels[h];\n            if (left <= start && end <= right)\
    \ {\n                callback(Node{row, start, end - start}, a, b);\n        \
    \        return;\n            }\n            int mid = start + (1 << (h - 1));\n\
    \            // Earlier runs are complete, so exactly start/2 bits are set.\n\
    \            int ra = a == 0 ? 0 : row.from_right.rank1(start + a) - start / 2;\n\
    \            int rb = row.from_right.rank1(start + b) - start / 2;\n         \
    \   if (left < mid) self(self, h - 1, start, std::min(mid, end), a - ra, b - rb);\n\
    \            if (mid < right) self(self, h - 1, mid, end, ra, rb);\n        };\n\
    \        descend(descend, int(_levels.size()) - 1, 0, _n, lo, hi);\n    }\n\n\
    \    int count_slice(int left, int right, int lo, int hi) const {\n        int\
    \ result = 0;\n        visit(left, right, lo, hi, [&](const Node&, int a, int\
    \ b) { result += b - a; });\n        return result;\n    }\n\n    Sum sum_slice(int\
    \ left, int right, int lo, int hi) const requires(supports_sum) {\n        Sum\
    \ result{};\n        visit(left, right, lo, hi, [&](const Node& node, int a, int\
    \ b) {\n            result = result + (node.prefix(b) - node.prefix(a));\n   \
    \     });\n        return result;\n    }\n\n    static bool equivalent(const T&\
    \ left, const T& right) {\n        return !(left < right) && !(right < left);\n\
    \    }\n\n   public:\n    MergeSortTree() : MergeSortTree(std::vector<T>()) {}\n\
    \n    explicit MergeSortTree(const std::vector<T>& values) : _n(int(values.size()))\
    \ {\n        assert(values.size() <= std::size_t(std::numeric_limits<int>::max()));\n\
    \        if constexpr (supports_sum) {\n            _original_prefix_sum.reserve(values.size()\
    \ + 1);\n            _original_prefix_sum.push_back(Sum{});\n            for (const\
    \ T& value : values) {\n                _original_prefix_sum.push_back(_original_prefix_sum.back()\
    \ + static_cast<Sum>(value));\n            }\n        }\n\n        const std::size_t\
    \ n = values.size();\n        // Singletons use the input values directly for\
    \ filtered sums.\n        _levels.push_back(Level{values, {}, {}});\n        for\
    \ (std::size_t half = 1; half < n; half *= 2) {\n            const auto width\
    \ = 2 * half;\n            auto& row = _levels.emplace_back();\n            const\
    \ auto& prev = _levels[_levels.size() - 2].values;\n            row.values.reserve(n);\n\
    \            row.from_right = detail::WaveletMatrixBitVector(_n);\n          \
    \  for (std::size_t start = 0; start < n; start += width) {\n                std::size_t\
    \ mid = std::min(n, start + half), end = std::min(n, start + width);\n       \
    \         std::size_t a = start, b = mid;\n                for (std::size_t i\
    \ = start; i < end; ++i) {\n                    if (a == mid || (b < end && prev[b]\
    \ < prev[a])) {\n                        row.from_right.bits[i >> 6] |= std::uint64_t(1)\
    \ << (i & 63);\n                        row.values.push_back(prev[b++]);\n   \
    \                 } else {\n                        row.values.push_back(prev[a++]);\n\
    \                    }\n                }\n            }\n            row.from_right.build();\n\
    \            if constexpr (supports_sum) {\n                row.prefix.reserve(n);\n\
    \                for (std::size_t start = 0; start < n; start += width) {\n  \
    \                  Sum total{};\n                    const auto last = std::min(n,\
    \ start + width);\n                    for (std::size_t i = start; i < last; ++i)\
    \ {\n                        total = total + static_cast<Sum>(row.values[i]);\n\
    \                        row.prefix.push_back(total);\n                    }\n\
    \                }\n            }\n        }\n        const auto& sorted = _levels.back().values;\n\
    \        std::unique_copy(sorted.begin(), sorted.end(), std::back_inserter(_sorted_values),\
    \ equivalent);\n    }\n\n    int size() const {\n        return _n;\n    }\n\n\
    \    bool empty() const {\n        return _n == 0;\n    }\n\n    typename std::vector<T>::const_reference\
    \ get(int position) const {\n        assert(0 <= position && position < _n);\n\
    \        return _levels.front().values[position];\n    }\n\n    typename std::vector<T>::const_reference\
    \ operator[](int position) const {\n        return get(position);\n    }\n\n \
    \   int count_less(int left, int right, const T& upper) const {\n        assert(0\
    \ <= left && left <= right && right <= _n);\n        return count_slice(left,\
    \ right, 0, lower_rank(upper));\n    }\n\n    int count_less_equal(int left, int\
    \ right, const T& upper) const {\n        assert(0 <= left && left <= right &&\
    \ right <= _n);\n        return count_slice(left, right, 0, upper_rank(upper));\n\
    \    }\n\n    int count(int left, int right, const T& value) const {\n       \
    \ assert(0 <= left && left <= right && right <= _n);\n        return count_slice(left,\
    \ right, lower_rank(value), upper_rank(value));\n    }\n\n    int count(int left,\
    \ int right, const T& lower, const T& upper) const {\n        assert(0 <= left\
    \ && left <= right && right <= _n);\n        if (!(lower < upper)) return 0;\n\
    \        return count_slice(left, right, lower_rank(lower), lower_rank(upper));\n\
    \    }\n\n    Sum range_sum(int left, int right) const requires(supports_sum)\
    \ {\n        assert(0 <= left && left <= right && right <= _n);\n        return\
    \ _original_prefix_sum[right] - _original_prefix_sum[left];\n    }\n\n    Sum\
    \ sum_less(int left, int right, const T& upper) const requires(supports_sum) {\n\
    \        assert(0 <= left && left <= right && right <= _n);\n        return sum_slice(left,\
    \ right, 0, lower_rank(upper));\n    }\n\n    Sum sum_less_equal(int left, int\
    \ right, const T& upper) const requires(supports_sum) {\n        assert(0 <= left\
    \ && left <= right && right <= _n);\n        return sum_slice(left, right, 0,\
    \ upper_rank(upper));\n    }\n\n    Sum sum(int left, int right, const T& value)\
    \ const requires(supports_sum) {\n        assert(0 <= left && left <= right &&\
    \ right <= _n);\n        return sum_slice(left, right, lower_rank(value), upper_rank(value));\n\
    \    }\n\n    Sum sum(int left, int right, const T& lower, const T& upper) const\n\
    \        requires(supports_sum) {\n        assert(0 <= left && left <= right &&\
    \ right <= _n);\n        if (!(lower < upper)) return Sum{};\n        return sum_slice(left,\
    \ right, lower_rank(lower), lower_rank(upper));\n    }\n\n    T kth_smallest(int\
    \ left, int right, int k) const {\n        assert(0 <= left && left <= right &&\
    \ right <= _n);\n        assert(0 <= k && k < right - left);\n        int low\
    \ = 0;\n        int high = int(_sorted_values.size()) - 1;\n        while (low\
    \ < high) {\n            int middle = low + (high - low) / 2;\n            if\
    \ (count_less_equal(left, right, _sorted_values[middle]) > k) {\n            \
    \    high = middle;\n            } else {\n                low = middle + 1;\n\
    \            }\n        }\n        return _sorted_values[low];\n    }\n\n    T\
    \ kth_largest(int left, int right, int k) const {\n        assert(0 <= left &&\
    \ left <= right && right <= _n);\n        assert(0 <= k && k < right - left);\n\
    \        return kth_smallest(left, right, right - left - 1 - k);\n    }\n\n  \
    \  std::optional<T> prev_value(int left, int right, const T& upper) const {\n\
    \        assert(0 <= left && left <= right && right <= _n);\n        std::optional<T>\
    \ result;\n        visit(left, right, 0, lower_rank(upper), [&](const Node& node,\
    \ int, int b) {\n            auto iterator = node.begin() + b - 1;\n         \
    \   if (!result || *result < *iterator) result = *iterator;\n        });\n   \
    \     return result;\n    }\n\n    std::optional<T> next_value(int left, int right,\
    \ const T& lower) const {\n        assert(0 <= left && left <= right && right\
    \ <= _n);\n        std::optional<T> result;\n        visit(left, right, lower_rank(lower),\
    \ _n, [&](const Node& node, int a, int) {\n            auto iterator = node.begin()\
    \ + a;\n            if (!result || *iterator < *result) result = *iterator;\n\
    \        });\n        return result;\n    }\n};\n\n}  // namespace ds\n}  // namespace\
    \ m1une\n\n\n"
  code: "#ifndef M1UNE_DS_RANGE_QUERY_MERGE_SORT_TREE_HPP\n#define M1UNE_DS_RANGE_QUERY_MERGE_SORT_TREE_HPP\
    \ 1\n\n#include <algorithm>\n#include <cassert>\n#include <concepts>\n#include\
    \ <cstddef>\n#include <cstdint>\n#include <iterator>\n#include <limits>\n#include\
    \ <optional>\n#include <type_traits>\n#include <utility>\n#include <vector>\n\n\
    #include \"../detail/wavelet_matrix_bit_vector.hpp\"\n\nnamespace m1une {\nnamespace\
    \ ds {\n\n// Static range counting, sums, and order statistics for arbitrary ordered\
    \ values.\ntemplate <class T, class Sum = std::conditional_t<std::is_integral_v<T>\
    \ && (sizeof(T) <= 4), long long, T>>\nclass MergeSortTree {\n   private:\n  \
    \  static constexpr bool supports_sum = requires(Sum left, Sum right, const T&\
    \ value) {\n        Sum{};\n        static_cast<Sum>(value);\n        { left +\
    \ right } -> std::convertible_to<Sum>;\n        { left - right } -> std::convertible_to<Sum>;\n\
    \    };\n\n    // Each level consists of consecutive sorted runs of the same width,\n\
    \    // with a possibly shorter final run. Level zero is the original input.\n\
    \    using StoredSum = std::conditional_t<supports_sum, Sum, unsigned char>;\n\
    \    using Iterator = typename std::vector<T>::const_iterator;\n    struct Level\
    \ {\n        std::vector<T> values;\n        std::vector<StoredSum> prefix;\n\
    \        detail::WaveletMatrixBitVector from_right;\n    };\n\n    struct Node\
    \ {\n        const Level& level;\n        int offset, length;\n\n        Iterator\
    \ begin() const { return level.values.begin() + offset; }\n\n        // Inclusive\
    \ prefixes restart at each run, with no extra zero slot.\n        Sum prefix(int\
    \ count) const requires(supports_sum) {\n            if (count == 0) return Sum{};\n\
    \            if (length == 1) return static_cast<Sum>(level.values[offset]);\n\
    \            return level.prefix[offset + count - 1];\n        }\n    };\n\n \
    \   int _n;\n    std::vector<Level> _levels;\n    std::vector<T> _sorted_values;\n\
    \    std::vector<StoredSum> _original_prefix_sum;\n\n    int lower_rank(const\
    \ T& value) const {\n        const auto& row = _levels.back().values;\n      \
    \  return int(std::lower_bound(row.begin(), row.end(), value) - row.begin());\n\
    \    }\n\n    int upper_rank(const T& value) const {\n        const auto& row\
    \ = _levels.back().values;\n        return int(std::upper_bound(row.begin(), row.end(),\
    \ value) - row.begin());\n    }\n\n    // [lo, hi) is a slice of the current sorted\
    \ run. Rank on the merge\n    // bits maps it to both children without another\
    \ binary search.\n    template <class Callback>\n    void visit(int left, int\
    \ right, int lo, int hi, Callback callback) const {\n        if (left == right\
    \ || lo == hi) return;\n        auto descend = [&](auto&& self, int h, int start,\
    \ int end, int a, int b) -> void {\n            if (a == b) return;\n        \
    \    const auto& row = _levels[h];\n            if (left <= start && end <= right)\
    \ {\n                callback(Node{row, start, end - start}, a, b);\n        \
    \        return;\n            }\n            int mid = start + (1 << (h - 1));\n\
    \            // Earlier runs are complete, so exactly start/2 bits are set.\n\
    \            int ra = a == 0 ? 0 : row.from_right.rank1(start + a) - start / 2;\n\
    \            int rb = row.from_right.rank1(start + b) - start / 2;\n         \
    \   if (left < mid) self(self, h - 1, start, std::min(mid, end), a - ra, b - rb);\n\
    \            if (mid < right) self(self, h - 1, mid, end, ra, rb);\n        };\n\
    \        descend(descend, int(_levels.size()) - 1, 0, _n, lo, hi);\n    }\n\n\
    \    int count_slice(int left, int right, int lo, int hi) const {\n        int\
    \ result = 0;\n        visit(left, right, lo, hi, [&](const Node&, int a, int\
    \ b) { result += b - a; });\n        return result;\n    }\n\n    Sum sum_slice(int\
    \ left, int right, int lo, int hi) const requires(supports_sum) {\n        Sum\
    \ result{};\n        visit(left, right, lo, hi, [&](const Node& node, int a, int\
    \ b) {\n            result = result + (node.prefix(b) - node.prefix(a));\n   \
    \     });\n        return result;\n    }\n\n    static bool equivalent(const T&\
    \ left, const T& right) {\n        return !(left < right) && !(right < left);\n\
    \    }\n\n   public:\n    MergeSortTree() : MergeSortTree(std::vector<T>()) {}\n\
    \n    explicit MergeSortTree(const std::vector<T>& values) : _n(int(values.size()))\
    \ {\n        assert(values.size() <= std::size_t(std::numeric_limits<int>::max()));\n\
    \        if constexpr (supports_sum) {\n            _original_prefix_sum.reserve(values.size()\
    \ + 1);\n            _original_prefix_sum.push_back(Sum{});\n            for (const\
    \ T& value : values) {\n                _original_prefix_sum.push_back(_original_prefix_sum.back()\
    \ + static_cast<Sum>(value));\n            }\n        }\n\n        const std::size_t\
    \ n = values.size();\n        // Singletons use the input values directly for\
    \ filtered sums.\n        _levels.push_back(Level{values, {}, {}});\n        for\
    \ (std::size_t half = 1; half < n; half *= 2) {\n            const auto width\
    \ = 2 * half;\n            auto& row = _levels.emplace_back();\n            const\
    \ auto& prev = _levels[_levels.size() - 2].values;\n            row.values.reserve(n);\n\
    \            row.from_right = detail::WaveletMatrixBitVector(_n);\n          \
    \  for (std::size_t start = 0; start < n; start += width) {\n                std::size_t\
    \ mid = std::min(n, start + half), end = std::min(n, start + width);\n       \
    \         std::size_t a = start, b = mid;\n                for (std::size_t i\
    \ = start; i < end; ++i) {\n                    if (a == mid || (b < end && prev[b]\
    \ < prev[a])) {\n                        row.from_right.bits[i >> 6] |= std::uint64_t(1)\
    \ << (i & 63);\n                        row.values.push_back(prev[b++]);\n   \
    \                 } else {\n                        row.values.push_back(prev[a++]);\n\
    \                    }\n                }\n            }\n            row.from_right.build();\n\
    \            if constexpr (supports_sum) {\n                row.prefix.reserve(n);\n\
    \                for (std::size_t start = 0; start < n; start += width) {\n  \
    \                  Sum total{};\n                    const auto last = std::min(n,\
    \ start + width);\n                    for (std::size_t i = start; i < last; ++i)\
    \ {\n                        total = total + static_cast<Sum>(row.values[i]);\n\
    \                        row.prefix.push_back(total);\n                    }\n\
    \                }\n            }\n        }\n        const auto& sorted = _levels.back().values;\n\
    \        std::unique_copy(sorted.begin(), sorted.end(), std::back_inserter(_sorted_values),\
    \ equivalent);\n    }\n\n    int size() const {\n        return _n;\n    }\n\n\
    \    bool empty() const {\n        return _n == 0;\n    }\n\n    typename std::vector<T>::const_reference\
    \ get(int position) const {\n        assert(0 <= position && position < _n);\n\
    \        return _levels.front().values[position];\n    }\n\n    typename std::vector<T>::const_reference\
    \ operator[](int position) const {\n        return get(position);\n    }\n\n \
    \   int count_less(int left, int right, const T& upper) const {\n        assert(0\
    \ <= left && left <= right && right <= _n);\n        return count_slice(left,\
    \ right, 0, lower_rank(upper));\n    }\n\n    int count_less_equal(int left, int\
    \ right, const T& upper) const {\n        assert(0 <= left && left <= right &&\
    \ right <= _n);\n        return count_slice(left, right, 0, upper_rank(upper));\n\
    \    }\n\n    int count(int left, int right, const T& value) const {\n       \
    \ assert(0 <= left && left <= right && right <= _n);\n        return count_slice(left,\
    \ right, lower_rank(value), upper_rank(value));\n    }\n\n    int count(int left,\
    \ int right, const T& lower, const T& upper) const {\n        assert(0 <= left\
    \ && left <= right && right <= _n);\n        if (!(lower < upper)) return 0;\n\
    \        return count_slice(left, right, lower_rank(lower), lower_rank(upper));\n\
    \    }\n\n    Sum range_sum(int left, int right) const requires(supports_sum)\
    \ {\n        assert(0 <= left && left <= right && right <= _n);\n        return\
    \ _original_prefix_sum[right] - _original_prefix_sum[left];\n    }\n\n    Sum\
    \ sum_less(int left, int right, const T& upper) const requires(supports_sum) {\n\
    \        assert(0 <= left && left <= right && right <= _n);\n        return sum_slice(left,\
    \ right, 0, lower_rank(upper));\n    }\n\n    Sum sum_less_equal(int left, int\
    \ right, const T& upper) const requires(supports_sum) {\n        assert(0 <= left\
    \ && left <= right && right <= _n);\n        return sum_slice(left, right, 0,\
    \ upper_rank(upper));\n    }\n\n    Sum sum(int left, int right, const T& value)\
    \ const requires(supports_sum) {\n        assert(0 <= left && left <= right &&\
    \ right <= _n);\n        return sum_slice(left, right, lower_rank(value), upper_rank(value));\n\
    \    }\n\n    Sum sum(int left, int right, const T& lower, const T& upper) const\n\
    \        requires(supports_sum) {\n        assert(0 <= left && left <= right &&\
    \ right <= _n);\n        if (!(lower < upper)) return Sum{};\n        return sum_slice(left,\
    \ right, lower_rank(lower), lower_rank(upper));\n    }\n\n    T kth_smallest(int\
    \ left, int right, int k) const {\n        assert(0 <= left && left <= right &&\
    \ right <= _n);\n        assert(0 <= k && k < right - left);\n        int low\
    \ = 0;\n        int high = int(_sorted_values.size()) - 1;\n        while (low\
    \ < high) {\n            int middle = low + (high - low) / 2;\n            if\
    \ (count_less_equal(left, right, _sorted_values[middle]) > k) {\n            \
    \    high = middle;\n            } else {\n                low = middle + 1;\n\
    \            }\n        }\n        return _sorted_values[low];\n    }\n\n    T\
    \ kth_largest(int left, int right, int k) const {\n        assert(0 <= left &&\
    \ left <= right && right <= _n);\n        assert(0 <= k && k < right - left);\n\
    \        return kth_smallest(left, right, right - left - 1 - k);\n    }\n\n  \
    \  std::optional<T> prev_value(int left, int right, const T& upper) const {\n\
    \        assert(0 <= left && left <= right && right <= _n);\n        std::optional<T>\
    \ result;\n        visit(left, right, 0, lower_rank(upper), [&](const Node& node,\
    \ int, int b) {\n            auto iterator = node.begin() + b - 1;\n         \
    \   if (!result || *result < *iterator) result = *iterator;\n        });\n   \
    \     return result;\n    }\n\n    std::optional<T> next_value(int left, int right,\
    \ const T& lower) const {\n        assert(0 <= left && left <= right && right\
    \ <= _n);\n        std::optional<T> result;\n        visit(left, right, lower_rank(lower),\
    \ _n, [&](const Node& node, int a, int) {\n            auto iterator = node.begin()\
    \ + a;\n            if (!result || *iterator < *result) result = *iterator;\n\
    \        });\n        return result;\n    }\n};\n\n}  // namespace ds\n}  // namespace\
    \ m1une\n\n#endif  // M1UNE_DS_RANGE_QUERY_MERGE_SORT_TREE_HPP\n"
  dependsOn:
  - ds/detail/wavelet_matrix_bit_vector.hpp
  isVerificationFile: false
  path: ds/range_query/merge_sort_tree.hpp
  requiredBy: []
  timestamp: '2026-12-25 01:10:31+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/ds/range_query/merge_sort_tree_sum.test.cpp
  - verify/ds/range_query/merge_sort_tree.test.cpp
documentation_of: ds/range_query/merge_sort_tree.hpp
layout: document
title: Merge Sort Tree
---

## Overview

`MergeSortTree<T, Sum>` preprocesses a static sequence by storing sorted values
at every segment-tree node. For summable types, it also stores prefix sums. It
supports range frequency and sum queries, order statistics, and
predecessor/successor searches.

Use a merge sort tree when values are arbitrary ordered objects or when a
simple static range-counting structure is convenient. For integral values and
many order-statistic queries, `WaveletMatrix` uses less memory and has faster
queries.

## Requirements

`T` must be copyable and provide a strict weak ordering through `operator<`.
Values equivalent under that ordering are treated as equal. The input sequence
is copied and never modified.

### Choosing the sum type

| Use case | Type | Sum methods |
| --- | --- | --- |
| Count, rank, or find neighbors only | `MergeSortTree<int, void>` | Disabled, no prefix sums |
| Sum 32-bit integers | `MergeSortTree<int>` | Return `long long` |
| Sum larger values | `MergeSortTree<long long, __int128_t>` | Return `__int128_t` on supported compilers |

`Sum` defaults to `long long` for integral types of at most four bytes and
to `T` otherwise. Sum methods require conversion from `T` to `Sum`, an additive
identity `Sum{}`, and addition and subtraction with results convertible to `Sum`.
Types such as `std::string` automatically omit sums.

Construction computes prefix sums even if you never call a sum method.
Choose a type wide enough for all original and sorted prefixes, intermediate
results, and answers. Arithmetic is unchecked.

### Memory

For $N > 0$, let $H = \lceil \log_2 N \rceil$ and let $U$ be the number of
distinct values. Each level stores all sorted runs in one contiguous array.
The tree stores $N(H+1)$ values across levels and $U$ distinct values for
order statistics. Enabling sums adds $NH$ sorted prefix sums and $N+1$
prefix sums in input order.

Fractional cascading adds a bit per merged element and a rank index per
level. Each bit records which child supplied the element. After a binary
search at the root, rank queries translate both slice boundaries to the
child arrays in constant time. Order statistics still binary search the
distinct values.

## Interface

All index ranges are zero-based and half-open.
`const_reference` denotes `typename std::vector<T>::const_reference`
(`const T&` for ordinary types and `bool` for `std::vector<bool>`).

```cpp
template <class T, class Sum = std::conditional_t<
    std::is_integral_v<T> && (sizeof(T) <= 4), long long, T>>
class MergeSortTree;
```

| Method | Description | Complexity |
| --- | --- | --- |
| `MergeSortTree()` | Constructs an empty tree. | $O(1)$ |
| `explicit MergeSortTree(const std::vector<T>& values)` | Builds the tree. | $O(N\log N)$ time and memory |
| `int size() const` | Returns the sequence length. | $O(1)$ |
| `bool empty() const` | Returns whether the sequence is empty. | $O(1)$ |
| `const_reference get(int position) const` | Returns the original value at `position`. | $O(1)$ |
| `const_reference operator[](int position) const` | Equivalent to `get(position)`. | $O(1)$ |
| `int count_less(int left, int right, const T& upper) const` | Counts values less than `upper` in `[left, right)`. | $O(\log N)$ |
| `int count_less_equal(int left, int right, const T& upper) const` | Counts values at most `upper` in `[left, right)`. | $O(\log N)$ |
| `int count(int left, int right, const T& value) const` | Counts values equivalent to `value` in `[left, right)`. | $O(\log N)$ |
| `int count(int left, int right, const T& lower, const T& upper) const` | Counts values in `[lower, upper)` within `[left, right)`. | $O(\log N)$ |
| `Sum range_sum(int left, int right) const` | Returns the sum of all values in `[left, right)`. | $O(1)$ |
| `Sum sum_less(int left, int right, const T& upper) const` | Sums values less than `upper` in `[left, right)`. | $O(\log N)$ |
| `Sum sum_less_equal(int left, int right, const T& upper) const` | Sums values at most `upper` in `[left, right)`. | $O(\log N)$ |
| `Sum sum(int left, int right, const T& value) const` | Sums values equivalent to `value` in `[left, right)`. | $O(\log N)$ |
| `Sum sum(int left, int right, const T& lower, const T& upper) const` | Sums values in `[lower, upper)` within `[left, right)`. | $O(\log N)$ |
| `T kth_smallest(int left, int right, int k) const` | Returns the zero-based `k`-th smallest value. | $O(\log U\log N)$ |
| `T kth_largest(int left, int right, int k) const` | Returns the zero-based `k`-th largest value. | $O(\log U\log N)$ |
| `std::optional<T> prev_value(int left, int right, const T& upper) const` | Returns the greatest value less than `upper`, or `nullopt`. | $O(\log N)$ |
| `std::optional<T> next_value(int left, int right, const T& lower) const` | Returns the smallest value at least `lower`, or `nullopt`. | $O(\log N)$ |

The order-statistic methods require `0 <= k < right - left`. Empty ranges are
valid for every count, sum, and predecessor/successor query. All sum methods
sum the stored values themselves; the bounds only filter which values are
included.

## Example

<!-- verify-run -->
```cpp
#include "ds/range_query/merge_sort_tree.hpp"

#include <cassert>
#include <vector>

int main() {
    std::vector<int> values = {5, 1, 4, 1, 3};
    m1une::ds::MergeSortTree<int> tree(values);
    assert(tree.sum_less_equal(0, 5, 3) == 5);  // 1 + 1 + 3
    assert(tree.sum(1, 5, 2, 5) == 7);          // 4 + 3

    // Use this version when no sums are needed.
    m1une::ds::MergeSortTree<int, void> counts(values);
    assert(counts.count(0, 5, 1) == 2);
    assert(counts.kth_smallest(0, 5, 2) == 3);
}
```
