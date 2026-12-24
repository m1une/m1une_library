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
    PROBLEM: https://judge.yosupo.jp/problem/longest_common_substring
    links:
    - https://judge.yosupo.jp/problem/longest_common_substring
  bundledCode: "#line 1 \"verify/string/longest_common_extension.test.cpp\"\n#define\
    \ PROBLEM \"https://judge.yosupo.jp/problem/longest_common_substring\"\n\n#line\
    \ 1 \"string/longest_common_extension.hpp\"\n\n\n\n#include <algorithm>\n#include\
    \ <cassert>\n#include <string>\n#include <type_traits>\n#include <utility>\n#include\
    \ <vector>\n\n#line 1 \"ds/range_query/linear_rmq.hpp\"\n\n\n\n#include <bit>\n\
    #line 6 \"ds/range_query/linear_rmq.hpp\"\n#include <limits>\n#line 9 \"ds/range_query/linear_rmq.hpp\"\
    \n\nnamespace m1une::ds {\n\ntemplate <class T>\nclass LinearRMQ {\n    std::vector<T>\
    \ _values;\n    std::vector<unsigned> _mask;\n    std::vector<std::vector<int>>\
    \ _table;\n    int _width = 1;\n\n    // Candidates are passed in interval order.\
    \ Keep the first on ties.\n    int better(int a, int b) const {\n        return\
    \ _values[b] < _values[a] ? b : a;\n    }\n\n    // The stack at r contains exactly\
    \ the suffix minima of its block up to r.\n    int within(int base, int l, int\
    \ r) const {\n        return base + std::countr_zero(_mask[r] & (~0u << (l - base)));\n\
    \    }\n\n   public:\n    LinearRMQ() = default;\n\n    explicit LinearRMQ(std::vector<T>\
    \ values) : _values(std::move(values)) {\n        assert(_values.size() <= std::numeric_limits<int>::max());\n\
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
    \n#include <numeric>\n#line 9 \"string/suffix_array.hpp\"\n#include <string_view>\n\
    #line 13 \"string/suffix_array.hpp\"\n\n#line 1 \"string/detail/symbols.hpp\"\n\
    \n\n\n#include <cstddef>\n#line 8 \"string/detail/symbols.hpp\"\n\nnamespace m1une::string::detail\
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
    \n\n#line 15 \"string/suffix_array.hpp\"\n\nnamespace m1une {\nnamespace string\
    \ {\nnamespace detail {\n\n// Input ends in a unique 0. All other symbols lie\
    \ in [1, alphabet).\ninline std::vector<int> induced_suffix_array(const std::vector<int>&\
    \ s, int alphabet) {\n    assert(s.size() <= std::numeric_limits<int>::max());\n\
    \    const int n = int(s.size());\n    std::vector<int> sa(n);\n    if (n <= 40)\
    \ {\n        std::iota(sa.begin(), sa.end(), 0);\n        if (n <= 10) {\n   \
    \         std::sort(sa.begin(), sa.end(), [&](int a, int b) {\n              \
    \  if (a == b) return false;\n                while (s[a] == s[b]) ++a, ++b;\n\
    \                return s[a] < s[b];\n            });\n            return sa;\n\
    \        }\n        std::vector<int> rank = s, next(n);\n        for (int width\
    \ = 1; width < n; width *= 2) {\n            auto key = [&](int i) {\n       \
    \         return std::pair(rank[i], i + width < n ? rank[i + width] : -1);\n \
    \           };\n            std::sort(sa.begin(), sa.end(), [&](int a, int b)\
    \ { return key(a) < key(b); });\n            next[sa[0]] = 0;\n            for\
    \ (int i = 1; i < n; ++i) {\n                next[sa[i]] = next[sa[i - 1]] + (key(sa[i])\
    \ != key(sa[i - 1]));\n            }\n            rank.swap(next);\n         \
    \   if (rank[sa.back()] == n - 1) break;\n        }\n        return sa;\n    }\n\
    \n    std::vector<unsigned char> small(n);\n    small.back() = 1;\n    for (int\
    \ i = n - 2; i >= 0; --i) {\n        small[i] = s[i] == s[i + 1] ? small[i + 1]\
    \ : s[i] < s[i + 1];\n    }\n    auto is_lms = [&](int i) { return i > 0 && small[i]\
    \ && !small[i - 1]; };\n    std::vector<int> lms;\n    lms.reserve(n / 2);\n \
    \   for (int i = 1; i < n; ++i) {\n        if (is_lms(i)) lms.push_back(i);\n\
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
    \ string\n}  // namespace m1une\n\n\n#line 4 \"verify/string/longest_common_extension.test.cpp\"\
    \n\n#line 7 \"verify/string/longest_common_extension.test.cpp\"\n#include <cstdint>\n\
    #line 1 \"utilities/fast_io.hpp\"\n\n\n\n#line 5 \"utilities/fast_io.hpp\"\n#include\
    \ <array>\n#include <cerrno>\n#include <charconv>\n#line 9 \"utilities/fast_io.hpp\"\
    \n#include <cstdio>\n#include <cstdlib>\n#line 12 \"utilities/fast_io.hpp\"\n\
    #include <cstring>\n#include <iterator>\n#line 15 \"utilities/fast_io.hpp\"\n\
    #include <sys/stat.h>\n#line 18 \"utilities/fast_io.hpp\"\n#include <unistd.h>\n\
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
    \ m1une\n\n\n#line 11 \"verify/string/longest_common_extension.test.cpp\"\n\n\
    namespace {\n\nint naive_longest_common_extension(const std::string& text, int\
    \ i, int j) {\n    int n = int(text.size());\n    int result = 0;\n    while (i\
    \ + result < n && j + result < n && text[i + result] == text[j + result]) {\n\
    \        result++;\n    }\n    return result;\n}\n\nint sign(int value) {\n  \
    \  if (value < 0) return -1;\n    if (value > 0) return 1;\n    return 0;\n}\n\
    \nvoid test_fixed() {\n    std::string bytes = \"a\\x80\";\n    m1une::string::LongestCommonExtension<>\
    \ binary(bytes);\n    assert(binary.rank()[0] < binary.rank()[1]);\n    assert(binary.compare_suffix(0,\
    \ 1) == -1);\n    assert(binary.compare(0, 1, 1, 2) == -1);\n    assert(binary.compare(1,\
    \ 2, 0, 1) == 1);\n\n    std::string empty;\n    m1une::string::LongestCommonExtension<>\
    \ empty_extension(empty);\n    assert(empty_extension.empty());\n    assert(empty_extension.longest_common_extension(0,\
    \ 0) == 0);\n    assert(empty_extension.compare_suffix(0, 0) == 0);\n    assert(empty_extension.compare(0,\
    \ 0, 0, 0) == 0);\n    assert(empty_extension.suffix_array().empty());\n    assert(empty_extension.rank().empty());\n\
    \    assert(empty_extension.lcp_array().empty());\n\n    std::string text = \"\
    banana\";\n    m1une::string::LongestCommonExtension<> extension(text);\n    assert(extension.size()\
    \ == 6);\n    assert(extension.sequence() == text);\n    assert(extension.longest_common_extension(1,\
    \ 3) == 3);\n    assert(extension.longest_common_extension(2, 4) == 2);\n    assert(extension.longest_common_extension(0,\
    \ 2) == 0);\n    assert(extension.longest_common_extension(6, 1) == 0);\n    assert(extension.longest_common_extension(2,\
    \ 2) == 4);\n    assert(extension.longest_common_extension(1, 3, 2) == 2);\n \
    \   assert(extension.lcp(1, 3) == 3);\n    assert(extension(1, 3) == 3);\n   \
    \ assert(extension.compare_suffix(1, 3) == 1);\n    assert(extension.compare_suffix(3,\
    \ 1) == -1);\n    assert(extension.compare(1, 4, 3, 6) == 0);\n    assert(extension.compare(1,\
    \ 5, 3, 6) == 1);\n    assert(extension.compare(0, 0, 1, 2) == -1);\n\n    std::vector<int>\
    \ values;\n    values.push_back(2);\n    values.push_back(1);\n    values.push_back(2);\n\
    \    values.push_back(1);\n    values.push_back(2);\n    m1une::string::LongestCommonExtension<std::vector<int>>\
    \ vector_extension(values);\n    assert(vector_extension.longest_common_extension(0,\
    \ 2) == 3);\n    assert(vector_extension.longest_common_extension(1, 3) == 2);\n\
    \    assert(vector_extension.compare(0, 3, 2, 5) == 0);\n}\n\nvoid test_randomized()\
    \ {\n    std::uint64_t state = 20240709;\n    auto random = [&state]() {\n   \
    \     state ^= state << 7;\n        state ^= state >> 9;\n        return state;\n\
    \    };\n\n    for (int trial = 0; trial < 1500; trial++) {\n        int n = int(random()\
    \ % 50);\n        std::string text(n, 'a');\n        for (char& character : text)\
    \ character = char('a' + random() % 5);\n        m1une::string::LongestCommonExtension<>\
    \ extension(text);\n\n        const std::vector<int>& suffixes = extension.suffix_array();\n\
    \        const std::vector<int>& rank = extension.rank();\n        for (int i\
    \ = 0; i < n; i++) {\n            assert(0 <= suffixes[i] && suffixes[i] < n);\n\
    \            assert(rank[suffixes[i]] == i);\n        }\n\n        for (int i\
    \ = 0; i <= n; i++) {\n            for (int j = 0; j <= n; j++) {\n          \
    \      int expected = naive_longest_common_extension(text, i, j);\n          \
    \      assert(extension.longest_common_extension(i, j) == expected);\n       \
    \         int limit = int(random() % (n + 1));\n                assert(extension.longest_common_extension(i,\
    \ j, limit) == std::min(expected, limit));\n\n                std::string suffix_i\
    \ = text.substr(i);\n                std::string suffix_j = text.substr(j);\n\
    \                assert(extension.compare_suffix(i, j) == sign(suffix_i.compare(suffix_j)));\n\
    \            }\n        }\n\n        for (int query = 0; query < 200; query++)\
    \ {\n            int l1 = int(random() % (n + 1));\n            int r1 = l1 +\
    \ int(random() % (n - l1 + 1));\n            int l2 = int(random() % (n + 1));\n\
    \            int r2 = l2 + int(random() % (n - l2 + 1));\n            std::string\
    \ first = text.substr(l1, r1 - l1);\n            std::string second = text.substr(l2,\
    \ r2 - l2);\n            assert(extension.compare(l1, r1, l2, r2) == sign(first.compare(second)));\n\
    \        }\n    }\n}\n\nstd::vector<int> combine_strings(const std::string& first,\
    \ const std::string& second) {\n    std::vector<int> combined;\n    combined.reserve(first.size()\
    \ + second.size() + 1);\n    for (unsigned char character : first) combined.push_back(int(character)\
    \ + 2);\n    combined.push_back(1);\n    for (unsigned char character : second)\
    \ combined.push_back(int(character) + 2);\n    return combined;\n}\n\n}  // namespace\n\
    \nint main() {\n    m1une::utilities::FastInput fast_input;\n    m1une::utilities::FastOutput\
    \ fast_output;\n\n    test_fixed();\n    test_randomized();\n    std::string first,\
    \ second;\n    fast_input >> first >> second;\n\n    int n = int(first.size());\n\
    \    int m = int(second.size());\n    std::vector<int> combined = combine_strings(first,\
    \ second);\n    m1une::string::LongestCommonExtension<std::vector<int>> extension(combined);\n\
    \n    int best_first = 0;\n    int best_second = 0;\n    int best_length = 0;\n\
    \    const std::vector<int>& suffixes = extension.suffix_array();\n    for (int\
    \ i = 0; i + 1 < int(suffixes.size()); i++) {\n        int a = suffixes[i];\n\
    \        int b = suffixes[i + 1];\n        bool a_first = a < n;\n        bool\
    \ b_first = b < n;\n        bool a_second = n < a;\n        bool b_second = n\
    \ < b;\n        if (a_first == b_first || a_second == b_second) continue;\n  \
    \      if ((!a_first && !a_second) || (!b_first && !b_second)) continue;\n\n \
    \       int first_pos = a_first ? a : b;\n        int second_pos = a_first ? b\
    \ - n - 1 : a - n - 1;\n        int length = extension.longest_common_extension(a,\
    \ b);\n        length = std::min(length, n - first_pos);\n        length = std::min(length,\
    \ m - second_pos);\n        if (length > best_length) {\n            best_length\
    \ = length;\n            best_first = first_pos;\n            best_second = second_pos;\n\
    \        }\n    }\n\n    fast_output << best_first << ' ' << best_first + best_length\
    \ << ' '\n              << best_second << ' ' << best_second + best_length <<\
    \ '\\n';\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/longest_common_substring\"\
    \n\n#include \"../../string/longest_common_extension.hpp\"\n\n#include <algorithm>\n\
    #include <cassert>\n#include <cstdint>\n#include \"../../utilities/fast_io.hpp\"\
    \n#include <string>\n#include <vector>\n\nnamespace {\n\nint naive_longest_common_extension(const\
    \ std::string& text, int i, int j) {\n    int n = int(text.size());\n    int result\
    \ = 0;\n    while (i + result < n && j + result < n && text[i + result] == text[j\
    \ + result]) {\n        result++;\n    }\n    return result;\n}\n\nint sign(int\
    \ value) {\n    if (value < 0) return -1;\n    if (value > 0) return 1;\n    return\
    \ 0;\n}\n\nvoid test_fixed() {\n    std::string bytes = \"a\\x80\";\n    m1une::string::LongestCommonExtension<>\
    \ binary(bytes);\n    assert(binary.rank()[0] < binary.rank()[1]);\n    assert(binary.compare_suffix(0,\
    \ 1) == -1);\n    assert(binary.compare(0, 1, 1, 2) == -1);\n    assert(binary.compare(1,\
    \ 2, 0, 1) == 1);\n\n    std::string empty;\n    m1une::string::LongestCommonExtension<>\
    \ empty_extension(empty);\n    assert(empty_extension.empty());\n    assert(empty_extension.longest_common_extension(0,\
    \ 0) == 0);\n    assert(empty_extension.compare_suffix(0, 0) == 0);\n    assert(empty_extension.compare(0,\
    \ 0, 0, 0) == 0);\n    assert(empty_extension.suffix_array().empty());\n    assert(empty_extension.rank().empty());\n\
    \    assert(empty_extension.lcp_array().empty());\n\n    std::string text = \"\
    banana\";\n    m1une::string::LongestCommonExtension<> extension(text);\n    assert(extension.size()\
    \ == 6);\n    assert(extension.sequence() == text);\n    assert(extension.longest_common_extension(1,\
    \ 3) == 3);\n    assert(extension.longest_common_extension(2, 4) == 2);\n    assert(extension.longest_common_extension(0,\
    \ 2) == 0);\n    assert(extension.longest_common_extension(6, 1) == 0);\n    assert(extension.longest_common_extension(2,\
    \ 2) == 4);\n    assert(extension.longest_common_extension(1, 3, 2) == 2);\n \
    \   assert(extension.lcp(1, 3) == 3);\n    assert(extension(1, 3) == 3);\n   \
    \ assert(extension.compare_suffix(1, 3) == 1);\n    assert(extension.compare_suffix(3,\
    \ 1) == -1);\n    assert(extension.compare(1, 4, 3, 6) == 0);\n    assert(extension.compare(1,\
    \ 5, 3, 6) == 1);\n    assert(extension.compare(0, 0, 1, 2) == -1);\n\n    std::vector<int>\
    \ values;\n    values.push_back(2);\n    values.push_back(1);\n    values.push_back(2);\n\
    \    values.push_back(1);\n    values.push_back(2);\n    m1une::string::LongestCommonExtension<std::vector<int>>\
    \ vector_extension(values);\n    assert(vector_extension.longest_common_extension(0,\
    \ 2) == 3);\n    assert(vector_extension.longest_common_extension(1, 3) == 2);\n\
    \    assert(vector_extension.compare(0, 3, 2, 5) == 0);\n}\n\nvoid test_randomized()\
    \ {\n    std::uint64_t state = 20240709;\n    auto random = [&state]() {\n   \
    \     state ^= state << 7;\n        state ^= state >> 9;\n        return state;\n\
    \    };\n\n    for (int trial = 0; trial < 1500; trial++) {\n        int n = int(random()\
    \ % 50);\n        std::string text(n, 'a');\n        for (char& character : text)\
    \ character = char('a' + random() % 5);\n        m1une::string::LongestCommonExtension<>\
    \ extension(text);\n\n        const std::vector<int>& suffixes = extension.suffix_array();\n\
    \        const std::vector<int>& rank = extension.rank();\n        for (int i\
    \ = 0; i < n; i++) {\n            assert(0 <= suffixes[i] && suffixes[i] < n);\n\
    \            assert(rank[suffixes[i]] == i);\n        }\n\n        for (int i\
    \ = 0; i <= n; i++) {\n            for (int j = 0; j <= n; j++) {\n          \
    \      int expected = naive_longest_common_extension(text, i, j);\n          \
    \      assert(extension.longest_common_extension(i, j) == expected);\n       \
    \         int limit = int(random() % (n + 1));\n                assert(extension.longest_common_extension(i,\
    \ j, limit) == std::min(expected, limit));\n\n                std::string suffix_i\
    \ = text.substr(i);\n                std::string suffix_j = text.substr(j);\n\
    \                assert(extension.compare_suffix(i, j) == sign(suffix_i.compare(suffix_j)));\n\
    \            }\n        }\n\n        for (int query = 0; query < 200; query++)\
    \ {\n            int l1 = int(random() % (n + 1));\n            int r1 = l1 +\
    \ int(random() % (n - l1 + 1));\n            int l2 = int(random() % (n + 1));\n\
    \            int r2 = l2 + int(random() % (n - l2 + 1));\n            std::string\
    \ first = text.substr(l1, r1 - l1);\n            std::string second = text.substr(l2,\
    \ r2 - l2);\n            assert(extension.compare(l1, r1, l2, r2) == sign(first.compare(second)));\n\
    \        }\n    }\n}\n\nstd::vector<int> combine_strings(const std::string& first,\
    \ const std::string& second) {\n    std::vector<int> combined;\n    combined.reserve(first.size()\
    \ + second.size() + 1);\n    for (unsigned char character : first) combined.push_back(int(character)\
    \ + 2);\n    combined.push_back(1);\n    for (unsigned char character : second)\
    \ combined.push_back(int(character) + 2);\n    return combined;\n}\n\n}  // namespace\n\
    \nint main() {\n    m1une::utilities::FastInput fast_input;\n    m1une::utilities::FastOutput\
    \ fast_output;\n\n    test_fixed();\n    test_randomized();\n    std::string first,\
    \ second;\n    fast_input >> first >> second;\n\n    int n = int(first.size());\n\
    \    int m = int(second.size());\n    std::vector<int> combined = combine_strings(first,\
    \ second);\n    m1une::string::LongestCommonExtension<std::vector<int>> extension(combined);\n\
    \n    int best_first = 0;\n    int best_second = 0;\n    int best_length = 0;\n\
    \    const std::vector<int>& suffixes = extension.suffix_array();\n    for (int\
    \ i = 0; i + 1 < int(suffixes.size()); i++) {\n        int a = suffixes[i];\n\
    \        int b = suffixes[i + 1];\n        bool a_first = a < n;\n        bool\
    \ b_first = b < n;\n        bool a_second = n < a;\n        bool b_second = n\
    \ < b;\n        if (a_first == b_first || a_second == b_second) continue;\n  \
    \      if ((!a_first && !a_second) || (!b_first && !b_second)) continue;\n\n \
    \       int first_pos = a_first ? a : b;\n        int second_pos = a_first ? b\
    \ - n - 1 : a - n - 1;\n        int length = extension.longest_common_extension(a,\
    \ b);\n        length = std::min(length, n - first_pos);\n        length = std::min(length,\
    \ m - second_pos);\n        if (length > best_length) {\n            best_length\
    \ = length;\n            best_first = first_pos;\n            best_second = second_pos;\n\
    \        }\n    }\n\n    fast_output << best_first << ' ' << best_first + best_length\
    \ << ' '\n              << best_second << ' ' << best_second + best_length <<\
    \ '\\n';\n}\n"
  dependsOn:
  - string/longest_common_extension.hpp
  - ds/range_query/linear_rmq.hpp
  - string/suffix_array.hpp
  - string/detail/symbols.hpp
  - utilities/fast_io.hpp
  isVerificationFile: true
  path: verify/string/longest_common_extension.test.cpp
  requiredBy: []
  timestamp: '2026-12-24 16:05:29+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/string/longest_common_extension.test.cpp
layout: document
redirect_from:
- /verify/verify/string/longest_common_extension.test.cpp
- /verify/verify/string/longest_common_extension.test.cpp.html
title: verify/string/longest_common_extension.test.cpp
---
