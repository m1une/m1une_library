---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: ds/range_query/linear_rmq.hpp
    title: Linear RMQ
  - icon: ':heavy_check_mark:'
    path: graph/tree/common_interval_decomposition_tree.hpp
    title: Common Interval Decomposition Tree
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
    PROBLEM: https://judge.yosupo.jp/problem/common_interval_decomposition_tree
    links:
    - https://judge.yosupo.jp/problem/common_interval_decomposition_tree
  bundledCode: "#line 1 \"verify/graph/tree/common_interval_decomposition_tree.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/common_interval_decomposition_tree\"\
    \n\n#line 1 \"graph/tree/common_interval_decomposition_tree.hpp\"\n\n\n\n#include\
    \ <algorithm>\n#include <cassert>\n#include <utility>\n#include <vector>\n\n#line\
    \ 1 \"ds/range_query/linear_rmq.hpp\"\n\n\n\n#include <bit>\n#line 6 \"ds/range_query/linear_rmq.hpp\"\
    \n#include <limits>\n#line 9 \"ds/range_query/linear_rmq.hpp\"\n\nnamespace m1une::ds\
    \ {\n\ntemplate <class T>\nclass LinearRMQ {\n    std::vector<T> _values;\n  \
    \  std::vector<unsigned> _mask;\n    std::vector<std::vector<int>> _table;\n \
    \   int _width = 1;\n\n    // Candidates are passed in interval order. Keep the\
    \ first on ties.\n    int better(int a, int b) const {\n        return _values[b]\
    \ < _values[a] ? b : a;\n    }\n\n    // The stack at r contains exactly the suffix\
    \ minima of its block up to r.\n    int within(int base, int l, int r) const {\n\
    \        return base + std::countr_zero(_mask[r] & (~0u << (l - base)));\n   \
    \ }\n\n   public:\n    LinearRMQ() = default;\n\n    explicit LinearRMQ(std::vector<T>\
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
    \n\n#line 10 \"graph/tree/common_interval_decomposition_tree.hpp\"\n\nnamespace\
    \ m1une::tree {\n\n// Strong intervals of a permutation, ordered by inclusion.\n\
    struct CommonIntervalDecompositionTree {\n    enum class Kind { Leaf, Increasing,\
    \ Decreasing, Prime };\n\n    struct Node {\n        int l, r;    // Positions\
    \ [l, r).\n        int lo, hi;  // Values [lo, hi).\n        Kind kind;\n    \
    \    int parent = -1;\n        std::vector<int> children = {};\n\n        bool\
    \ is_linear() const { return kind != Kind::Prime; }\n    };\n\n    int root =\
    \ -1;\n    std::vector<Node> nodes;\n    std::vector<int> leaf;\n\n    CommonIntervalDecompositionTree()\
    \ = default;\n    explicit CommonIntervalDecompositionTree(const std::vector<int>&\
    \ p) {\n        build(p);\n    }\n\n    int size() const { return int(nodes.size());\
    \ }\n    bool empty() const { return nodes.empty(); }\n\n    long long count_common_intervals()\
    \ const {\n        long long total = 0;\n        for (const auto& node : nodes)\
    \ {\n            const long long k = node.children.size();\n            total\
    \ += k && node.is_linear() ? k * (k - 1) / 2 : 1;\n        }\n        return total;\n\
    \    }\n\n    // Emit an interval at its smallest enclosing strong node.\n   \
    \ template <class F>\n    void for_each_common_interval(F f) const {\n       \
    \ for (const auto& node : nodes) {\n            const auto& children = node.children;\n\
    \            if (children.empty() || !node.is_linear()) {\n                f(node.l,\
    \ node.r);\n                continue;\n            }\n            const int k\
    \ = int(children.size());\n            for (int i = 0; i < k; ++i) {\n       \
    \         for (int j = i + 1; j < k; ++j) {\n                    f(nodes[children[i]].l,\
    \ nodes[children[j]].r);\n                }\n            }\n        }\n    }\n\
    \n    void build(const std::vector<int>& p) {\n        assert(p.size() <= (1u\
    \ << 29));\n        const int n = int(p.size());\n        root = -1;\n       \
    \ nodes.clear();\n        leaf.resize(n);\n        if (n == 0) return;\n     \
    \   nodes.reserve(2 * n - 1);\n        std::vector<int> inverse(n, -1);\n    \
    \    for (int i = 0; i < n; ++i) {\n            assert(0 <= p[i] && p[i] < n &&\
    \ inverse[p[i]] == -1);\n            inverse[p[i]] = i;\n        }\n        ds::LinearRMQ<int>\
    \ first_pos(inverse);\n        for (int& x : inverse) x = -x;\n        ds::LinearRMQ<int>\
    \ last_pos(std::move(inverse));\n\n        // Crossing a gap between two adjacent\
    \ values forces every value\n        // between them to occur inside the interval.\
    \ Their union over the\n        // gaps is exactly the value span of the interval.\n\
    \        struct Candidate {\n            int start;\n            int required;\
    \  // Rightmost position forced up to the next start.\n        };\n        std::vector<Candidate>\
    \ candidates;\n        std::vector<int> forest;\n        for (int i = 0; i < n;\
    \ ++i) {\n            if (i) {\n                auto [lo, hi] = std::minmax(p[i\
    \ - 1], p[i]);\n                int first = first_pos.prod(lo, hi + 1);\n    \
    \            int required = -last_pos.prod(lo, hi + 1);\n                // A\
    \ start after first can never work again. Carry its\n                // pending\
    \ right boundary into the preceding group.\n                while (!candidates.empty()\
    \ && candidates.back().start > first) {\n                    required = std::max(required,\
    \ candidates.back().required);\n                    candidates.pop_back();\n \
    \               }\n                assert(!candidates.empty());\n            \
    \    auto& top = candidates.back();\n                top.required = std::max(top.required,\
    \ required);\n            }\n            int cur = leaf[i] = size();\n       \
    \     nodes.push_back({i, i + 1, p[i], p[i] + 1, Kind::Leaf});\n            while\
    \ (!forest.empty()) {\n                const int prev = forest.back();\n     \
    \           Node& a = nodes[prev];\n                const Node& b = nodes[cur];\n\
    \                if (a.hi == b.lo || b.hi == a.lo) {\n                    // Flatten\
    \ consecutive joins of the same direction.\n                    const Kind kind\
    \ = a.hi == b.lo ? Kind::Increasing : Kind::Decreasing;\n                    forest.pop_back();\n\
    \                    const int lo = std::min(a.lo, b.lo), hi = std::max(a.hi,\
    \ b.hi);\n                    if (a.kind == kind) {\n                        a.r\
    \ = b.r;\n                        a.lo = lo;\n                        a.hi = hi;\n\
    \                        a.children.push_back(cur);\n                        nodes[cur].parent\
    \ = prev;\n                        cur = prev;\n                    } else {\n\
    \                        const int id = size();\n                        nodes.push_back({a.l,\
    \ b.r, lo, hi, kind, -1, {prev, cur}});\n                        nodes[prev].parent\
    \ = nodes[cur].parent = id;\n                        cur = id;\n             \
    \       }\n                    continue;\n                }\n\n              \
    \  // The shortest longer common suffix must take whole blocks.\n            \
    \    // A cut inside a block would give a shorter common suffix.\n           \
    \     // Starts swallowed by a completed block have no pending\n             \
    \   // requirements. If the latest start needs a future point,\n             \
    \   // every earlier start needs that point as well.\n                while (!candidates.empty()\
    \ && candidates.back().start >= b.l) {\n                    candidates.pop_back();\n\
    \                }\n                if (candidates.empty() || candidates.back().required\
    \ > i) break;\n                const int l = candidates.back().start;\n      \
    \          int first = int(forest.size());\n                int lo = b.lo, hi\
    \ = b.hi;\n                while (first > 0 && nodes[forest[first - 1]].l >= l)\
    \ {\n                    const auto& child = nodes[forest[--first]];\n       \
    \             lo = std::min(lo, child.lo);\n                    hi = std::max(hi,\
    \ child.hi);\n                }\n                assert(first < int(forest.size())\
    \ && nodes[forest[first]].l == l);\n                const int id = size();\n \
    \               nodes.push_back({l, i + 1, lo, hi, Kind::Prime});\n          \
    \      auto& children = nodes[id].children;\n                children.reserve(forest.size()\
    \ - first + 1);\n                children.insert(children.end(), forest.begin()\
    \ + first, forest.end());\n                children.push_back(cur);\n        \
    \        for (int x : children) nodes[x].parent = id;\n                forest.resize(first);\n\
    \                cur = id;\n            }\n            int start = nodes[cur].l;\n\
    \            while (!candidates.empty() && candidates.back().start >= start) {\n\
    \                candidates.pop_back();\n            }\n            candidates.push_back({start,\
    \ i});\n            forest.push_back(cur);\n        }\n        assert(forest.size()\
    \ == 1);\n        root = forest.front();\n    }\n};\n\n// Independent snapshot.\
    \ Gap i separates positions i and i + 1.\n// The widest node owning a gap in [l,\
    \ r - 1) is the LCA of the endpoint\n// leaves. First and last ties identify the\
    \ two outermost children touched.\nclass CommonIntervalIndex {\n    int _n;\n\
    \    std::vector<std::pair<int, int>> _bounds;\n    m1une::ds::LinearRMQ<int>\
    \ _first, _last;\n\n   public:\n    explicit CommonIntervalIndex(const CommonIntervalDecompositionTree&\
    \ tree)\n        : _n(int(tree.leaf.size())), _bounds(_n ? _n - 1 : 0) {\n   \
    \     std::vector<int> score(_bounds.size());\n        for (const auto& node :\
    \ tree.nodes) {\n            const auto& ch = node.children;\n            for\
    \ (int i = 1; i < int(ch.size()); ++i) {\n                const auto& a = tree.nodes[ch[i\
    \ - 1]];\n                const auto& b = tree.nodes[ch[i]];\n               \
    \ const int gap = a.r - 1;\n                score[gap] = node.l - node.r;\n  \
    \              _bounds[gap] = node.is_linear() ? std::pair{a.l, b.r} : std::pair{node.l,\
    \ node.r};\n            }\n        }\n        _first = m1une::ds::LinearRMQ<int>(score);\n\
    \        std::reverse(score.begin(), score.end());\n        _last = m1une::ds::LinearRMQ<int>(std::move(score));\n\
    \    }\n\n    int size() const { return _n; }\n\n    std::pair<int, int> min_common_interval(int\
    \ l, int r) const {\n        assert(0 <= l && l < r && r <= _n);\n        if (r\
    \ == l + 1) return {l, r};\n        const int a = _first.argmin(l, r - 1);\n \
    \       const int b = _n - 2 - _last.argmin(_n - r, _n - 1 - l);\n        return\
    \ {_bounds[a].first, _bounds[b].second};\n    }\n\n    bool is_common_interval(int\
    \ l, int r) const {\n        assert(0 <= l && l <= r && r <= _n);\n        return\
    \ l < r && min_common_interval(l, r) == std::pair{l, r};\n    }\n};\n\n}  // namespace\
    \ m1une::tree\n\n\n#line 1 \"utilities/fast_io.hpp\"\n\n\n\n#line 5 \"utilities/fast_io.hpp\"\
    \n#include <array>\n#include <cerrno>\n#include <charconv>\n#include <cstddef>\n\
    #include <cstdio>\n#include <cstdlib>\n#include <cstdint>\n#include <cstring>\n\
    #include <iterator>\n#include <string>\n#include <sys/stat.h>\n#include <type_traits>\n\
    #line 18 \"utilities/fast_io.hpp\"\n#include <unistd.h>\n#line 20 \"utilities/fast_io.hpp\"\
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
    \ m1une\n\n\n#line 5 \"verify/graph/tree/common_interval_decomposition_tree.test.cpp\"\
    \n\n#line 8 \"verify/graph/tree/common_interval_decomposition_tree.test.cpp\"\n\
    #include <numeric>\n#include <random>\n#line 12 \"verify/graph/tree/common_interval_decomposition_tree.test.cpp\"\
    \n\nusing Tree = m1une::tree::CommonIntervalDecompositionTree;\n\nvoid check(const\
    \ std::vector<int>& p) {\n    const int n = int(p.size());\n    Tree tree(p);\n\
    \    assert(tree.root >= 0 && tree.size() <= 2 * n - 1);\n    std::vector<std::pair<int,\
    \ int>> intervals;\n    for (int l = 0; l < n; ++l) {\n        int lo = n, hi\
    \ = -1;\n        for (int r = l; r < n; ++r) {\n            lo = std::min(lo,\
    \ p[r]);\n            hi = std::max(hi, p[r]);\n            if (hi - lo == r -\
    \ l) intervals.emplace_back(l, r + 1);\n        }\n    }\n    assert(tree.count_common_intervals()\
    \ == static_cast<long long>(intervals.size()));\n    std::vector<std::pair<int,\
    \ int>> listed;\n    tree.for_each_common_interval([&](int l, int r) { listed.emplace_back(l,\
    \ r); });\n    std::sort(listed.begin(), listed.end());\n    assert(listed ==\
    \ intervals);\n    m1une::tree::CommonIntervalIndex index(tree);\n    assert(index.size()\
    \ == n);\n    for (int l = 0; l < n; ++l) {\n        assert(!index.is_common_interval(l,\
    \ l));\n        for (int r = l + 1; r <= n; ++r) {\n            std::pair<int,\
    \ int> best{0, n};\n            for (auto [a, b] : intervals) {\n            \
    \    if (a <= l && r <= b && b - a < best.second - best.first) best = {a, b};\n\
    \            }\n            assert(index.min_common_interval(l, r) == best);\n\
    \            assert(index.is_common_interval(l, r) == (best == std::pair(l, r)));\n\
    \        }\n    }\n    std::vector<std::pair<int, int>> strong, actual;\n    for\
    \ (auto [l, r] : intervals) {\n        bool ok = true;\n        for (auto [a,\
    \ b] : intervals) {\n            if ((a < l && l < b && b < r) || (l < a && a\
    \ < r && r < b)) ok = false;\n        }\n        if (ok) strong.emplace_back(l,\
    \ r);\n    }\n    for (int i = 0; i < tree.size(); ++i) {\n        const auto&\
    \ v = tree.nodes[i];\n        actual.emplace_back(v.l, v.r);\n        assert((v.parent\
    \ == -1) == (tree.root == i));\n        const auto [lo, hi] = std::minmax_element(p.begin()\
    \ + v.l, p.begin() + v.r);\n        assert(*lo == v.lo && *hi + 1 == v.hi);\n\
    \        if (v.r - v.l == 1) {\n            assert(v.kind == Tree::Kind::Leaf\
    \ && v.children.empty() && tree.leaf[v.l] == i);\n            continue;\n    \
    \    }\n        int pos = v.l, last = -1;\n        bool inc = true, dec = true;\n\
    \        for (int x : v.children) {\n            const auto& child = tree.nodes[x];\n\
    \            assert(child.l == pos && child.parent == i);\n            if (last\
    \ != -1) {\n                inc &= tree.nodes[last].hi == child.lo;\n        \
    \        dec &= tree.nodes[last].lo == child.hi;\n            }\n            last\
    \ = x;\n            pos = child.r;\n        }\n        assert(pos == v.r && v.children.size()\
    \ >= 2);\n        assert(v.kind == (inc ? Tree::Kind::Increasing : dec ? Tree::Kind::Decreasing\
    \ : Tree::Kind::Prime));\n    }\n    std::sort(actual.begin(), actual.end());\n\
    \    assert(actual == strong);\n}\n\nint main() {\n    Tree empty;\n    empty.build({0});\n\
    \    m1une::tree::CommonIntervalIndex snapshot(empty);\n    empty.build({});\n\
    \    assert(snapshot.is_common_interval(0, 1));\n    assert(!m1une::tree::CommonIntervalIndex(empty).is_common_interval(0,\
    \ 0));\n    assert(empty.empty() && empty.root == -1 && empty.leaf.empty());\n\
    \    std::mt19937 rng(9124);\n    for (int n = 1; n <= 16; ++n) {\n        std::vector<int>\
    \ p(n);\n        std::iota(p.begin(), p.end(), 0);\n        if (n <= 7) {\n  \
    \          do { check(p); } while (std::next_permutation(p.begin(), p.end()));\n\
    \        } else {\n            for (int k = 0; k < 60; ++k) {\n              \
    \  std::shuffle(p.begin(), p.end(), rng);\n                check(p);\n       \
    \     }\n        }\n    }\n    m1une::utilities::FastInput in;\n    m1une::utilities::FastOutput\
    \ out;\n    int n;\n    if (!in.read(n)) return 0;\n    std::vector<int> p(n);\n\
    \    in.read(p);\n    Tree tree(p);\n    if (n >= 100000 && std::is_sorted(p.begin(),\
    \ p.end())) {\n        assert(tree.count_common_intervals() == 1LL * n * (n +\
    \ 1) / 2);\n    }\n    out.println(tree.size());\n    std::vector<std::pair<int,\
    \ int>> stack;\n    stack.emplace_back(tree.root, -1);\n    int next = 0;\n  \
    \  while (!stack.empty()) {\n        auto [id, parent] = stack.back();\n     \
    \   stack.pop_back();\n        const auto& node = tree.nodes[id];\n        out.println(parent,\
    \ node.l, node.r - 1, node.is_linear() ? \"linear\" : \"prime\");\n        for\
    \ (auto it = node.children.rbegin(); it != node.children.rend(); ++it) {\n   \
    \         stack.emplace_back(*it, next);\n        }\n        ++next;\n    }\n\
    }\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/common_interval_decomposition_tree\"\
    \n\n#include \"../../../graph/tree/common_interval_decomposition_tree.hpp\"\n\
    #include \"../../../utilities/fast_io.hpp\"\n\n#include <algorithm>\n#include\
    \ <cassert>\n#include <numeric>\n#include <random>\n#include <utility>\n#include\
    \ <vector>\n\nusing Tree = m1une::tree::CommonIntervalDecompositionTree;\n\nvoid\
    \ check(const std::vector<int>& p) {\n    const int n = int(p.size());\n    Tree\
    \ tree(p);\n    assert(tree.root >= 0 && tree.size() <= 2 * n - 1);\n    std::vector<std::pair<int,\
    \ int>> intervals;\n    for (int l = 0; l < n; ++l) {\n        int lo = n, hi\
    \ = -1;\n        for (int r = l; r < n; ++r) {\n            lo = std::min(lo,\
    \ p[r]);\n            hi = std::max(hi, p[r]);\n            if (hi - lo == r -\
    \ l) intervals.emplace_back(l, r + 1);\n        }\n    }\n    assert(tree.count_common_intervals()\
    \ == static_cast<long long>(intervals.size()));\n    std::vector<std::pair<int,\
    \ int>> listed;\n    tree.for_each_common_interval([&](int l, int r) { listed.emplace_back(l,\
    \ r); });\n    std::sort(listed.begin(), listed.end());\n    assert(listed ==\
    \ intervals);\n    m1une::tree::CommonIntervalIndex index(tree);\n    assert(index.size()\
    \ == n);\n    for (int l = 0; l < n; ++l) {\n        assert(!index.is_common_interval(l,\
    \ l));\n        for (int r = l + 1; r <= n; ++r) {\n            std::pair<int,\
    \ int> best{0, n};\n            for (auto [a, b] : intervals) {\n            \
    \    if (a <= l && r <= b && b - a < best.second - best.first) best = {a, b};\n\
    \            }\n            assert(index.min_common_interval(l, r) == best);\n\
    \            assert(index.is_common_interval(l, r) == (best == std::pair(l, r)));\n\
    \        }\n    }\n    std::vector<std::pair<int, int>> strong, actual;\n    for\
    \ (auto [l, r] : intervals) {\n        bool ok = true;\n        for (auto [a,\
    \ b] : intervals) {\n            if ((a < l && l < b && b < r) || (l < a && a\
    \ < r && r < b)) ok = false;\n        }\n        if (ok) strong.emplace_back(l,\
    \ r);\n    }\n    for (int i = 0; i < tree.size(); ++i) {\n        const auto&\
    \ v = tree.nodes[i];\n        actual.emplace_back(v.l, v.r);\n        assert((v.parent\
    \ == -1) == (tree.root == i));\n        const auto [lo, hi] = std::minmax_element(p.begin()\
    \ + v.l, p.begin() + v.r);\n        assert(*lo == v.lo && *hi + 1 == v.hi);\n\
    \        if (v.r - v.l == 1) {\n            assert(v.kind == Tree::Kind::Leaf\
    \ && v.children.empty() && tree.leaf[v.l] == i);\n            continue;\n    \
    \    }\n        int pos = v.l, last = -1;\n        bool inc = true, dec = true;\n\
    \        for (int x : v.children) {\n            const auto& child = tree.nodes[x];\n\
    \            assert(child.l == pos && child.parent == i);\n            if (last\
    \ != -1) {\n                inc &= tree.nodes[last].hi == child.lo;\n        \
    \        dec &= tree.nodes[last].lo == child.hi;\n            }\n            last\
    \ = x;\n            pos = child.r;\n        }\n        assert(pos == v.r && v.children.size()\
    \ >= 2);\n        assert(v.kind == (inc ? Tree::Kind::Increasing : dec ? Tree::Kind::Decreasing\
    \ : Tree::Kind::Prime));\n    }\n    std::sort(actual.begin(), actual.end());\n\
    \    assert(actual == strong);\n}\n\nint main() {\n    Tree empty;\n    empty.build({0});\n\
    \    m1une::tree::CommonIntervalIndex snapshot(empty);\n    empty.build({});\n\
    \    assert(snapshot.is_common_interval(0, 1));\n    assert(!m1une::tree::CommonIntervalIndex(empty).is_common_interval(0,\
    \ 0));\n    assert(empty.empty() && empty.root == -1 && empty.leaf.empty());\n\
    \    std::mt19937 rng(9124);\n    for (int n = 1; n <= 16; ++n) {\n        std::vector<int>\
    \ p(n);\n        std::iota(p.begin(), p.end(), 0);\n        if (n <= 7) {\n  \
    \          do { check(p); } while (std::next_permutation(p.begin(), p.end()));\n\
    \        } else {\n            for (int k = 0; k < 60; ++k) {\n              \
    \  std::shuffle(p.begin(), p.end(), rng);\n                check(p);\n       \
    \     }\n        }\n    }\n    m1une::utilities::FastInput in;\n    m1une::utilities::FastOutput\
    \ out;\n    int n;\n    if (!in.read(n)) return 0;\n    std::vector<int> p(n);\n\
    \    in.read(p);\n    Tree tree(p);\n    if (n >= 100000 && std::is_sorted(p.begin(),\
    \ p.end())) {\n        assert(tree.count_common_intervals() == 1LL * n * (n +\
    \ 1) / 2);\n    }\n    out.println(tree.size());\n    std::vector<std::pair<int,\
    \ int>> stack;\n    stack.emplace_back(tree.root, -1);\n    int next = 0;\n  \
    \  while (!stack.empty()) {\n        auto [id, parent] = stack.back();\n     \
    \   stack.pop_back();\n        const auto& node = tree.nodes[id];\n        out.println(parent,\
    \ node.l, node.r - 1, node.is_linear() ? \"linear\" : \"prime\");\n        for\
    \ (auto it = node.children.rbegin(); it != node.children.rend(); ++it) {\n   \
    \         stack.emplace_back(*it, next);\n        }\n        ++next;\n    }\n\
    }\n"
  dependsOn:
  - graph/tree/common_interval_decomposition_tree.hpp
  - ds/range_query/linear_rmq.hpp
  - utilities/fast_io.hpp
  isVerificationFile: true
  path: verify/graph/tree/common_interval_decomposition_tree.test.cpp
  requiredBy: []
  timestamp: '2026-12-25 01:10:31+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/graph/tree/common_interval_decomposition_tree.test.cpp
layout: document
redirect_from:
- /verify/verify/graph/tree/common_interval_decomposition_tree.test.cpp
- /verify/verify/graph/tree/common_interval_decomposition_tree.test.cpp.html
title: verify/graph/tree/common_interval_decomposition_tree.test.cpp
---
