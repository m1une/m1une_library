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
    \ m1une::algo\n\n\n#line 1 \"string/detail/hirschberg.hpp\"\n\n\n\n#line 6 \"\
    string/detail/hirschberg.hpp\"\n\nnamespace m1une::string::detail {\n\n// Enumerate\
    \ diagonal steps of one optimal alignment in increasing order.\n// Reuse both\
    \ rows throughout the recursion, including on unbalanced splits.\ntemplate <bool\
    \ Edit, class Equal, class Emit>\nvoid hirschberg(int n, int m, Equal equal, Emit\
    \ emit) {\n    const bool flip = n < m;\n    if (flip) std::swap(n, m);\n    if\
    \ (!m) return;\n    auto same = [&](int i, int j) { return flip ? equal(j, i)\
    \ : equal(i, j); };\n    auto diagonal = [&](int i, int j) {\n        if (flip)\
    \ emit(j, i);\n        else emit(i, j);\n    };\n    std::vector<int> front(m\
    \ + 1), back(m + 1);\n    auto row = [&](std::vector<int>& dp, int i0, int j0,\
    \ int h, int w, int step) {\n        for (int j = 0; j <= w; ++j) dp[j] = Edit\
    \ ? j : 0;\n        for (int i = 0; i < h; ++i) {\n            int diag = dp[0];\n\
    \            if constexpr (Edit) ++dp[0];\n            for (int j = 0; j < w;\
    \ ++j) {\n                int up = dp[j + 1];\n                if (same(i0 + i\
    \ * step, j0 + j * step)) dp[j + 1] = diag + !Edit;\n                else if constexpr\
    \ (Edit) dp[j + 1] = 1 + std::min({diag, up, dp[j]});\n                else dp[j\
    \ + 1] = std::max(up, dp[j]);\n                diag = up;\n            }\n   \
    \     }\n    };\n    auto solve = [&](auto& self, int i, int r, int j, int t)\
    \ -> void {\n        while (i < r && j < t && same(i, j)) diagonal(i++, j++);\n\
    \        if (i == r || j == t) return;\n        if (r - i == 1 || t - j == 1)\
    \ {\n            for (int x = i; x < r; ++x) {\n                for (int y = j;\
    \ y < t; ++y) if (same(x, y)) {\n                    diagonal(x, y);\n       \
    \             return;\n                }\n            }\n            if constexpr\
    \ (Edit) diagonal(i, j);\n            return;\n        }\n        int mid = i\
    \ + (r - i) / 2, w = t - j;\n        row(front, i, j, mid - i, w, 1);\n      \
    \  row(back, r - 1, t - 1, r - mid, w, -1);\n        int cut = 0;\n        for\
    \ (int k = 1; k <= w; ++k) {\n            int a = front[k] + back[w - k], b =\
    \ front[cut] + back[w - cut];\n            if (Edit ? a < b : a > b) cut = k;\n\
    \        }\n        self(self, i, mid, j, j + cut);\n        self(self, mid, r,\
    \ j + cut, t);\n    };\n    solve(solve, 0, n, 0, m);\n}\n\n}  // namespace m1une::string::detail\n\
    \n\n#line 1 \"string/detail/symbols.hpp\"\n\n\n\n#include <cstddef>\n#include\
    \ <string>\n#line 8 \"string/detail/symbols.hpp\"\n\nnamespace m1une::string::detail\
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
    \n\n#line 17 \"string/longest_common_subsequence.hpp\"\n\nnamespace m1une {\n\
    namespace string {\n\nstruct LongestCommonSubsequence {\n    std::vector<std::pair<int,\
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
    \ i records whether extending the prefix to i + 1 raises the DP value.\ninline\
    \ int byte_lcs_length(std::string_view a, std::string_view b) {\n    if (a.size()\
    \ > b.size()) std::swap(a, b);\n    using Word = std::uint64_t;\n    const std::size_t\
    \ words = (a.size() + 63) / 64;\n    std::array<int, 256> row;\n    row.fill(-1);\n\
    \    int alphabet = 0;\n    for (unsigned char c : a) {\n        if (row[c] ==\
    \ -1) row[c] = alphabet++;\n    }\n    std::vector<Word> matches(alphabet * words),\
    \ dp(words);\n    for (std::size_t i = 0; i < a.size(); i++) {\n        int r\
    \ = row[static_cast<unsigned char>(a[i])];\n        matches[r * words + i / 64]\
    \ |= Word(1) << (i % 64);\n    }\n    for (unsigned char c : b) {\n        if\
    \ (row[c] == -1) continue;\n        const Word* mask = matches.data() + row[c]\
    \ * words;\n        // x & ~(x - ((dp << 1) | 1)), with carry and borrow across\
    \ words.\n        Word carry = 1, borrow = 0;\n        for (std::size_t i = 0;\
    \ i < words; i++) {\n            const Word x = dp[i] | mask[i];\n           \
    \ const Word y = (dp[i] << 1) | carry;\n            carry = dp[i] >> 63;\n   \
    \         const Word diff = x - y - borrow;\n            borrow = x < y || (x\
    \ == y && borrow);\n            dp[i] = x & ~diff;\n        }\n    }\n    int\
    \ length = 0;\n    for (Word word : dp) length += std::popcount(word);\n    return\
    \ length;\n}\n\n}  // namespace detail\n\ntemplate <class FirstSequence, class\
    \ SecondSequence>\nint longest_common_subsequence_length(const FirstSequence&\
    \ first, const SecondSequence& second) {\n    const auto& a = detail::symbols(first);\n\
    \    const auto& b = detail::symbols(second);\n    const int n = int(a.size());\n\
    \    const int m = int(b.size());\n    if (n == 0 || m == 0) return 0;\n    if\
    \ constexpr (detail::is_byte_string<std::remove_cvref_t<decltype(a)>> &&\n   \
    \               detail::is_byte_string<std::remove_cvref_t<decltype(b)>>) {\n\
    \        if (std::min(n, m) >= 64) {\n            return detail::byte_lcs_length(a,\
    \ b);\n        }\n    }\n    if (m <= n) {\n        std::vector<int> dp(m + 1,\
    \ 0);\n        for (int i = 0; i < n; i++) {\n            int diagonal = 0;\n\
    \            for (int j = 0; j < m; j++) {\n                int up = dp[j + 1];\n\
    \                if (first[i] == second[j]) {\n                    dp[j + 1] =\
    \ diagonal + 1;\n                } else {\n                    dp[j + 1] = std::max(dp[j\
    \ + 1], dp[j]);\n                }\n                diagonal = up;\n         \
    \   }\n        }\n        return dp[m];\n    } else {\n        std::vector<int>\
    \ dp(n + 1, 0);\n        for (int j = 0; j < m; j++) {\n            int diagonal\
    \ = 0;\n            for (int i = 0; i < n; i++) {\n                int up = dp[i\
    \ + 1];\n                if (first[i] == second[j]) {\n                    dp[i\
    \ + 1] = diagonal + 1;\n                } else {\n                    dp[i + 1]\
    \ = std::max(dp[i + 1], dp[i]);\n                }\n                diagonal =\
    \ up;\n            }\n        }\n        return dp[n];\n    }\n}\n\n// dp[i][j]\
    \ is the LCS length of first[0, i) and second[0, j).\ntemplate <class FirstSequence,\
    \ class SecondSequence>\nstd::vector<std::vector<int>> longest_common_subsequence_dp(\n\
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
    \ b = detail::symbols(second);\n    LongestCommonSubsequence result;\n    detail::hirschberg<false>(int(a.size()),\
    \ int(b.size()),\n        [&](int i, int j) { return a[i] == b[j]; },\n      \
    \  [&](int i, int j) { result.matches.emplace_back(i, j); });\n    return result;\n\
    }\n\nnamespace detail {\n\ntemplate <bool Restore, class A, class B>\nauto sparse_lcs(const\
    \ A& a, const B& b) {\n    using Key = std::common_type_t<decltype(a[0]), decltype(b[0])>;\n\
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
    \ i records whether extending the prefix to i + 1 raises the DP value.\ninline\
    \ int byte_lcs_length(std::string_view a, std::string_view b) {\n    if (a.size()\
    \ > b.size()) std::swap(a, b);\n    using Word = std::uint64_t;\n    const std::size_t\
    \ words = (a.size() + 63) / 64;\n    std::array<int, 256> row;\n    row.fill(-1);\n\
    \    int alphabet = 0;\n    for (unsigned char c : a) {\n        if (row[c] ==\
    \ -1) row[c] = alphabet++;\n    }\n    std::vector<Word> matches(alphabet * words),\
    \ dp(words);\n    for (std::size_t i = 0; i < a.size(); i++) {\n        int r\
    \ = row[static_cast<unsigned char>(a[i])];\n        matches[r * words + i / 64]\
    \ |= Word(1) << (i % 64);\n    }\n    for (unsigned char c : b) {\n        if\
    \ (row[c] == -1) continue;\n        const Word* mask = matches.data() + row[c]\
    \ * words;\n        // x & ~(x - ((dp << 1) | 1)), with carry and borrow across\
    \ words.\n        Word carry = 1, borrow = 0;\n        for (std::size_t i = 0;\
    \ i < words; i++) {\n            const Word x = dp[i] | mask[i];\n           \
    \ const Word y = (dp[i] << 1) | carry;\n            carry = dp[i] >> 63;\n   \
    \         const Word diff = x - y - borrow;\n            borrow = x < y || (x\
    \ == y && borrow);\n            dp[i] = x & ~diff;\n        }\n    }\n    int\
    \ length = 0;\n    for (Word word : dp) length += std::popcount(word);\n    return\
    \ length;\n}\n\n}  // namespace detail\n\ntemplate <class FirstSequence, class\
    \ SecondSequence>\nint longest_common_subsequence_length(const FirstSequence&\
    \ first, const SecondSequence& second) {\n    const auto& a = detail::symbols(first);\n\
    \    const auto& b = detail::symbols(second);\n    const int n = int(a.size());\n\
    \    const int m = int(b.size());\n    if (n == 0 || m == 0) return 0;\n    if\
    \ constexpr (detail::is_byte_string<std::remove_cvref_t<decltype(a)>> &&\n   \
    \               detail::is_byte_string<std::remove_cvref_t<decltype(b)>>) {\n\
    \        if (std::min(n, m) >= 64) {\n            return detail::byte_lcs_length(a,\
    \ b);\n        }\n    }\n    if (m <= n) {\n        std::vector<int> dp(m + 1,\
    \ 0);\n        for (int i = 0; i < n; i++) {\n            int diagonal = 0;\n\
    \            for (int j = 0; j < m; j++) {\n                int up = dp[j + 1];\n\
    \                if (first[i] == second[j]) {\n                    dp[j + 1] =\
    \ diagonal + 1;\n                } else {\n                    dp[j + 1] = std::max(dp[j\
    \ + 1], dp[j]);\n                }\n                diagonal = up;\n         \
    \   }\n        }\n        return dp[m];\n    } else {\n        std::vector<int>\
    \ dp(n + 1, 0);\n        for (int j = 0; j < m; j++) {\n            int diagonal\
    \ = 0;\n            for (int i = 0; i < n; i++) {\n                int up = dp[i\
    \ + 1];\n                if (first[i] == second[j]) {\n                    dp[i\
    \ + 1] = diagonal + 1;\n                } else {\n                    dp[i + 1]\
    \ = std::max(dp[i + 1], dp[i]);\n                }\n                diagonal =\
    \ up;\n            }\n        }\n        return dp[n];\n    }\n}\n\n// dp[i][j]\
    \ is the LCS length of first[0, i) and second[0, j).\ntemplate <class FirstSequence,\
    \ class SecondSequence>\nstd::vector<std::vector<int>> longest_common_subsequence_dp(\n\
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
    \ b = detail::symbols(second);\n    LongestCommonSubsequence result;\n    detail::hirschberg<false>(int(a.size()),\
    \ int(b.size()),\n        [&](int i, int j) { return a[i] == b[j]; },\n      \
    \  [&](int i, int j) { result.matches.emplace_back(i, j); });\n    return result;\n\
    }\n\nnamespace detail {\n\ntemplate <bool Restore, class A, class B>\nauto sparse_lcs(const\
    \ A& a, const B& b) {\n    using Key = std::common_type_t<decltype(a[0]), decltype(b[0])>;\n\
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
  timestamp: '2026-12-24 15:15:53+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/string/string_algorithms.test.cpp
  - verify/string/longest_common_subsequence.test.cpp
  - verify/string/prefix_substring_lcs.test.cpp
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

Let $N$ = `first.size()` and $M$ = `second.size()`.

| Function | Description | Complexity |
| --- | --- | --- |
| `int longest_common_subsequence_length(const FirstSequence& first, const SecondSequence& second)` | Returns the LCS length. | $O(NM)$ time, $O(\min(N, M))$ memory |
| `std::vector<std::vector<int>> longest_common_subsequence_dp(const FirstSequence& first, const SecondSequence& second)` | Returns all prefix lengths. Entry `dp[i][j]` is the LCS length of `first[0,i)` and `second[0,j)`. | $O((N+1)(M+1))$ time and memory |
| `LongestCommonSubsequence longest_common_subsequence(const FirstSequence& first, const SecondSequence& second)` | Returns one LCS as matched index pairs. | $O(NM)$ time and memory |

The length-only function uses one DP row for general sequences. If both
inputs are byte strings (`std::string`, `std::string_view` or character
arrays) of at least 64 bytes each, it uses bit-parallel DP. Write
$S=\min(N,M)$, $T=\max(N,M)$, $W=\lceil S/64\rceil$ and let $D$ be the
number of distinct bytes in the shorter string. This takes
$O(S+(T+D)W+256)$ time and $O((D+1)W+256)$ auxiliary words.

## Prefix queries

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
    const auto dp = m1une::string::longest_common_subsequence_dp(a, b);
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

Choose Hirschberg for restoration when the full table is too large. The two rows take $O(\min(N,M))$ space plus a logarithmic recursion stack. Ties can yield different valid indices.

Hunt–Szymanski is useful for permutations or large alphabets. Let $R$ count all equal pairs of positions and $M$ be the second length. Equality must agree with the strict weak ordering of the common element type after conversion. The common type must preserve equality. If the second element type needs
conversion, the second sequence must also provide `begin()` and `end()`.
The length query needs $O(M)$ space. Restoration needs up to $O(M+R)$ space. If most symbols match, prefer the regular length function or linear-space restoration.

| Signature | Behavior | Time |
| --- | --- | --- |
| `LongestCommonSubsequence longest_common_subsequence_linear_space(const A& first, const B& second)` | Return matched index pairs using Hirschberg. | $O(1+NM)$ |
| `int sparse_longest_common_subsequence_length(const A& first, const B& second)` | Length without a predecessor history. | $O((N+M+R)\log(M+2))$ |
| `LongestCommonSubsequence sparse_longest_common_subsequence(const A& first, const B& second)` | Restore via a strictly increasing subsequence of match positions. | $O((N+M+R)\log(M+2))$ |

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
