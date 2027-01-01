---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: ds/detail/wavelet_matrix_bit_vector.hpp
    title: ds/detail/wavelet_matrix_bit_vector.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: benchmarks/library.cpp
    title: benchmarks/library.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/ds/wavelet_matrix/offline_point_update_wavelet_matrix_sum.test.cpp
    title: verify/ds/wavelet_matrix/offline_point_update_wavelet_matrix_sum.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 1 \"ds/wavelet_matrix/offline_point_update_wavelet_matrix_sum.hpp\"\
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
    }  // namespace m1une\n\n\n"
  code: "#ifndef M1UNE_DS_WAVELET_MATRIX_OFFLINE_POINT_UPDATE_WAVELET_MATRIX_SUM_HPP\n\
    #define M1UNE_DS_WAVELET_MATRIX_OFFLINE_POINT_UPDATE_WAVELET_MATRIX_SUM_HPP 1\n\
    \n#include <algorithm>\n#include <bit>\n#include <cassert>\n#include <concepts>\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <optional>\n\
    #include <type_traits>\n#include <utility>\n#include <vector>\n\n#ifdef M1UNE_OFFLINE_POINT_UPDATE_WAVELET_MATRIX_SUM_PROFILE\n\
    #include <chrono>\n#endif\n\n#include \"../detail/wavelet_matrix_bit_vector.hpp\"\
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
    }  // namespace m1une\n\n#endif  // M1UNE_DS_WAVELET_MATRIX_OFFLINE_POINT_UPDATE_WAVELET_MATRIX_SUM_HPP\n"
  dependsOn:
  - ds/detail/wavelet_matrix_bit_vector.hpp
  isVerificationFile: false
  path: ds/wavelet_matrix/offline_point_update_wavelet_matrix_sum.hpp
  requiredBy:
  - benchmarks/library.cpp
  timestamp: '2026-12-22 20:41:11+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/ds/wavelet_matrix/offline_point_update_wavelet_matrix_sum.test.cpp
documentation_of: ds/wavelet_matrix/offline_point_update_wavelet_matrix_sum.hpp
layout: document
title: Offline Point Update Wavelet Matrix with Sums
---

## Overview

`m1une::ds::OfflinePointUpdateWaveletMatrixSum<T, Sum>` maintains a fixed-length array of **keys** and **weights**. In any subarray,
you can find the $k$-th smallest key, sum the weights of the $k$ smallest
keys, or count how many keys you need to reach a target weight.

**Register possible keys offline, then update and query online.** For each
position, list the keys you might assign there. The initial key is always
allowed. You can decide which update to make after seeing a query result.
Weights and query bounds can be chosen freely at runtime.

If the keys are the values you want to sum, use the two-argument constructor
and `set(position, key)`. Both use the key as its own weight.

## Quick start

<!-- verify-run -->
```cpp
#include "ds/wavelet_matrix/offline_point_update_wavelet_matrix_sum.hpp"
#include <cassert>
#include <utility>
#include <vector>

int main() {
    using WM = m1une::ds::OfflinePointUpdateWaveletMatrixSum<int>;
    std::vector<int> values = {4, 1, 7};
    std::vector<std::pair<int, int>> candidates;
    candidates.emplace_back(2, 5);
    candidates.emplace_back(2, 9);
    WM wm(values, candidates);

    int median = wm.kth_smallest(0, 3, 1);  // 4
    wm.set(2, median < 5 ? 5 : 9);         // [4, 1, 5]
    assert(wm.sum_k_largest(0, 3, 2) == 9);

    wm.set_weight(2, 100);  // key 5 now has weight 100
    assert(wm.sum_k_largest(0, 3, 2) == 104);
    assert(wm.min_count_largest_sum_at_least(0, 3, 101) == 2);
}
```

Here `set(2, 7)` would restore the initial value. `set(0, 5)` is invalid
because the example registered $5$ only at position $2$. If new keys arrive
without warning or you need insertions and erasures, consider
[Dynamic Wavelet Matrix with Sums](https://m1une.github.io/m1une_library/ds/wavelet_matrix/dynamic_wavelet_matrix_sum.hpp)
for integral keys. See [Choosing a Wavelet Matrix](https://m1une.github.io/m1une_library/data-structures.html#choosing-a-wavelet-matrix) for the static and dynamic alternatives.

## Construction

```cpp
template <class T, class Sum = std::conditional_t<
    std::is_integral_v<T> && (sizeof(T) <= 4), long long, T>>
class OfflinePointUpdateWaveletMatrixSum;
```

| Constructor | Initial weights |
| --- | --- |
| `OfflinePointUpdateWaveletMatrixSum(const std::vector<T>& initial_values, const std::vector<std::pair<int, T>>& update_candidates)` | Each key converted to `Sum`. |
| `template <class Weight = Sum> OfflinePointUpdateWaveletMatrixSum(const std::vector<T>& initial_keys, const std::vector<Weight>& initial_weights, const std::vector<std::pair<int, T>>& update_candidates)` | One weight per key, in the same order. |

`Sum` defaults to `long long` for integral keys of at most four bytes and
to `T` otherwise. `Weight` defaults to `Sum`. When `T` is an integral type of at most four
bytes and `Sum` is `long long`, the constructor also accepts `std::vector<T>`
for weights. For example, you can pass two `std::vector<int>` arrays and
still get `long long` sums.

Pass candidates as `(position, key)` pairs in any order. Duplicates are
allowed. Positions are zero-based and all ranges are half-open. Invalid
positions and unregistered assignments trigger assertions in debug builds.

### Complexity

| Symbol | Meaning |
| --- | --- |
| $N$ | Array length, fixed at construction. |
| $C$ | Number of supplied candidate pairs, including duplicates. |
| $M$ | Number of distinct position–key pairs, including the initial pairs. |
| $V$ | Number of distinct keys across all $M$ pairs. |
| $H$ | Number of levels, $O(\log V)$. This is the bit width of $V-1$ for $V>1$ and one otherwise. |

In the example, $N = 3$, $C = 2$, $M = 5$, $V = 5$ and $H = 3$.
Count logarithmic factors as at least one. $M$ must fit in `int`.

Both constructors take $O((N+C)\log(N+C) + MH)$ time. Sorting, deduplication
and coordinate compression account for the first term. Each level takes
$O(M)$ time, including linear Fenwick construction. Peak space is
$O(N+C+MH)$ and the finished structure occupies $O(MH)$ space for nonempty
arrays. Updates and queries use $O(1)$ auxiliary space.

## Access and point updates

All accessors take $O(1)$ time.

| Method | Result |
| --- | --- |
| `int size() const` | Array length. |
| `bool empty() const` | Whether the array is empty. |
| `T access(int position) const` | Current key. |
| `T operator[](int position) const` | Same as `access(position)`. |
| `Sum weight(int position) const` | Current weight. |
| `std::pair<T, Sum> get(int position) const` | Current `(key, weight)` pair. |

All updates take $O(H\log M)$ time and change the array in place.

| Method | New key | New weight |
| --- | --- | --- |
| `void set(int position, T key)` | `key` | `key` converted to `Sum` |
| `void set(int position, T key, const Sum& new_weight)` | `key` | `new_weight` |
| `void set_value(int position, T key)` | `key` | Unchanged |
| `void set_weight(int position, const Sum& new_weight)` | Unchanged | `new_weight` |
| `void add_weight(int position, const Sum& delta)` | Unchanged | Old weight plus `delta` |

For signed integer weights, `set_weight` can replace a weight even when
the difference between the new and old weights would overflow `Sum`.
The weights and aggregate sums must still fit in `Sum`.

## Range queries

All queries below use `[left, right)` unless stated otherwise. Query keys
and bounds need no registration.

### Counts and sums

| Method | Result | Time |
| --- | --- | --- |
| `int rank(T key, int right) const` | Count of `key` in `[0, right)`. | $O(\log V + \log N)$ |
| `int rank(T key, int left, int right) const` | Count of `key`. | $O(\log V + \log N)$ |
| `int range_freq(int left, int right, T upper) const` | Count of keys below `upper`. | $O(H\log M)$ |
| `int range_freq(int left, int right, T lower, T upper) const` | Count of keys in `[lower, upper)`. | $O(H\log M)$ |
| `Sum range_sum(int left, int right) const` | Total weight. | $O(\log N)$ |
| `Sum range_sum(int left, int right, T upper) const` | Weight of keys below `upper`. | $O(H\log M)$ |
| `Sum range_sum(int left, int right, T lower, T upper) const` | Weight of keys in `[lower, upper)`. | $O(H\log M)$ |

`rank` looks up the compressed key. With at most six levels, it maps
both endpoints through the routing bit vectors. For deeper matrices it
binary-searches a sorted list of positions in the corresponding leaf.
Each leaf contains at most $N$ candidates, at most one per position.
Other queries may visit blocks with multiple candidates per position.

### Selection by key

Each method takes $O(H\log M)$ time. For a range of length $L$,
`kth_smallest` and `kth_largest` take a zero-based rank $0 \le k < L$.
`sum_k_smallest` and `sum_k_largest` take a count $0 \le k \le L$.

| Method | Result |
| --- | --- |
| `T kth_smallest(int left, int right, int k) const` | Key at rank $k$ in ascending order. |
| `T kth_largest(int left, int right, int k) const` | Key at rank $k$ in descending order. |
| `Sum sum_k_smallest(int left, int right, int k) const` | Total weight of the first $k$ entries in ascending order. |
| `Sum sum_k_largest(int left, int right, int k) const` | Total weight of the first $k$ entries in descending order. |
| `std::optional<T> prev_value(int left, int right, T upper) const` | Greatest key below `upper`, or `std::nullopt`. |
| `std::optional<T> next_value(int left, int right, T lower) const` | Smallest key at least `lower`, or `std::nullopt`. |

Equal keys use increasing position for ascending order and decreasing
position for descending order. This matters when their weights differ.

### Minimum count to reach a target

These two methods require a **positive target** and **nonnegative weights
throughout the array**. Each takes $O(H\log M)$ time.

| Method | Result |
| --- | --- |
| `std::optional<int> min_count_smallest_sum_at_least(int left, int right, const Sum& target) const` | Shortest prefix whose weight reaches `target` in ascending key order. |
| `std::optional<int> min_count_largest_sum_at_least(int left, int right, const Sum& target) const` | Shortest prefix whose weight reaches `target` in descending key order. |

The result is the prefix length, including any zero-weight entries before
the threshold. Both methods return `std::nullopt` if the total is too small.

## Type requirements

* `T` must be copyable and ordered by `operator<`. Two keys are equivalent
  if neither compares less than the other. The ordering must be a strict weak ordering.
* `Sum{}` must represent zero. `Sum` must support copying, addition and
  subtraction. Threshold searches also require comparison by `operator<`.
  Equality is optional. When available, it lets the structure skip
  assignments that leave both the key and weight unchanged.
* Signed integral sums use unsigned internal arithmetic so that intermediate
  differences and Fenwick updates can cross the signed limits safely.
  Weights and requested results must fit in `Sum`. Threshold searches need
  representable, monotone prefix sums. For other types, choose sufficient
  precision for intermediate operations.
* The key-only constructor and `set(position, key)` require implicit
  conversion from `T` to `Sum`.

## How the matrix works

Sort and deduplicate all `(position, key)` pairs, including the initial
ones. Each position owns a contiguous slice of the resulting sequence.
A query on positions starts at the two slice boundaries. A static wavelet
matrix routes the compressed keys from the highest bit to the lowest.

After each stable partition, candidates with the same processed key prefix
form a contiguous block. Each block has its own Fenwick tree, with separate
count and sum arrays shared across the level. Only the current candidate
of each position contributes one count and its weight. The root needs just
a sum tree over the original positions. Selection descends by count or
weight and uses a Fenwick prefix search inside the final leaf to break ties.

### Why one rank suffices on a shared path

The bit width of the XOR of the old and new compressed keys gives the
number of levels from their first difference to the leaves. Above that
point the two states have the same key prefix. All intervening states
belong to the same position and their keys lie between the endpoints.
A fixed prefix describes an interval of compressed keys, so every state
in this slice follows the same branch. Stable partition moves the entire
slice together and preserves the signed distance between the endpoints.
Repeating this argument at each shared level lets one rank computation
locate both states.

In a shared block, advance the smaller of the two Fenwick update indices
until the paths meet or leave the block. After they meet, the count
changes cancel and only the weight difference remains. If the weight
is unchanged, the update stops there. Below the split the two candidates
use separate blocks and both positions are mapped independently.
