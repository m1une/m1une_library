---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: ds/detail/dynamic_array_common.hpp
    title: ds/detail/dynamic_array_common.hpp
  - icon: ':heavy_check_mark:'
    path: ds/detail/persistent_binary_node_pool.hpp
    title: ds/detail/persistent_binary_node_pool.hpp
  - icon: ':heavy_check_mark:'
    path: ds/dynamic_array/persistent_dynamic_monoid_array.hpp
    title: Persistent Dynamic Monoid Array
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
    PROBLEM: https://judge.yosupo.jp/problem/range_reverse_range_sum
    links:
    - https://judge.yosupo.jp/problem/range_reverse_range_sum
  bundledCode: "#line 1 \"verify/ds/dynamic_array/persistent_dynamic_monoid_array.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/range_reverse_range_sum\"\n\
    \n#line 1 \"ds/dynamic_array/persistent_dynamic_monoid_array.hpp\"\n\n\n\n#include\
    \ <cassert>\n#include <chrono>\n#include <concepts>\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <initializer_list>\n#include <limits>\n#include <memory>\n\
    #include <utility>\n#include <vector>\n\n#line 1 \"monoid/concept.hpp\"\n\n\n\n\
    #line 5 \"monoid/concept.hpp\"\n\nnamespace m1une {\nnamespace monoid {\n\n//\
    \ Concept to check if a type satisfies the requirements of a Monoid.\n// A Monoid\
    \ must have a `value_type`, an identity element `id()`, and an associative binary\
    \ operation `op()`.\ntemplate <typename M>\nconcept IsMonoid = requires(typename\
    \ M::value_type a, typename M::value_type b) {\n    // 1. Must define `value_type`\n\
    \    typename M::value_type;\n\n    // 2. Must have a static method `id()` returning\
    \ `value_type`\n    { M::id() } -> std::same_as<typename M::value_type>;\n\n \
    \   // 3. Must have a static method `op(a, b)` returning `value_type`\n    { M::op(a,\
    \ b) } -> std::same_as<typename M::value_type>;\n};\n\n// Concept for groups.\
    \ A type satisfying this concept must also obey the group\n// laws; concepts can\
    \ check the interface but not the algebraic properties.\ntemplate <typename M>\n\
    concept IsGroup = IsMonoid<M> && requires(typename M::value_type a) {\n    { M::inv(a)\
    \ } -> std::same_as<typename M::value_type>;\n};\n\n// Concept for commutative\
    \ groups. Commutativity is a semantic requirement and\n// cannot be checked by\
    \ a C++ concept.\ntemplate <typename M>\nconcept IsCommutativeGroup = IsGroup<M>;\n\
    \n}  // namespace monoid\n}  // namespace m1une\n\n\n#line 1 \"ds/detail/dynamic_array_common.hpp\"\
    \n\n\n\n#line 8 \"ds/detail/dynamic_array_common.hpp\"\n#include <type_traits>\n\
    #line 11 \"ds/detail/dynamic_array_common.hpp\"\n\nnamespace m1une {\nnamespace\
    \ ds {\nnamespace detail {\n\ntemplate <class M>\ninline constexpr bool array_commutative\
    \ = [] {\n    if constexpr (requires { M::commutative; }) return bool(M::commutative);\n\
    \    else return false;\n}();\n\nstruct EmptyArrayProduct {};\n\ntemplate <class\
    \ M>\nusing ArrayReverseProduct = std::conditional_t<array_commutative<M>, EmptyArrayProduct,\
    \ typename M::value_type>;\n\ntemplate <class M>\nArrayReverseProduct<M> array_reverse_product(const\
    \ typename M::value_type& value) {\n    if constexpr (array_commutative<M>) return\
    \ {};\n    else return value;\n}\n\n// Sample a fresh rank for each join. Reusing\
    \ fixed priorities would turn\n// repeated concatenation of the same sequence\
    \ into a chain.\ninline int array_random_rank(std::uint32_t& state, int size)\
    \ {\n    state ^= state << 13;\n    state ^= state >> 17;\n    state ^= state\
    \ << 5;\n    return int((std::uint64_t(state) * size) >> 32);\n}\n\n// An erased\
    \ range is a detached tree. Reclaim one node per allocation\n// without walking\
    \ the entire range at erase time. Zero is the sentinel.\ntemplate <class Node>\n\
    class DynamicArrayPool {\n    std::vector<Node> nodes;\n    int free_head = 0;\n\
    \n   public:\n    DynamicArrayPool() : nodes(1) {}\n\n    Node& operator[](int\
    \ t) { return nodes[t]; }\n    const Node& operator[](int t) const { return nodes[t];\
    \ }\n\n    // Keep some growth room after a bulk build. Otherwise inserting even\n\
    \    // one element can move the whole tree and briefly keep two copies alive.\n\
    \    void reserve(std::size_t n) {\n        std::size_t extra = n / 8;\n     \
    \   if (n <= nodes.max_size() && extra <= nodes.max_size() - n) n += extra;\n\
    \        nodes.reserve(n);\n    }\n\n    void clear() {\n        nodes.clear();\n\
    \        nodes.emplace_back();\n        free_head = 0;\n    }\n\n    void recycle(int\
    \ root) {\n        if (!root) return;\n        // Only detached roots use the\
    \ count field as a free-list link.\n        nodes[root].count = free_head;\n \
    \       free_head = root;\n    }\n\n    int add(Node node) {\n        if (!free_head)\
    \ {\n            assert(nodes.size() < std::size_t(std::numeric_limits<int>::max()));\n\
    \            nodes.push_back(std::move(node));\n            return int(nodes.size())\
    \ - 1;\n        }\n        int t = free_head;\n        free_head = nodes[t].count;\n\
    \        recycle(nodes[t].l);\n        recycle(nodes[t].r);\n        nodes[t]\
    \ = std::move(node);\n        return t;\n    }\n};\n\n}  // namespace detail\n\
    }  // namespace ds\n}  // namespace m1une\n\n\n#line 1 \"ds/detail/persistent_binary_node_pool.hpp\"\
    \n\n\n\n#line 8 \"ds/detail/persistent_binary_node_pool.hpp\"\n#include <optional>\n\
    #line 11 \"ds/detail/persistent_binary_node_pool.hpp\"\n\nnamespace m1une {\n\
    namespace ds {\nnamespace detail {\n\n// Node must have integer `l` and `r` members.\
    \ New nodes initially have no\n// owner; discard_unreferenced() removes temporary\
    \ path-copy nodes after the\n// result roots have been retained.\ntemplate <class\
    \ Node, int null_node = -1>\nstruct PersistentBinaryNodePool {\n   private:\n\
    \    // Growing the directory never moves a node. Keep reference counts in\n \
    \   // the same block, and reuse them as free-list links for empty slots.\n  \
    \  static constexpr int block_size = 64;\n    struct Block {\n        std::optional<Node>\
    \ values[block_size];\n        int refs[block_size];\n    };\n    std::vector<std::unique_ptr<Block>>\
    \ _blocks;\n    int _end = null_node == 0 ? 1 : 0;\n    std::vector<int> _unowned;\n\
    \    int _first_free = -1;\n    std::size_t _live_nodes = 0;\n\n    std::optional<Node>&\
    \ slot(int i) const {\n        return _blocks[i / block_size]->values[i % block_size];\n\
    \    }\n\n    int& refs(int i) const {\n        return _blocks[i / block_size]->refs[i\
    \ % block_size];\n    }\n\n    void release_zero(int node) {\n        auto& value\
    \ = slot(node);\n        assert(node != null_node && value.has_value());\n   \
    \     int left = value->l;\n        int right = value->r;\n        value.reset();\n\
    \        refs(node) = _first_free;\n        _first_free = node;\n        --_live_nodes;\n\
    \        if (left != null_node && --refs(left) == 0) release_zero(left);\n   \
    \     if (right != null_node && --refs(right) == 0) release_zero(right);\n   \
    \ }\n\n   public:\n    Node& operator[](int node) {\n        assert(node != null_node\
    \ && slot(node).has_value());\n        return *slot(node);\n    }\n\n    const\
    \ Node& operator[](int node) const {\n        assert(node != null_node && slot(node).has_value());\n\
    \        return *slot(node);\n    }\n\n    template <class... Args>\n    int emplace(Args&&...\
    \ args) {\n        int result = next_index();\n        if (_first_free == -1)\
    \ {\n            assert(_end < std::numeric_limits<int>::max());\n           \
    \ if (std::size_t(result / block_size) == _blocks.size()) {\n                _blocks.push_back(std::make_unique<Block>());\n\
    \            }\n            ++_end;\n        } else {\n            _first_free\
    \ = refs(result);\n        }\n        Node& value = slot(result).emplace(std::forward<Args>(args)...);\n\
    \        refs(result) = 0;\n        // In a postorder build the right child is\
    \ the newest temporary.\n        // Retain in reverse order to keep the pending\
    \ stack proportional to depth.\n        retain(value.r);\n        retain(value.l);\n\
    \        _unowned.push_back(result);\n        ++_live_nodes;\n        return result;\n\
    \    }\n\n    void retain(int node) {\n        if (node == null_node) return;\n\
    \        assert(slot(node).has_value());\n        if (!_unowned.empty() && _unowned.back()\
    \ == node) _unowned.pop_back();\n        ++refs(node);\n    }\n\n    void release(int\
    \ node) {\n        if (node == null_node) return;\n        assert(slot(node).has_value()\
    \ && refs(node) > 0);\n        if (--refs(node) == 0) release_zero(node);\n  \
    \  }\n\n    bool unique(int node) const {\n        return node == null_node ||\
    \ refs(node) == 1;\n    }\n\n    int clone(int node) {\n        assert(node !=\
    \ null_node && slot(node).has_value());\n        return emplace(*slot(node));\n\
    \    }\n\n    // Returns node itself when it has one owner, otherwise an unowned\
    \ clone.\n    // A returned clone becomes owned when a root or parent edge retains\
    \ it.\n    int clone_if_shared(int node) {\n        if (unique(node)) return node;\n\
    \        return clone(node);\n    }\n\n    void replace(int& edge, int node) {\n\
    \        if (edge == node) return;\n        retain(node);\n        int old = edge;\n\
    \        edge = node;\n        release(old);\n    }\n\n    void discard_unreferenced()\
    \ {\n        while (!_unowned.empty()) {\n            int node = _unowned.back();\n\
    \            _unowned.pop_back();\n            if (slot(node).has_value() && refs(node)\
    \ == 0) release_zero(node);\n        }\n    }\n\n    void reserve(std::size_t\
    \ count) {\n        _blocks.reserve((count + block_size - 1) / block_size);\n\
    \    }\n\n    int next_index() const { return _first_free == -1 ? _end : _first_free;\
    \ }\n\n    std::size_t size() const { return _live_nodes; }\n};\n\n}  // namespace\
    \ detail\n}  // namespace ds\n}  // namespace m1une\n\n\n#line 18 \"ds/dynamic_array/persistent_dynamic_monoid_array.hpp\"\
    \n\nnamespace m1une {\nnamespace ds {\n\ntemplate <m1une::monoid::IsMonoid Monoid>\n\
    struct PersistentDynamicMonoidArray {\n    using T = typename Monoid::value_type;\n\
    \n   private:\n    static constexpr bool value_commutative = detail::array_commutative<Monoid>;\n\
    \    using ReverseProduct = detail::ArrayReverseProduct<Monoid>;\n\n    struct\
    \ Node {\n        T val, prod;\n        [[no_unique_address]] ReverseProduct rprod;\n\
    \        int count;\n        int l, r;\n        bool rev;\n\n        Node(T value,\
    \ T product, ReverseProduct reverse_product, int node_count, int left, int right,\n\
    \             bool reversed)\n            : val(std::move(value)),\n         \
    \     prod(std::move(product)),\n              rprod(std::move(reverse_product)),\n\
    \              count(node_count),\n              l(left),\n              r(right),\n\
    \              rev(reversed) {}\n    };\n\n    int root;\n    std::uint32_t rng_state;\n\
    \    using Pool = detail::PersistentBinaryNodePool<Node>;\n\n    std::shared_ptr<Pool>\
    \ pool;\n\n    int subtree_size(int t) const {\n        return t == -1 ? 0 : (*pool)[t].count;\n\
    \    }\n\n    T node_prod(int t) const {\n        return t == -1 ? Monoid::id()\
    \ : (*pool)[t].prod;\n    }\n\n    T node_rprod(int t) const {\n        return\
    \ t == -1 ? Monoid::id() : (*pool)[t].rprod;\n    }\n\n    template <typename\
    \ U>\n    static T make_value(const U& value) {\n        if constexpr (requires(U\
    \ x) { Monoid::make(x); }) {\n            return Monoid::make(value);\n      \
    \  } else {\n            return static_cast<T>(value);\n        }\n    }\n\n \
    \   int make_node(T val, bool rev, int l, int r) const {\n        T prod = Monoid::op(Monoid::op(node_prod(l),\
    \ val), node_prod(r));\n        ReverseProduct rprod = [&]() -> ReverseProduct\
    \ {\n            if constexpr (value_commutative) return {};\n            else\
    \ return Monoid::op(Monoid::op(node_rprod(r), val), node_rprod(l));\n        }();\n\
    \        if constexpr (!value_commutative) {\n            if (rev) std::swap(prod,\
    \ rprod);\n        }\n        int count = 1 + subtree_size(l) + subtree_size(r);\n\
    \        return pool->emplace(std::move(val), std::move(prod), std::move(rprod),\
    \ count, l, r, rev);\n    }\n\n    int reversed_node(int t) const {\n        if\
    \ (t == -1) return -1;\n        int result = pool->clone(t);\n        Node& node\
    \ = (*pool)[result];\n        node.rev = !node.rev;\n        if constexpr (!value_commutative)\
    \ std::swap(node.prod, node.rprod);\n        return result;\n    }\n\n    Node\
    \ pushed(int t) const {\n        Node node = (*pool)[t];\n        if (node.rev)\
    \ {\n            std::swap(node.l, node.r);\n            node.l = reversed_node(node.l);\n\
    \            node.r = reversed_node(node.r);\n        }\n        return node;\n\
    \    }\n\n    int merge(int l, int r, std::uint32_t& state) const {\n        if\
    \ (l == -1 || r == -1) return l == -1 ? r : l;\n        int left_size = subtree_size(l);\n\
    \        assert(left_size <= std::numeric_limits<int>::max() - subtree_size(r));\n\
    \        if (detail::array_random_rank(state, left_size + subtree_size(r)) < left_size)\
    \ {\n            Node node = pushed(l);\n            int right = merge(node.r,\
    \ r, state);\n            return make_node(std::move(node.val), false, node.l,\
    \ right);\n        }\n        Node node = pushed(r);\n        int left = merge(l,\
    \ node.l, state);\n        return make_node(std::move(node.val), false, left,\
    \ node.r);\n    }\n\n    PersistentDynamicMonoidArray join(int a, int b, int c\
    \ = -1, int d = -1) const {\n        std::uint32_t state = rng_state;\n      \
    \  int left = merge(a, b, state);\n        int right = merge(c, d, state);\n \
    \       int result = merge(left, right, state);\n        return make_version(result,\
    \ state);\n    }\n\n    std::pair<int, int> split_node(int t, int pos) const {\n\
    \        if (pos == 0) return {-1, t};\n        if (pos == subtree_size(t)) return\
    \ {t, -1};\n        Node node = pushed(t);\n        int left_count = subtree_size(node.l);\n\
    \        if (pos <= left_count) {\n            auto [a, b] = split_node(node.l,\
    \ pos);\n            return {a, make_node(std::move(node.val), false, b, node.r)};\n\
    \        }\n        auto [a, b] = split_node(node.r, pos - left_count - 1);\n\
    \        return {make_node(std::move(node.val), false, node.l, a), b};\n    }\n\
    \n    int set_node(int t, int pos, T val) const {\n        Node node = pushed(t);\n\
    \        int left_count = subtree_size(node.l);\n        if (pos < left_count)\
    \ {\n            int l = set_node(node.l, pos, std::move(val));\n            return\
    \ make_node(std::move(node.val), false, l, node.r);\n        }\n        if (pos\
    \ == left_count) {\n            return make_node(std::move(val), false, node.l,\
    \ node.r);\n        }\n        int r = set_node(node.r, pos - left_count - 1,\
    \ std::move(val));\n        return make_node(std::move(node.val), false, node.l,\
    \ r);\n    }\n\n    void pull(int t) const {\n        Node& node = (*pool)[t];\n\
    \        node.prod = Monoid::op(Monoid::op(node_prod(node.l), node.val), node_prod(node.r));\n\
    \        if constexpr (!value_commutative) {\n            node.rprod = Monoid::op(Monoid::op(node_rprod(node.r),\
    \ node.val), node_rprod(node.l));\n            if (node.rev) std::swap(node.prod,\
    \ node.rprod);\n        }\n    }\n\n    int set_node_inplace(int t, int pos, T\
    \ val, bool inherited_reversed = false) const {\n        t = pool->clone_if_shared(t);\n\
    \        const bool reversed = inherited_reversed ^ (*pool)[t].rev;\n        const\
    \ int logical_left = reversed ? (*pool)[t].r : (*pool)[t].l;\n        const int\
    \ left_count = subtree_size(logical_left);\n        if (pos < left_count) {\n\
    \            int child = set_node_inplace(logical_left, pos, std::move(val), reversed);\n\
    \            if (reversed) {\n                pool->replace((*pool)[t].r, child);\n\
    \            } else {\n                pool->replace((*pool)[t].l, child);\n \
    \           }\n        } else if (pos == left_count) {\n            (*pool)[t].val\
    \ = std::move(val);\n        } else {\n            const int logical_right = reversed\
    \ ? (*pool)[t].l : (*pool)[t].r;\n            int child = set_node_inplace(logical_right,\
    \ pos - left_count - 1, std::move(val), reversed);\n            if (reversed)\
    \ {\n                pool->replace((*pool)[t].l, child);\n            } else {\n\
    \                pool->replace((*pool)[t].r, child);\n            }\n        }\n\
    \        pull(t);\n        return t;\n    }\n\n    int find_node(int t, int pos)\
    \ const {\n        bool reversed = false;\n        while (t != -1) {\n       \
    \     const Node& node = (*pool)[t];\n            bool cur_reversed = reversed\
    \ ^ node.rev;\n            int l = cur_reversed ? node.r : node.l;\n         \
    \   int r = cur_reversed ? node.l : node.r;\n            int left_count = subtree_size(l);\n\
    \            if (pos < left_count) {\n                t = l;\n               \
    \ reversed = cur_reversed;\n            } else if (pos == left_count) {\n    \
    \            return t;\n            } else {\n                pos -= left_count\
    \ + 1;\n                t = r;\n                reversed = cur_reversed;\n   \
    \         }\n        }\n        return -1;\n    }\n\n    T prod_dfs(int t, int\
    \ ql, int qr, int offset, bool reversed = false) const {\n        if (t == -1\
    \ || qr <= offset || offset + (*pool)[t].count <= ql) return Monoid::id();\n \
    \       const Node& node = (*pool)[t];\n        if (ql <= offset && offset + node.count\
    \ <= qr) {\n            if constexpr (!value_commutative) {\n                if\
    \ (reversed) return node.rprod;\n            }\n            return node.prod;\n\
    \        }\n        bool cur_reversed = reversed ^ node.rev;\n        int l =\
    \ cur_reversed ? node.r : node.l;\n        int r = cur_reversed ? node.l : node.r;\n\
    \        int left_count = subtree_size(l);\n        int node_pos = offset + left_count;\n\
    \        T res = prod_dfs(l, ql, qr, offset, cur_reversed);\n        if (ql <=\
    \ node_pos && node_pos < qr) res = Monoid::op(res, node.val);\n        return\
    \ Monoid::op(res, prod_dfs(r, ql, qr, node_pos + 1, cur_reversed));\n    }\n\n\
    \    void dump_dfs(int t, std::vector<T>& res, bool reversed = false) const {\n\
    \        if (t == -1) return;\n        const Node& node = (*pool)[t];\n      \
    \  bool cur_reversed = reversed ^ node.rev;\n        int l = cur_reversed ? node.r\
    \ : node.l;\n        int r = cur_reversed ? node.l : node.r;\n        dump_dfs(l,\
    \ res, cur_reversed);\n        res.push_back(node.val);\n        dump_dfs(r, res,\
    \ cur_reversed);\n    }\n\n    void dump_range_dfs(int t, int ql, int qr, int\
    \ offset, std::vector<T>& res, bool reversed = false) const {\n        if (t ==\
    \ -1 || qr <= offset || offset + (*pool)[t].count <= ql) return;\n        const\
    \ Node& node = (*pool)[t];\n        bool cur_reversed = reversed ^ node.rev;\n\
    \        int l = cur_reversed ? node.r : node.l;\n        int r = cur_reversed\
    \ ? node.l : node.r;\n        int left_count = subtree_size(l);\n        int node_pos\
    \ = offset + left_count;\n        dump_range_dfs(l, ql, qr, offset, res, cur_reversed);\n\
    \        if (ql <= node_pos && node_pos < qr) res.push_back(node.val);\n     \
    \   dump_range_dfs(r, ql, qr, node_pos + 1, res, cur_reversed);\n    }\n\n   \
    \ template <class Get>\n    int build(int first, int last, const Get& get) const\
    \ {\n        if (first == last) return -1;\n        int mid = first + (last -\
    \ first) / 2;\n        int l = build(first, mid, get);\n        int r = build(mid\
    \ + 1, last, get);\n        return make_node(get(mid), false, l, r);\n    }\n\n\
    \    int import_node(const PersistentDynamicMonoidArray& other, int t) const {\n\
    \        if (t == -1) return -1;\n        if (pool == other.pool) return t;\n\
    \        const Node& node = (*other.pool)[t];\n        int l = import_node(other,\
    \ node.l);\n        int r = import_node(other, node.r);\n        return make_node(node.val,\
    \ node.rev, l, r);\n    }\n\n    explicit PersistentDynamicMonoidArray(int node,\
    \ std::uint32_t state,\n                                          std::shared_ptr<Pool>\
    \ node_pool)\n        : root(node), rng_state(state), pool(std::move(node_pool))\
    \ {\n        pool->retain(root);\n    }\n\n    PersistentDynamicMonoidArray make_version(int\
    \ node, std::uint32_t state) const {\n        PersistentDynamicMonoidArray result(node,\
    \ state, pool);\n        pool->discard_unreferenced();\n        return result;\n\
    \    }\n\n   public:\n    PersistentDynamicMonoidArray()\n        : root(-1),\n\
    \          rng_state(std::uint32_t(std::chrono::steady_clock::now().time_since_epoch().count())),\n\
    \          pool(std::make_shared<Pool>()) {\n        if (rng_state == 0) rng_state\
    \ = 1;\n    }\n\n    explicit PersistentDynamicMonoidArray(int n) : PersistentDynamicMonoidArray(n,\
    \ Monoid::id()) {}\n\n    PersistentDynamicMonoidArray(int n, const T& value)\
    \ : PersistentDynamicMonoidArray() {\n        assert(0 <= n);\n        pool->reserve(n);\n\
    \        root = build(0, n, [&](int) { return value; });\n        pool->retain(root);\n\
    \        pool->discard_unreferenced();\n    }\n\n    explicit PersistentDynamicMonoidArray(const\
    \ std::vector<T>& v) : PersistentDynamicMonoidArray() {\n        pool->reserve(v.size());\n\
    \        root = build(0, int(v.size()), [&](int i) { return v[i]; });\n      \
    \  pool->retain(root);\n        pool->discard_unreferenced();\n    }\n\n    explicit\
    \ PersistentDynamicMonoidArray(std::vector<T>&& v) : PersistentDynamicMonoidArray()\
    \ {\n        pool->reserve(v.size());\n        root = build(0, int(v.size()),\
    \ [&](int i) { return std::move(v[i]); });\n        pool->retain(root);\n    \
    \    pool->discard_unreferenced();\n    }\n\n    template <typename U>\n     \
    \   requires(!std::same_as<U, T>) && (requires(U x) { Monoid::make(x); } || std::convertible_to<U,\
    \ T>)\n    explicit PersistentDynamicMonoidArray(const std::vector<U>& v) : PersistentDynamicMonoidArray()\
    \ {\n        pool->reserve(v.size());\n        root = build(0, int(v.size()),\
    \ [&](int i) { return make_value(v[i]); });\n        pool->retain(root);\n   \
    \     pool->discard_unreferenced();\n    }\n\n    PersistentDynamicMonoidArray(std::initializer_list<T>\
    \ init)\n        : PersistentDynamicMonoidArray(std::vector<T>(init)) {}\n\n \
    \   PersistentDynamicMonoidArray(const PersistentDynamicMonoidArray& other)\n\
    \        : root(other.root), rng_state(other.rng_state), pool(other.pool) {\n\
    \        if (pool) pool->retain(root);\n    }\n\n    PersistentDynamicMonoidArray(PersistentDynamicMonoidArray&&\
    \ other) noexcept\n        : root(other.root), rng_state(other.rng_state), pool(std::move(other.pool))\
    \ {\n        other.root = -1;\n    }\n\n    PersistentDynamicMonoidArray& operator=(const\
    \ PersistentDynamicMonoidArray& other) {\n        if (this == &other) return *this;\n\
    \        if (other.pool) other.pool->retain(other.root);\n        if (pool) pool->release(root);\n\
    \        root = other.root;\n        rng_state = other.rng_state;\n        pool\
    \ = other.pool;\n        return *this;\n    }\n\n    PersistentDynamicMonoidArray&\
    \ operator=(PersistentDynamicMonoidArray&& other) noexcept {\n        if (this\
    \ == &other) return *this;\n        if (pool) pool->release(root);\n        root\
    \ = other.root;\n        rng_state = other.rng_state;\n        pool = std::move(other.pool);\n\
    \        other.root = -1;\n        return *this;\n    }\n\n    ~PersistentDynamicMonoidArray()\
    \ {\n        if (pool) pool->release(root);\n    }\n\n    int size() const {\n\
    \        return subtree_size(root);\n    }\n\n    bool empty() const {\n     \
    \   return size() == 0;\n    }\n\n    void release() {\n        if (pool) pool->release(root);\n\
    \        root = -1;\n        pool = std::make_shared<Pool>();\n    }\n\n    std::size_t\
    \ node_count() const { return pool ? pool->size() : 0; }\n\n    PersistentDynamicMonoidArray\
    \ clear() const {\n        return make_version(-1, rng_state);\n    }\n\n    PersistentDynamicMonoidArray\
    \ insert(int pos, T value) const {\n        assert(0 <= pos && pos <= size());\n\
    \        int node = make_node(std::move(value), false, -1, -1);\n        auto\
    \ [l, r] = split_node(root, pos);\n        return join(l, node, r);\n    }\n\n\
    \    PersistentDynamicMonoidArray insert(int pos, const std::vector<T>& v) const\
    \ {\n        assert(0 <= pos && pos <= size());\n        if (v.empty()) return\
    \ *this;\n        int mid = build(0, int(v.size()), [&](int i) { return v[i];\
    \ });\n        auto [l, r] = split_node(root, pos);\n        return join(l, mid,\
    \ r);\n    }\n\n    PersistentDynamicMonoidArray insert(int pos, std::vector<T>&&\
    \ v) const {\n        assert(0 <= pos && pos <= size());\n        if (v.empty())\
    \ return *this;\n        int mid = build(0, int(v.size()), [&](int i) { return\
    \ std::move(v[i]); });\n        auto [l, r] = split_node(root, pos);\n       \
    \ return join(l, mid, r);\n    }\n\n    PersistentDynamicMonoidArray insert(int\
    \ pos, std::initializer_list<T> init) const {\n        return insert(pos, std::vector<T>(init));\n\
    \    }\n\n    PersistentDynamicMonoidArray insert(int pos, const PersistentDynamicMonoidArray&\
    \ other) const {\n        assert(0 <= pos && pos <= size());\n        if (other.empty())\
    \ return *this;\n        int mid = import_node(other, other.root);\n        auto\
    \ [l, r] = split_node(root, pos);\n        return join(l, mid, r);\n    }\n\n\
    \    PersistentDynamicMonoidArray push_back(T value) const {\n        return insert(size(),\
    \ std::move(value));\n    }\n\n    PersistentDynamicMonoidArray push_front(T value)\
    \ const {\n        return insert(0, std::move(value));\n    }\n\n    PersistentDynamicMonoidArray\
    \ append(const std::vector<T>& v) const {\n        return insert(size(), v);\n\
    \    }\n\n    PersistentDynamicMonoidArray append(std::vector<T>&& v) const {\n\
    \        return insert(size(), std::move(v));\n    }\n\n    PersistentDynamicMonoidArray\
    \ append(const PersistentDynamicMonoidArray& other) const {\n        return insert(size(),\
    \ other);\n    }\n\n    PersistentDynamicMonoidArray erase(int pos) const {\n\
    \        assert(0 <= pos && pos < size());\n        auto [a, b] = split_node(root,\
    \ pos);\n        auto [mid, c] = split_node(b, 1);\n        (void)mid;\n     \
    \   return join(a, c);\n    }\n\n    PersistentDynamicMonoidArray erase(int l,\
    \ int r) const {\n        assert(0 <= l && l <= r && r <= size());\n        if\
    \ (l == r) return *this;\n        auto [a, b] = split_node(root, l);\n       \
    \ auto [mid, c] = split_node(b, r - l);\n        (void)mid;\n        return join(a,\
    \ c);\n    }\n\n    PersistentDynamicMonoidArray pop_back() const {\n        assert(!empty());\n\
    \        return erase(size() - 1);\n    }\n\n    PersistentDynamicMonoidArray\
    \ pop_front() const {\n        assert(!empty());\n        return erase(0);\n \
    \   }\n\n    T get(int pos) const {\n        assert(0 <= pos && pos < size());\n\
    \        return (*pool)[find_node(root, pos)].val;\n    }\n\n    T operator[](int\
    \ pos) const {\n        return get(pos);\n    }\n\n    T front() const {\n   \
    \     assert(!empty());\n        return get(0);\n    }\n\n    T back() const {\n\
    \        assert(!empty());\n        return get(size() - 1);\n    }\n\n    PersistentDynamicMonoidArray\
    \ set(int pos, T value) const {\n        assert(0 <= pos && pos < size());\n \
    \       return make_version(set_node(root, pos, std::move(value)), rng_state);\n\
    \    }\n\n    void set_inplace(int pos, T value) {\n        assert(0 <= pos &&\
    \ pos < size());\n        int next_root = set_node_inplace(root, pos, std::move(value));\n\
    \        pool->replace(root, next_root);\n        pool->discard_unreferenced();\n\
    \    }\n\n    PersistentDynamicMonoidArray reverse(int l, int r) const {\n   \
    \     assert(0 <= l && l <= r && r <= size());\n        if (l == r) return *this;\n\
    \        auto [a, b] = split_node(root, l);\n        auto [mid, c] = split_node(b,\
    \ r - l);\n        return join(a, reversed_node(mid), c);\n    }\n\n    PersistentDynamicMonoidArray\
    \ reverse() const {\n        return make_version(reversed_node(root), rng_state);\n\
    \    }\n\n    PersistentDynamicMonoidArray rotate(int l, int m, int r) const {\n\
    \        assert(0 <= l && l <= m && m <= r && r <= size());\n        if (l ==\
    \ m || m == r) return *this;\n        auto [a, b] = split_node(root, l);\n   \
    \     auto [c, d] = split_node(b, m - l);\n        auto [e, f] = split_node(d,\
    \ r - m);\n        return join(a, e, c, f);\n    }\n\n    T prod(int l, int r)\
    \ const {\n        assert(0 <= l && l <= r && r <= size());\n        if (l ==\
    \ r) return Monoid::id();\n        return prod_dfs(root, l, r, 0);\n    }\n\n\
    \    T all_prod() const {\n        return root == -1 ? Monoid::id() : (*pool)[root].prod;\n\
    \    }\n\n    std::pair<PersistentDynamicMonoidArray, PersistentDynamicMonoidArray>\
    \ split(int pos) const {\n        assert(0 <= pos && pos <= size());\n       \
    \ auto [l, r] = split_node(root, pos);\n        PersistentDynamicMonoidArray left(l,\
    \ rng_state, pool);\n        PersistentDynamicMonoidArray right(r, rng_state,\
    \ pool);\n        pool->discard_unreferenced();\n        return {std::move(left),\
    \ std::move(right)};\n    }\n\n    PersistentDynamicMonoidArray split_off(int\
    \ pos) const {\n        assert(0 <= pos && pos <= size());\n        return make_version(split_node(root,\
    \ pos).second, rng_state);\n    }\n\n    std::vector<T> to_vector() const {\n\
    \        std::vector<T> res;\n        res.reserve(size());\n        dump_dfs(root,\
    \ res);\n        return res;\n    }\n\n    std::vector<T> to_vector(int l, int\
    \ r) const {\n        assert(0 <= l && l <= r && r <= size());\n        std::vector<T>\
    \ res;\n        res.reserve(r - l);\n        dump_range_dfs(root, l, r, 0, res);\n\
    \        return res;\n    }\n};\n\n}  // namespace ds\n}  // namespace m1une\n\
    \n\n#line 4 \"verify/ds/dynamic_array/persistent_dynamic_monoid_array.test.cpp\"\
    \n\n#include <algorithm>\n#line 1 \"utilities/fast_io.hpp\"\n\n\n\n#line 5 \"\
    utilities/fast_io.hpp\"\n#include <array>\n#include <cerrno>\n#include <charconv>\n\
    #line 9 \"utilities/fast_io.hpp\"\n#include <cstdio>\n#include <cstdlib>\n#line\
    \ 12 \"utilities/fast_io.hpp\"\n#include <cstring>\n#include <iterator>\n#include\
    \ <string>\n#include <sys/stat.h>\n#line 18 \"utilities/fast_io.hpp\"\n#include\
    \ <unistd.h>\n#line 20 \"utilities/fast_io.hpp\"\n\nnamespace m1une {\nnamespace\
    \ utilities {\n\nstruct FastOutput;\n\nnamespace internal {\n\n// Shared with\
    \ the convenience helpers in template.hpp.\ninline FastOutput* standard_output_instance\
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
    \ m1une\n\n\n#line 8 \"verify/ds/dynamic_array/persistent_dynamic_monoid_array.test.cpp\"\
    \n#include <numeric>\n#include <random>\n#line 13 \"verify/ds/dynamic_array/persistent_dynamic_monoid_array.test.cpp\"\
    \n\n#line 1 \"monoid/add.hpp\"\n\n\n\nnamespace m1une {\nnamespace monoid {\n\n\
    // Monoid for addition (Range Sum).\ntemplate <typename T>\nstruct Add {\n   \
    \ using value_type = T;\n    static constexpr bool commutative = true;\n\n   \
    \ // Returns the identity element for addition, which is 0.\n    static constexpr\
    \ T id() {\n        return T(0);\n    }\n\n    // Returns the sum of a and b.\n\
    \    static constexpr T op(const T& a, const T& b) {\n        return a + b;\n\
    \    }\n\n    static constexpr T inv(const T& x) {\n        return -x;\n    }\n\
    };\n\n}  // namespace monoid\n}  // namespace m1une\n\n\n#line 15 \"verify/ds/dynamic_array/persistent_dynamic_monoid_array.test.cpp\"\
    \n\nstruct StringMonoid {\n    using value_type = std::string;\n\n    static std::string\
    \ id() {\n        return \"\";\n    }\n\n    static std::string op(const std::string&\
    \ a, const std::string& b) {\n        return a + b;\n    }\n};\n\nstd::string\
    \ join(const std::vector<std::string>& a, int l, int r) {\n    std::string res;\n\
    \    for (int i = l; i < r; i++) res += a[i];\n    return res;\n}\n\nint main()\
    \ {\n    m1une::utilities::FastInput fast_input;\n    m1une::utilities::FastOutput\
    \ fast_output;\n\n    using Array = m1une::ds::PersistentDynamicMonoidArray<StringMonoid>;\n\
    \n    Array a = {\"a\", \"b\", \"c\", \"d\", \"e\"};\n    Array b = a.insert(2,\
    \ \"X\");\n    Array c = b.reverse(1, 5);\n    Array d = c.rotate(1, 3, 6);\n\
    \    Array e = d.set(0, \"Z\");\n    Array f = e.erase(2);\n\n    assert(a.to_vector()\
    \ == (std::vector<std::string>{\"a\", \"b\", \"c\", \"d\", \"e\"}));\n    assert(b.to_vector()\
    \ == (std::vector<std::string>{\"a\", \"b\", \"X\", \"c\", \"d\", \"e\"}));\n\
    \    assert(c.to_vector() == (std::vector<std::string>{\"a\", \"d\", \"c\", \"\
    X\", \"b\", \"e\"}));\n    assert(d.to_vector() == (std::vector<std::string>{\"\
    a\", \"X\", \"b\", \"e\", \"d\", \"c\"}));\n    assert(e.to_vector() == (std::vector<std::string>{\"\
    Z\", \"X\", \"b\", \"e\", \"d\", \"c\"}));\n    assert(f.to_vector() == (std::vector<std::string>{\"\
    Z\", \"X\", \"e\", \"d\", \"c\"}));\n    assert(c.prod(0, c.size()) == \"adcXbe\"\
    );\n    assert(c.prod(1, 5) == \"dcXb\");\n    assert(f.all_prod() == \"ZXedc\"\
    );\n    assert(f.get(2) == \"e\");\n    assert(f.front() == \"Z\");\n    assert(f.back()\
    \ == \"c\");\n\n    auto [left, right] = f.split(2);\n    assert(left.to_vector()\
    \ == (std::vector<std::string>{\"Z\", \"X\"}));\n    assert(right.to_vector()\
    \ == (std::vector<std::string>{\"e\", \"d\", \"c\"}));\n    assert(left.append(right).to_vector()\
    \ == f.to_vector());\n    assert(f.split_off(3).to_vector() == (std::vector<std::string>{\"\
    d\", \"c\"}));\n    assert(f.clear().empty());\n\n    std::mt19937 rng(1);\n \
    \   std::vector<std::pair<Array, std::vector<std::string>>> versions;\n    versions.push_back({Array(),\
    \ {}});\n    for (int step = 0; step < 300; step++) {\n        int id = int(rng()\
    \ % versions.size());\n        Array cur = versions[id].first;\n        std::vector<std::string>\
    \ expected = versions[id].second;\n        assert(cur.to_vector() == expected);\n\
    \n        Array next = cur;\n        std::vector<std::string> next_expected =\
    \ expected;\n        int op = int(rng() % 8);\n        if (op == 0 || next_expected.empty())\
    \ {\n            int pos = int(rng() % (next_expected.size() + 1));\n        \
    \    std::string value(1, char('a' + int(rng() % 26)));\n            next = cur.insert(pos,\
    \ value);\n            next_expected.insert(next_expected.begin() + pos, value);\n\
    \        } else if (op == 1) {\n            int pos = int(rng() % next_expected.size());\n\
    \            next = cur.erase(pos);\n            next_expected.erase(next_expected.begin()\
    \ + pos);\n        } else if (op == 2) {\n            int l = int(rng() % (next_expected.size()\
    \ + 1));\n            int r = int(rng() % (next_expected.size() + 1));\n     \
    \       if (l > r) std::swap(l, r);\n            next = cur.erase(l, r);\n   \
    \         next_expected.erase(next_expected.begin() + l, next_expected.begin()\
    \ + r);\n        } else if (op == 3) {\n            int pos = int(rng() % next_expected.size());\n\
    \            std::string value(1, char('A' + int(rng() % 26)));\n            next\
    \ = cur.set(pos, value);\n            next_expected[pos] = value;\n        } else\
    \ if (op == 4) {\n            int l = int(rng() % (next_expected.size() + 1));\n\
    \            int r = int(rng() % (next_expected.size() + 1));\n            if\
    \ (l > r) std::swap(l, r);\n            next = cur.reverse(l, r);\n          \
    \  std::reverse(next_expected.begin() + l, next_expected.begin() + r);\n     \
    \   } else if (op == 5) {\n            int l = int(rng() % (next_expected.size()\
    \ + 1));\n            int m = int(rng() % (next_expected.size() + 1));\n     \
    \       int r = int(rng() % (next_expected.size() + 1));\n            if (l >\
    \ m) std::swap(l, m);\n            if (m > r) std::swap(m, r);\n            if\
    \ (l > m) std::swap(l, m);\n            next = cur.rotate(l, m, r);\n        \
    \    std::rotate(next_expected.begin() + l, next_expected.begin() + m, next_expected.begin()\
    \ + r);\n        } else if (op == 6 && next_expected.size() < 80) {\n        \
    \    int other_id = int(rng() % versions.size());\n            next = cur.append(versions[other_id].first);\n\
    \            next_expected.insert(next_expected.end(), versions[other_id].second.begin(),\
    \ versions[other_id].second.end());\n        } else {\n            next = cur.reverse();\n\
    \            std::reverse(next_expected.begin(), next_expected.end());\n     \
    \   }\n\n        assert(cur.to_vector() == expected);\n        assert(next.to_vector()\
    \ == next_expected);\n        assert(next.all_prod() == join(next_expected, 0,\
    \ int(next_expected.size())));\n        for (int l = 0; l <= int(next_expected.size());\
    \ l++) {\n            for (int r = l; r <= int(next_expected.size()); r++) {\n\
    \                assert(next.prod(l, r) == join(next_expected, l, r));\n     \
    \       }\n        }\n        if (!next_expected.empty()) {\n            int pos\
    \ = int(rng() % next_expected.size());\n            assert(next[pos] == next_expected[pos]);\n\
    \        }\n        int split_pos = int(rng() % (next_expected.size() + 1));\n\
    \        auto [prefix, suffix] = next.split(split_pos);\n        assert(prefix.to_vector()\
    \ == std::vector<std::string>(next_expected.begin(), next_expected.begin() + split_pos));\n\
    \        assert(suffix.to_vector() == std::vector<std::string>(next_expected.begin()\
    \ + split_pos, next_expected.end()));\n\n        if (next_expected.size() <= 100)\
    \ versions.push_back({next, next_expected});\n    }\n\n    int size, query_count;\n\
    \    fast_input >> size >> query_count;\n    std::vector<long long> values(size);\n\
    \    for (long long& value : values) fast_input >> value;\n\n    using SumArray\
    \ =\n        m1une::ds::PersistentDynamicMonoidArray<m1une::monoid::Add<long long>>;\n\
    \    SumArray current(values);\n    while (query_count--) {\n        int type,\
    \ left_index, right_index;\n        fast_input >> type >> left_index >> right_index;\n\
    \        if (type == 0) {\n            current = current.reverse(left_index, right_index);\n\
    \        } else {\n            fast_output << current.prod(left_index, right_index)\
    \ << '\\n';\n        }\n    }\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/range_reverse_range_sum\"\
    \n\n#include \"../../../ds/dynamic_array/persistent_dynamic_monoid_array.hpp\"\
    \n\n#include <algorithm>\n#include <cassert>\n#include \"../../../utilities/fast_io.hpp\"\
    \n#include <numeric>\n#include <random>\n#include <string>\n#include <utility>\n\
    #include <vector>\n\n#include \"../../../monoid/add.hpp\"\n\nstruct StringMonoid\
    \ {\n    using value_type = std::string;\n\n    static std::string id() {\n  \
    \      return \"\";\n    }\n\n    static std::string op(const std::string& a,\
    \ const std::string& b) {\n        return a + b;\n    }\n};\n\nstd::string join(const\
    \ std::vector<std::string>& a, int l, int r) {\n    std::string res;\n    for\
    \ (int i = l; i < r; i++) res += a[i];\n    return res;\n}\n\nint main() {\n \
    \   m1une::utilities::FastInput fast_input;\n    m1une::utilities::FastOutput\
    \ fast_output;\n\n    using Array = m1une::ds::PersistentDynamicMonoidArray<StringMonoid>;\n\
    \n    Array a = {\"a\", \"b\", \"c\", \"d\", \"e\"};\n    Array b = a.insert(2,\
    \ \"X\");\n    Array c = b.reverse(1, 5);\n    Array d = c.rotate(1, 3, 6);\n\
    \    Array e = d.set(0, \"Z\");\n    Array f = e.erase(2);\n\n    assert(a.to_vector()\
    \ == (std::vector<std::string>{\"a\", \"b\", \"c\", \"d\", \"e\"}));\n    assert(b.to_vector()\
    \ == (std::vector<std::string>{\"a\", \"b\", \"X\", \"c\", \"d\", \"e\"}));\n\
    \    assert(c.to_vector() == (std::vector<std::string>{\"a\", \"d\", \"c\", \"\
    X\", \"b\", \"e\"}));\n    assert(d.to_vector() == (std::vector<std::string>{\"\
    a\", \"X\", \"b\", \"e\", \"d\", \"c\"}));\n    assert(e.to_vector() == (std::vector<std::string>{\"\
    Z\", \"X\", \"b\", \"e\", \"d\", \"c\"}));\n    assert(f.to_vector() == (std::vector<std::string>{\"\
    Z\", \"X\", \"e\", \"d\", \"c\"}));\n    assert(c.prod(0, c.size()) == \"adcXbe\"\
    );\n    assert(c.prod(1, 5) == \"dcXb\");\n    assert(f.all_prod() == \"ZXedc\"\
    );\n    assert(f.get(2) == \"e\");\n    assert(f.front() == \"Z\");\n    assert(f.back()\
    \ == \"c\");\n\n    auto [left, right] = f.split(2);\n    assert(left.to_vector()\
    \ == (std::vector<std::string>{\"Z\", \"X\"}));\n    assert(right.to_vector()\
    \ == (std::vector<std::string>{\"e\", \"d\", \"c\"}));\n    assert(left.append(right).to_vector()\
    \ == f.to_vector());\n    assert(f.split_off(3).to_vector() == (std::vector<std::string>{\"\
    d\", \"c\"}));\n    assert(f.clear().empty());\n\n    std::mt19937 rng(1);\n \
    \   std::vector<std::pair<Array, std::vector<std::string>>> versions;\n    versions.push_back({Array(),\
    \ {}});\n    for (int step = 0; step < 300; step++) {\n        int id = int(rng()\
    \ % versions.size());\n        Array cur = versions[id].first;\n        std::vector<std::string>\
    \ expected = versions[id].second;\n        assert(cur.to_vector() == expected);\n\
    \n        Array next = cur;\n        std::vector<std::string> next_expected =\
    \ expected;\n        int op = int(rng() % 8);\n        if (op == 0 || next_expected.empty())\
    \ {\n            int pos = int(rng() % (next_expected.size() + 1));\n        \
    \    std::string value(1, char('a' + int(rng() % 26)));\n            next = cur.insert(pos,\
    \ value);\n            next_expected.insert(next_expected.begin() + pos, value);\n\
    \        } else if (op == 1) {\n            int pos = int(rng() % next_expected.size());\n\
    \            next = cur.erase(pos);\n            next_expected.erase(next_expected.begin()\
    \ + pos);\n        } else if (op == 2) {\n            int l = int(rng() % (next_expected.size()\
    \ + 1));\n            int r = int(rng() % (next_expected.size() + 1));\n     \
    \       if (l > r) std::swap(l, r);\n            next = cur.erase(l, r);\n   \
    \         next_expected.erase(next_expected.begin() + l, next_expected.begin()\
    \ + r);\n        } else if (op == 3) {\n            int pos = int(rng() % next_expected.size());\n\
    \            std::string value(1, char('A' + int(rng() % 26)));\n            next\
    \ = cur.set(pos, value);\n            next_expected[pos] = value;\n        } else\
    \ if (op == 4) {\n            int l = int(rng() % (next_expected.size() + 1));\n\
    \            int r = int(rng() % (next_expected.size() + 1));\n            if\
    \ (l > r) std::swap(l, r);\n            next = cur.reverse(l, r);\n          \
    \  std::reverse(next_expected.begin() + l, next_expected.begin() + r);\n     \
    \   } else if (op == 5) {\n            int l = int(rng() % (next_expected.size()\
    \ + 1));\n            int m = int(rng() % (next_expected.size() + 1));\n     \
    \       int r = int(rng() % (next_expected.size() + 1));\n            if (l >\
    \ m) std::swap(l, m);\n            if (m > r) std::swap(m, r);\n            if\
    \ (l > m) std::swap(l, m);\n            next = cur.rotate(l, m, r);\n        \
    \    std::rotate(next_expected.begin() + l, next_expected.begin() + m, next_expected.begin()\
    \ + r);\n        } else if (op == 6 && next_expected.size() < 80) {\n        \
    \    int other_id = int(rng() % versions.size());\n            next = cur.append(versions[other_id].first);\n\
    \            next_expected.insert(next_expected.end(), versions[other_id].second.begin(),\
    \ versions[other_id].second.end());\n        } else {\n            next = cur.reverse();\n\
    \            std::reverse(next_expected.begin(), next_expected.end());\n     \
    \   }\n\n        assert(cur.to_vector() == expected);\n        assert(next.to_vector()\
    \ == next_expected);\n        assert(next.all_prod() == join(next_expected, 0,\
    \ int(next_expected.size())));\n        for (int l = 0; l <= int(next_expected.size());\
    \ l++) {\n            for (int r = l; r <= int(next_expected.size()); r++) {\n\
    \                assert(next.prod(l, r) == join(next_expected, l, r));\n     \
    \       }\n        }\n        if (!next_expected.empty()) {\n            int pos\
    \ = int(rng() % next_expected.size());\n            assert(next[pos] == next_expected[pos]);\n\
    \        }\n        int split_pos = int(rng() % (next_expected.size() + 1));\n\
    \        auto [prefix, suffix] = next.split(split_pos);\n        assert(prefix.to_vector()\
    \ == std::vector<std::string>(next_expected.begin(), next_expected.begin() + split_pos));\n\
    \        assert(suffix.to_vector() == std::vector<std::string>(next_expected.begin()\
    \ + split_pos, next_expected.end()));\n\n        if (next_expected.size() <= 100)\
    \ versions.push_back({next, next_expected});\n    }\n\n    int size, query_count;\n\
    \    fast_input >> size >> query_count;\n    std::vector<long long> values(size);\n\
    \    for (long long& value : values) fast_input >> value;\n\n    using SumArray\
    \ =\n        m1une::ds::PersistentDynamicMonoidArray<m1une::monoid::Add<long long>>;\n\
    \    SumArray current(values);\n    while (query_count--) {\n        int type,\
    \ left_index, right_index;\n        fast_input >> type >> left_index >> right_index;\n\
    \        if (type == 0) {\n            current = current.reverse(left_index, right_index);\n\
    \        } else {\n            fast_output << current.prod(left_index, right_index)\
    \ << '\\n';\n        }\n    }\n}\n"
  dependsOn:
  - ds/dynamic_array/persistent_dynamic_monoid_array.hpp
  - monoid/concept.hpp
  - ds/detail/dynamic_array_common.hpp
  - ds/detail/persistent_binary_node_pool.hpp
  - utilities/fast_io.hpp
  - monoid/add.hpp
  isVerificationFile: true
  path: verify/ds/dynamic_array/persistent_dynamic_monoid_array.test.cpp
  requiredBy: []
  timestamp: '2026-12-20 19:03:22+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/ds/dynamic_array/persistent_dynamic_monoid_array.test.cpp
layout: document
redirect_from:
- /verify/verify/ds/dynamic_array/persistent_dynamic_monoid_array.test.cpp
- /verify/verify/ds/dynamic_array/persistent_dynamic_monoid_array.test.cpp.html
title: verify/ds/dynamic_array/persistent_dynamic_monoid_array.test.cpp
---
