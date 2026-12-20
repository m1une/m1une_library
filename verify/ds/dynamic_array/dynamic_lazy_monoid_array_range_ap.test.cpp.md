---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: acted_monoid/concept.hpp
    title: Acted Monoid Concept
  - icon: ':heavy_check_mark:'
    path: acted_monoid/range_ap_add_range_sum.hpp
    title: Range AP Add Range Sum
  - icon: ':heavy_check_mark:'
    path: ds/detail/dynamic_array_common.hpp
    title: ds/detail/dynamic_array_common.hpp
  - icon: ':heavy_check_mark:'
    path: ds/dynamic_array/dynamic_lazy_monoid_array.hpp
    title: Dynamic Lazy Monoid Array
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
    PROBLEM: https://judge.yosupo.jp/problem/aplusb
    links:
    - https://judge.yosupo.jp/problem/aplusb
  bundledCode: "#line 1 \"verify/ds/dynamic_array/dynamic_lazy_monoid_array_range_ap.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/aplusb\"\n\n#line 1 \"ds/dynamic_array/dynamic_lazy_monoid_array.hpp\"\
    \n\n\n\n#include <cassert>\n#include <algorithm>\n#include <concepts>\n#include\
    \ <cstddef>\n#include <initializer_list>\n#include <type_traits>\n#include <utility>\n\
    #include <vector>\n\n#line 1 \"acted_monoid/concept.hpp\"\n\n\n\n#line 5 \"acted_monoid/concept.hpp\"\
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
    \n#line 4 \"verify/ds/dynamic_array/dynamic_lazy_monoid_array_range_ap.test.cpp\"\
    \n\n#line 1 \"utilities/fast_io.hpp\"\n\n\n\n#line 5 \"utilities/fast_io.hpp\"\
    \n#include <array>\n#include <cerrno>\n#include <charconv>\n#line 9 \"utilities/fast_io.hpp\"\
    \n#include <cstdio>\n#include <cstdlib>\n#line 12 \"utilities/fast_io.hpp\"\n\
    #include <cstring>\n#include <iterator>\n#include <string>\n#include <sys/stat.h>\n\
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
    \ m1une\n\n\n#line 8 \"verify/ds/dynamic_array/dynamic_lazy_monoid_array_range_ap.test.cpp\"\
    \n#include <numeric>\n#include <random>\n#line 13 \"verify/ds/dynamic_array/dynamic_lazy_monoid_array_range_ap.test.cpp\"\
    \n\n#line 1 \"acted_monoid/range_ap_add_range_sum.hpp\"\n\n\n\n#line 5 \"acted_monoid/range_ap_add_range_sum.hpp\"\
    \n\nnamespace m1une {\nnamespace acted_monoid {\n\ntemplate <typename T>\nstruct\
    \ RangeApAddRangeSumNode {\n    T sum;\n    long long size;\n    T ord_sum;\n\
    };\n\ntemplate <typename T>\nstruct RangeApAddRangeSum {\n    using value_type\
    \ = RangeApAddRangeSumNode<T>;\n    using operator_type = std::pair<T, T>;  //\
    \ {a, b} for adding a * i + b\n    static constexpr bool commutative = false;\n\
    \    static constexpr bool operator_commutative = true;\n\n    // Value Monoid\
    \ (Sum)\n    static constexpr value_type id() {\n        return {T(0), 0, T(0)};\n\
    \    }\n    static constexpr value_type op(const value_type& a, const value_type&\
    \ b) {\n        return {a.sum + b.sum, a.size + b.size, a.ord_sum + b.ord_sum\
    \ + T(a.size) * T(b.size)};\n    }\n\n    // Operator Monoid (Add)\n    static\
    \ constexpr operator_type op_id() {\n        return {T(0), T(0)};\n    }\n   \
    \ static constexpr operator_type op_comp(const operator_type& f, const operator_type&\
    \ g) {\n        return {f.first + g.first, f.second + g.second};\n    }\n\n  \
    \  static constexpr value_type mapping(const operator_type& f, const value_type&\
    \ x) {\n        return mapping(f, x, 0);\n    }\n\n    static constexpr value_type\
    \ mapping(const operator_type& f, const value_type& x, long long ord) {\n    \
    \    return {x.sum + f.first * (x.ord_sum + T(ord) * T(x.size)) + f.second * T(x.size),\
    \ x.size, x.ord_sum};\n    }\n\n    static constexpr operator_type op_shift(const\
    \ operator_type& f, long long ord) {\n        return {f.first, f.second + f.first\
    \ * T(ord)};\n    }\n\n    static constexpr operator_type op_reverse(const operator_type&\
    \ f, long long size) {\n        return {-f.first, f.second + f.first * T(size\
    \ - 1)};\n    }\n\n    static constexpr value_type make(const T& val) {\n    \
    \    return {val, 1, T(0)};\n    }\n};\n\n}  // namespace acted_monoid\n}  //\
    \ namespace m1une\n\n\n#line 15 \"verify/ds/dynamic_array/dynamic_lazy_monoid_array_range_ap.test.cpp\"\
    \n\nusing AM = m1une::acted_monoid::RangeApAddRangeSum<long long>;\nusing Node\
    \ = AM::value_type;\nusing Array = m1une::ds::DynamicLazyMonoidArray<AM>;\n\n\
    std::vector<long long> sums(std::vector<Node> a) {\n    std::vector<long long>\
    \ res;\n    res.reserve(a.size());\n    for (Node x : a) res.push_back(x.sum);\n\
    \    return res;\n}\n\nlong long sum_range(const std::vector<long long>& a, int\
    \ l, int r) {\n    return std::accumulate(a.begin() + l, a.begin() + r, 0LL);\n\
    }\n\nvoid assert_all_ranges(Array& a, const std::vector<long long>& expected)\
    \ {\n    assert(sums(a.to_vector()) == expected);\n    assert(a.all_prod().sum\
    \ == sum_range(expected, 0, int(expected.size())));\n    for (int l = 0; l <=\
    \ int(expected.size()); l++) {\n        for (int r = l; r <= int(expected.size());\
    \ r++) {\n            assert(a.prod(l, r).sum == sum_range(expected, l, r));\n\
    \        }\n    }\n}\n\n// A non-commutative value operation checks the order\
    \ of entire blocks.\nstruct ConcatShift {\n    using value_type = std::string;\n\
    \    using operator_type = int;\n    static value_type id() { return {}; }\n \
    \   static value_type op(const value_type& a, const value_type& b) { return a\
    \ + b; }\n    static int op_id() { return 0; }\n    static int op_comp(int f,\
    \ int g) { return (f + g) % 26; }\n    static value_type mapping(int f, value_type\
    \ x) {\n        for (char& c : x) c = char('a' + (c - 'a' + f) % 26);\n      \
    \  return x;\n    }\n};\n\nvoid test_block_boundaries() {\n    std::string expected;\n\
    \    std::vector<std::string> items;\n    for (int i = 0; i < 129; ++i) {\n  \
    \      expected += char('a' + i % 26);\n        items.emplace_back(1, expected.back());\n\
    \    }\n    m1une::ds::DynamicLazyMonoidArray<ConcatShift> a(items);\n    a.apply(4,\
    \ 120, 3);\n    expected.replace(4, 116, ConcatShift::mapping(3, expected.substr(4,\
    \ 116)));\n    a.reverse(7, 126);\n    std::reverse(expected.begin() + 7, expected.begin()\
    \ + 126);\n    assert(a.all_prod() == expected);\n    a.append(a);\n    expected\
    \ += expected;\n    a.erase(13, 231);\n    expected.erase(13, 218);\n    auto\
    \ suffix = a.split_off(17);\n    a.insert(8, suffix);\n    expected = expected.substr(0,\
    \ 8) + expected.substr(17) + expected.substr(8, 9);\n    assert(a.all_prod() ==\
    \ expected);\n    for (int l = 0; l <= a.size(); ++l) {\n        for (int r =\
    \ l; r <= a.size(); ++r) {\n            assert(a.prod(l, r) == expected.substr(l,\
    \ r - l));\n        }\n    }\n}\n\nvoid test_large_range_actions() {\n    std::mt19937\
    \ rng(93);\n    std::vector<long long> v(257);\n    std::iota(v.begin(), v.end(),\
    \ 0LL);\n    Array a(v);\n    for (int step = 0; step < 1200; ++step) {\n    \
    \    int l = int(rng() % (v.size() + 1)), r = int(rng() % (v.size() + 1));\n \
    \       if (l > r) std::swap(l, r);\n        if (step % 5 == 0) {\n          \
    \  a.erase(l, r);\n            v.erase(v.begin() + l, v.begin() + r);\n      \
    \      int pos = int(rng() % (v.size() + 1));\n            a.insert(pos, std::vector<Node>(r\
    \ - l, AM::make(step)));\n            v.insert(v.begin() + pos, r - l, step);\n\
    \        } else if (step % 5 == 1) {\n            a.reverse(l, r);\n         \
    \   std::reverse(v.begin() + l, v.begin() + r);\n        } else if (step % 5 ==\
    \ 2) {\n            auto suffix = a.split_off(l);\n            a.append(suffix);\n\
    \        } else {\n            a.apply(l, r, {2, -3});\n            for (int i\
    \ = l; i < r; ++i) v[i] += 2 * (i - l) - 3;\n        }\n        assert(a.size()\
    \ == int(v.size()));\n        assert(a.all_prod().sum == sum_range(v, 0, a.size()));\n\
    \        assert(a.prod(l, r).sum == sum_range(v, l, r));\n        if (step % 17\
    \ == 0) assert(sums(a.to_vector()) == v);\n    }\n}\n\nint main() {\n    test_block_boundaries();\n\
    \    test_large_range_actions();\n    m1une::utilities::FastInput fast_input;\n\
    \    m1une::utilities::FastOutput fast_output;\n\n    {\n        Array a(std::vector<long\
    \ long>{0, 0, 0, 0});\n        a.apply(1, 4, {2, 3});\n        a.insert(2, AM::make(100));\n\
    \        assert_all_ranges(a, {0, 3, 100, 5, 7});\n\n        a.apply(1, 5, {10,\
    \ 0});\n        assert_all_ranges(a, {0, 3, 110, 25, 37});\n    }\n    {\n   \
    \     Array a(std::vector<long long>{0, 0, 0, 0, 0});\n        a.apply(0, 5, {1,\
    \ 0});\n        a.insert(2, AM::make(100));\n        assert_all_ranges(a, {0,\
    \ 1, 100, 2, 3, 4});\n    }\n    {\n        Array a(std::vector<long long>{0,\
    \ 0, 0, 0});\n        a.apply(0, 4, {1, 0});\n        a.reverse();\n        a.insert(1,\
    \ AM::make(9));\n        a.apply(1, 4, {2, 1});\n        assert_all_ranges(a,\
    \ {3, 10, 5, 6, 0});\n    }\n    {\n        Array a(std::vector<long long>{1,\
    \ 2, 3});\n        a.erase(1);\n        Array copied = a;\n        a.insert(1,\
    \ AM::make(9));\n        copied.insert(1, AM::make(8));\n        assert_all_ranges(a,\
    \ {1, 9, 3});\n        assert_all_ranges(copied, {1, 8, 3});\n\n        copied.erase(1);\n\
    \        Array moved = std::move(copied);\n        moved.insert(1, AM::make(7));\n\
    \        assert(copied.empty());\n        assert_all_ranges(moved, {1, 7, 3});\n\
    \    }\n\n    {\n        Array a(std::vector<long long>{1, 2, 3});\n        a.erase(1);\n\
    \        const std::vector<Node> batch = {AM::make(7), AM::make(8)};\n       \
    \ a.insert(1, batch);\n        assert_all_ranges(a, {1, 7, 8, 3});\n        a.apply(0,\
    \ 4, {2, 3});\n        a.reverse();\n        a.erase(1, 3);\n        a.append(std::vector<Node>{AM::make(4),\
    \ AM::make(5)});\n        assert_all_ranges(a, {12, 4, 4, 5});\n        auto suffix\
    \ = a.split_off(2);\n        a.append(a);\n        assert_all_ranges(a, {12, 4,\
    \ 12, 4});\n        assert_all_ranges(suffix, {4, 5});\n    }\n\n    std::mt19937\
    \ rng(3);\n    Array a;\n    std::vector<long long> expected;\n    for (int step\
    \ = 0; step < 500; step++) {\n        int op = int(rng() % 8);\n        if (op\
    \ == 0 || expected.empty()) {\n            int pos = int(rng() % (expected.size()\
    \ + 1));\n            long long value = int(rng() % 101) - 50;\n            a.insert(pos,\
    \ AM::make(value));\n            expected.insert(expected.begin() + pos, value);\n\
    \        } else if (op == 1) {\n            int pos = int(rng() % expected.size());\n\
    \            a.erase(pos);\n            expected.erase(expected.begin() + pos);\n\
    \        } else if (op == 2) {\n            int l = int(rng() % (expected.size()\
    \ + 1));\n            int r = int(rng() % (expected.size() + 1));\n          \
    \  if (l > r) std::swap(l, r);\n            long long coef = int(rng() % 11) -\
    \ 5;\n            long long add = int(rng() % 21) - 10;\n            a.apply(l,\
    \ r, {coef, add});\n            for (int i = l; i < r; i++) expected[i] += coef\
    \ * (i - l) + add;\n        } else if (op == 3) {\n            int l = int(rng()\
    \ % (expected.size() + 1));\n            int r = int(rng() % (expected.size()\
    \ + 1));\n            if (l > r) std::swap(l, r);\n            a.reverse(l, r);\n\
    \            std::reverse(expected.begin() + l, expected.begin() + r);\n     \
    \   } else if (op == 5) {\n            int pos = int(rng() % (expected.size()\
    \ + 1));\n            std::vector<long long> values(rng() % 5);\n            std::vector<Node>\
    \ batch;\n            for (auto& value : values) {\n                value = int(rng()\
    \ % 101) - 50;\n                batch.push_back(AM::make(value));\n          \
    \  }\n            a.insert(pos, std::move(batch));\n            expected.insert(expected.begin()\
    \ + pos, values.begin(), values.end());\n        } else if (op == 6) {\n     \
    \       int l = int(rng() % (expected.size() + 1));\n            int r = int(rng()\
    \ % (expected.size() + 1));\n            if (l > r) std::swap(l, r);\n       \
    \     a.erase(l, r);\n            expected.erase(expected.begin() + l, expected.begin()\
    \ + r);\n        } else if (op == 4) {\n            int l = int(rng() % (expected.size()\
    \ + 1));\n            int m = int(rng() % (expected.size() + 1));\n          \
    \  int r = int(rng() % (expected.size() + 1));\n            if (l > m) std::swap(l,\
    \ m);\n            if (m > r) std::swap(m, r);\n            if (l > m) std::swap(l,\
    \ m);\n            a.rotate(l, m, r);\n            std::rotate(expected.begin()\
    \ + l, expected.begin() + m, expected.begin() + r);\n        } else {\n      \
    \      int pos = int(rng() % expected.size());\n            long long value =\
    \ int(rng() % 101) - 50;\n            a.set(pos, AM::make(value));\n         \
    \   expected[pos] = value;\n        }\n        assert_all_ranges(a, expected);\n\
    \    }\n\n    long long x, y;\n    fast_input >> x >> y;\n    fast_output << x\
    \ + y << '\\n';\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/aplusb\"\n\n#include \"\
    ../../../ds/dynamic_array/dynamic_lazy_monoid_array.hpp\"\n\n#include <algorithm>\n\
    #include <cassert>\n#include \"../../../utilities/fast_io.hpp\"\n#include <numeric>\n\
    #include <random>\n#include <string>\n#include <utility>\n#include <vector>\n\n\
    #include \"../../../acted_monoid/range_ap_add_range_sum.hpp\"\n\nusing AM = m1une::acted_monoid::RangeApAddRangeSum<long\
    \ long>;\nusing Node = AM::value_type;\nusing Array = m1une::ds::DynamicLazyMonoidArray<AM>;\n\
    \nstd::vector<long long> sums(std::vector<Node> a) {\n    std::vector<long long>\
    \ res;\n    res.reserve(a.size());\n    for (Node x : a) res.push_back(x.sum);\n\
    \    return res;\n}\n\nlong long sum_range(const std::vector<long long>& a, int\
    \ l, int r) {\n    return std::accumulate(a.begin() + l, a.begin() + r, 0LL);\n\
    }\n\nvoid assert_all_ranges(Array& a, const std::vector<long long>& expected)\
    \ {\n    assert(sums(a.to_vector()) == expected);\n    assert(a.all_prod().sum\
    \ == sum_range(expected, 0, int(expected.size())));\n    for (int l = 0; l <=\
    \ int(expected.size()); l++) {\n        for (int r = l; r <= int(expected.size());\
    \ r++) {\n            assert(a.prod(l, r).sum == sum_range(expected, l, r));\n\
    \        }\n    }\n}\n\n// A non-commutative value operation checks the order\
    \ of entire blocks.\nstruct ConcatShift {\n    using value_type = std::string;\n\
    \    using operator_type = int;\n    static value_type id() { return {}; }\n \
    \   static value_type op(const value_type& a, const value_type& b) { return a\
    \ + b; }\n    static int op_id() { return 0; }\n    static int op_comp(int f,\
    \ int g) { return (f + g) % 26; }\n    static value_type mapping(int f, value_type\
    \ x) {\n        for (char& c : x) c = char('a' + (c - 'a' + f) % 26);\n      \
    \  return x;\n    }\n};\n\nvoid test_block_boundaries() {\n    std::string expected;\n\
    \    std::vector<std::string> items;\n    for (int i = 0; i < 129; ++i) {\n  \
    \      expected += char('a' + i % 26);\n        items.emplace_back(1, expected.back());\n\
    \    }\n    m1une::ds::DynamicLazyMonoidArray<ConcatShift> a(items);\n    a.apply(4,\
    \ 120, 3);\n    expected.replace(4, 116, ConcatShift::mapping(3, expected.substr(4,\
    \ 116)));\n    a.reverse(7, 126);\n    std::reverse(expected.begin() + 7, expected.begin()\
    \ + 126);\n    assert(a.all_prod() == expected);\n    a.append(a);\n    expected\
    \ += expected;\n    a.erase(13, 231);\n    expected.erase(13, 218);\n    auto\
    \ suffix = a.split_off(17);\n    a.insert(8, suffix);\n    expected = expected.substr(0,\
    \ 8) + expected.substr(17) + expected.substr(8, 9);\n    assert(a.all_prod() ==\
    \ expected);\n    for (int l = 0; l <= a.size(); ++l) {\n        for (int r =\
    \ l; r <= a.size(); ++r) {\n            assert(a.prod(l, r) == expected.substr(l,\
    \ r - l));\n        }\n    }\n}\n\nvoid test_large_range_actions() {\n    std::mt19937\
    \ rng(93);\n    std::vector<long long> v(257);\n    std::iota(v.begin(), v.end(),\
    \ 0LL);\n    Array a(v);\n    for (int step = 0; step < 1200; ++step) {\n    \
    \    int l = int(rng() % (v.size() + 1)), r = int(rng() % (v.size() + 1));\n \
    \       if (l > r) std::swap(l, r);\n        if (step % 5 == 0) {\n          \
    \  a.erase(l, r);\n            v.erase(v.begin() + l, v.begin() + r);\n      \
    \      int pos = int(rng() % (v.size() + 1));\n            a.insert(pos, std::vector<Node>(r\
    \ - l, AM::make(step)));\n            v.insert(v.begin() + pos, r - l, step);\n\
    \        } else if (step % 5 == 1) {\n            a.reverse(l, r);\n         \
    \   std::reverse(v.begin() + l, v.begin() + r);\n        } else if (step % 5 ==\
    \ 2) {\n            auto suffix = a.split_off(l);\n            a.append(suffix);\n\
    \        } else {\n            a.apply(l, r, {2, -3});\n            for (int i\
    \ = l; i < r; ++i) v[i] += 2 * (i - l) - 3;\n        }\n        assert(a.size()\
    \ == int(v.size()));\n        assert(a.all_prod().sum == sum_range(v, 0, a.size()));\n\
    \        assert(a.prod(l, r).sum == sum_range(v, l, r));\n        if (step % 17\
    \ == 0) assert(sums(a.to_vector()) == v);\n    }\n}\n\nint main() {\n    test_block_boundaries();\n\
    \    test_large_range_actions();\n    m1une::utilities::FastInput fast_input;\n\
    \    m1une::utilities::FastOutput fast_output;\n\n    {\n        Array a(std::vector<long\
    \ long>{0, 0, 0, 0});\n        a.apply(1, 4, {2, 3});\n        a.insert(2, AM::make(100));\n\
    \        assert_all_ranges(a, {0, 3, 100, 5, 7});\n\n        a.apply(1, 5, {10,\
    \ 0});\n        assert_all_ranges(a, {0, 3, 110, 25, 37});\n    }\n    {\n   \
    \     Array a(std::vector<long long>{0, 0, 0, 0, 0});\n        a.apply(0, 5, {1,\
    \ 0});\n        a.insert(2, AM::make(100));\n        assert_all_ranges(a, {0,\
    \ 1, 100, 2, 3, 4});\n    }\n    {\n        Array a(std::vector<long long>{0,\
    \ 0, 0, 0});\n        a.apply(0, 4, {1, 0});\n        a.reverse();\n        a.insert(1,\
    \ AM::make(9));\n        a.apply(1, 4, {2, 1});\n        assert_all_ranges(a,\
    \ {3, 10, 5, 6, 0});\n    }\n    {\n        Array a(std::vector<long long>{1,\
    \ 2, 3});\n        a.erase(1);\n        Array copied = a;\n        a.insert(1,\
    \ AM::make(9));\n        copied.insert(1, AM::make(8));\n        assert_all_ranges(a,\
    \ {1, 9, 3});\n        assert_all_ranges(copied, {1, 8, 3});\n\n        copied.erase(1);\n\
    \        Array moved = std::move(copied);\n        moved.insert(1, AM::make(7));\n\
    \        assert(copied.empty());\n        assert_all_ranges(moved, {1, 7, 3});\n\
    \    }\n\n    {\n        Array a(std::vector<long long>{1, 2, 3});\n        a.erase(1);\n\
    \        const std::vector<Node> batch = {AM::make(7), AM::make(8)};\n       \
    \ a.insert(1, batch);\n        assert_all_ranges(a, {1, 7, 8, 3});\n        a.apply(0,\
    \ 4, {2, 3});\n        a.reverse();\n        a.erase(1, 3);\n        a.append(std::vector<Node>{AM::make(4),\
    \ AM::make(5)});\n        assert_all_ranges(a, {12, 4, 4, 5});\n        auto suffix\
    \ = a.split_off(2);\n        a.append(a);\n        assert_all_ranges(a, {12, 4,\
    \ 12, 4});\n        assert_all_ranges(suffix, {4, 5});\n    }\n\n    std::mt19937\
    \ rng(3);\n    Array a;\n    std::vector<long long> expected;\n    for (int step\
    \ = 0; step < 500; step++) {\n        int op = int(rng() % 8);\n        if (op\
    \ == 0 || expected.empty()) {\n            int pos = int(rng() % (expected.size()\
    \ + 1));\n            long long value = int(rng() % 101) - 50;\n            a.insert(pos,\
    \ AM::make(value));\n            expected.insert(expected.begin() + pos, value);\n\
    \        } else if (op == 1) {\n            int pos = int(rng() % expected.size());\n\
    \            a.erase(pos);\n            expected.erase(expected.begin() + pos);\n\
    \        } else if (op == 2) {\n            int l = int(rng() % (expected.size()\
    \ + 1));\n            int r = int(rng() % (expected.size() + 1));\n          \
    \  if (l > r) std::swap(l, r);\n            long long coef = int(rng() % 11) -\
    \ 5;\n            long long add = int(rng() % 21) - 10;\n            a.apply(l,\
    \ r, {coef, add});\n            for (int i = l; i < r; i++) expected[i] += coef\
    \ * (i - l) + add;\n        } else if (op == 3) {\n            int l = int(rng()\
    \ % (expected.size() + 1));\n            int r = int(rng() % (expected.size()\
    \ + 1));\n            if (l > r) std::swap(l, r);\n            a.reverse(l, r);\n\
    \            std::reverse(expected.begin() + l, expected.begin() + r);\n     \
    \   } else if (op == 5) {\n            int pos = int(rng() % (expected.size()\
    \ + 1));\n            std::vector<long long> values(rng() % 5);\n            std::vector<Node>\
    \ batch;\n            for (auto& value : values) {\n                value = int(rng()\
    \ % 101) - 50;\n                batch.push_back(AM::make(value));\n          \
    \  }\n            a.insert(pos, std::move(batch));\n            expected.insert(expected.begin()\
    \ + pos, values.begin(), values.end());\n        } else if (op == 6) {\n     \
    \       int l = int(rng() % (expected.size() + 1));\n            int r = int(rng()\
    \ % (expected.size() + 1));\n            if (l > r) std::swap(l, r);\n       \
    \     a.erase(l, r);\n            expected.erase(expected.begin() + l, expected.begin()\
    \ + r);\n        } else if (op == 4) {\n            int l = int(rng() % (expected.size()\
    \ + 1));\n            int m = int(rng() % (expected.size() + 1));\n          \
    \  int r = int(rng() % (expected.size() + 1));\n            if (l > m) std::swap(l,\
    \ m);\n            if (m > r) std::swap(m, r);\n            if (l > m) std::swap(l,\
    \ m);\n            a.rotate(l, m, r);\n            std::rotate(expected.begin()\
    \ + l, expected.begin() + m, expected.begin() + r);\n        } else {\n      \
    \      int pos = int(rng() % expected.size());\n            long long value =\
    \ int(rng() % 101) - 50;\n            a.set(pos, AM::make(value));\n         \
    \   expected[pos] = value;\n        }\n        assert_all_ranges(a, expected);\n\
    \    }\n\n    long long x, y;\n    fast_input >> x >> y;\n    fast_output << x\
    \ + y << '\\n';\n}\n"
  dependsOn:
  - ds/dynamic_array/dynamic_lazy_monoid_array.hpp
  - acted_monoid/concept.hpp
  - ds/detail/dynamic_array_common.hpp
  - utilities/fast_io.hpp
  - acted_monoid/range_ap_add_range_sum.hpp
  isVerificationFile: true
  path: verify/ds/dynamic_array/dynamic_lazy_monoid_array_range_ap.test.cpp
  requiredBy: []
  timestamp: '2026-12-20 19:03:22+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/ds/dynamic_array/dynamic_lazy_monoid_array_range_ap.test.cpp
layout: document
redirect_from:
- /verify/verify/ds/dynamic_array/dynamic_lazy_monoid_array_range_ap.test.cpp
- /verify/verify/ds/dynamic_array/dynamic_lazy_monoid_array_range_ap.test.cpp.html
title: verify/ds/dynamic_array/dynamic_lazy_monoid_array_range_ap.test.cpp
---
