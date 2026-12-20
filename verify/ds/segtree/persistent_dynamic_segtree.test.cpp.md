---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: ds/segtree/dynamic_segtree_common.hpp
    title: ds/segtree/dynamic_segtree_common.hpp
  - icon: ':heavy_check_mark:'
    path: ds/segtree/persistent_dynamic_segtree.hpp
    title: Persistent Dynamic Segment Tree
  - icon: ':heavy_check_mark:'
    path: ds/segtree/persistent_node_pool.hpp
    title: ds/segtree/persistent_node_pool.hpp
  - icon: ':heavy_check_mark:'
    path: monoid/add.hpp
    title: Add Monoid
  - icon: ':heavy_check_mark:'
    path: monoid/concept.hpp
    title: Monoid Concept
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
    PROBLEM: https://judge.yosupo.jp/problem/point_add_range_sum
    links:
    - https://judge.yosupo.jp/problem/point_add_range_sum
  bundledCode: "#line 1 \"verify/ds/segtree/persistent_dynamic_segtree.test.cpp\"\n\
    #define PROBLEM \"https://judge.yosupo.jp/problem/point_add_range_sum\"\n\n#line\
    \ 1 \"ds/segtree/persistent_dynamic_segtree.hpp\"\n\n\n\n#include <cassert>\n\
    #include <concepts>\n#include <cstddef>\n#include <limits>\n#include <memory>\n\
    #include <numeric>\n#include <type_traits>\n#include <utility>\n#include <vector>\n\
    \n#line 1 \"monoid/concept.hpp\"\n\n\n\n#line 5 \"monoid/concept.hpp\"\n\nnamespace\
    \ m1une {\nnamespace monoid {\n\n// Concept to check if a type satisfies the requirements\
    \ of a Monoid.\n// A Monoid must have a `value_type`, an identity element `id()`,\
    \ and an associative binary operation `op()`.\ntemplate <typename M>\nconcept\
    \ IsMonoid = requires(typename M::value_type a, typename M::value_type b) {\n\
    \    // 1. Must define `value_type`\n    typename M::value_type;\n\n    // 2.\
    \ Must have a static method `id()` returning `value_type`\n    { M::id() } ->\
    \ std::same_as<typename M::value_type>;\n\n    // 3. Must have a static method\
    \ `op(a, b)` returning `value_type`\n    { M::op(a, b) } -> std::same_as<typename\
    \ M::value_type>;\n};\n\n// Concept for groups. A type satisfying this concept\
    \ must also obey the group\n// laws; concepts can check the interface but not\
    \ the algebraic properties.\ntemplate <typename M>\nconcept IsGroup = IsMonoid<M>\
    \ && requires(typename M::value_type a) {\n    { M::inv(a) } -> std::same_as<typename\
    \ M::value_type>;\n};\n\n// Concept for commutative groups. Commutativity is a\
    \ semantic requirement and\n// cannot be checked by a C++ concept.\ntemplate <typename\
    \ M>\nconcept IsCommutativeGroup = IsGroup<M>;\n\n}  // namespace monoid\n}  //\
    \ namespace m1une\n\n\n#line 1 \"ds/segtree/dynamic_segtree_common.hpp\"\n\n\n\
    \n#include <algorithm>\n#include <bit>\n#line 14 \"ds/segtree/dynamic_segtree_common.hpp\"\
    \n\nnamespace m1une {\nnamespace ds {\nnamespace detail {\n\n// Keep integer node\
    \ ids while growing without copying the whole tree.\n// The first block grows\
    \ on demand so even tiny trees stay inexpensive.\ntemplate <class Node>\nclass\
    \ DynamicNodeStorage {\n    static constexpr std::size_t block_size =\n      \
    \  std::max<std::size_t>(1, std::bit_floor(128 * 1024 / sizeof(Node)));\n    std::vector<std::vector<Node>>\
    \ blocks;\n    std::size_t count = 0;\n\n   public:\n    std::size_t size() const\
    \ { return count; }\n\n    Node& operator[](std::size_t id) {\n        return\
    \ blocks[id / block_size][id % block_size];\n    }\n\n    const Node& operator[](std::size_t\
    \ id) const {\n        return blocks[id / block_size][id % block_size];\n    }\n\
    \n    template <class... Args>\n    void emplace_back(Args&&... args) {\n    \
    \    std::size_t i = count / block_size;\n        if (i == blocks.size()) {\n\
    \            blocks.emplace_back();\n            if (i) blocks.back().reserve(block_size);\n\
    \        }\n        blocks[i].emplace_back(std::forward<Args>(args)...);\n   \
    \     ++count;\n    }\n\n    void reserve(std::size_t n) {\n        if (n <= count)\
    \ return;\n        std::size_t total = 1 + (n - 1) / block_size;\n        if (blocks.size()\
    \ < total) blocks.resize(total);\n        for (std::size_t i = count / block_size;\
    \ i < total; ++i) {\n            blocks[i].reserve(i == 0 && n < block_size ?\
    \ n : block_size);\n        }\n    }\n\n    // Keep the sentinel at index zero\
    \ and reuse allocated blocks.\n    void clear_nodes() {\n        for (std::size_t\
    \ i = (count - 1) / block_size; i > 0; --i) blocks[i].clear();\n        blocks[0].erase(blocks[0].begin()\
    \ + 1, blocks[0].end());\n        count = 1;\n    }\n};\n\ntemplate <std::integral\
    \ Index>\nusing dynamic_size_type = std::make_unsigned_t<Index>;\n\ntemplate <std::integral\
    \ Index>\nconstexpr dynamic_size_type<Index> dynamic_distance(Index left, Index\
    \ right) {\n    return static_cast<dynamic_size_type<Index>>(right) - static_cast<dynamic_size_type<Index>>(left);\n\
    }\n\ntemplate <class Monoid, class Size>\ntypename Monoid::value_type monoid_repeat(typename\
    \ Monoid::value_type value, Size count) {\n    typename Monoid::value_type result\
    \ = Monoid::id();\n    while (count != 0) {\n        if (count & 1) result = Monoid::op(result,\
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
    \n\n#line 1 \"ds/segtree/persistent_node_pool.hpp\"\n\n\n\n#line 9 \"ds/segtree/persistent_node_pool.hpp\"\
    \n\nnamespace m1une {\nnamespace ds {\nnamespace detail {\n\n// Node must have\
    \ integer `left`, `right`, and `references` members.\ntemplate <class Node, class\
    \ Storage = std::vector<Node>>\nstruct PersistentNodePool {\n    Storage nodes;\n\
    \    int first_free = 0;\n    std::size_t live_nodes = 0;\n\n   private:\n   \
    \ void release_zero(int node) {\n        int left = nodes[node].left;\n      \
    \  int right = nodes[node].right;\n        nodes[node] = Node();\n        nodes[node].left\
    \ = first_free;\n        first_free = node;\n        --live_nodes;\n        if\
    \ (left && --nodes[left].references == 0) release_zero(left);\n        if (right\
    \ && --nodes[right].references == 0) release_zero(right);\n    }\n\n   public:\n\
    \    PersistentNodePool() { nodes.emplace_back(); }\n\n    void reserve(std::size_t\
    \ capacity) { nodes.reserve(capacity + 1); }\n\n    Node& operator[](int node)\
    \ { return nodes[node]; }\n\n    const Node& operator[](int node) const { return\
    \ nodes[node]; }\n\n    void retain(int node) {\n        if (node) ++nodes[node].references;\n\
    \    }\n\n    void release(int node) {\n        if (!node) return;\n        assert(nodes[node].references\
    \ > 0);\n        if (--nodes[node].references == 0) release_zero(node);\n    }\n\
    \n    template <class... Args>\n    int emplace(Args&&... args) {\n        int\
    \ result;\n        if (!first_free) {\n            assert(nodes.size() < std::size_t(std::numeric_limits<int>::max()));\n\
    \            nodes.emplace_back(std::forward<Args>(args)...);\n            result\
    \ = int(nodes.size()) - 1;\n        } else {\n            result = first_free;\n\
    \            first_free = nodes[result].left;\n            nodes[result] = Node(std::forward<Args>(args)...);\n\
    \        }\n        Node& node = nodes[result];\n        node.references = 0;\n\
    \        retain(node.left);\n        retain(node.right);\n        ++live_nodes;\n\
    \        return result;\n    }\n\n    int clone(int node) {\n        assert(node);\n\
    \        Node copy = nodes[node];\n        return emplace(std::move(copy));\n\
    \    }\n\n    bool unique(int node) const {\n        return !node || nodes[node].references\
    \ == 1;\n    }\n\n    // Returns node itself when it has one owner, otherwise\
    \ an unowned clone.\n    // The caller must attach a returned clone with replace()\
    \ before it can be\n    // released or exposed as a root.\n    int clone_if_shared(int\
    \ node) {\n        if (unique(node)) return node;\n        return clone(node);\n\
    \    }\n\n    void replace(int& edge, int node) {\n        if (edge == node) return;\n\
    \        retain(node);\n        int old = edge;\n        edge = node;\n      \
    \  release(old);\n    }\n\n    std::size_t size() const { return live_nodes; }\n\
    };\n\n}  // namespace detail\n}  // namespace ds\n}  // namespace m1une\n\n\n\
    #line 17 \"ds/segtree/persistent_dynamic_segtree.hpp\"\n\nnamespace m1une {\n\
    namespace ds {\n\n// A persistent sparse segment tree over an integral half-open\
    \ interval.\ntemplate <m1une::monoid::IsMonoid Monoid, std::integral Index = long\
    \ long>\n    requires(!std::same_as<std::remove_cv_t<Index>, bool>)\nstruct PersistentDynamicSegtree\
    \ {\n    using T = typename Monoid::value_type;\n    using index_type = Index;\n\
    \    using size_type = detail::dynamic_size_type<Index>;\n\n   private:\n    struct\
    \ Node {\n        T val;\n        int left;\n        int right;\n        int references;\n\
    \n        Node() : val(Monoid::id()), left(0), right(0), references(0) {}\n  \
    \      explicit Node(T value) : val(std::move(value)), left(0), right(0), references(0)\
    \ {}\n    };\n\n    struct Config {\n        detail::UniformMonoidDomain<Monoid,\
    \ Index> domain;\n\n        Config(Index left, Index right, T initial_value) :\
    \ domain(left, right, std::move(initial_value)) {}\n    };\n\n    std::shared_ptr<const\
    \ Config> _config;\n    using Pool = detail::PersistentNodePool<Node, detail::DynamicNodeStorage<Node>>;\n\
    \    std::shared_ptr<Pool> _pool;\n    int _root;\n\n    PersistentDynamicSegtree(std::shared_ptr<const\
    \ Config> config, std::shared_ptr<Pool> pool, int root)\n        : _config(std::move(config)),\
    \ _pool(std::move(pool)), _root(root) {\n        _pool->retain(_root);\n    }\n\
    \n    int new_node(T value) const { return _pool->emplace(std::move(value)); }\n\
    \n    const T& value(int t, Index left, Index right, int depth) const {\n    \
    \    if (t) return (*_pool)[t].val;\n        return _config->domain.default_product(depth,\
    \ left, right);\n    }\n\n    int set_node(int t, Index left, Index right, int\
    \ depth, Index p, T x, bool copy_on_write = false) const {\n        Index middle\
    \ = std::midpoint(left, right);\n        if (copy_on_write) {\n            int\
    \ result = t ? _pool->clone_if_shared(t) : new_node(value(0, left, right, depth));\n\
    \            if (middle == left) {\n                (*_pool)[result].val = std::move(x);\n\
    \                return result;\n            }\n            int child;\n     \
    \       if (p < middle) {\n                child = set_node((*_pool)[result].left,\
    \ left, middle, depth + 1, p, std::move(x), true);\n                _pool->replace((*_pool)[result].left,\
    \ child);\n            } else {\n                child = set_node((*_pool)[result].right,\
    \ middle, right, depth + 1, p, std::move(x), true);\n                _pool->replace((*_pool)[result].right,\
    \ child);\n            }\n            Node& node = (*_pool)[result];\n       \
    \     node.val = Monoid::op(value(node.left, left, middle, depth + 1),\n     \
    \                             value(node.right, middle, right, depth + 1));\n\
    \            return result;\n        }\n        if (middle == left) return new_node(std::move(x));\n\
    \n        int left_child = t ? (*_pool)[t].left : 0;\n        int right_child\
    \ = t ? (*_pool)[t].right : 0;\n        if (p < middle) {\n            left_child\
    \ = set_node(left_child, left, middle, depth + 1, p, std::move(x));\n        }\
    \ else {\n            right_child = set_node(right_child, middle, right, depth\
    \ + 1, p, std::move(x));\n        }\n\n        int result = new_node(\n      \
    \      Monoid::op(value(left_child, left, middle, depth + 1), value(right_child,\
    \ middle, right, depth + 1)));\n        _pool->replace((*_pool)[result].left,\
    \ left_child);\n        _pool->replace((*_pool)[result].right, right_child);\n\
    \        return result;\n    }\n\n    T prod_node(int t, Index left, Index right,\
    \ int depth, Index query_left, Index query_right) const {\n        if (query_right\
    \ <= left || right <= query_left) return Monoid::id();\n        if (query_left\
    \ <= left && right <= query_right) {\n            return value(t, left, right,\
    \ depth);\n        }\n        Index middle = std::midpoint(left, right);\n   \
    \     return Monoid::op(prod_node(t ? (*_pool)[t].left : 0, left, middle, depth\
    \ + 1, query_left, query_right),\n                          prod_node(t ? (*_pool)[t].right\
    \ : 0, middle, right, depth + 1, query_left, query_right));\n    }\n\n    template\
    \ <class F>\n    Index max_right_node(int t, Index left, Index right, int depth,\
    \ Index query_left, T& product, F& predicate) const {\n        if (right <= query_left)\
    \ return right;\n        if (query_left <= left) {\n            T next = Monoid::op(product,\
    \ value(t, left, right, depth));\n            if (predicate(next)) {\n       \
    \         product = std::move(next);\n                return right;\n        \
    \    }\n            Index middle = std::midpoint(left, right);\n            if\
    \ (middle == left) return left;\n        }\n\n        Index middle = std::midpoint(left,\
    \ right);\n        Index result =\n            max_right_node(t ? (*_pool)[t].left\
    \ : 0, left, middle, depth + 1, query_left, product, predicate);\n        if (result\
    \ < middle) return result;\n        return max_right_node(t ? (*_pool)[t].right\
    \ : 0, middle, right, depth + 1, query_left, product, predicate);\n    }\n\n \
    \   template <class F>\n    Index min_left_node(int t, Index left, Index right,\
    \ int depth, Index query_right, T& product, F& predicate) const {\n        if\
    \ (query_right <= left) return left;\n        if (right <= query_right) {\n  \
    \          T next = Monoid::op(value(t, left, right, depth), product);\n     \
    \       if (predicate(next)) {\n                product = std::move(next);\n \
    \               return left;\n            }\n            Index middle = std::midpoint(left,\
    \ right);\n            if (middle == left) return right;\n        }\n\n      \
    \  Index middle = std::midpoint(left, right);\n        Index result =\n      \
    \      min_left_node(t ? (*_pool)[t].right : 0, middle, right, depth + 1, query_right,\
    \ product, predicate);\n        if (middle < result) return result;\n        return\
    \ min_left_node(t ? (*_pool)[t].left : 0, left, middle, depth + 1, query_right,\
    \ product, predicate);\n    }\n\n   public:\n    PersistentDynamicSegtree() :\
    \ PersistentDynamicSegtree(Index(0), Index(0), Monoid::id()) {}\n\n    explicit\
    \ PersistentDynamicSegtree(Index n) : PersistentDynamicSegtree(Index(0), n, Monoid::id())\
    \ {\n        if constexpr (std::signed_integral<Index>) assert(Index(0) <= n);\n\
    \    }\n\n    PersistentDynamicSegtree(Index left, Index right) : PersistentDynamicSegtree(left,\
    \ right, Monoid::id()) {}\n\n    PersistentDynamicSegtree(Index left, Index right,\
    \ T initial_value)\n        : _config(std::make_shared<Config>(left, right, std::move(initial_value))),\n\
    \          _pool(std::make_shared<Pool>()),\n          _root(0) {}\n\n    PersistentDynamicSegtree(const\
    \ PersistentDynamicSegtree& other)\n        : _config(other._config), _pool(other._pool),\
    \ _root(other._root) {\n        if (_pool) _pool->retain(_root);\n    }\n    PersistentDynamicSegtree(PersistentDynamicSegtree&&\
    \ other) noexcept\n        : _config(std::move(other._config)), _pool(std::move(other._pool)),\
    \ _root(other._root) {\n        other._root = 0;\n    }\n    PersistentDynamicSegtree&\
    \ operator=(const PersistentDynamicSegtree& other) {\n        if (this == &other)\
    \ return *this;\n        if (other._pool) other._pool->retain(other._root);\n\
    \        if (_pool) _pool->release(_root);\n        _config = other._config;\n\
    \        _pool = other._pool;\n        _root = other._root;\n        return *this;\n\
    \    }\n    PersistentDynamicSegtree& operator=(PersistentDynamicSegtree&& other)\
    \ noexcept {\n        if (this == &other) return *this;\n        if (_pool) _pool->release(_root);\n\
    \        _config = std::move(other._config);\n        _pool = std::move(other._pool);\n\
    \        _root = other._root;\n        other._root = 0;\n        return *this;\n\
    \    }\n    ~PersistentDynamicSegtree() {\n        if (_pool) _pool->release(_root);\n\
    \    }\n\n    size_type size() const { return _config->domain.size(); }\n\n  \
    \  bool empty() const { return _config->domain.empty(); }\n\n    Index left_bound()\
    \ const { return _config->domain.left_bound(); }\n\n    Index right_bound() const\
    \ { return _config->domain.right_bound(); }\n\n    const T& initial_value() const\
    \ { return _config->domain.initial_value(); }\n\n    void reserve(std::size_t\
    \ node_capacity) const {\n        assert(node_capacity < std::numeric_limits<std::size_t>::max());\n\
    \        _pool->reserve(node_capacity);\n    }\n\n    std::size_t node_count()\
    \ const { return _pool->size(); }\n\n    void release() {\n        if (_pool)\
    \ _pool->release(_root);\n        _pool = std::make_shared<Pool>();\n        _root\
    \ = 0;\n    }\n\n    PersistentDynamicSegtree set(Index p, T x) const {\n    \
    \    assert(left_bound() <= p && p < right_bound());\n        return PersistentDynamicSegtree(_config,\
    \ _pool,\n                                        set_node(_root, left_bound(),\
    \ right_bound(), 0, p, std::move(x)));\n    }\n\n    void set_inplace(Index p,\
    \ T x) {\n        assert(left_bound() <= p && p < right_bound());\n        int\
    \ root = set_node(_root, left_bound(), right_bound(), 0, p, std::move(x), true);\n\
    \        _pool->replace(_root, root);\n    }\n\n    T get(Index p) const {\n \
    \       assert(left_bound() <= p && p < right_bound());\n        int t = _root;\n\
    \        Index left = left_bound();\n        Index right = right_bound();\n\n\
    \        while (t) {\n            Index middle = std::midpoint(left, right);\n\
    \            if (middle == left) return (*_pool)[t].val;\n            if (p <\
    \ middle) {\n                t = (*_pool)[t].left;\n                right = middle;\n\
    \            } else {\n                t = (*_pool)[t].right;\n              \
    \  left = middle;\n            }\n        }\n        return initial_value();\n\
    \    }\n\n    T operator[](Index p) const { return get(p); }\n\n    T prod(Index\
    \ left, Index right) const {\n        assert(left_bound() <= left && left <= right\
    \ && right <= right_bound());\n        if (left == right) return Monoid::id();\n\
    \        return prod_node(_root, left_bound(), right_bound(), 0, left, right);\n\
    \    }\n\n    T all_prod() const { return value(_root, left_bound(), right_bound(),\
    \ 0); }\n\n    template <class F>\n    Index max_right(Index left, F predicate)\
    \ const {\n        assert(left_bound() <= left && left <= right_bound());\n  \
    \      assert(predicate(Monoid::id()));\n        if (left == right_bound()) return\
    \ right_bound();\n        T product = Monoid::id();\n        return max_right_node(_root,\
    \ left_bound(), right_bound(), 0, left, product, predicate);\n    }\n\n    template\
    \ <class F>\n    Index min_left(Index right, F predicate) const {\n        assert(left_bound()\
    \ <= right && right <= right_bound());\n        assert(predicate(Monoid::id()));\n\
    \        if (right == left_bound()) return left_bound();\n        T product =\
    \ Monoid::id();\n        return min_left_node(_root, left_bound(), right_bound(),\
    \ 0, right, product, predicate);\n    }\n};\n\n}  // namespace ds\n}  // namespace\
    \ m1une\n\n\n#line 4 \"verify/ds/segtree/persistent_dynamic_segtree.test.cpp\"\
    \n\n#line 1 \"utilities/fast_io.hpp\"\n\n\n\n#line 5 \"utilities/fast_io.hpp\"\
    \n#include <array>\n#include <cerrno>\n#include <charconv>\n#line 9 \"utilities/fast_io.hpp\"\
    \n#include <cstdio>\n#include <cstdlib>\n#include <cstdint>\n#include <cstring>\n\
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
    \ m1une\n\n\n#line 12 \"verify/ds/segtree/persistent_dynamic_segtree.test.cpp\"\
    \n\n#line 1 \"monoid/add.hpp\"\n\n\n\nnamespace m1une {\nnamespace monoid {\n\n\
    // Monoid for addition (Range Sum).\ntemplate <typename T>\nstruct Add {\n   \
    \ using value_type = T;\n    static constexpr bool commutative = true;\n\n   \
    \ // Returns the identity element for addition, which is 0.\n    static constexpr\
    \ T id() {\n        return T(0);\n    }\n\n    // Returns the sum of a and b.\n\
    \    static constexpr T op(const T& a, const T& b) {\n        return a + b;\n\
    \    }\n\n    static constexpr T inv(const T& x) {\n        return -x;\n    }\n\
    };\n\n}  // namespace monoid\n}  // namespace m1une\n\n\n#line 14 \"verify/ds/segtree/persistent_dynamic_segtree.test.cpp\"\
    \n\nnamespace {\n\nstruct Concat {\n    using value_type = std::string;\n\n  \
    \  static value_type id() { return \"\"; }\n\n    static value_type op(const value_type&\
    \ a, const value_type& b) { return a + b; }\n};\n\nvoid test_versions() {\n  \
    \  using Sum = m1une::monoid::Add<long long>;\n    using Seg = m1une::ds::PersistentDynamicSegtree<Sum>;\n\
    \n    Seg base(-1'000'000'000'000'000'000LL, 1'000'000'000'000'000'000LL, 0);\n\
    \    base.reserve(4096);\n    Seg first = base.set(-3, 2);\n    Seg second = first.set(2,\
    \ 4);\n    Seg branch = base.set(7, 10);\n\n    assert(base.size() == 2'000'000'000'000'000'000ULL);\n\
    \    assert(base.node_count() == branch.node_count());\n    assert(base.all_prod()\
    \ == 0);\n    assert(first.all_prod() == 2);\n    assert(second.all_prod() ==\
    \ 6);\n    assert(branch.all_prod() == 10);\n    assert(base.get(-3) == 0);\n\
    \    assert(first.get(-3) == 2);\n    assert(second.get(2) == 4);\n    assert(branch.get(7)\
    \ == 10);\n    assert(second.prod(-4, 3) == 6);\n    assert(second.max_right(-8,\
    \ [](long long x) { return x <= 3; }) == 2);\n    assert(second.min_left(8, [](long\
    \ long x) { return x <= 4; }) == -2);\n\n    std::size_t live = base.node_count();\n\
    \    second.release();\n    assert(base.node_count() < live);\n    assert(second.all_prod()\
    \ == 0);\n    assert(first.get(-3) == 2);\n    first.release();\n    branch.release();\n\
    \    assert(base.node_count() == 0);\n}\n\nvoid test_uniform_and_non_commutative()\
    \ {\n    using Sum = m1une::monoid::Add<long long>;\n    using Seg = m1une::ds::PersistentDynamicSegtree<Sum,\
    \ int>;\n\n    Seg uniform(-5, 6, 3);\n    assert(uniform.all_prod() == 33);\n\
    \    assert(uniform.prod(-2, 4) == 18);\n    Seg changed = uniform.set(0, 10);\n\
    \    assert(uniform.all_prod() == 33);\n    assert(changed.all_prod() == 40);\n\
    \n    m1une::ds::PersistentDynamicSegtree<Concat, int> text(-2, 3, \"x\");\n \
    \   auto first = text.set(1, \"a\");\n    auto second = first.set(-1, \"b\");\n\
    \    assert(text.all_prod() == \"xxxxx\");\n    assert(first.all_prod() == \"\
    xxxax\");\n    assert(second.all_prod() == \"xbxax\");\n}\n\nvoid test_extreme_coordinates()\
    \ {\n    using Sum = m1une::monoid::Add<long long>;\n    using Seg = m1une::ds::PersistentDynamicSegtree<Sum>;\n\
    \n    constexpr long long left = std::numeric_limits<long long>::min();\n    constexpr\
    \ long long right = std::numeric_limits<long long>::max();\n    Seg base(left,\
    \ right);\n    Seg first = base.set(left, 3);\n    Seg second = first.set(right\
    \ - 1, 4);\n\n    assert(base.size() == std::numeric_limits<unsigned long long>::max());\n\
    \    assert(base.all_prod() == 0);\n    assert(first.get(left) == 3);\n    assert(second.get(right\
    \ - 1) == 4);\n    assert(second.all_prod() == 7);\n}\n\nvoid test_randomized()\
    \ {\n    using Sum = m1une::monoid::Add<long long>;\n    using Seg = m1une::ds::PersistentDynamicSegtree<Sum,\
    \ int>;\n    constexpr int left = -29;\n    constexpr int right = 37;\n\n    std::vector<Seg>\
    \ versions;\n    versions.emplace_back(left, right, 1);\n    std::vector<std::vector<long\
    \ long>> expected(1, std::vector<long long>(right - left, 1));\n\n    std::uint64_t\
    \ state = 13;\n    auto random = [&state]() {\n        state ^= state << 7;\n\
    \        state ^= state >> 9;\n        return state;\n    };\n\n    for (int step\
    \ = 0; step < 1500; step++) {\n        std::size_t from = std::size_t(random()\
    \ % versions.size());\n        int p = left + int(random() % expected[from].size());\n\
    \        long long x = static_cast<long long>(random() % 20);\n\n        versions.push_back(versions[from].set(p,\
    \ x));\n        expected.push_back(expected[from]);\n        expected.back()[std::size_t(p\
    \ - left)] = x;\n\n        std::size_t check = std::size_t(random() % versions.size());\n\
    \        int l = left + int(random() % (expected[check].size() + 1));\n      \
    \  int r = left + int(random() % (expected[check].size() + 1));\n        if (r\
    \ < l) std::swap(l, r);\n        long long sum = 0;\n        for (int i = l; i\
    \ < r; i++) {\n            sum += expected[check][std::size_t(i - left)];\n  \
    \      }\n        assert(versions[check].prod(l, r) == sum);\n\n        long long\
    \ limit = static_cast<long long>(random() % 100);\n        int start = left +\
    \ int(random() % (expected[check].size() + 1));\n        int max_right = start;\n\
    \        sum = 0;\n        while (max_right < right && sum + expected[check][std::size_t(max_right\
    \ - left)] <= limit) {\n            sum += expected[check][std::size_t(max_right\
    \ - left)];\n            max_right++;\n        }\n        assert(versions[check].max_right(start,\
    \ [limit](long long value) { return value <= limit; }) == max_right);\n\n    \
    \    int finish = left + int(random() % (expected[check].size() + 1));\n     \
    \   int min_left = finish;\n        sum = 0;\n        while (left < min_left &&\
    \ expected[check][std::size_t(min_left - 1 - left)] + sum <= limit) {\n      \
    \      min_left--;\n            sum += expected[check][std::size_t(min_left -\
    \ left)];\n        }\n        assert(versions[check].min_left(finish, [limit](long\
    \ long value) { return value <= limit; }) == min_left);\n    }\n}\n\n}  // namespace\n\
    \nint main() {\n    m1une::utilities::FastInput fast_input;\n    m1une::utilities::FastOutput\
    \ fast_output;\n\n    test_versions();\n    test_uniform_and_non_commutative();\n\
    \    test_extreme_coordinates();\n    test_randomized();\n\n    int n, q;\n  \
    \  fast_input >> n >> q;\n\n    using Sum = m1une::monoid::Add<long long>;\n \
    \   m1une::ds::PersistentDynamicSegtree<Sum, int> seg(n);\n\n    for (int i =\
    \ 0; i < n; i++) {\n        long long x;\n        fast_input >> x;\n        seg.set_inplace(i,\
    \ x);\n    }\n\n    for (int query = 0; query < q; query++) {\n        int type;\n\
    \        fast_input >> type;\n        if (type == 0) {\n            int p;\n \
    \           long long x;\n            fast_input >> p >> x;\n            seg.set_inplace(p,\
    \ seg.get(p) + x);\n        } else {\n            int l, r;\n            fast_input\
    \ >> l >> r;\n            fast_output << seg.prod(l, r) << '\\n';\n        }\n\
    \    }\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/point_add_range_sum\"\n\
    \n#include \"../../../ds/segtree/persistent_dynamic_segtree.hpp\"\n\n#include\
    \ \"../../../utilities/fast_io.hpp\"\n#include <algorithm>\n#include <cassert>\n\
    #include <cstdint>\n#include <limits>\n#include <string>\n#include <vector>\n\n\
    #include \"../../../monoid/add.hpp\"\n\nnamespace {\n\nstruct Concat {\n    using\
    \ value_type = std::string;\n\n    static value_type id() { return \"\"; }\n\n\
    \    static value_type op(const value_type& a, const value_type& b) { return a\
    \ + b; }\n};\n\nvoid test_versions() {\n    using Sum = m1une::monoid::Add<long\
    \ long>;\n    using Seg = m1une::ds::PersistentDynamicSegtree<Sum>;\n\n    Seg\
    \ base(-1'000'000'000'000'000'000LL, 1'000'000'000'000'000'000LL, 0);\n    base.reserve(4096);\n\
    \    Seg first = base.set(-3, 2);\n    Seg second = first.set(2, 4);\n    Seg\
    \ branch = base.set(7, 10);\n\n    assert(base.size() == 2'000'000'000'000'000'000ULL);\n\
    \    assert(base.node_count() == branch.node_count());\n    assert(base.all_prod()\
    \ == 0);\n    assert(first.all_prod() == 2);\n    assert(second.all_prod() ==\
    \ 6);\n    assert(branch.all_prod() == 10);\n    assert(base.get(-3) == 0);\n\
    \    assert(first.get(-3) == 2);\n    assert(second.get(2) == 4);\n    assert(branch.get(7)\
    \ == 10);\n    assert(second.prod(-4, 3) == 6);\n    assert(second.max_right(-8,\
    \ [](long long x) { return x <= 3; }) == 2);\n    assert(second.min_left(8, [](long\
    \ long x) { return x <= 4; }) == -2);\n\n    std::size_t live = base.node_count();\n\
    \    second.release();\n    assert(base.node_count() < live);\n    assert(second.all_prod()\
    \ == 0);\n    assert(first.get(-3) == 2);\n    first.release();\n    branch.release();\n\
    \    assert(base.node_count() == 0);\n}\n\nvoid test_uniform_and_non_commutative()\
    \ {\n    using Sum = m1une::monoid::Add<long long>;\n    using Seg = m1une::ds::PersistentDynamicSegtree<Sum,\
    \ int>;\n\n    Seg uniform(-5, 6, 3);\n    assert(uniform.all_prod() == 33);\n\
    \    assert(uniform.prod(-2, 4) == 18);\n    Seg changed = uniform.set(0, 10);\n\
    \    assert(uniform.all_prod() == 33);\n    assert(changed.all_prod() == 40);\n\
    \n    m1une::ds::PersistentDynamicSegtree<Concat, int> text(-2, 3, \"x\");\n \
    \   auto first = text.set(1, \"a\");\n    auto second = first.set(-1, \"b\");\n\
    \    assert(text.all_prod() == \"xxxxx\");\n    assert(first.all_prod() == \"\
    xxxax\");\n    assert(second.all_prod() == \"xbxax\");\n}\n\nvoid test_extreme_coordinates()\
    \ {\n    using Sum = m1une::monoid::Add<long long>;\n    using Seg = m1une::ds::PersistentDynamicSegtree<Sum>;\n\
    \n    constexpr long long left = std::numeric_limits<long long>::min();\n    constexpr\
    \ long long right = std::numeric_limits<long long>::max();\n    Seg base(left,\
    \ right);\n    Seg first = base.set(left, 3);\n    Seg second = first.set(right\
    \ - 1, 4);\n\n    assert(base.size() == std::numeric_limits<unsigned long long>::max());\n\
    \    assert(base.all_prod() == 0);\n    assert(first.get(left) == 3);\n    assert(second.get(right\
    \ - 1) == 4);\n    assert(second.all_prod() == 7);\n}\n\nvoid test_randomized()\
    \ {\n    using Sum = m1une::monoid::Add<long long>;\n    using Seg = m1une::ds::PersistentDynamicSegtree<Sum,\
    \ int>;\n    constexpr int left = -29;\n    constexpr int right = 37;\n\n    std::vector<Seg>\
    \ versions;\n    versions.emplace_back(left, right, 1);\n    std::vector<std::vector<long\
    \ long>> expected(1, std::vector<long long>(right - left, 1));\n\n    std::uint64_t\
    \ state = 13;\n    auto random = [&state]() {\n        state ^= state << 7;\n\
    \        state ^= state >> 9;\n        return state;\n    };\n\n    for (int step\
    \ = 0; step < 1500; step++) {\n        std::size_t from = std::size_t(random()\
    \ % versions.size());\n        int p = left + int(random() % expected[from].size());\n\
    \        long long x = static_cast<long long>(random() % 20);\n\n        versions.push_back(versions[from].set(p,\
    \ x));\n        expected.push_back(expected[from]);\n        expected.back()[std::size_t(p\
    \ - left)] = x;\n\n        std::size_t check = std::size_t(random() % versions.size());\n\
    \        int l = left + int(random() % (expected[check].size() + 1));\n      \
    \  int r = left + int(random() % (expected[check].size() + 1));\n        if (r\
    \ < l) std::swap(l, r);\n        long long sum = 0;\n        for (int i = l; i\
    \ < r; i++) {\n            sum += expected[check][std::size_t(i - left)];\n  \
    \      }\n        assert(versions[check].prod(l, r) == sum);\n\n        long long\
    \ limit = static_cast<long long>(random() % 100);\n        int start = left +\
    \ int(random() % (expected[check].size() + 1));\n        int max_right = start;\n\
    \        sum = 0;\n        while (max_right < right && sum + expected[check][std::size_t(max_right\
    \ - left)] <= limit) {\n            sum += expected[check][std::size_t(max_right\
    \ - left)];\n            max_right++;\n        }\n        assert(versions[check].max_right(start,\
    \ [limit](long long value) { return value <= limit; }) == max_right);\n\n    \
    \    int finish = left + int(random() % (expected[check].size() + 1));\n     \
    \   int min_left = finish;\n        sum = 0;\n        while (left < min_left &&\
    \ expected[check][std::size_t(min_left - 1 - left)] + sum <= limit) {\n      \
    \      min_left--;\n            sum += expected[check][std::size_t(min_left -\
    \ left)];\n        }\n        assert(versions[check].min_left(finish, [limit](long\
    \ long value) { return value <= limit; }) == min_left);\n    }\n}\n\n}  // namespace\n\
    \nint main() {\n    m1une::utilities::FastInput fast_input;\n    m1une::utilities::FastOutput\
    \ fast_output;\n\n    test_versions();\n    test_uniform_and_non_commutative();\n\
    \    test_extreme_coordinates();\n    test_randomized();\n\n    int n, q;\n  \
    \  fast_input >> n >> q;\n\n    using Sum = m1une::monoid::Add<long long>;\n \
    \   m1une::ds::PersistentDynamicSegtree<Sum, int> seg(n);\n\n    for (int i =\
    \ 0; i < n; i++) {\n        long long x;\n        fast_input >> x;\n        seg.set_inplace(i,\
    \ x);\n    }\n\n    for (int query = 0; query < q; query++) {\n        int type;\n\
    \        fast_input >> type;\n        if (type == 0) {\n            int p;\n \
    \           long long x;\n            fast_input >> p >> x;\n            seg.set_inplace(p,\
    \ seg.get(p) + x);\n        } else {\n            int l, r;\n            fast_input\
    \ >> l >> r;\n            fast_output << seg.prod(l, r) << '\\n';\n        }\n\
    \    }\n}\n"
  dependsOn:
  - ds/segtree/persistent_dynamic_segtree.hpp
  - monoid/concept.hpp
  - ds/segtree/dynamic_segtree_common.hpp
  - ds/segtree/persistent_node_pool.hpp
  - utilities/fast_io.hpp
  - monoid/add.hpp
  isVerificationFile: true
  path: verify/ds/segtree/persistent_dynamic_segtree.test.cpp
  requiredBy: []
  timestamp: '2026-12-20 18:06:21+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/ds/segtree/persistent_dynamic_segtree.test.cpp
layout: document
redirect_from:
- /verify/verify/ds/segtree/persistent_dynamic_segtree.test.cpp
- /verify/verify/ds/segtree/persistent_dynamic_segtree.test.cpp.html
title: verify/ds/segtree/persistent_dynamic_segtree.test.cpp
---
