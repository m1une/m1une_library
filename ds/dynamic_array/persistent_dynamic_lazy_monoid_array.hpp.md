---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: acted_monoid/concept.hpp
    title: Acted Monoid Concept
  - icon: ':heavy_check_mark:'
    path: ds/detail/dynamic_array_common.hpp
    title: ds/detail/dynamic_array_common.hpp
  - icon: ':heavy_check_mark:'
    path: ds/detail/persistent_binary_node_pool.hpp
    title: ds/detail/persistent_binary_node_pool.hpp
  _extendedRequiredBy: []
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/ds/dynamic_array/persistent_dynamic_lazy_monoid_array.test.cpp
    title: verify/ds/dynamic_array/persistent_dynamic_lazy_monoid_array.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/ds/dynamic_array/persistent_dynamic_lazy_monoid_array_range_linear.test.cpp
    title: verify/ds/dynamic_array/persistent_dynamic_lazy_monoid_array_range_linear.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/ds/persistent_cow.test.cpp
    title: verify/ds/persistent_cow.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/ds/persistent_release.test.cpp
    title: verify/ds/persistent_release.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 1 \"ds/dynamic_array/persistent_dynamic_lazy_monoid_array.hpp\"\
    \n\n\n\n#include <cassert>\n#include <chrono>\n#include <concepts>\n#include <cstddef>\n\
    #include <cstdint>\n#include <initializer_list>\n#include <limits>\n#include <memory>\n\
    #include <utility>\n#include <vector>\n\n#line 1 \"acted_monoid/concept.hpp\"\n\
    \n\n\n#line 5 \"acted_monoid/concept.hpp\"\n\nnamespace m1une {\nnamespace acted_monoid\
    \ {\n\n// Concept defining the requirements for an Acted Monoid.\ntemplate <typename\
    \ AM>\nconcept IsActedMonoid = requires(typename AM::value_type a, typename AM::value_type\
    \ b, typename AM::operator_type f,\n                                 typename\
    \ AM::operator_type g) {\n    // 1. Value Monoid\n    typename AM::value_type;\n\
    \    { AM::id() } -> std::same_as<typename AM::value_type>;\n    { AM::op(a, b)\
    \ } -> std::same_as<typename AM::value_type>;\n\n    // 2. Operator Monoid\n \
    \   typename AM::operator_type;\n    { AM::op_id() } -> std::same_as<typename\
    \ AM::operator_type>;\n    { AM::op_comp(f, g) } -> std::same_as<typename AM::operator_type>;\
    \  // Composition order: f(g(x))\n\n    // 3. Mapping: Operator x Value -> Value\n\
    \    { AM::mapping(f, a) } -> std::same_as<typename AM::value_type>;\n};\n\n//\
    \ Concept for acted monoids whose value monoid is a commutative group.\n// The\
    \ value operation must obey commutativity and inverse laws.\ntemplate <typename\
    \ AM>\nconcept IsCommutativeActedGroup = IsActedMonoid<AM> && requires(typename\
    \ AM::value_type a) {\n    { AM::inv(a) } -> std::same_as<typename AM::value_type>;\n\
    };\n\n}  // namespace acted_monoid\n}  // namespace m1une\n\n\n#line 1 \"ds/detail/dynamic_array_common.hpp\"\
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
    \ detail\n}  // namespace ds\n}  // namespace m1une\n\n\n#line 18 \"ds/dynamic_array/persistent_dynamic_lazy_monoid_array.hpp\"\
    \n\nnamespace m1une {\nnamespace ds {\n\ntemplate <m1une::acted_monoid::IsActedMonoid\
    \ ActedMonoid>\nstruct PersistentDynamicLazyMonoidArray {\n    using T = typename\
    \ ActedMonoid::value_type;\n    using F = typename ActedMonoid::operator_type;\n\
    \n   private:\n    static constexpr bool value_commutative = detail::array_commutative<ActedMonoid>;\n\
    \    using ReverseProduct = detail::ArrayReverseProduct<ActedMonoid>;\n\n    struct\
    \ Node {\n        T val, prod;\n        [[no_unique_address]] ReverseProduct rprod;\n\
    \        F lazy;\n        int count;\n        int l, r;\n        bool rev;\n \
    \       bool has_lazy;\n\n        Node(T value, T product, ReverseProduct reverse_product,\
    \ F lazy_value, int node_count, int left,\n             int right, bool reversed,\
    \ bool lazy_flag)\n            : val(std::move(value)),\n              prod(std::move(product)),\n\
    \              rprod(std::move(reverse_product)),\n              lazy(std::move(lazy_value)),\n\
    \              count(node_count),\n              l(left),\n              r(right),\n\
    \              rev(reversed),\n              has_lazy(lazy_flag) {}\n    };\n\n\
    \    int root;\n    std::uint32_t rng_state;\n    using Pool = detail::PersistentBinaryNodePool<Node>;\n\
    \n    std::shared_ptr<Pool> pool;\n\n    int subtree_size(int t) const {\n   \
    \     return t == -1 ? 0 : (*pool)[t].count;\n    }\n\n    T node_prod(int t)\
    \ const {\n        return t == -1 ? ActedMonoid::id() : (*pool)[t].prod;\n   \
    \ }\n\n    T node_rprod(int t) const {\n        return t == -1 ? ActedMonoid::id()\
    \ : (*pool)[t].rprod;\n    }\n\n    template <typename U>\n    static T make_value(const\
    \ U& value) {\n        if constexpr (requires(U x) { ActedMonoid::make(x); })\
    \ {\n            return ActedMonoid::make(value);\n        } else {\n        \
    \    return static_cast<T>(value);\n        }\n    }\n\n    static T mapping_at(const\
    \ F& f, const T& value, long long ord) {\n        if constexpr (requires(F g,\
    \ T x, long long i) { ActedMonoid::mapping(g, x, i); }) {\n            return\
    \ ActedMonoid::mapping(f, value, ord);\n        } else {\n            return ActedMonoid::mapping(f,\
    \ value);\n        }\n    }\n\n    static F shift_operator(const F& f, long long\
    \ ord) {\n        if constexpr (requires(F g, long long i) { ActedMonoid::op_shift(g,\
    \ i); }) {\n            return ActedMonoid::op_shift(f, ord);\n        } else\
    \ {\n            return f;\n        }\n    }\n\n    static F reverse_operator(const\
    \ F& f, long long size) {\n        if constexpr (requires(F g, long long n) {\
    \ ActedMonoid::op_reverse(g, n); }) {\n            return ActedMonoid::op_reverse(f,\
    \ size);\n        } else {\n            return f;\n        }\n    }\n\n    F compose_for_child(const\
    \ F& inherited, int t, bool reversed, long long ord) const {\n        F shifted\
    \ = shift_operator(inherited, ord);\n        const Node& node = (*pool)[t];\n\
    \        if (!node.has_lazy) return shifted;\n        // A pending action follows\
    \ this node's logical order. An ancestor\n        // reversal changes its direction\
    \ before the child offset is applied.\n        F local = reversed ? reverse_operator(node.lazy,\
    \ node.count) : node.lazy;\n        return ActedMonoid::op_comp(shifted, shift_operator(local,\
    \ ord));\n    }\n\n    int make_raw_node(T val, T prod, ReverseProduct rprod,\
    \ F lazy, int count, bool rev, bool has_lazy, int l,\n                      int\
    \ r) const {\n        return pool->emplace(std::move(val), std::move(prod), std::move(rprod),\
    \ std::move(lazy), count,\n                             l, r, rev, has_lazy);\n\
    \    }\n\n    int make_node(T val, bool rev, int l, int r) const {\n        T\
    \ prod = ActedMonoid::op(ActedMonoid::op(node_prod(l), val), node_prod(r));\n\
    \        ReverseProduct rprod = [&]() -> ReverseProduct {\n            if constexpr\
    \ (value_commutative) return {};\n            else return ActedMonoid::op(ActedMonoid::op(node_rprod(r),\
    \ val), node_rprod(l));\n        }();\n        if constexpr (!value_commutative)\
    \ {\n            if (rev) std::swap(prod, rprod);\n        }\n        int count\
    \ = 1 + subtree_size(l) + subtree_size(r);\n        return make_raw_node(std::move(val),\
    \ std::move(prod), std::move(rprod), ActedMonoid::op_id(),\n                 \
    \            count, rev, false, l, r);\n    }\n\n    int reversed_node(int t)\
    \ const {\n        if (t == -1) return -1;\n        int result = pool->clone(t);\n\
    \        reverse_node_inplace(result);\n        return result;\n    }\n\n    void\
    \ all_apply_to_node(int t, const F& f) const {\n        Node& node = (*pool)[t];\n\
    \        int left_count = node.rev ? subtree_size(node.r) : subtree_size(node.l);\n\
    \        node.val = mapping_at(f, node.val, left_count);\n        node.prod =\
    \ mapping_at(f, node.prod, 0);\n        if constexpr (!value_commutative) {\n\
    \            node.rprod = mapping_at(reverse_operator(f, node.count), node.rprod,\
    \ 0);\n        }\n        node.lazy = ActedMonoid::op_comp(f, node.lazy);\n  \
    \      node.has_lazy = true;\n    }\n\n    // Propagate both tags into one copy\
    \ per child. The parent is a local\n    // value because split and merge immediately\
    \ rebuild it with a new edge.\n    Node pushed(int t) const {\n        Node node\
    \ = (*pool)[t];\n        if (!node.rev && !node.has_lazy) return node;\n     \
    \   if (node.rev) std::swap(node.l, node.r);\n        auto propagate = [&](int&\
    \ child, int offset) {\n            if (child == -1) return;\n            child\
    \ = pool->clone(child);\n            if (node.rev) reverse_node_inplace(child);\n\
    \            if (node.has_lazy) all_apply_to_node(child, shift_operator(node.lazy,\
    \ offset));\n        };\n        propagate(node.l, 0);\n        propagate(node.r,\
    \ subtree_size(node.l) + 1);\n        return node;\n    }\n\n    int merge(int\
    \ l, int r, std::uint32_t& state) const {\n        if (l == -1 || r == -1) return\
    \ l == -1 ? r : l;\n        int left_size = subtree_size(l);\n        assert(left_size\
    \ <= std::numeric_limits<int>::max() - subtree_size(r));\n        if (detail::array_random_rank(state,\
    \ left_size + subtree_size(r)) < left_size) {\n            Node node = pushed(l);\n\
    \            int right = merge(node.r, r, state);\n            return make_node(std::move(node.val),\
    \ false, node.l, right);\n        }\n        Node node = pushed(r);\n        int\
    \ left = merge(l, node.l, state);\n        return make_node(std::move(node.val),\
    \ false, left, node.r);\n    }\n\n    PersistentDynamicLazyMonoidArray join(int\
    \ a, int b, int c = -1, int d = -1) const {\n        std::uint32_t state = rng_state;\n\
    \        int left = merge(a, b, state);\n        int right = merge(c, d, state);\n\
    \        int result = merge(left, right, state);\n        return make_version(result,\
    \ state);\n    }\n\n    std::pair<int, int> split_node(int t, int pos) const {\n\
    \        if (pos == 0) return {-1, t};\n        if (pos == subtree_size(t)) return\
    \ {t, -1};\n        Node node = pushed(t);\n        int left_count = subtree_size(node.l);\n\
    \        if (pos <= left_count) {\n            auto [a, b] = split_node(node.l,\
    \ pos);\n            return {a, make_node(std::move(node.val), false, b, node.r)};\n\
    \        }\n        auto [a, b] = split_node(node.r, pos - left_count - 1);\n\
    \        return {make_node(std::move(node.val), false, node.l, a), b};\n    }\n\
    \n    void reverse_node_inplace(int t) const {\n        Node& node = (*pool)[t];\n\
    \        if constexpr (!value_commutative) std::swap(node.prod, node.rprod);\n\
    \        if (node.has_lazy) node.lazy = reverse_operator(node.lazy, node.count);\n\
    \        node.rev = !node.rev;\n    }\n\n    void pull(int t) const {\n      \
    \  Node& node = (*pool)[t];\n        node.prod = ActedMonoid::op(ActedMonoid::op(node_prod(node.l),\
    \ node.val), node_prod(node.r));\n        if constexpr (!value_commutative) {\n\
    \            node.rprod = ActedMonoid::op(ActedMonoid::op(node_rprod(node.r),\
    \ node.val), node_rprod(node.l));\n            if (node.rev) std::swap(node.prod,\
    \ node.rprod);\n        }\n    }\n\n    void push_inplace(int t) const {\n   \
    \     Node& node = (*pool)[t];\n        if (!node.rev && !node.has_lazy) return;\n\
    \        // Swapping owning edges leaves both reference counts unchanged.\n  \
    \      if (node.rev) std::swap(node.l, node.r);\n        auto propagate = [&](int&\
    \ child, int offset) {\n            if (child == -1) return;\n            pool->replace(child,\
    \ pool->clone_if_shared(child));\n            if (node.rev) reverse_node_inplace(child);\n\
    \            if (node.has_lazy) all_apply_to_node(child, shift_operator(node.lazy,\
    \ offset));\n        };\n        propagate(node.l, 0);\n        propagate(node.r,\
    \ subtree_size(node.l) + 1);\n        node.lazy = ActedMonoid::op_id();\n    \
    \    node.rev = false;\n        node.has_lazy = false;\n    }\n\n    int set_node_inplace(int\
    \ t, int pos, T val) const {\n        t = pool->clone_if_shared(t);\n        push_inplace(t);\n\
    \        int left_count = subtree_size((*pool)[t].l);\n        if (pos < left_count)\
    \ {\n            int child = set_node_inplace((*pool)[t].l, pos, std::move(val));\n\
    \            pool->replace((*pool)[t].l, child);\n        } else if (pos == left_count)\
    \ {\n            (*pool)[t].val = std::move(val);\n        } else {\n        \
    \    int child = set_node_inplace((*pool)[t].r, pos - left_count - 1, std::move(val));\n\
    \            pool->replace((*pool)[t].r, child);\n        }\n        pull(t);\n\
    \        return t;\n    }\n\n    int apply_node_inplace(int t, int offset, int\
    \ query_left, int query_right, const F& f) const {\n        if (t == -1 || query_right\
    \ <= offset || offset + subtree_size(t) <= query_left) return t;\n        t =\
    \ pool->clone_if_shared(t);\n        if (query_left <= offset && offset + subtree_size(t)\
    \ <= query_right) {\n            all_apply_to_node(t, shift_operator(f, offset\
    \ - query_left));\n            return t;\n        }\n        push_inplace(t);\n\
    \        int left_count = subtree_size((*pool)[t].l);\n        int child = apply_node_inplace((*pool)[t].l,\
    \ offset, query_left, query_right, f);\n        pool->replace((*pool)[t].l, child);\n\
    \        int position = offset + left_count;\n        if (query_left <= position\
    \ && position < query_right) {\n            (*pool)[t].val = mapping_at(shift_operator(f,\
    \ position - query_left), (*pool)[t].val, 0);\n        }\n        child = apply_node_inplace((*pool)[t].r,\
    \ position + 1, query_left, query_right, f);\n        pool->replace((*pool)[t].r,\
    \ child);\n        pull(t);\n        return t;\n    }\n\n    T get_value(int t,\
    \ int pos, F inherited, bool reversed = false) const {\n        while (t != -1)\
    \ {\n            const Node& node = (*pool)[t];\n            bool cur_reversed\
    \ = reversed ^ node.rev;\n            int l = cur_reversed ? node.r : node.l;\n\
    \            int r = cur_reversed ? node.l : node.r;\n            int left_count\
    \ = subtree_size(l);\n            if (pos < left_count) {\n                inherited\
    \ = compose_for_child(inherited, t, reversed, 0);\n                t = l;\n  \
    \              reversed = cur_reversed;\n            } else if (pos == left_count)\
    \ {\n                return mapping_at(inherited, node.val, left_count);\n   \
    \         } else {\n                pos -= left_count + 1;\n                inherited\
    \ = compose_for_child(inherited, t, reversed, left_count + 1);\n             \
    \   t = r;\n                reversed = cur_reversed;\n            }\n        }\n\
    \        return ActedMonoid::id();\n    }\n\n    T prod_dfs(int t, int ql, int\
    \ qr, int offset, const F& inherited, bool reversed = false) const {\n       \
    \ if (t == -1 || qr <= offset || offset + (*pool)[t].count <= ql) return ActedMonoid::id();\n\
    \        const Node& node = (*pool)[t];\n        bool cur_reversed = reversed\
    \ ^ node.rev;\n        if (ql <= offset && offset + node.count <= qr) {\n    \
    \        if constexpr (!value_commutative) {\n                if (reversed) return\
    \ mapping_at(inherited, node.rprod, 0);\n            }\n            return mapping_at(inherited,\
    \ node.prod, 0);\n        }\n        int l = cur_reversed ? node.r : node.l;\n\
    \        int r = cur_reversed ? node.l : node.r;\n        int left_count = subtree_size(l);\n\
    \        int node_pos = offset + left_count;\n        T res = prod_dfs(l, ql,\
    \ qr, offset, compose_for_child(inherited, t, reversed, 0), cur_reversed);\n \
    \       if (ql <= node_pos && node_pos < qr) res = ActedMonoid::op(res, mapping_at(inherited,\
    \ node.val, left_count));\n        return ActedMonoid::op(\n            res, prod_dfs(r,\
    \ ql, qr, node_pos + 1, compose_for_child(inherited, t, reversed, left_count +\
    \ 1),\n                          cur_reversed));\n    }\n\n    void dump_dfs(int\
    \ t, std::vector<T>& res, const F& inherited, bool reversed = false) const {\n\
    \        if (t == -1) return;\n        const Node& node = (*pool)[t];\n      \
    \  bool cur_reversed = reversed ^ node.rev;\n        int l = cur_reversed ? node.r\
    \ : node.l;\n        int r = cur_reversed ? node.l : node.r;\n        int left_count\
    \ = subtree_size(l);\n        dump_dfs(l, res, compose_for_child(inherited, t,\
    \ reversed, 0), cur_reversed);\n        res.push_back(mapping_at(inherited, node.val,\
    \ left_count));\n        dump_dfs(r, res, compose_for_child(inherited, t, reversed,\
    \ left_count + 1), cur_reversed);\n    }\n\n    void dump_range_dfs(int t, int\
    \ ql, int qr, int offset, std::vector<T>& res, const F& inherited,\n         \
    \               bool reversed = false) const {\n        if (t == -1 || qr <= offset\
    \ || offset + (*pool)[t].count <= ql) return;\n        const Node& node = (*pool)[t];\n\
    \        bool cur_reversed = reversed ^ node.rev;\n        int l = cur_reversed\
    \ ? node.r : node.l;\n        int r = cur_reversed ? node.l : node.r;\n      \
    \  int left_count = subtree_size(l);\n        int node_pos = offset + left_count;\n\
    \        dump_range_dfs(l, ql, qr, offset, res, compose_for_child(inherited, t,\
    \ reversed, 0), cur_reversed);\n        if (ql <= node_pos && node_pos < qr) res.push_back(mapping_at(inherited,\
    \ node.val, left_count));\n        dump_range_dfs(r, ql, qr, node_pos + 1, res,\
    \ compose_for_child(inherited, t, reversed, left_count + 1),\n               \
    \        cur_reversed);\n    }\n\n    template <class Get>\n    int build(int\
    \ first, int last, const Get& get) const {\n        if (first == last) return\
    \ -1;\n        int mid = first + (last - first) / 2;\n        int l = build(first,\
    \ mid, get);\n        int r = build(mid + 1, last, get);\n        return make_node(get(mid),\
    \ false, l, r);\n    }\n\n    int import_node(const PersistentDynamicLazyMonoidArray&\
    \ other, int t) const {\n        if (t == -1) return -1;\n        if (pool ==\
    \ other.pool) return t;\n        const Node& node = (*other.pool)[t];\n      \
    \  int l = import_node(other, node.l);\n        int r = import_node(other, node.r);\n\
    \        return make_raw_node(node.val, node.prod, node.rprod, node.lazy, node.count,\
    \ node.rev,\n                             node.has_lazy, l, r);\n    }\n\n   \
    \ explicit PersistentDynamicLazyMonoidArray(int node, std::uint32_t state,\n \
    \                                             std::shared_ptr<Pool> node_pool)\n\
    \        : root(node), rng_state(state), pool(std::move(node_pool)) {\n      \
    \  pool->retain(root);\n    }\n\n    PersistentDynamicLazyMonoidArray make_version(int\
    \ node, std::uint32_t state) const {\n        PersistentDynamicLazyMonoidArray\
    \ result(node, state, pool);\n        pool->discard_unreferenced();\n        return\
    \ result;\n    }\n\n   public:\n    PersistentDynamicLazyMonoidArray()\n     \
    \   : root(-1),\n          rng_state(std::uint32_t(std::chrono::steady_clock::now().time_since_epoch().count())),\n\
    \          pool(std::make_shared<Pool>()) {\n        if (rng_state == 0) rng_state\
    \ = 1;\n    }\n\n    explicit PersistentDynamicLazyMonoidArray(int n)\n      \
    \  : PersistentDynamicLazyMonoidArray(n, ActedMonoid::id()) {}\n\n    PersistentDynamicLazyMonoidArray(int\
    \ n, const T& value) : PersistentDynamicLazyMonoidArray() {\n        assert(0\
    \ <= n);\n        pool->reserve(n);\n        root = build(0, n, [&](int) { return\
    \ value; });\n        pool->retain(root);\n        pool->discard_unreferenced();\n\
    \    }\n\n    explicit PersistentDynamicLazyMonoidArray(const std::vector<T>&\
    \ v)\n        : PersistentDynamicLazyMonoidArray() {\n        pool->reserve(v.size());\n\
    \        root = build(0, int(v.size()), [&](int i) { return v[i]; });\n      \
    \  pool->retain(root);\n        pool->discard_unreferenced();\n    }\n\n    explicit\
    \ PersistentDynamicLazyMonoidArray(std::vector<T>&& v) : PersistentDynamicLazyMonoidArray()\
    \ {\n        pool->reserve(v.size());\n        root = build(0, int(v.size()),\
    \ [&](int i) { return std::move(v[i]); });\n        pool->retain(root);\n    \
    \    pool->discard_unreferenced();\n    }\n\n    template <typename U>\n     \
    \   requires(!std::same_as<U, T>) &&\n                (requires(U x) { ActedMonoid::make(x);\
    \ } || std::convertible_to<U, T>)\n    explicit PersistentDynamicLazyMonoidArray(const\
    \ std::vector<U>& v)\n        : PersistentDynamicLazyMonoidArray() {\n       \
    \ pool->reserve(v.size());\n        root = build(0, int(v.size()), [&](int i)\
    \ { return make_value(v[i]); });\n        pool->retain(root);\n        pool->discard_unreferenced();\n\
    \    }\n\n    PersistentDynamicLazyMonoidArray(std::initializer_list<T> init)\n\
    \        : PersistentDynamicLazyMonoidArray(std::vector<T>(init)) {}\n\n    PersistentDynamicLazyMonoidArray(const\
    \ PersistentDynamicLazyMonoidArray& other)\n        : root(other.root), rng_state(other.rng_state),\
    \ pool(other.pool) {\n        if (pool) pool->retain(root);\n    }\n\n    PersistentDynamicLazyMonoidArray(PersistentDynamicLazyMonoidArray&&\
    \ other) noexcept\n        : root(other.root), rng_state(other.rng_state), pool(std::move(other.pool))\
    \ {\n        other.root = -1;\n    }\n\n    PersistentDynamicLazyMonoidArray&\
    \ operator=(const PersistentDynamicLazyMonoidArray& other) {\n        if (this\
    \ == &other) return *this;\n        if (other.pool) other.pool->retain(other.root);\n\
    \        if (pool) pool->release(root);\n        root = other.root;\n        rng_state\
    \ = other.rng_state;\n        pool = other.pool;\n        return *this;\n    }\n\
    \n    PersistentDynamicLazyMonoidArray& operator=(PersistentDynamicLazyMonoidArray&&\
    \ other) noexcept {\n        if (this == &other) return *this;\n        if (pool)\
    \ pool->release(root);\n        root = other.root;\n        rng_state = other.rng_state;\n\
    \        pool = std::move(other.pool);\n        other.root = -1;\n        return\
    \ *this;\n    }\n\n    ~PersistentDynamicLazyMonoidArray() {\n        if (pool)\
    \ pool->release(root);\n    }\n\n    int size() const {\n        return subtree_size(root);\n\
    \    }\n\n    bool empty() const {\n        return size() == 0;\n    }\n\n   \
    \ void release() {\n        if (pool) pool->release(root);\n        root = -1;\n\
    \        pool = std::make_shared<Pool>();\n    }\n\n    std::size_t node_count()\
    \ const { return pool ? pool->size() : 0; }\n\n    PersistentDynamicLazyMonoidArray\
    \ clear() const {\n        return make_version(-1, rng_state);\n    }\n\n    PersistentDynamicLazyMonoidArray\
    \ insert(int pos, T value) const {\n        assert(0 <= pos && pos <= size());\n\
    \        int node = make_node(std::move(value), false, -1, -1);\n        auto\
    \ [l, r] = split_node(root, pos);\n        return join(l, node, r);\n    }\n\n\
    \    PersistentDynamicLazyMonoidArray insert(int pos, const std::vector<T>& v)\
    \ const {\n        assert(0 <= pos && pos <= size());\n        if (v.empty())\
    \ return *this;\n        int mid = build(0, int(v.size()), [&](int i) { return\
    \ v[i]; });\n        auto [l, r] = split_node(root, pos);\n        return join(l,\
    \ mid, r);\n    }\n\n    PersistentDynamicLazyMonoidArray insert(int pos, std::vector<T>&&\
    \ v) const {\n        assert(0 <= pos && pos <= size());\n        if (v.empty())\
    \ return *this;\n        int mid = build(0, int(v.size()), [&](int i) { return\
    \ std::move(v[i]); });\n        auto [l, r] = split_node(root, pos);\n       \
    \ return join(l, mid, r);\n    }\n\n    PersistentDynamicLazyMonoidArray insert(int\
    \ pos, std::initializer_list<T> init) const {\n        return insert(pos, std::vector<T>(init));\n\
    \    }\n\n    PersistentDynamicLazyMonoidArray insert(int pos, const PersistentDynamicLazyMonoidArray&\
    \ other) const {\n        assert(0 <= pos && pos <= size());\n        if (other.empty())\
    \ return *this;\n        int mid = import_node(other, other.root);\n        auto\
    \ [l, r] = split_node(root, pos);\n        return join(l, mid, r);\n    }\n\n\
    \    PersistentDynamicLazyMonoidArray push_back(T value) const {\n        return\
    \ insert(size(), std::move(value));\n    }\n\n    PersistentDynamicLazyMonoidArray\
    \ push_front(T value) const {\n        return insert(0, std::move(value));\n \
    \   }\n\n    PersistentDynamicLazyMonoidArray append(const std::vector<T>& v)\
    \ const {\n        return insert(size(), v);\n    }\n\n    PersistentDynamicLazyMonoidArray\
    \ append(std::vector<T>&& v) const {\n        return insert(size(), std::move(v));\n\
    \    }\n\n    PersistentDynamicLazyMonoidArray append(const PersistentDynamicLazyMonoidArray&\
    \ other) const {\n        return insert(size(), other);\n    }\n\n    PersistentDynamicLazyMonoidArray\
    \ erase(int pos) const {\n        assert(0 <= pos && pos < size());\n        auto\
    \ [a, b] = split_node(root, pos);\n        auto [mid, c] = split_node(b, 1);\n\
    \        (void)mid;\n        return join(a, c);\n    }\n\n    PersistentDynamicLazyMonoidArray\
    \ erase(int l, int r) const {\n        assert(0 <= l && l <= r && r <= size());\n\
    \        if (l == r) return *this;\n        auto [a, b] = split_node(root, l);\n\
    \        auto [mid, c] = split_node(b, r - l);\n        (void)mid;\n        return\
    \ join(a, c);\n    }\n\n    PersistentDynamicLazyMonoidArray pop_back() const\
    \ {\n        assert(!empty());\n        return erase(size() - 1);\n    }\n\n \
    \   PersistentDynamicLazyMonoidArray pop_front() const {\n        assert(!empty());\n\
    \        return erase(0);\n    }\n\n    T get(int pos) const {\n        assert(0\
    \ <= pos && pos < size());\n        return get_value(root, pos, ActedMonoid::op_id());\n\
    \    }\n\n    T operator[](int pos) const {\n        return get(pos);\n    }\n\
    \n    T front() const {\n        assert(!empty());\n        return get(0);\n \
    \   }\n\n    T back() const {\n        assert(!empty());\n        return get(size()\
    \ - 1);\n    }\n\n    PersistentDynamicLazyMonoidArray set(int pos, T value) const\
    \ {\n        assert(0 <= pos && pos < size());\n        auto result = *this;\n\
    \        result.set_inplace(pos, std::move(value));\n        return result;\n\
    \    }\n\n    void set_inplace(int pos, T value) {\n        assert(0 <= pos &&\
    \ pos < size());\n        int next_root = set_node_inplace(root, pos, std::move(value));\n\
    \        pool->replace(root, next_root);\n        pool->discard_unreferenced();\n\
    \    }\n\n    PersistentDynamicLazyMonoidArray reverse(int l, int r) const {\n\
    \        assert(0 <= l && l <= r && r <= size());\n        if (l == r) return\
    \ *this;\n        auto [a, b] = split_node(root, l);\n        auto [mid, c] =\
    \ split_node(b, r - l);\n        return join(a, reversed_node(mid), c);\n    }\n\
    \n    PersistentDynamicLazyMonoidArray reverse() const {\n        return make_version(reversed_node(root),\
    \ rng_state);\n    }\n\n    PersistentDynamicLazyMonoidArray rotate(int l, int\
    \ m, int r) const {\n        assert(0 <= l && l <= m && m <= r && r <= size());\n\
    \        if (l == m || m == r) return *this;\n        auto [a, b] = split_node(root,\
    \ l);\n        auto [c, d] = split_node(b, m - l);\n        auto [e, f] = split_node(d,\
    \ r - m);\n        return join(a, e, c, f);\n    }\n\n    PersistentDynamicLazyMonoidArray\
    \ apply(int pos, const F& f) const {\n        assert(0 <= pos && pos < size());\n\
    \        return apply(pos, pos + 1, f);\n    }\n\n    PersistentDynamicLazyMonoidArray\
    \ apply(int l, int r, const F& f) const {\n        assert(0 <= l && l <= r &&\
    \ r <= size());\n        if (l == r) return *this;\n        auto result = *this;\n\
    \        result.apply_inplace(l, r, f);\n        return result;\n    }\n\n   \
    \ void apply_inplace(int pos, const F& f) {\n        assert(0 <= pos && pos <\
    \ size());\n        apply_inplace(pos, pos + 1, f);\n    }\n\n    void apply_inplace(int\
    \ l, int r, const F& f) {\n        assert(0 <= l && l <= r && r <= size());\n\
    \        if (l == r) return;\n        int next_root = apply_node_inplace(root,\
    \ 0, l, r, f);\n        pool->replace(root, next_root);\n        pool->discard_unreferenced();\n\
    \    }\n\n    T prod(int l, int r) const {\n        assert(0 <= l && l <= r &&\
    \ r <= size());\n        if (l == r) return ActedMonoid::id();\n        return\
    \ prod_dfs(root, l, r, 0, ActedMonoid::op_id());\n    }\n\n    T all_prod() const\
    \ {\n        return root == -1 ? ActedMonoid::id() : (*pool)[root].prod;\n   \
    \ }\n\n    std::pair<PersistentDynamicLazyMonoidArray, PersistentDynamicLazyMonoidArray>\
    \ split(int pos) const {\n        assert(0 <= pos && pos <= size());\n       \
    \ auto [l, r] = split_node(root, pos);\n        PersistentDynamicLazyMonoidArray\
    \ left(l, rng_state, pool);\n        PersistentDynamicLazyMonoidArray right(r,\
    \ rng_state, pool);\n        pool->discard_unreferenced();\n        return {std::move(left),\
    \ std::move(right)};\n    }\n\n    PersistentDynamicLazyMonoidArray split_off(int\
    \ pos) const {\n        assert(0 <= pos && pos <= size());\n        return make_version(split_node(root,\
    \ pos).second, rng_state);\n    }\n\n    std::vector<T> to_vector() const {\n\
    \        std::vector<T> res;\n        res.reserve(size());\n        dump_dfs(root,\
    \ res, ActedMonoid::op_id());\n        return res;\n    }\n\n    std::vector<T>\
    \ to_vector(int l, int r) const {\n        assert(0 <= l && l <= r && r <= size());\n\
    \        std::vector<T> res;\n        res.reserve(r - l);\n        dump_range_dfs(root,\
    \ l, r, 0, res, ActedMonoid::op_id());\n        return res;\n    }\n};\n\n}  //\
    \ namespace ds\n}  // namespace m1une\n\n\n"
  code: "#ifndef M1UNE_PERSISTENT_DYNAMIC_LAZY_MONOID_ARRAY_HPP\n#define M1UNE_PERSISTENT_DYNAMIC_LAZY_MONOID_ARRAY_HPP\
    \ 1\n\n#include <cassert>\n#include <chrono>\n#include <concepts>\n#include <cstddef>\n\
    #include <cstdint>\n#include <initializer_list>\n#include <limits>\n#include <memory>\n\
    #include <utility>\n#include <vector>\n\n#include \"../../acted_monoid/concept.hpp\"\
    \n#include \"../detail/dynamic_array_common.hpp\"\n#include \"../detail/persistent_binary_node_pool.hpp\"\
    \n\nnamespace m1une {\nnamespace ds {\n\ntemplate <m1une::acted_monoid::IsActedMonoid\
    \ ActedMonoid>\nstruct PersistentDynamicLazyMonoidArray {\n    using T = typename\
    \ ActedMonoid::value_type;\n    using F = typename ActedMonoid::operator_type;\n\
    \n   private:\n    static constexpr bool value_commutative = detail::array_commutative<ActedMonoid>;\n\
    \    using ReverseProduct = detail::ArrayReverseProduct<ActedMonoid>;\n\n    struct\
    \ Node {\n        T val, prod;\n        [[no_unique_address]] ReverseProduct rprod;\n\
    \        F lazy;\n        int count;\n        int l, r;\n        bool rev;\n \
    \       bool has_lazy;\n\n        Node(T value, T product, ReverseProduct reverse_product,\
    \ F lazy_value, int node_count, int left,\n             int right, bool reversed,\
    \ bool lazy_flag)\n            : val(std::move(value)),\n              prod(std::move(product)),\n\
    \              rprod(std::move(reverse_product)),\n              lazy(std::move(lazy_value)),\n\
    \              count(node_count),\n              l(left),\n              r(right),\n\
    \              rev(reversed),\n              has_lazy(lazy_flag) {}\n    };\n\n\
    \    int root;\n    std::uint32_t rng_state;\n    using Pool = detail::PersistentBinaryNodePool<Node>;\n\
    \n    std::shared_ptr<Pool> pool;\n\n    int subtree_size(int t) const {\n   \
    \     return t == -1 ? 0 : (*pool)[t].count;\n    }\n\n    T node_prod(int t)\
    \ const {\n        return t == -1 ? ActedMonoid::id() : (*pool)[t].prod;\n   \
    \ }\n\n    T node_rprod(int t) const {\n        return t == -1 ? ActedMonoid::id()\
    \ : (*pool)[t].rprod;\n    }\n\n    template <typename U>\n    static T make_value(const\
    \ U& value) {\n        if constexpr (requires(U x) { ActedMonoid::make(x); })\
    \ {\n            return ActedMonoid::make(value);\n        } else {\n        \
    \    return static_cast<T>(value);\n        }\n    }\n\n    static T mapping_at(const\
    \ F& f, const T& value, long long ord) {\n        if constexpr (requires(F g,\
    \ T x, long long i) { ActedMonoid::mapping(g, x, i); }) {\n            return\
    \ ActedMonoid::mapping(f, value, ord);\n        } else {\n            return ActedMonoid::mapping(f,\
    \ value);\n        }\n    }\n\n    static F shift_operator(const F& f, long long\
    \ ord) {\n        if constexpr (requires(F g, long long i) { ActedMonoid::op_shift(g,\
    \ i); }) {\n            return ActedMonoid::op_shift(f, ord);\n        } else\
    \ {\n            return f;\n        }\n    }\n\n    static F reverse_operator(const\
    \ F& f, long long size) {\n        if constexpr (requires(F g, long long n) {\
    \ ActedMonoid::op_reverse(g, n); }) {\n            return ActedMonoid::op_reverse(f,\
    \ size);\n        } else {\n            return f;\n        }\n    }\n\n    F compose_for_child(const\
    \ F& inherited, int t, bool reversed, long long ord) const {\n        F shifted\
    \ = shift_operator(inherited, ord);\n        const Node& node = (*pool)[t];\n\
    \        if (!node.has_lazy) return shifted;\n        // A pending action follows\
    \ this node's logical order. An ancestor\n        // reversal changes its direction\
    \ before the child offset is applied.\n        F local = reversed ? reverse_operator(node.lazy,\
    \ node.count) : node.lazy;\n        return ActedMonoid::op_comp(shifted, shift_operator(local,\
    \ ord));\n    }\n\n    int make_raw_node(T val, T prod, ReverseProduct rprod,\
    \ F lazy, int count, bool rev, bool has_lazy, int l,\n                      int\
    \ r) const {\n        return pool->emplace(std::move(val), std::move(prod), std::move(rprod),\
    \ std::move(lazy), count,\n                             l, r, rev, has_lazy);\n\
    \    }\n\n    int make_node(T val, bool rev, int l, int r) const {\n        T\
    \ prod = ActedMonoid::op(ActedMonoid::op(node_prod(l), val), node_prod(r));\n\
    \        ReverseProduct rprod = [&]() -> ReverseProduct {\n            if constexpr\
    \ (value_commutative) return {};\n            else return ActedMonoid::op(ActedMonoid::op(node_rprod(r),\
    \ val), node_rprod(l));\n        }();\n        if constexpr (!value_commutative)\
    \ {\n            if (rev) std::swap(prod, rprod);\n        }\n        int count\
    \ = 1 + subtree_size(l) + subtree_size(r);\n        return make_raw_node(std::move(val),\
    \ std::move(prod), std::move(rprod), ActedMonoid::op_id(),\n                 \
    \            count, rev, false, l, r);\n    }\n\n    int reversed_node(int t)\
    \ const {\n        if (t == -1) return -1;\n        int result = pool->clone(t);\n\
    \        reverse_node_inplace(result);\n        return result;\n    }\n\n    void\
    \ all_apply_to_node(int t, const F& f) const {\n        Node& node = (*pool)[t];\n\
    \        int left_count = node.rev ? subtree_size(node.r) : subtree_size(node.l);\n\
    \        node.val = mapping_at(f, node.val, left_count);\n        node.prod =\
    \ mapping_at(f, node.prod, 0);\n        if constexpr (!value_commutative) {\n\
    \            node.rprod = mapping_at(reverse_operator(f, node.count), node.rprod,\
    \ 0);\n        }\n        node.lazy = ActedMonoid::op_comp(f, node.lazy);\n  \
    \      node.has_lazy = true;\n    }\n\n    // Propagate both tags into one copy\
    \ per child. The parent is a local\n    // value because split and merge immediately\
    \ rebuild it with a new edge.\n    Node pushed(int t) const {\n        Node node\
    \ = (*pool)[t];\n        if (!node.rev && !node.has_lazy) return node;\n     \
    \   if (node.rev) std::swap(node.l, node.r);\n        auto propagate = [&](int&\
    \ child, int offset) {\n            if (child == -1) return;\n            child\
    \ = pool->clone(child);\n            if (node.rev) reverse_node_inplace(child);\n\
    \            if (node.has_lazy) all_apply_to_node(child, shift_operator(node.lazy,\
    \ offset));\n        };\n        propagate(node.l, 0);\n        propagate(node.r,\
    \ subtree_size(node.l) + 1);\n        return node;\n    }\n\n    int merge(int\
    \ l, int r, std::uint32_t& state) const {\n        if (l == -1 || r == -1) return\
    \ l == -1 ? r : l;\n        int left_size = subtree_size(l);\n        assert(left_size\
    \ <= std::numeric_limits<int>::max() - subtree_size(r));\n        if (detail::array_random_rank(state,\
    \ left_size + subtree_size(r)) < left_size) {\n            Node node = pushed(l);\n\
    \            int right = merge(node.r, r, state);\n            return make_node(std::move(node.val),\
    \ false, node.l, right);\n        }\n        Node node = pushed(r);\n        int\
    \ left = merge(l, node.l, state);\n        return make_node(std::move(node.val),\
    \ false, left, node.r);\n    }\n\n    PersistentDynamicLazyMonoidArray join(int\
    \ a, int b, int c = -1, int d = -1) const {\n        std::uint32_t state = rng_state;\n\
    \        int left = merge(a, b, state);\n        int right = merge(c, d, state);\n\
    \        int result = merge(left, right, state);\n        return make_version(result,\
    \ state);\n    }\n\n    std::pair<int, int> split_node(int t, int pos) const {\n\
    \        if (pos == 0) return {-1, t};\n        if (pos == subtree_size(t)) return\
    \ {t, -1};\n        Node node = pushed(t);\n        int left_count = subtree_size(node.l);\n\
    \        if (pos <= left_count) {\n            auto [a, b] = split_node(node.l,\
    \ pos);\n            return {a, make_node(std::move(node.val), false, b, node.r)};\n\
    \        }\n        auto [a, b] = split_node(node.r, pos - left_count - 1);\n\
    \        return {make_node(std::move(node.val), false, node.l, a), b};\n    }\n\
    \n    void reverse_node_inplace(int t) const {\n        Node& node = (*pool)[t];\n\
    \        if constexpr (!value_commutative) std::swap(node.prod, node.rprod);\n\
    \        if (node.has_lazy) node.lazy = reverse_operator(node.lazy, node.count);\n\
    \        node.rev = !node.rev;\n    }\n\n    void pull(int t) const {\n      \
    \  Node& node = (*pool)[t];\n        node.prod = ActedMonoid::op(ActedMonoid::op(node_prod(node.l),\
    \ node.val), node_prod(node.r));\n        if constexpr (!value_commutative) {\n\
    \            node.rprod = ActedMonoid::op(ActedMonoid::op(node_rprod(node.r),\
    \ node.val), node_rprod(node.l));\n            if (node.rev) std::swap(node.prod,\
    \ node.rprod);\n        }\n    }\n\n    void push_inplace(int t) const {\n   \
    \     Node& node = (*pool)[t];\n        if (!node.rev && !node.has_lazy) return;\n\
    \        // Swapping owning edges leaves both reference counts unchanged.\n  \
    \      if (node.rev) std::swap(node.l, node.r);\n        auto propagate = [&](int&\
    \ child, int offset) {\n            if (child == -1) return;\n            pool->replace(child,\
    \ pool->clone_if_shared(child));\n            if (node.rev) reverse_node_inplace(child);\n\
    \            if (node.has_lazy) all_apply_to_node(child, shift_operator(node.lazy,\
    \ offset));\n        };\n        propagate(node.l, 0);\n        propagate(node.r,\
    \ subtree_size(node.l) + 1);\n        node.lazy = ActedMonoid::op_id();\n    \
    \    node.rev = false;\n        node.has_lazy = false;\n    }\n\n    int set_node_inplace(int\
    \ t, int pos, T val) const {\n        t = pool->clone_if_shared(t);\n        push_inplace(t);\n\
    \        int left_count = subtree_size((*pool)[t].l);\n        if (pos < left_count)\
    \ {\n            int child = set_node_inplace((*pool)[t].l, pos, std::move(val));\n\
    \            pool->replace((*pool)[t].l, child);\n        } else if (pos == left_count)\
    \ {\n            (*pool)[t].val = std::move(val);\n        } else {\n        \
    \    int child = set_node_inplace((*pool)[t].r, pos - left_count - 1, std::move(val));\n\
    \            pool->replace((*pool)[t].r, child);\n        }\n        pull(t);\n\
    \        return t;\n    }\n\n    int apply_node_inplace(int t, int offset, int\
    \ query_left, int query_right, const F& f) const {\n        if (t == -1 || query_right\
    \ <= offset || offset + subtree_size(t) <= query_left) return t;\n        t =\
    \ pool->clone_if_shared(t);\n        if (query_left <= offset && offset + subtree_size(t)\
    \ <= query_right) {\n            all_apply_to_node(t, shift_operator(f, offset\
    \ - query_left));\n            return t;\n        }\n        push_inplace(t);\n\
    \        int left_count = subtree_size((*pool)[t].l);\n        int child = apply_node_inplace((*pool)[t].l,\
    \ offset, query_left, query_right, f);\n        pool->replace((*pool)[t].l, child);\n\
    \        int position = offset + left_count;\n        if (query_left <= position\
    \ && position < query_right) {\n            (*pool)[t].val = mapping_at(shift_operator(f,\
    \ position - query_left), (*pool)[t].val, 0);\n        }\n        child = apply_node_inplace((*pool)[t].r,\
    \ position + 1, query_left, query_right, f);\n        pool->replace((*pool)[t].r,\
    \ child);\n        pull(t);\n        return t;\n    }\n\n    T get_value(int t,\
    \ int pos, F inherited, bool reversed = false) const {\n        while (t != -1)\
    \ {\n            const Node& node = (*pool)[t];\n            bool cur_reversed\
    \ = reversed ^ node.rev;\n            int l = cur_reversed ? node.r : node.l;\n\
    \            int r = cur_reversed ? node.l : node.r;\n            int left_count\
    \ = subtree_size(l);\n            if (pos < left_count) {\n                inherited\
    \ = compose_for_child(inherited, t, reversed, 0);\n                t = l;\n  \
    \              reversed = cur_reversed;\n            } else if (pos == left_count)\
    \ {\n                return mapping_at(inherited, node.val, left_count);\n   \
    \         } else {\n                pos -= left_count + 1;\n                inherited\
    \ = compose_for_child(inherited, t, reversed, left_count + 1);\n             \
    \   t = r;\n                reversed = cur_reversed;\n            }\n        }\n\
    \        return ActedMonoid::id();\n    }\n\n    T prod_dfs(int t, int ql, int\
    \ qr, int offset, const F& inherited, bool reversed = false) const {\n       \
    \ if (t == -1 || qr <= offset || offset + (*pool)[t].count <= ql) return ActedMonoid::id();\n\
    \        const Node& node = (*pool)[t];\n        bool cur_reversed = reversed\
    \ ^ node.rev;\n        if (ql <= offset && offset + node.count <= qr) {\n    \
    \        if constexpr (!value_commutative) {\n                if (reversed) return\
    \ mapping_at(inherited, node.rprod, 0);\n            }\n            return mapping_at(inherited,\
    \ node.prod, 0);\n        }\n        int l = cur_reversed ? node.r : node.l;\n\
    \        int r = cur_reversed ? node.l : node.r;\n        int left_count = subtree_size(l);\n\
    \        int node_pos = offset + left_count;\n        T res = prod_dfs(l, ql,\
    \ qr, offset, compose_for_child(inherited, t, reversed, 0), cur_reversed);\n \
    \       if (ql <= node_pos && node_pos < qr) res = ActedMonoid::op(res, mapping_at(inherited,\
    \ node.val, left_count));\n        return ActedMonoid::op(\n            res, prod_dfs(r,\
    \ ql, qr, node_pos + 1, compose_for_child(inherited, t, reversed, left_count +\
    \ 1),\n                          cur_reversed));\n    }\n\n    void dump_dfs(int\
    \ t, std::vector<T>& res, const F& inherited, bool reversed = false) const {\n\
    \        if (t == -1) return;\n        const Node& node = (*pool)[t];\n      \
    \  bool cur_reversed = reversed ^ node.rev;\n        int l = cur_reversed ? node.r\
    \ : node.l;\n        int r = cur_reversed ? node.l : node.r;\n        int left_count\
    \ = subtree_size(l);\n        dump_dfs(l, res, compose_for_child(inherited, t,\
    \ reversed, 0), cur_reversed);\n        res.push_back(mapping_at(inherited, node.val,\
    \ left_count));\n        dump_dfs(r, res, compose_for_child(inherited, t, reversed,\
    \ left_count + 1), cur_reversed);\n    }\n\n    void dump_range_dfs(int t, int\
    \ ql, int qr, int offset, std::vector<T>& res, const F& inherited,\n         \
    \               bool reversed = false) const {\n        if (t == -1 || qr <= offset\
    \ || offset + (*pool)[t].count <= ql) return;\n        const Node& node = (*pool)[t];\n\
    \        bool cur_reversed = reversed ^ node.rev;\n        int l = cur_reversed\
    \ ? node.r : node.l;\n        int r = cur_reversed ? node.l : node.r;\n      \
    \  int left_count = subtree_size(l);\n        int node_pos = offset + left_count;\n\
    \        dump_range_dfs(l, ql, qr, offset, res, compose_for_child(inherited, t,\
    \ reversed, 0), cur_reversed);\n        if (ql <= node_pos && node_pos < qr) res.push_back(mapping_at(inherited,\
    \ node.val, left_count));\n        dump_range_dfs(r, ql, qr, node_pos + 1, res,\
    \ compose_for_child(inherited, t, reversed, left_count + 1),\n               \
    \        cur_reversed);\n    }\n\n    template <class Get>\n    int build(int\
    \ first, int last, const Get& get) const {\n        if (first == last) return\
    \ -1;\n        int mid = first + (last - first) / 2;\n        int l = build(first,\
    \ mid, get);\n        int r = build(mid + 1, last, get);\n        return make_node(get(mid),\
    \ false, l, r);\n    }\n\n    int import_node(const PersistentDynamicLazyMonoidArray&\
    \ other, int t) const {\n        if (t == -1) return -1;\n        if (pool ==\
    \ other.pool) return t;\n        const Node& node = (*other.pool)[t];\n      \
    \  int l = import_node(other, node.l);\n        int r = import_node(other, node.r);\n\
    \        return make_raw_node(node.val, node.prod, node.rprod, node.lazy, node.count,\
    \ node.rev,\n                             node.has_lazy, l, r);\n    }\n\n   \
    \ explicit PersistentDynamicLazyMonoidArray(int node, std::uint32_t state,\n \
    \                                             std::shared_ptr<Pool> node_pool)\n\
    \        : root(node), rng_state(state), pool(std::move(node_pool)) {\n      \
    \  pool->retain(root);\n    }\n\n    PersistentDynamicLazyMonoidArray make_version(int\
    \ node, std::uint32_t state) const {\n        PersistentDynamicLazyMonoidArray\
    \ result(node, state, pool);\n        pool->discard_unreferenced();\n        return\
    \ result;\n    }\n\n   public:\n    PersistentDynamicLazyMonoidArray()\n     \
    \   : root(-1),\n          rng_state(std::uint32_t(std::chrono::steady_clock::now().time_since_epoch().count())),\n\
    \          pool(std::make_shared<Pool>()) {\n        if (rng_state == 0) rng_state\
    \ = 1;\n    }\n\n    explicit PersistentDynamicLazyMonoidArray(int n)\n      \
    \  : PersistentDynamicLazyMonoidArray(n, ActedMonoid::id()) {}\n\n    PersistentDynamicLazyMonoidArray(int\
    \ n, const T& value) : PersistentDynamicLazyMonoidArray() {\n        assert(0\
    \ <= n);\n        pool->reserve(n);\n        root = build(0, n, [&](int) { return\
    \ value; });\n        pool->retain(root);\n        pool->discard_unreferenced();\n\
    \    }\n\n    explicit PersistentDynamicLazyMonoidArray(const std::vector<T>&\
    \ v)\n        : PersistentDynamicLazyMonoidArray() {\n        pool->reserve(v.size());\n\
    \        root = build(0, int(v.size()), [&](int i) { return v[i]; });\n      \
    \  pool->retain(root);\n        pool->discard_unreferenced();\n    }\n\n    explicit\
    \ PersistentDynamicLazyMonoidArray(std::vector<T>&& v) : PersistentDynamicLazyMonoidArray()\
    \ {\n        pool->reserve(v.size());\n        root = build(0, int(v.size()),\
    \ [&](int i) { return std::move(v[i]); });\n        pool->retain(root);\n    \
    \    pool->discard_unreferenced();\n    }\n\n    template <typename U>\n     \
    \   requires(!std::same_as<U, T>) &&\n                (requires(U x) { ActedMonoid::make(x);\
    \ } || std::convertible_to<U, T>)\n    explicit PersistentDynamicLazyMonoidArray(const\
    \ std::vector<U>& v)\n        : PersistentDynamicLazyMonoidArray() {\n       \
    \ pool->reserve(v.size());\n        root = build(0, int(v.size()), [&](int i)\
    \ { return make_value(v[i]); });\n        pool->retain(root);\n        pool->discard_unreferenced();\n\
    \    }\n\n    PersistentDynamicLazyMonoidArray(std::initializer_list<T> init)\n\
    \        : PersistentDynamicLazyMonoidArray(std::vector<T>(init)) {}\n\n    PersistentDynamicLazyMonoidArray(const\
    \ PersistentDynamicLazyMonoidArray& other)\n        : root(other.root), rng_state(other.rng_state),\
    \ pool(other.pool) {\n        if (pool) pool->retain(root);\n    }\n\n    PersistentDynamicLazyMonoidArray(PersistentDynamicLazyMonoidArray&&\
    \ other) noexcept\n        : root(other.root), rng_state(other.rng_state), pool(std::move(other.pool))\
    \ {\n        other.root = -1;\n    }\n\n    PersistentDynamicLazyMonoidArray&\
    \ operator=(const PersistentDynamicLazyMonoidArray& other) {\n        if (this\
    \ == &other) return *this;\n        if (other.pool) other.pool->retain(other.root);\n\
    \        if (pool) pool->release(root);\n        root = other.root;\n        rng_state\
    \ = other.rng_state;\n        pool = other.pool;\n        return *this;\n    }\n\
    \n    PersistentDynamicLazyMonoidArray& operator=(PersistentDynamicLazyMonoidArray&&\
    \ other) noexcept {\n        if (this == &other) return *this;\n        if (pool)\
    \ pool->release(root);\n        root = other.root;\n        rng_state = other.rng_state;\n\
    \        pool = std::move(other.pool);\n        other.root = -1;\n        return\
    \ *this;\n    }\n\n    ~PersistentDynamicLazyMonoidArray() {\n        if (pool)\
    \ pool->release(root);\n    }\n\n    int size() const {\n        return subtree_size(root);\n\
    \    }\n\n    bool empty() const {\n        return size() == 0;\n    }\n\n   \
    \ void release() {\n        if (pool) pool->release(root);\n        root = -1;\n\
    \        pool = std::make_shared<Pool>();\n    }\n\n    std::size_t node_count()\
    \ const { return pool ? pool->size() : 0; }\n\n    PersistentDynamicLazyMonoidArray\
    \ clear() const {\n        return make_version(-1, rng_state);\n    }\n\n    PersistentDynamicLazyMonoidArray\
    \ insert(int pos, T value) const {\n        assert(0 <= pos && pos <= size());\n\
    \        int node = make_node(std::move(value), false, -1, -1);\n        auto\
    \ [l, r] = split_node(root, pos);\n        return join(l, node, r);\n    }\n\n\
    \    PersistentDynamicLazyMonoidArray insert(int pos, const std::vector<T>& v)\
    \ const {\n        assert(0 <= pos && pos <= size());\n        if (v.empty())\
    \ return *this;\n        int mid = build(0, int(v.size()), [&](int i) { return\
    \ v[i]; });\n        auto [l, r] = split_node(root, pos);\n        return join(l,\
    \ mid, r);\n    }\n\n    PersistentDynamicLazyMonoidArray insert(int pos, std::vector<T>&&\
    \ v) const {\n        assert(0 <= pos && pos <= size());\n        if (v.empty())\
    \ return *this;\n        int mid = build(0, int(v.size()), [&](int i) { return\
    \ std::move(v[i]); });\n        auto [l, r] = split_node(root, pos);\n       \
    \ return join(l, mid, r);\n    }\n\n    PersistentDynamicLazyMonoidArray insert(int\
    \ pos, std::initializer_list<T> init) const {\n        return insert(pos, std::vector<T>(init));\n\
    \    }\n\n    PersistentDynamicLazyMonoidArray insert(int pos, const PersistentDynamicLazyMonoidArray&\
    \ other) const {\n        assert(0 <= pos && pos <= size());\n        if (other.empty())\
    \ return *this;\n        int mid = import_node(other, other.root);\n        auto\
    \ [l, r] = split_node(root, pos);\n        return join(l, mid, r);\n    }\n\n\
    \    PersistentDynamicLazyMonoidArray push_back(T value) const {\n        return\
    \ insert(size(), std::move(value));\n    }\n\n    PersistentDynamicLazyMonoidArray\
    \ push_front(T value) const {\n        return insert(0, std::move(value));\n \
    \   }\n\n    PersistentDynamicLazyMonoidArray append(const std::vector<T>& v)\
    \ const {\n        return insert(size(), v);\n    }\n\n    PersistentDynamicLazyMonoidArray\
    \ append(std::vector<T>&& v) const {\n        return insert(size(), std::move(v));\n\
    \    }\n\n    PersistentDynamicLazyMonoidArray append(const PersistentDynamicLazyMonoidArray&\
    \ other) const {\n        return insert(size(), other);\n    }\n\n    PersistentDynamicLazyMonoidArray\
    \ erase(int pos) const {\n        assert(0 <= pos && pos < size());\n        auto\
    \ [a, b] = split_node(root, pos);\n        auto [mid, c] = split_node(b, 1);\n\
    \        (void)mid;\n        return join(a, c);\n    }\n\n    PersistentDynamicLazyMonoidArray\
    \ erase(int l, int r) const {\n        assert(0 <= l && l <= r && r <= size());\n\
    \        if (l == r) return *this;\n        auto [a, b] = split_node(root, l);\n\
    \        auto [mid, c] = split_node(b, r - l);\n        (void)mid;\n        return\
    \ join(a, c);\n    }\n\n    PersistentDynamicLazyMonoidArray pop_back() const\
    \ {\n        assert(!empty());\n        return erase(size() - 1);\n    }\n\n \
    \   PersistentDynamicLazyMonoidArray pop_front() const {\n        assert(!empty());\n\
    \        return erase(0);\n    }\n\n    T get(int pos) const {\n        assert(0\
    \ <= pos && pos < size());\n        return get_value(root, pos, ActedMonoid::op_id());\n\
    \    }\n\n    T operator[](int pos) const {\n        return get(pos);\n    }\n\
    \n    T front() const {\n        assert(!empty());\n        return get(0);\n \
    \   }\n\n    T back() const {\n        assert(!empty());\n        return get(size()\
    \ - 1);\n    }\n\n    PersistentDynamicLazyMonoidArray set(int pos, T value) const\
    \ {\n        assert(0 <= pos && pos < size());\n        auto result = *this;\n\
    \        result.set_inplace(pos, std::move(value));\n        return result;\n\
    \    }\n\n    void set_inplace(int pos, T value) {\n        assert(0 <= pos &&\
    \ pos < size());\n        int next_root = set_node_inplace(root, pos, std::move(value));\n\
    \        pool->replace(root, next_root);\n        pool->discard_unreferenced();\n\
    \    }\n\n    PersistentDynamicLazyMonoidArray reverse(int l, int r) const {\n\
    \        assert(0 <= l && l <= r && r <= size());\n        if (l == r) return\
    \ *this;\n        auto [a, b] = split_node(root, l);\n        auto [mid, c] =\
    \ split_node(b, r - l);\n        return join(a, reversed_node(mid), c);\n    }\n\
    \n    PersistentDynamicLazyMonoidArray reverse() const {\n        return make_version(reversed_node(root),\
    \ rng_state);\n    }\n\n    PersistentDynamicLazyMonoidArray rotate(int l, int\
    \ m, int r) const {\n        assert(0 <= l && l <= m && m <= r && r <= size());\n\
    \        if (l == m || m == r) return *this;\n        auto [a, b] = split_node(root,\
    \ l);\n        auto [c, d] = split_node(b, m - l);\n        auto [e, f] = split_node(d,\
    \ r - m);\n        return join(a, e, c, f);\n    }\n\n    PersistentDynamicLazyMonoidArray\
    \ apply(int pos, const F& f) const {\n        assert(0 <= pos && pos < size());\n\
    \        return apply(pos, pos + 1, f);\n    }\n\n    PersistentDynamicLazyMonoidArray\
    \ apply(int l, int r, const F& f) const {\n        assert(0 <= l && l <= r &&\
    \ r <= size());\n        if (l == r) return *this;\n        auto result = *this;\n\
    \        result.apply_inplace(l, r, f);\n        return result;\n    }\n\n   \
    \ void apply_inplace(int pos, const F& f) {\n        assert(0 <= pos && pos <\
    \ size());\n        apply_inplace(pos, pos + 1, f);\n    }\n\n    void apply_inplace(int\
    \ l, int r, const F& f) {\n        assert(0 <= l && l <= r && r <= size());\n\
    \        if (l == r) return;\n        int next_root = apply_node_inplace(root,\
    \ 0, l, r, f);\n        pool->replace(root, next_root);\n        pool->discard_unreferenced();\n\
    \    }\n\n    T prod(int l, int r) const {\n        assert(0 <= l && l <= r &&\
    \ r <= size());\n        if (l == r) return ActedMonoid::id();\n        return\
    \ prod_dfs(root, l, r, 0, ActedMonoid::op_id());\n    }\n\n    T all_prod() const\
    \ {\n        return root == -1 ? ActedMonoid::id() : (*pool)[root].prod;\n   \
    \ }\n\n    std::pair<PersistentDynamicLazyMonoidArray, PersistentDynamicLazyMonoidArray>\
    \ split(int pos) const {\n        assert(0 <= pos && pos <= size());\n       \
    \ auto [l, r] = split_node(root, pos);\n        PersistentDynamicLazyMonoidArray\
    \ left(l, rng_state, pool);\n        PersistentDynamicLazyMonoidArray right(r,\
    \ rng_state, pool);\n        pool->discard_unreferenced();\n        return {std::move(left),\
    \ std::move(right)};\n    }\n\n    PersistentDynamicLazyMonoidArray split_off(int\
    \ pos) const {\n        assert(0 <= pos && pos <= size());\n        return make_version(split_node(root,\
    \ pos).second, rng_state);\n    }\n\n    std::vector<T> to_vector() const {\n\
    \        std::vector<T> res;\n        res.reserve(size());\n        dump_dfs(root,\
    \ res, ActedMonoid::op_id());\n        return res;\n    }\n\n    std::vector<T>\
    \ to_vector(int l, int r) const {\n        assert(0 <= l && l <= r && r <= size());\n\
    \        std::vector<T> res;\n        res.reserve(r - l);\n        dump_range_dfs(root,\
    \ l, r, 0, res, ActedMonoid::op_id());\n        return res;\n    }\n};\n\n}  //\
    \ namespace ds\n}  // namespace m1une\n\n#endif  // M1UNE_PERSISTENT_DYNAMIC_LAZY_MONOID_ARRAY_HPP\n"
  dependsOn:
  - acted_monoid/concept.hpp
  - ds/detail/dynamic_array_common.hpp
  - ds/detail/persistent_binary_node_pool.hpp
  isVerificationFile: false
  path: ds/dynamic_array/persistent_dynamic_lazy_monoid_array.hpp
  requiredBy: []
  timestamp: '2026-12-20 19:03:22+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/ds/dynamic_array/persistent_dynamic_lazy_monoid_array.test.cpp
  - verify/ds/dynamic_array/persistent_dynamic_lazy_monoid_array_range_linear.test.cpp
  - verify/ds/persistent_release.test.cpp
  - verify/ds/persistent_cow.test.cpp
documentation_of: ds/dynamic_array/persistent_dynamic_lazy_monoid_array.hpp
layout: document
title: Persistent Dynamic Lazy Monoid Array
---

## Overview

`PersistentDynamicLazyMonoidArray` is a path-copying randomized binary search tree indexed by position for dynamic sequences with lazy range actions and range product queries. Updates return a new sequence and keep previous versions unchanged.

Nodes live in a shared stable-slot pool and store integer child indices. Reference counts reclaim nodes after their final dependent version or parent is released, and later updates reuse their slots.

It supports insertion, deletion, reversal, rotation, point assignment, range application, range products, splitting, and concatenation.

`set_inplace` and `apply_inplace` mutate a working version with copy-on-write.
They clone shared path nodes before writes, including propagation of pending
reversal and action tags, while unique nodes are reused. Other live versions
remain unchanged. Structural updates keep their persistent-returning
interface.

For a single working version, use `set_inplace` and `apply_inplace` to reuse unique nodes.
Keeping every version alive retains all nodes reachable from those versions.
Released slots are reused within the same pool. The pool keeps its blocks
until the last handle to that pool is gone.

Joining two sequences chooses the root with probability proportional to
each side's length. This keeps self-concatenation efficient even when both
operands share the same nodes. For example, `auto b = a.append(a);` leaves
`a` unchanged and allocates an expected $O(\log N)$ new nodes. The resulting
length must fit in `int`.

When `ActedMonoid::commutative` is `true`, each node omits the reversed
product. For position-dependent actions, `op_shift` and `op_reverse`
must describe the action after shifting the origin and reversing a range.

## Template Parameters

* `ActedMonoid`: An acted monoid satisfying `m1une::acted_monoid::IsActedMonoid`.

## Methods

| Method | Description | Complexity |
| --- | --- | --- |
| `int size() const`, `bool empty() const` | Returns the sequence size or whether it is empty. | $O(1)$ |
| `void release()` | Releases this version immediately and makes this handle empty. | $O(F)$ |
| `std::size_t node_count() const` | Returns live nodes in the shared version family. | $O(1)$ |
| `insert`, `push_back`, `push_front`, `append` | Return a version with values inserted. Another version sharing the pool reuses its nodes; an independently constructed array is copied into this pool. | Expected $O(\log N)$ for one value or a shared-pool version; $O(M + \log N)$ for a vector or independent array |
| `erase`, `pop_back`, `pop_front` | Return a version with values removed. | Expected $O(\log N)$ |
| `set` | Returns a version with one value replaced. | Expected $O(\log N)$ |
| `set_inplace(int pos, T value)` | Replaces one value in this version using copy-on-write. | Expected $O(\log N)$ |
| `apply` | Returns a version with an operator applied to one value or a half-open range. | Expected $O(\log N)$ |
| `apply_inplace(int pos, const F& f)` | Applies an operator to one value in this version using copy-on-write. | Expected $O(\log N)$ |
| `apply_inplace(int l, int r, const F& f)` | Applies an operator to `[l, r)` in this version using copy-on-write. | Expected $O(\log N)$ |
| `reverse`, `rotate` | Return versions with sequence order changed. | Expected $O(\log N)$; whole-sequence `reverse()` is $O(1)$ |
| `prod`, `all_prod` | Return acted-monoid products over a range or the whole sequence. | Expected $O(\log N)$ for `prod`; $O(1)$ for `all_prod` |
| `split`, `split_off` | Return persistent split versions. | Expected $O(\log N)$ |
| `to_vector` | Dumps a range or the whole sequence without mutating the version. | $O(K + \log N)$ for a range; $O(N)$ for all values |

Here $F$ is the number of nodes that become unreachable. Destruction and
assignment release roots automatically.

## Notes

Order-aware acted monoids should store relative order information such as `size`, `ord`, or `ord_sum`, not immutable global indices. Arithmetic-progression acted monoids use range-local order; to apply a global formula on `[l, r)`, shift the constant term by `a * l`.

## Example

<!-- verify-run -->
```cpp
#include <cassert>
#include "acted_monoid/range_add_range_sum.hpp"
#include "ds/dynamic_array/persistent_dynamic_lazy_monoid_array.hpp"
#include <vector>

using AM = m1une::acted_monoid::RangeAddRangeSum<long long>;
using Array = m1une::ds::PersistentDynamicLazyMonoidArray<AM>;

int main() {
    Array a(std::vector<long long>{1, 2, 3, 4, 5});
    auto b = a.apply(1, 4, 10);
    auto c = b.reverse(1, 5);

    // a is still {1, 2, 3, 4, 5}
    // c is {1, 5, 14, 13, 12}
    assert(a.all_prod().sum == 15);
    assert(c.prod(0, 5).sum == 45 && c.get(1).sum == 5);
}
```
