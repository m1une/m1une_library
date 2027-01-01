---
data:
  _extendedDependsOn:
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
    path: verify/string/levenshtein_distance.test.cpp
    title: verify/string/levenshtein_distance.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/string/string_algorithms.test.cpp
    title: verify/string/string_algorithms.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 1 \"string/levenshtein_distance.hpp\"\n\n\n\n#include <algorithm>\n\
    #include <cassert>\n#include <cstdint>\n#include <type_traits>\n#include <vector>\n\
    \n#line 1 \"string/detail/hirschberg.hpp\"\n\n\n\n#line 5 \"string/detail/hirschberg.hpp\"\
    \n#include <cstddef>\n#line 8 \"string/detail/hirschberg.hpp\"\n\nnamespace m1une::string::detail\
    \ {\n\n// Compute just the final row, overwriting a reusable buffer.\ntemplate\
    \ <bool Edit, class Equal>\nvoid alignment_row(std::vector<int>& dp, int h, int\
    \ w, Equal equal) {\n    for (int j = 0; j <= w; ++j) dp[j] = Edit ? j : 0;\n\
    \    for (int i = 0; i < h; ++i) {\n        int diag = dp[0];\n        if constexpr\
    \ (Edit) ++dp[0];\n        for (int j = 0; j < w; ++j) {\n            int up =\
    \ dp[j + 1];\n            if (equal(i, j)) dp[j + 1] = diag + !Edit;\n       \
    \     else if constexpr (Edit) dp[j + 1] = 1 + std::min({diag, up, dp[j]});\n\
    \            else dp[j + 1] = std::max(up, dp[j]);\n            diag = up;\n \
    \       }\n    }\n}\n\n// Enumerate diagonal steps of one optimal alignment in\
    \ increasing order.\n// Reuse both rows throughout the recursion, including on\
    \ unbalanced splits.\ntemplate <bool Edit, class Equal, class Emit, class FastRow\
    \ = std::nullptr_t>\nvoid hirschberg(int n, int m, Equal equal, Emit emit, FastRow\
    \ fast_row = nullptr) {\n    const bool flip = n < m;\n    if (flip) std::swap(n,\
    \ m);\n    if (!m) return;\n    auto same = [&](int i, int j) { return flip ?\
    \ equal(j, i) : equal(i, j); };\n    auto diagonal = [&](int i, int j) {\n   \
    \     if (flip) emit(j, i);\n        else emit(i, j);\n    };\n    std::vector<int>\
    \ front(m + 1), back(m + 1);\n    auto row = [&](std::vector<int>& dp, int i0,\
    \ int j0, int h, int w, int step) {\n        if constexpr (!std::is_same_v<FastRow,\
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
    \n\n\n\n#line 5 \"string/detail/symbols.hpp\"\n#include <string>\n#include <string_view>\n\
    #line 8 \"string/detail/symbols.hpp\"\n\nnamespace m1une::string::detail {\n\n\
    template <class Sequence>\nconstexpr const Sequence& symbols(const Sequence& sequence)\
    \ {\n    return sequence;\n}\n\n// A literal includes a trailing null in its array\
    \ extent. Keep embedded nulls\n// and all characters in non-terminated buffers.\n\
    template <std::size_t N>\nconstexpr std::string_view symbols(const char (&text)[N])\
    \ {\n    return {text, N - (text[N - 1] == '\\0')};\n}\n\ntemplate <int FirstCharacter,\
    \ class Symbol>\nconstexpr int symbol_code(const Symbol& symbol) {\n    if constexpr\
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
    \n}  // namespace m1une::string::detail\n\n\n#line 12 \"string/levenshtein_distance.hpp\"\
    \n\nnamespace m1une {\nnamespace string {\n\nnamespace levenshtein_distance_detail\
    \ {\n\ntemplate <class RowSequence, class ColumnSequence>\nint solve(const RowSequence&\
    \ rows, const ColumnSequence& columns) {\n    int row_count = int(rows.size());\n\
    \    int column_count = int(columns.size());\n    std::vector<int> distance(column_count\
    \ + 1);\n    for (int column = 0; column <= column_count; column++) distance[column]\
    \ = column;\n\n    for (int row = 1; row <= row_count; row++) {\n        int diagonal\
    \ = distance[0];\n        distance[0] = row;\n        for (int column = 1; column\
    \ <= column_count; column++) {\n            int above = distance[column];\n  \
    \          int substitution = diagonal + (rows[row - 1] == columns[column - 1]\
    \ ? 0 : 1);\n            distance[column] =\n                std::min({above +\
    \ 1, distance[column - 1] + 1, substitution});\n            diagonal = above;\n\
    \        }\n    }\n    return distance[column_count];\n}\n\ntemplate <class RowSequence,\
    \ class ColumnSequence>\nint solve_bounded(const RowSequence& rows, const ColumnSequence&\
    \ columns,\n                  int max_distance) {\n    int row_count = int(rows.size());\n\
    \    int column_count = int(columns.size());\n    assert(column_count <= row_count);\n\
    \    if (row_count - column_count > max_distance) return max_distance + 1;\n \
    \   if (max_distance >= row_count) return solve(rows, columns);\n\n    int infinity\
    \ = max_distance + 1;\n    int previous_left = 0;\n    int previous_right = std::min(column_count,\
    \ max_distance);\n    std::vector<int> previous(previous_right + 1);\n    for\
    \ (int column = 0; column <= previous_right; column++) previous[column] = column;\n\
    \    std::vector<int> current;\n\n    for (int row = 1; row <= row_count; row++)\
    \ {\n        int current_left = std::max(0, row - max_distance);\n        int\
    \ current_right = int(std::min<long long>(column_count,\n                    \
    \                                static_cast<long long>(row) + max_distance));\n\
    \        current.assign(current_right - current_left + 1, infinity);\n\n     \
    \   for (int column = current_left; column <= current_right; column++) {\n   \
    \         int best = infinity;\n            if (previous_left <= column && column\
    \ <= previous_right) {\n                best = std::min(best, previous[column\
    \ - previous_left] + 1);\n            }\n            if (current_left < column)\
    \ {\n                best = std::min(best, current[column - current_left - 1]\
    \ + 1);\n            }\n            if (0 < column && previous_left <= column\
    \ - 1 && column - 1 <= previous_right) {\n                int substitution = previous[column\
    \ - 1 - previous_left] +\n                                   (rows[row - 1] ==\
    \ columns[column - 1] ? 0 : 1);\n                best = std::min(best, substitution);\n\
    \            }\n            current[column - current_left] = std::min(best, infinity);\n\
    \        }\n\n        previous.swap(current);\n        previous_left = current_left;\n\
    \        previous_right = current_right;\n    }\n    return previous[column_count\
    \ - previous_left];\n}\n\n// Myers' bit-vector DP. Each bit stores the sign of\
    \ a vertical\n// difference. The horizontal difference at a word boundary is the\n\
    // incoming carry of the next word, including carries of -1.\ntemplate <class\
    \ Text, class Pattern>\nint byte_distance(const Text& text, const Pattern& pattern)\
    \ {\n    using Word = std::uint64_t;\n    const int m = int(pattern.size());\n\
    \    if (!m) return int(text.size());\n    const int words = 1 + (m - 1) / 64;\n\
    \    int row[256] = {};\n    int rows = 1;  // Absent symbols share the all-zero\
    \ mask.\n    for (int i = 0; i < m; ++i) {\n        int& index = row[static_cast<unsigned\
    \ char>(pattern[i])];\n        if (!index) index = rows++;\n    }\n    std::vector<Word>\
    \ masks(std::size_t(rows) * words), positive(words, ~Word(0)), negative(words);\n\
    \    for (int i = 0; i < m; ++i) {\n        int index = row[static_cast<unsigned\
    \ char>(pattern[i])];\n        masks[std::size_t(index) * words + i / 64] |= Word(1)\
    \ << (i % 64);\n    }\n    int score = m;\n    for (int i = 0; i < int(text.size());\
    \ ++i) {\n        int index = row[static_cast<unsigned char>(text[i])];\n    \
    \    const Word* mask = masks.data() + std::size_t(index) * words;\n        int\
    \ carry = 1;\n        for (int j = 0; j < words; ++j) {\n            Word p =\
    \ positive[j], n = negative[j];\n            Word vertical = mask[j] | n;\n  \
    \          Word eq = mask[j] | Word(carry < 0);\n            Word horizontal =\
    \ (((eq & p) + p) ^ p) | eq;\n            Word plus = n | ~(horizontal | p), minus\
    \ = p & horizontal;\n            int high = j + 1 == words ? (m - 1) % 64 : 63;\n\
    \            int next = int((plus >> high) & 1) - int((minus >> high) & 1);\n\
    \            plus = (plus << 1) | Word(carry > 0);\n            minus = (minus\
    \ << 1) | Word(carry < 0);\n            positive[j] = minus | ~(vertical | plus);\n\
    \            negative[j] = plus & vertical;\n            carry = next;\n     \
    \   }\n        score += carry;\n    }\n    return score;\n}\n\n}  // namespace\
    \ levenshtein_distance_detail\n\n// Entry [i][j] compares the first i symbols\
    \ of a with the first j of b.\ntemplate <class Sequence1, class Sequence2>\nstd::vector<std::vector<int>>\
    \ levenshtein_distance_dp(const Sequence1& a, const Sequence2& b) {\n    const\
    \ auto& first = detail::symbols(a);\n    const auto& second = detail::symbols(b);\n\
    \    const int n = int(first.size()), m = int(second.size());\n    std::vector<std::vector<int>>\
    \ dp(n + 1, std::vector<int>(m + 1));\n    for (int j = 0; j <= m; j++) dp[0][j]\
    \ = j;\n    for (int i = 1; i <= n; i++) {\n        dp[i][0] = i;\n        for\
    \ (int j = 1; j <= m; j++) {\n            const int substitution = dp[i - 1][j\
    \ - 1] + (first[i - 1] == second[j - 1] ? 0 : 1);\n            dp[i][j] = std::min({dp[i\
    \ - 1][j] + 1, dp[i][j - 1] + 1, substitution});\n        }\n    }\n    return\
    \ dp;\n}\n\n// Returns the minimum number of insertions, deletions, and substitutions\n\
    // needed to transform first into second.\ntemplate <class Sequence1, class Sequence2>\n\
    int levenshtein_distance(const Sequence1& a, const Sequence2& b) {\n    const\
    \ auto& first = detail::symbols(a);\n    const auto& second = detail::symbols(b);\n\
    \    using A = std::remove_cvref_t<decltype(first[0])>;\n    using B = std::remove_cvref_t<decltype(second[0])>;\n\
    \    if constexpr (std::is_same_v<A, B> && std::is_integral_v<A> && sizeof(A)\
    \ == 1) {\n        if (first.size() < second.size()) {\n            return levenshtein_distance_detail::byte_distance(second,\
    \ first);\n        }\n        return levenshtein_distance_detail::byte_distance(first,\
    \ second);\n    }\n    if (first.size() < second.size()) {\n        return levenshtein_distance_detail::solve(second,\
    \ first);\n    }\n    return levenshtein_distance_detail::solve(first, second);\n\
    }\n\n// Returns the exact distance when it is at most max_distance, and\n// max_distance\
    \ + 1 otherwise.\ntemplate <class Sequence1, class Sequence2>\nint levenshtein_distance(const\
    \ Sequence1& a, const Sequence2& b,\n                         int max_distance)\
    \ {\n    assert(0 <= max_distance);\n    const auto& first = detail::symbols(a);\n\
    \    const auto& second = detail::symbols(b);\n    if (first.size() < second.size())\
    \ {\n        return levenshtein_distance_detail::solve_bounded(second, first,\
    \ max_distance);\n    }\n    return levenshtein_distance_detail::solve_bounded(first,\
    \ second, max_distance);\n}\n\nstruct LevenshteinEdit {\n    enum class Type {\
    \ Insert, Erase, Replace };\n    Type type;\n    int i, j;  // Prefix lengths\
    \ consumed in the original source and target.\n};\n\ntemplate <class A, class\
    \ B>\nstd::vector<LevenshteinEdit> levenshtein_edit_script(const A& first, const\
    \ B& second) {\n    const auto& a = detail::symbols(first);\n    const auto& b\
    \ = detail::symbols(second);\n    using Type = LevenshteinEdit::Type;\n    std::vector<LevenshteinEdit>\
    \ edits;\n    int i = 0, j = 0;\n    auto gaps = [&](int x, int y) {\n       \
    \ while (i < x) edits.push_back({Type::Erase, i++, j});\n        while (j < y)\
    \ edits.push_back({Type::Insert, i, j++});\n    };\n    detail::hirschberg<true>(int(a.size()),\
    \ int(b.size()),\n        [&](int x, int y) { return a[x] == b[y]; },\n      \
    \  [&](int x, int y) {\n            gaps(x, y);\n            if (!(a[x] == b[y]))\
    \ edits.push_back({Type::Replace, x, y});\n            ++i;\n            ++j;\n\
    \        });\n    gaps(int(a.size()), int(b.size()));\n    return edits;\n}\n\n\
    }  // namespace string\n}  // namespace m1une\n\n\n"
  code: "#ifndef M1UNE_STRING_LEVENSHTEIN_DISTANCE_HPP\n#define M1UNE_STRING_LEVENSHTEIN_DISTANCE_HPP\
    \ 1\n\n#include <algorithm>\n#include <cassert>\n#include <cstdint>\n#include\
    \ <type_traits>\n#include <vector>\n\n#include \"detail/hirschberg.hpp\"\n#include\
    \ \"detail/symbols.hpp\"\n\nnamespace m1une {\nnamespace string {\n\nnamespace\
    \ levenshtein_distance_detail {\n\ntemplate <class RowSequence, class ColumnSequence>\n\
    int solve(const RowSequence& rows, const ColumnSequence& columns) {\n    int row_count\
    \ = int(rows.size());\n    int column_count = int(columns.size());\n    std::vector<int>\
    \ distance(column_count + 1);\n    for (int column = 0; column <= column_count;\
    \ column++) distance[column] = column;\n\n    for (int row = 1; row <= row_count;\
    \ row++) {\n        int diagonal = distance[0];\n        distance[0] = row;\n\
    \        for (int column = 1; column <= column_count; column++) {\n          \
    \  int above = distance[column];\n            int substitution = diagonal + (rows[row\
    \ - 1] == columns[column - 1] ? 0 : 1);\n            distance[column] =\n    \
    \            std::min({above + 1, distance[column - 1] + 1, substitution});\n\
    \            diagonal = above;\n        }\n    }\n    return distance[column_count];\n\
    }\n\ntemplate <class RowSequence, class ColumnSequence>\nint solve_bounded(const\
    \ RowSequence& rows, const ColumnSequence& columns,\n                  int max_distance)\
    \ {\n    int row_count = int(rows.size());\n    int column_count = int(columns.size());\n\
    \    assert(column_count <= row_count);\n    if (row_count - column_count > max_distance)\
    \ return max_distance + 1;\n    if (max_distance >= row_count) return solve(rows,\
    \ columns);\n\n    int infinity = max_distance + 1;\n    int previous_left = 0;\n\
    \    int previous_right = std::min(column_count, max_distance);\n    std::vector<int>\
    \ previous(previous_right + 1);\n    for (int column = 0; column <= previous_right;\
    \ column++) previous[column] = column;\n    std::vector<int> current;\n\n    for\
    \ (int row = 1; row <= row_count; row++) {\n        int current_left = std::max(0,\
    \ row - max_distance);\n        int current_right = int(std::min<long long>(column_count,\n\
    \                                                    static_cast<long long>(row)\
    \ + max_distance));\n        current.assign(current_right - current_left + 1,\
    \ infinity);\n\n        for (int column = current_left; column <= current_right;\
    \ column++) {\n            int best = infinity;\n            if (previous_left\
    \ <= column && column <= previous_right) {\n                best = std::min(best,\
    \ previous[column - previous_left] + 1);\n            }\n            if (current_left\
    \ < column) {\n                best = std::min(best, current[column - current_left\
    \ - 1] + 1);\n            }\n            if (0 < column && previous_left <= column\
    \ - 1 && column - 1 <= previous_right) {\n                int substitution = previous[column\
    \ - 1 - previous_left] +\n                                   (rows[row - 1] ==\
    \ columns[column - 1] ? 0 : 1);\n                best = std::min(best, substitution);\n\
    \            }\n            current[column - current_left] = std::min(best, infinity);\n\
    \        }\n\n        previous.swap(current);\n        previous_left = current_left;\n\
    \        previous_right = current_right;\n    }\n    return previous[column_count\
    \ - previous_left];\n}\n\n// Myers' bit-vector DP. Each bit stores the sign of\
    \ a vertical\n// difference. The horizontal difference at a word boundary is the\n\
    // incoming carry of the next word, including carries of -1.\ntemplate <class\
    \ Text, class Pattern>\nint byte_distance(const Text& text, const Pattern& pattern)\
    \ {\n    using Word = std::uint64_t;\n    const int m = int(pattern.size());\n\
    \    if (!m) return int(text.size());\n    const int words = 1 + (m - 1) / 64;\n\
    \    int row[256] = {};\n    int rows = 1;  // Absent symbols share the all-zero\
    \ mask.\n    for (int i = 0; i < m; ++i) {\n        int& index = row[static_cast<unsigned\
    \ char>(pattern[i])];\n        if (!index) index = rows++;\n    }\n    std::vector<Word>\
    \ masks(std::size_t(rows) * words), positive(words, ~Word(0)), negative(words);\n\
    \    for (int i = 0; i < m; ++i) {\n        int index = row[static_cast<unsigned\
    \ char>(pattern[i])];\n        masks[std::size_t(index) * words + i / 64] |= Word(1)\
    \ << (i % 64);\n    }\n    int score = m;\n    for (int i = 0; i < int(text.size());\
    \ ++i) {\n        int index = row[static_cast<unsigned char>(text[i])];\n    \
    \    const Word* mask = masks.data() + std::size_t(index) * words;\n        int\
    \ carry = 1;\n        for (int j = 0; j < words; ++j) {\n            Word p =\
    \ positive[j], n = negative[j];\n            Word vertical = mask[j] | n;\n  \
    \          Word eq = mask[j] | Word(carry < 0);\n            Word horizontal =\
    \ (((eq & p) + p) ^ p) | eq;\n            Word plus = n | ~(horizontal | p), minus\
    \ = p & horizontal;\n            int high = j + 1 == words ? (m - 1) % 64 : 63;\n\
    \            int next = int((plus >> high) & 1) - int((minus >> high) & 1);\n\
    \            plus = (plus << 1) | Word(carry > 0);\n            minus = (minus\
    \ << 1) | Word(carry < 0);\n            positive[j] = minus | ~(vertical | plus);\n\
    \            negative[j] = plus & vertical;\n            carry = next;\n     \
    \   }\n        score += carry;\n    }\n    return score;\n}\n\n}  // namespace\
    \ levenshtein_distance_detail\n\n// Entry [i][j] compares the first i symbols\
    \ of a with the first j of b.\ntemplate <class Sequence1, class Sequence2>\nstd::vector<std::vector<int>>\
    \ levenshtein_distance_dp(const Sequence1& a, const Sequence2& b) {\n    const\
    \ auto& first = detail::symbols(a);\n    const auto& second = detail::symbols(b);\n\
    \    const int n = int(first.size()), m = int(second.size());\n    std::vector<std::vector<int>>\
    \ dp(n + 1, std::vector<int>(m + 1));\n    for (int j = 0; j <= m; j++) dp[0][j]\
    \ = j;\n    for (int i = 1; i <= n; i++) {\n        dp[i][0] = i;\n        for\
    \ (int j = 1; j <= m; j++) {\n            const int substitution = dp[i - 1][j\
    \ - 1] + (first[i - 1] == second[j - 1] ? 0 : 1);\n            dp[i][j] = std::min({dp[i\
    \ - 1][j] + 1, dp[i][j - 1] + 1, substitution});\n        }\n    }\n    return\
    \ dp;\n}\n\n// Returns the minimum number of insertions, deletions, and substitutions\n\
    // needed to transform first into second.\ntemplate <class Sequence1, class Sequence2>\n\
    int levenshtein_distance(const Sequence1& a, const Sequence2& b) {\n    const\
    \ auto& first = detail::symbols(a);\n    const auto& second = detail::symbols(b);\n\
    \    using A = std::remove_cvref_t<decltype(first[0])>;\n    using B = std::remove_cvref_t<decltype(second[0])>;\n\
    \    if constexpr (std::is_same_v<A, B> && std::is_integral_v<A> && sizeof(A)\
    \ == 1) {\n        if (first.size() < second.size()) {\n            return levenshtein_distance_detail::byte_distance(second,\
    \ first);\n        }\n        return levenshtein_distance_detail::byte_distance(first,\
    \ second);\n    }\n    if (first.size() < second.size()) {\n        return levenshtein_distance_detail::solve(second,\
    \ first);\n    }\n    return levenshtein_distance_detail::solve(first, second);\n\
    }\n\n// Returns the exact distance when it is at most max_distance, and\n// max_distance\
    \ + 1 otherwise.\ntemplate <class Sequence1, class Sequence2>\nint levenshtein_distance(const\
    \ Sequence1& a, const Sequence2& b,\n                         int max_distance)\
    \ {\n    assert(0 <= max_distance);\n    const auto& first = detail::symbols(a);\n\
    \    const auto& second = detail::symbols(b);\n    if (first.size() < second.size())\
    \ {\n        return levenshtein_distance_detail::solve_bounded(second, first,\
    \ max_distance);\n    }\n    return levenshtein_distance_detail::solve_bounded(first,\
    \ second, max_distance);\n}\n\nstruct LevenshteinEdit {\n    enum class Type {\
    \ Insert, Erase, Replace };\n    Type type;\n    int i, j;  // Prefix lengths\
    \ consumed in the original source and target.\n};\n\ntemplate <class A, class\
    \ B>\nstd::vector<LevenshteinEdit> levenshtein_edit_script(const A& first, const\
    \ B& second) {\n    const auto& a = detail::symbols(first);\n    const auto& b\
    \ = detail::symbols(second);\n    using Type = LevenshteinEdit::Type;\n    std::vector<LevenshteinEdit>\
    \ edits;\n    int i = 0, j = 0;\n    auto gaps = [&](int x, int y) {\n       \
    \ while (i < x) edits.push_back({Type::Erase, i++, j});\n        while (j < y)\
    \ edits.push_back({Type::Insert, i, j++});\n    };\n    detail::hirschberg<true>(int(a.size()),\
    \ int(b.size()),\n        [&](int x, int y) { return a[x] == b[y]; },\n      \
    \  [&](int x, int y) {\n            gaps(x, y);\n            if (!(a[x] == b[y]))\
    \ edits.push_back({Type::Replace, x, y});\n            ++i;\n            ++j;\n\
    \        });\n    gaps(int(a.size()), int(b.size()));\n    return edits;\n}\n\n\
    }  // namespace string\n}  // namespace m1une\n\n#endif  // M1UNE_STRING_LEVENSHTEIN_DISTANCE_HPP\n"
  dependsOn:
  - string/detail/hirschberg.hpp
  - string/detail/symbols.hpp
  isVerificationFile: false
  path: string/levenshtein_distance.hpp
  requiredBy:
  - string/all.hpp
  timestamp: '2026-12-25 01:10:31+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/string/string_algorithms.test.cpp
  - verify/string/levenshtein_distance.test.cpp
documentation_of: string/levenshtein_distance.hpp
layout: document
title: Levenshtein Distance
---

## Overview

`levenshtein_distance(first, second)` returns the minimum number of single-element
edits needed to transform one sequence into the other. Each insertion, deletion,
or substitution costs one.

The function works with indexable sequences such as `std::string` and
`std::vector<int>`. Both sequences must provide `size()` and equality-comparable
elements.

## Function

```cpp
template <class Sequence1, class Sequence2>
int levenshtein_distance(
    const Sequence1& first,
    const Sequence2& second);

template <class Sequence1, class Sequence2>
int levenshtein_distance(
    const Sequence1& first,
    const Sequence2& second,
    int max_distance);
```

| Function | Description | Complexity |
| --- | --- | --- |
| `template <class Sequence1, class Sequence2> std::vector<std::vector<int>> levenshtein_distance_dp(const Sequence1& a, const Sequence2& b)` | Returns edit distances for all prefix pairs. | $O(NM)$ time and memory. |
| `levenshtein_distance(first, second)` | Returns the unit-cost edit distance. | For bytes, $O(\sigma+LS/w)$ time and $O(\sigma+DS/w)$ space. Otherwise $O(NM)$ time and $O(S)$ space. |
| `levenshtein_distance(first, second, max_distance)` | Returns the distance if it is at most $K$ and $K+1$ otherwise. | $O(K(N+M))$ time for $K>0$ and $O(\min(N,M,K))$ memory. |

Let $L=\max(N,M)$ and $S=\min(N,M)$. When both sequences have the same
one-byte integral element type, the unbounded distance uses Myers'
bit-vector algorithm. It packs $w=64$ differences per word. Even for two
one-byte inputs it initializes a lookup table of $\sigma=256$ integers
(1 KiB with 32-bit `int`). Each of the $D$ distinct bytes in the shorter
sequence gets one mask. Absent bytes share a zero mask. An empty input
skips the table, as do the bounded overload and ordinary row DP.
Mixed element types and other equality-comparable values use row DP.

Empty sequences are supported. In particular, the distance from an empty
sequence to a sequence of length $N$ is $N$.

Use the bounded overload when only distances up to `max_distance` matter, or
when the distance is known to be at most that value. It evaluates only the
width-$2K+1$ diagonal band that can contain an edit sequence of at most $K$
operations. `max_distance` must be nonnegative. For $K=0$, the algorithm
checks equality in $O(N+M)$ time and $O(1)$ space.

## Prefix queries

The full table is available on request. Entry `dp[i][j]` compares `a[0,i)`
and `b[0,j)`. Row zero contains the insertion costs and column zero the
deletion costs. The distance-only overloads keep their compact working rows.

<!-- verify-run -->
```cpp
#include "string/levenshtein_distance.hpp"
#include <cassert>

int main() {
    auto dp = m1une::string::levenshtein_distance_dp("kitten", "sitting");
    assert(dp[0][3] == 3 && dp[3][3] == 1 && dp[6][7] == 3);
}
```

## Example

```cpp
#include "string/levenshtein_distance.hpp"

#include <iostream>
#include <string>

int main() {
    std::string first = "kitten";
    std::string second = "sitting";

    std::cout << m1une::string::levenshtein_distance(first, second, 3) << "\n";
    // 3: substitute k -> s, substitute e -> i, then insert g.
}
```

## Restoring the edits

Use Hirschberg with unit insertion, deletion and replacement costs. Equal symbols are skipped. Each `LevenshteinEdit` stores a `Type` and the lengths `i, j` of the original input and target prefixes consumed before this edit. Apply edits in order at position `j` of the current sequence. Insert and replace use `second[j]`. Erase and replace consume `first[i]`.

Working memory is $O(\min(N,M) + \log(N+M))$ beyond the returned edits. Distance-only queries never construct this script.

| Signature | Behavior | Time |
| --- | --- | --- |
| `std::vector<LevenshteinEdit> levenshtein_edit_script(const A& first, const B& second)` | Return one optimal sequence of edits, without unchanged positions. | $O(NM)$ |

<!-- verify-run -->
```cpp
#include "string/levenshtein_distance.hpp"
#include <cassert>
#include <string>
int main() {
    using namespace m1une::string;
    using Type = LevenshteinEdit::Type;
    std::string s = "kitten", t = "sitting";
    auto edits = levenshtein_edit_script(s, t);
    for (auto [type, i, j] : edits) {
        if (type == Type::Erase) s.erase(j, 1);
        if (type == Type::Insert) s.insert(j, 1, t[j]);
        if (type == Type::Replace) s[j] = t[j];
    }
    assert(s == t && edits.size() == 3);
}
```
