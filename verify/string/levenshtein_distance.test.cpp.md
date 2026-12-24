---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: string/detail/hirschberg.hpp
    title: string/detail/hirschberg.hpp
  - icon: ':heavy_check_mark:'
    path: string/detail/symbols.hpp
    title: string/detail/symbols.hpp
  - icon: ':heavy_check_mark:'
    path: string/levenshtein_distance.hpp
    title: Levenshtein Distance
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
    PROBLEM: https://onlinejudge.u-aizu.ac.jp/problems/DPL_1_E
    links:
    - https://onlinejudge.u-aizu.ac.jp/problems/DPL_1_E
  bundledCode: "#line 1 \"verify/string/levenshtein_distance.test.cpp\"\n#define PROBLEM\
    \ \"https://onlinejudge.u-aizu.ac.jp/problems/DPL_1_E\"\n\n#line 1 \"string/levenshtein_distance.hpp\"\
    \n\n\n\n#include <algorithm>\n#include <cassert>\n#include <cstdint>\n#include\
    \ <type_traits>\n#include <vector>\n\n#line 1 \"string/detail/hirschberg.hpp\"\
    \n\n\n\n#line 5 \"string/detail/hirschberg.hpp\"\n#include <cstddef>\n#line 8\
    \ \"string/detail/hirschberg.hpp\"\n\nnamespace m1une::string::detail {\n\n//\
    \ Compute just the final row, overwriting a reusable buffer.\ntemplate <bool Edit,\
    \ class Equal>\nvoid alignment_row(std::vector<int>& dp, int h, int w, Equal equal)\
    \ {\n    for (int j = 0; j <= w; ++j) dp[j] = Edit ? j : 0;\n    for (int i =\
    \ 0; i < h; ++i) {\n        int diag = dp[0];\n        if constexpr (Edit) ++dp[0];\n\
    \        for (int j = 0; j < w; ++j) {\n            int up = dp[j + 1];\n    \
    \        if (equal(i, j)) dp[j + 1] = diag + !Edit;\n            else if constexpr\
    \ (Edit) dp[j + 1] = 1 + std::min({diag, up, dp[j]});\n            else dp[j +\
    \ 1] = std::max(up, dp[j]);\n            diag = up;\n        }\n    }\n}\n\n//\
    \ Enumerate diagonal steps of one optimal alignment in increasing order.\n// Reuse\
    \ both rows throughout the recursion, including on unbalanced splits.\ntemplate\
    \ <bool Edit, class Equal, class Emit, class FastRow = std::nullptr_t>\nvoid hirschberg(int\
    \ n, int m, Equal equal, Emit emit, FastRow fast_row = nullptr) {\n    const bool\
    \ flip = n < m;\n    if (flip) std::swap(n, m);\n    if (!m) return;\n    auto\
    \ same = [&](int i, int j) { return flip ? equal(j, i) : equal(i, j); };\n   \
    \ auto diagonal = [&](int i, int j) {\n        if (flip) emit(j, i);\n       \
    \ else emit(i, j);\n    };\n    std::vector<int> front(m + 1), back(m + 1);\n\
    \    auto row = [&](std::vector<int>& dp, int i0, int j0, int h, int w, int step)\
    \ {\n        if constexpr (!std::is_same_v<FastRow, std::nullptr_t>) {\n     \
    \       if (fast_row(dp, i0, j0, h, w, step)) return;\n        }\n        alignment_row<Edit>(dp,\
    \ h, w, [&](int i, int j) {\n            return same(i0 + i * step, j0 + j * step);\n\
    \        });\n    };\n    auto solve = [&](auto& self, int i, int r, int j, int\
    \ t) -> void {\n        while (i < r && j < t && same(i, j)) diagonal(i++, j++);\n\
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
    \n\n#line 1 \"string/detail/symbols.hpp\"\n\n\n\n#line 5 \"string/detail/symbols.hpp\"\
    \n#include <string>\n#include <string_view>\n#line 8 \"string/detail/symbols.hpp\"\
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
    }  // namespace string\n}  // namespace m1une\n\n\n#line 4 \"verify/string/levenshtein_distance.test.cpp\"\
    \n\n#line 1 \"utilities/fast_io.hpp\"\n\n\n\n#line 5 \"utilities/fast_io.hpp\"\
    \n#include <array>\n#include <cerrno>\n#include <charconv>\n#line 9 \"utilities/fast_io.hpp\"\
    \n#include <cstdio>\n#include <cstdlib>\n#line 12 \"utilities/fast_io.hpp\"\n\
    #include <cstring>\n#include <iterator>\n#line 15 \"utilities/fast_io.hpp\"\n\
    #include <sys/stat.h>\n#line 17 \"utilities/fast_io.hpp\"\n#include <utility>\n\
    #include <unistd.h>\n#line 20 \"utilities/fast_io.hpp\"\n\nnamespace m1une {\n\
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
    \ m1une\n\n\n#line 9 \"verify/string/levenshtein_distance.test.cpp\"\n#include\
    \ <random>\n#line 12 \"verify/string/levenshtein_distance.test.cpp\"\n\nnamespace\
    \ {\n\ntemplate <class Sequence1, class Sequence2>\nint naive_distance(const Sequence1&\
    \ first, const Sequence2& second) {\n    int n = int(first.size());\n    int m\
    \ = int(second.size());\n    std::vector<std::vector<int>> dp(n + 1, std::vector<int>(m\
    \ + 1));\n    for (int i = 0; i <= n; i++) dp[i][0] = i;\n    for (int j = 0;\
    \ j <= m; j++) dp[0][j] = j;\n    for (int i = 1; i <= n; i++) {\n        for\
    \ (int j = 1; j <= m; j++) {\n            int substitution = dp[i - 1][j - 1]\
    \ + (first[i - 1] == second[j - 1] ? 0 : 1);\n            dp[i][j] = std::min({dp[i\
    \ - 1][j] + 1, dp[i][j - 1] + 1, substitution});\n        }\n    }\n    return\
    \ dp[n][m];\n}\n\ntemplate <class S>\nvoid check_script(S s, const S& t, int expected)\
    \ {\n    using Type = m1une::string::LevenshteinEdit::Type;\n    auto edits =\
    \ m1une::string::levenshtein_edit_script(s, t);\n    assert(int(edits.size())\
    \ == expected);\n    int x = 0, y = 0;\n    for (auto [type, i, j] : edits) {\n\
    \        assert(x <= i && y <= j && i - x == j - y);\n        if (type == Type::Erase)\
    \ s.erase(s.begin() + j);\n        if (type == Type::Insert) s.insert(s.begin()\
    \ + j, t[j]);\n        if (type == Type::Replace) s[j] = t[j];\n        x = i\
    \ + (type != Type::Insert);\n        y = j + (type != Type::Erase);\n    }\n \
    \   assert(s == t);\n}\n\nvoid test_edge_cases() {\n    std::mt19937 rng(319);\n\
    \    for (int n : {1, 63, 64, 65, 127, 128, 129}) {\n        for (int m : {63,\
    \ 64, 65, 131, 313}) {\n            std::string a(n, '\\0'), b(m, '\\0');\n  \
    \          for (int alphabet : {1, 2, 256}) {\n                for (auto& c :\
    \ a) c = char(rng() % alphabet);\n                for (auto& c : b) c = char(rng()\
    \ % alphabet);\n                a[0] = char(255);\n                int d = naive_distance(a,\
    \ b);\n                assert(m1une::string::levenshtein_distance(a, b) == d);\n\
    \                assert(m1une::string::levenshtein_distance(b, a) == d);\n   \
    \             assert(m1une::string::levenshtein_distance(a, b, d) == d);\n   \
    \             if (m == 65) check_script(a, b, d);\n            }\n        }\n\
    \    }\n    std::vector<signed char> a = {-1};\n    std::vector<unsigned char>\
    \ b = {255};\n    assert(m1une::string::levenshtein_distance(a, b) == 1);\n  \
    \  check_script(std::vector<int>{1, 2, 3}, std::vector<int>{3, 4}, 3);\n    check_script(std::string(\"\
    a\\0b\", 3), std::string(), 3);\n    check_script(std::string(), std::string(\"\
    abcd\"), 4);\n    using m1une::string::levenshtein_distance;\n    assert(levenshtein_distance(std::string(),\
    \ std::string()) == 0);\n    assert(levenshtein_distance(std::string(), std::string(\"\
    abc\")) == 3);\n    assert(levenshtein_distance(std::string(\"abc\"), std::string())\
    \ == 3);\n    assert(levenshtein_distance(std::string(\"kitten\"), std::string(\"\
    sitting\")) == 3);\n    assert(levenshtein_distance(std::string(\"kitten\"), std::string(\"\
    sitting\"), 3) == 3);\n    assert(levenshtein_distance(std::string(\"kitten\"\
    ), std::string(\"sitting\"), 2) == 3);\n    assert(levenshtein_distance(std::string(\"\
    flaw\"), std::string(\"lawn\")) == 2);\n    assert(levenshtein_distance(std::string(\"\
    same\"), std::string(\"same\"), 0) == 0);\n    assert(levenshtein_distance(std::string(\"\
    a\"), std::string(\"bbbb\"), 1) == 2);\n\n    std::vector<int> first = {1, 2,\
    \ 3};\n    std::vector<int> second = {1, 3, 4};\n    assert(levenshtein_distance(first,\
    \ second) == 2);\n    const auto dp = m1une::string::levenshtein_distance_dp(first,\
    \ second);\n    assert(dp[1][1] == 0 && dp[2][1] == 1 && dp[3][3] == 2);\n   \
    \ const auto literals = m1une::string::levenshtein_distance_dp(\"a\\0\", \"\"\
    );\n    assert(literals.size() == 3 && literals.back().size() == 1 && literals.back()[0]\
    \ == 2);\n\n    std::string long_first(100000, 'a');\n    std::string long_second\
    \ = long_first;\n    long_second.back() = 'b';\n    assert(levenshtein_distance(long_first,\
    \ long_second, 1) == 1);\n}\n\nvoid test_randomized() {\n    std::uint64_t state\
    \ = 123456789;\n    auto random = [&]() {\n        state ^= state << 7;\n    \
    \    state ^= state >> 9;\n        return state;\n    };\n\n    for (int trial\
    \ = 0; trial < 2000; trial++) {\n        int n = int(random() % 16);\n       \
    \ int m = int(random() % 16);\n        std::string first(n, 'a');\n        std::string\
    \ second(m, 'a');\n        for (char& value : first) value = char('a' + random()\
    \ % 4);\n        for (char& value : second) value = char('a' + random() % 4);\n\
    \n        const auto dp = m1une::string::levenshtein_distance_dp(first, second);\n\
    \        assert(int(dp.size()) == n + 1);\n        for (int i = 0; i <= n; i++)\
    \ {\n            assert(int(dp[i].size()) == m + 1);\n            for (int j =\
    \ 0; j <= m; j++) {\n                assert(dp[i][j] == m1une::string::levenshtein_distance(\n\
    \                    first.substr(0, i), second.substr(0, j)));\n            }\n\
    \        }\n        int expected = naive_distance(first, second);\n        check_script(first,\
    \ second, expected);\n        check_script(second, first, expected);\n       \
    \ assert(dp.back().back() == expected);\n        assert(m1une::string::levenshtein_distance(first,\
    \ second) == expected);\n        assert(m1une::string::levenshtein_distance(second,\
    \ first) == expected);\n        for (int max_distance = 0; max_distance <= 8;\
    \ max_distance++) {\n            [[maybe_unused]] int bounded_expected = std::min(expected,\
    \ max_distance + 1);\n            assert(m1une::string::levenshtein_distance(first,\
    \ second, max_distance) ==\n                   bounded_expected);\n          \
    \  assert(m1une::string::levenshtein_distance(second, first, max_distance) ==\n\
    \                   bounded_expected);\n        }\n    }\n}\n\n}  // namespace\n\
    \nint main() {\n    m1une::utilities::FastInput fast_input;\n    m1une::utilities::FastOutput\
    \ fast_output;\n\n    test_edge_cases();\n    test_randomized();\n\n    std::string\
    \ first, second;\n    fast_input >> first >> second;\n    check_script(first,\
    \ second, m1une::string::levenshtein_distance(first, second));\n    fast_output\
    \ << m1une::string::levenshtein_distance(first, second) << '\\n';\n}\n"
  code: "#define PROBLEM \"https://onlinejudge.u-aizu.ac.jp/problems/DPL_1_E\"\n\n\
    #include \"../../string/levenshtein_distance.hpp\"\n\n#include <algorithm>\n#include\
    \ <cassert>\n#include <cstdint>\n#include \"../../utilities/fast_io.hpp\"\n#include\
    \ <random>\n#include <string>\n#include <vector>\n\nnamespace {\n\ntemplate <class\
    \ Sequence1, class Sequence2>\nint naive_distance(const Sequence1& first, const\
    \ Sequence2& second) {\n    int n = int(first.size());\n    int m = int(second.size());\n\
    \    std::vector<std::vector<int>> dp(n + 1, std::vector<int>(m + 1));\n    for\
    \ (int i = 0; i <= n; i++) dp[i][0] = i;\n    for (int j = 0; j <= m; j++) dp[0][j]\
    \ = j;\n    for (int i = 1; i <= n; i++) {\n        for (int j = 1; j <= m; j++)\
    \ {\n            int substitution = dp[i - 1][j - 1] + (first[i - 1] == second[j\
    \ - 1] ? 0 : 1);\n            dp[i][j] = std::min({dp[i - 1][j] + 1, dp[i][j -\
    \ 1] + 1, substitution});\n        }\n    }\n    return dp[n][m];\n}\n\ntemplate\
    \ <class S>\nvoid check_script(S s, const S& t, int expected) {\n    using Type\
    \ = m1une::string::LevenshteinEdit::Type;\n    auto edits = m1une::string::levenshtein_edit_script(s,\
    \ t);\n    assert(int(edits.size()) == expected);\n    int x = 0, y = 0;\n   \
    \ for (auto [type, i, j] : edits) {\n        assert(x <= i && y <= j && i - x\
    \ == j - y);\n        if (type == Type::Erase) s.erase(s.begin() + j);\n     \
    \   if (type == Type::Insert) s.insert(s.begin() + j, t[j]);\n        if (type\
    \ == Type::Replace) s[j] = t[j];\n        x = i + (type != Type::Insert);\n  \
    \      y = j + (type != Type::Erase);\n    }\n    assert(s == t);\n}\n\nvoid test_edge_cases()\
    \ {\n    std::mt19937 rng(319);\n    for (int n : {1, 63, 64, 65, 127, 128, 129})\
    \ {\n        for (int m : {63, 64, 65, 131, 313}) {\n            std::string a(n,\
    \ '\\0'), b(m, '\\0');\n            for (int alphabet : {1, 2, 256}) {\n     \
    \           for (auto& c : a) c = char(rng() % alphabet);\n                for\
    \ (auto& c : b) c = char(rng() % alphabet);\n                a[0] = char(255);\n\
    \                int d = naive_distance(a, b);\n                assert(m1une::string::levenshtein_distance(a,\
    \ b) == d);\n                assert(m1une::string::levenshtein_distance(b, a)\
    \ == d);\n                assert(m1une::string::levenshtein_distance(a, b, d)\
    \ == d);\n                if (m == 65) check_script(a, b, d);\n            }\n\
    \        }\n    }\n    std::vector<signed char> a = {-1};\n    std::vector<unsigned\
    \ char> b = {255};\n    assert(m1une::string::levenshtein_distance(a, b) == 1);\n\
    \    check_script(std::vector<int>{1, 2, 3}, std::vector<int>{3, 4}, 3);\n   \
    \ check_script(std::string(\"a\\0b\", 3), std::string(), 3);\n    check_script(std::string(),\
    \ std::string(\"abcd\"), 4);\n    using m1une::string::levenshtein_distance;\n\
    \    assert(levenshtein_distance(std::string(), std::string()) == 0);\n    assert(levenshtein_distance(std::string(),\
    \ std::string(\"abc\")) == 3);\n    assert(levenshtein_distance(std::string(\"\
    abc\"), std::string()) == 3);\n    assert(levenshtein_distance(std::string(\"\
    kitten\"), std::string(\"sitting\")) == 3);\n    assert(levenshtein_distance(std::string(\"\
    kitten\"), std::string(\"sitting\"), 3) == 3);\n    assert(levenshtein_distance(std::string(\"\
    kitten\"), std::string(\"sitting\"), 2) == 3);\n    assert(levenshtein_distance(std::string(\"\
    flaw\"), std::string(\"lawn\")) == 2);\n    assert(levenshtein_distance(std::string(\"\
    same\"), std::string(\"same\"), 0) == 0);\n    assert(levenshtein_distance(std::string(\"\
    a\"), std::string(\"bbbb\"), 1) == 2);\n\n    std::vector<int> first = {1, 2,\
    \ 3};\n    std::vector<int> second = {1, 3, 4};\n    assert(levenshtein_distance(first,\
    \ second) == 2);\n    const auto dp = m1une::string::levenshtein_distance_dp(first,\
    \ second);\n    assert(dp[1][1] == 0 && dp[2][1] == 1 && dp[3][3] == 2);\n   \
    \ const auto literals = m1une::string::levenshtein_distance_dp(\"a\\0\", \"\"\
    );\n    assert(literals.size() == 3 && literals.back().size() == 1 && literals.back()[0]\
    \ == 2);\n\n    std::string long_first(100000, 'a');\n    std::string long_second\
    \ = long_first;\n    long_second.back() = 'b';\n    assert(levenshtein_distance(long_first,\
    \ long_second, 1) == 1);\n}\n\nvoid test_randomized() {\n    std::uint64_t state\
    \ = 123456789;\n    auto random = [&]() {\n        state ^= state << 7;\n    \
    \    state ^= state >> 9;\n        return state;\n    };\n\n    for (int trial\
    \ = 0; trial < 2000; trial++) {\n        int n = int(random() % 16);\n       \
    \ int m = int(random() % 16);\n        std::string first(n, 'a');\n        std::string\
    \ second(m, 'a');\n        for (char& value : first) value = char('a' + random()\
    \ % 4);\n        for (char& value : second) value = char('a' + random() % 4);\n\
    \n        const auto dp = m1une::string::levenshtein_distance_dp(first, second);\n\
    \        assert(int(dp.size()) == n + 1);\n        for (int i = 0; i <= n; i++)\
    \ {\n            assert(int(dp[i].size()) == m + 1);\n            for (int j =\
    \ 0; j <= m; j++) {\n                assert(dp[i][j] == m1une::string::levenshtein_distance(\n\
    \                    first.substr(0, i), second.substr(0, j)));\n            }\n\
    \        }\n        int expected = naive_distance(first, second);\n        check_script(first,\
    \ second, expected);\n        check_script(second, first, expected);\n       \
    \ assert(dp.back().back() == expected);\n        assert(m1une::string::levenshtein_distance(first,\
    \ second) == expected);\n        assert(m1une::string::levenshtein_distance(second,\
    \ first) == expected);\n        for (int max_distance = 0; max_distance <= 8;\
    \ max_distance++) {\n            [[maybe_unused]] int bounded_expected = std::min(expected,\
    \ max_distance + 1);\n            assert(m1une::string::levenshtein_distance(first,\
    \ second, max_distance) ==\n                   bounded_expected);\n          \
    \  assert(m1une::string::levenshtein_distance(second, first, max_distance) ==\n\
    \                   bounded_expected);\n        }\n    }\n}\n\n}  // namespace\n\
    \nint main() {\n    m1une::utilities::FastInput fast_input;\n    m1une::utilities::FastOutput\
    \ fast_output;\n\n    test_edge_cases();\n    test_randomized();\n\n    std::string\
    \ first, second;\n    fast_input >> first >> second;\n    check_script(first,\
    \ second, m1une::string::levenshtein_distance(first, second));\n    fast_output\
    \ << m1une::string::levenshtein_distance(first, second) << '\\n';\n}\n"
  dependsOn:
  - string/levenshtein_distance.hpp
  - string/detail/hirschberg.hpp
  - string/detail/symbols.hpp
  - utilities/fast_io.hpp
  isVerificationFile: true
  path: verify/string/levenshtein_distance.test.cpp
  requiredBy: []
  timestamp: '2026-12-25 01:10:31+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/string/levenshtein_distance.test.cpp
layout: document
redirect_from:
- /verify/verify/string/levenshtein_distance.test.cpp
- /verify/verify/string/levenshtein_distance.test.cpp.html
title: verify/string/levenshtein_distance.test.cpp
---
