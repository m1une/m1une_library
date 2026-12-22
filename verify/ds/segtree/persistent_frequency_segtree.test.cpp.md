---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: ds/detail/persistent_point_index.hpp
    title: ds/detail/persistent_point_index.hpp
  - icon: ':heavy_check_mark:'
    path: ds/segtree/dynamic_segtree_common.hpp
    title: ds/segtree/dynamic_segtree_common.hpp
  - icon: ':heavy_check_mark:'
    path: ds/segtree/persistent_frequency_segtree.hpp
    title: Persistent Frequency Segment Tree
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
    PROBLEM: https://judge.yosupo.jp/problem/range_kth_smallest
    links:
    - https://judge.yosupo.jp/problem/range_kth_smallest
  bundledCode: "#line 1 \"verify/ds/segtree/persistent_frequency_segtree.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/range_kth_smallest\"\n\n#line\
    \ 1 \"ds/segtree/persistent_frequency_segtree.hpp\"\n\n\n\n#include <cassert>\n\
    #include <limits>\n#include <vector>\n\n#line 1 \"ds/detail/persistent_point_index.hpp\"\
    \n\n\n\n#line 6 \"ds/detail/persistent_point_index.hpp\"\n\n#line 1 \"ds/segtree/dynamic_segtree_common.hpp\"\
    \n\n\n\n#include <algorithm>\n#include <bit>\n#line 7 \"ds/segtree/dynamic_segtree_common.hpp\"\
    \n#include <cstddef>\n#include <concepts>\n#line 10 \"ds/segtree/dynamic_segtree_common.hpp\"\
    \n#include <numeric>\n#include <type_traits>\n#include <utility>\n#line 14 \"\
    ds/segtree/dynamic_segtree_common.hpp\"\n\nnamespace m1une {\nnamespace ds {\n\
    namespace detail {\n\n// Keep integer node ids while growing without copying the\
    \ whole tree.\n// The first block grows on demand so even tiny trees stay inexpensive.\n\
    template <class Node>\nclass DynamicNodeStorage {\n    static constexpr std::size_t\
    \ block_size =\n        std::max<std::size_t>(1, std::bit_floor(128 * 1024 / sizeof(Node)));\n\
    \    std::vector<std::vector<Node>> blocks;\n    std::size_t count = 0;\n\n  \
    \ public:\n    std::size_t size() const { return count; }\n\n    Node& operator[](std::size_t\
    \ id) {\n        return blocks[id / block_size][id % block_size];\n    }\n\n \
    \   const Node& operator[](std::size_t id) const {\n        return blocks[id /\
    \ block_size][id % block_size];\n    }\n\n    template <class... Args>\n    void\
    \ emplace_back(Args&&... args) {\n        std::size_t i = count / block_size;\n\
    \        if (i == blocks.size()) {\n            blocks.emplace_back();\n     \
    \       if (i) blocks.back().reserve(block_size);\n        }\n        blocks[i].emplace_back(std::forward<Args>(args)...);\n\
    \        ++count;\n    }\n\n    void reserve(std::size_t n) {\n        if (n <=\
    \ count) return;\n        std::size_t total = 1 + (n - 1) / block_size;\n    \
    \    if (blocks.size() < total) blocks.resize(total);\n        for (std::size_t\
    \ i = count / block_size; i < total; ++i) {\n            blocks[i].reserve(i ==\
    \ 0 && n < block_size ? n : block_size);\n        }\n    }\n\n    // Keep the\
    \ sentinel at index zero and reuse allocated blocks.\n    void clear_nodes() {\n\
    \        for (std::size_t i = (count - 1) / block_size; i > 0; --i) blocks[i].clear();\n\
    \        blocks[0].erase(blocks[0].begin() + 1, blocks[0].end());\n        count\
    \ = 1;\n    }\n};\n\ntemplate <std::integral Index>\nusing dynamic_size_type =\
    \ std::make_unsigned_t<Index>;\n\ntemplate <std::integral Index>\nconstexpr dynamic_size_type<Index>\
    \ dynamic_distance(Index left, Index right) {\n    return static_cast<dynamic_size_type<Index>>(right)\
    \ - static_cast<dynamic_size_type<Index>>(left);\n}\n\ntemplate <class Monoid,\
    \ class Size>\ntypename Monoid::value_type monoid_repeat(typename Monoid::value_type\
    \ value, Size count) {\n    typename Monoid::value_type result = Monoid::id();\n\
    \    while (count != 0) {\n        if (count & 1) result = Monoid::op(result,\
    \ value);\n        count >>= 1;\n        if (count != 0) value = Monoid::op(value,\
    \ value);\n    }\n    return result;\n}\n\ntemplate <class ActedMonoid>\ntypename\
    \ ActedMonoid::value_type dynamic_mapping(\n    const typename ActedMonoid::operator_type&\
    \ f,\n    const typename ActedMonoid::value_type& value\n) {\n    using F = typename\
    \ ActedMonoid::operator_type;\n    using T = typename ActedMonoid::value_type;\n\
    \    if constexpr (requires(F g, T x, long long ord) { ActedMonoid::mapping(g,\
    \ x, ord); }) {\n        return ActedMonoid::mapping(f, value, 0);\n    } else\
    \ {\n        return ActedMonoid::mapping(f, value);\n    }\n}\n\ntemplate <class\
    \ ActedMonoid, class Size>\ntypename ActedMonoid::operator_type dynamic_shift(\n\
    \    const typename ActedMonoid::operator_type& f,\n    Size offset\n) {\n   \
    \ using F = typename ActedMonoid::operator_type;\n    if constexpr (requires(F\
    \ g, long long ord) { ActedMonoid::op_shift(g, ord); }) {\n        assert(offset\
    \ <= static_cast<Size>(std::numeric_limits<long long>::max()));\n        return\
    \ ActedMonoid::op_shift(f, static_cast<long long>(offset));\n    } else {\n  \
    \      return f;\n    }\n}\n\ntemplate <class Monoid, std::integral Index>\nclass\
    \ UniformMonoidDomain {\n   public:\n    using T = typename Monoid::value_type;\n\
    \    using size_type = dynamic_size_type<Index>;\n\n   private:\n    struct Level\
    \ {\n        size_type small_length;\n        T small_value;\n        T large_value;\n\
    \    };\n\n    Index _left;\n    Index _right;\n    T _initial_value;\n    std::vector<Level>\
    \ _levels;\n\n   public:\n    UniformMonoidDomain(Index left, Index right, T initial_value)\n\
    \        : _left(left), _right(right), _initial_value(std::move(initial_value))\
    \ {\n        assert(left <= right);\n        size_type n = size();\n        constexpr\
    \ int digits = std::numeric_limits<size_type>::digits;\n        _levels.reserve(digits\
    \ + 1);\n        for (int depth = 0; depth <= digits; depth++) {\n           \
    \ size_type small = depth == digits ? 0 : n >> depth;\n            size_type large\
    \ = small;\n            if (depth != 0) {\n                bool has_remainder;\n\
    \                if (depth == digits) {\n                    has_remainder = n\
    \ != 0;\n                } else {\n                    size_type mask = (size_type(1)\
    \ << depth) - 1;\n                    has_remainder = (n & mask) != 0;\n     \
    \           }\n                if (has_remainder) large++;\n            }\n  \
    \          _levels.push_back(Level{\n                small,\n                monoid_repeat<Monoid>(_initial_value,\
    \ small),\n                monoid_repeat<Monoid>(_initial_value, large),\n   \
    \         });\n        }\n    }\n\n    Index left_bound() const {\n        return\
    \ _left;\n    }\n\n    Index right_bound() const {\n        return _right;\n \
    \   }\n\n    size_type size() const {\n        return dynamic_distance(_left,\
    \ _right);\n    }\n\n    bool empty() const {\n        return _left == _right;\n\
    \    }\n\n    const T& initial_value() const {\n        return _initial_value;\n\
    \    }\n\n    const T& default_product(int depth, Index left, Index right) const\
    \ {\n        assert(0 <= depth && depth < int(_levels.size()));\n        const\
    \ Level& level = _levels[depth];\n        size_type length = dynamic_distance(left,\
    \ right);\n        if (length == level.small_length) return level.small_value;\n\
    \        assert(length == level.small_length + 1);\n        return level.large_value;\n\
    \    }\n};\n\n}  // namespace detail\n}  // namespace ds\n}  // namespace m1une\n\
    \n\n#line 8 \"ds/detail/persistent_point_index.hpp\"\n\nnamespace m1une::ds::detail\
    \ {\n\n// Append-only path copying. Node 0 represents an untouched interval of\
    \ zeros.\nclass PersistentPointIndex {\n    struct Node {\n        int left =\
    \ 0, right = 0, value = 0;\n    };\n    DynamicNodeStorage<Node> nodes;\n\n  \
    \ public:\n    PersistentPointIndex() { nodes.emplace_back(); }\n\n    const Node&\
    \ operator[](int id) const { return nodes[id]; }\n\n    template <class Update,\
    \ class Merge>\n    int update(int root, int l, int r, int pos, Update leaf, Merge\
    \ merge) {\n        Node node = nodes[root];\n        if (r - l == 1) {\n    \
    \        node.value = leaf(node.value);\n        } else {\n            const int\
    \ mid = l + (r - l) / 2;\n            if (pos < mid) node.left = update(node.left,\
    \ l, mid, pos, leaf, merge);\n            else node.right = update(node.right,\
    \ mid, r, pos, leaf, merge);\n            node.value = merge(nodes[node.left].value,\
    \ nodes[node.right].value);\n        }\n        assert(nodes.size() < std::numeric_limits<int>::max());\n\
    \        nodes.emplace_back(node);\n        return int(nodes.size()) - 1;\n  \
    \  }\n};\n\n}  // namespace m1une::ds::detail\n\n\n#line 9 \"ds/segtree/persistent_frequency_segtree.hpp\"\
    \n\nnamespace m1une::ds {\n\n// Version zero is empty. Compare two prefix histograms\
    \ by descending both\n// roots together. For selection the difference must be\
    \ nonnegative at every key.\nclass PersistentFrequencySegtree {\n    int _sigma;\n\
    \    detail::PersistentPointIndex _tree;\n    std::vector<int> _roots = {0};\n\
    \n    int root(int version) const {\n        assert(0 <= version && version <\
    \ version_count());\n        return _roots[version];\n    }\n\n    int prefix(int\
    \ a, int b, int upper) const {\n        int l = 0, r = _sigma, result = 0;\n \
    \       while (l < upper && a != b) {\n            if (r <= upper) return result\
    \ + (_tree[b].value - _tree[a].value);\n            const int mid = l + (r - l)\
    \ / 2;\n            if (upper <= mid) {\n                a = _tree[a].left;\n\
    \                b = _tree[b].left;\n                r = mid;\n            } else\
    \ {\n                result += _tree[_tree[b].left].value - _tree[_tree[a].left].value;\n\
    \                a = _tree[a].right;\n                b = _tree[b].right;\n  \
    \              l = mid;\n            }\n        }\n        return result;\n  \
    \  }\n\n   public:\n    explicit PersistentFrequencySegtree(int sigma) : _sigma(sigma)\
    \ {\n        assert(sigma >= 0);\n    }\n\n    PersistentFrequencySegtree(int\
    \ sigma, const std::vector<int>& values)\n        : PersistentFrequencySegtree(sigma)\
    \ {\n        _roots.reserve(values.size() + 1);\n        for (int x : values)\
    \ add(version_count() - 1, x);\n    }\n\n    int version_count() const { return\
    \ int(_roots.size()); }\n    int size(int version) const { return _tree[root(version)].value;\
    \ }\n\n    int add(int version, int x, int count = 1) {\n        assert(0 <= x\
    \ && x < _sigma);\n        assert(0 < count && count <= std::numeric_limits<int>::max()\
    \ - size(version));\n        assert(version_count() < std::numeric_limits<int>::max());\n\
    \        int id = _tree.update(root(version), 0, _sigma, x,\n                \
    \              [count](int old) { return old + count; },\n                   \
    \           [](int a, int b) { return a + b; });\n        _roots.push_back(id);\n\
    \        return version_count() - 1;\n    }\n\n    int range_freq(int before,\
    \ int after, int lower, int upper) const {\n        assert(0 <= lower && lower\
    \ <= upper && upper <= _sigma);\n        const int a = root(before), b = root(after);\n\
    \        return prefix(a, b, upper) - prefix(a, b, lower);\n    }\n\n    int kth_smallest(int\
    \ before, int after, int k) const {\n        int a = root(before), b = root(after);\n\
    \        assert(0 <= k && k < _tree[b].value - _tree[a].value);\n        int l\
    \ = 0, r = _sigma;\n        while (r - l > 1) {\n            const int mid = l\
    \ + (r - l) / 2;\n            int left_a = _tree[a].left, left_b = _tree[b].left;\n\
    \            const int count = _tree[left_b].value - _tree[left_a].value;\n  \
    \          if (k < count) {\n                a = left_a;\n                b =\
    \ left_b;\n                r = mid;\n            } else {\n                k -=\
    \ count;\n                a = _tree[a].right;\n                b = _tree[b].right;\n\
    \                l = mid;\n            }\n        }\n        return l;\n    }\n\
    };\n\n}  // namespace m1une::ds\n\n\n#line 1 \"utilities/fast_io.hpp\"\n\n\n\n\
    #line 5 \"utilities/fast_io.hpp\"\n#include <array>\n#include <cerrno>\n#include\
    \ <charconv>\n#line 9 \"utilities/fast_io.hpp\"\n#include <cstdio>\n#include <cstdlib>\n\
    #include <cstdint>\n#include <cstring>\n#include <iterator>\n#include <string>\n\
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
    \ m1une\n\n\n#line 5 \"verify/ds/segtree/persistent_frequency_segtree.test.cpp\"\
    \n\n#line 8 \"verify/ds/segtree/persistent_frequency_segtree.test.cpp\"\n#include\
    \ <random>\n#line 10 \"verify/ds/segtree/persistent_frequency_segtree.test.cpp\"\
    \n\nusing Tree = m1une::ds::PersistentFrequencySegtree;\n\nvoid check() {\n  \
    \  Tree empty(0);\n    assert(empty.size(0) == 0 && empty.range_freq(0, 0, 0,\
    \ 0) == 0);\n    std::mt19937 rng(42);\n    for (int sigma : {1, 2, 3, 16, 37,\
    \ 1000000000}) {\n        Tree tree(sigma);\n        std::vector<std::vector<int>>\
    \ versions(1);\n        for (int i = 1; i <= 500; ++i) {\n            int p =\
    \ rng() % i, x = rng() % sigma, count = 1 + rng() % 3;\n            int v = tree.add(p,\
    \ x, count);\n            assert(v == i && tree.version_count() == i + 1);\n \
    \           versions.push_back(versions[p]);\n            auto& a = versions.back();\n\
    \            a.insert(std::lower_bound(a.begin(), a.end(), x), count, x);\n  \
    \          assert(tree.size(p) == int(versions[p].size()));\n            assert(tree.kth_smallest(p,\
    \ v, count - 1) == x);\n            int old = rng() % (i + 1);\n            const\
    \ auto& b = versions[old];\n            assert(tree.size(old) == int(b.size()));\n\
    \            for (int k = 0; k < int(b.size()); ++k) assert(tree.kth_smallest(0,\
    \ old, k) == b[k]);\n            int l = rng() % sigma, r = rng() % (sigma + 1);\n\
    \            if (l > r) std::swap(l, r);\n            auto freq = [&](const auto&\
    \ values) {\n                return std::lower_bound(values.begin(), values.end(),\
    \ r) -\n                       std::lower_bound(values.begin(), values.end(),\
    \ l);\n            };\n            assert(tree.range_freq(old, v, l, r) == freq(a)\
    \ - freq(b));\n        }\n    }\n}\n\nint main() {\n    check();\n    m1une::utilities::FastInput\
    \ input;\n    m1une::utilities::FastOutput output;\n    int n, q;\n    if (!input.read(n,\
    \ q)) return 0;\n    std::vector<int> a(n);\n    input.read(a);\n    auto keys\
    \ = a;\n    std::sort(keys.begin(), keys.end());\n    keys.erase(std::unique(keys.begin(),\
    \ keys.end()), keys.end());\n    for (int& x : a) x = int(std::lower_bound(keys.begin(),\
    \ keys.end(), x) - keys.begin());\n    Tree tree(int(keys.size()), a);\n    while\
    \ (q--) {\n        int l, r, k;\n        input.read(l, r, k);\n        output.println(keys[tree.kth_smallest(l,\
    \ r, k)]);\n    }\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/range_kth_smallest\"\n\n\
    #include \"../../../ds/segtree/persistent_frequency_segtree.hpp\"\n#include \"\
    ../../../utilities/fast_io.hpp\"\n\n#include <algorithm>\n#include <cassert>\n\
    #include <random>\n#include <vector>\n\nusing Tree = m1une::ds::PersistentFrequencySegtree;\n\
    \nvoid check() {\n    Tree empty(0);\n    assert(empty.size(0) == 0 && empty.range_freq(0,\
    \ 0, 0, 0) == 0);\n    std::mt19937 rng(42);\n    for (int sigma : {1, 2, 3, 16,\
    \ 37, 1000000000}) {\n        Tree tree(sigma);\n        std::vector<std::vector<int>>\
    \ versions(1);\n        for (int i = 1; i <= 500; ++i) {\n            int p =\
    \ rng() % i, x = rng() % sigma, count = 1 + rng() % 3;\n            int v = tree.add(p,\
    \ x, count);\n            assert(v == i && tree.version_count() == i + 1);\n \
    \           versions.push_back(versions[p]);\n            auto& a = versions.back();\n\
    \            a.insert(std::lower_bound(a.begin(), a.end(), x), count, x);\n  \
    \          assert(tree.size(p) == int(versions[p].size()));\n            assert(tree.kth_smallest(p,\
    \ v, count - 1) == x);\n            int old = rng() % (i + 1);\n            const\
    \ auto& b = versions[old];\n            assert(tree.size(old) == int(b.size()));\n\
    \            for (int k = 0; k < int(b.size()); ++k) assert(tree.kth_smallest(0,\
    \ old, k) == b[k]);\n            int l = rng() % sigma, r = rng() % (sigma + 1);\n\
    \            if (l > r) std::swap(l, r);\n            auto freq = [&](const auto&\
    \ values) {\n                return std::lower_bound(values.begin(), values.end(),\
    \ r) -\n                       std::lower_bound(values.begin(), values.end(),\
    \ l);\n            };\n            assert(tree.range_freq(old, v, l, r) == freq(a)\
    \ - freq(b));\n        }\n    }\n}\n\nint main() {\n    check();\n    m1une::utilities::FastInput\
    \ input;\n    m1une::utilities::FastOutput output;\n    int n, q;\n    if (!input.read(n,\
    \ q)) return 0;\n    std::vector<int> a(n);\n    input.read(a);\n    auto keys\
    \ = a;\n    std::sort(keys.begin(), keys.end());\n    keys.erase(std::unique(keys.begin(),\
    \ keys.end()), keys.end());\n    for (int& x : a) x = int(std::lower_bound(keys.begin(),\
    \ keys.end(), x) - keys.begin());\n    Tree tree(int(keys.size()), a);\n    while\
    \ (q--) {\n        int l, r, k;\n        input.read(l, r, k);\n        output.println(keys[tree.kth_smallest(l,\
    \ r, k)]);\n    }\n}\n"
  dependsOn:
  - ds/segtree/persistent_frequency_segtree.hpp
  - ds/detail/persistent_point_index.hpp
  - ds/segtree/dynamic_segtree_common.hpp
  - utilities/fast_io.hpp
  isVerificationFile: true
  path: verify/ds/segtree/persistent_frequency_segtree.test.cpp
  requiredBy: []
  timestamp: '2026-12-22 21:01:00+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/ds/segtree/persistent_frequency_segtree.test.cpp
layout: document
redirect_from:
- /verify/verify/ds/segtree/persistent_frequency_segtree.test.cpp
- /verify/verify/ds/segtree/persistent_frequency_segtree.test.cpp.html
title: verify/ds/segtree/persistent_frequency_segtree.test.cpp
---
