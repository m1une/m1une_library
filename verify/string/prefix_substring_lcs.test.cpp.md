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
  - icon: ':heavy_check_mark:'
    path: string/longest_common_subsequence.hpp
    title: Longest Common Subsequence
  - icon: ':heavy_check_mark:'
    path: string/prefix_substring_lcs.hpp
    title: Prefix-Substring LCS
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
    PROBLEM: https://judge.yosupo.jp/problem/prefix_substring_lcs
    links:
    - https://judge.yosupo.jp/problem/prefix_substring_lcs
  bundledCode: "#line 1 \"verify/string/prefix_substring_lcs.test.cpp\"\n#define PROBLEM\
    \ \"https://judge.yosupo.jp/problem/prefix_substring_lcs\"\n\n#line 1 \"string/prefix_substring_lcs.hpp\"\
    \n\n\n\n#include <algorithm>\n#include <cassert>\n#include <type_traits>\n#include\
    \ <utility>\n#include <vector>\n\nnamespace m1une {\nnamespace string {\n\n//\
    \ Answers LCS-length queries between a prefix of the first sequence and a\n//\
    \ substring of the second sequence. Queries are evaluated as one offline batch.\n\
    template <class FirstSequence, class SecondSequence>\nclass PrefixSubstringLcs\
    \ {\n   private:\n    struct Query {\n        int first_prefix;\n        int second_left;\n\
    \        int second_right;\n    };\n\n    FirstSequence _first;\n    SecondSequence\
    \ _second;\n    std::vector<Query> _queries;\n\n   public:\n    PrefixSubstringLcs(FirstSequence\
    \ first, SecondSequence second)\n        : _first(std::move(first)), _second(std::move(second))\
    \ {}\n\n    int first_size() const {\n        return int(_first.size());\n   \
    \ }\n\n    int second_size() const {\n        return int(_second.size());\n  \
    \  }\n\n    int query_count() const {\n        return int(_queries.size());\n\
    \    }\n\n    bool empty() const {\n        return _queries.empty();\n    }\n\n\
    \    void reserve(int query_capacity) {\n        assert(0 <= query_capacity);\n\
    \        _queries.reserve(query_capacity);\n    }\n\n    void clear() {\n    \
    \    _queries.clear();\n    }\n\n    // Adds LCS(first[0..first_prefix), second[second_left..second_right))\
    \ and\n    // returns its insertion-order ID.\n    int add_query(int first_prefix,\
    \ int second_left, int second_right) {\n        assert(0 <= first_prefix && first_prefix\
    \ <= first_size());\n        assert(0 <= second_left && second_left <= second_right);\n\
    \        assert(second_right <= second_size());\n        const int id = query_count();\n\
    \        _queries.push_back(Query{first_prefix, second_left, second_right});\n\
    \        return id;\n    }\n\n    std::vector<int> calculate() const {\n     \
    \   const int count = query_count();\n        std::vector<int> answers(count,\
    \ 0);\n        // Translate all nonempty queries to the smallest enclosing window.\n\
    \        int first_length = 0, offset = second_size(), end = 0;\n        for (const\
    \ Query& query : _queries) {\n            if (query.first_prefix == 0 || query.second_left\
    \ == query.second_right) continue;\n            first_length = std::max(first_length,\
    \ query.first_prefix);\n            offset = std::min(offset, query.second_left);\n\
    \            end = std::max(end, query.second_right);\n        }\n        if (first_length\
    \ == 0) return answers;\n        const int second_length = end - offset;\n\n \
    \       std::vector<std::vector<int>> queries_by_prefix(first_length + 1);\n \
    \       for (int id = 0; id < count; id++) {\n            const Query& query =\
    \ _queries[id];\n            if (query.first_prefix > 0 &&\n                query.second_left\
    \ < query.second_right) {\n                queries_by_prefix[query.first_prefix].push_back(id);\n\
    \            }\n        }\n\n        // seaweed[j] is the bottom endpoint of the\
    \ seaweed entering at j for\n        // the current prefix of the first sequence.\
    \ -1 denotes the left edge.\n        std::vector<int> seaweed(second_length);\n\
    \        for (int j = 0; j < second_length; j++) seaweed[j] = j;\n\n        std::vector<int>\
    \ heads(second_length + 1, -1);\n        std::vector<int> next(count, -1);\n \
    \       std::vector<int> fenwick(second_length + 1, 0);\n\n        for (int i\
    \ = 0; i < first_length; i++) {\n            int displaced = -1;\n           \
    \ for (int j = 0; j < second_length; j++) {\n                if (_first[i] ==\
    \ _second[offset + j] || seaweed[j] < displaced) {\n                    std::swap(seaweed[j],\
    \ displaced);\n                }\n            }\n\n            const std::vector<int>&\
    \ prefix_queries = queries_by_prefix[i + 1];\n            if (prefix_queries.empty())\
    \ continue;\n\n            std::fill(heads.begin(), heads.end(), -1);\n      \
    \      for (int id : prefix_queries) {\n                const int right = _queries[id].second_right\
    \ - offset;\n                next[id] = heads[right];\n                heads[right]\
    \ = id;\n            }\n            std::fill(fenwick.begin(), fenwick.end(),\
    \ 0);\n\n            int inserted = 0;\n            for (int right = 1; right\
    \ <= second_length; right++) {\n                const int endpoint = seaweed[right\
    \ - 1];\n                if (endpoint >= 0) {\n                    inserted++;\n\
    \                    for (int position = endpoint + 1;\n                     \
    \    position <= second_length;\n                         position += position\
    \ & -position) {\n                        fenwick[position]++;\n             \
    \       }\n                }\n\n                for (int id = heads[right]; id\
    \ != -1; id = next[id]) {\n                    const int left = _queries[id].second_left\
    \ - offset;\n                    int below_left = 0;\n                    for\
    \ (int position = left; position > 0;\n                         position -= position\
    \ & -position) {\n                        below_left += fenwick[position];\n \
    \                   }\n                    const int crossing = inserted - below_left;\n\
    \                    answers[id] = (right - left) - crossing;\n              \
    \  }\n            }\n        }\n        return answers;\n    }\n};\n\ntemplate\
    \ <class FirstSequence, class SecondSequence>\nPrefixSubstringLcs(FirstSequence&&,\
    \ SecondSequence&&)\n    -> PrefixSubstringLcs<\n        std::decay_t<FirstSequence>,\n\
    \        std::decay_t<SecondSequence>\n    >;\n\n}  // namespace string\n}  //\
    \ namespace m1une\n\n\n#line 1 \"string/longest_common_subsequence.hpp\"\n\n\n\
    \n#line 5 \"string/longest_common_subsequence.hpp\"\n#include <array>\n#include\
    \ <bit>\n#line 8 \"string/longest_common_subsequence.hpp\"\n#include <cstdint>\n\
    #include <string_view>\n#line 13 \"string/longest_common_subsequence.hpp\"\n\n\
    #line 1 \"algo/sequence/occurrence_index.hpp\"\n\n\n\n#line 6 \"algo/sequence/occurrence_index.hpp\"\
    \n#include <limits>\n#include <numeric>\n#include <span>\n#line 10 \"algo/sequence/occurrence_index.hpp\"\
    \n\nnamespace m1une::algo {\n\n// Positions are stored contiguously in (value,\
    \ index) order.\ntemplate <class T>\nclass OccurrenceIndex {\n    std::vector<T>\
    \ _keys;\n    std::vector<int> _offset;\n    std::vector<int> _positions;\n\n\
    \   public:\n    template <class Sequence>\n    explicit OccurrenceIndex(const\
    \ Sequence& values) {\n        assert(values.size() <= std::numeric_limits<int>::max());\n\
    \        _positions.resize(values.size());\n        std::iota(_positions.begin(),\
    \ _positions.end(), 0);\n        std::sort(_positions.begin(), _positions.end(),\
    \ [&](int i, int j) {\n            if (values[i] < values[j]) return true;\n \
    \           if (values[j] < values[i]) return false;\n            return i < j;\n\
    \        });\n        for (int i = 0; i < size(); ++i) {\n            const auto&\
    \ x = values[_positions[i]];\n            if (_keys.empty() || _keys.back() <\
    \ x) {\n                _keys.push_back(x);\n                _offset.push_back(i);\n\
    \            }\n        }\n        _offset.push_back(size());\n    }\n\n    int\
    \ size() const { return int(_positions.size()); }\n\n    std::span<const int>\
    \ positions(const T& x) const {\n        auto it = std::lower_bound(_keys.begin(),\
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
    }\n\n}  // namespace string\n}  // namespace m1une\n\n\n#line 5 \"verify/string/prefix_substring_lcs.test.cpp\"\
    \n\n#line 11 \"verify/string/prefix_substring_lcs.test.cpp\"\n\n#line 1 \"utilities/fast_io.hpp\"\
    \n\n\n\n#line 6 \"utilities/fast_io.hpp\"\n#include <cerrno>\n#include <charconv>\n\
    #line 9 \"utilities/fast_io.hpp\"\n#include <cstdio>\n#include <cstdlib>\n#line\
    \ 12 \"utilities/fast_io.hpp\"\n#include <cstring>\n#include <iterator>\n#line\
    \ 15 \"utilities/fast_io.hpp\"\n#include <sys/stat.h>\n#line 18 \"utilities/fast_io.hpp\"\
    \n#include <unistd.h>\n#line 20 \"utilities/fast_io.hpp\"\n\nnamespace m1une {\n\
    namespace utilities {\n\nstruct FastOutput;\n\nnamespace internal {\n\n// Shared\
    \ with the convenience helpers in template.hpp.\ninline FastOutput* standard_output_instance\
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
    \ m1une\n\n\n#line 13 \"verify/string/prefix_substring_lcs.test.cpp\"\n\nnamespace\
    \ {\n\ntemplate <class FirstSequence, class SecondSequence>\nint naive_lcs(\n\
    \    const FirstSequence& first,\n    int first_prefix,\n    const SecondSequence&\
    \ second,\n    int second_left,\n    int second_right\n) {\n    std::vector<int>\
    \ dp(second_right - second_left + 1, 0);\n    for (int i = 0; i < first_prefix;\
    \ i++) {\n        int diagonal = 0;\n        for (int j = second_left; j < second_right;\
    \ j++) {\n            const int up = dp[j - second_left + 1];\n            if\
    \ (first[i] == second[j]) {\n                dp[j - second_left + 1] = diagonal\
    \ + 1;\n            } else {\n                dp[j - second_left + 1] = std::max(\n\
    \                    dp[j - second_left + 1],\n                    dp[j - second_left]\n\
    \                );\n            }\n            diagonal = up;\n        }\n  \
    \  }\n    return dp.back();\n}\n\nvoid test_fixed() {\n    std::string first =\
    \ \"abac\";\n    std::string second = \"cababa\";\n    m1une::string::PrefixSubstringLcs\
    \ solver(first, second);\n    assert(solver.first_size() == 4);\n    assert(solver.second_size()\
    \ == 6);\n    assert(solver.empty());\n    solver.reserve(8);\n\n    assert(solver.add_query(0,\
    \ 0, 6) == 0);\n    assert(solver.add_query(4, 3, 3) == 1);\n    assert(solver.add_query(3,\
    \ 1, 5) == 2);\n    assert(solver.add_query(4, 0, 3) == 3);\n    assert(solver.query_count()\
    \ == 4);\n    std::vector<int> expected;\n    expected.push_back(0);\n    expected.push_back(0);\n\
    \    expected.push_back(3);\n    expected.push_back(2);\n    assert(solver.calculate()\
    \ == expected);\n    assert(solver.calculate() == expected);\n\n    solver.clear();\n\
    \    assert(solver.empty());\n    assert(solver.first_size() == 4);\n    assert(solver.calculate().empty());\n\
    \n    std::string empty_first;\n    std::string empty_second;\n    m1une::string::PrefixSubstringLcs\
    \ empty_solver(\n        empty_first,\n        empty_second\n    );\n    empty_solver.add_query(0,\
    \ 0, 0);\n    assert(empty_solver.calculate()[0] == 0);\n\n    std::vector<int>\
    \ first_values;\n    first_values.push_back(1);\n    first_values.push_back(3);\n\
    \    first_values.push_back(2);\n    std::vector<int> second_values;\n    second_values.push_back(3);\n\
    \    second_values.push_back(1);\n    second_values.push_back(2);\n    second_values.push_back(3);\n\
    \    m1une::string::PrefixSubstringLcs vector_solver(\n        first_values,\n\
    \        second_values\n    );\n    vector_solver.add_query(3, 0, 4);\n    vector_solver.add_query(2,\
    \ 2, 4);\n    expected.clear();\n    expected.push_back(2);\n    expected.push_back(1);\n\
    \    assert(vector_solver.calculate() == expected);\n}\n\nvoid test_sparse_queries()\
    \ {\n    struct Symbol {\n        int* comparisons;\n        bool operator==(const\
    \ Symbol&) const {\n            ++*comparisons;\n            return true;\n  \
    \      }\n    };\n    int comparisons = 0;\n    std::vector<Symbol> text(10000,\
    \ Symbol{&comparisons});\n    m1une::string::PrefixSubstringLcs solver(text, text);\n\
    \    solver.add_query(0, 0, 10000);\n    solver.add_query(10000, 0, 0);\n    assert(solver.calculate()\
    \ == std::vector<int>({0, 0}));\n    assert(comparisons == 0);\n    solver.add_query(100,\
    \ 9500, 9600);\n    solver.add_query(55, 9540, 9560);\n    assert(solver.calculate()\
    \ == std::vector<int>({0, 0, 100, 20}));\n    assert(comparisons == 10000);\n\
    }\n\nvoid test_randomized() {\n    std::uint64_t state = 20260716;\n    auto random\
    \ = [&state]() {\n        state ^= state << 7;\n        state ^= state >> 9;\n\
    \        return state;\n    };\n\n    for (int trial = 0; trial < 1000; trial++)\
    \ {\n        const int n = int(random() % 13);\n        const int m = int(random()\
    \ % 13);\n        std::string first(n, 'a');\n        std::string second(m, 'a');\n\
    \        for (char& value : first) value = char('a' + random() % 4);\n       \
    \ for (char& value : second) value = char('a' + random() % 4);\n\n        m1une::string::PrefixSubstringLcs\
    \ solver(first, second);\n        const auto dp = m1une::string::longest_common_subsequence_dp(first,\
    \ second);\n        const int query_count = 100;\n        solver.reserve(query_count);\n\
    \        std::vector<int> expected;\n        expected.reserve(query_count);\n\
    \        for (int query = 0; query < query_count; query++) {\n            const\
    \ int prefix = int(random() % (n + 1));\n            int left = int(random() %\
    \ (m + 1));\n            int right = int(random() % (m + 1));\n            if\
    \ (left > right) std::swap(left, right);\n            assert(solver.add_query(prefix,\
    \ left, right) == query);\n            expected.push_back(\n                naive_lcs(first,\
    \ prefix, second, left, right)\n            );\n        }\n        for (int i\
    \ = 0; i <= n; i++) {\n            for (int j = 0; j <= m; j++) {\n          \
    \      solver.add_query(i, 0, j);\n                expected.push_back(dp[i][j]);\n\
    \            }\n        }\n        assert(solver.calculate() == expected);\n \
    \   }\n}\n\n}  // namespace\n\nint main() {\n    test_fixed();\n    test_sparse_queries();\n\
    \    test_randomized();\n\n    m1une::utilities::FastInput fast_input;\n    m1une::utilities::FastOutput\
    \ fast_output;\n    int query_count;\n    fast_input >> query_count;\n    std::string\
    \ first, second;\n    fast_input >> first >> second;\n\n    m1une::string::PrefixSubstringLcs\
    \ solver(\n        std::move(first),\n        std::move(second)\n    );\n    solver.reserve(query_count);\n\
    \    while (query_count--) {\n        int prefix, left, right;\n        fast_input\
    \ >> prefix >> left >> right;\n        solver.add_query(prefix, left, right);\n\
    \    }\n    for (int answer : solver.calculate()) fast_output << answer << '\\\
    n';\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/prefix_substring_lcs\"\n\
    \n#include \"../../string/prefix_substring_lcs.hpp\"\n#include \"../../string/longest_common_subsequence.hpp\"\
    \n\n#include <algorithm>\n#include <cassert>\n#include <cstdint>\n#include <string>\n\
    #include <vector>\n\n#include \"../../utilities/fast_io.hpp\"\n\nnamespace {\n\
    \ntemplate <class FirstSequence, class SecondSequence>\nint naive_lcs(\n    const\
    \ FirstSequence& first,\n    int first_prefix,\n    const SecondSequence& second,\n\
    \    int second_left,\n    int second_right\n) {\n    std::vector<int> dp(second_right\
    \ - second_left + 1, 0);\n    for (int i = 0; i < first_prefix; i++) {\n     \
    \   int diagonal = 0;\n        for (int j = second_left; j < second_right; j++)\
    \ {\n            const int up = dp[j - second_left + 1];\n            if (first[i]\
    \ == second[j]) {\n                dp[j - second_left + 1] = diagonal + 1;\n \
    \           } else {\n                dp[j - second_left + 1] = std::max(\n  \
    \                  dp[j - second_left + 1],\n                    dp[j - second_left]\n\
    \                );\n            }\n            diagonal = up;\n        }\n  \
    \  }\n    return dp.back();\n}\n\nvoid test_fixed() {\n    std::string first =\
    \ \"abac\";\n    std::string second = \"cababa\";\n    m1une::string::PrefixSubstringLcs\
    \ solver(first, second);\n    assert(solver.first_size() == 4);\n    assert(solver.second_size()\
    \ == 6);\n    assert(solver.empty());\n    solver.reserve(8);\n\n    assert(solver.add_query(0,\
    \ 0, 6) == 0);\n    assert(solver.add_query(4, 3, 3) == 1);\n    assert(solver.add_query(3,\
    \ 1, 5) == 2);\n    assert(solver.add_query(4, 0, 3) == 3);\n    assert(solver.query_count()\
    \ == 4);\n    std::vector<int> expected;\n    expected.push_back(0);\n    expected.push_back(0);\n\
    \    expected.push_back(3);\n    expected.push_back(2);\n    assert(solver.calculate()\
    \ == expected);\n    assert(solver.calculate() == expected);\n\n    solver.clear();\n\
    \    assert(solver.empty());\n    assert(solver.first_size() == 4);\n    assert(solver.calculate().empty());\n\
    \n    std::string empty_first;\n    std::string empty_second;\n    m1une::string::PrefixSubstringLcs\
    \ empty_solver(\n        empty_first,\n        empty_second\n    );\n    empty_solver.add_query(0,\
    \ 0, 0);\n    assert(empty_solver.calculate()[0] == 0);\n\n    std::vector<int>\
    \ first_values;\n    first_values.push_back(1);\n    first_values.push_back(3);\n\
    \    first_values.push_back(2);\n    std::vector<int> second_values;\n    second_values.push_back(3);\n\
    \    second_values.push_back(1);\n    second_values.push_back(2);\n    second_values.push_back(3);\n\
    \    m1une::string::PrefixSubstringLcs vector_solver(\n        first_values,\n\
    \        second_values\n    );\n    vector_solver.add_query(3, 0, 4);\n    vector_solver.add_query(2,\
    \ 2, 4);\n    expected.clear();\n    expected.push_back(2);\n    expected.push_back(1);\n\
    \    assert(vector_solver.calculate() == expected);\n}\n\nvoid test_sparse_queries()\
    \ {\n    struct Symbol {\n        int* comparisons;\n        bool operator==(const\
    \ Symbol&) const {\n            ++*comparisons;\n            return true;\n  \
    \      }\n    };\n    int comparisons = 0;\n    std::vector<Symbol> text(10000,\
    \ Symbol{&comparisons});\n    m1une::string::PrefixSubstringLcs solver(text, text);\n\
    \    solver.add_query(0, 0, 10000);\n    solver.add_query(10000, 0, 0);\n    assert(solver.calculate()\
    \ == std::vector<int>({0, 0}));\n    assert(comparisons == 0);\n    solver.add_query(100,\
    \ 9500, 9600);\n    solver.add_query(55, 9540, 9560);\n    assert(solver.calculate()\
    \ == std::vector<int>({0, 0, 100, 20}));\n    assert(comparisons == 10000);\n\
    }\n\nvoid test_randomized() {\n    std::uint64_t state = 20260716;\n    auto random\
    \ = [&state]() {\n        state ^= state << 7;\n        state ^= state >> 9;\n\
    \        return state;\n    };\n\n    for (int trial = 0; trial < 1000; trial++)\
    \ {\n        const int n = int(random() % 13);\n        const int m = int(random()\
    \ % 13);\n        std::string first(n, 'a');\n        std::string second(m, 'a');\n\
    \        for (char& value : first) value = char('a' + random() % 4);\n       \
    \ for (char& value : second) value = char('a' + random() % 4);\n\n        m1une::string::PrefixSubstringLcs\
    \ solver(first, second);\n        const auto dp = m1une::string::longest_common_subsequence_dp(first,\
    \ second);\n        const int query_count = 100;\n        solver.reserve(query_count);\n\
    \        std::vector<int> expected;\n        expected.reserve(query_count);\n\
    \        for (int query = 0; query < query_count; query++) {\n            const\
    \ int prefix = int(random() % (n + 1));\n            int left = int(random() %\
    \ (m + 1));\n            int right = int(random() % (m + 1));\n            if\
    \ (left > right) std::swap(left, right);\n            assert(solver.add_query(prefix,\
    \ left, right) == query);\n            expected.push_back(\n                naive_lcs(first,\
    \ prefix, second, left, right)\n            );\n        }\n        for (int i\
    \ = 0; i <= n; i++) {\n            for (int j = 0; j <= m; j++) {\n          \
    \      solver.add_query(i, 0, j);\n                expected.push_back(dp[i][j]);\n\
    \            }\n        }\n        assert(solver.calculate() == expected);\n \
    \   }\n}\n\n}  // namespace\n\nint main() {\n    test_fixed();\n    test_sparse_queries();\n\
    \    test_randomized();\n\n    m1une::utilities::FastInput fast_input;\n    m1une::utilities::FastOutput\
    \ fast_output;\n    int query_count;\n    fast_input >> query_count;\n    std::string\
    \ first, second;\n    fast_input >> first >> second;\n\n    m1une::string::PrefixSubstringLcs\
    \ solver(\n        std::move(first),\n        std::move(second)\n    );\n    solver.reserve(query_count);\n\
    \    while (query_count--) {\n        int prefix, left, right;\n        fast_input\
    \ >> prefix >> left >> right;\n        solver.add_query(prefix, left, right);\n\
    \    }\n    for (int answer : solver.calculate()) fast_output << answer << '\\\
    n';\n}\n"
  dependsOn:
  - string/prefix_substring_lcs.hpp
  - string/longest_common_subsequence.hpp
  - algo/sequence/occurrence_index.hpp
  - string/detail/hirschberg.hpp
  - string/detail/symbols.hpp
  - utilities/fast_io.hpp
  isVerificationFile: true
  path: verify/string/prefix_substring_lcs.test.cpp
  requiredBy: []
  timestamp: '2026-12-24 16:05:29+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/string/prefix_substring_lcs.test.cpp
layout: document
redirect_from:
- /verify/verify/string/prefix_substring_lcs.test.cpp
- /verify/verify/string/prefix_substring_lcs.test.cpp.html
title: verify/string/prefix_substring_lcs.test.cpp
---
