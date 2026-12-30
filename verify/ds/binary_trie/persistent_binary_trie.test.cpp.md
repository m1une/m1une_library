---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: ds/binary_trie/persistent_binary_trie.hpp
    title: Persistent Binary Trie
  - icon: ':heavy_check_mark:'
    path: ds/segtree/dynamic_segtree_common.hpp
    title: ds/segtree/dynamic_segtree_common.hpp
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
    PROBLEM: https://judge.yosupo.jp/problem/set_xor_min
    links:
    - https://judge.yosupo.jp/problem/set_xor_min
  bundledCode: "#line 1 \"verify/ds/binary_trie/persistent_binary_trie.test.cpp\"\n\
    #define PROBLEM \"https://judge.yosupo.jp/problem/set_xor_min\"\n\n#line 1 \"\
    ds/binary_trie/persistent_binary_trie.hpp\"\n\n\n\n#include <cassert>\n#include\
    \ <cstddef>\n#include <cstdint>\n#include <limits>\n#include <type_traits>\n#include\
    \ <vector>\n\n#line 1 \"ds/segtree/dynamic_segtree_common.hpp\"\n\n\n\n#include\
    \ <algorithm>\n#include <bit>\n#line 8 \"ds/segtree/dynamic_segtree_common.hpp\"\
    \n#include <concepts>\n#line 10 \"ds/segtree/dynamic_segtree_common.hpp\"\n#include\
    \ <numeric>\n#line 12 \"ds/segtree/dynamic_segtree_common.hpp\"\n#include <utility>\n\
    #line 14 \"ds/segtree/dynamic_segtree_common.hpp\"\n\nnamespace m1une {\nnamespace\
    \ ds {\nnamespace detail {\n\n// Keep integer node ids while growing without copying\
    \ the whole tree.\n// The first block grows on demand so even tiny trees stay\
    \ inexpensive.\ntemplate <class Node>\nclass DynamicNodeStorage {\n    static\
    \ constexpr std::size_t block_size =\n        std::max<std::size_t>(1, std::bit_floor(128\
    \ * 1024 / sizeof(Node)));\n    std::vector<std::vector<Node>> blocks;\n    std::size_t\
    \ count = 0;\n\n   public:\n    std::size_t size() const { return count; }\n\n\
    \    Node& operator[](std::size_t id) {\n        return blocks[id / block_size][id\
    \ % block_size];\n    }\n\n    const Node& operator[](std::size_t id) const {\n\
    \        return blocks[id / block_size][id % block_size];\n    }\n\n    template\
    \ <class... Args>\n    void emplace_back(Args&&... args) {\n        std::size_t\
    \ i = count / block_size;\n        if (i == blocks.size()) {\n            blocks.emplace_back();\n\
    \            if (i) blocks.back().reserve(block_size);\n        }\n        blocks[i].emplace_back(std::forward<Args>(args)...);\n\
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
    \n\n#line 12 \"ds/binary_trie/persistent_binary_trie.hpp\"\n\nnamespace m1une::ds\
    \ {\n\n// Version 0 is empty. Every update branches from the supplied version.\n\
    // Selection between two versions requires a nonnegative multiset difference.\n\
    template <class UInt = std::uint32_t, int BitWidth = std::numeric_limits<UInt>::digits>\n\
    class PersistentBinaryTrie {\n    static_assert(std::is_integral_v<UInt> && std::is_unsigned_v<UInt>\
    \ &&\n                  !std::is_same_v<UInt, bool>);\n    static_assert(0 < BitWidth\
    \ && BitWidth <= std::numeric_limits<UInt>::digits);\n\n   public:\n    using\
    \ node_id = int;\n    static constexpr node_id null_node = 0;\n\n    struct Node\
    \ {\n        node_id child[2] = {};\n        int count = 0;\n    };\n\n   private:\n\
    \    struct Version {\n        node_id root = null_node;\n        UInt mask =\
    \ 0;\n    };\n    detail::DynamicNodeStorage<Node> _nodes;\n    std::vector<Version>\
    \ _versions;\n\n    static constexpr int bit(UInt x, int i) { return int((x >>\
    \ i) & UInt(1)); }\n\n    static constexpr bool fits(UInt x) {\n        return\
    \ x <= (std::numeric_limits<UInt>::max() >>\n                     (std::numeric_limits<UInt>::digits\
    \ - BitWidth));\n    }\n\n    Version version(int id) const {\n        assert(0\
    \ <= id && id < version_count());\n        return _versions[id];\n    }\n\n  \
    \  int save(Version v) {\n        assert(version_count() < std::numeric_limits<int>::max());\n\
    \        _versions.push_back(v);\n        return version_count() - 1;\n    }\n\
    \n    // Copy bottom up so erased subtrees can collapse to the zero sentinel.\n\
    \    int change(int id, UInt value, int delta, bool erase_all) {\n        assert(fits(value));\n\
    \        Version v = version(id);\n        value ^= v.mask;\n        node_id path[BitWidth\
    \ + 1];\n        path[BitWidth] = v.root;\n        for (int i = BitWidth - 1;\
    \ i >= 0; --i) {\n            path[i] = _nodes[path[i + 1]].child[bit(value, i)];\n\
    \        }\n        if (erase_all) delta = -_nodes[path[0]].count;\n        if\
    \ (!delta || (delta < 0 && !path[0])) return save(v);\n        assert(delta <=\
    \ std::numeric_limits<int>::max() - _nodes[v.root].count);\n        node_id child\
    \ = null_node;\n        for (int i = 0; i <= BitWidth; ++i) {\n            Node\
    \ copy = _nodes[path[i]];\n            copy.count += delta;\n            if (i)\
    \ copy.child[bit(value, i - 1)] = child;\n            if (copy.count == 0) continue;\n\
    \            assert(_nodes.size() < std::size_t(std::numeric_limits<int>::max()));\n\
    \            child = int(_nodes.size());\n            _nodes.emplace_back(copy);\n\
    \        }\n        v.root = child;\n        return save(v);\n    }\n\n   public:\n\
    \    PersistentBinaryTrie() : _versions(1) { _nodes.emplace_back(); }\n\n    //\
    \ Version i contains the first i values.\n    explicit PersistentBinaryTrie(const\
    \ std::vector<UInt>& values) : PersistentBinaryTrie() {\n        assert(values.size()\
    \ < std::size_t(std::numeric_limits<int>::max()));\n        _versions.reserve(values.size()\
    \ + 1);\n        for (UInt x : values) insert(version_count() - 1, x);\n    }\n\
    \n    int version_count() const { return int(_versions.size()); }\n    node_id\
    \ root(int id) const { return version(id).root; }\n    UInt xor_mask(int id) const\
    \ { return version(id).mask; }\n    int size(int id) const { return _nodes[root(id)].count;\
    \ }\n    bool empty(int id) const { return root(id) == null_node; }\n    std::size_t\
    \ node_count() const { return _nodes.size(); }\n\n    const Node& node(node_id\
    \ i) const {\n        assert(i >= 0 && std::size_t(i) < node_count());\n     \
    \   return _nodes[i];\n    }\n\n    int insert(int id, UInt value, int multiplicity\
    \ = 1) {\n        assert(multiplicity > 0);\n        return change(id, value,\
    \ multiplicity, false);\n    }\n\n    int erase_one(int id, UInt value) { return\
    \ change(id, value, -1, false); }\n    int erase(int id, UInt value) { return\
    \ erase_one(id, value); }\n    int erase_all(int id, UInt value) { return change(id,\
    \ value, 0, true); }\n\n    int xor_all(int id, UInt value) {\n        assert(fits(value));\n\
    \        Version v = version(id);\n        v.mask ^= value;\n        return save(v);\n\
    \    }\n\n    node_id find(int id, UInt value) const {\n        assert(fits(value));\n\
    \        Version v = version(id);\n        value ^= v.mask;\n        int u = v.root;\n\
    \        for (int i = BitWidth - 1; i >= 0 && u; --i) u = _nodes[u].child[bit(value,\
    \ i)];\n        return u;\n    }\n\n    int count(int id, UInt value) const {\
    \ return _nodes[find(id, value)].count; }\n    bool contains(int id, UInt value)\
    \ const { return count(id, value) != 0; }\n\n    UInt kth_xor(int before, int\
    \ after, int k, UInt value) const {\n        assert(fits(value));\n        Version\
    \ a = version(before), b = version(after);\n        assert(0 <= k && k < _nodes[b.root].count\
    \ - _nodes[a.root].count);\n        a.mask ^= value;\n        b.mask ^= value;\n\
    \        UInt answer = 0;\n        for (int i = BitWidth - 1; i >= 0; --i) {\n\
    \            // The physical direction for a logical zero can differ by version.\n\
    \            int x = bit(a.mask, i), y = bit(b.mask, i);\n            int l =\
    \ _nodes[a.root].child[x], r = _nodes[b.root].child[y];\n            int zeros\
    \ = _nodes[r].count - _nodes[l].count;\n            assert(0 <= zeros && zeros\
    \ <= _nodes[b.root].count - _nodes[a.root].count);\n            if (k < zeros)\
    \ {\n                a.root = l;\n                b.root = r;\n            } else\
    \ {\n                k -= zeros;\n                a.root = _nodes[a.root].child[x\
    \ ^ 1];\n                b.root = _nodes[b.root].child[y ^ 1];\n             \
    \   answer |= UInt(1) << i;\n            }\n        }\n        return answer;\n\
    \    }\n\n    UInt kth_xor(int id, int k, UInt value) const { return kth_xor(0,\
    \ id, k, value); }\n    UInt kth(int before, int after, int k) const { return\
    \ kth_xor(before, after, k, 0); }\n    UInt kth(int id, int k) const { return\
    \ kth(0, id, k); }\n    UInt min(int id) const { return kth(id, 0); }\n    UInt\
    \ max(int id) const { return kth(id, size(id) - 1); }\n    UInt min_xor(int before,\
    \ int after, UInt value) const {\n        return kth_xor(before, after, 0, value);\n\
    \    }\n    UInt max_xor(int before, int after, UInt value) const {\n        return\
    \ kth_xor(before, after, size(after) - size(before) - 1, value);\n    }\n    UInt\
    \ min_xor(int id, UInt value) const { return min_xor(0, id, value); }\n    UInt\
    \ max_xor(int id, UInt value) const { return max_xor(0, id, value); }\n\n    int\
    \ count_xor_less(int id, UInt value, UInt upper) const {\n        assert(fits(value));\n\
    \        Version v = version(id);\n        if (!fits(upper)) return _nodes[v.root].count;\n\
    \        UInt mask = v.mask ^ value;\n        int result = 0, u = v.root;\n  \
    \      for (int i = BitWidth - 1; i >= 0 && u; --i) {\n            int zero =\
    \ bit(mask, i);\n            if (bit(upper, i)) result += _nodes[_nodes[u].child[zero]].count;\n\
    \            u = _nodes[u].child[zero ^ bit(upper, i)];\n        }\n        return\
    \ result;\n    }\n\n    int count_xor_less(int before, int after, UInt value,\
    \ UInt upper) const {\n        return count_xor_less(after, value, upper) - count_xor_less(before,\
    \ value, upper);\n    }\n\n    int count_less(int id, UInt upper) const { return\
    \ count_xor_less(id, 0, upper); }\n    int count_less(int before, int after, UInt\
    \ upper) const {\n        return count_xor_less(before, after, 0, upper);\n  \
    \  }\n\n    int count_xor_range(int id, UInt value, UInt lower, UInt upper) const\
    \ {\n        assert(lower <= upper);\n        return count_xor_less(id, value,\
    \ upper) - count_xor_less(id, value, lower);\n    }\n\n    int count_xor_range(int\
    \ before, int after, UInt value, UInt lower, UInt upper) const {\n        return\
    \ count_xor_range(after, value, lower, upper) -\n               count_xor_range(before,\
    \ value, lower, upper);\n    }\n};\n\n}  // namespace m1une::ds\n\n\n#line 1 \"\
    utilities/fast_io.hpp\"\n\n\n\n#line 5 \"utilities/fast_io.hpp\"\n#include <array>\n\
    #include <cerrno>\n#include <charconv>\n#line 9 \"utilities/fast_io.hpp\"\n#include\
    \ <cstdio>\n#include <cstdlib>\n#line 12 \"utilities/fast_io.hpp\"\n#include <cstring>\n\
    #include <iterator>\n#include <string>\n#include <sys/stat.h>\n#line 18 \"utilities/fast_io.hpp\"\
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
    \ m1une\n\n\n#line 5 \"verify/ds/binary_trie/persistent_binary_trie.test.cpp\"\
    \n\n#line 10 \"verify/ds/binary_trie/persistent_binary_trie.test.cpp\"\n#include\
    \ <random>\n#line 12 \"verify/ds/binary_trie/persistent_binary_trie.test.cpp\"\
    \n\nnamespace {\n\nusing Trie = m1une::ds::PersistentBinaryTrie<unsigned, 6>;\n\
    \nvoid check_versions() {\n    Trie trie;\n    std::vector<std::vector<unsigned>>\
    \ versions(1);\n    std::mt19937 rng(7781);\n    for (int i = 1; i <= 3500; ++i)\
    \ {\n        int from = rng() % i;\n        auto values = versions[from];\n  \
    \      unsigned x = rng() % 64;\n        if (!values.empty() && rng() % 2) x =\
    \ values[rng() % values.size()];\n        auto nodes = trie.node_count();\n  \
    \      int v;\n        int op = rng() % 6;\n        if (op <= 2) {\n         \
    \   int copies = 1 + rng() % 4;\n            v = trie.insert(from, x, copies);\n\
    \            values.insert(values.end(), copies, x);\n            assert(trie.node_count()\
    \ == nodes + 7);\n            assert(trie.kth(from, v, copies - 1) == x);\n  \
    \      } else if (op == 3) {\n            v = trie.xor_all(from, x);\n       \
    \     for (auto& a : values) a ^= x;\n            assert(trie.root(v) == trie.root(from));\n\
    \            assert(trie.xor_mask(v) == (trie.xor_mask(from) ^ x));\n        \
    \    assert(trie.node_count() == nodes);\n        } else {\n            auto it\
    \ = std::find(values.begin(), values.end(), x);\n            v = op == 4 ? trie.erase(from,\
    \ x) : trie.erase_all(from, x);\n            if (it == values.end()) assert(trie.node_count()\
    \ == nodes);\n            else if (op == 4) values.erase(it);\n            else\
    \ std::erase(values, x);\n        }\n        assert(i == v && trie.version_count()\
    \ == i + 1);\n        std::sort(values.begin(), values.end());\n        versions.push_back(values);\n\
    \        nodes = trie.node_count();\n        for (int id : {v, from, int(rng()\
    \ % (i + 1))}) {\n            const auto& a = versions[id];\n            assert(trie.size(id)\
    \ == int(a.size()) && trie.empty(id) == a.empty());\n            assert(trie.node(trie.root(id)).count\
    \ == trie.size(id));\n            int count = int(std::count(a.begin(), a.end(),\
    \ x));\n            assert(trie.count(id, x) == count && trie.contains(id, x)\
    \ == bool(count));\n            assert(trie.node(trie.find(id, x)).count == count);\n\
    \            unsigned mask = rng() % 64, lo = rng() % 65, hi = rng() % 65;\n \
    \           if (lo > hi) std::swap(lo, hi);\n            auto b = a;\n       \
    \     for (auto& y : b) y ^= mask;\n            std::sort(b.begin(), b.end());\n\
    \            auto less = [&](unsigned k) { return int(std::lower_bound(b.begin(),\
    \ b.end(), k) - b.begin()); };\n            assert(trie.count_less(id, 64) ==\
    \ int(a.size()));\n            assert(trie.count_xor_less(id, mask, hi) == less(hi));\n\
    \            assert(trie.count_xor_range(id, mask, lo, hi) == less(hi) - less(lo));\n\
    \            if (a.empty()) continue;\n            assert(trie.min(id) == a.front()\
    \ && trie.max(id) == a.back());\n            assert(trie.min_xor(id, mask) ==\
    \ b.front() && trie.max_xor(id, mask) == b.back());\n            for (int k =\
    \ 0; k < int(a.size()); ++k) {\n                assert(trie.kth(id, k) == a[k]);\n\
    \                assert(trie.kth_xor(id, k, mask) == b[k]);\n            }\n \
    \       }\n        assert(trie.node_count() == nodes);\n    }\n}\n\nvoid check_differences()\
    \ {\n    std::mt19937 rng(572);\n    for (int trial = 0; trial < 100; ++trial)\
    \ {\n        unsigned mask = rng() % 64;\n        Trie trie;\n        int a =\
    \ 0, b = trie.xor_all(0, mask);\n        for (int j = 0; j < 20; ++j) {\n    \
    \        unsigned x = rng() % 64;\n            a = trie.insert(a, x);\n      \
    \      b = trie.insert(b, x);\n        }\n        std::vector<unsigned> difference;\n\
    \        for (int j = 0; j < 35; ++j) {\n            unsigned x = rng() % 64;\n\
    \            b = trie.insert(b, x);\n            difference.push_back(x);\n  \
    \          unsigned y = rng() % 64, upper = rng() % 65;\n            auto sorted\
    \ = difference;\n            for (auto& z : sorted) z ^= y;\n            std::sort(sorted.begin(),\
    \ sorted.end());\n            assert(trie.min_xor(a, b, y) == sorted.front());\n\
    \            assert(trie.max_xor(a, b, y) == sorted.back());\n            int\
    \ k = rng() % sorted.size();\n            assert(trie.kth_xor(a, b, k, y) == sorted[k]);\n\
    \            int less = int(std::lower_bound(sorted.begin(), sorted.end(), upper)\
    \ - sorted.begin());\n            assert(trie.count_xor_less(a, b, y, upper) ==\
    \ less);\n            assert(trie.count_xor_range(b, a, y, upper, 64) == less\
    \ - int(sorted.size()));\n            assert(trie.count_less(a, b, 64) == int(sorted.size()));\n\
    \        }\n    }\n    using U = std::uint64_t;\n    constexpr U top = U(1) <<\
    \ 63, full = std::numeric_limits<U>::max();\n    m1une::ds::PersistentBinaryTrie<U>\
    \ trie(std::vector<U>{0, top, full, top});\n    int v = trie.xor_all(4, full);\n\
    \    assert(trie.kth(1, 4, 1) == top && trie.count(v, top - 1) == 2);\n    assert(trie.count_less(v,\
    \ full) == 3 && trie.max_xor(v, top) == full);\n    int branch = trie.erase_all(v,\
    \ top - 1);\n    assert(trie.size(branch) == 2 && trie.count(4, top) == 2);\n\
    \    assert(trie.empty(trie.erase_one(1, 0)));\n}\n\n}  // namespace\n\nint main()\
    \ {\n    check_versions();\n    check_differences();\n    m1une::utilities::FastInput\
    \ in;\n    m1une::utilities::FastOutput out;\n    m1une::ds::PersistentBinaryTrie<unsigned,\
    \ 30> trie;\n    int q, v = 0;\n    in >> q;\n    while (q--) {\n        int type;\n\
    \        unsigned x;\n        in >> type >> x;\n        if (type == 0) {\n   \
    \         if (!trie.contains(v, x)) v = trie.insert(v, x);\n        } else if\
    \ (type == 1) {\n            v = trie.erase(v, x);\n        } else {\n       \
    \     out.println(trie.min_xor(v, x));\n        }\n    }\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/set_xor_min\"\n\n#include\
    \ \"../../../ds/binary_trie/persistent_binary_trie.hpp\"\n#include \"../../../utilities/fast_io.hpp\"\
    \n\n#include <algorithm>\n#include <cassert>\n#include <cstdint>\n#include <limits>\n\
    #include <random>\n#include <vector>\n\nnamespace {\n\nusing Trie = m1une::ds::PersistentBinaryTrie<unsigned,\
    \ 6>;\n\nvoid check_versions() {\n    Trie trie;\n    std::vector<std::vector<unsigned>>\
    \ versions(1);\n    std::mt19937 rng(7781);\n    for (int i = 1; i <= 3500; ++i)\
    \ {\n        int from = rng() % i;\n        auto values = versions[from];\n  \
    \      unsigned x = rng() % 64;\n        if (!values.empty() && rng() % 2) x =\
    \ values[rng() % values.size()];\n        auto nodes = trie.node_count();\n  \
    \      int v;\n        int op = rng() % 6;\n        if (op <= 2) {\n         \
    \   int copies = 1 + rng() % 4;\n            v = trie.insert(from, x, copies);\n\
    \            values.insert(values.end(), copies, x);\n            assert(trie.node_count()\
    \ == nodes + 7);\n            assert(trie.kth(from, v, copies - 1) == x);\n  \
    \      } else if (op == 3) {\n            v = trie.xor_all(from, x);\n       \
    \     for (auto& a : values) a ^= x;\n            assert(trie.root(v) == trie.root(from));\n\
    \            assert(trie.xor_mask(v) == (trie.xor_mask(from) ^ x));\n        \
    \    assert(trie.node_count() == nodes);\n        } else {\n            auto it\
    \ = std::find(values.begin(), values.end(), x);\n            v = op == 4 ? trie.erase(from,\
    \ x) : trie.erase_all(from, x);\n            if (it == values.end()) assert(trie.node_count()\
    \ == nodes);\n            else if (op == 4) values.erase(it);\n            else\
    \ std::erase(values, x);\n        }\n        assert(i == v && trie.version_count()\
    \ == i + 1);\n        std::sort(values.begin(), values.end());\n        versions.push_back(values);\n\
    \        nodes = trie.node_count();\n        for (int id : {v, from, int(rng()\
    \ % (i + 1))}) {\n            const auto& a = versions[id];\n            assert(trie.size(id)\
    \ == int(a.size()) && trie.empty(id) == a.empty());\n            assert(trie.node(trie.root(id)).count\
    \ == trie.size(id));\n            int count = int(std::count(a.begin(), a.end(),\
    \ x));\n            assert(trie.count(id, x) == count && trie.contains(id, x)\
    \ == bool(count));\n            assert(trie.node(trie.find(id, x)).count == count);\n\
    \            unsigned mask = rng() % 64, lo = rng() % 65, hi = rng() % 65;\n \
    \           if (lo > hi) std::swap(lo, hi);\n            auto b = a;\n       \
    \     for (auto& y : b) y ^= mask;\n            std::sort(b.begin(), b.end());\n\
    \            auto less = [&](unsigned k) { return int(std::lower_bound(b.begin(),\
    \ b.end(), k) - b.begin()); };\n            assert(trie.count_less(id, 64) ==\
    \ int(a.size()));\n            assert(trie.count_xor_less(id, mask, hi) == less(hi));\n\
    \            assert(trie.count_xor_range(id, mask, lo, hi) == less(hi) - less(lo));\n\
    \            if (a.empty()) continue;\n            assert(trie.min(id) == a.front()\
    \ && trie.max(id) == a.back());\n            assert(trie.min_xor(id, mask) ==\
    \ b.front() && trie.max_xor(id, mask) == b.back());\n            for (int k =\
    \ 0; k < int(a.size()); ++k) {\n                assert(trie.kth(id, k) == a[k]);\n\
    \                assert(trie.kth_xor(id, k, mask) == b[k]);\n            }\n \
    \       }\n        assert(trie.node_count() == nodes);\n    }\n}\n\nvoid check_differences()\
    \ {\n    std::mt19937 rng(572);\n    for (int trial = 0; trial < 100; ++trial)\
    \ {\n        unsigned mask = rng() % 64;\n        Trie trie;\n        int a =\
    \ 0, b = trie.xor_all(0, mask);\n        for (int j = 0; j < 20; ++j) {\n    \
    \        unsigned x = rng() % 64;\n            a = trie.insert(a, x);\n      \
    \      b = trie.insert(b, x);\n        }\n        std::vector<unsigned> difference;\n\
    \        for (int j = 0; j < 35; ++j) {\n            unsigned x = rng() % 64;\n\
    \            b = trie.insert(b, x);\n            difference.push_back(x);\n  \
    \          unsigned y = rng() % 64, upper = rng() % 65;\n            auto sorted\
    \ = difference;\n            for (auto& z : sorted) z ^= y;\n            std::sort(sorted.begin(),\
    \ sorted.end());\n            assert(trie.min_xor(a, b, y) == sorted.front());\n\
    \            assert(trie.max_xor(a, b, y) == sorted.back());\n            int\
    \ k = rng() % sorted.size();\n            assert(trie.kth_xor(a, b, k, y) == sorted[k]);\n\
    \            int less = int(std::lower_bound(sorted.begin(), sorted.end(), upper)\
    \ - sorted.begin());\n            assert(trie.count_xor_less(a, b, y, upper) ==\
    \ less);\n            assert(trie.count_xor_range(b, a, y, upper, 64) == less\
    \ - int(sorted.size()));\n            assert(trie.count_less(a, b, 64) == int(sorted.size()));\n\
    \        }\n    }\n    using U = std::uint64_t;\n    constexpr U top = U(1) <<\
    \ 63, full = std::numeric_limits<U>::max();\n    m1une::ds::PersistentBinaryTrie<U>\
    \ trie(std::vector<U>{0, top, full, top});\n    int v = trie.xor_all(4, full);\n\
    \    assert(trie.kth(1, 4, 1) == top && trie.count(v, top - 1) == 2);\n    assert(trie.count_less(v,\
    \ full) == 3 && trie.max_xor(v, top) == full);\n    int branch = trie.erase_all(v,\
    \ top - 1);\n    assert(trie.size(branch) == 2 && trie.count(4, top) == 2);\n\
    \    assert(trie.empty(trie.erase_one(1, 0)));\n}\n\n}  // namespace\n\nint main()\
    \ {\n    check_versions();\n    check_differences();\n    m1une::utilities::FastInput\
    \ in;\n    m1une::utilities::FastOutput out;\n    m1une::ds::PersistentBinaryTrie<unsigned,\
    \ 30> trie;\n    int q, v = 0;\n    in >> q;\n    while (q--) {\n        int type;\n\
    \        unsigned x;\n        in >> type >> x;\n        if (type == 0) {\n   \
    \         if (!trie.contains(v, x)) v = trie.insert(v, x);\n        } else if\
    \ (type == 1) {\n            v = trie.erase(v, x);\n        } else {\n       \
    \     out.println(trie.min_xor(v, x));\n        }\n    }\n}\n"
  dependsOn:
  - ds/binary_trie/persistent_binary_trie.hpp
  - ds/segtree/dynamic_segtree_common.hpp
  - utilities/fast_io.hpp
  isVerificationFile: true
  path: verify/ds/binary_trie/persistent_binary_trie.test.cpp
  requiredBy: []
  timestamp: '2026-12-30 19:10:54+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/ds/binary_trie/persistent_binary_trie.test.cpp
layout: document
redirect_from:
- /verify/verify/ds/binary_trie/persistent_binary_trie.test.cpp
- /verify/verify/ds/binary_trie/persistent_binary_trie.test.cpp.html
title: verify/ds/binary_trie/persistent_binary_trie.test.cpp
---
