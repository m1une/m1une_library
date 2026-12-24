---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: ds/range_query/linear_rmq.hpp
    title: Linear RMQ
  - icon: ':heavy_check_mark:'
    path: string/detail/symbols.hpp
    title: string/detail/symbols.hpp
  - icon: ':heavy_check_mark:'
    path: string/longest_common_extension.hpp
    title: Longest Common Extension
  - icon: ':heavy_check_mark:'
    path: string/suffix_array.hpp
    title: Suffix Array and LCP Array
  _extendedRequiredBy:
  - icon: ':heavy_check_mark:'
    path: string/all.hpp
    title: String Algorithms Bundle
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/string/runs.test.cpp
    title: verify/string/runs.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/string/string_algorithms.test.cpp
    title: verify/string/string_algorithms.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 1 \"string/runs.hpp\"\n\n\n\n#include <algorithm>\n#include\
    \ <set>\n#include <string>\n#include <type_traits>\n#include <utility>\n#include\
    \ <vector>\n\n#line 1 \"string/detail/symbols.hpp\"\n\n\n\n#include <cstddef>\n\
    #line 6 \"string/detail/symbols.hpp\"\n#include <string_view>\n#line 8 \"string/detail/symbols.hpp\"\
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
    \n}  // namespace m1une::string::detail\n\n\n#line 1 \"string/longest_common_extension.hpp\"\
    \n\n\n\n#line 5 \"string/longest_common_extension.hpp\"\n#include <cassert>\n\
    #line 10 \"string/longest_common_extension.hpp\"\n\n#line 1 \"ds/range_query/linear_rmq.hpp\"\
    \n\n\n\n#include <bit>\n#line 6 \"ds/range_query/linear_rmq.hpp\"\n#include <limits>\n\
    #line 9 \"ds/range_query/linear_rmq.hpp\"\n\nnamespace m1une::ds {\n\ntemplate\
    \ <class T>\nclass LinearRMQ {\n    std::vector<T> _values;\n    std::vector<unsigned>\
    \ _mask;\n    std::vector<std::vector<int>> _table;\n    int _width = 1;\n\n \
    \   // Candidates are passed in interval order. Keep the first on ties.\n    int\
    \ better(int a, int b) const {\n        return _values[b] < _values[a] ? b : a;\n\
    \    }\n\n    // The stack at r contains exactly the suffix minima of its block\
    \ up to r.\n    int within(int base, int l, int r) const {\n        return base\
    \ + std::countr_zero(_mask[r] & (~0u << (l - base)));\n    }\n\n   public:\n \
    \   LinearRMQ() = default;\n\n    explicit LinearRMQ(std::vector<T> values) :\
    \ _values(std::move(values)) {\n        assert(_values.size() <= std::numeric_limits<int>::max());\n\
    \        if (empty()) return;\n        const int n = size();\n        _width =\
    \ std::bit_width(unsigned(n));\n        _mask.resize(n);\n        const int blocks\
    \ = (n - 1) / _width + 1;\n        const int levels = std::bit_width(unsigned(blocks));\n\
    \        _table.reserve(levels);\n        auto& minima = _table.emplace_back();\n\
    \        minima.reserve(blocks);\n        for (int base = 0; base < n; ) {\n \
    \           unsigned stack = 0;\n            int i = base;\n            for (;\
    \ i < n && i - base < _width; ++i) {\n                while (stack) {\n      \
    \              const int top = int(std::bit_width(stack)) - 1;\n             \
    \       if (!(_values[i] < _values[base + top])) break;\n                    stack\
    \ ^= 1u << top;\n                }\n                stack |= 1u << (i - base);\n\
    \                _mask[i] = stack;\n            }\n            minima.push_back(base\
    \ + std::countr_zero(stack));\n            base = i;\n        }\n        // A\
    \ sparse table over O(n / log n) block minima takes O(n) words.\n        for (int\
    \ k = 1; k < levels; ++k) {\n            const int half = 1 << (k - 1);\n    \
    \        const int count = blocks - (1 << k) + 1;\n            const auto& prev\
    \ = _table[k - 1];\n            auto& row = _table.emplace_back();\n         \
    \   row.reserve(count);\n            for (int i = 0; i < count; ++i) {\n     \
    \           row.push_back(better(prev[i], prev[i + half]));\n            }\n \
    \       }\n    }\n\n    int size() const { return int(_values.size()); }\n   \
    \ bool empty() const { return _values.empty(); }\n\n    const std::vector<T>&\
    \ values() const { return _values; }\n\n    int argmin(int l, int r) const {\n\
    \        assert(0 <= l && l < r && r <= size());\n        const int a = l / _width,\
    \ b = (r - 1) / _width;\n        if (a == b) return within(a * _width, l, r -\
    \ 1);\n        int best = within(a * _width, l, (a + 1) * _width - 1);\n     \
    \   if (a + 1 < b) {\n            const int k = int(std::bit_width(unsigned(b\
    \ - a - 1))) - 1;\n            const auto& row = _table[k];\n            best\
    \ = better(best, better(row[a + 1], row[b - (1 << k)]));\n        }\n        return\
    \ better(best, within(b * _width, b * _width, r - 1));\n    }\n\n    T prod(int\
    \ l, int r) const { return _values[argmin(l, r)]; }\n};\n\n}  // namespace m1une::ds\n\
    \n\n#line 1 \"string/suffix_array.hpp\"\n\n\n\n#line 7 \"string/suffix_array.hpp\"\
    \n#include <numeric>\n#line 13 \"string/suffix_array.hpp\"\n\n#line 15 \"string/suffix_array.hpp\"\
    \n\nnamespace m1une {\nnamespace string {\nnamespace detail {\n\n// Input ends\
    \ in a unique 0. All other symbols lie in [1, alphabet).\ninline std::vector<int>\
    \ induced_suffix_array(const std::vector<int>& s, int alphabet) {\n    assert(s.size()\
    \ <= std::numeric_limits<int>::max());\n    const int n = int(s.size());\n   \
    \ std::vector<int> sa(n);\n    if (n <= 40) {\n        std::iota(sa.begin(), sa.end(),\
    \ 0);\n        if (n <= 10) {\n            std::sort(sa.begin(), sa.end(), [&](int\
    \ a, int b) {\n                if (a == b) return false;\n                while\
    \ (s[a] == s[b]) ++a, ++b;\n                return s[a] < s[b];\n            });\n\
    \            return sa;\n        }\n        std::vector<int> rank = s, next(n);\n\
    \        for (int width = 1; width < n; width *= 2) {\n            auto key =\
    \ [&](int i) {\n                return std::pair(rank[i], i + width < n ? rank[i\
    \ + width] : -1);\n            };\n            std::sort(sa.begin(), sa.end(),\
    \ [&](int a, int b) { return key(a) < key(b); });\n            next[sa[0]] = 0;\n\
    \            for (int i = 1; i < n; ++i) {\n                next[sa[i]] = next[sa[i\
    \ - 1]] + (key(sa[i]) != key(sa[i - 1]));\n            }\n            rank.swap(next);\n\
    \            if (rank[sa.back()] == n - 1) break;\n        }\n        return sa;\n\
    \    }\n\n    std::vector<unsigned char> small(n);\n    small.back() = 1;\n  \
    \  for (int i = n - 2; i >= 0; --i) {\n        small[i] = s[i] == s[i + 1] ? small[i\
    \ + 1] : s[i] < s[i + 1];\n    }\n    auto is_lms = [&](int i) { return i > 0\
    \ && small[i] && !small[i - 1]; };\n    std::vector<int> lms;\n    lms.reserve(n\
    \ / 2);\n    for (int i = 1; i < n; ++i) {\n        if (is_lms(i)) lms.push_back(i);\n\
    \    }\n    std::vector<int> end(alphabet), cursor(alphabet);\n    for (int c\
    \ : s) ++end[c];\n    std::partial_sum(end.begin(), end.end(), end.begin());\n\
    \    auto induce = [&](const std::vector<int>& seeds) {\n        std::fill(sa.begin(),\
    \ sa.end(), -1);\n        cursor = end;\n        for (auto it = seeds.rbegin();\
    \ it != seeds.rend(); ++it) {\n            sa[--cursor[s[*it]]] = *it;\n     \
    \   }\n        // Induce L predecessors at bucket heads and S predecessors at\
    \ tails.\n        cursor[0] = 0;\n        std::copy(end.begin(), end.end() - 1,\
    \ cursor.begin() + 1);\n        for (int i = 0; i < n; ++i) {\n            int\
    \ j = sa[i] - 1;\n            if (j >= 0 && !small[j]) sa[cursor[s[j]]++] = j;\n\
    \        }\n        cursor = end;\n        for (int i = n - 1; i >= 0; --i) {\n\
    \            int j = sa[i] - 1;\n            if (j >= 0 && small[j]) sa[--cursor[s[j]]]\
    \ = j;\n        }\n    };\n    induce(lms);\n\n    // Each LMS substring includes\
    \ the next LMS position. Adjacent comparisons\n    // scan each substring at most\
    \ twice. LMS positions are never adjacent.\n    const int m = int(lms.size());\n\
    \    std::vector<int> sorted;\n    sorted.reserve(m);\n    for (int i : sa) {\n\
    \        if (is_lms(i)) sorted.push_back(i);\n    }\n    auto equal = [&](int\
    \ a, int b) {\n        for (int k = 0; ; ++k) {\n            if (s[a + k] != s[b\
    \ + k] || small[a + k] != small[b + k]) return false;\n            if (k && (is_lms(a\
    \ + k) || is_lms(b + k))) return is_lms(a + k) && is_lms(b + k);\n        }\n\
    \    };\n    std::vector<int> name(n / 2);\n    int classes = 1;\n    for (int\
    \ i = 0; i < m; ++i) {\n        if (i && !equal(sorted[i - 1], sorted[i])) ++classes;\n\
    \        name[(sorted[i] - 1) / 2] = classes - 1;\n    }\n    if (classes < m)\
    \ {\n        std::vector<int> reduced(m);\n        for (int i = 0; i < m; ++i)\
    \ reduced[i] = name[(lms[i] - 1) / 2];\n        auto order = induced_suffix_array(reduced,\
    \ classes);\n        for (int i = 0; i < m; ++i) sorted[i] = lms[order[i]];\n\
    \    }\n    induce(sorted);\n    return sa;\n}\n\ninline std::vector<int> suffixes_without_sentinel(const\
    \ std::vector<int>& keys, int alphabet) {\n    auto sa = induced_suffix_array(keys,\
    \ alphabet);\n    sa.erase(sa.begin());\n    return sa;\n}\n\n}  // namespace\
    \ detail\n\n// Dense integer alphabet [0, upper], with no coordinate compression.\n\
    inline std::vector<int> suffix_array(const std::vector<int>& sequence, int upper)\
    \ {\n    assert(0 <= upper && upper <= std::numeric_limits<int>::max() - 2);\n\
    \    std::vector<int> keys(sequence.size() + 1);\n    for (std::size_t i = 0;\
    \ i < sequence.size(); ++i) {\n        assert(0 <= sequence[i] && sequence[i]\
    \ <= upper);\n        keys[i] = sequence[i] + 1;\n    }\n    return detail::suffixes_without_sentinel(keys,\
    \ upper + 2);\n}\n\ntemplate <class Sequence>\nstd::vector<int> suffix_array(const\
    \ Sequence& sequence) {\n    using Value = std::remove_cvref_t<decltype(sequence[0])>;\n\
    \    std::vector<Value> sorted(sequence.begin(), sequence.end());\n    std::sort(sorted.begin(),\
    \ sorted.end());\n    sorted.erase(std::unique(sorted.begin(), sorted.end()),\
    \ sorted.end());\n    std::vector<int> keys(sequence.size() + 1);\n    for (std::size_t\
    \ i = 0; i < sequence.size(); ++i) {\n        auto it = std::lower_bound(sorted.begin(),\
    \ sorted.end(), sequence[i]);\n        keys[i] = int(it - sorted.begin()) + 1;\n\
    \    }\n    return detail::suffixes_without_sentinel(keys, int(sorted.size())\
    \ + 1);\n}\n\ninline std::vector<int> suffix_array(std::string_view text) {\n\
    \    std::vector<int> keys(text.size() + 1);\n    for (std::size_t i = 0; i <\
    \ text.size(); ++i) keys[i] = static_cast<unsigned char>(text[i]) + 1;\n    return\
    \ detail::suffixes_without_sentinel(keys, 257);\n}\n\ninline std::vector<int>\
    \ suffix_array(const std::string& text) {\n    return suffix_array(std::string_view(text));\n\
    }\n\ntemplate <std::size_t N>\nstd::vector<int> suffix_array(const char (&text)[N])\
    \ {\n    return suffix_array(detail::symbols(text));\n}\n\ntemplate <class Sequence>\n\
    std::vector<int> lcp_array(const Sequence& sequence, const std::vector<int>& suffixes)\
    \ {\n    int n = int(detail::symbols(sequence).size());\n    assert(int(suffixes.size())\
    \ == n);\n    if (n == 0) return {};\n\n    std::vector<int> rank(n);\n    for\
    \ (int i = 0; i < n; i++) {\n        assert(0 <= suffixes[i] && suffixes[i] <\
    \ n);\n        rank[suffixes[i]] = i;\n    }\n\n    std::vector<int> lcp(n - 1);\n\
    \    int common = 0;\n    for (int i = 0; i < n; i++) {\n        int position\
    \ = rank[i];\n        if (position == n - 1) {\n            common = 0;\n    \
    \        continue;\n        }\n        int j = suffixes[position + 1];\n     \
    \   while (\n            i + common < n &&\n            j + common < n &&\n  \
    \          sequence[i + common] == sequence[j + common]\n        ) {\n       \
    \     common++;\n        }\n        lcp[position] = common;\n        if (common\
    \ > 0) common--;\n    }\n    return lcp;\n}\n\n}  // namespace string\n}  // namespace\
    \ m1une\n\n\n#line 13 \"string/longest_common_extension.hpp\"\n\nnamespace m1une\
    \ {\nnamespace string {\n\ntemplate <class Sequence = std::string>\nstruct LongestCommonExtension\
    \ {\n   private:\n    Sequence _sequence;\n    std::vector<int> _suffix_array;\n\
    \    std::vector<int> _rank;\n    m1une::ds::LinearRMQ<int> _lcp;\n\n    void\
    \ build() {\n        int n = int(_sequence.size());\n        _suffix_array = m1une::string::suffix_array(_sequence);\n\
    \        _rank.assign(n, 0);\n        for (int i = 0; i < n; i++) {\n        \
    \    _rank[_suffix_array[i]] = i;\n        }\n\n        _lcp = m1une::ds::LinearRMQ<int>(m1une::string::lcp_array(_sequence,\
    \ _suffix_array));\n    }\n\n   public:\n    LongestCommonExtension() = default;\n\
    \n    explicit LongestCommonExtension(const Sequence& sequence) : _sequence(sequence)\
    \ {\n        build();\n    }\n\n    explicit LongestCommonExtension(Sequence&&\
    \ sequence) : _sequence(std::move(sequence)) {\n        build();\n    }\n\n  \
    \  int size() const {\n        return int(_sequence.size());\n    }\n\n    bool\
    \ empty() const {\n        return _sequence.empty();\n    }\n\n    const Sequence&\
    \ sequence() const {\n        return _sequence;\n    }\n\n    const std::vector<int>&\
    \ suffix_array() const {\n        return _suffix_array;\n    }\n\n    const std::vector<int>&\
    \ rank() const {\n        return _rank;\n    }\n\n    const std::vector<int>&\
    \ lcp_array() const {\n        return _lcp.values();\n    }\n\n    int longest_common_extension(int\
    \ i, int j) const {\n        int n = size();\n        assert(0 <= i && i <= n);\n\
    \        assert(0 <= j && j <= n);\n        if (i == j) return n - i;\n      \
    \  if (i == n || j == n) return 0;\n\n        int left = _rank[i];\n        int\
    \ right = _rank[j];\n        if (left > right) std::swap(left, right);\n     \
    \   return _lcp.prod(left, right);\n    }\n\n    int longest_common_extension(int\
    \ i, int j, int limit) const {\n        assert(0 <= limit);\n        return std::min(longest_common_extension(i,\
    \ j), limit);\n    }\n\n    int lcp(int i, int j) const {\n        return longest_common_extension(i,\
    \ j);\n    }\n\n    int operator()(int i, int j) const {\n        return longest_common_extension(i,\
    \ j);\n    }\n\n    // Suffix-array ranks whose suffix starts with pattern. Reuse\
    \ the best\n    // match so that at most |pattern| successful symbol comparisons\
    \ are made.\n    template <class Pattern>\n    std::pair<int, int> equal_range(const\
    \ Pattern& pattern) const {\n        const auto& key = detail::symbols(pattern);\n\
    \        const int m = int(key.size()), n = size();\n        if (m == 0) return\
    \ {0, n};\n        // Both equality and insertion order use the suffix array's\
    \ alphabet.\n        // Keep wider numeric patterns intact, including out-of-range\
    \ keys.\n        auto symbol = [](const auto& s, int i) -> decltype(auto) {\n\
    \            using T = std::remove_cvref_t<decltype(s[i])>;\n            if constexpr\
    \ (detail::is_byte_string<Sequence> && std::is_same_v<T, char>) {\n          \
    \      return static_cast<unsigned char>(s[i]);\n            } else {\n      \
    \          return s[i];\n            }\n        };\n        int l = 0, r = n,\
    \ best = -1, matched = 0;\n        while (l < r) {\n            const int mid\
    \ = l + (r - l) / 2;\n            const int pos = _suffix_array[mid];\n      \
    \      if (matched && lcp(pos, _suffix_array[best]) < matched) {\n           \
    \     // The suffixes differ before the best match ends. Hence the\n         \
    \       // order of these suffixes also orders mid relative to key.\n        \
    \        if (mid < best) l = mid + 1;\n                else r = mid;\n       \
    \         continue;\n            }\n            while (matched < m && matched\
    \ < n - pos &&\n                   symbol(_sequence, pos + matched) == symbol(key,\
    \ matched)) {\n                ++matched;\n            }\n            best = mid;\n\
    \            if (matched == m) {\n                // Expand to the whole LCP interval\
    \ without reading key again.\n                int hi = mid;\n                while\
    \ (l < hi) {\n                    const int k = l + (hi - l) / 2;\n          \
    \          if (lcp(pos, _suffix_array[k]) >= m) hi = k;\n                    else\
    \ l = k + 1;\n                }\n                int lo = mid + 1;\n         \
    \       while (lo < r) {\n                    const int k = lo + (r - lo) / 2;\n\
    \                    if (lcp(pos, _suffix_array[k]) >= m) lo = k + 1;\n      \
    \              else r = k;\n                }\n                return {l, r};\n\
    \            }\n            if (matched == n - pos || symbol(_sequence, pos +\
    \ matched) < symbol(key, matched)) l = mid + 1;\n            else r = mid;\n \
    \       }\n        return {l, l};\n    }\n\n    template <class Pattern>\n   \
    \ int count_occurrences(const Pattern& pattern) const {\n        if (detail::symbols(pattern).size()\
    \ == 0) return size() + 1;\n        auto [l, r] = equal_range(pattern);\n    \
    \    return r - l;\n    }\n\n    int compare_suffix(int i, int j) const {\n  \
    \      int n = size();\n        assert(0 <= i && i <= n);\n        assert(0 <=\
    \ j && j <= n);\n        if (i == j) return 0;\n        if (i == n) return -1;\n\
    \        if (j == n) return 1;\n        return _rank[i] < _rank[j] ? -1 : 1;\n\
    \    }\n\n    int compare(int l1, int r1, int l2, int r2) const {\n        int\
    \ n = size();\n        assert(0 <= l1 && l1 <= r1 && r1 <= n);\n        assert(0\
    \ <= l2 && l2 <= r2 && r2 <= n);\n        int len1 = r1 - l1;\n        int len2\
    \ = r2 - l2;\n        int common = longest_common_extension(l1, l2, std::min(len1,\
    \ len2));\n        if (common == len1 && common == len2) return 0;\n        if\
    \ (common == len1) return -1;\n        if (common == len2) return 1;\n       \
    \ // A mismatch inside both ranges has the same order as the full suffixes.\n\
    \        return _rank[l1] < _rank[l2] ? -1 : 1;\n    }\n};\n\n}  // namespace\
    \ string\n}  // namespace m1une\n\n\n#line 13 \"string/runs.hpp\"\n\nnamespace\
    \ m1une {\nnamespace string {\n\nstruct Run {\n    int period;\n    int left;\n\
    \    int right;\n\n    bool operator==(const Run&) const = default;\n};\n\nnamespace\
    \ internal {\n\ninline std::vector<Run> byte_runs(const std::string& s) {\n  \
    \  int n = int(s.size());\n    if (n < 2) return {};\n    LongestCommonExtension\
    \ forward(s), backward(std::string(s.rbegin(), s.rend()));\n    std::vector<Run>\
    \ runs;\n    std::vector<int> stack;\n    for (int pass = 0; pass < 2; ++pass)\
    \ {\n        // Reverse the alphabet, keeping the empty suffix smallest.\n   \
    \     std::vector<int> inverse;\n        if (pass) {\n            std::string\
    \ reversed = s;\n            for (char& c : reversed) c = char(255 - static_cast<unsigned\
    \ char>(c));\n            auto sa = suffix_array(reversed);\n            inverse.resize(n);\n\
    \            for (int i = 0; i < n; ++i) inverse[sa[i]] = i;\n        }\n    \
    \    const auto& rank = pass ? inverse : forward.rank();\n        stack.clear();\n\
    \        for (int i = n - 1; i >= 0; --i) {\n            // The next smaller suffix\
    \ bounds the longest Lyndon word at i.\n            while (!stack.empty() && rank[stack.back()]\
    \ > rank[i]) stack.pop_back();\n            int j = stack.empty() ? n : stack.back();\n\
    \            stack.push_back(i);\n            int period = j - i;\n          \
    \  int left = backward.longest_common_extension(n - i, n - j);\n            if\
    \ (left >= period) continue;  // Already covered one period earlier.\n       \
    \     int right = forward.longest_common_extension(i, j);\n            if (left\
    \ + right >= period) runs.push_back({period, i - left, j + right});\n        }\n\
    \    }\n    // Stable radix sort preserves the public (period, left, right) order.\n\
    \    std::vector<Run> tmp(runs.size());\n    std::vector<int> count(n + 2);\n\
    \    for (auto key : {&Run::right, &Run::left, &Run::period}) {\n        std::fill(count.begin(),\
    \ count.end(), 0);\n        for (const auto& run : runs) ++count[run.*key + 1];\n\
    \        for (int i = 1; i <= n; ++i) count[i] += count[i - 1];\n        for (const\
    \ auto& run : runs) tmp[count[run.*key]++] = run;\n        tmp.swap(runs);\n \
    \   }\n    runs.erase(std::unique(runs.begin(), runs.end()), runs.end());\n  \
    \  return runs;\n}\n\ntemplate <class Sequence>\nclass RunEnumerator {\n   private:\n\
    \    const Sequence& _sequence;\n    int _size;\n    std::vector<std::vector<std::pair<int,\
    \ int>>> _candidates;\n\n    template <class Access>\n    static std::vector<int>\
    \ z_algorithm(int length, Access access) {\n        std::vector<int> z(length\
    \ + 1, 0);\n        if (length == 0) return z;\n        z[0] = length;\n     \
    \   int left = 0;\n        int right = 0;\n        for (int i = 1; i < length;\
    \ i++) {\n            if (i < right) z[i] = std::min(right - i, z[i - left]);\n\
    \            while (\n                i + z[i] < length &&\n                access(z[i])\
    \ == access(i + z[i])\n            ) {\n                z[i]++;\n            }\n\
    \            if (right < i + z[i]) {\n                left = i;\n            \
    \    right = i + z[i];\n            }\n        }\n        return z;\n    }\n\n\
    \    decltype(auto) element(int index, bool reversed) const {\n        int original_index\
    \ = reversed ? _size - 1 - index : index;\n        return _sequence[original_index];\n\
    \    }\n\n    void add_candidate(int period, int left, int right, bool reversed)\
    \ {\n        if (reversed) {\n            left = _size - left;\n            right\
    \ = _size - right;\n            std::swap(left, right);\n        }\n        _candidates[period].emplace_back(left,\
    \ right);\n    }\n\n    void collect(int range_left, int range_right, int phase,\
    \ bool reversed) {\n        if (range_right - range_left <= 1) return;\n     \
    \   int middle = (range_left + range_right + phase) / 2;\n        collect(range_left,\
    \ middle, phase, reversed);\n        collect(middle, range_right, phase, reversed);\n\
    \n        int left_length = middle - range_left;\n        int right_length = range_right\
    \ - middle;\n        std::vector<int> left_z = z_algorithm(left_length, [&](int\
    \ index) -> decltype(auto) {\n            return element(middle - 1 - index, reversed);\n\
    \        });\n\n        int combined_length = right_length + range_right - range_left;\n\
    \        std::vector<int> right_z = z_algorithm(combined_length, [&](int index)\
    \ -> decltype(auto) {\n            if (index < right_length) return element(middle\
    \ + index, reversed);\n            return element(range_left + index - right_length,\
    \ reversed);\n        });\n\n        for (int start = middle - 1; start >= range_left;\
    \ start--) {\n            int period = middle - start;\n            int extend_left\
    \ = std::min(start - range_left, left_z[period]);\n            int extend_right\
    \ = std::min(\n                range_right - middle,\n                right_z[range_right\
    \ - range_left - period]\n            );\n            int left = start - extend_left;\n\
    \            int right = middle + extend_right;\n            if (right - left\
    \ >= 2 * period) {\n                add_candidate(period, left, right, reversed);\n\
    \            }\n        }\n    }\n\n   public:\n    explicit RunEnumerator(const\
    \ Sequence& sequence)\n        : _sequence(sequence),\n          _size(int(sequence.size())),\n\
    \          _candidates(_size / 2 + 1) {}\n\n    std::vector<Run> enumerate() {\n\
    \        collect(0, _size, 0, true);\n        collect(0, _size, 1, false);\n\n\
    \        std::set<std::pair<int, int>> used_intervals;\n        std::vector<Run>\
    \ result;\n        for (int period = 1; period <= _size / 2; period++) {\n   \
    \         std::vector<std::pair<int, int>>& candidates = _candidates[period];\n\
    \            std::sort(\n                candidates.begin(),\n               \
    \ candidates.end(),\n                [](const auto& first, const auto& second)\
    \ {\n                    if (first.first != second.first) {\n                \
    \        return first.first < second.first;\n                    }\n         \
    \           return first.second > second.second;\n                }\n        \
    \    );\n\n            int farthest_right = -1;\n            for (const auto&\
    \ interval : candidates) {\n                if (interval.second <= farthest_right)\
    \ continue;\n                farthest_right = interval.second;\n             \
    \   if (!used_intervals.insert(interval).second) continue;\n                result.push_back(Run{period,\
    \ interval.first, interval.second});\n            }\n        }\n        return\
    \ result;\n    }\n};\n\n}  // namespace internal\n\n// Returns all runs as (minimum\
    \ period, maximal half-open interval),\n// sorted lexicographically by (period,\
    \ left, right).\ntemplate <class Sequence>\nstd::vector<Run> enumerate_runs(const\
    \ Sequence& sequence) {\n    const auto& s = detail::symbols(sequence);\n    using\
    \ T = std::remove_cvref_t<decltype(s[0])>;\n    if constexpr (std::is_integral_v<T>\
    \ && sizeof(T) == 1) {\n        if constexpr (std::is_same_v<std::remove_cvref_t<decltype(s)>,\
    \ std::string>) {\n            return internal::byte_runs(s);\n        } else\
    \ {\n            std::string bytes(s.size(), '\\0');\n            for (int i =\
    \ 0; i < int(s.size()); ++i) bytes[i] = char(s[i]);\n            return internal::byte_runs(bytes);\n\
    \        }\n    } else {\n        return internal::RunEnumerator(s).enumerate();\n\
    \    }\n}\n\n}  // namespace string\n}  // namespace m1une\n\n\n"
  code: "#ifndef M1UNE_STRING_RUNS_HPP\n#define M1UNE_STRING_RUNS_HPP 1\n\n#include\
    \ <algorithm>\n#include <set>\n#include <string>\n#include <type_traits>\n#include\
    \ <utility>\n#include <vector>\n\n#include \"detail/symbols.hpp\"\n#include \"\
    longest_common_extension.hpp\"\n\nnamespace m1une {\nnamespace string {\n\nstruct\
    \ Run {\n    int period;\n    int left;\n    int right;\n\n    bool operator==(const\
    \ Run&) const = default;\n};\n\nnamespace internal {\n\ninline std::vector<Run>\
    \ byte_runs(const std::string& s) {\n    int n = int(s.size());\n    if (n < 2)\
    \ return {};\n    LongestCommonExtension forward(s), backward(std::string(s.rbegin(),\
    \ s.rend()));\n    std::vector<Run> runs;\n    std::vector<int> stack;\n    for\
    \ (int pass = 0; pass < 2; ++pass) {\n        // Reverse the alphabet, keeping\
    \ the empty suffix smallest.\n        std::vector<int> inverse;\n        if (pass)\
    \ {\n            std::string reversed = s;\n            for (char& c : reversed)\
    \ c = char(255 - static_cast<unsigned char>(c));\n            auto sa = suffix_array(reversed);\n\
    \            inverse.resize(n);\n            for (int i = 0; i < n; ++i) inverse[sa[i]]\
    \ = i;\n        }\n        const auto& rank = pass ? inverse : forward.rank();\n\
    \        stack.clear();\n        for (int i = n - 1; i >= 0; --i) {\n        \
    \    // The next smaller suffix bounds the longest Lyndon word at i.\n       \
    \     while (!stack.empty() && rank[stack.back()] > rank[i]) stack.pop_back();\n\
    \            int j = stack.empty() ? n : stack.back();\n            stack.push_back(i);\n\
    \            int period = j - i;\n            int left = backward.longest_common_extension(n\
    \ - i, n - j);\n            if (left >= period) continue;  // Already covered\
    \ one period earlier.\n            int right = forward.longest_common_extension(i,\
    \ j);\n            if (left + right >= period) runs.push_back({period, i - left,\
    \ j + right});\n        }\n    }\n    // Stable radix sort preserves the public\
    \ (period, left, right) order.\n    std::vector<Run> tmp(runs.size());\n    std::vector<int>\
    \ count(n + 2);\n    for (auto key : {&Run::right, &Run::left, &Run::period})\
    \ {\n        std::fill(count.begin(), count.end(), 0);\n        for (const auto&\
    \ run : runs) ++count[run.*key + 1];\n        for (int i = 1; i <= n; ++i) count[i]\
    \ += count[i - 1];\n        for (const auto& run : runs) tmp[count[run.*key]++]\
    \ = run;\n        tmp.swap(runs);\n    }\n    runs.erase(std::unique(runs.begin(),\
    \ runs.end()), runs.end());\n    return runs;\n}\n\ntemplate <class Sequence>\n\
    class RunEnumerator {\n   private:\n    const Sequence& _sequence;\n    int _size;\n\
    \    std::vector<std::vector<std::pair<int, int>>> _candidates;\n\n    template\
    \ <class Access>\n    static std::vector<int> z_algorithm(int length, Access access)\
    \ {\n        std::vector<int> z(length + 1, 0);\n        if (length == 0) return\
    \ z;\n        z[0] = length;\n        int left = 0;\n        int right = 0;\n\
    \        for (int i = 1; i < length; i++) {\n            if (i < right) z[i] =\
    \ std::min(right - i, z[i - left]);\n            while (\n                i +\
    \ z[i] < length &&\n                access(z[i]) == access(i + z[i])\n       \
    \     ) {\n                z[i]++;\n            }\n            if (right < i +\
    \ z[i]) {\n                left = i;\n                right = i + z[i];\n    \
    \        }\n        }\n        return z;\n    }\n\n    decltype(auto) element(int\
    \ index, bool reversed) const {\n        int original_index = reversed ? _size\
    \ - 1 - index : index;\n        return _sequence[original_index];\n    }\n\n \
    \   void add_candidate(int period, int left, int right, bool reversed) {\n   \
    \     if (reversed) {\n            left = _size - left;\n            right = _size\
    \ - right;\n            std::swap(left, right);\n        }\n        _candidates[period].emplace_back(left,\
    \ right);\n    }\n\n    void collect(int range_left, int range_right, int phase,\
    \ bool reversed) {\n        if (range_right - range_left <= 1) return;\n     \
    \   int middle = (range_left + range_right + phase) / 2;\n        collect(range_left,\
    \ middle, phase, reversed);\n        collect(middle, range_right, phase, reversed);\n\
    \n        int left_length = middle - range_left;\n        int right_length = range_right\
    \ - middle;\n        std::vector<int> left_z = z_algorithm(left_length, [&](int\
    \ index) -> decltype(auto) {\n            return element(middle - 1 - index, reversed);\n\
    \        });\n\n        int combined_length = right_length + range_right - range_left;\n\
    \        std::vector<int> right_z = z_algorithm(combined_length, [&](int index)\
    \ -> decltype(auto) {\n            if (index < right_length) return element(middle\
    \ + index, reversed);\n            return element(range_left + index - right_length,\
    \ reversed);\n        });\n\n        for (int start = middle - 1; start >= range_left;\
    \ start--) {\n            int period = middle - start;\n            int extend_left\
    \ = std::min(start - range_left, left_z[period]);\n            int extend_right\
    \ = std::min(\n                range_right - middle,\n                right_z[range_right\
    \ - range_left - period]\n            );\n            int left = start - extend_left;\n\
    \            int right = middle + extend_right;\n            if (right - left\
    \ >= 2 * period) {\n                add_candidate(period, left, right, reversed);\n\
    \            }\n        }\n    }\n\n   public:\n    explicit RunEnumerator(const\
    \ Sequence& sequence)\n        : _sequence(sequence),\n          _size(int(sequence.size())),\n\
    \          _candidates(_size / 2 + 1) {}\n\n    std::vector<Run> enumerate() {\n\
    \        collect(0, _size, 0, true);\n        collect(0, _size, 1, false);\n\n\
    \        std::set<std::pair<int, int>> used_intervals;\n        std::vector<Run>\
    \ result;\n        for (int period = 1; period <= _size / 2; period++) {\n   \
    \         std::vector<std::pair<int, int>>& candidates = _candidates[period];\n\
    \            std::sort(\n                candidates.begin(),\n               \
    \ candidates.end(),\n                [](const auto& first, const auto& second)\
    \ {\n                    if (first.first != second.first) {\n                \
    \        return first.first < second.first;\n                    }\n         \
    \           return first.second > second.second;\n                }\n        \
    \    );\n\n            int farthest_right = -1;\n            for (const auto&\
    \ interval : candidates) {\n                if (interval.second <= farthest_right)\
    \ continue;\n                farthest_right = interval.second;\n             \
    \   if (!used_intervals.insert(interval).second) continue;\n                result.push_back(Run{period,\
    \ interval.first, interval.second});\n            }\n        }\n        return\
    \ result;\n    }\n};\n\n}  // namespace internal\n\n// Returns all runs as (minimum\
    \ period, maximal half-open interval),\n// sorted lexicographically by (period,\
    \ left, right).\ntemplate <class Sequence>\nstd::vector<Run> enumerate_runs(const\
    \ Sequence& sequence) {\n    const auto& s = detail::symbols(sequence);\n    using\
    \ T = std::remove_cvref_t<decltype(s[0])>;\n    if constexpr (std::is_integral_v<T>\
    \ && sizeof(T) == 1) {\n        if constexpr (std::is_same_v<std::remove_cvref_t<decltype(s)>,\
    \ std::string>) {\n            return internal::byte_runs(s);\n        } else\
    \ {\n            std::string bytes(s.size(), '\\0');\n            for (int i =\
    \ 0; i < int(s.size()); ++i) bytes[i] = char(s[i]);\n            return internal::byte_runs(bytes);\n\
    \        }\n    } else {\n        return internal::RunEnumerator(s).enumerate();\n\
    \    }\n}\n\n}  // namespace string\n}  // namespace m1une\n\n#endif  // M1UNE_STRING_RUNS_HPP\n"
  dependsOn:
  - string/detail/symbols.hpp
  - string/longest_common_extension.hpp
  - ds/range_query/linear_rmq.hpp
  - string/suffix_array.hpp
  isVerificationFile: false
  path: string/runs.hpp
  requiredBy:
  - string/all.hpp
  timestamp: '2026-12-25 01:10:31+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/string/runs.test.cpp
  - verify/string/string_algorithms.test.cpp
documentation_of: string/runs.hpp
layout: document
title: Runs
---

## Overview

A run is a maximal periodic substring whose length is at least twice its
minimum period. This header enumerates every run of an indexable sequence.
It uses zero-based indices and represents substrings as half-open intervals.

The sequence elements only need to support equality comparison. Strings and
vectors of integers can be passed directly.

For one-byte integral symbols the algorithm considers Lyndon words under
both alphabet orders. Longest common extensions in both directions give
maximal repetitions, then stable counting sorts order the output. Other
sequences use divide and conquer with equality tests and comparison sorting
of the candidates.

## Interface

| Interface | Description | Complexity |
| --- | --- | --- |
| `Run` | A result with fields `int period`, `int left`, and `int right`. | -- |
| `std::vector<Run> enumerate_runs(const Sequence& sequence)` | Returns all runs in lexicographic `(period, left, right)` order. | $O(N)$ time and memory for bytes. General sequences use $O(N\log^2 N)$ time and $O(N\log N)$ memory in the worst case. |

For each returned run, `[left, right)` has minimum period `period`, its length
is at least `2 * period`, and it cannot be extended one position to either side
while preserving that period. The empty sequence has no runs.

## Example

```cpp
#include "string/runs.hpp"

#include <iostream>
#include <string>

int main() {
    std::string text = "mississippi";
    for (const auto& run : m1une::string::enumerate_runs(text)) {
        std::cout << run.period << ' ' << run.left << ' ' << run.right << '\n';
    }
}
```
