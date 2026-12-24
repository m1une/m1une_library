---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: acted_monoid/concept.hpp
    title: Acted Monoid Concept
  - icon: ':heavy_check_mark:'
    path: ds/detail/dynamic_array_common.hpp
    title: ds/detail/dynamic_array_common.hpp
  _extendedRequiredBy: []
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/ds/dynamic_array/dynamic_lazy_monoid_array.test.cpp
    title: verify/ds/dynamic_array/dynamic_lazy_monoid_array.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/ds/dynamic_array/dynamic_lazy_monoid_array_range_linear.test.cpp
    title: verify/ds/dynamic_array/dynamic_lazy_monoid_array_range_linear.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 1 \"ds/dynamic_array/dynamic_lazy_monoid_array.hpp\"\n\n\n\n\
    #include <cassert>\n#include <algorithm>\n#include <concepts>\n#include <cstddef>\n\
    #include <initializer_list>\n#include <type_traits>\n#include <utility>\n#include\
    \ <vector>\n\n#line 1 \"acted_monoid/concept.hpp\"\n\n\n\n#line 5 \"acted_monoid/concept.hpp\"\
    \n\nnamespace m1une {\nnamespace acted_monoid {\n\n// Concept defining the requirements\
    \ for an Acted Monoid.\ntemplate <typename AM>\nconcept IsActedMonoid = requires(typename\
    \ AM::value_type a, typename AM::value_type b, typename AM::operator_type f,\n\
    \                                 typename AM::operator_type g) {\n    // 1. Value\
    \ Monoid\n    typename AM::value_type;\n    { AM::id() } -> std::same_as<typename\
    \ AM::value_type>;\n    { AM::op(a, b) } -> std::same_as<typename AM::value_type>;\n\
    \n    // 2. Operator Monoid\n    typename AM::operator_type;\n    { AM::op_id()\
    \ } -> std::same_as<typename AM::operator_type>;\n    { AM::op_comp(f, g) } ->\
    \ std::same_as<typename AM::operator_type>;  // Composition order: f(g(x))\n\n\
    \    // 3. Mapping: Operator x Value -> Value\n    { AM::mapping(f, a) } -> std::same_as<typename\
    \ AM::value_type>;\n};\n\n// Concept for acted monoids whose value monoid is a\
    \ commutative group.\n// The value operation must obey commutativity and inverse\
    \ laws.\ntemplate <typename AM>\nconcept IsCommutativeActedGroup = IsActedMonoid<AM>\
    \ && requires(typename AM::value_type a) {\n    { AM::inv(a) } -> std::same_as<typename\
    \ AM::value_type>;\n};\n\n}  // namespace acted_monoid\n}  // namespace m1une\n\
    \n\n#line 14 \"ds/dynamic_array/dynamic_lazy_monoid_array.hpp\"\n\n#line 1 \"\
    ds/detail/dynamic_array_common.hpp\"\n\n\n\n#line 6 \"ds/detail/dynamic_array_common.hpp\"\
    \n#include <cstdint>\n#include <limits>\n#line 11 \"ds/detail/dynamic_array_common.hpp\"\
    \n\nnamespace m1une {\nnamespace ds {\nnamespace detail {\n\ntemplate <class M>\n\
    inline constexpr bool array_commutative = [] {\n    if constexpr (requires { M::commutative;\
    \ }) return bool(M::commutative);\n    else return false;\n}();\n\nstruct EmptyArrayProduct\
    \ {};\n\ntemplate <class M>\nusing ArrayReverseProduct = std::conditional_t<array_commutative<M>,\
    \ EmptyArrayProduct, typename M::value_type>;\n\ntemplate <class M>\nArrayReverseProduct<M>\
    \ array_reverse_product(const typename M::value_type& value) {\n    if constexpr\
    \ (array_commutative<M>) return {};\n    else return value;\n}\n\n// Sample a\
    \ fresh rank for each join. Reusing fixed priorities would turn\n// repeated concatenation\
    \ of the same sequence into a chain.\ninline int array_random_rank(std::uint32_t&\
    \ state, int size) {\n    state ^= state << 13;\n    state ^= state >> 17;\n \
    \   state ^= state << 5;\n    return int((std::uint64_t(state) * size) >> 32);\n\
    }\n\n// An erased range is a detached tree. Reclaim one node per allocation\n\
    // without walking the entire range at erase time. Zero is the sentinel.\ntemplate\
    \ <class Node>\nclass DynamicArrayPool {\n    std::vector<Node> nodes;\n    int\
    \ free_head = 0;\n\n   public:\n    DynamicArrayPool() : nodes(1) {}\n\n    Node&\
    \ operator[](int t) { return nodes[t]; }\n    const Node& operator[](int t) const\
    \ { return nodes[t]; }\n\n    // Keep some growth room after a bulk build. Otherwise\
    \ inserting even\n    // one element can move the whole tree and briefly keep\
    \ two copies alive.\n    void reserve(std::size_t n) {\n        std::size_t extra\
    \ = n / 8;\n        if (n <= nodes.max_size() && extra <= nodes.max_size() - n)\
    \ n += extra;\n        nodes.reserve(n);\n    }\n\n    void clear() {\n      \
    \  nodes.clear();\n        nodes.emplace_back();\n        free_head = 0;\n   \
    \ }\n\n    void recycle(int root) {\n        if (!root) return;\n        // Only\
    \ detached roots use the count field as a free-list link.\n        nodes[root].count\
    \ = free_head;\n        free_head = root;\n    }\n\n    int add(Node node) {\n\
    \        if (!free_head) {\n            assert(nodes.size() < std::size_t(std::numeric_limits<int>::max()));\n\
    \            nodes.push_back(std::move(node));\n            return int(nodes.size())\
    \ - 1;\n        }\n        int t = free_head;\n        free_head = nodes[t].count;\n\
    \        recycle(nodes[t].l);\n        recycle(nodes[t].r);\n        nodes[t]\
    \ = std::move(node);\n        return t;\n    }\n};\n\n}  // namespace detail\n\
    }  // namespace ds\n}  // namespace m1une\n\n\n#line 16 \"ds/dynamic_array/dynamic_lazy_monoid_array.hpp\"\
    \n\nnamespace m1une {\nnamespace ds {\n\ntemplate <m1une::acted_monoid::IsActedMonoid\
    \ ActedMonoid>\nstruct DynamicLazyMonoidArray {\n    using T = typename ActedMonoid::value_type;\n\
    \    using F = typename ActedMonoid::operator_type;\n\n   private:\n    static\
    \ constexpr bool value_commutative = detail::array_commutative<ActedMonoid>;\n\
    \    using ReverseProduct = detail::ArrayReverseProduct<ActedMonoid>;\n\n    //\
    \ An AVL tree over short contiguous runs. Only a root leaf may be\n    // less\
    \ than half full. Internal nodes store no individual element.\n    static constexpr\
    \ int capacity = value_commutative && sizeof(T) <= 16 ? 32 : 16;\n    struct Node\
    \ {\n        T prod = ActedMonoid::id();\n        [[no_unique_address]] ReverseProduct\
    \ rprod = detail::array_reverse_product<ActedMonoid>(prod);\n        F lazy =\
    \ ActedMonoid::op_id();\n        int l = 0, r = 0;  // At a leaf, l is the index\
    \ of its block.\n        int count = 0;\n        unsigned char height = 0;\n \
    \       bool rev = false, has_lazy = false;\n    };\n\n    std::vector<Node> pool\
    \ = std::vector<Node>(1);\n    std::vector<T> values;\n    int root = 0;\n   \
    \ int free_leaf = 0, free_branch = 0, detached = 0;\n\n    int node_count(int\
    \ t) const { return pool[t].count; }\n    int height(int t) const { return pool[t].height;\
    \ }\n\n    auto block(int t) { return values.begin() + std::size_t(pool[t].l)\
    \ * capacity; }\n\n    template <typename U>\n    static T make_value(const U&\
    \ value) {\n        if constexpr (requires(U x) { ActedMonoid::make(x); }) {\n\
    \            return ActedMonoid::make(value);\n        } else {\n            return\
    \ static_cast<T>(value);\n        }\n    }\n\n    static T mapping_at(const F&\
    \ f, const T& value, long long ord) {\n        if constexpr (requires(F g, T x,\
    \ long long i) { ActedMonoid::mapping(g, x, i); }) {\n            return ActedMonoid::mapping(f,\
    \ value, ord);\n        } else {\n            return ActedMonoid::mapping(f, value);\n\
    \        }\n    }\n\n    static F shift_operator(const F& f, long long ord) {\n\
    \        if constexpr (requires(F g, long long i) { ActedMonoid::op_shift(g, i);\
    \ }) {\n            return ActedMonoid::op_shift(f, ord);\n        } else {\n\
    \            return f;\n        }\n    }\n\n    static F reverse_operator(const\
    \ F& f, long long size) {\n        if constexpr (requires(F g, long long n) {\
    \ ActedMonoid::op_reverse(g, n); }) {\n            return ActedMonoid::op_reverse(f,\
    \ size);\n        } else {\n            return f;\n        }\n    }\n\n    void\
    \ reserve_storage(std::size_t n) {\n        if (n == 0) return;\n        std::size_t\
    \ leaves = (n + capacity - 1) / capacity;\n        // Leave room for splitting\
    \ full blocks without moving the pool.\n        if (leaves > 1) leaves *= 2;\n\
    \        pool.reserve(2 * leaves);\n        values.reserve(capacity * leaves);\n\
    \    }\n\n    // Reuse count as a link only after the node has left the tree.\n\
    \    void recycle(int& head, int t) {\n        pool[t].count = head;\n       \
    \ head = t;\n    }\n\n    int take(int& head) {\n        int t = head;\n     \
    \   head = pool[t].count;\n        return t;\n    }\n\n    void detach(int t)\
    \ {\n        if (t) recycle(height(t) ? detached : free_leaf, t);\n    }\n\n \
    \   // Dismantle erased subtrees on demand. Reclaiming a branch exposes\n    //\
    \ two more roots, so a range deletion never scans the removed values.\n    void\
    \ reclaim_branch() {\n        int t = take(detached);\n        detach(pool[t].l);\n\
    \        detach(pool[t].r);\n        recycle(free_branch, t);\n    }\n\n    int\
    \ new_leaf(int count) {\n        while (!free_leaf && detached) reclaim_branch();\n\
    \        int t;\n        if (free_leaf) {\n            t = take(free_leaf);\n\
    \            pool[t].rev = pool[t].has_lazy = false;\n        } else {\n     \
    \       t = int(pool.size());\n            pool.emplace_back();\n            pool[t].l\
    \ = int(values.size() / capacity);\n            values.resize(values.size() +\
    \ capacity, ActedMonoid::id());\n        }\n        pool[t].count = count;\n \
    \       return t;\n    }\n\n    int new_branch() {\n        if (!free_branch &&\
    \ detached) reclaim_branch();\n        if (free_branch) return take(free_branch);\n\
    \        pool.emplace_back();\n        return int(pool.size()) - 1;\n    }\n\n\
    \    void apply_reverse(int t) {\n        if (!t || node_count(t) == 1) return;\n\
    \        Node& node = pool[t];\n        if (node.height) std::swap(node.l, node.r);\n\
    \        node.rev = !node.rev;\n        if constexpr (!value_commutative) std::swap(node.prod,\
    \ node.rprod);\n        if (node.has_lazy) node.lazy = reverse_operator(node.lazy,\
    \ node.count);\n    }\n\n    void all_apply(int t, const F& f) {\n        Node&\
    \ node = pool[t];\n        node.prod = mapping_at(f, node.prod, 0);\n        if\
    \ constexpr (!value_commutative) {\n            node.rprod = mapping_at(reverse_operator(f,\
    \ node.count), node.rprod, 0);\n        }\n        node.lazy = node.has_lazy ?\
    \ ActedMonoid::op_comp(f, node.lazy) : f;\n        node.has_lazy = true;\n   \
    \ }\n\n    void push(int t) {\n        Node& node = pool[t];\n        if (node.rev)\
    \ {\n            apply_reverse(node.l);\n            apply_reverse(node.r);\n\
    \            node.rev = false;\n        }\n        if (node.has_lazy) {\n    \
    \        all_apply(node.l, node.lazy);\n            all_apply(node.r, shift_operator(node.lazy,\
    \ node_count(node.l)));\n            node.has_lazy = false;\n        }\n    }\n\
    \n    // Materialize a block only when an operation needs individual values.\n\
    \    void expose(int t) {\n        Node& node = pool[t];\n        auto first =\
    \ block(t);\n        if (node.rev) {\n            std::reverse(first, first +\
    \ node.count);\n            node.rev = false;\n        }\n        if (node.has_lazy)\
    \ {\n            for (int i = 0; i < node.count; ++i) first[i] = mapping_at(node.lazy,\
    \ first[i], i);\n            node.has_lazy = false;\n        }\n    }\n\n    T\
    \ fold(int t, int l, int r) {\n        auto first = block(t);\n        T prod\
    \ = first[l];\n        for (int i = l + 1; i < r; ++i) prod = ActedMonoid::op(prod,\
    \ first[i]);\n        return prod;\n    }\n\n    int refresh(int t) {\n      \
    \  Node& node = pool[t];\n        node.prod = fold(t, 0, node.count);\n      \
    \  if constexpr (!value_commutative) {\n            auto first = block(t);\n \
    \           node.rprod = first[node.count - 1];\n            for (int i = node.count\
    \ - 2; i >= 0; --i) {\n                node.rprod = ActedMonoid::op(node.rprod,\
    \ first[i]);\n            }\n        }\n        return t;\n    }\n\n    void pull(int\
    \ t) {\n        Node& node = pool[t];\n        node.prod = ActedMonoid::op(pool[node.l].prod,\
    \ pool[node.r].prod);\n        if constexpr (!value_commutative) {\n         \
    \   node.rprod = ActedMonoid::op(pool[node.r].rprod, pool[node.l].rprod);\n  \
    \      }\n    }\n\n    int link(int t, int l, int r) {\n        Node& node = pool[t];\n\
    \        node.l = l;\n        node.r = r;\n        node.count = node_count(l)\
    \ + node_count(r);\n        node.height = 1 + std::max(height(l), height(r));\n\
    \        node.rev = node.has_lazy = false;\n        pull(t);\n        return t;\n\
    \    }\n\n    // Merge two boundary blocks or redistribute them evenly if they\
    \ do not fit.\n    int pack(int l, int r) {\n        expose(l);\n        expose(r);\n\
    \        int m = node_count(l), n = node_count(r);\n        auto x = block(l),\
    \ y = block(r);\n        if (m + n <= capacity) {\n            std::move(y, y\
    \ + n, x + m);\n            pool[l].count += n;\n            pool[l].prod = ActedMonoid::op(pool[l].prod,\
    \ pool[r].prod);\n            if constexpr (!value_commutative) {\n          \
    \      pool[l].rprod = ActedMonoid::op(pool[r].rprod, pool[l].rprod);\n      \
    \      }\n            recycle(free_leaf, r);\n            return l;\n        }\n\
    \        int mid = (m + n) / 2;\n        if (mid > m) {\n            auto cut\
    \ = y + (mid - m);\n            std::move(y, cut, x + m);\n            std::move(cut,\
    \ y + n, y);\n        } else {\n            std::move_backward(y, y + n, y + (m\
    \ + n - mid));\n            std::move(x + mid, x + m, y);\n        }\n       \
    \ pool[l].count = mid;\n        pool[r].count = m + n - mid;\n        refresh(l);\n\
    \        refresh(r);\n        return link(new_branch(), l, r);\n    }\n\n    int\
    \ balance(int t, int l, int r) {\n        if (height(l) > height(r) + 1) {\n \
    \           push(l);\n            int a = pool[l].l, b = pool[l].r;\n        \
    \    if (height(a) >= height(b)) return link(l, a, link(t, b, r));\n         \
    \   push(b);\n            return link(b, link(l, a, pool[b].l), link(t, pool[b].r,\
    \ r));\n        }\n        if (height(r) > height(l) + 1) {\n            push(r);\n\
    \            int a = pool[r].l, b = pool[r].r;\n            if (height(a) <= height(b))\
    \ return link(r, link(t, l, a), b);\n            push(a);\n            return\
    \ link(a, link(t, l, pool[a].l), link(r, pool[a].r, b));\n        }\n        return\
    \ link(t, l, r);\n    }\n\n    int join(int l, int r) {\n        if (!l || !r)\
    \ return l ? l : r;\n        // Descend to the adjacent leaf if one side is an\
    \ underfull block.\n        if (height(l) > height(r) + 1 || (height(l) && node_count(r)\
    \ < capacity / 2)) {\n            push(l);\n            int child = join(pool[l].r,\
    \ r);\n            return balance(l, pool[l].l, child);\n        }\n        if\
    \ (height(r) > height(l) + 1 || (height(r) && node_count(l) < capacity / 2)) {\n\
    \            push(r);\n            int child = join(l, pool[r].l);\n         \
    \   return balance(r, child, pool[r].r);\n        }\n        if (node_count(l)\
    \ < capacity / 2 || node_count(r) < capacity / 2) return pack(l, r);\n       \
    \ return link(new_branch(), l, r);\n    }\n\n    std::pair<int, int> split(int\
    \ t, int pos) {\n        if (pos == 0) return {0, t};\n        if (pos == node_count(t))\
    \ return {t, 0};\n        if (!height(t)) {\n            expose(t);\n        \
    \    int r = new_leaf(node_count(t) - pos);\n            std::move(block(t) +\
    \ pos, block(t) + node_count(t), block(r));\n            pool[t].count = pos;\n\
    \            return {refresh(t), refresh(r)};\n        }\n        push(t);\n \
    \       int l = pool[t].l, r = pool[t].r;\n        recycle(free_branch, t);\n\
    \        int mid = node_count(l);\n        if (pos == mid) return {l, r};\n  \
    \      if (pos < mid) {\n            auto [a, b] = split(l, pos);\n          \
    \  return {a, join(b, r)};\n        }\n        auto [a, b] = split(r, pos - mid);\n\
    \        return {join(l, a), b};\n    }\n\n    int insert_node(int t, int pos,\
    \ T value) {\n        if (!t) {\n            t = new_leaf(1);\n            block(t)[0]\
    \ = std::move(value);\n            return refresh(t);\n        }\n        if (!height(t))\
    \ {\n            expose(t);\n            if (node_count(t) < capacity) {\n   \
    \             auto first = block(t);\n                std::move_backward(first\
    \ + pos, first + node_count(t), first + node_count(t) + 1);\n                first[pos]\
    \ = std::move(value);\n                ++pool[t].count;\n                return\
    \ refresh(t);\n            }\n            auto [l, r] = split(t, capacity / 2);\n\
    \            if (pos < capacity / 2) l = insert_node(l, pos, std::move(value));\n\
    \            else r = insert_node(r, pos - capacity / 2, std::move(value));\n\
    \            return link(new_branch(), l, r);\n        }\n        push(t);\n \
    \       int l = pool[t].l, r = pool[t].r;\n        if (pos < node_count(l)) l\
    \ = insert_node(l, pos, std::move(value));\n        else r = insert_node(r, pos\
    \ - node_count(l), std::move(value));\n        return balance(t, l, r);\n    }\n\
    \n    int erase_node(int t, int pos) {\n        if (!height(t)) {\n          \
    \  if (node_count(t) == 1) {\n                recycle(free_leaf, t);\n       \
    \         return 0;\n            }\n            expose(t);\n            auto first\
    \ = block(t);\n            std::move(first + pos + 1, first + node_count(t), first\
    \ + pos);\n            --pool[t].count;\n            return refresh(t);\n    \
    \    }\n        push(t);\n        int l = pool[t].l, r = pool[t].r;\n        if\
    \ (pos < node_count(l)) l = erase_node(l, pos);\n        else r = erase_node(r,\
    \ pos - node_count(l));\n        if (node_count(l) < capacity / 2 || node_count(r)\
    \ < capacity / 2) {\n            recycle(free_branch, t);\n            return\
    \ join(l, r);\n        }\n        return balance(t, l, r);\n    }\n\n    void\
    \ set_node(int t, int pos, T value) {\n        if (!height(t)) {\n           \
    \ expose(t);\n            block(t)[pos] = std::move(value);\n            refresh(t);\n\
    \            return;\n        }\n        push(t);\n        int mid = node_count(pool[t].l);\n\
    \        if (pos < mid) set_node(pool[t].l, pos, std::move(value));\n        else\
    \ set_node(pool[t].r, pos - mid, std::move(value));\n        pull(t);\n    }\n\
    \n    void apply_range(int t, int l, int r, const F& f) {\n        if (l == 0\
    \ && r == node_count(t)) {\n            all_apply(t, f);\n            return;\n\
    \        }\n        if (!height(t)) {\n            expose(t);\n            auto\
    \ first = block(t);\n            for (int i = l; i < r; ++i) first[i] = mapping_at(f,\
    \ first[i], i - l);\n            refresh(t);\n            return;\n        }\n\
    \        push(t);\n        int mid = node_count(pool[t].l);\n        if (l < mid)\
    \ apply_range(pool[t].l, l, std::min(r, mid), f);\n        if (r > mid) {\n  \
    \          apply_range(pool[t].r, std::max(0, l - mid), r - mid, shift_operator(f,\
    \ std::max(0, mid - l)));\n        }\n        pull(t);\n    }\n\n    T prod_range(int\
    \ t, int l, int r) {\n        if (l == 0 && r == node_count(t)) return pool[t].prod;\n\
    \        if (!height(t)) {\n            expose(t);\n            return fold(t,\
    \ l, r);\n        }\n        push(t);\n        int mid = node_count(pool[t].l);\n\
    \        if (r <= mid) return prod_range(pool[t].l, l, r);\n        if (l >= mid)\
    \ return prod_range(pool[t].r, l - mid, r - mid);\n        return ActedMonoid::op(prod_range(pool[t].l,\
    \ l, mid), prod_range(pool[t].r, 0, r - mid));\n    }\n\n    void dump(int t,\
    \ int l, int r, std::vector<T>& result) {\n        if (!height(t)) {\n       \
    \     expose(t);\n            result.insert(result.end(), block(t) + l, block(t)\
    \ + r);\n            return;\n        }\n        push(t);\n        int mid = node_count(pool[t].l);\n\
    \        if (l < mid) dump(pool[t].l, l, std::min(r, mid), result);\n        if\
    \ (r > mid) dump(pool[t].r, std::max(0, l - mid), r - mid, result);\n    }\n\n\
    \    int clone_subtree_from(const DynamicLazyMonoidArray& other, int t) {\n  \
    \      if (!t) return 0;\n        // Save indices, not references, across allocations\
    \ during self-insertion.\n        Node node = other.pool[t];\n        if (!node.height)\
    \ {\n            int leaf = new_leaf(node.count);\n            auto first = other.values.begin()\
    \ + std::size_t(node.l) * capacity;\n            std::copy_n(first, node.count,\
    \ block(leaf));\n            node.l = pool[leaf].l;\n            pool[leaf] =\
    \ std::move(node);\n            return leaf;\n        }\n        node.l = clone_subtree_from(other,\
    \ node.l);\n        node.r = clone_subtree_from(other, node.r);\n        int branch\
    \ = new_branch();\n        pool[branch] = std::move(node);\n        return branch;\n\
    \    }\n\n    template <class Get>\n    int build(int first, int last, const Get&\
    \ get) {\n        int n = last - first;\n        if (!n) return 0;\n        if\
    \ (n <= capacity) {\n            int t = new_leaf(n);\n            auto out =\
    \ block(t);\n            for (int i = 0; i < n; ++i) out[i] = get(first + i);\n\
    \            return refresh(t);\n        }\n        // Divide by the number of\
    \ blocks so the last leaf is not a short tail.\n        int leaves = (n - 1) /\
    \ capacity + 1;\n        int mid = first + int(1LL * n * (leaves / 2) / leaves);\n\
    \        int l = build(first, mid, get);\n        int r = build(mid, last, get);\n\
    \        return link(new_branch(), l, r);\n    }\n\n    void insert_tree(int pos,\
    \ int tree) {\n        if (!tree) return;\n        auto [l, r] = split(root, pos);\n\
    \        root = join(join(l, tree), r);\n    }\n\n    void reset_to_empty() {\n\
    \        pool.clear();\n        pool.emplace_back();\n        values.clear();\n\
    \        root = free_leaf = free_branch = detached = 0;\n    }\n\n   public:\n\
    \    DynamicLazyMonoidArray() = default;\n    DynamicLazyMonoidArray(const DynamicLazyMonoidArray&)\
    \ = default;\n    DynamicLazyMonoidArray& operator=(const DynamicLazyMonoidArray&)\
    \ = default;\n\n    DynamicLazyMonoidArray(DynamicLazyMonoidArray&& other) noexcept\n\
    \        : pool(std::move(other.pool)), values(std::move(other.values)), root(other.root),\n\
    \          free_leaf(other.free_leaf), free_branch(other.free_branch), detached(other.detached)\
    \ {\n        other.reset_to_empty();\n    }\n\n    DynamicLazyMonoidArray& operator=(DynamicLazyMonoidArray&&\
    \ other) noexcept {\n        if (this != &other) {\n            pool = std::move(other.pool);\n\
    \            values = std::move(other.values);\n            root = other.root;\n\
    \            free_leaf = other.free_leaf;\n            free_branch = other.free_branch;\n\
    \            detached = other.detached;\n            other.reset_to_empty();\n\
    \        }\n        return *this;\n    }\n\n    explicit DynamicLazyMonoidArray(int\
    \ n) : DynamicLazyMonoidArray(n, ActedMonoid::id()) {}\n\n    DynamicLazyMonoidArray(int\
    \ n, const T& value) : DynamicLazyMonoidArray() {\n        assert(0 <= n);\n \
    \       reserve_storage(n);\n        root = build(0, n, [&](int) { return value;\
    \ });\n    }\n\n    explicit DynamicLazyMonoidArray(const std::vector<T>& v) :\
    \ DynamicLazyMonoidArray() {\n        reserve_storage(v.size());\n        root\
    \ = build(0, int(v.size()), [&](int i) { return v[i]; });\n    }\n\n    explicit\
    \ DynamicLazyMonoidArray(std::vector<T>&& v) : DynamicLazyMonoidArray() {\n  \
    \      reserve_storage(v.size());\n        root = build(0, int(v.size()), [&](int\
    \ i) { return std::move(v[i]); });\n    }\n\n    template <typename U>\n     \
    \   requires(!std::same_as<U, T>) && (requires(U x) { ActedMonoid::make(x); }\
    \ || std::convertible_to<U, T>)\n    explicit DynamicLazyMonoidArray(const std::vector<U>&\
    \ v) : DynamicLazyMonoidArray() {\n        reserve_storage(v.size());\n      \
    \  root = build(0, int(v.size()), [&](int i) { return make_value(v[i]); });\n\
    \    }\n\n    DynamicLazyMonoidArray(std::initializer_list<T> init) : DynamicLazyMonoidArray()\
    \ {\n        reserve_storage(init.size());\n        root = build(0, int(init.size()),\
    \ [&](int i) { return init.begin()[i]; });\n    }\n\n    int size() const {\n\
    \        return node_count(root);\n    }\n\n    bool empty() const {\n       \
    \ return size() == 0;\n    }\n\n    void clear() {\n        reset_to_empty();\n\
    \    }\n\n    void insert(int pos, T value) {\n        assert(0 <= pos && pos\
    \ <= size());\n        root = insert_node(root, pos, std::move(value));\n    }\n\
    \n    void insert(int pos, const std::vector<T>& v) {\n        assert(0 <= pos\
    \ && pos <= size());\n        int mid = build(0, int(v.size()), [&](int i) { return\
    \ v[i]; });\n        insert_tree(pos, mid);\n    }\n\n    void insert(int pos,\
    \ std::vector<T>&& v) {\n        assert(0 <= pos && pos <= size());\n        int\
    \ mid = build(0, int(v.size()), [&](int i) { return std::move(v[i]); });\n   \
    \     insert_tree(pos, mid);\n    }\n\n    void insert(int pos, std::initializer_list<T>\
    \ init) {\n        insert(pos, std::vector<T>(init));\n    }\n\n    void insert(int\
    \ pos, const DynamicLazyMonoidArray& other) {\n        assert(0 <= pos && pos\
    \ <= size());\n        if (other.empty()) return;\n        int mid = clone_subtree_from(other,\
    \ other.root);\n        insert_tree(pos, mid);\n    }\n\n    void push_back(T\
    \ value) {\n        insert(size(), std::move(value));\n    }\n\n    void push_front(T\
    \ value) {\n        insert(0, std::move(value));\n    }\n\n    void append(const\
    \ std::vector<T>& v) {\n        insert(size(), v);\n    }\n\n    void append(std::vector<T>&&\
    \ v) {\n        insert(size(), std::move(v));\n    }\n\n    void append(const\
    \ DynamicLazyMonoidArray& other) {\n        insert(size(), other);\n    }\n\n\
    \    void erase(int pos) {\n        assert(0 <= pos && pos < size());\n      \
    \  root = erase_node(root, pos);\n    }\n\n    void erase(int l, int r) {\n  \
    \      assert(0 <= l && l <= r && r <= size());\n        if (l == r) return;\n\
    \        auto [a, rest] = split(root, l);\n        auto [b, c] = split(rest, r\
    \ - l);\n        detach(b);\n        root = join(a, c);\n    }\n\n    void pop_back()\
    \ {\n        assert(!empty());\n        erase(size() - 1);\n    }\n\n    void\
    \ pop_front() {\n        assert(!empty());\n        erase(0);\n    }\n\n    T\
    \ get(int pos) {\n        assert(0 <= pos && pos < size());\n        return prod_range(root,\
    \ pos, pos + 1);\n    }\n\n    T operator[](int pos) {\n        return get(pos);\n\
    \    }\n\n    T front() {\n        assert(!empty());\n        return get(0);\n\
    \    }\n\n    T back() {\n        assert(!empty());\n        return get(size()\
    \ - 1);\n    }\n\n    void set(int pos, T value) {\n        assert(0 <= pos &&\
    \ pos < size());\n        set_node(root, pos, std::move(value));\n    }\n\n  \
    \  void reverse(int l, int r) {\n        assert(0 <= l && l <= r && r <= size());\n\
    \        if (l == r) return;\n        auto [a, rest] = split(root, l);\n     \
    \   auto [b, c] = split(rest, r - l);\n        apply_reverse(b);\n        root\
    \ = join(join(a, b), c);\n    }\n\n    void reverse() {\n        apply_reverse(root);\n\
    \    }\n\n    void rotate(int l, int m, int r) {\n        assert(0 <= l && l <=\
    \ m && m <= r && r <= size());\n        if (l == m || m == r) return;\n      \
    \  auto [a, rest] = split(root, l);\n        auto [b, tail] = split(rest, m -\
    \ l);\n        auto [c, d] = split(tail, r - m);\n        root = join(join(a,\
    \ c), join(b, d));\n    }\n\n    void apply(int pos, const F& f) {\n        assert(0\
    \ <= pos && pos < size());\n        apply_range(root, pos, pos + 1, f);\n    }\n\
    \n    void apply(int l, int r, const F& f) {\n        assert(0 <= l && l <= r\
    \ && r <= size());\n        if (l == r) return;\n        apply_range(root, l,\
    \ r, f);\n    }\n\n    T prod(int l, int r) {\n        assert(0 <= l && l <= r\
    \ && r <= size());\n        if (l == r) return ActedMonoid::id();\n        return\
    \ prod_range(root, l, r);\n    }\n\n    T all_prod() const {\n        return pool[root].prod;\n\
    \    }\n\n    std::vector<T> to_vector() {\n        return to_vector(0, size());\n\
    \    }\n\n    std::vector<T> to_vector(int l, int r) {\n        assert(0 <= l\
    \ && l <= r && r <= size());\n        std::vector<T> res;\n        res.reserve(r\
    \ - l);\n        if (l != r) dump(root, l, r, res);\n        return res;\n   \
    \ }\n\n    DynamicLazyMonoidArray split_off(int pos) {\n        assert(0 <= pos\
    \ && pos <= size());\n        auto [l, r] = split(root, pos);\n        root =\
    \ l;\n\n        DynamicLazyMonoidArray res;\n        res.reserve_storage(node_count(r));\n\
    \        res.root = res.clone_subtree_from(*this, r);\n        detach(r);\n  \
    \      return res;\n    }\n};\n\n}  // namespace ds\n}  // namespace m1une\n\n\
    \n"
  code: "#ifndef M1UNE_DYNAMIC_LAZY_MONOID_ARRAY_HPP\n#define M1UNE_DYNAMIC_LAZY_MONOID_ARRAY_HPP\
    \ 1\n\n#include <cassert>\n#include <algorithm>\n#include <concepts>\n#include\
    \ <cstddef>\n#include <initializer_list>\n#include <type_traits>\n#include <utility>\n\
    #include <vector>\n\n#include \"../../acted_monoid/concept.hpp\"\n\n#include \"\
    ../detail/dynamic_array_common.hpp\"\n\nnamespace m1une {\nnamespace ds {\n\n\
    template <m1une::acted_monoid::IsActedMonoid ActedMonoid>\nstruct DynamicLazyMonoidArray\
    \ {\n    using T = typename ActedMonoid::value_type;\n    using F = typename ActedMonoid::operator_type;\n\
    \n   private:\n    static constexpr bool value_commutative = detail::array_commutative<ActedMonoid>;\n\
    \    using ReverseProduct = detail::ArrayReverseProduct<ActedMonoid>;\n\n    //\
    \ An AVL tree over short contiguous runs. Only a root leaf may be\n    // less\
    \ than half full. Internal nodes store no individual element.\n    static constexpr\
    \ int capacity = value_commutative && sizeof(T) <= 16 ? 32 : 16;\n    struct Node\
    \ {\n        T prod = ActedMonoid::id();\n        [[no_unique_address]] ReverseProduct\
    \ rprod = detail::array_reverse_product<ActedMonoid>(prod);\n        F lazy =\
    \ ActedMonoid::op_id();\n        int l = 0, r = 0;  // At a leaf, l is the index\
    \ of its block.\n        int count = 0;\n        unsigned char height = 0;\n \
    \       bool rev = false, has_lazy = false;\n    };\n\n    std::vector<Node> pool\
    \ = std::vector<Node>(1);\n    std::vector<T> values;\n    int root = 0;\n   \
    \ int free_leaf = 0, free_branch = 0, detached = 0;\n\n    int node_count(int\
    \ t) const { return pool[t].count; }\n    int height(int t) const { return pool[t].height;\
    \ }\n\n    auto block(int t) { return values.begin() + std::size_t(pool[t].l)\
    \ * capacity; }\n\n    template <typename U>\n    static T make_value(const U&\
    \ value) {\n        if constexpr (requires(U x) { ActedMonoid::make(x); }) {\n\
    \            return ActedMonoid::make(value);\n        } else {\n            return\
    \ static_cast<T>(value);\n        }\n    }\n\n    static T mapping_at(const F&\
    \ f, const T& value, long long ord) {\n        if constexpr (requires(F g, T x,\
    \ long long i) { ActedMonoid::mapping(g, x, i); }) {\n            return ActedMonoid::mapping(f,\
    \ value, ord);\n        } else {\n            return ActedMonoid::mapping(f, value);\n\
    \        }\n    }\n\n    static F shift_operator(const F& f, long long ord) {\n\
    \        if constexpr (requires(F g, long long i) { ActedMonoid::op_shift(g, i);\
    \ }) {\n            return ActedMonoid::op_shift(f, ord);\n        } else {\n\
    \            return f;\n        }\n    }\n\n    static F reverse_operator(const\
    \ F& f, long long size) {\n        if constexpr (requires(F g, long long n) {\
    \ ActedMonoid::op_reverse(g, n); }) {\n            return ActedMonoid::op_reverse(f,\
    \ size);\n        } else {\n            return f;\n        }\n    }\n\n    void\
    \ reserve_storage(std::size_t n) {\n        if (n == 0) return;\n        std::size_t\
    \ leaves = (n + capacity - 1) / capacity;\n        // Leave room for splitting\
    \ full blocks without moving the pool.\n        if (leaves > 1) leaves *= 2;\n\
    \        pool.reserve(2 * leaves);\n        values.reserve(capacity * leaves);\n\
    \    }\n\n    // Reuse count as a link only after the node has left the tree.\n\
    \    void recycle(int& head, int t) {\n        pool[t].count = head;\n       \
    \ head = t;\n    }\n\n    int take(int& head) {\n        int t = head;\n     \
    \   head = pool[t].count;\n        return t;\n    }\n\n    void detach(int t)\
    \ {\n        if (t) recycle(height(t) ? detached : free_leaf, t);\n    }\n\n \
    \   // Dismantle erased subtrees on demand. Reclaiming a branch exposes\n    //\
    \ two more roots, so a range deletion never scans the removed values.\n    void\
    \ reclaim_branch() {\n        int t = take(detached);\n        detach(pool[t].l);\n\
    \        detach(pool[t].r);\n        recycle(free_branch, t);\n    }\n\n    int\
    \ new_leaf(int count) {\n        while (!free_leaf && detached) reclaim_branch();\n\
    \        int t;\n        if (free_leaf) {\n            t = take(free_leaf);\n\
    \            pool[t].rev = pool[t].has_lazy = false;\n        } else {\n     \
    \       t = int(pool.size());\n            pool.emplace_back();\n            pool[t].l\
    \ = int(values.size() / capacity);\n            values.resize(values.size() +\
    \ capacity, ActedMonoid::id());\n        }\n        pool[t].count = count;\n \
    \       return t;\n    }\n\n    int new_branch() {\n        if (!free_branch &&\
    \ detached) reclaim_branch();\n        if (free_branch) return take(free_branch);\n\
    \        pool.emplace_back();\n        return int(pool.size()) - 1;\n    }\n\n\
    \    void apply_reverse(int t) {\n        if (!t || node_count(t) == 1) return;\n\
    \        Node& node = pool[t];\n        if (node.height) std::swap(node.l, node.r);\n\
    \        node.rev = !node.rev;\n        if constexpr (!value_commutative) std::swap(node.prod,\
    \ node.rprod);\n        if (node.has_lazy) node.lazy = reverse_operator(node.lazy,\
    \ node.count);\n    }\n\n    void all_apply(int t, const F& f) {\n        Node&\
    \ node = pool[t];\n        node.prod = mapping_at(f, node.prod, 0);\n        if\
    \ constexpr (!value_commutative) {\n            node.rprod = mapping_at(reverse_operator(f,\
    \ node.count), node.rprod, 0);\n        }\n        node.lazy = node.has_lazy ?\
    \ ActedMonoid::op_comp(f, node.lazy) : f;\n        node.has_lazy = true;\n   \
    \ }\n\n    void push(int t) {\n        Node& node = pool[t];\n        if (node.rev)\
    \ {\n            apply_reverse(node.l);\n            apply_reverse(node.r);\n\
    \            node.rev = false;\n        }\n        if (node.has_lazy) {\n    \
    \        all_apply(node.l, node.lazy);\n            all_apply(node.r, shift_operator(node.lazy,\
    \ node_count(node.l)));\n            node.has_lazy = false;\n        }\n    }\n\
    \n    // Materialize a block only when an operation needs individual values.\n\
    \    void expose(int t) {\n        Node& node = pool[t];\n        auto first =\
    \ block(t);\n        if (node.rev) {\n            std::reverse(first, first +\
    \ node.count);\n            node.rev = false;\n        }\n        if (node.has_lazy)\
    \ {\n            for (int i = 0; i < node.count; ++i) first[i] = mapping_at(node.lazy,\
    \ first[i], i);\n            node.has_lazy = false;\n        }\n    }\n\n    T\
    \ fold(int t, int l, int r) {\n        auto first = block(t);\n        T prod\
    \ = first[l];\n        for (int i = l + 1; i < r; ++i) prod = ActedMonoid::op(prod,\
    \ first[i]);\n        return prod;\n    }\n\n    int refresh(int t) {\n      \
    \  Node& node = pool[t];\n        node.prod = fold(t, 0, node.count);\n      \
    \  if constexpr (!value_commutative) {\n            auto first = block(t);\n \
    \           node.rprod = first[node.count - 1];\n            for (int i = node.count\
    \ - 2; i >= 0; --i) {\n                node.rprod = ActedMonoid::op(node.rprod,\
    \ first[i]);\n            }\n        }\n        return t;\n    }\n\n    void pull(int\
    \ t) {\n        Node& node = pool[t];\n        node.prod = ActedMonoid::op(pool[node.l].prod,\
    \ pool[node.r].prod);\n        if constexpr (!value_commutative) {\n         \
    \   node.rprod = ActedMonoid::op(pool[node.r].rprod, pool[node.l].rprod);\n  \
    \      }\n    }\n\n    int link(int t, int l, int r) {\n        Node& node = pool[t];\n\
    \        node.l = l;\n        node.r = r;\n        node.count = node_count(l)\
    \ + node_count(r);\n        node.height = 1 + std::max(height(l), height(r));\n\
    \        node.rev = node.has_lazy = false;\n        pull(t);\n        return t;\n\
    \    }\n\n    // Merge two boundary blocks or redistribute them evenly if they\
    \ do not fit.\n    int pack(int l, int r) {\n        expose(l);\n        expose(r);\n\
    \        int m = node_count(l), n = node_count(r);\n        auto x = block(l),\
    \ y = block(r);\n        if (m + n <= capacity) {\n            std::move(y, y\
    \ + n, x + m);\n            pool[l].count += n;\n            pool[l].prod = ActedMonoid::op(pool[l].prod,\
    \ pool[r].prod);\n            if constexpr (!value_commutative) {\n          \
    \      pool[l].rprod = ActedMonoid::op(pool[r].rprod, pool[l].rprod);\n      \
    \      }\n            recycle(free_leaf, r);\n            return l;\n        }\n\
    \        int mid = (m + n) / 2;\n        if (mid > m) {\n            auto cut\
    \ = y + (mid - m);\n            std::move(y, cut, x + m);\n            std::move(cut,\
    \ y + n, y);\n        } else {\n            std::move_backward(y, y + n, y + (m\
    \ + n - mid));\n            std::move(x + mid, x + m, y);\n        }\n       \
    \ pool[l].count = mid;\n        pool[r].count = m + n - mid;\n        refresh(l);\n\
    \        refresh(r);\n        return link(new_branch(), l, r);\n    }\n\n    int\
    \ balance(int t, int l, int r) {\n        if (height(l) > height(r) + 1) {\n \
    \           push(l);\n            int a = pool[l].l, b = pool[l].r;\n        \
    \    if (height(a) >= height(b)) return link(l, a, link(t, b, r));\n         \
    \   push(b);\n            return link(b, link(l, a, pool[b].l), link(t, pool[b].r,\
    \ r));\n        }\n        if (height(r) > height(l) + 1) {\n            push(r);\n\
    \            int a = pool[r].l, b = pool[r].r;\n            if (height(a) <= height(b))\
    \ return link(r, link(t, l, a), b);\n            push(a);\n            return\
    \ link(a, link(t, l, pool[a].l), link(r, pool[a].r, b));\n        }\n        return\
    \ link(t, l, r);\n    }\n\n    int join(int l, int r) {\n        if (!l || !r)\
    \ return l ? l : r;\n        // Descend to the adjacent leaf if one side is an\
    \ underfull block.\n        if (height(l) > height(r) + 1 || (height(l) && node_count(r)\
    \ < capacity / 2)) {\n            push(l);\n            int child = join(pool[l].r,\
    \ r);\n            return balance(l, pool[l].l, child);\n        }\n        if\
    \ (height(r) > height(l) + 1 || (height(r) && node_count(l) < capacity / 2)) {\n\
    \            push(r);\n            int child = join(l, pool[r].l);\n         \
    \   return balance(r, child, pool[r].r);\n        }\n        if (node_count(l)\
    \ < capacity / 2 || node_count(r) < capacity / 2) return pack(l, r);\n       \
    \ return link(new_branch(), l, r);\n    }\n\n    std::pair<int, int> split(int\
    \ t, int pos) {\n        if (pos == 0) return {0, t};\n        if (pos == node_count(t))\
    \ return {t, 0};\n        if (!height(t)) {\n            expose(t);\n        \
    \    int r = new_leaf(node_count(t) - pos);\n            std::move(block(t) +\
    \ pos, block(t) + node_count(t), block(r));\n            pool[t].count = pos;\n\
    \            return {refresh(t), refresh(r)};\n        }\n        push(t);\n \
    \       int l = pool[t].l, r = pool[t].r;\n        recycle(free_branch, t);\n\
    \        int mid = node_count(l);\n        if (pos == mid) return {l, r};\n  \
    \      if (pos < mid) {\n            auto [a, b] = split(l, pos);\n          \
    \  return {a, join(b, r)};\n        }\n        auto [a, b] = split(r, pos - mid);\n\
    \        return {join(l, a), b};\n    }\n\n    int insert_node(int t, int pos,\
    \ T value) {\n        if (!t) {\n            t = new_leaf(1);\n            block(t)[0]\
    \ = std::move(value);\n            return refresh(t);\n        }\n        if (!height(t))\
    \ {\n            expose(t);\n            if (node_count(t) < capacity) {\n   \
    \             auto first = block(t);\n                std::move_backward(first\
    \ + pos, first + node_count(t), first + node_count(t) + 1);\n                first[pos]\
    \ = std::move(value);\n                ++pool[t].count;\n                return\
    \ refresh(t);\n            }\n            auto [l, r] = split(t, capacity / 2);\n\
    \            if (pos < capacity / 2) l = insert_node(l, pos, std::move(value));\n\
    \            else r = insert_node(r, pos - capacity / 2, std::move(value));\n\
    \            return link(new_branch(), l, r);\n        }\n        push(t);\n \
    \       int l = pool[t].l, r = pool[t].r;\n        if (pos < node_count(l)) l\
    \ = insert_node(l, pos, std::move(value));\n        else r = insert_node(r, pos\
    \ - node_count(l), std::move(value));\n        return balance(t, l, r);\n    }\n\
    \n    int erase_node(int t, int pos) {\n        if (!height(t)) {\n          \
    \  if (node_count(t) == 1) {\n                recycle(free_leaf, t);\n       \
    \         return 0;\n            }\n            expose(t);\n            auto first\
    \ = block(t);\n            std::move(first + pos + 1, first + node_count(t), first\
    \ + pos);\n            --pool[t].count;\n            return refresh(t);\n    \
    \    }\n        push(t);\n        int l = pool[t].l, r = pool[t].r;\n        if\
    \ (pos < node_count(l)) l = erase_node(l, pos);\n        else r = erase_node(r,\
    \ pos - node_count(l));\n        if (node_count(l) < capacity / 2 || node_count(r)\
    \ < capacity / 2) {\n            recycle(free_branch, t);\n            return\
    \ join(l, r);\n        }\n        return balance(t, l, r);\n    }\n\n    void\
    \ set_node(int t, int pos, T value) {\n        if (!height(t)) {\n           \
    \ expose(t);\n            block(t)[pos] = std::move(value);\n            refresh(t);\n\
    \            return;\n        }\n        push(t);\n        int mid = node_count(pool[t].l);\n\
    \        if (pos < mid) set_node(pool[t].l, pos, std::move(value));\n        else\
    \ set_node(pool[t].r, pos - mid, std::move(value));\n        pull(t);\n    }\n\
    \n    void apply_range(int t, int l, int r, const F& f) {\n        if (l == 0\
    \ && r == node_count(t)) {\n            all_apply(t, f);\n            return;\n\
    \        }\n        if (!height(t)) {\n            expose(t);\n            auto\
    \ first = block(t);\n            for (int i = l; i < r; ++i) first[i] = mapping_at(f,\
    \ first[i], i - l);\n            refresh(t);\n            return;\n        }\n\
    \        push(t);\n        int mid = node_count(pool[t].l);\n        if (l < mid)\
    \ apply_range(pool[t].l, l, std::min(r, mid), f);\n        if (r > mid) {\n  \
    \          apply_range(pool[t].r, std::max(0, l - mid), r - mid, shift_operator(f,\
    \ std::max(0, mid - l)));\n        }\n        pull(t);\n    }\n\n    T prod_range(int\
    \ t, int l, int r) {\n        if (l == 0 && r == node_count(t)) return pool[t].prod;\n\
    \        if (!height(t)) {\n            expose(t);\n            return fold(t,\
    \ l, r);\n        }\n        push(t);\n        int mid = node_count(pool[t].l);\n\
    \        if (r <= mid) return prod_range(pool[t].l, l, r);\n        if (l >= mid)\
    \ return prod_range(pool[t].r, l - mid, r - mid);\n        return ActedMonoid::op(prod_range(pool[t].l,\
    \ l, mid), prod_range(pool[t].r, 0, r - mid));\n    }\n\n    void dump(int t,\
    \ int l, int r, std::vector<T>& result) {\n        if (!height(t)) {\n       \
    \     expose(t);\n            result.insert(result.end(), block(t) + l, block(t)\
    \ + r);\n            return;\n        }\n        push(t);\n        int mid = node_count(pool[t].l);\n\
    \        if (l < mid) dump(pool[t].l, l, std::min(r, mid), result);\n        if\
    \ (r > mid) dump(pool[t].r, std::max(0, l - mid), r - mid, result);\n    }\n\n\
    \    int clone_subtree_from(const DynamicLazyMonoidArray& other, int t) {\n  \
    \      if (!t) return 0;\n        // Save indices, not references, across allocations\
    \ during self-insertion.\n        Node node = other.pool[t];\n        if (!node.height)\
    \ {\n            int leaf = new_leaf(node.count);\n            auto first = other.values.begin()\
    \ + std::size_t(node.l) * capacity;\n            std::copy_n(first, node.count,\
    \ block(leaf));\n            node.l = pool[leaf].l;\n            pool[leaf] =\
    \ std::move(node);\n            return leaf;\n        }\n        node.l = clone_subtree_from(other,\
    \ node.l);\n        node.r = clone_subtree_from(other, node.r);\n        int branch\
    \ = new_branch();\n        pool[branch] = std::move(node);\n        return branch;\n\
    \    }\n\n    template <class Get>\n    int build(int first, int last, const Get&\
    \ get) {\n        int n = last - first;\n        if (!n) return 0;\n        if\
    \ (n <= capacity) {\n            int t = new_leaf(n);\n            auto out =\
    \ block(t);\n            for (int i = 0; i < n; ++i) out[i] = get(first + i);\n\
    \            return refresh(t);\n        }\n        // Divide by the number of\
    \ blocks so the last leaf is not a short tail.\n        int leaves = (n - 1) /\
    \ capacity + 1;\n        int mid = first + int(1LL * n * (leaves / 2) / leaves);\n\
    \        int l = build(first, mid, get);\n        int r = build(mid, last, get);\n\
    \        return link(new_branch(), l, r);\n    }\n\n    void insert_tree(int pos,\
    \ int tree) {\n        if (!tree) return;\n        auto [l, r] = split(root, pos);\n\
    \        root = join(join(l, tree), r);\n    }\n\n    void reset_to_empty() {\n\
    \        pool.clear();\n        pool.emplace_back();\n        values.clear();\n\
    \        root = free_leaf = free_branch = detached = 0;\n    }\n\n   public:\n\
    \    DynamicLazyMonoidArray() = default;\n    DynamicLazyMonoidArray(const DynamicLazyMonoidArray&)\
    \ = default;\n    DynamicLazyMonoidArray& operator=(const DynamicLazyMonoidArray&)\
    \ = default;\n\n    DynamicLazyMonoidArray(DynamicLazyMonoidArray&& other) noexcept\n\
    \        : pool(std::move(other.pool)), values(std::move(other.values)), root(other.root),\n\
    \          free_leaf(other.free_leaf), free_branch(other.free_branch), detached(other.detached)\
    \ {\n        other.reset_to_empty();\n    }\n\n    DynamicLazyMonoidArray& operator=(DynamicLazyMonoidArray&&\
    \ other) noexcept {\n        if (this != &other) {\n            pool = std::move(other.pool);\n\
    \            values = std::move(other.values);\n            root = other.root;\n\
    \            free_leaf = other.free_leaf;\n            free_branch = other.free_branch;\n\
    \            detached = other.detached;\n            other.reset_to_empty();\n\
    \        }\n        return *this;\n    }\n\n    explicit DynamicLazyMonoidArray(int\
    \ n) : DynamicLazyMonoidArray(n, ActedMonoid::id()) {}\n\n    DynamicLazyMonoidArray(int\
    \ n, const T& value) : DynamicLazyMonoidArray() {\n        assert(0 <= n);\n \
    \       reserve_storage(n);\n        root = build(0, n, [&](int) { return value;\
    \ });\n    }\n\n    explicit DynamicLazyMonoidArray(const std::vector<T>& v) :\
    \ DynamicLazyMonoidArray() {\n        reserve_storage(v.size());\n        root\
    \ = build(0, int(v.size()), [&](int i) { return v[i]; });\n    }\n\n    explicit\
    \ DynamicLazyMonoidArray(std::vector<T>&& v) : DynamicLazyMonoidArray() {\n  \
    \      reserve_storage(v.size());\n        root = build(0, int(v.size()), [&](int\
    \ i) { return std::move(v[i]); });\n    }\n\n    template <typename U>\n     \
    \   requires(!std::same_as<U, T>) && (requires(U x) { ActedMonoid::make(x); }\
    \ || std::convertible_to<U, T>)\n    explicit DynamicLazyMonoidArray(const std::vector<U>&\
    \ v) : DynamicLazyMonoidArray() {\n        reserve_storage(v.size());\n      \
    \  root = build(0, int(v.size()), [&](int i) { return make_value(v[i]); });\n\
    \    }\n\n    DynamicLazyMonoidArray(std::initializer_list<T> init) : DynamicLazyMonoidArray()\
    \ {\n        reserve_storage(init.size());\n        root = build(0, int(init.size()),\
    \ [&](int i) { return init.begin()[i]; });\n    }\n\n    int size() const {\n\
    \        return node_count(root);\n    }\n\n    bool empty() const {\n       \
    \ return size() == 0;\n    }\n\n    void clear() {\n        reset_to_empty();\n\
    \    }\n\n    void insert(int pos, T value) {\n        assert(0 <= pos && pos\
    \ <= size());\n        root = insert_node(root, pos, std::move(value));\n    }\n\
    \n    void insert(int pos, const std::vector<T>& v) {\n        assert(0 <= pos\
    \ && pos <= size());\n        int mid = build(0, int(v.size()), [&](int i) { return\
    \ v[i]; });\n        insert_tree(pos, mid);\n    }\n\n    void insert(int pos,\
    \ std::vector<T>&& v) {\n        assert(0 <= pos && pos <= size());\n        int\
    \ mid = build(0, int(v.size()), [&](int i) { return std::move(v[i]); });\n   \
    \     insert_tree(pos, mid);\n    }\n\n    void insert(int pos, std::initializer_list<T>\
    \ init) {\n        insert(pos, std::vector<T>(init));\n    }\n\n    void insert(int\
    \ pos, const DynamicLazyMonoidArray& other) {\n        assert(0 <= pos && pos\
    \ <= size());\n        if (other.empty()) return;\n        int mid = clone_subtree_from(other,\
    \ other.root);\n        insert_tree(pos, mid);\n    }\n\n    void push_back(T\
    \ value) {\n        insert(size(), std::move(value));\n    }\n\n    void push_front(T\
    \ value) {\n        insert(0, std::move(value));\n    }\n\n    void append(const\
    \ std::vector<T>& v) {\n        insert(size(), v);\n    }\n\n    void append(std::vector<T>&&\
    \ v) {\n        insert(size(), std::move(v));\n    }\n\n    void append(const\
    \ DynamicLazyMonoidArray& other) {\n        insert(size(), other);\n    }\n\n\
    \    void erase(int pos) {\n        assert(0 <= pos && pos < size());\n      \
    \  root = erase_node(root, pos);\n    }\n\n    void erase(int l, int r) {\n  \
    \      assert(0 <= l && l <= r && r <= size());\n        if (l == r) return;\n\
    \        auto [a, rest] = split(root, l);\n        auto [b, c] = split(rest, r\
    \ - l);\n        detach(b);\n        root = join(a, c);\n    }\n\n    void pop_back()\
    \ {\n        assert(!empty());\n        erase(size() - 1);\n    }\n\n    void\
    \ pop_front() {\n        assert(!empty());\n        erase(0);\n    }\n\n    T\
    \ get(int pos) {\n        assert(0 <= pos && pos < size());\n        return prod_range(root,\
    \ pos, pos + 1);\n    }\n\n    T operator[](int pos) {\n        return get(pos);\n\
    \    }\n\n    T front() {\n        assert(!empty());\n        return get(0);\n\
    \    }\n\n    T back() {\n        assert(!empty());\n        return get(size()\
    \ - 1);\n    }\n\n    void set(int pos, T value) {\n        assert(0 <= pos &&\
    \ pos < size());\n        set_node(root, pos, std::move(value));\n    }\n\n  \
    \  void reverse(int l, int r) {\n        assert(0 <= l && l <= r && r <= size());\n\
    \        if (l == r) return;\n        auto [a, rest] = split(root, l);\n     \
    \   auto [b, c] = split(rest, r - l);\n        apply_reverse(b);\n        root\
    \ = join(join(a, b), c);\n    }\n\n    void reverse() {\n        apply_reverse(root);\n\
    \    }\n\n    void rotate(int l, int m, int r) {\n        assert(0 <= l && l <=\
    \ m && m <= r && r <= size());\n        if (l == m || m == r) return;\n      \
    \  auto [a, rest] = split(root, l);\n        auto [b, tail] = split(rest, m -\
    \ l);\n        auto [c, d] = split(tail, r - m);\n        root = join(join(a,\
    \ c), join(b, d));\n    }\n\n    void apply(int pos, const F& f) {\n        assert(0\
    \ <= pos && pos < size());\n        apply_range(root, pos, pos + 1, f);\n    }\n\
    \n    void apply(int l, int r, const F& f) {\n        assert(0 <= l && l <= r\
    \ && r <= size());\n        if (l == r) return;\n        apply_range(root, l,\
    \ r, f);\n    }\n\n    T prod(int l, int r) {\n        assert(0 <= l && l <= r\
    \ && r <= size());\n        if (l == r) return ActedMonoid::id();\n        return\
    \ prod_range(root, l, r);\n    }\n\n    T all_prod() const {\n        return pool[root].prod;\n\
    \    }\n\n    std::vector<T> to_vector() {\n        return to_vector(0, size());\n\
    \    }\n\n    std::vector<T> to_vector(int l, int r) {\n        assert(0 <= l\
    \ && l <= r && r <= size());\n        std::vector<T> res;\n        res.reserve(r\
    \ - l);\n        if (l != r) dump(root, l, r, res);\n        return res;\n   \
    \ }\n\n    DynamicLazyMonoidArray split_off(int pos) {\n        assert(0 <= pos\
    \ && pos <= size());\n        auto [l, r] = split(root, pos);\n        root =\
    \ l;\n\n        DynamicLazyMonoidArray res;\n        res.reserve_storage(node_count(r));\n\
    \        res.root = res.clone_subtree_from(*this, r);\n        detach(r);\n  \
    \      return res;\n    }\n};\n\n}  // namespace ds\n}  // namespace m1une\n\n\
    #endif  // M1UNE_DYNAMIC_LAZY_MONOID_ARRAY_HPP\n"
  dependsOn:
  - acted_monoid/concept.hpp
  - ds/detail/dynamic_array_common.hpp
  isVerificationFile: false
  path: ds/dynamic_array/dynamic_lazy_monoid_array.hpp
  requiredBy: []
  timestamp: '2026-12-20 19:03:22+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/ds/dynamic_array/dynamic_lazy_monoid_array.test.cpp
  - verify/ds/dynamic_array/dynamic_lazy_monoid_array_range_linear.test.cpp
documentation_of: ds/dynamic_array/dynamic_lazy_monoid_array.hpp
layout: document
title: Dynamic Lazy Monoid Array
---

## Overview

`DynamicLazyMonoidArray` supports insertion, deletion, reversal, rotation,
range updates and ordered range products on a sequence. Use zero-based
indices and half-open ranges. Updates mutate the current sequence.
For example, `a.append(a)` appends a copy of the original sequence.

An AVL tree indexes blocks of consecutive values. Each block holds up to
32 values for a commutative monoid with `sizeof(T) <= 16`, or 16 otherwise.
Except for a single root block, blocks stay at least half full.
A full subtree can be updated or reversed without visiting its elements.
Partial operations may scan the two boundary blocks.

## Complexity Notation

* $N$ is the current sequence length.
* $M$ is the number of inserted or appended values.
* $K$ is the number of returned or moved values.
* $V$ counts allocated node and value slots, including erased slots awaiting reuse.

The bounds treat the block capacity and monoid operations as constant.
They include amortized storage growth and recycling. A range deletion
detaches a subtree. Later allocations reclaim its nodes and blocks on
demand. The pool keeps its capacity after `clear()`. Copying the array
copies all $V$ slots in $O(V)$ time.

## Template Parameters

* `ActedMonoid` must satisfy `m1une::acted_monoid::IsActedMonoid`.
  `T` and `F` denote its `value_type` and `operator_type`.
* If `ActedMonoid::commutative` is `true`, nodes omit the reversed product.
  Otherwise both orders are stored to support `reverse`.
* For position-dependent actions, supply `mapping(f, value, offset)`,
  `op_shift(f, offset)` and `op_reverse(f, length)`. The first position
  of an updated range has offset zero.

## Construction

* `DynamicLazyMonoidArray()`
  Constructs an empty sequence. ($O(1)$)

* `DynamicLazyMonoidArray(int n)`
  Constructs a sequence with `n` copies of `ActedMonoid::id()`. ($O(N)$)

* `DynamicLazyMonoidArray(int n, const T& value)`
  Constructs a sequence with `n` copies of `value`. ($O(N)$)

* `DynamicLazyMonoidArray(const std::vector<T>& v)`
  Constructs the sequence from acted-monoid values. ($O(N)$)

* `DynamicLazyMonoidArray(std::vector<T>&& v)`
  Constructs the sequence by moving acted-monoid values. ($O(N)$)

* `DynamicLazyMonoidArray(const std::vector<U>& v)`
  Constructs the sequence from another type using `ActedMonoid::make(x)` if available, otherwise `static_cast<T>(x)`. ($O(N)$)

* `DynamicLazyMonoidArray(std::initializer_list<T> init)`
  Constructs the sequence from an initializer list of acted-monoid values. ($O(N)$)

## Methods

| Method | Description | Complexity |
| --- | --- | --- |
| `int size() const` | Returns the number of elements. | $O(1)$ |
| `bool empty() const` | Returns whether the sequence is empty. | $O(1)$ |
| `void clear()` | Destroys all stored values and keeps pool capacity. | $O(V)$ |
| `void insert(int pos, T value)` | Inserts `value` before index `pos`. | $O(\log N)$ |
| `void insert(int pos, const std::vector<T>& v)`, `void insert(int pos, std::vector<T>&& v)`, `void insert(int pos, std::initializer_list<T> init)` | Inserts the given values before index `pos`. | $O(M + \log N)$ |
| `void insert(int pos, const DynamicLazyMonoidArray& other)` | Inserts a copy of `other` before index `pos`. | $O(M + \log N)$ |
| `void push_back(T value)`, `void push_front(T value)` | Inserts one value at the end or beginning. | $O(\log N)$ |
| `void append(const std::vector<T>& v)`, `void append(std::vector<T>&& v)` | Appends all values in `v`. | $O(M + \log N)$ |
| `void append(const DynamicLazyMonoidArray& other)` | Appends a copy of `other`. | $O(M + \log N)$ |
| `void erase(int pos)` | Removes the value at index `pos`. | $O(\log N)$ |
| `void erase(int l, int r)` | Removes the half-open range `[l, r)`. | $O(\log N)$ |
| `void pop_back()`, `void pop_front()` | Removes one value from the end or beginning. | $O(\log N)$ |
| `T get(int pos)`, `T operator[](int pos)`, `T front()`, `T back()` | Reads a single value after propagating pending actions. | $O(\log N)$ |
| `void set(int pos, T value)` | Replaces index `pos` and rebuilds affected products. | $O(\log N)$ |
| `void reverse(int l, int r)` | Reverses the half-open range `[l, r)`. | $O(\log N)$ |
| `void reverse()` | Reverses the entire sequence. | $O(1)$ |
| `void rotate(int l, int m, int r)` | Moves `[m, r)` before `[l, m)`, like `std::rotate`. | $O(\log N)$ |
| `void apply(int pos, const F& f)` | Applies lazy operator `f` to the value at index `pos`. | $O(\log N)$ |
| `void apply(int l, int r, const F& f)` | Applies lazy operator `f` to every value in `[l, r)`. | $O(\log N)$ |
| `T prod(int l, int r)` | Returns the acted-monoid product over `[l, r)`. | $O(\log N)$ |
| `T all_prod() const` | Returns the acted-monoid product over the whole sequence. | $O(1)$ |
| `std::vector<T> to_vector()` | Pushes lazy tags and dumps the sequence to `std::vector`. | $O(N)$ |
| `std::vector<T> to_vector(int l, int r)` | Dumps `[l, r)` to `std::vector`, where $K = r - l$. | $O(K + \log N)$ |
| `DynamicLazyMonoidArray split_off(int pos)` | Removes `[pos, N)` and returns it as a new sequence with its own pool, where $K = N - \mathrm{pos}$. | $O(K + \log N)$ |

## Notes

`get`, `prod`, and `to_vector` are non-const because they may push pending lazy tags while walking the tree.

`size()` counts positions independently of the aggregate. In particular,
`Array(n)` has $n$ positions even if the identity represents zero elements.
For size-aware acted monoids such as `RangeAddRangeSum`, `ActedMonoid::id()` often has size `0`. In that case, prefer constructing from raw values or from explicit leaf values:

```cpp
using AM = m1une::acted_monoid::RangeAddRangeSum<long long>;
using Array = m1une::ds::DynamicLazyMonoidArray<AM>;

Array a(std::vector<long long>(n, 0)); // uses AM::make(x)
Array b(n, AM::make(0));               // explicit leaf value
```

Order-aware acted monoids should store relative order information such as `size`, `ord`, or `ord_sum`, not immutable global indices. Arithmetic-progression acted monoids use range-local order; to apply a global formula on `[l, r)`, shift the constant term by `a * l`.

## Example

<!-- verify-run -->
```cpp
#include <cassert>
#include "ds/dynamic_array/dynamic_lazy_monoid_array.hpp"
#include "acted_monoid/range_add_range_sum.hpp"
#include <vector>

using AM = m1une::acted_monoid::RangeAddRangeSum<long long>;
using Array = m1une::ds::DynamicLazyMonoidArray<AM>;

int main() {
    Array a(std::vector<long long>{1, 2, 3, 4, 5});

    a.apply(1, 4, 10);                 // {1, 12, 13, 14, 5}
    assert(a.prod(0, 5).sum == 45);

    a.reverse(1, 5);                   // {1, 5, 14, 13, 12}
    a.set(2, AM::make(100));           // {1, 5, 100, 13, 12}

    assert(a.prod(1, 4).sum == 118);
    a.erase(2);
    a.insert(2, {AM::make(7), AM::make(8)});
    assert(a.size() == 6 && a.prod(2, 4).sum == 15);

    return 0;
}
```
