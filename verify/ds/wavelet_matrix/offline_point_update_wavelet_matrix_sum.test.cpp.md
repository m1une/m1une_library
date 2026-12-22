---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: ds/detail/wavelet_matrix_bit_vector.hpp
    title: ds/detail/wavelet_matrix_bit_vector.hpp
  - icon: ':heavy_check_mark:'
    path: ds/wavelet_matrix/offline_point_update_wavelet_matrix_sum.hpp
    title: Offline Point Update Wavelet Matrix with Sums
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
    PROBLEM: https://judge.yosupo.jp/problem/point_set_range_frequency
    links:
    - https://judge.yosupo.jp/problem/point_set_range_frequency
  bundledCode: "#line 1 \"verify/ds/wavelet_matrix/offline_point_update_wavelet_matrix_sum.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/point_set_range_frequency\"\
    \n\n#define M1UNE_CHECK_WM_GAP\n#line 1 \"ds/wavelet_matrix/offline_point_update_wavelet_matrix_sum.hpp\"\
    \n\n\n\n#include <algorithm>\n#include <bit>\n#include <cassert>\n#include <concepts>\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <optional>\n\
    #include <type_traits>\n#include <utility>\n#include <vector>\n\n#ifdef M1UNE_OFFLINE_POINT_UPDATE_WAVELET_MATRIX_SUM_PROFILE\n\
    #include <chrono>\n#endif\n\n#line 1 \"ds/detail/wavelet_matrix_bit_vector.hpp\"\
    \n\n\n\n#line 8 \"ds/detail/wavelet_matrix_bit_vector.hpp\"\n\n#if defined(__AVX2__)\
    \ || defined(__BMI2__)\n#include <immintrin.h>\n#endif\n\nnamespace m1une {\n\
    namespace ds {\nnamespace detail {\n\nstruct WaveletMatrixBitVector {\n    std::vector<std::uint64_t>\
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
    \ detail\n}  // namespace ds\n}  // namespace m1une\n\n\n#line 21 \"ds/wavelet_matrix/offline_point_update_wavelet_matrix_sum.hpp\"\
    \n\nnamespace m1une {\nnamespace ds {\n\nnamespace offline_point_update_wavelet_matrix_sum_detail\
    \ {\n\n#ifdef M1UNE_OFFLINE_POINT_UPDATE_WAVELET_MATRIX_SUM_PROFILE\nstruct ConstructionProfile\
    \ {\n    std::int64_t registration_nanoseconds = 0;\n    std::int64_t flatten_nanoseconds\
    \ = 0;\n    std::int64_t handle_nanoseconds = 0;\n    std::int64_t initialization_nanoseconds\
    \ = 0;\n};\n\ninline ConstructionProfile construction_profile;\n\ninline ConstructionProfile\
    \ get_construction_profile() {\n    return construction_profile;\n}\n#endif\n\n\
    }  // namespace offline_point_update_wavelet_matrix_sum_detail\n\n// Fixed-length\
    \ point updates and range order statistics with offline keys.\ntemplate <class\
    \ T, class Sum = std::conditional_t<\n                       std::is_integral_v<T>\
    \ && (sizeof(T) <= 4), long long, T>>\nclass OfflinePointUpdateWaveletMatrixSum\
    \ {\n   private:\n    // Unsigned arithmetic avoids signed overflow in transient\
    \ BIT sums,\n    // e.g. when replacing LLONG_MIN. Returned results must fit Sum.\n\
    \    using Acc =\n        typename std::conditional_t<std::is_integral_v<Sum>\
    \ && std::is_signed_v<Sum>,\n                                    std::make_unsigned<Sum>,\n\
    \                                    std::type_identity<Sum>>::type;\n\n    static\
    \ bool equiv(const T& x, const T& y) {\n        return !(x < y) && !(y < x);\n\
    \    }\n\n    static bool unchanged(const Acc& x, const Acc& y) {\n        if\
    \ constexpr (requires { bool(x == y); }) return bool(x == y);\n        return\
    \ false;\n    }\n\n    struct Aggregate {\n        int count = 0;\n        Acc\
    \ sum{};\n    };\n    struct Level {\n        detail::WaveletMatrixBitVector routing;\n\
    \        std::vector<int> count;\n        std::vector<Acc> sum;\n        // Natural\
    \ key prefix -> physical block in bit-reversed WM order.\n        struct Block\
    \ {\n            int start = 0, length = 0;\n        };\n        std::vector<Block>\
    \ blocks;\n        int mid = 0;\n\n        explicit Level(int m)\n           \
    \ : routing(m), count(std::size_t(m) + 1), sum(count.size()) {}\n        int map(int\
    \ i, bool bit) const {\n            int r = routing.rank1(i);\n            return\
    \ bit ? mid + r : i - r;\n        }\n\n        void build() {\n            routing.build();\n\
    \            for (auto [start, length] : blocks)\n                for (int i =\
    \ 1; i < length; ++i) {\n                    if ((i & -i) <= length - i) {\n \
    \                       int j = i + (i & -i);\n                        count[start\
    \ + j] += count[start + i];\n                        sum[start + j] = sum[start\
    \ + j] + sum[start + i];\n                    }\n                }\n        }\n\
    \n        // Sorted Fenwick paths. Advance the smaller index until both meet or\
    \ exit.\n        void move_in_block(int i, int j, Acc old, Acc now, int key, bool\
    \ same_weight) {\n            auto [s, n] = blocks[key];\n            unsigned\
    \ x = i - s + 1, y = j - s + 1;\n            while (x != y && (x <= unsigned(n)\
    \ || y <= unsigned(n))) {\n                if (x < y) {\n                    --count[s\
    \ + x];\n                    sum[s + x] = sum[s + x] - old;\n                \
    \    x += x & -x;\n                } else {\n                    ++count[s + y];\n\
    \                    sum[s + y] = sum[s + y] + now;\n                    y +=\
    \ y & -y;\n                }\n            }\n            if (!same_weight)\n \
    \               for (; x <= unsigned(n); x += x & -x)\n                    sum[s\
    \ + x] = (sum[s + x] - old) + now;\n        }\n\n        void change(int i, int\
    \ dc, Acc old, Acc now, int key) {\n            auto [start, length] = blocks[key];\n\
    \            for (unsigned z = i - start + 1; z <= unsigned(length); z += z &\
    \ -z) {\n                i = start + z;\n                count[i] += dc;\n   \
    \             sum[i] = (sum[i] - old) + now;\n            }\n        }\n\n   \
    \     template <bool C = true, bool S = true>\n        Aggregate range(int l,\
    \ int r, int key) const {\n            if (l == r) return {};\n            int\
    \ start = blocks[key].start;\n            l -= start;\n            r -= start;\n\
    \            assert(0 <= l && l < r && r <= blocks[key].length);\n           \
    \ Aggregate a;\n            for (; r; r &= r - 1) {\n                if constexpr\
    \ (C) a.count += count[start + r];\n                if constexpr (S) a.sum = a.sum\
    \ + sum[start + r];\n            }\n            for (; l; l &= l - 1) {\n    \
    \            if constexpr (C) a.count -= count[start + l];\n                if\
    \ constexpr (S) a.sum = a.sum - sum[start + l];\n            }\n            return\
    \ a;\n        }\n\n        // Longest block-local prefix accepted by a monotone\
    \ predicate.\n        template <class Predicate>\n        Aggregate max_prefix(int\
    \ key, Predicate accept) const {\n            auto [start, length] = blocks[key];\n\
    \            Aggregate a;\n            int i = 0;\n            for (int step =\
    \ std::bit_floor(unsigned(length)); step; step >>= 1) {\n                int j\
    \ = i + step;\n                if (j > length) continue;\n                Aggregate\
    \ next = a;\n                next.sum = next.sum + sum[start + j];\n         \
    \       next.count += count[start + j];\n                if (accept(next)) {\n\
    \                    i = j;\n                    a = next;\n                }\n\
    \            }\n            return a;\n        }\n    };\n    // With few levels,\
    \ two rank operations per level are cheaper than\n    // binary searches in long\
    \ leaves. The cutoff is a tuning parameter.\n    static constexpr int shallow_levels\
    \ = 6;\n    std::vector<T> keys;\n    // States for position i occupy [offset[i],\
    \ offset[i+1]) in key order.\n    std::vector<int> offset, code, current;\n  \
    \  std::vector<int> leaf_position;\n    std::vector<Acc> weights;\n    std::vector<Level>\
    \ levels;\n    // At the root every position is active: a sum-only BIT suffices.\n\
    \    std::vector<Acc> root;\n    void root_change(int i, Acc old, Acc now) {\n\
    \        for (unsigned j = i + 1; j < root.size(); j += j & -j)\n            root[j]\
    \ = (root[j] - old) + now;\n    }\n\n    Acc root_sum(int l, int r) const {\n\
    \        Acc ans{};\n        for (; r; r &= r - 1) ans = ans + root[r];\n    \
    \    for (; l; l &= l - 1) ans = ans - root[l];\n        return ans;\n    }\n\n\
    \    void check_range(int l, int r) const {\n        assert(0 <= l && l <= r &&\
    \ r <= size());\n        (void)l;\n        (void)r;\n    }\n\n    void check_index(int\
    \ i) const {\n        assert(0 <= i && i < size());\n        (void)i;\n    }\n\
    \n    int lower(const T& x) const {\n        return std::lower_bound(keys.begin(),\
    \ keys.end(), x) - keys.begin();\n    }\n\n    template <bool C, bool S>\n   \
    \ Aggregate below(int l, int r, const T& x) const {\n        int v = lower(x);\n\
    \        if (!v) return {};\n        if (v == int(keys.size())) return {r - l,\
    \ S ? root_sum(l, r) : Acc{}};\n        l = offset[l];\n        r = offset[r];\n\
    \        int d = int(levels.size());\n        Aggregate res;\n        for (auto&\
    \ a : levels) {\n            int i = a.routing.rank1(l), j = a.routing.rank1(r);\n\
    \            if ((v >> --d) & 1) {\n                auto b = a.template range<C,\
    \ S>(l - i, r - j, (v >> d) ^ 1);\n                res.count += b.count;\n   \
    \             res.sum = res.sum + b.sum;\n                l = a.mid + i;\n   \
    \             r = a.mid + j;\n            } else {\n                l -= i;\n\
    \                r -= j;\n            }\n        }\n\n        return res;\n  \
    \  }\n\n    enum class Selection { Key, SumK, MinCount };\n    // k is one-based\
    \ for key selection and a count for SumK.\n    template <Selection Mode, bool\
    \ Desc>\n    auto select(int l, int r, int k, Acc target = {}) const {\n     \
    \   l = offset[l];\n        r = offset[r];\n        int v = 0, used = 0;\n   \
    \     Acc acc{};\n        for (auto& a : levels) {\n            int i = a.routing.rank1(l),\
    \ j = a.routing.rank1(r);\n            int l0 = l - i, r0 = r - j, l1 = a.mid\
    \ + i, r1 = a.mid + j;\n            auto first = a.template range<true, Mode !=\
    \ Selection::Key>(\n                Desc ? l1 : l0, Desc ? r1 : r0, 2 * v + Desc);\n\
    \            bool skip;\n            if constexpr (Mode == Selection::MinCount)\n\
    \                skip = first.sum < target;\n            else\n              \
    \  skip = first.count < k;\n            if (skip) {\n                if constexpr\
    \ (Mode == Selection::MinCount) {\n                    used += first.count;\n\
    \                    target = target - first.sum;\n                } else {\n\
    \                    k -= first.count;\n                    if constexpr (Mode\
    \ == Selection::SumK) acc = acc + first.sum;\n                }\n            }\n\
    \            bool bit = Desc != skip;\n            v = 2 * v + bit;\n        \
    \    l = bit ? l1 : l0;\n            r = bit ? r1 : r0;\n        }\n\n       \
    \ if constexpr (Mode == Selection::Key)\n            return T(keys[v]);\n    \
    \    else {\n            // Equal keys retain original position order; descending\
    \ reverses ties.\n            auto& a = levels.back();\n            auto base\
    \ = a.range(a.blocks[v].start, Desc ? r : l, v);\n            if constexpr (Mode\
    \ == Selection::SumK) {\n                int limit = base.count + (Desc ? -k :\
    \ k);\n                auto cut = a.max_prefix(\n                    v, [&](const\
    \ Aggregate& x) { return x.count <= limit; });\n                return Acc(acc\
    \ + (Desc ? base.sum - cut.sum : cut.sum - base.sum));\n            } else if\
    \ constexpr (Desc) {\n                Acc limit = base.sum - target;\n       \
    \         auto cut = a.max_prefix(\n                    v, [&](const Aggregate&\
    \ x) { return !(limit < x.sum); });\n                return used + (base.count\
    \ - cut.count);\n            } else {\n                // A strict comparison\
    \ stops before the first qualifying prefix.\n                Acc limit = base.sum\
    \ + target;\n                auto cut =\n                    a.max_prefix(v, [&](const\
    \ Aggregate& x) { return x.sum < limit; });\n                return used + (cut.count\
    \ - base.count) + 1;\n            }\n        }\n    }\n\n    template <class Weight>\n\
    \    void build(const std::vector<T>& initial_keys,\n               const std::vector<Weight>&\
    \ initial_weights,\n               const std::vector<std::pair<int, T>>& update_candidates)\
    \ {\n#ifdef M1UNE_OFFLINE_POINT_UPDATE_WAVELET_MATRIX_SUM_PROFILE\n        using\
    \ ProfileClock = std::chrono::steady_clock;\n        using namespace offline_point_update_wavelet_matrix_sum_detail;\n\
    \        construction_profile = ConstructionProfile();\n        auto start = ProfileClock::now();\n\
    \        auto elapsed = [&] {\n            auto end = ProfileClock::now();\n \
    \           auto duration = end - start;\n            start = end;\n         \
    \   return std::chrono::duration_cast<std::chrono::nanoseconds>(duration)\n  \
    \              .count();\n        };\n#endif\n        assert(initial_keys.size()\
    \ == initial_weights.size());\n        assert(initial_keys.size() <= std::size_t(std::numeric_limits<int>::max()));\n\
    \        const auto& init = initial_keys;\n        const auto& candidates = update_candidates;\n\
    \        int n = int(init.size());\n        offset.resize(init.size() + 1);\n\
    \        current.resize(init.size());\n        weights.reserve(n);\n        for\
    \ (const auto& value : initial_weights)\n            weights.push_back(static_cast<Sum>(value));\n\
    \        root.resize(init.size() + 1);\n        std::vector<std::pair<int, T>>\
    \ pairs;\n        pairs.reserve(init.size() + candidates.size());\n        pairs.insert(pairs.end(),\
    \ candidates.begin(), candidates.end());\n        for (int i = 0; i < n; ++i)\
    \ pairs.emplace_back(i, init[i]);\n        std::sort(pairs.begin(), pairs.end(),\
    \ [](const auto& a, const auto& b) {\n            return a.first != b.first ?\
    \ a.first < b.first : a.second < b.second;\n        });\n        pairs.erase(std::unique(pairs.begin(),\
    \ pairs.end(),\n                                [](const auto& a, const auto&\
    \ b) {\n                                    return a.first == b.first &&\n   \
    \                                        equiv(a.second, b.second);\n        \
    \                        }),\n                    pairs.end());\n        assert(pairs.size()\
    \ <= std::size_t(std::numeric_limits<int>::max()));\n        int m = int(pairs.size());\n\
    \        keys.reserve(m);\n        for (auto& [i, x] : pairs) {\n            assert(0\
    \ <= i && i < n);\n            keys.push_back(x);\n        }\n\n        std::sort(keys.begin(),\
    \ keys.end());\n        keys.erase(std::unique(keys.begin(), keys.end(), equiv),\
    \ keys.end());\n#ifdef M1UNE_OFFLINE_POINT_UPDATE_WAVELET_MATRIX_SUM_PROFILE\n\
    \        construction_profile.registration_nanoseconds = elapsed();\n#endif\n\
    \        code.resize(m);\n        std::vector<int> order(m), next(m);\n      \
    \  for (int p = 0; p < m; ++p) {\n            const auto& [i, x] = pairs[p];\n\
    \            ++offset[i + 1];\n            code[p] = lower(x);\n            order[p]\
    \ = p;\n            if (equiv(init[i], x)) current[i] = p;\n        }\n#ifdef\
    \ M1UNE_OFFLINE_POINT_UPDATE_WAVELET_MATRIX_SUM_PROFILE\n        construction_profile.flatten_nanoseconds\
    \ = elapsed();\n#endif\n        for (int i = 0; i < n; ++i) {\n            offset[i\
    \ + 1] += offset[i];\n            root[i + 1] = root[i + 1] + weights[i];\n  \
    \          int step = (i + 1) & -(i + 1);\n            if (step <= n - (i + 1))\n\
    \                root[i + 1 + step] = root[i + 1 + step] + root[i + 1];\n    \
    \    }\n\n#ifdef M1UNE_OFFLINE_POINT_UPDATE_WAVELET_MATRIX_SUM_PROFILE\n     \
    \   construction_profile.handle_nanoseconds = elapsed();\n#endif\n        const\
    \ int max_key = std::max(0, int(keys.size()) - 1);\n        const int h = std::max(1,\
    \ int(std::bit_width(unsigned(max_key))));\n        levels.reserve(h);\n     \
    \   for (int d = h - 1; d >= 0; --d) {\n            auto& a = levels.emplace_back(m);\n\
    \            for (int i = 0; i < m; ++i) {\n                if ((code[order[i]]\
    \ >> d) & 1)\n                    a.routing.bits[i / 64] |= std::uint64_t(1) <<\
    \ (i % 64);\n                else\n                    ++a.mid;\n            }\n\
    \            int dest[] = {0, a.mid};\n            for (int p : order) {\n   \
    \             int j = dest[(code[p] >> d) & 1]++;\n                next[j] = p;\n\
    \                int i = pairs[p].first;\n                if (current[i] == p)\
    \ {\n                    a.count[j + 1] = 1;\n                    a.sum[j + 1]\
    \ = weights[i];\n                }\n            }\n            // Equal prefixes\
    \ occupy contiguous runs after stable partition.\n            a.blocks.resize(1\
    \ + (max_key >> d));\n            for (int j = 0; j < m; ++j) {\n            \
    \    auto& b = a.blocks[code[next[j]] >> d];\n                if (b.length ==\
    \ 0) b.start = j;\n                assert(b.start + b.length == j);\n        \
    \        ++b.length;\n            }\n            a.build();\n            order.swap(next);\n\
    \        }\n\n        // Within a leaf, positions are sorted and unique. Reuse\
    \ the\n        // construction permutation for direct rank queries.\n        if\
    \ (h > shallow_levels) {\n            for (int& p : order) p = pairs[p].first;\n\
    \            leaf_position.swap(order);\n        }\n#ifdef M1UNE_OFFLINE_POINT_UPDATE_WAVELET_MATRIX_SUM_PROFILE\n\
    \        construction_profile.initialization_nanoseconds = elapsed();\n#endif\n\
    \    }\n\n    void replace(int i, int p, const Sum& value, bool keep_weight =\
    \ false) {\n        const Acc w = value;\n        const Acc old = weights[i];\n\
    \        const bool same_weight = keep_weight || unchanged(old, w);\n        if\
    \ (p == current[i]) {\n            if (same_weight) return;\n            int key\
    \ = code[p], d = int(levels.size());\n            for (auto& level : levels) {\n\
    \                int prefix = key >> --d;\n                p = level.map(p, prefix\
    \ & 1);\n                level.change(p, 0, old, w, prefix);\n            }\n\
    \            root_change(i, old, w);\n            weights[i] = w;\n          \
    \  return;\n        }\n\n        int q = current[i], next = p;\n        int d\
    \ = int(levels.size()), x0 = code[q], x1 = code[p];\n        // Both keys follow\
    \ the same prefix above their highest differing bit.\n        const int h = std::bit_width(unsigned(x0\
    \ ^ x1));\n        // Candidates of one position are consecutive and sorted by\
    \ key.\n        // Every intervening candidate has this common prefix too. Each\n\
    \        // stable partition therefore preserves their signed distance.\n    \
    \    const int gap = p - q;\n        auto a = levels.begin();\n        for (;\
    \ d > h; ++a) {\n            --d;\n            const int prefix = x0 >> d;\n \
    \           q = a->map(q, prefix & 1);\n#ifdef M1UNE_CHECK_WM_GAP\n          \
    \  assert(q + gap == a->map(next, prefix & 1));\n#endif\n            next = q\
    \ + gap;\n            a->move_in_block(q, next, old, w, prefix, same_weight);\n\
    \        }\n\n        for (; d > 0; ++a) {\n            --d;\n            q =\
    \ a->map(q, (x0 >> d) & 1);\n            next = a->map(next, (x1 >> d) & 1);\n\
    \            a->change(q, -1, old, {}, x0 >> d);\n            a->change(next,\
    \ 1, {}, w, x1 >> d);\n        }\n\n        if (!same_weight) root_change(i, old,\
    \ w);\n        current[i] = p;\n        weights[i] = w;\n    }\n\n    int find_candidate_state(int\
    \ position, const T& key) const {\n        auto first = code.begin() + offset[position];\n\
    \        auto last = code.begin() + offset[position + 1];\n        auto iterator\
    \ = std::lower_bound(\n            first, last, key,\n            [&](int key_index,\
    \ const T& value) { return keys[key_index] < value; });\n        if (iterator\
    \ == last || !equiv(keys[*iterator], key)) {\n            return -1;\n       \
    \ }\n\n        return int(iterator - code.begin());\n    }\n\n   public:\n   \
    \ using value_type = T;\n    using sum_type = Sum;\n\n    OfflinePointUpdateWaveletMatrixSum(\n\
    \        const std::vector<T>& initial_values,\n        const std::vector<std::pair<int,\
    \ T>>& update_candidates)\n        requires std::convertible_to<T, Sum>\n    {\n\
    \        build(initial_values, initial_values, update_candidates);\n    }\n\n\
    \    template <class Weight = Sum>\n        requires(std::same_as<Weight, Sum>\
    \ ||\n                 (std::same_as<Weight, T> && std::integral<T> && sizeof(T)\
    \ <= 4 &&\n                  std::same_as<Sum, long long>))\n    OfflinePointUpdateWaveletMatrixSum(\n\
    \        const std::vector<T>& initial_keys, const std::vector<Weight>& initial_weights,\n\
    \        const std::vector<std::pair<int, T>>& update_candidates) {\n        build(initial_keys,\
    \ initial_weights, update_candidates);\n    }\n\n    int size() const {\n    \
    \    return int(current.size());\n    }\n\n    bool empty() const {\n        return\
    \ current.empty();\n    }\n\n    T access(int position) const {\n        check_index(position);\n\
    \        return keys[code[current[position]]];\n    }\n\n    T operator[](int\
    \ position) const {\n        return access(position);\n    }\n\n    Sum weight(int\
    \ position) const {\n        check_index(position);\n        return weights[position];\n\
    \    }\n\n    std::pair<T, Sum> get(int position) const {\n        check_index(position);\n\
    \        return std::pair<T, Sum>(access(position), weight(position));\n    }\n\
    \n    void set(int position, T key)\n        requires std::convertible_to<T, Sum>\n\
    \    {\n        set(position, key, static_cast<Sum>(key));\n    }\n\n    void\
    \ set(int position, T key, const Sum& new_weight) {\n        check_index(position);\n\
    \        int state = find_candidate_state(position, key);\n        assert(state\
    \ != -1);\n        if (state == -1) return;\n        replace(position, state,\
    \ new_weight);\n    }\n\n    void set_value(int position, T key) {\n        check_index(position);\n\
    \        int state = find_candidate_state(position, key);\n        assert(state\
    \ != -1);\n        if (state == -1) return;\n        if (state == current[position])\
    \ return;\n        replace(position, state, weights[position], true);\n    }\n\
    \n    void set_weight(int position, const Sum& new_weight) {\n        check_index(position);\n\
    \        replace(position, current[position], new_weight);\n    }\n\n    void\
    \ add_weight(int position, const Sum& delta) {\n        check_index(position);\n\
    \        set_weight(position, Sum(weights[position] + Acc(delta)));\n    }\n\n\
    \    int rank(T x, int l, int r) const {\n        check_range(l, r);\n       \
    \ int v = lower(x);\n        if (v == int(keys.size()) || !equiv(keys[v], x))\
    \ return 0;\n        const auto& a = levels.back();\n        if (leaf_position.empty())\
    \ {\n            l = offset[l];\n            r = offset[r];\n            int d\
    \ = int(levels.size());\n            for (const auto& level : levels) {\n    \
    \            bool bit = (v >> --d) & 1;\n                l = level.map(l, bit);\n\
    \                r = level.map(r, bit);\n            }\n            return a.template\
    \ range<true, false>(l, r, v).count;\n        }\n\n        auto [start, len] =\
    \ a.blocks[v];\n        auto first = leaf_position.begin() + start;\n        auto\
    \ last = first + len;\n        auto left = std::lower_bound(first, last, l);\n\
    \        auto right = std::lower_bound(left, last, r);\n        return a\n   \
    \         .template range<true, false>(int(left - leaf_position.begin()),\n  \
    \                                       int(right - leaf_position.begin()), v)\n\
    \            .count;\n    }\n\n    int rank(T x, int r) const {\n        return\
    \ rank(x, 0, r);\n    }\n\n    int range_freq(int l, int r, T x) const {\n   \
    \     check_range(l, r);\n        return below<true, false>(l, r, x).count;\n\
    \    }\n\n    int range_freq(int l, int r, T x, T y) const {\n        check_range(l,\
    \ r);\n        if (!(x < y)) return 0;\n        return range_freq(l, r, y) - range_freq(l,\
    \ r, x);\n    }\n\n    Sum range_sum(int l, int r) const {\n        check_range(l,\
    \ r);\n        return Sum(root_sum(l, r));\n    }\n\n    Sum range_sum(int l,\
    \ int r, T x) const {\n        check_range(l, r);\n        return Sum(below<false,\
    \ true>(l, r, x).sum);\n    }\n\n    Sum range_sum(int l, int r, T x, T y) const\
    \ {\n        check_range(l, r);\n        if (!(x < y)) return {};\n        return\
    \ Sum(below<false, true>(l, r, y).sum - below<false, true>(l, r, x).sum);\n  \
    \  }\n\n    T kth_smallest(int l, int r, int k) const {\n        check_range(l,\
    \ r);\n        assert(0 <= k && k < r - l);\n        return select<Selection::Key,\
    \ false>(l, r, k + 1);\n    }\n\n    T kth_largest(int l, int r, int k) const\
    \ {\n        check_range(l, r);\n        assert(0 <= k && k < r - l);\n      \
    \  return select<Selection::Key, true>(l, r, k + 1);\n    }\n\n    Sum sum_k_smallest(int\
    \ l, int r, int k) const {\n        check_range(l, r);\n        assert(0 <= k\
    \ && k <= r - l);\n        return k ? Sum(select<Selection::SumK, false>(l, r,\
    \ k)) : Sum{};\n    }\n\n    Sum sum_k_largest(int l, int r, int k) const {\n\
    \        check_range(l, r);\n        assert(0 <= k && k <= r - l);\n        return\
    \ k ? Sum(select<Selection::SumK, true>(l, r, k)) : Sum{};\n    }\n\n    std::optional<T>\
    \ prev_value(int l, int r, T x) const {\n        int k = range_freq(l, r, x);\n\
    \        if (!k) return {};\n        return kth_smallest(l, r, k - 1);\n    }\n\
    \n    std::optional<T> next_value(int l, int r, T x) const {\n        int k =\
    \ range_freq(l, r, x);\n        if (k == r - l) return {};\n        return kth_smallest(l,\
    \ r, k);\n    }\n\n    std::optional<int> min_count_smallest_sum_at_least(int\
    \ l, int r,\n                                                       const Sum&\
    \ t) const {\n        check_range(l, r);\n        assert(Sum{} < t);\n       \
    \ if (range_sum(l, r) < t) return {};\n        return select<Selection::MinCount,\
    \ false>(l, r, 0, t);\n    }\n\n    std::optional<int> min_count_largest_sum_at_least(int\
    \ l, int r,\n                                                      const Sum&\
    \ t) const {\n        check_range(l, r);\n        assert(Sum{} < t);\n       \
    \ if (range_sum(l, r) < t) return {};\n        return select<Selection::MinCount,\
    \ true>(l, r, 0, t);\n    }\n};\n\ntemplate <class T, class Weight>\n    requires(!std::same_as<T,\
    \ Weight>)\nOfflinePointUpdateWaveletMatrixSum(const std::vector<T>&, const std::vector<Weight>&,\n\
    \                                   const std::vector<std::pair<int, T>>&)\n \
    \   -> OfflinePointUpdateWaveletMatrixSum<T, Weight>;\n\n}  // namespace ds\n\
    }  // namespace m1une\n\n\n#line 1 \"utilities/fast_io.hpp\"\n\n\n\n#line 5 \"\
    utilities/fast_io.hpp\"\n#include <array>\n#include <cerrno>\n#include <charconv>\n\
    #line 9 \"utilities/fast_io.hpp\"\n#include <cstdio>\n#include <cstdlib>\n#line\
    \ 12 \"utilities/fast_io.hpp\"\n#include <cstring>\n#include <iterator>\n#include\
    \ <string>\n#include <sys/stat.h>\n#line 18 \"utilities/fast_io.hpp\"\n#include\
    \ <unistd.h>\n#line 20 \"utilities/fast_io.hpp\"\n\nnamespace m1une {\nnamespace\
    \ utilities {\n\nstruct FastOutput;\n\nnamespace internal {\n\n// Shared with\
    \ the convenience helpers in template.hpp.\ninline FastOutput* standard_output_instance\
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
    \ m1une\n\n\n#line 6 \"verify/ds/wavelet_matrix/offline_point_update_wavelet_matrix_sum.test.cpp\"\
    \n\n#line 11 \"verify/ds/wavelet_matrix/offline_point_update_wavelet_matrix_sum.test.cpp\"\
    \n#include <random>\n#line 15 \"verify/ds/wavelet_matrix/offline_point_update_wavelet_matrix_sum.test.cpp\"\
    \n\nnamespace {\n\nvoid test_sum_types() {\n    using m1une::ds::OfflinePointUpdateWaveletMatrixSum;\n\
    \    const std::vector<int> billion(3, 1'000'000'000);\n    const std::vector<int>\
    \ keys = {0, 1, 0};\n    OfflinePointUpdateWaveletMatrixSum<int> values(billion,\
    \ {});\n    OfflinePointUpdateWaveletMatrixSum<int> weighted(keys, billion, {});\n\
    \    OfflinePointUpdateWaveletMatrixSum deduced(keys, billion, {});\n    static_assert(std::is_same_v<decltype(deduced),\
    \ decltype(values)>);\n    static_assert(std::is_same_v<decltype(values.range_sum(0,\
    \ 3)), long long>);\n    assert(values.range_sum(0, 3) == 3'000'000'000LL);\n\
    \    assert(weighted.sum_k_smallest(0, 3, 3) == 3'000'000'000LL);\n    assert(weighted.range_sum(0,\
    \ 3, 1) == 2'000'000'000LL);\n\n    OfflinePointUpdateWaveletMatrixSum<int, int>\
    \ narrow(keys, {});\n    static_assert(std::is_same_v<decltype(narrow.range_sum(0,\
    \ 3)), int>);\n    assert(narrow.range_sum(0, 3) == 1);\n}\n\nvoid test_weight_replacement()\
    \ {\n    using WM = m1une::ds::OfflinePointUpdateWaveletMatrixSum<int>;\n    constexpr\
    \ auto low = std::numeric_limits<long long>::min();\n    constexpr auto high =\
    \ std::numeric_limits<long long>::max();\n    WM wm(std::vector<int>{0}, std::vector<long\
    \ long>{low}, {});\n    for (long long weight : {0LL, low, high, low, 0LL}) {\n\
    \        wm.set_weight(0, weight);\n        assert(wm.weight(0) == weight);\n\
    \        assert(wm.range_sum(0, 1) == weight);\n        assert(wm.sum_k_smallest(0,\
    \ 1, 1) == weight);\n    }\n\n    // Removing -1 before adding -2 would temporarily\
    \ exceed the sum type.\n    std::vector<int> keys(4, 0);\n    std::vector<long\
    \ long> weights = {-1, high, 1, 0};\n    WM same_sign(keys, weights, {});\n  \
    \  same_sign.set_weight(0, -2);\n    assert(same_sign.range_sum(0, 4) == high\
    \ - 1);\n}\n\nusing WM = m1une::ds::OfflinePointUpdateWaveletMatrixSum<int, long\
    \ long>;\n\nvoid check_range(\n    const WM& wm, const std::vector<int>& keys,\n\
    \    const std::vector<long long>& weights, int left, int right,\n    int lower,\
    \ int upper\n) {\n    std::vector<std::pair<int, int>> order;\n    long long total\
    \ = 0, below_sum = 0, between_sum = 0;\n    int below = 0, between = 0;\n    std::optional<int>\
    \ prev, next;\n    for (int i = left; i < right; ++i) {\n        order.emplace_back(keys[i],\
    \ i);\n        total += weights[i];\n        if (keys[i] < upper) {\n        \
    \    ++below;\n            below_sum += weights[i];\n            if (!prev ||\
    \ *prev < keys[i]) prev = keys[i];\n        }\n        if (lower <= keys[i] &&\
    \ keys[i] < upper) {\n            ++between;\n            between_sum += weights[i];\n\
    \        }\n        if (lower <= keys[i] && (!next || keys[i] < *next)) next =\
    \ keys[i];\n    }\n    assert(wm.rank(lower, right) ==\n           std::count(keys.begin(),\
    \ keys.begin() + right, lower));\n    assert(wm.range_freq(left, right, upper)\
    \ == below);\n    assert(wm.range_freq(left, right, lower, upper) == between);\n\
    \    assert(wm.range_sum(left, right) == total);\n    assert(wm.range_sum(left,\
    \ right, upper) == below_sum);\n    assert(wm.range_sum(left, right, lower, upper)\
    \ == between_sum);\n    assert(wm.prev_value(left, right, upper) == prev);\n \
    \   assert(wm.next_value(left, right, lower) == next);\n\n    std::sort(order.begin(),\
    \ order.end());\n    bool nonnegative = std::all_of(weights.begin(), weights.end(),\n\
    \                                   [](long long w) { return w >= 0; });\n   \
    \ for (bool largest : {false, true}) {\n        if (largest) std::reverse(order.begin(),\
    \ order.end());\n        auto min_count = [&](long long target) {\n          \
    \  return largest ? wm.min_count_largest_sum_at_least(left, right, target)\n \
    \                          : wm.min_count_smallest_sum_at_least(left, right, target);\n\
    \        };\n        long long sum = 0;\n        for (int k = 0; k <= right -\
    \ left; ++k) {\n            assert((largest ? wm.sum_k_largest(left, right, k)\n\
    \                            : wm.sum_k_smallest(left, right, k)) == sum);\n \
    \           if (k == right - left) break;\n            auto [key, position] =\
    \ order[k];\n            assert((largest ? wm.kth_largest(left, right, k)\n  \
    \                          : wm.kth_smallest(left, right, k)) == key);\n     \
    \       if (nonnegative && weights[position] > 0) {\n                // Both ends\
    \ of the target interval must give the first such k.\n                assert(min_count(sum\
    \ + 1) == k + 1);\n                assert(min_count(sum + weights[position]) ==\
    \ k + 1);\n            }\n            sum += weights[position];\n        }\n \
    \       if (nonnegative) assert(!min_count(total + 1));\n    }\n}\n\nvoid test_randomized()\
    \ {\n    std::mt19937 rng(712367);\n    for (int n = 0; n <= 16; ++n) {\n    \
    \    for (bool allow_negative : {false, true}) {\n            std::vector<int>\
    \ keys(n);\n            std::vector<long long> weights(n);\n            std::vector<std::pair<int,\
    \ int>> candidates;\n            for (int i = 0; i < n; ++i) {\n             \
    \   keys[i] = int(rng() % 5) - 2;\n                weights[i] = i % 3 == 1 ? 1LL\
    \ << 34 : 0;\n                for (int j = 0; j < 4; ++j) {\n                \
    \    candidates.emplace_back(i, int(rng() % 7) - 3);\n                }\n    \
    \        }\n            WM wm(keys, weights, candidates);\n            assert(wm.size()\
    \ == n && wm.empty() == (n == 0));\n            check_range(wm, keys, weights,\
    \ 0, n, -1, 2);\n            for (int step = 0; n && step < 50; ++step) {\n  \
    \              auto [i, key] = candidates[rng() % candidates.size()];\n      \
    \          long long w = int(rng() % 9) - (allow_negative ? 4 : 0);\n        \
    \        switch (step % 5) {\n                    case 0:\n                  \
    \      if (key < 0 && !allow_negative) continue;\n                        wm.set(i,\
    \ key);\n                        keys[i] = key;\n                        weights[i]\
    \ = key;\n                        break;\n                    case 1:\n      \
    \                  wm.set(i, key, w);\n                        keys[i] = key;\n\
    \                        weights[i] = w;\n                        break;\n   \
    \                 case 2:\n                        wm.set_value(i, key);\n   \
    \                     keys[i] = key;\n                        break;\n       \
    \             case 3:\n                        wm.set_weight(i, w);\n        \
    \                weights[i] = w;\n                        break;\n           \
    \         case 4:\n                        wm.add_weight(i, w - weights[i]);\n\
    \                        weights[i] = w;\n                        break;\n   \
    \             }\n                assert(wm[i] == keys[i] && wm.weight(i) == weights[i]);\n\
    \                assert(wm.get(i) == std::make_pair(keys[i], weights[i]));\n \
    \               int left = rng() % (n + 1), right = rng() % (n + 1);\n       \
    \         if (left > right) std::swap(left, right);\n                int lower\
    \ = int(rng() % 9) - 4, upper = int(rng() % 9) - 4;\n                check_range(wm,\
    \ keys, weights, left, right, lower, upper);\n                check_range(wm,\
    \ keys, weights, 0, n, lower, upper);\n            }\n        }\n    }\n}\n\n\
    struct Key {\n    int value;\n    bool operator<(Key other) const { return value\
    \ < other.value; }\n};\n\nstruct Weight {\n    int value = 0;\n    Weight operator+(Weight\
    \ rhs) const { return {value + rhs.value}; }\n    Weight operator-(Weight rhs)\
    \ const { return {value - rhs.value}; }\n    bool operator<(Weight rhs) const\
    \ { return value < rhs.value; }\n};\n\nvoid test_custom_types() {\n    using m1une::ds::OfflinePointUpdateWaveletMatrixSum;\n\
    \    std::vector<Key> keys = {Key{2}, Key{1}, Key{1}};\n    std::vector<Weight>\
    \ weights = {Weight{4}, Weight{0}, Weight{3}};\n    std::vector<std::pair<int,\
    \ Key>> candidates;\n    candidates.emplace_back(0, Key{1});\n    OfflinePointUpdateWaveletMatrixSum\
    \ wm(keys, weights, candidates);\n    static_assert(std::is_same_v<decltype(wm),\n\
    \                  OfflinePointUpdateWaveletMatrixSum<Key, Weight>>);\n    wm.set_value(0,\
    \ Key{1});\n    assert(wm.rank(Key{1}, 3) == 3);\n    assert(wm.sum_k_smallest(0,\
    \ 3, 1).value == 4);\n    assert(wm.sum_k_largest(0, 3, 1).value == 3);\n    wm.add_weight(2,\
    \ Weight{1});\n    assert(wm.min_count_largest_sum_at_least(0, 3, Weight{5}) ==\
    \ 3);\n\n    // The two-argument constructor only needs conversion to Sum.\n \
    \   OfflinePointUpdateWaveletMatrixSum<int, double> converted({3, 4}, {});\n \
    \   assert(converted.range_sum(0, 2) == 7);\n}\n\nvoid test_block_boundaries()\
    \ {\n    std::mt19937 rng(32);\n    for (int m : {63, 64, 65, 127, 128, 129, 1024})\
    \ {\n        std::vector<int> keys = {0, 1, 2, 3};\n        std::vector<long long>\
    \ weights = {0, 2, 0, 4};\n        std::vector<std::pair<int, int>> candidates;\n\
    \        for (int x = 0; x < m - 3; ++x) candidates.emplace_back(1, x);\n    \
    \    candidates.emplace_back(1, 2);\n        std::shuffle(candidates.begin(),\
    \ candidates.end(), rng);\n        WM wm(keys, weights, candidates);\n       \
    \ for (int step = 0; step < 100; ++step) {\n            int x = step % 4 == 0\
    \ ? 2 : int(rng() % (m - 3));\n            keys[1] = x;\n            if (step\
    \ % 2) wm.set_value(1, x);\n            else wm.set(1, x, weights[1] = rng() %\
    \ 8);\n            wm.set(1, x, weights[1]);\n            assert(wm.rank(x, 1,\
    \ 3) == 1 + (x == 2));\n            check_range(wm, keys, weights, 0, 4, x, x\
    \ + 1);\n        }\n    }\n\n    constexpr auto low = std::numeric_limits<long\
    \ long>::min();\n    constexpr auto high = std::numeric_limits<long long>::max();\n\
    \    std::vector<std::pair<int, int>> candidates;\n    candidates.emplace_back(0,\
    \ 1);\n    WM wm({0, 2, 3}, std::vector<long long>{low, 0, 0}, candidates);\n\
    \    wm.set(0, 1, high);\n    assert(wm.sum_k_smallest(0, 3, 1) == high);\n  \
    \  assert(wm.min_count_largest_sum_at_least(0, 3, high) == 3);\n    wm.set(0,\
    \ 0, low);\n    assert(wm.range_sum(0, 3, 1) == low);\n}\n\nstruct Query {\n \
    \   int type, left, right, value;\n};\n\n}  // namespace\n\nint main() {\n   \
    \ test_sum_types();\n    test_weight_replacement();\n    test_randomized();\n\
    \    test_custom_types();\n    test_block_boundaries();\n    m1une::utilities::FastInput\
    \ input;\n    m1une::utilities::FastOutput output;\n    int n, q;\n    input >>\
    \ n >> q;\n    std::vector<int> values(n);\n    for (int& value : values) input\
    \ >> value;\n    std::vector<Query> queries(q);\n    std::vector<std::pair<int,\
    \ int>> candidates;\n    for (auto& [type, left, right, value] : queries) {\n\
    \        input >> type >> left;\n        if (type == 1) input >> right;\n    \
    \    input >> value;\n        if (type == 0) candidates.emplace_back(left, value);\n\
    \    }\n    WM wm(values, candidates);\n    for (auto [type, left, right, value]\
    \ : queries) {\n        if (type == 0) wm.set(left, value);\n        else output\
    \ << wm.rank(value, left, right) << '\\n';\n    }\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/point_set_range_frequency\"\
    \n\n#define M1UNE_CHECK_WM_GAP\n#include \"../../../ds/wavelet_matrix/offline_point_update_wavelet_matrix_sum.hpp\"\
    \n#include \"../../../utilities/fast_io.hpp\"\n\n#include <algorithm>\n#include\
    \ <cassert>\n#include <limits>\n#include <optional>\n#include <random>\n#include\
    \ <type_traits>\n#include <utility>\n#include <vector>\n\nnamespace {\n\nvoid\
    \ test_sum_types() {\n    using m1une::ds::OfflinePointUpdateWaveletMatrixSum;\n\
    \    const std::vector<int> billion(3, 1'000'000'000);\n    const std::vector<int>\
    \ keys = {0, 1, 0};\n    OfflinePointUpdateWaveletMatrixSum<int> values(billion,\
    \ {});\n    OfflinePointUpdateWaveletMatrixSum<int> weighted(keys, billion, {});\n\
    \    OfflinePointUpdateWaveletMatrixSum deduced(keys, billion, {});\n    static_assert(std::is_same_v<decltype(deduced),\
    \ decltype(values)>);\n    static_assert(std::is_same_v<decltype(values.range_sum(0,\
    \ 3)), long long>);\n    assert(values.range_sum(0, 3) == 3'000'000'000LL);\n\
    \    assert(weighted.sum_k_smallest(0, 3, 3) == 3'000'000'000LL);\n    assert(weighted.range_sum(0,\
    \ 3, 1) == 2'000'000'000LL);\n\n    OfflinePointUpdateWaveletMatrixSum<int, int>\
    \ narrow(keys, {});\n    static_assert(std::is_same_v<decltype(narrow.range_sum(0,\
    \ 3)), int>);\n    assert(narrow.range_sum(0, 3) == 1);\n}\n\nvoid test_weight_replacement()\
    \ {\n    using WM = m1une::ds::OfflinePointUpdateWaveletMatrixSum<int>;\n    constexpr\
    \ auto low = std::numeric_limits<long long>::min();\n    constexpr auto high =\
    \ std::numeric_limits<long long>::max();\n    WM wm(std::vector<int>{0}, std::vector<long\
    \ long>{low}, {});\n    for (long long weight : {0LL, low, high, low, 0LL}) {\n\
    \        wm.set_weight(0, weight);\n        assert(wm.weight(0) == weight);\n\
    \        assert(wm.range_sum(0, 1) == weight);\n        assert(wm.sum_k_smallest(0,\
    \ 1, 1) == weight);\n    }\n\n    // Removing -1 before adding -2 would temporarily\
    \ exceed the sum type.\n    std::vector<int> keys(4, 0);\n    std::vector<long\
    \ long> weights = {-1, high, 1, 0};\n    WM same_sign(keys, weights, {});\n  \
    \  same_sign.set_weight(0, -2);\n    assert(same_sign.range_sum(0, 4) == high\
    \ - 1);\n}\n\nusing WM = m1une::ds::OfflinePointUpdateWaveletMatrixSum<int, long\
    \ long>;\n\nvoid check_range(\n    const WM& wm, const std::vector<int>& keys,\n\
    \    const std::vector<long long>& weights, int left, int right,\n    int lower,\
    \ int upper\n) {\n    std::vector<std::pair<int, int>> order;\n    long long total\
    \ = 0, below_sum = 0, between_sum = 0;\n    int below = 0, between = 0;\n    std::optional<int>\
    \ prev, next;\n    for (int i = left; i < right; ++i) {\n        order.emplace_back(keys[i],\
    \ i);\n        total += weights[i];\n        if (keys[i] < upper) {\n        \
    \    ++below;\n            below_sum += weights[i];\n            if (!prev ||\
    \ *prev < keys[i]) prev = keys[i];\n        }\n        if (lower <= keys[i] &&\
    \ keys[i] < upper) {\n            ++between;\n            between_sum += weights[i];\n\
    \        }\n        if (lower <= keys[i] && (!next || keys[i] < *next)) next =\
    \ keys[i];\n    }\n    assert(wm.rank(lower, right) ==\n           std::count(keys.begin(),\
    \ keys.begin() + right, lower));\n    assert(wm.range_freq(left, right, upper)\
    \ == below);\n    assert(wm.range_freq(left, right, lower, upper) == between);\n\
    \    assert(wm.range_sum(left, right) == total);\n    assert(wm.range_sum(left,\
    \ right, upper) == below_sum);\n    assert(wm.range_sum(left, right, lower, upper)\
    \ == between_sum);\n    assert(wm.prev_value(left, right, upper) == prev);\n \
    \   assert(wm.next_value(left, right, lower) == next);\n\n    std::sort(order.begin(),\
    \ order.end());\n    bool nonnegative = std::all_of(weights.begin(), weights.end(),\n\
    \                                   [](long long w) { return w >= 0; });\n   \
    \ for (bool largest : {false, true}) {\n        if (largest) std::reverse(order.begin(),\
    \ order.end());\n        auto min_count = [&](long long target) {\n          \
    \  return largest ? wm.min_count_largest_sum_at_least(left, right, target)\n \
    \                          : wm.min_count_smallest_sum_at_least(left, right, target);\n\
    \        };\n        long long sum = 0;\n        for (int k = 0; k <= right -\
    \ left; ++k) {\n            assert((largest ? wm.sum_k_largest(left, right, k)\n\
    \                            : wm.sum_k_smallest(left, right, k)) == sum);\n \
    \           if (k == right - left) break;\n            auto [key, position] =\
    \ order[k];\n            assert((largest ? wm.kth_largest(left, right, k)\n  \
    \                          : wm.kth_smallest(left, right, k)) == key);\n     \
    \       if (nonnegative && weights[position] > 0) {\n                // Both ends\
    \ of the target interval must give the first such k.\n                assert(min_count(sum\
    \ + 1) == k + 1);\n                assert(min_count(sum + weights[position]) ==\
    \ k + 1);\n            }\n            sum += weights[position];\n        }\n \
    \       if (nonnegative) assert(!min_count(total + 1));\n    }\n}\n\nvoid test_randomized()\
    \ {\n    std::mt19937 rng(712367);\n    for (int n = 0; n <= 16; ++n) {\n    \
    \    for (bool allow_negative : {false, true}) {\n            std::vector<int>\
    \ keys(n);\n            std::vector<long long> weights(n);\n            std::vector<std::pair<int,\
    \ int>> candidates;\n            for (int i = 0; i < n; ++i) {\n             \
    \   keys[i] = int(rng() % 5) - 2;\n                weights[i] = i % 3 == 1 ? 1LL\
    \ << 34 : 0;\n                for (int j = 0; j < 4; ++j) {\n                \
    \    candidates.emplace_back(i, int(rng() % 7) - 3);\n                }\n    \
    \        }\n            WM wm(keys, weights, candidates);\n            assert(wm.size()\
    \ == n && wm.empty() == (n == 0));\n            check_range(wm, keys, weights,\
    \ 0, n, -1, 2);\n            for (int step = 0; n && step < 50; ++step) {\n  \
    \              auto [i, key] = candidates[rng() % candidates.size()];\n      \
    \          long long w = int(rng() % 9) - (allow_negative ? 4 : 0);\n        \
    \        switch (step % 5) {\n                    case 0:\n                  \
    \      if (key < 0 && !allow_negative) continue;\n                        wm.set(i,\
    \ key);\n                        keys[i] = key;\n                        weights[i]\
    \ = key;\n                        break;\n                    case 1:\n      \
    \                  wm.set(i, key, w);\n                        keys[i] = key;\n\
    \                        weights[i] = w;\n                        break;\n   \
    \                 case 2:\n                        wm.set_value(i, key);\n   \
    \                     keys[i] = key;\n                        break;\n       \
    \             case 3:\n                        wm.set_weight(i, w);\n        \
    \                weights[i] = w;\n                        break;\n           \
    \         case 4:\n                        wm.add_weight(i, w - weights[i]);\n\
    \                        weights[i] = w;\n                        break;\n   \
    \             }\n                assert(wm[i] == keys[i] && wm.weight(i) == weights[i]);\n\
    \                assert(wm.get(i) == std::make_pair(keys[i], weights[i]));\n \
    \               int left = rng() % (n + 1), right = rng() % (n + 1);\n       \
    \         if (left > right) std::swap(left, right);\n                int lower\
    \ = int(rng() % 9) - 4, upper = int(rng() % 9) - 4;\n                check_range(wm,\
    \ keys, weights, left, right, lower, upper);\n                check_range(wm,\
    \ keys, weights, 0, n, lower, upper);\n            }\n        }\n    }\n}\n\n\
    struct Key {\n    int value;\n    bool operator<(Key other) const { return value\
    \ < other.value; }\n};\n\nstruct Weight {\n    int value = 0;\n    Weight operator+(Weight\
    \ rhs) const { return {value + rhs.value}; }\n    Weight operator-(Weight rhs)\
    \ const { return {value - rhs.value}; }\n    bool operator<(Weight rhs) const\
    \ { return value < rhs.value; }\n};\n\nvoid test_custom_types() {\n    using m1une::ds::OfflinePointUpdateWaveletMatrixSum;\n\
    \    std::vector<Key> keys = {Key{2}, Key{1}, Key{1}};\n    std::vector<Weight>\
    \ weights = {Weight{4}, Weight{0}, Weight{3}};\n    std::vector<std::pair<int,\
    \ Key>> candidates;\n    candidates.emplace_back(0, Key{1});\n    OfflinePointUpdateWaveletMatrixSum\
    \ wm(keys, weights, candidates);\n    static_assert(std::is_same_v<decltype(wm),\n\
    \                  OfflinePointUpdateWaveletMatrixSum<Key, Weight>>);\n    wm.set_value(0,\
    \ Key{1});\n    assert(wm.rank(Key{1}, 3) == 3);\n    assert(wm.sum_k_smallest(0,\
    \ 3, 1).value == 4);\n    assert(wm.sum_k_largest(0, 3, 1).value == 3);\n    wm.add_weight(2,\
    \ Weight{1});\n    assert(wm.min_count_largest_sum_at_least(0, 3, Weight{5}) ==\
    \ 3);\n\n    // The two-argument constructor only needs conversion to Sum.\n \
    \   OfflinePointUpdateWaveletMatrixSum<int, double> converted({3, 4}, {});\n \
    \   assert(converted.range_sum(0, 2) == 7);\n}\n\nvoid test_block_boundaries()\
    \ {\n    std::mt19937 rng(32);\n    for (int m : {63, 64, 65, 127, 128, 129, 1024})\
    \ {\n        std::vector<int> keys = {0, 1, 2, 3};\n        std::vector<long long>\
    \ weights = {0, 2, 0, 4};\n        std::vector<std::pair<int, int>> candidates;\n\
    \        for (int x = 0; x < m - 3; ++x) candidates.emplace_back(1, x);\n    \
    \    candidates.emplace_back(1, 2);\n        std::shuffle(candidates.begin(),\
    \ candidates.end(), rng);\n        WM wm(keys, weights, candidates);\n       \
    \ for (int step = 0; step < 100; ++step) {\n            int x = step % 4 == 0\
    \ ? 2 : int(rng() % (m - 3));\n            keys[1] = x;\n            if (step\
    \ % 2) wm.set_value(1, x);\n            else wm.set(1, x, weights[1] = rng() %\
    \ 8);\n            wm.set(1, x, weights[1]);\n            assert(wm.rank(x, 1,\
    \ 3) == 1 + (x == 2));\n            check_range(wm, keys, weights, 0, 4, x, x\
    \ + 1);\n        }\n    }\n\n    constexpr auto low = std::numeric_limits<long\
    \ long>::min();\n    constexpr auto high = std::numeric_limits<long long>::max();\n\
    \    std::vector<std::pair<int, int>> candidates;\n    candidates.emplace_back(0,\
    \ 1);\n    WM wm({0, 2, 3}, std::vector<long long>{low, 0, 0}, candidates);\n\
    \    wm.set(0, 1, high);\n    assert(wm.sum_k_smallest(0, 3, 1) == high);\n  \
    \  assert(wm.min_count_largest_sum_at_least(0, 3, high) == 3);\n    wm.set(0,\
    \ 0, low);\n    assert(wm.range_sum(0, 3, 1) == low);\n}\n\nstruct Query {\n \
    \   int type, left, right, value;\n};\n\n}  // namespace\n\nint main() {\n   \
    \ test_sum_types();\n    test_weight_replacement();\n    test_randomized();\n\
    \    test_custom_types();\n    test_block_boundaries();\n    m1une::utilities::FastInput\
    \ input;\n    m1une::utilities::FastOutput output;\n    int n, q;\n    input >>\
    \ n >> q;\n    std::vector<int> values(n);\n    for (int& value : values) input\
    \ >> value;\n    std::vector<Query> queries(q);\n    std::vector<std::pair<int,\
    \ int>> candidates;\n    for (auto& [type, left, right, value] : queries) {\n\
    \        input >> type >> left;\n        if (type == 1) input >> right;\n    \
    \    input >> value;\n        if (type == 0) candidates.emplace_back(left, value);\n\
    \    }\n    WM wm(values, candidates);\n    for (auto [type, left, right, value]\
    \ : queries) {\n        if (type == 0) wm.set(left, value);\n        else output\
    \ << wm.rank(value, left, right) << '\\n';\n    }\n}\n"
  dependsOn:
  - ds/wavelet_matrix/offline_point_update_wavelet_matrix_sum.hpp
  - ds/detail/wavelet_matrix_bit_vector.hpp
  - utilities/fast_io.hpp
  isVerificationFile: true
  path: verify/ds/wavelet_matrix/offline_point_update_wavelet_matrix_sum.test.cpp
  requiredBy: []
  timestamp: '2026-12-22 20:41:11+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/ds/wavelet_matrix/offline_point_update_wavelet_matrix_sum.test.cpp
layout: document
redirect_from:
- /verify/verify/ds/wavelet_matrix/offline_point_update_wavelet_matrix_sum.test.cpp
- /verify/verify/ds/wavelet_matrix/offline_point_update_wavelet_matrix_sum.test.cpp.html
title: verify/ds/wavelet_matrix/offline_point_update_wavelet_matrix_sum.test.cpp
---
