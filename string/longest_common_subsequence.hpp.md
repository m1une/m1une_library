---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: algo/sequence/occurrence_index.hpp
    title: Occurrence Index
  - icon: ':heavy_check_mark:'
    path: string/detail/hirschberg.hpp
    title: string/detail/hirschberg.hpp
  - icon: ':heavy_check_mark:'
    path: string/detail/symbols.hpp
    title: string/detail/symbols.hpp
  _extendedRequiredBy:
  - icon: ':heavy_check_mark:'
    path: string/all.hpp
    title: String Algorithms Bundle
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/string/longest_common_subsequence.test.cpp
    title: verify/string/longest_common_subsequence.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/string/prefix_substring_lcs.test.cpp
    title: verify/string/prefix_substring_lcs.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/string/string_algorithms.test.cpp
    title: verify/string/string_algorithms.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 1 \"string/longest_common_subsequence.hpp\"\n\n\n\n#include\
    \ <algorithm>\n#include <array>\n#include <bit>\n#include <cassert>\n#include\
    \ <cstdint>\n#include <string_view>\n#include <type_traits>\n#include <utility>\n\
    #include <vector>\n\n#line 1 \"algo/sequence/occurrence_index.hpp\"\n\n\n\n#line\
    \ 6 \"algo/sequence/occurrence_index.hpp\"\n#include <limits>\n#include <numeric>\n\
    #include <span>\n#line 10 \"algo/sequence/occurrence_index.hpp\"\n\nnamespace\
    \ m1une::algo {\n\n// Positions are stored contiguously in (value, index) order.\n\
    template <class T>\nclass OccurrenceIndex {\n    std::vector<T> _keys;\n    std::vector<int>\
    \ _offset;\n    std::vector<int> _positions;\n\n   public:\n    template <class\
    \ Sequence>\n    explicit OccurrenceIndex(const Sequence& values) {\n        assert(values.size()\
    \ <= std::numeric_limits<int>::max());\n        _positions.resize(values.size());\n\
    \        std::iota(_positions.begin(), _positions.end(), 0);\n        std::sort(_positions.begin(),\
    \ _positions.end(), [&](int i, int j) {\n            if (values[i] < values[j])\
    \ return true;\n            if (values[j] < values[i]) return false;\n       \
    \     return i < j;\n        });\n        for (int i = 0; i < size(); ++i) {\n\
    \            const auto& x = values[_positions[i]];\n            if (_keys.empty()\
    \ || _keys.back() < x) {\n                _keys.push_back(x);\n              \
    \  _offset.push_back(i);\n            }\n        }\n        _offset.push_back(size());\n\
    \    }\n\n    int size() const { return int(_positions.size()); }\n\n    std::span<const\
    \ int> positions(const T& x) const {\n        auto it = std::lower_bound(_keys.begin(),\
    \ _keys.end(), x);\n        if (it == _keys.end() || x < *it) return {};\n   \
    \     int k = int(it - _keys.begin());\n        return std::span<const int>(_positions).subspan(_offset[k],\
    \ _offset[k + 1] - _offset[k]);\n    }\n\n    std::span<const int> positions(int\
    \ l, int r, const T& x) const {\n        assert(0 <= l && l <= r && r <= size());\n\
    \        auto p = positions(x);\n        if (p.empty()) return {};\n        auto\
    \ first = l == 0 ? p.begin() : std::lower_bound(p.begin(), p.end(), l);\n    \
    \    auto last = r == size() ? p.end() : std::lower_bound(first, p.end(), r);\n\
    \        return {first, last};\n    }\n\n    int count(int l, int r, const T&\
    \ x) const {\n        return int(positions(l, r, x).size());\n    }\n\n    int\
    \ next(int l, const T& x) const {\n        auto p = positions(l, size(), x);\n\
    \        return p.empty() ? size() : p.front();\n    }\n\n    int prev(int r,\
    \ const T& x) const {\n        auto p = positions(0, r, x);\n        return p.empty()\
    \ ? -1 : p.back();\n    }\n};\n\ntemplate <class Sequence>\nOccurrenceIndex(const\
    \ Sequence&) -> OccurrenceIndex<typename Sequence::value_type>;\n\n}  // namespace\
    \ m1une::algo\n\n\n#line 1 \"string/detail/hirschberg.hpp\"\n\n\n\n#line 5 \"\
    string/detail/hirschberg.hpp\"\n#include <cstddef>\n#line 8 \"string/detail/hirschberg.hpp\"\
    \n\nnamespace m1une::string::detail {\n\n// Compute just the final row, overwriting\
    \ a reusable buffer.\ntemplate <bool Edit, class Equal>\nvoid alignment_row(std::vector<int>&\
    \ dp, int h, int w, Equal equal) {\n    for (int j = 0; j <= w; ++j) dp[j] = Edit\
    \ ? j : 0;\n    for (int i = 0; i < h; ++i) {\n        int diag = dp[0];\n   \
    \     if constexpr (Edit) ++dp[0];\n        for (int j = 0; j < w; ++j) {\n  \
    \          int up = dp[j + 1];\n            if (equal(i, j)) dp[j + 1] = diag\
    \ + !Edit;\n            else if constexpr (Edit) dp[j + 1] = 1 + std::min({diag,\
    \ up, dp[j]});\n            else dp[j + 1] = std::max(up, dp[j]);\n          \
    \  diag = up;\n        }\n    }\n}\n\n// Enumerate diagonal steps of one optimal\
    \ alignment in increasing order.\n// Reuse both rows throughout the recursion,\
    \ including on unbalanced splits.\ntemplate <bool Edit, class Equal, class Emit,\
    \ class FastRow = std::nullptr_t>\nvoid hirschberg(int n, int m, Equal equal,\
    \ Emit emit, FastRow fast_row = nullptr) {\n    const bool flip = n < m;\n   \
    \ if (flip) std::swap(n, m);\n    if (!m) return;\n    auto same = [&](int i,\
    \ int j) { return flip ? equal(j, i) : equal(i, j); };\n    auto diagonal = [&](int\
    \ i, int j) {\n        if (flip) emit(j, i);\n        else emit(i, j);\n    };\n\
    \    std::vector<int> front(m + 1), back(m + 1);\n    auto row = [&](std::vector<int>&\
    \ dp, int i0, int j0, int h, int w, int step) {\n        if constexpr (!std::is_same_v<FastRow,\
    \ std::nullptr_t>) {\n            if (fast_row(dp, i0, j0, h, w, step)) return;\n\
    \        }\n        alignment_row<Edit>(dp, h, w, [&](int i, int j) {\n      \
    \      return same(i0 + i * step, j0 + j * step);\n        });\n    };\n    auto\
    \ solve = [&](auto& self, int i, int r, int j, int t) -> void {\n        while\
    \ (i < r && j < t && same(i, j)) diagonal(i++, j++);\n        if (i == r || j\
    \ == t) return;\n        if (r - i == 1 || t - j == 1) {\n            for (int\
    \ x = i; x < r; ++x) {\n                for (int y = j; y < t; ++y) if (same(x,\
    \ y)) {\n                    diagonal(x, y);\n                    return;\n  \
    \              }\n            }\n            if constexpr (Edit) diagonal(i, j);\n\
    \            return;\n        }\n        int mid = i + (r - i) / 2, w = t - j;\n\
    \        row(front, i, j, mid - i, w, 1);\n        row(back, r - 1, t - 1, r -\
    \ mid, w, -1);\n        int cut = 0;\n        for (int k = 1; k <= w; ++k) {\n\
    \            int a = front[k] + back[w - k], b = front[cut] + back[w - cut];\n\
    \            if (Edit ? a < b : a > b) cut = k;\n        }\n        self(self,\
    \ i, mid, j, j + cut);\n        self(self, mid, r, j + cut, t);\n    };\n    solve(solve,\
    \ 0, n, 0, m);\n}\n\n}  // namespace m1une::string::detail\n\n\n#line 1 \"string/detail/symbols.hpp\"\
    \n\n\n\n#line 5 \"string/detail/symbols.hpp\"\n#include <string>\n#line 8 \"string/detail/symbols.hpp\"\
    \n\nnamespace m1une::string::detail {\n\ntemplate <class Sequence>\nconstexpr\
    \ const Sequence& symbols(const Sequence& sequence) {\n    return sequence;\n\
    }\n\n// A literal includes a trailing null in its array extent. Keep embedded\
    \ nulls\n// and all characters in non-terminated buffers.\ntemplate <std::size_t\
    \ N>\nconstexpr std::string_view symbols(const char (&text)[N]) {\n    return\
    \ {text, N - (text[N - 1] == '\\0')};\n}\n\ntemplate <int FirstCharacter, class\
    \ Symbol>\nconstexpr int symbol_code(const Symbol& symbol) {\n    if constexpr\
    \ (FirstCharacter >= 0 && std::is_same_v<Symbol, char>) {\n        return static_cast<unsigned\
    \ char>(symbol);\n    } else {\n        return int(symbol);\n    }\n}\n\ntemplate\
    \ <class Sequence>\ninline constexpr bool is_byte_string = std::is_same_v<Sequence,\
    \ std::string> ||\n                                       std::is_same_v<Sequence,\
    \ std::string_view>;\n\n// Match std::string and suffix_array for byte strings.\
    \ Generic sequences\n// retain their element ordering, including vectors of signed\
    \ characters.\ntemplate <class Sequence>\nconstexpr bool symbol_less(const Sequence&\
    \ text, std::size_t i, std::size_t j) {\n    if constexpr (is_byte_string<Sequence>)\
    \ {\n        return static_cast<unsigned char>(text[i]) < static_cast<unsigned\
    \ char>(text[j]);\n    } else {\n        return text[i] < text[j];\n    }\n}\n\
    \n}  // namespace m1une::string::detail\n\n\n#line 17 \"string/longest_common_subsequence.hpp\"\
    \n\nnamespace m1une {\nnamespace string {\n\nstruct LongestCommonSubsequence {\n\
    \    std::vector<std::pair<int, int>> matches;\n\n    int length() const {\n \
    \       return int(matches.size());\n    }\n\n    bool empty() const {\n     \
    \   return matches.empty();\n    }\n\n    std::vector<int> first_indices() const\
    \ {\n        std::vector<int> result;\n        result.reserve(matches.size());\n\
    \        for (auto [i, j] : matches) {\n            (void)j;\n            result.push_back(i);\n\
    \        }\n        return result;\n    }\n\n    std::vector<int> second_indices()\
    \ const {\n        std::vector<int> result;\n        result.reserve(matches.size());\n\
    \        for (auto [i, j] : matches) {\n            (void)i;\n            result.push_back(j);\n\
    \        }\n        return result;\n    }\n\n    template <class Sequence>\n \
    \   std::vector<std::remove_cv_t<std::remove_reference_t<decltype(std::declval<const\
    \ Sequence&>()[0])>>>\n    values_from_first(const Sequence& first) const {\n\
    \        using Value = std::remove_cv_t<std::remove_reference_t<decltype(std::declval<const\
    \ Sequence&>()[0])>>;\n        std::vector<Value> result;\n        result.reserve(matches.size());\n\
    \        for (auto [i, j] : matches) {\n            (void)j;\n            result.push_back(first[i]);\n\
    \        }\n        return result;\n    }\n\n    template <class Sequence>\n \
    \   std::vector<std::remove_cv_t<std::remove_reference_t<decltype(std::declval<const\
    \ Sequence&>()[0])>>>\n    values_from_second(const Sequence& second) const {\n\
    \        using Value = std::remove_cv_t<std::remove_reference_t<decltype(std::declval<const\
    \ Sequence&>()[0])>>;\n        std::vector<Value> result;\n        result.reserve(matches.size());\n\
    \        for (auto [i, j] : matches) {\n            (void)i;\n            result.push_back(second[j]);\n\
    \        }\n        return result;\n    }\n};\n\nnamespace detail {\n\n// Bit\
    \ j records whether extending the column prefix to j + 1 raises the\n// value.\
    \ A step of -1 computes the suffix row without reversing either input.\ninline\
    \ std::vector<std::uint64_t> byte_lcs_bits(\n    const char* rows, int h, const\
    \ char* columns, int w, int step = 1\n) {\n    using Word = std::uint64_t;\n \
    \   const std::size_t words = (std::size_t(w) + 63) / 64;\n    std::array<int,\
    \ 256> row;\n    row.fill(-1);\n    int alphabet = 0;\n    for (int j = 0; j <\
    \ w; ++j) {\n        unsigned char c = columns[j * step];\n        if (row[c]\
    \ == -1) row[c] = alphabet++;\n    }\n    std::vector<Word> matches(alphabet *\
    \ words), dp(words);\n    for (int j = 0; j < w; ++j) {\n        int r = row[static_cast<unsigned\
    \ char>(columns[j * step])];\n        matches[r * words + j / 64] |= Word(1) <<\
    \ (j % 64);\n    }\n    for (int k = 0; k < h; ++k) {\n        unsigned char c\
    \ = rows[k * step];\n        if (row[c] == -1) continue;\n        const Word*\
    \ mask = matches.data() + row[c] * words;\n        // x & ~(x - ((dp << 1) | 1)),\
    \ with carry and borrow across words.\n        Word carry = 1, borrow = 0;\n \
    \       for (std::size_t i = 0; i < words; i++) {\n            const Word x =\
    \ dp[i] | mask[i];\n            const Word y = (dp[i] << 1) | carry;\n       \
    \     carry = dp[i] >> 63;\n            const Word diff = x - y - borrow;\n  \
    \          borrow = x < y || (x == y && borrow);\n            dp[i] = x & ~diff;\n\
    \        }\n    }\n    return dp;\n}\n\ninline void byte_lcs_row(std::vector<int>&\
    \ dp, const char* rows, int h,\n                         const char* columns,\
    \ int w, int step = 1) {\n    const auto bits = byte_lcs_bits(rows, h, columns,\
    \ w, step);\n    dp[0] = 0;\n    for (int j = 0; j < w; ++j) {\n        dp[j +\
    \ 1] = dp[j] + int((bits[j / 64] >> (j % 64)) & 1);\n    }\n}\n\ntemplate <class\
    \ A, class B>\ninline constexpr bool byte_lcs_inputs = is_byte_string<std::remove_cvref_t<A>>\
    \ &&\n                                        is_byte_string<std::remove_cvref_t<B>>;\n\
    \n}  // namespace detail\n\ntemplate <class FirstSequence, class SecondSequence>\n\
    int longest_common_subsequence_length(const FirstSequence& first, const SecondSequence&\
    \ second) {\n    const auto& a = detail::symbols(first);\n    const auto& b =\
    \ detail::symbols(second);\n    const int n = int(a.size());\n    const int m\
    \ = int(b.size());\n    if (n == 0 || m == 0) return 0;\n    if constexpr (detail::byte_lcs_inputs<decltype(a),\
    \ decltype(b)>) {\n        if (std::min(n, m) >= 64) {\n            const auto\
    \ bits = n >= m ? detail::byte_lcs_bits(a.data(), n, b.data(), m)\n          \
    \                           : detail::byte_lcs_bits(b.data(), m, a.data(), n);\n\
    \            int length = 0;\n            for (auto word : bits) length += std::popcount(word);\n\
    \            return length;\n        }\n    }\n    std::vector<int> dp(std::min(n,\
    \ m) + 1);\n    if (m <= n) {\n        detail::alignment_row<false>(dp, n, m,\
    \ [&](int i, int j) { return a[i] == b[j]; });\n    } else {\n        detail::alignment_row<false>(dp,\
    \ m, n, [&](int i, int j) { return a[j] == b[i]; });\n    }\n    return dp.back();\n\
    }\n\n// Entry j is LCS(first, second[0, j)). The column sequence stays fixed.\n\
    template <class A, class B>\nstd::vector<int> longest_common_subsequence_prefix_lengths(const\
    \ A& first, const B& second) {\n    const auto& a = detail::symbols(first);\n\
    \    const auto& b = detail::symbols(second);\n    const int n = int(a.size()),\
    \ m = int(b.size());\n    std::vector<int> dp(m + 1);\n    if (!n || !m) return\
    \ dp;\n    if constexpr (detail::byte_lcs_inputs<decltype(a), decltype(b)>) {\n\
    \        if (m >= 64 && n >= 16) {\n            detail::byte_lcs_row(dp, a.data(),\
    \ n, b.data(), m);\n            return dp;\n        }\n    }\n    detail::alignment_row<false>(dp,\
    \ n, m, [&](int i, int j) { return a[i] == b[j]; });\n    return dp;\n}\n\n//\
    \ dp[i][j] is the LCS length of first[0, i) and second[0, j).\ntemplate <class\
    \ FirstSequence, class SecondSequence>\nstd::vector<std::vector<int>> longest_common_subsequence_dp(\n\
    \    const FirstSequence& first,\n    const SecondSequence& second\n) {\n    int\
    \ n = int(detail::symbols(first).size());\n    int m = int(detail::symbols(second).size());\n\
    \    std::vector<std::vector<int>> dp(n + 1, std::vector<int>(m + 1, 0));\n  \
    \  for (int i = 0; i < n; i++) {\n        for (int j = 0; j < m; j++) {\n    \
    \        if (first[i] == second[j]) {\n                dp[i + 1][j + 1] = dp[i][j]\
    \ + 1;\n            } else {\n                dp[i + 1][j + 1] = std::max(dp[i][j\
    \ + 1], dp[i + 1][j]);\n            }\n        }\n    }\n    return dp;\n}\n\n\
    template <class FirstSequence, class SecondSequence>\nLongestCommonSubsequence\
    \ longest_common_subsequence(\n    const FirstSequence& first,\n    const SecondSequence&\
    \ second\n) {\n    const auto dp = longest_common_subsequence_dp(first, second);\n\
    \    int i = int(dp.size()) - 1;\n    int j = int(dp.front().size()) - 1;\n  \
    \  LongestCommonSubsequence result;\n    result.matches.reserve(dp[i][j]);\n \
    \   while (i > 0 && j > 0) {\n        if (first[i - 1] == second[j - 1]) {\n \
    \           result.matches.emplace_back(i - 1, j - 1);\n            i--;\n   \
    \         j--;\n        } else if (dp[i - 1][j] >= dp[i][j - 1]) {\n         \
    \   i--;\n        } else {\n            j--;\n        }\n    }\n    std::reverse(result.matches.begin(),\
    \ result.matches.end());\n    return result;\n}\n\ntemplate <class A, class B>\n\
    LongestCommonSubsequence longest_common_subsequence_linear_space(const A& first,\
    \ const B& second) {\n    const auto& a = detail::symbols(first);\n    const auto&\
    \ b = detail::symbols(second);\n    LongestCommonSubsequence result;\n    auto\
    \ equal = [&](int i, int j) { return a[i] == b[j]; };\n    auto emit = [&](int\
    \ i, int j) { result.matches.emplace_back(i, j); };\n    if constexpr (detail::byte_lcs_inputs<decltype(a),\
    \ decltype(b)>) {\n        // Match Hirschberg's orientation so the work buffers\
    \ use the shorter side.\n        std::string_view rows = a, columns = b;\n   \
    \     if (rows.size() < columns.size()) std::swap(rows, columns);\n        auto\
    \ fast_row = [&](std::vector<int>& dp, int i, int j, int h, int w, int step) {\n\
    \            if (w < 128 || h < 16) return false;\n            detail::byte_lcs_row(dp,\
    \ rows.data() + i, h, columns.data() + j, w, step);\n            return true;\n\
    \        };\n        detail::hirschberg<false>(int(a.size()), int(b.size()), equal,\
    \ emit, fast_row);\n    } else {\n        detail::hirschberg<false>(int(a.size()),\
    \ int(b.size()), equal, emit);\n    }\n    return result;\n}\n\nnamespace detail\
    \ {\n\ntemplate <bool Restore, class A, class B>\nauto sparse_lcs(const A& a,\
    \ const B& b) {\n    using Key = std::common_type_t<decltype(a[0]), decltype(b[0])>;\n\
    \    auto index = [&] {\n        if constexpr (std::is_same_v<Key, std::remove_cvref_t<decltype(b[0])>>)\
    \ {\n            return algo::OccurrenceIndex<Key>(b);\n        } else {\n   \
    \         return algo::OccurrenceIndex<Key>(std::vector<Key>(b.begin(), b.end()));\n\
    \        }\n    }();\n    struct Match {\n        int i, j;\n        std::size_t\
    \ previous;\n    };\n    std::vector<Match> history;\n    std::vector<std::size_t>\
    \ head;\n    std::vector<int> tails;\n    for (int i = 0; i < int(a.size()); ++i)\
    \ {\n        auto positions = index.positions(a[i]);\n        // Descending order\
    \ prevents using a[i] twice in one subsequence.\n        for (auto it = positions.rbegin();\
    \ it != positions.rend(); ++it) {\n            int j = *it;\n            auto\
    \ at = std::lower_bound(tails.begin(), tails.end(), j);\n            if (at !=\
    \ tails.end() && *at == j) continue;\n            std::size_t k = at - tails.begin();\n\
    \            if (at == tails.end()) tails.push_back(j);\n            else *at\
    \ = j;\n            if constexpr (Restore) {\n                history.push_back({i,\
    \ j, k ? head[k - 1] : 0});\n                if (k == head.size()) head.push_back(0);\n\
    \                head[k] = history.size() - 1;\n            }\n        }\n   \
    \ }\n    if constexpr (Restore) {\n        LongestCommonSubsequence result;\n\
    \        result.matches.resize(tails.size());\n        std::size_t at = head.empty()\
    \ ? 0 : head.back();\n        for (std::size_t k = tails.size(); k > 0; --k) {\n\
    \            const auto& match = history[at];\n            result.matches[k -\
    \ 1] = {match.i, match.j};\n            at = match.previous;\n        }\n    \
    \    return result;\n    } else {\n        return int(tails.size());\n    }\n\
    }\n\n}  // namespace detail\n\ntemplate <class A, class B>\nint sparse_longest_common_subsequence_length(const\
    \ A& first, const B& second) {\n    return detail::sparse_lcs<false>(detail::symbols(first),\
    \ detail::symbols(second));\n}\n\ntemplate <class A, class B>\nLongestCommonSubsequence\
    \ sparse_longest_common_subsequence(const A& first, const B& second) {\n    return\
    \ detail::sparse_lcs<true>(detail::symbols(first), detail::symbols(second));\n\
    }\n\n}  // namespace string\n}  // namespace m1une\n\n\n"
  code: "#ifndef M1UNE_STRING_LONGEST_COMMON_SUBSEQUENCE_HPP\n#define M1UNE_STRING_LONGEST_COMMON_SUBSEQUENCE_HPP\
    \ 1\n\n#include <algorithm>\n#include <array>\n#include <bit>\n#include <cassert>\n\
    #include <cstdint>\n#include <string_view>\n#include <type_traits>\n#include <utility>\n\
    #include <vector>\n\n#include \"../algo/sequence/occurrence_index.hpp\"\n#include\
    \ \"detail/hirschberg.hpp\"\n#include \"detail/symbols.hpp\"\n\nnamespace m1une\
    \ {\nnamespace string {\n\nstruct LongestCommonSubsequence {\n    std::vector<std::pair<int,\
    \ int>> matches;\n\n    int length() const {\n        return int(matches.size());\n\
    \    }\n\n    bool empty() const {\n        return matches.empty();\n    }\n\n\
    \    std::vector<int> first_indices() const {\n        std::vector<int> result;\n\
    \        result.reserve(matches.size());\n        for (auto [i, j] : matches)\
    \ {\n            (void)j;\n            result.push_back(i);\n        }\n     \
    \   return result;\n    }\n\n    std::vector<int> second_indices() const {\n \
    \       std::vector<int> result;\n        result.reserve(matches.size());\n  \
    \      for (auto [i, j] : matches) {\n            (void)i;\n            result.push_back(j);\n\
    \        }\n        return result;\n    }\n\n    template <class Sequence>\n \
    \   std::vector<std::remove_cv_t<std::remove_reference_t<decltype(std::declval<const\
    \ Sequence&>()[0])>>>\n    values_from_first(const Sequence& first) const {\n\
    \        using Value = std::remove_cv_t<std::remove_reference_t<decltype(std::declval<const\
    \ Sequence&>()[0])>>;\n        std::vector<Value> result;\n        result.reserve(matches.size());\n\
    \        for (auto [i, j] : matches) {\n            (void)j;\n            result.push_back(first[i]);\n\
    \        }\n        return result;\n    }\n\n    template <class Sequence>\n \
    \   std::vector<std::remove_cv_t<std::remove_reference_t<decltype(std::declval<const\
    \ Sequence&>()[0])>>>\n    values_from_second(const Sequence& second) const {\n\
    \        using Value = std::remove_cv_t<std::remove_reference_t<decltype(std::declval<const\
    \ Sequence&>()[0])>>;\n        std::vector<Value> result;\n        result.reserve(matches.size());\n\
    \        for (auto [i, j] : matches) {\n            (void)i;\n            result.push_back(second[j]);\n\
    \        }\n        return result;\n    }\n};\n\nnamespace detail {\n\n// Bit\
    \ j records whether extending the column prefix to j + 1 raises the\n// value.\
    \ A step of -1 computes the suffix row without reversing either input.\ninline\
    \ std::vector<std::uint64_t> byte_lcs_bits(\n    const char* rows, int h, const\
    \ char* columns, int w, int step = 1\n) {\n    using Word = std::uint64_t;\n \
    \   const std::size_t words = (std::size_t(w) + 63) / 64;\n    std::array<int,\
    \ 256> row;\n    row.fill(-1);\n    int alphabet = 0;\n    for (int j = 0; j <\
    \ w; ++j) {\n        unsigned char c = columns[j * step];\n        if (row[c]\
    \ == -1) row[c] = alphabet++;\n    }\n    std::vector<Word> matches(alphabet *\
    \ words), dp(words);\n    for (int j = 0; j < w; ++j) {\n        int r = row[static_cast<unsigned\
    \ char>(columns[j * step])];\n        matches[r * words + j / 64] |= Word(1) <<\
    \ (j % 64);\n    }\n    for (int k = 0; k < h; ++k) {\n        unsigned char c\
    \ = rows[k * step];\n        if (row[c] == -1) continue;\n        const Word*\
    \ mask = matches.data() + row[c] * words;\n        // x & ~(x - ((dp << 1) | 1)),\
    \ with carry and borrow across words.\n        Word carry = 1, borrow = 0;\n \
    \       for (std::size_t i = 0; i < words; i++) {\n            const Word x =\
    \ dp[i] | mask[i];\n            const Word y = (dp[i] << 1) | carry;\n       \
    \     carry = dp[i] >> 63;\n            const Word diff = x - y - borrow;\n  \
    \          borrow = x < y || (x == y && borrow);\n            dp[i] = x & ~diff;\n\
    \        }\n    }\n    return dp;\n}\n\ninline void byte_lcs_row(std::vector<int>&\
    \ dp, const char* rows, int h,\n                         const char* columns,\
    \ int w, int step = 1) {\n    const auto bits = byte_lcs_bits(rows, h, columns,\
    \ w, step);\n    dp[0] = 0;\n    for (int j = 0; j < w; ++j) {\n        dp[j +\
    \ 1] = dp[j] + int((bits[j / 64] >> (j % 64)) & 1);\n    }\n}\n\ntemplate <class\
    \ A, class B>\ninline constexpr bool byte_lcs_inputs = is_byte_string<std::remove_cvref_t<A>>\
    \ &&\n                                        is_byte_string<std::remove_cvref_t<B>>;\n\
    \n}  // namespace detail\n\ntemplate <class FirstSequence, class SecondSequence>\n\
    int longest_common_subsequence_length(const FirstSequence& first, const SecondSequence&\
    \ second) {\n    const auto& a = detail::symbols(first);\n    const auto& b =\
    \ detail::symbols(second);\n    const int n = int(a.size());\n    const int m\
    \ = int(b.size());\n    if (n == 0 || m == 0) return 0;\n    if constexpr (detail::byte_lcs_inputs<decltype(a),\
    \ decltype(b)>) {\n        if (std::min(n, m) >= 64) {\n            const auto\
    \ bits = n >= m ? detail::byte_lcs_bits(a.data(), n, b.data(), m)\n          \
    \                           : detail::byte_lcs_bits(b.data(), m, a.data(), n);\n\
    \            int length = 0;\n            for (auto word : bits) length += std::popcount(word);\n\
    \            return length;\n        }\n    }\n    std::vector<int> dp(std::min(n,\
    \ m) + 1);\n    if (m <= n) {\n        detail::alignment_row<false>(dp, n, m,\
    \ [&](int i, int j) { return a[i] == b[j]; });\n    } else {\n        detail::alignment_row<false>(dp,\
    \ m, n, [&](int i, int j) { return a[j] == b[i]; });\n    }\n    return dp.back();\n\
    }\n\n// Entry j is LCS(first, second[0, j)). The column sequence stays fixed.\n\
    template <class A, class B>\nstd::vector<int> longest_common_subsequence_prefix_lengths(const\
    \ A& first, const B& second) {\n    const auto& a = detail::symbols(first);\n\
    \    const auto& b = detail::symbols(second);\n    const int n = int(a.size()),\
    \ m = int(b.size());\n    std::vector<int> dp(m + 1);\n    if (!n || !m) return\
    \ dp;\n    if constexpr (detail::byte_lcs_inputs<decltype(a), decltype(b)>) {\n\
    \        if (m >= 64 && n >= 16) {\n            detail::byte_lcs_row(dp, a.data(),\
    \ n, b.data(), m);\n            return dp;\n        }\n    }\n    detail::alignment_row<false>(dp,\
    \ n, m, [&](int i, int j) { return a[i] == b[j]; });\n    return dp;\n}\n\n//\
    \ dp[i][j] is the LCS length of first[0, i) and second[0, j).\ntemplate <class\
    \ FirstSequence, class SecondSequence>\nstd::vector<std::vector<int>> longest_common_subsequence_dp(\n\
    \    const FirstSequence& first,\n    const SecondSequence& second\n) {\n    int\
    \ n = int(detail::symbols(first).size());\n    int m = int(detail::symbols(second).size());\n\
    \    std::vector<std::vector<int>> dp(n + 1, std::vector<int>(m + 1, 0));\n  \
    \  for (int i = 0; i < n; i++) {\n        for (int j = 0; j < m; j++) {\n    \
    \        if (first[i] == second[j]) {\n                dp[i + 1][j + 1] = dp[i][j]\
    \ + 1;\n            } else {\n                dp[i + 1][j + 1] = std::max(dp[i][j\
    \ + 1], dp[i + 1][j]);\n            }\n        }\n    }\n    return dp;\n}\n\n\
    template <class FirstSequence, class SecondSequence>\nLongestCommonSubsequence\
    \ longest_common_subsequence(\n    const FirstSequence& first,\n    const SecondSequence&\
    \ second\n) {\n    const auto dp = longest_common_subsequence_dp(first, second);\n\
    \    int i = int(dp.size()) - 1;\n    int j = int(dp.front().size()) - 1;\n  \
    \  LongestCommonSubsequence result;\n    result.matches.reserve(dp[i][j]);\n \
    \   while (i > 0 && j > 0) {\n        if (first[i - 1] == second[j - 1]) {\n \
    \           result.matches.emplace_back(i - 1, j - 1);\n            i--;\n   \
    \         j--;\n        } else if (dp[i - 1][j] >= dp[i][j - 1]) {\n         \
    \   i--;\n        } else {\n            j--;\n        }\n    }\n    std::reverse(result.matches.begin(),\
    \ result.matches.end());\n    return result;\n}\n\ntemplate <class A, class B>\n\
    LongestCommonSubsequence longest_common_subsequence_linear_space(const A& first,\
    \ const B& second) {\n    const auto& a = detail::symbols(first);\n    const auto&\
    \ b = detail::symbols(second);\n    LongestCommonSubsequence result;\n    auto\
    \ equal = [&](int i, int j) { return a[i] == b[j]; };\n    auto emit = [&](int\
    \ i, int j) { result.matches.emplace_back(i, j); };\n    if constexpr (detail::byte_lcs_inputs<decltype(a),\
    \ decltype(b)>) {\n        // Match Hirschberg's orientation so the work buffers\
    \ use the shorter side.\n        std::string_view rows = a, columns = b;\n   \
    \     if (rows.size() < columns.size()) std::swap(rows, columns);\n        auto\
    \ fast_row = [&](std::vector<int>& dp, int i, int j, int h, int w, int step) {\n\
    \            if (w < 128 || h < 16) return false;\n            detail::byte_lcs_row(dp,\
    \ rows.data() + i, h, columns.data() + j, w, step);\n            return true;\n\
    \        };\n        detail::hirschberg<false>(int(a.size()), int(b.size()), equal,\
    \ emit, fast_row);\n    } else {\n        detail::hirschberg<false>(int(a.size()),\
    \ int(b.size()), equal, emit);\n    }\n    return result;\n}\n\nnamespace detail\
    \ {\n\ntemplate <bool Restore, class A, class B>\nauto sparse_lcs(const A& a,\
    \ const B& b) {\n    using Key = std::common_type_t<decltype(a[0]), decltype(b[0])>;\n\
    \    auto index = [&] {\n        if constexpr (std::is_same_v<Key, std::remove_cvref_t<decltype(b[0])>>)\
    \ {\n            return algo::OccurrenceIndex<Key>(b);\n        } else {\n   \
    \         return algo::OccurrenceIndex<Key>(std::vector<Key>(b.begin(), b.end()));\n\
    \        }\n    }();\n    struct Match {\n        int i, j;\n        std::size_t\
    \ previous;\n    };\n    std::vector<Match> history;\n    std::vector<std::size_t>\
    \ head;\n    std::vector<int> tails;\n    for (int i = 0; i < int(a.size()); ++i)\
    \ {\n        auto positions = index.positions(a[i]);\n        // Descending order\
    \ prevents using a[i] twice in one subsequence.\n        for (auto it = positions.rbegin();\
    \ it != positions.rend(); ++it) {\n            int j = *it;\n            auto\
    \ at = std::lower_bound(tails.begin(), tails.end(), j);\n            if (at !=\
    \ tails.end() && *at == j) continue;\n            std::size_t k = at - tails.begin();\n\
    \            if (at == tails.end()) tails.push_back(j);\n            else *at\
    \ = j;\n            if constexpr (Restore) {\n                history.push_back({i,\
    \ j, k ? head[k - 1] : 0});\n                if (k == head.size()) head.push_back(0);\n\
    \                head[k] = history.size() - 1;\n            }\n        }\n   \
    \ }\n    if constexpr (Restore) {\n        LongestCommonSubsequence result;\n\
    \        result.matches.resize(tails.size());\n        std::size_t at = head.empty()\
    \ ? 0 : head.back();\n        for (std::size_t k = tails.size(); k > 0; --k) {\n\
    \            const auto& match = history[at];\n            result.matches[k -\
    \ 1] = {match.i, match.j};\n            at = match.previous;\n        }\n    \
    \    return result;\n    } else {\n        return int(tails.size());\n    }\n\
    }\n\n}  // namespace detail\n\ntemplate <class A, class B>\nint sparse_longest_common_subsequence_length(const\
    \ A& first, const B& second) {\n    return detail::sparse_lcs<false>(detail::symbols(first),\
    \ detail::symbols(second));\n}\n\ntemplate <class A, class B>\nLongestCommonSubsequence\
    \ sparse_longest_common_subsequence(const A& first, const B& second) {\n    return\
    \ detail::sparse_lcs<true>(detail::symbols(first), detail::symbols(second));\n\
    }\n\n}  // namespace string\n}  // namespace m1une\n\n#endif  // M1UNE_STRING_LONGEST_COMMON_SUBSEQUENCE_HPP\n"
  dependsOn:
  - algo/sequence/occurrence_index.hpp
  - string/detail/hirschberg.hpp
  - string/detail/symbols.hpp
  isVerificationFile: false
  path: string/longest_common_subsequence.hpp
  requiredBy:
  - string/all.hpp
  timestamp: '2026-12-24 16:05:29+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/string/string_algorithms.test.cpp
  - verify/string/prefix_substring_lcs.test.cpp
  - verify/string/longest_common_subsequence.test.cpp
documentation_of: string/longest_common_subsequence.hpp
layout: document
title: Longest Common Subsequence
---

## Overview

`longest_common_subsequence(first, second)` finds one longest sequence that is
a subsequence of both inputs. The returned object stores matched index pairs,
so the values can be recovered from either input.

Use `longest_common_subsequence_length(first, second)` when only the length is
needed. It avoids storing the full DP table.

`FirstSequence` and `SecondSequence` must provide `size()` and `operator[]`.
The expression `first[i] == second[j]` must be valid. For example, two
`std::vector<long long>` inputs work directly. Character arrays ignore one
trailing null terminator and preserve embedded nulls.

## Result

| Field or Method | Description | Complexity |
| --- | --- | --- |
| `std::vector<std::pair<int, int>> matches` | Matched index pairs in increasing order. | $O(1)$ |
| `int length() const` | Returns the LCS length. | $O(1)$ |
| `bool empty() const` | Returns whether the length is zero. | $O(1)$ |
| `std::vector<int> first_indices() const` | Returns matched indices in the first sequence. | $O(L)$ |
| `std::vector<int> second_indices() const` | Returns matched indices in the second sequence. | $O(L)$ |
| `std::vector<T> values_from_first(first) const` | Returns the matched values from the first sequence. | $O(L)$ |
| `std::vector<T> values_from_second(second) const` | Returns the matched values from the second sequence. | $O(L)$ |

Here $L$ is the LCS length. If several longest subsequences exist, any one of
them may be returned.

## Functions

Let $N$ and $M$ be the lengths of the first and second sequences. The table
gives the general bounds. Byte strings can use the faster paths below.

| Function | Description | Complexity |
| --- | --- | --- |
| `int longest_common_subsequence_length(const FirstSequence& first, const SecondSequence& second)` | Returns the LCS length. | $O(NM)$ time, $O(\min(N, M))$ memory |
| `template <class A, class B> std::vector<int> longest_common_subsequence_prefix_lengths(const A& first, const B& second)` | Last row only. Entry j compares all of first with `second[0,j)`. | $O(NM)$ time and $O(M)$ memory |
| `std::vector<std::vector<int>> longest_common_subsequence_dp(const FirstSequence& first, const SecondSequence& second)` | Returns all prefix lengths. Entry `dp[i][j]` is the LCS length of `first[0,i)` and `second[0,j)`. | $O(NM)$ time and memory |
| `LongestCommonSubsequence longest_common_subsequence(const FirstSequence& first, const SecondSequence& second)` | Returns one LCS as matched index pairs. | $O(NM)$ time and memory |

### Bit-parallel DP for byte strings

**Each bit-parallel call initializes a lookup table of $\sigma=256$ integers**
(1 KiB with 32-bit `int`), even if the input contains only one distinct
byte. The table maps byte values to masks. Only the $D$ distinct bytes
in the column sequence get a mask, and the DP uses one more packed row.

For two byte strings (`std::string`, `std::string_view` or character arrays),
let $S=\min(N,M)$ and $w=64$ bits per word.

| Function | When bit-parallel DP runs | Column sequence | Time | Extra space beyond the result |
| --- | --- | --- | --- | --- |
| `longest_common_subsequence_length` | $S\ge 64$ | Shorter input (second on ties) | $O(\sigma+NM/w)$ | $O(\sigma+DS/w)$ |
| `longest_common_subsequence_prefix_lengths` | $N\ge 16$ and $M\ge 64$ | Second input | $O(\sigma+M+(N+D)M/w)$ | $O(\sigma+DM/w)$ |

Below these thresholds, both functions skip the lookup table and use ordinary
row DP for nonempty inputs. For example, with $N=M=64$ and only one distinct
byte, the length query uses 256 `int` entries plus two 64-bit words. With
$N=M=32$ it uses just one row of 33 `int` entries. The full-table functions
`longest_common_subsequence_dp` and `longest_common_subsequence` always
skip the byte lookup table.

**Work per row.** With two 4096-byte strings, a length query visits
at most 64 packed words per row, or 262,144 word iterations across
all rows. Ordinary row DP updates 16,777,216 cells. The packed loop
skips a row entirely when its byte is absent from the column sequence.

## Prefix queries

Use `longest_common_subsequence_prefix_lengths` to obtain the final row
directly. The second input always provides the columns, including when
it is longer. The bit-parallel version expands the packed increments by
prefix summation to produce $M+1$ integers.
The length-only API skips that expansion and keeps the shorter input
as the column sequence.

The table has `N + 1` rows and `M + 1` columns. Row zero and column zero
represent empty prefixes. Each lookup takes $O(1)$. For offline queries
where the second range may start later, see
[Prefix-Substring LCS](https://m1une.github.io/m1une_library/string/prefix_substring_lcs.hpp).

<!-- verify-run -->
```cpp
#include "string/longest_common_subsequence.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<int> a{1, 3, 2, 4}, b{3, 1, 2};
    auto last = m1une::string::longest_common_subsequence_prefix_lengths(a, b);
    std::vector<int> expected{0, 1, 1, 2};
    assert(last == expected);
    const auto dp = m1une::string::longest_common_subsequence_dp(a, b);
    assert(last == dp.back());
    assert(dp[0][3] == 0);
    assert(dp[2][2] == 1);
    assert(dp[3][3] == 2);
    assert(dp.back().back() == m1une::string::longest_common_subsequence_length(a, b));
}
```

## Example

```cpp
#include "string/longest_common_subsequence.hpp"

#include <iostream>
#include <string>

int main() {
    std::string first = "abcbdab";
    std::string second = "bdcaba";
    auto result = m1une::string::longest_common_subsequence(first, second);

    std::cout << result.length() << "\n"; // 4
    for (char value : result.values_from_first(first)) {
        std::cout << value;
    }
    std::cout << "\n";
}
```

## Low memory and sparse matches

Choose Hirschberg for restoration when the full table is too large. It keeps
two rows and a logarithmic recursion stack. For byte strings, each forward
or reverse pass over at least 16 rows and 128 columns uses bit-parallel DP
and initializes its own 256-entry lookup table. The passes run sequentially.
The two rows and temporary masks together
take $O(\min(N,M))$ space for a fixed byte alphabet. Overlapping ties can
yield different valid indices from full-table restoration.

Hunt–Szymanski is useful for permutations or large alphabets. Let $R$ count all equal pairs of positions and $M$ be the second length. Equality must agree with the strict weak ordering of the common element type after conversion. The common type must preserve equality. If the second element type needs
conversion, the second sequence must also provide `begin()` and `end()`.
The length query needs $O(M)$ space. Restoration needs up to $O(M+R)$ space. If most symbols match, prefer the regular length function or linear-space restoration.

| Signature | Behavior | Time |
| --- | --- | --- |
| `LongestCommonSubsequence longest_common_subsequence_linear_space(const A& first, const B& second)` | Return matched index pairs using Hirschberg. | $O(NM)$ |
| `int sparse_longest_common_subsequence_length(const A& first, const B& second)` | Length without a predecessor history. | $O((N+M+R)\log M)$ |
| `LongestCommonSubsequence sparse_longest_common_subsequence(const A& first, const B& second)` | Restore via a strictly increasing subsequence of match positions. | $O((N+M+R)\log M)$ |

<!-- verify-run -->
```cpp
#include "string/longest_common_subsequence.hpp"
#include <cassert>
int main() {
    using namespace m1une::string;
    std::vector<int> a = {9, 3, 7, 3}, b = {3, 9, 7, 3};
    auto x = longest_common_subsequence_linear_space(a, b);
    auto y = sparse_longest_common_subsequence(a, b);
    assert(x.length() == 3 && y.length() == 3);
    assert(y.values_from_first(a) == y.values_from_second(b));
    assert(sparse_longest_common_subsequence_length(a, b) == 3);
}
```
