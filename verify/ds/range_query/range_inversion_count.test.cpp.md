---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: algo/sequence/inversion_count.hpp
    title: Inversion Count
  - icon: ':heavy_check_mark:'
    path: ds/detail/wavelet_matrix_bit_vector.hpp
    title: ds/detail/wavelet_matrix_bit_vector.hpp
  - icon: ':heavy_check_mark:'
    path: ds/range_query/range_inversion_count.hpp
    title: Static Range Inversion Count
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
    PROBLEM: https://judge.yosupo.jp/problem/static_range_inversions_query
    links:
    - https://judge.yosupo.jp/problem/static_range_inversions_query
  bundledCode: "#line 1 \"verify/ds/range_query/range_inversion_count.test.cpp\"\n\
    #define PROBLEM \"https://judge.yosupo.jp/problem/static_range_inversions_query\"\
    \n\n#line 1 \"algo/sequence/inversion_count.hpp\"\n\n\n\n#include <algorithm>\n\
    #include <iterator>\n#include <utility>\n#include <vector>\n\nnamespace m1une\
    \ {\nnamespace algo {\n\n// Returns the number of pairs (i, j) with i < j and\
    \ a[i] > a[j].\n// The vector is taken by value because merge sort rearranges\
    \ it.\ntemplate <typename T>\nlong long inversion_count(std::vector<T> a) {\n\
    \    if (std::is_sorted(a.begin(), a.end())) return 0;\n    const int n = int(a.size());\n\
    \    std::vector<T> temp;\n    temp.reserve(n / 2);\n\n    auto merge_sort = [&](auto&\
    \ self, int l, int r) -> long long {\n        if (r - l <= 16) {\n           \
    \ long long inv = 0;\n            for (int i = l + 1; i < r; ++i) {\n        \
    \        if (!(a[i] < a[i - 1])) continue;\n                T value = std::move(a[i]);\n\
    \                int j = i;\n                do {\n                    a[j] =\
    \ std::move(a[j - 1]);\n                    --j;\n                } while (j >\
    \ l && value < a[j - 1]);\n                a[j] = std::move(value);\n        \
    \        inv += i - j;\n            }\n            return inv;\n        }\n\n\
    \        const int m = l + (r - l) / 2;\n        long long inv = self(self, l,\
    \ m) + self(self, m, r);\n        if (!(a[m] < a[m - 1])) return inv;\n\n    \
    \    // While the left half has unread elements, k < j. When it runs\n       \
    \ // out, k == j and the remaining right suffix is already in place.\n       \
    \ temp.assign(std::make_move_iterator(a.begin() + l),\n                    std::make_move_iterator(a.begin()\
    \ + m));\n        int i = 0, j = m, k = l;\n        while (i < m - l && j < r)\
    \ {\n            if (a[j] < temp[i]) {\n                a[k++] = std::move(a[j++]);\n\
    \                inv += m - l - i;\n            } else {\n                a[k++]\
    \ = std::move(temp[i++]);\n            }\n        }\n        std::move(temp.begin()\
    \ + i, temp.end(), a.begin() + k);\n        return inv;\n    };\n\n    return\
    \ merge_sort(merge_sort, 0, n);\n}\n\n}  // namespace algo\n}  // namespace m1une\n\
    \n\n#line 1 \"ds/range_query/range_inversion_count.hpp\"\n\n\n\n#line 5 \"ds/range_query/range_inversion_count.hpp\"\
    \n#include <bit>\n#include <cassert>\n#include <cmath>\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <numeric>\n#line 12 \"ds/range_query/range_inversion_count.hpp\"\
    \n\n#line 1 \"ds/detail/wavelet_matrix_bit_vector.hpp\"\n\n\n\n#line 8 \"ds/detail/wavelet_matrix_bit_vector.hpp\"\
    \n\n#if defined(__AVX2__) || defined(__BMI2__)\n#include <immintrin.h>\n#endif\n\
    \nnamespace m1une {\nnamespace ds {\nnamespace detail {\n\nstruct WaveletMatrixBitVector\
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
    \ detail\n}  // namespace ds\n}  // namespace m1une\n\n\n#line 14 \"ds/range_query/range_inversion_count.hpp\"\
    \n\nnamespace m1une::ds {\n\n// Static range inversion counts with O(N sqrt N)\
    \ construction and O(sqrt N) queries.\ntemplate <class T>\nstruct RangeInversionCount\
    \ {\n   private:\n    using Bits = detail::WaveletMatrixBitVector;\n    int _n\
    \ = 0, _block_size = 1, _blocks = 0, _words = 0;\n    std::vector<int> _rank,\
    \ _local_rank, _order;\n    std::vector<int> _prefix, _suffix;\n    std::vector<Bits>\
    \ _boundary;\n    // Row last contains the entries 0 <= first <= last.\n    std::vector<long\
    \ long> _full;\n\n    // Row i is the set of local ranks strictly before i in\
    \ the same block.\n    struct Word {\n        std::uint64_t mask;\n        int\
    \ before;\n    };\n    std::vector<Word> _local;\n    std::vector<std::uint64_t>\
    \ _recent;\n\n    int block_end(int block) const {\n        int start = block\
    \ * _block_size;\n        return start + std::min(_block_size, _n - start);\n\
    \    }\n\n    int local_less(int i, int rank) const {\n        const Word& w =\
    \ _local[std::size_t(i) * _words + rank / 64];\n        return w.before + std::popcount(w.mask\
    \ & ((std::uint64_t(1) << (rank % 64)) - 1));\n    }\n\n    std::size_t index(int\
    \ first, int last) const {\n        return std::size_t(last) * (last + 1) / 2\
    \ + first;\n    }\n\n    void build_order(const std::vector<T>& values) {\n  \
    \      // Breaking ties by original position makes ranks unique without\n    \
    \    // introducing inversions between equal values.\n        std::vector<int>\
    \ ids(_n), count(_blocks);\n        std::iota(ids.begin(), ids.end(), 0);\n  \
    \      std::sort(ids.begin(), ids.end(), [&](int i, int j) {\n            if (values[i]\
    \ < values[j]) return true;\n            if (values[j] < values[i]) return false;\n\
    \            return i < j;\n        });\n        for (int r = 0; r < _n; ++r)\
    \ {\n            int i = ids[r], b = i / _block_size;\n            _rank[i] =\
    \ r;\n            _local_rank[i] = count[b]++;\n            _order[b * _block_size\
    \ + _local_rank[i]] = i;\n        }\n    }\n\n    // Bit k records an inversion\
    \ with the element k+1 positions earlier.\n    void build_recent() {\n       \
    \ _recent.resize(_n);\n        for (int i = 1; i < _n; ++i) {\n            std::uint64_t\
    \ mask = 0;\n            for (int j = std::max(0, i - 64); j < i; ++j) {\n   \
    \             mask = (mask << 1) | (_rank[j] > _rank[i]);\n            }\n   \
    \         _recent[i] = mask;\n        }\n    }\n\n    void build_ranks() {\n \
    \       _boundary.reserve(_blocks + 1);\n        _boundary.emplace_back(_n);\n\
    \        std::vector<std::uint64_t> mask(_words);\n        for (int b = 0; b <\
    \ _blocks; ++b) {\n            int start = b * _block_size, end = block_end(b);\n\
    \            _boundary.push_back(_boundary.back());\n            Bits& bits =\
    \ _boundary.back();\n            std::fill(mask.begin(), mask.end(), 0);\n   \
    \         for (int i = start; i < end; ++i) {\n                int r = _rank[i],\
    \ k = _local_rank[i];\n                bits.bits[r / 64] |= std::uint64_t(1) <<\
    \ (r % 64);\n                int before = 0;\n                for (int w = 0;\
    \ w < _words; ++w) {\n                    _local[std::size_t(i) * _words + w]\
    \ = {mask[w], before};\n                    before += std::popcount(mask[w]);\n\
    \                }\n                int smaller = local_less(i, k);\n        \
    \        _prefix[i] = (i == start ? 0 : _prefix[i - 1]) + (i - start - smaller);\n\
    \                _suffix[i] = k - smaller;\n                mask[k / 64] |= std::uint64_t(1)\
    \ << (k % 64);\n            }\n            for (int i = end - 2; i >= start; --i)\
    \ _suffix[i] += _suffix[i + 1];\n            bits.build();\n        }\n    }\n\
    \n    void build_full_blocks() {\n        std::vector<int> greater(_n);\n    \
    \    for (int i = 0; i < _n; ++i) {\n            int b = i / _block_size;\n  \
    \          greater[i] = b * _block_size - _boundary[b].rank1(_rank[i]);\n    \
    \    }\n        for (int first = 0; first < _blocks; ++first) {\n            long\
    \ long total = 0;\n            for (int b = first; b < _blocks; ++b) {\n     \
    \           int end = block_end(b);\n                total += _prefix[end - 1];\n\
    \                // Count larger elements in complete blocks [first, b).\n   \
    \             for (int i = b * _block_size; i < end; ++i) {\n                \
    \    total += greater[i] - first * _block_size + _boundary[first].rank1(_rank[i]);\n\
    \                }\n                _full[index(first, b + 1)] = total;\n    \
    \        }\n        }\n    }\n\n   public:\n    RangeInversionCount() = default;\n\
    \n    explicit RangeInversionCount(const std::vector<T>& values)\n        : _n(int(values.size())),\n\
    \          _block_size(std::max(1, int(std::ceil(0.4 * std::sqrt(_n))))),\n  \
    \        _blocks(_n ? 1 + (_n - 1) / _block_size : 0),\n          _words((_block_size\
    \ + 63) / 64),\n          _rank(_n), _local_rank(_n), _order(_n), _prefix(_n),\
    \ _suffix(_n),\n          _full(std::size_t(_blocks + 1) * (_blocks + 2) / 2),\n\
    \          _local(std::size_t(_n) * _words) {\n        if (_n == 0) return;\n\
    \        build_order(values);\n        build_recent();\n        build_ranks();\n\
    \        build_full_blocks();\n    }\n\n    int size() const { return _n; }\n\
    \    bool empty() const { return _n == 0; }\n    int block_size() const { return\
    \ _block_size; }\n\n    long long query(int left, int right) const {\n       \
    \ assert(0 <= left && left <= right && right <= _n);\n        if (right - left\
    \ <= 1) return 0;\n        if (right - left <= 65) {\n            int count =\
    \ 0;\n            std::uint64_t mask = 1;\n            for (int i = left + 1;\
    \ i < right; ++i) {\n                count += std::popcount(_recent[i] & mask);\n\
    \                mask = (mask << 1) | 1;\n            }\n            return count;\n\
    \        }\n        int a = left / _block_size, b = (right - 1) / _block_size;\n\
    \        if (a == b) {\n            int omitted = left - a * _block_size;\n  \
    \          if (omitted == 0) return _prefix[right - 1];\n            if (right\
    \ == block_end(a)) return _suffix[left];\n            long long result = _prefix[right\
    \ - 1] - _prefix[left - 1];\n            for (int j = left; j < right; ++j) {\n\
    \                result -= omitted - local_less(left, _local_rank[j]);\n     \
    \       }\n            return result;\n        }\n\n        int s = (a + 1) *\
    \ _block_size, t = b * _block_size;\n        long long result = _full[index(a\
    \ + 1, b)] + _suffix[left] + _prefix[right - 1];\n        if (s < t) {\n     \
    \       for (int i = left; i < s; ++i) {\n                result += _boundary[b].rank1(_rank[i])\
    \ - _boundary[a + 1].rank1(_rank[i]);\n            }\n            for (int j =\
    \ t; j < right; ++j) {\n                result += (t - s) - (_boundary[b].rank1(_rank[j])\
    \ - _boundary[a + 1].rank1(_rank[j]));\n            }\n        }\n        // Merge\
    \ the two sorted blocks, skipping positions outside the query.\n        int j\
    \ = t, smaller = 0, end = block_end(b);\n        for (int i = a * _block_size;\
    \ i < s; ++i) {\n            int pos = _order[i];\n            if (pos < left)\
    \ continue;\n            while (j < end && _rank[_order[j]] < _rank[pos]) {\n\
    \                smaller += _order[j++] < right;\n            }\n            result\
    \ += smaller;\n        }\n        return result;\n    }\n\n    long long inversion_count(int\
    \ left, int right) const {\n        return query(left, right);\n    }\n};\n\n\
    }  // namespace m1une::ds\n\n\n#line 1 \"utilities/fast_io.hpp\"\n\n\n\n#line\
    \ 5 \"utilities/fast_io.hpp\"\n#include <array>\n#include <cerrno>\n#include <charconv>\n\
    #line 9 \"utilities/fast_io.hpp\"\n#include <cstdio>\n#include <cstdlib>\n#line\
    \ 12 \"utilities/fast_io.hpp\"\n#include <cstring>\n#line 14 \"utilities/fast_io.hpp\"\
    \n#include <string>\n#include <sys/stat.h>\n#include <type_traits>\n#line 18 \"\
    utilities/fast_io.hpp\"\n#include <unistd.h>\n#line 20 \"utilities/fast_io.hpp\"\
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
    \ m1une\n\n\n#line 6 \"verify/ds/range_query/range_inversion_count.test.cpp\"\n\
    \n#line 10 \"verify/ds/range_query/range_inversion_count.test.cpp\"\n\nnamespace\
    \ {\n\n[[maybe_unused]] long long brute(\n    const std::vector<int>& values,\n\
    \    int left,\n    int right\n) {\n    long long result = 0;\n    for (int first\
    \ = left; first < right; ++first) {\n        for (int second = first + 1; second\
    \ < right; ++second) {\n            result += values[first] > values[second];\n\
    \        }\n    }\n    return result;\n}\n\nvoid test_randomized() {\n    // Put\
    \ a block across a 64-bit word boundary, including a partial last block.\n   \
    \ std::vector<int> descending(31001);\n    for (int i = 0; i < int(descending.size());\
    \ ++i) descending[i] = -i;\n    m1une::ds::RangeInversionCount<int> large(descending);\n\
    \    int b = large.block_size();\n    for (int l : {0, 1, 63, 64, b - 1, b, b\
    \ + 1}) {\n        for (int len : {63, 64, 65, 66, 67, 70, 71, 145}) {\n     \
    \       assert(large.query(l, l + len) == 1LL * len * (len - 1) / 2);\n      \
    \  }\n    }\n    for (int l : {0, 1, 63, 64, b - 1, b, 30950}) {\n        for\
    \ (int r : {64, 65, b, b + 5, b * 3, 31000, 31001}) {\n            if (l <= r)\
    \ assert(large.inversion_count(l, r) == 1LL * (r - l) * (r - l - 1) / 2);\n  \
    \      }\n    }\n    std::uint64_t state = 1511;\n    auto random = [&state]()\
    \ {\n        state ^= state << 7;\n        state ^= state >> 9;\n        return\
    \ state;\n    };\n\n    // Exercise the longer query paths with equal keys, including\
    \ queries\n    // strictly inside one block and queries spanning several full\
    \ blocks.\n    std::vector<int> repeated(31001);\n    for (int& value : repeated)\
    \ value = int(random() % 17);\n    m1une::ds::RangeInversionCount<int> mixed(repeated);\n\
    \    for (int trial = 0; trial < 200; ++trial) {\n        int start = int(random()\
    \ % ((int(repeated.size()) - 5 * b) / b)) * b;\n        int left = start + (trial\
    \ % 2 ? 1 : int(random() % b));\n        int right = left + (trial % 2 ? 66 :\
    \ int(random() % (4 * b)));\n        assert(mixed.query(left, right) == brute(repeated,\
    \ left, right));\n    }\n\n    for (int trial = 0; trial < 500; ++trial) {\n \
    \       int size = int(random() % 36);\n        std::vector<int> values(size);\n\
    \        for (int& value : values) value = int(random() % 20);\n        assert(m1une::algo::inversion_count(values)\
    \ == brute(values, 0, size));\n        m1une::ds::RangeInversionCount<int> structure(values);\n\
    \        assert(structure.size() == size);\n\n        for (int left = 0; left\
    \ <= size; ++left) {\n            for (int right = left; right <= size; ++right)\
    \ {\n                assert(\n                    structure.query(left, right)\n\
    \                    == brute(values, left, right)\n                );\n     \
    \       }\n        }\n    }\n}\n\n}  // namespace\n\nint main() {\n    test_randomized();\n\
    \n    m1une::utilities::FastInput input;\n    m1une::utilities::FastOutput output;\n\
    \n    int n = 0, query_count = 0;\n    input.read(n, query_count);\n    std::vector<int>\
    \ values(n);\n    for (int& value : values) input.read(value);\n    m1une::ds::RangeInversionCount<int>\
    \ structure(values);\n    assert(m1une::algo::inversion_count(values) == structure.query(0,\
    \ n));\n    while (query_count--) {\n        int left = 0, right = 0;\n      \
    \  input.read(left, right);\n        output.println(structure.query(left, right));\n\
    \    }\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/static_range_inversions_query\"\
    \n\n#include \"../../../algo/sequence/inversion_count.hpp\"\n#include \"../../../ds/range_query/range_inversion_count.hpp\"\
    \n#include \"../../../utilities/fast_io.hpp\"\n\n#include <cassert>\n#include\
    \ <cstdint>\n#include <vector>\n\nnamespace {\n\n[[maybe_unused]] long long brute(\n\
    \    const std::vector<int>& values,\n    int left,\n    int right\n) {\n    long\
    \ long result = 0;\n    for (int first = left; first < right; ++first) {\n   \
    \     for (int second = first + 1; second < right; ++second) {\n            result\
    \ += values[first] > values[second];\n        }\n    }\n    return result;\n}\n\
    \nvoid test_randomized() {\n    // Put a block across a 64-bit word boundary,\
    \ including a partial last block.\n    std::vector<int> descending(31001);\n \
    \   for (int i = 0; i < int(descending.size()); ++i) descending[i] = -i;\n   \
    \ m1une::ds::RangeInversionCount<int> large(descending);\n    int b = large.block_size();\n\
    \    for (int l : {0, 1, 63, 64, b - 1, b, b + 1}) {\n        for (int len : {63,\
    \ 64, 65, 66, 67, 70, 71, 145}) {\n            assert(large.query(l, l + len)\
    \ == 1LL * len * (len - 1) / 2);\n        }\n    }\n    for (int l : {0, 1, 63,\
    \ 64, b - 1, b, 30950}) {\n        for (int r : {64, 65, b, b + 5, b * 3, 31000,\
    \ 31001}) {\n            if (l <= r) assert(large.inversion_count(l, r) == 1LL\
    \ * (r - l) * (r - l - 1) / 2);\n        }\n    }\n    std::uint64_t state = 1511;\n\
    \    auto random = [&state]() {\n        state ^= state << 7;\n        state ^=\
    \ state >> 9;\n        return state;\n    };\n\n    // Exercise the longer query\
    \ paths with equal keys, including queries\n    // strictly inside one block and\
    \ queries spanning several full blocks.\n    std::vector<int> repeated(31001);\n\
    \    for (int& value : repeated) value = int(random() % 17);\n    m1une::ds::RangeInversionCount<int>\
    \ mixed(repeated);\n    for (int trial = 0; trial < 200; ++trial) {\n        int\
    \ start = int(random() % ((int(repeated.size()) - 5 * b) / b)) * b;\n        int\
    \ left = start + (trial % 2 ? 1 : int(random() % b));\n        int right = left\
    \ + (trial % 2 ? 66 : int(random() % (4 * b)));\n        assert(mixed.query(left,\
    \ right) == brute(repeated, left, right));\n    }\n\n    for (int trial = 0; trial\
    \ < 500; ++trial) {\n        int size = int(random() % 36);\n        std::vector<int>\
    \ values(size);\n        for (int& value : values) value = int(random() % 20);\n\
    \        assert(m1une::algo::inversion_count(values) == brute(values, 0, size));\n\
    \        m1une::ds::RangeInversionCount<int> structure(values);\n        assert(structure.size()\
    \ == size);\n\n        for (int left = 0; left <= size; ++left) {\n          \
    \  for (int right = left; right <= size; ++right) {\n                assert(\n\
    \                    structure.query(left, right)\n                    == brute(values,\
    \ left, right)\n                );\n            }\n        }\n    }\n}\n\n}  //\
    \ namespace\n\nint main() {\n    test_randomized();\n\n    m1une::utilities::FastInput\
    \ input;\n    m1une::utilities::FastOutput output;\n\n    int n = 0, query_count\
    \ = 0;\n    input.read(n, query_count);\n    std::vector<int> values(n);\n   \
    \ for (int& value : values) input.read(value);\n    m1une::ds::RangeInversionCount<int>\
    \ structure(values);\n    assert(m1une::algo::inversion_count(values) == structure.query(0,\
    \ n));\n    while (query_count--) {\n        int left = 0, right = 0;\n      \
    \  input.read(left, right);\n        output.println(structure.query(left, right));\n\
    \    }\n}\n"
  dependsOn:
  - algo/sequence/inversion_count.hpp
  - ds/range_query/range_inversion_count.hpp
  - ds/detail/wavelet_matrix_bit_vector.hpp
  - utilities/fast_io.hpp
  isVerificationFile: true
  path: verify/ds/range_query/range_inversion_count.test.cpp
  requiredBy: []
  timestamp: '2026-12-24 23:54:53+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/ds/range_query/range_inversion_count.test.cpp
layout: document
redirect_from:
- /verify/verify/ds/range_query/range_inversion_count.test.cpp
- /verify/verify/ds/range_query/range_inversion_count.test.cpp.html
title: verify/ds/range_query/range_inversion_count.test.cpp
---
