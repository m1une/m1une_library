---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: ds/detail/dynamic_array_common.hpp
    title: ds/detail/dynamic_array_common.hpp
  - icon: ':heavy_check_mark:'
    path: ds/detail/rollback_array_history.hpp
    title: ds/detail/rollback_array_history.hpp
  - icon: ':heavy_check_mark:'
    path: ds/dynamic_array/dynamic_monoid_array.hpp
    title: Dynamic Monoid Array
  - icon: ':heavy_check_mark:'
    path: monoid/concept.hpp
    title: Monoid Concept
  _extendedRequiredBy: []
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/ds/rollback_counterparts.test.cpp
    title: verify/ds/rollback_counterparts.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 1 \"ds/dynamic_array/rollback_dynamic_monoid_array.hpp\"\n\n\
    \n\n#include <cassert>\n#include <concepts>\n#include <initializer_list>\n#include\
    \ <utility>\n#include <vector>\n\n#line 1 \"ds/detail/rollback_array_history.hpp\"\
    \n\n\n\n#include <cstddef>\n#line 7 \"ds/detail/rollback_array_history.hpp\"\n\
    \nnamespace m1une {\nnamespace ds {\nnamespace detail {\n\n// Structural edits\
    \ only need positions. Store values separately so an\n// insertion, reversal or\
    \ rotation never reserves space for a T or a vector.\ntemplate <class T>\nclass\
    \ RollbackArrayHistory {\n    enum class Kind { insert, erase, erase_range, set,\
    \ reverse, rotate };\n    struct Entry {\n        Kind kind;\n        int first,\
    \ second, third;\n    };\n\n    std::vector<Entry> entries;\n    std::vector<T>\
    \ values;\n    std::vector<std::vector<T>> ranges;\n\n   public:\n    std::size_t\
    \ size() const { return entries.size(); }\n\n    void clear() {\n        entries.clear();\n\
    \        values.clear();\n        ranges.clear();\n    }\n\n    void insert(int\
    \ pos, int count) {\n        if (count) entries.push_back(Entry{Kind::insert,\
    \ pos, count, 0});\n    }\n\n    void erase(int pos, T value) {\n        values.push_back(std::move(value));\n\
    \        entries.push_back(Entry{Kind::erase, pos, 0, 0});\n    }\n\n    void\
    \ erase_range(int pos, std::vector<T> removed) {\n        if (removed.empty())\
    \ return;\n        ranges.push_back(std::move(removed));\n        entries.push_back(Entry{Kind::erase_range,\
    \ pos, 0, 0});\n    }\n\n    void set(int pos, T value) {\n        values.push_back(std::move(value));\n\
    \        entries.push_back(Entry{Kind::set, pos, 0, 0});\n    }\n\n    void reverse(int\
    \ left, int right) {\n        if (right - left > 1) entries.push_back(Entry{Kind::reverse,\
    \ left, right, 0});\n    }\n\n    void rotate(int left, int middle, int right)\
    \ {\n        if (left == middle || middle == right) return;\n        entries.push_back(Entry{Kind::rotate,\
    \ left, left + (right - middle), right});\n    }\n\n    template <class Array>\n\
    \    void restore(Array& data, std::size_t target) {\n        while (entries.size()\
    \ > target) {\n            auto [kind, a, b, c] = entries.back();\n          \
    \  entries.pop_back();\n            switch (kind) {\n                case Kind::insert:\n\
    \                    data.erase(a, a + b);\n                    break;\n     \
    \           case Kind::erase:\n                    data.insert(a, std::move(values.back()));\n\
    \                    values.pop_back();\n                    break;\n        \
    \        case Kind::erase_range:\n                    data.insert(a, std::move(ranges.back()));\n\
    \                    ranges.pop_back();\n                    break;\n        \
    \        case Kind::set:\n                    data.set(a, std::move(values.back()));\n\
    \                    values.pop_back();\n                    break;\n        \
    \        case Kind::reverse:\n                    data.reverse(a, b);\n      \
    \              break;\n                case Kind::rotate:\n                  \
    \  data.rotate(a, b, c);\n                    break;\n            }\n        }\n\
    \    }\n};\n\n}  // namespace detail\n}  // namespace ds\n}  // namespace m1une\n\
    \n\n#line 1 \"ds/dynamic_array/dynamic_monoid_array.hpp\"\n\n\n\n#line 5 \"ds/dynamic_array/dynamic_monoid_array.hpp\"\
    \n#include <chrono>\n#line 7 \"ds/dynamic_array/dynamic_monoid_array.hpp\"\n#include\
    \ <cstdint>\n#line 11 \"ds/dynamic_array/dynamic_monoid_array.hpp\"\n\n#line 1\
    \ \"monoid/concept.hpp\"\n\n\n\n#line 5 \"monoid/concept.hpp\"\n\nnamespace m1une\
    \ {\nnamespace monoid {\n\n// Concept to check if a type satisfies the requirements\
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
    \ namespace m1une\n\n\n#line 13 \"ds/dynamic_array/dynamic_monoid_array.hpp\"\n\
    \n#line 1 \"ds/detail/dynamic_array_common.hpp\"\n\n\n\n#line 7 \"ds/detail/dynamic_array_common.hpp\"\
    \n#include <limits>\n#include <type_traits>\n#line 11 \"ds/detail/dynamic_array_common.hpp\"\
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
    }  // namespace ds\n}  // namespace m1une\n\n\n#line 15 \"ds/dynamic_array/dynamic_monoid_array.hpp\"\
    \n\nnamespace m1une {\nnamespace ds {\n\ntemplate <m1une::monoid::IsMonoid Monoid>\n\
    struct DynamicMonoidArray {\n    using T = typename Monoid::value_type;\n\n  \
    \ private:\n    static constexpr bool value_commutative = detail::array_commutative<Monoid>;\n\
    \    using ReverseProduct = detail::ArrayReverseProduct<Monoid>;\n\n    struct\
    \ Node {\n        T val;\n        T prod;\n        [[no_unique_address]] ReverseProduct\
    \ rprod;\n        int count;\n        int l, r;\n        bool rev;\n\n       \
    \ Node()\n            : val(Monoid::id()),\n              prod(Monoid::id()),\n\
    \              rprod(detail::array_reverse_product<Monoid>(prod)),\n         \
    \     count(0),\n              l(0),\n              r(0),\n              rev(false)\
    \ {}\n\n        explicit Node(T value)\n            : val(std::move(value)), prod(val),\
    \ rprod(detail::array_reverse_product<Monoid>(val)),\n              count(1),\
    \ l(0), r(0), rev(false) {}\n    };\n\n    detail::DynamicArrayPool<Node> pool;\n\
    \    int root;\n    std::uint32_t rng_state;\n\n    template <typename U>\n  \
    \  static T make_value(const U& value) {\n        if constexpr (requires(U x)\
    \ { Monoid::make(x); }) {\n            return Monoid::make(value);\n        }\
    \ else {\n            return static_cast<T>(value);\n        }\n    }\n\n    int\
    \ node_count(int t) const { return pool[t].count; }\n\n    int new_node(T value)\
    \ {\n        return pool.add(Node(std::move(value)));\n    }\n\n    void update(int\
    \ t) {\n        if (!t) return;\n        int l = pool[t].l;\n        int r = pool[t].r;\n\
    \        pool[t].count = 1 + pool[l].count + pool[r].count;\n        pool[t].prod\
    \ = Monoid::op(Monoid::op(pool[l].prod, pool[t].val), pool[r].prod);\n       \
    \ if constexpr (!value_commutative) {\n            pool[t].rprod = Monoid::op(Monoid::op(pool[r].rprod,\
    \ pool[t].val), pool[l].rprod);\n        }\n    }\n\n    void apply_reverse(int\
    \ t) {\n        if (!t) return;\n        pool[t].rev = !pool[t].rev;\n       \
    \ if constexpr (!value_commutative) std::swap(pool[t].prod, pool[t].rprod);\n\
    \    }\n\n    void push(int t) {\n        if (!t || !pool[t].rev) return;\n  \
    \      std::swap(pool[t].l, pool[t].r);\n        apply_reverse(pool[t].l);\n \
    \       apply_reverse(pool[t].r);\n        pool[t].rev = false;\n    }\n\n   \
    \ void split(int t, int pos, int& l, int& r) {\n        if (!t) {\n          \
    \  l = r = 0;\n            return;\n        }\n        if (pos == 0) {\n     \
    \       l = 0;\n            r = t;\n            return;\n        }\n        if\
    \ (pos == pool[t].count) {\n            l = t;\n            r = 0;\n         \
    \   return;\n        }\n        push(t);\n        int left_count = pool[pool[t].l].count;\n\
    \        if (pos == left_count) {\n            l = pool[t].l;\n            pool[t].l\
    \ = 0;\n            update(t);\n            r = t;\n            return;\n    \
    \    }\n        if (pos == left_count + 1) {\n            r = pool[t].r;\n   \
    \         pool[t].r = 0;\n            update(t);\n            l = t;\n       \
    \     return;\n        }\n        if (pos <= left_count) {\n            split(pool[t].l,\
    \ pos, l, pool[t].l);\n            r = t;\n        } else {\n            split(pool[t].r,\
    \ pos - left_count - 1, pool[t].r, r);\n            l = t;\n        }\n      \
    \  update(t);\n    }\n\n    int merge(int l, int r) {\n        if (!l || !r) return\
    \ l ? l : r;\n        int left = node_count(l);\n        if (detail::array_random_rank(rng_state,\
    \ left + node_count(r)) < left) {\n            push(l);\n            if (pool[l].r)\
    \ {\n                pool[l].r = merge(pool[l].r, r);\n            } else {\n\
    \                pool[l].r = r;\n            }\n            update(l);\n     \
    \       return l;\n        } else {\n            push(r);\n            if (pool[r].l)\
    \ {\n                pool[r].l = merge(l, pool[r].l);\n            } else {\n\
    \                pool[r].l = l;\n            }\n            update(r);\n     \
    \       return r;\n        }\n    }\n\n    int insert_node(int t, int pos, int\
    \ node) {\n        if (!t) return node;\n        if (detail::array_random_rank(rng_state,\
    \ node_count(t) + 1) == 0) {\n            split(t, pos, pool[node].l, pool[node].r);\n\
    \            update(node);\n            return node;\n        }\n        push(t);\n\
    \        int left_count = pool[pool[t].l].count;\n        if (pos <= left_count)\
    \ {\n            pool[t].l = insert_node(pool[t].l, pos, node);\n        } else\
    \ {\n            pool[t].r = insert_node(pool[t].r, pos - left_count - 1, node);\n\
    \        }\n        update(t);\n        return t;\n    }\n\n    int erase_node(int\
    \ t, int pos) {\n        push(t);\n        int left_count = pool[pool[t].l].count;\n\
    \        if (pos < left_count) {\n            pool[t].l = erase_node(pool[t].l,\
    \ pos);\n            update(t);\n            return t;\n        }\n        if\
    \ (pos == left_count) {\n            int result = merge(pool[t].l, pool[t].r);\n\
    \            pool[t].l = pool[t].r = 0;\n            pool.recycle(t);\n      \
    \      return result;\n        }\n        pool[t].r = erase_node(pool[t].r, pos\
    \ - left_count - 1);\n        update(t);\n        return t;\n    }\n\n    void\
    \ set_node(int t, int pos, T value) {\n        push(t);\n        int left_count\
    \ = pool[pool[t].l].count;\n        if (pos < left_count) {\n            set_node(pool[t].l,\
    \ pos, std::move(value));\n        } else if (pos == left_count) {\n         \
    \   pool[t].val = std::move(value);\n        } else {\n            set_node(pool[t].r,\
    \ pos - left_count - 1, std::move(value));\n        }\n        update(t);\n  \
    \  }\n\n    int find_node(int t, int pos) {\n        while (t) {\n           \
    \ push(t);\n            int left_count = pool[pool[t].l].count;\n            if\
    \ (pos < left_count) {\n                t = pool[t].l;\n            } else if\
    \ (pos == left_count) {\n                return t;\n            } else {\n   \
    \             pos -= left_count + 1;\n                t = pool[t].r;\n       \
    \     }\n        }\n        return 0;\n    }\n\n    int find_node(int t, int pos,\
    \ bool reversed) const {\n        while (t) {\n            bool cur_reversed =\
    \ reversed ^ pool[t].rev;\n            int l = cur_reversed ? pool[t].r : pool[t].l;\n\
    \            int r = cur_reversed ? pool[t].l : pool[t].r;\n            int left_count\
    \ = pool[l].count;\n            if (pos < left_count) {\n                t = l;\n\
    \                reversed = cur_reversed;\n            } else if (pos == left_count)\
    \ {\n                return t;\n            } else {\n                pos -= left_count\
    \ + 1;\n                t = r;\n                reversed = cur_reversed;\n   \
    \         }\n        }\n        return 0;\n    }\n\n    T prod_dfs(int t, int\
    \ l, int r, bool reversed = false) const {\n        const Node& node = pool[t];\n\
    \        if (l == 0 && r == node.count) {\n            if constexpr (!value_commutative)\
    \ {\n                if (reversed) return node.rprod;\n            }\n       \
    \     return node.prod;\n        }\n        reversed ^= node.rev;\n        int\
    \ left = reversed ? node.r : node.l;\n        int right = reversed ? node.l :\
    \ node.r;\n        int mid = pool[left].count;\n        if (r <= mid) return prod_dfs(left,\
    \ l, r, reversed);\n        if (l > mid) return prod_dfs(right, l - mid - 1, r\
    \ - mid - 1, reversed);\n        T res = node.val;\n        if (l < mid) res =\
    \ Monoid::op(prod_dfs(left, l, mid, reversed), res);\n        if (r > mid + 1)\
    \ res = Monoid::op(res, prod_dfs(right, 0, r - mid - 1, reversed));\n        return\
    \ res;\n    }\n\n    void dump_dfs(int t, std::vector<T>& res, bool reversed =\
    \ false) const {\n        if (!t) return;\n        bool cur_reversed = reversed\
    \ ^ pool[t].rev;\n        int l = cur_reversed ? pool[t].r : pool[t].l;\n    \
    \    int r = cur_reversed ? pool[t].l : pool[t].r;\n        dump_dfs(l, res, cur_reversed);\n\
    \        res.push_back(pool[t].val);\n        dump_dfs(r, res, cur_reversed);\n\
    \    }\n\n    void dump_range_dfs(int t, int ql, int qr, int offset, std::vector<T>&\
    \ res, bool reversed = false) const {\n        if (!t || qr <= offset || offset\
    \ + pool[t].count <= ql) return;\n        bool cur_reversed = reversed ^ pool[t].rev;\n\
    \        int l = cur_reversed ? pool[t].r : pool[t].l;\n        int r = cur_reversed\
    \ ? pool[t].l : pool[t].r;\n        int left_count = pool[l].count;\n        int\
    \ node_pos = offset + left_count;\n        dump_range_dfs(l, ql, qr, offset, res,\
    \ cur_reversed);\n        if (ql <= node_pos && node_pos < qr) {\n           \
    \ res.push_back(pool[t].val);\n        }\n        dump_range_dfs(r, ql, qr, node_pos\
    \ + 1, res, cur_reversed);\n    }\n\n    int clone_subtree_from(const DynamicMonoidArray&\
    \ other, int t) {\n        if (!t) return 0;\n        int res = pool.add(other.pool[t]);\n\
    \        pool[res].l = clone_subtree_from(other, other.pool[t].l);\n        pool[res].r\
    \ = clone_subtree_from(other, other.pool[t].r);\n        return res;\n    }\n\n\
    \    // Build directly from returned ids, including reused noncontiguous slots.\n\
    \    template <class Get>\n    int build(int first, int last, const Get& get)\
    \ {\n        if (first == last) return 0;\n        int mid = first + (last - first)\
    \ / 2;\n        int l = build(first, mid, get);\n        int t = new_node(get(mid));\n\
    \        int r = build(mid + 1, last, get);\n        pool[t].l = l;\n        pool[t].r\
    \ = r;\n        update(t);\n        return t;\n    }\n\n    void reset_to_empty()\
    \ {\n        pool.clear();\n        root = 0;\n    }\n\n   public:\n    DynamicMonoidArray()\n\
    \        : root(0), rng_state(std::uint32_t(std::chrono::steady_clock::now().time_since_epoch().count()))\
    \ {\n        if (rng_state == 0) rng_state = 1;\n    }\n\n    DynamicMonoidArray(const\
    \ DynamicMonoidArray& other)\n        : pool(other.pool), root(other.root), rng_state(other.rng_state)\
    \ {}\n\n    DynamicMonoidArray(DynamicMonoidArray&& other) noexcept\n        :\
    \ pool(std::move(other.pool)), root(other.root), rng_state(other.rng_state) {\n\
    \        other.reset_to_empty();\n    }\n\n    DynamicMonoidArray& operator=(const\
    \ DynamicMonoidArray& other) {\n        if (this != &other) {\n            pool\
    \ = other.pool;\n            root = other.root;\n            rng_state = other.rng_state;\n\
    \        }\n        return *this;\n    }\n\n    DynamicMonoidArray& operator=(DynamicMonoidArray&&\
    \ other) noexcept {\n        if (this != &other) {\n            pool = std::move(other.pool);\n\
    \            root = other.root;\n            rng_state = other.rng_state;\n  \
    \          other.reset_to_empty();\n        }\n        return *this;\n    }\n\n\
    \    explicit DynamicMonoidArray(int n) : DynamicMonoidArray(n, Monoid::id())\
    \ {}\n\n    DynamicMonoidArray(int n, const T& value) : DynamicMonoidArray() {\n\
    \        assert(0 <= n);\n        pool.reserve(n + 1);\n        root = build(0,\
    \ n, [&](int) { return value; });\n    }\n\n    explicit DynamicMonoidArray(const\
    \ std::vector<T>& v) : DynamicMonoidArray() {\n        pool.reserve(v.size() +\
    \ 1);\n        root = build(0, int(v.size()), [&](int i) { return v[i]; });\n\
    \    }\n\n    explicit DynamicMonoidArray(std::vector<T>&& v) : DynamicMonoidArray()\
    \ {\n        pool.reserve(v.size() + 1);\n        root = build(0, int(v.size()),\
    \ [&](int i) { return std::move(v[i]); });\n    }\n\n    template <typename U>\n\
    \        requires(!std::same_as<U, T>) && (requires(U x) { Monoid::make(x); }\
    \ || std::convertible_to<U, T>)\n    explicit DynamicMonoidArray(const std::vector<U>&\
    \ v) : DynamicMonoidArray() {\n        pool.reserve(v.size() + 1);\n        root\
    \ = build(0, int(v.size()), [&](int i) { return make_value(v[i]); });\n    }\n\
    \n    DynamicMonoidArray(std::initializer_list<T> init) : DynamicMonoidArray()\
    \ {\n        pool.reserve(init.size() + 1);\n        root = build(0, int(init.size()),\
    \ [&](int i) { return init.begin()[i]; });\n    }\n\n    int size() const {\n\
    \        return pool[root].count;\n    }\n\n    bool empty() const {\n       \
    \ return size() == 0;\n    }\n\n    void clear() {\n        reset_to_empty();\n\
    \    }\n\n    void insert(int pos, T value) {\n        assert(0 <= pos && pos\
    \ <= size());\n        root = insert_node(root, pos, new_node(std::move(value)));\n\
    \    }\n\n    void insert(int pos, const std::vector<T>& v) {\n        assert(0\
    \ <= pos && pos <= size());\n        int mid = build(0, int(v.size()), [&](int\
    \ i) { return v[i]; });\n        int l, r;\n        split(root, pos, l, r);\n\
    \        root = merge(merge(l, mid), r);\n    }\n\n    void insert(int pos, std::vector<T>&&\
    \ v) {\n        assert(0 <= pos && pos <= size());\n        int mid = build(0,\
    \ int(v.size()), [&](int i) { return std::move(v[i]); });\n        int l, r;\n\
    \        split(root, pos, l, r);\n        root = merge(merge(l, mid), r);\n  \
    \  }\n\n    void insert(int pos, std::initializer_list<T> init) {\n        insert(pos,\
    \ std::vector<T>(init));\n    }\n\n    void insert(int pos, const DynamicMonoidArray&\
    \ other) {\n        assert(0 <= pos && pos <= size());\n        if (other.empty())\
    \ return;\n        int mid = clone_subtree_from(other, other.root);\n        int\
    \ l, r;\n        split(root, pos, l, r);\n        root = merge(merge(l, mid),\
    \ r);\n    }\n\n    void push_back(T value) {\n        insert(size(), std::move(value));\n\
    \    }\n\n    void push_front(T value) {\n        insert(0, std::move(value));\n\
    \    }\n\n    void append(const std::vector<T>& v) {\n        insert(size(), v);\n\
    \    }\n\n    void append(std::vector<T>&& v) {\n        insert(size(), std::move(v));\n\
    \    }\n\n    void append(const DynamicMonoidArray& other) {\n        insert(size(),\
    \ other);\n    }\n\n    void erase(int pos) {\n        assert(0 <= pos && pos\
    \ < size());\n        root = erase_node(root, pos);\n    }\n\n    void erase(int\
    \ l, int r) {\n        assert(0 <= l && l <= r && r <= size());\n        if (l\
    \ == r) return;\n        int a, b, c;\n        split(root, l, a, b);\n       \
    \ split(b, r - l, b, c);\n        pool.recycle(b);\n        root = merge(a, c);\n\
    \    }\n\n    void pop_back() {\n        assert(!empty());\n        erase(size()\
    \ - 1);\n    }\n\n    void pop_front() {\n        assert(!empty());\n        erase(0);\n\
    \    }\n\n    T get(int pos) const {\n        assert(0 <= pos && pos < size());\n\
    \        return pool[find_node(root, pos, false)].val;\n    }\n\n    T operator[](int\
    \ pos) const {\n        return get(pos);\n    }\n\n    T front() const {\n   \
    \     assert(!empty());\n        return get(0);\n    }\n\n    T back() const {\n\
    \        assert(!empty());\n        return get(size() - 1);\n    }\n\n    void\
    \ set(int pos, T value) {\n        assert(0 <= pos && pos < size());\n       \
    \ set_node(root, pos, std::move(value));\n    }\n\n    void reverse(int l, int\
    \ r) {\n        assert(0 <= l && l <= r && r <= size());\n        if (l == r)\
    \ return;\n        int a, b, c;\n        split(root, l, a, b);\n        split(b,\
    \ r - l, b, c);\n        apply_reverse(b);\n        root = merge(merge(a, b),\
    \ c);\n    }\n\n    void reverse() {\n        apply_reverse(root);\n    }\n\n\
    \    void rotate(int l, int m, int r) {\n        assert(0 <= l && l <= m && m\
    \ <= r && r <= size());\n        if (l == m || m == r) return;\n        int a,\
    \ b, c, d;\n        split(root, l, a, b);\n        split(b, m - l, b, c);\n  \
    \      split(c, r - m, c, d);\n        root = merge(merge(a, c), merge(b, d));\n\
    \    }\n\n    T prod(int l, int r) const {\n        assert(0 <= l && l <= r &&\
    \ r <= size());\n        if (l == r) return Monoid::id();\n        return prod_dfs(root,\
    \ l, r);\n    }\n\n    T all_prod() const {\n        return pool[root].prod;\n\
    \    }\n\n    std::vector<T> to_vector() const {\n        std::vector<T> res;\n\
    \        res.reserve(size());\n        dump_dfs(root, res);\n        return res;\n\
    \    }\n\n    std::vector<T> to_vector(int l, int r) const {\n        assert(0\
    \ <= l && l <= r && r <= size());\n        std::vector<T> res;\n        res.reserve(r\
    \ - l);\n        dump_range_dfs(root, l, r, 0, res);\n        return res;\n  \
    \  }\n\n    DynamicMonoidArray split_off(int pos) {\n        assert(0 <= pos &&\
    \ pos <= size());\n        int l, r;\n        split(root, pos, l, r);\n      \
    \  root = l;\n\n        DynamicMonoidArray res;\n        res.pool.reserve(pool[r].count\
    \ + 1);\n        res.root = res.clone_subtree_from(*this, r);\n        pool.recycle(r);\n\
    \        return res;\n    }\n};\n\n}  // namespace ds\n}  // namespace m1une\n\
    \n\n#line 12 \"ds/dynamic_array/rollback_dynamic_monoid_array.hpp\"\n\nnamespace\
    \ m1une {\nnamespace ds {\n\ntemplate <class Monoid>\nstruct RollbackDynamicMonoidArray\
    \ {\n    using T = typename Monoid::value_type;\n\n   private:\n    DynamicMonoidArray<Monoid>\
    \ _data;\n    detail::RollbackArrayHistory<T> _history;\n    std::vector<std::size_t>\
    \ _checkpoints;\n\n    void record_insert(int pos, int count) {\n        if (!_checkpoints.empty())\
    \ {\n            _history.insert(pos, count);\n        }\n    }\n\n   public:\n\
    \    RollbackDynamicMonoidArray() = default;\n    explicit RollbackDynamicMonoidArray(int\
    \ n) : _data(n) {}\n    RollbackDynamicMonoidArray(int n, const T& value) : _data(n,\
    \ value) {}\n    explicit RollbackDynamicMonoidArray(const std::vector<T>& values)\
    \ : _data(values) {}\n    explicit RollbackDynamicMonoidArray(std::vector<T>&&\
    \ values) : _data(std::move(values)) {}\n\n    template <class U>\n        requires(!std::same_as<U,\
    \ T>)\n    explicit RollbackDynamicMonoidArray(const std::vector<U>& values) :\
    \ _data(values) {}\n\n    RollbackDynamicMonoidArray(std::initializer_list<T>\
    \ init) : _data(init) {}\n\n    int size() const { return _data.size(); }\n  \
    \  bool empty() const { return _data.empty(); }\n    std::size_t node_count()\
    \ const { return std::size_t(size()); }\n\n    void clear() {\n        if (!_checkpoints.empty())\
    \ _history.erase_range(0, _data.to_vector());\n        _data.clear();\n    }\n\
    \n    void insert(int pos, T value) {\n        _data.insert(pos, std::move(value));\n\
    \        record_insert(pos, 1);\n    }\n\n    void insert(int pos, const std::vector<T>&\
    \ values) {\n        _data.insert(pos, values);\n        record_insert(pos, int(values.size()));\n\
    \    }\n\n    void insert(int pos, std::vector<T>&& values) {\n        int count\
    \ = int(values.size());\n        _data.insert(pos, std::move(values));\n     \
    \   record_insert(pos, count);\n    }\n\n    void insert(int pos, std::initializer_list<T>\
    \ values) {\n        insert(pos, std::vector<T>(values));\n    }\n\n    void insert(int\
    \ pos, const RollbackDynamicMonoidArray& other) {\n        insert(pos, other._data);\n\
    \    }\n\n    void insert(int pos, const DynamicMonoidArray<Monoid>& other) {\n\
    \        int count = other.size();  // Capture the length before self-insertion.\n\
    \        _data.insert(pos, other);\n        record_insert(pos, count);\n    }\n\
    \n    void push_back(T value) { insert(size(), std::move(value)); }\n    void\
    \ push_front(T value) { insert(0, std::move(value)); }\n    void append(const\
    \ std::vector<T>& values) { insert(size(), values); }\n    void append(std::vector<T>&&\
    \ values) { insert(size(), std::move(values)); }\n    void append(const RollbackDynamicMonoidArray&\
    \ other) { insert(size(), other); }\n    void append(const DynamicMonoidArray<Monoid>&\
    \ other) { insert(size(), other); }\n\n    void erase(int pos) {\n        if (!_checkpoints.empty())\
    \ {\n            _history.erase(pos, _data.get(pos));\n        }\n        _data.erase(pos);\n\
    \    }\n\n    void erase(int left, int right) {\n        assert(0 <= left && left\
    \ <= right && right <= size());\n        if (left == right) return;\n        if\
    \ (right - left == 1) return erase(left);\n        if (!_checkpoints.empty())\
    \ _history.erase_range(left, _data.to_vector(left, right));\n        _data.erase(left,\
    \ right);\n    }\n\n    void pop_back() { assert(!empty()); erase(size() - 1);\
    \ }\n    void pop_front() { assert(!empty()); erase(0); }\n\n    T get(int pos)\
    \ const { return _data.get(pos); }\n    T operator[](int pos) const { return get(pos);\
    \ }\n    T front() const { assert(!empty()); return get(0); }\n    T back() const\
    \ { assert(!empty()); return get(size() - 1); }\n\n    void set(int pos, T value)\
    \ {\n        if (!_checkpoints.empty()) _history.set(pos, _data.get(pos));\n \
    \       _data.set(pos, std::move(value));\n    }\n\n    void set_inplace(int pos,\
    \ T value) { set(pos, std::move(value)); }\n\n    void reverse(int left, int right)\
    \ {\n        _data.reverse(left, right);\n        if (!_checkpoints.empty()) {\n\
    \            _history.reverse(left, right);\n        }\n    }\n\n    void reverse()\
    \ { reverse(0, size()); }\n\n    void rotate(int left, int middle, int right)\
    \ {\n        _data.rotate(left, middle, right);\n        if (!_checkpoints.empty())\
    \ {\n            _history.rotate(left, middle, right);\n        }\n    }\n\n \
    \   T prod(int left, int right) const { return _data.prod(left, right); }\n  \
    \  T all_prod() const { return _data.all_prod(); }\n    std::vector<T> to_vector()\
    \ { return _data.to_vector(); }\n    std::vector<T> to_vector() const {\n    \
    \    return _data.to_vector();\n    }\n    std::vector<T> to_vector(int left,\
    \ int right) { return _data.to_vector(left, right); }\n    std::vector<T> to_vector(int\
    \ left, int right) const {\n        return _data.to_vector(left, right);\n   \
    \ }\n\n    int snapshot() { _checkpoints.push_back(_history.size()); return int(_checkpoints.size());\
    \ }\n    int snapshot_count() const { return int(_checkpoints.size()); }\n   \
    \ void reserve_snapshots(int count) { assert(0 <= count); _checkpoints.reserve(count);\
    \ }\n\n    void rollback(int state) {\n        assert(1 <= state && state <= snapshot_count());\n\
    \        _history.restore(_data, _checkpoints[state - 1]);\n        _checkpoints.resize(state);\n\
    \    }\n    void clear_history() { _history.clear(); _checkpoints.clear(); }\n\
    \    void release() { _data.clear(); _history.clear(); _checkpoints.clear(); }\n\
    };\n\n}  // namespace ds\n}  // namespace m1une\n\n\n"
  code: "#ifndef M1UNE_DS_DYNAMIC_ARRAY_ROLLBACK_DYNAMIC_MONOID_ARRAY_HPP\n#define\
    \ M1UNE_DS_DYNAMIC_ARRAY_ROLLBACK_DYNAMIC_MONOID_ARRAY_HPP 1\n\n#include <cassert>\n\
    #include <concepts>\n#include <initializer_list>\n#include <utility>\n#include\
    \ <vector>\n\n#include \"../detail/rollback_array_history.hpp\"\n#include \"dynamic_monoid_array.hpp\"\
    \n\nnamespace m1une {\nnamespace ds {\n\ntemplate <class Monoid>\nstruct RollbackDynamicMonoidArray\
    \ {\n    using T = typename Monoid::value_type;\n\n   private:\n    DynamicMonoidArray<Monoid>\
    \ _data;\n    detail::RollbackArrayHistory<T> _history;\n    std::vector<std::size_t>\
    \ _checkpoints;\n\n    void record_insert(int pos, int count) {\n        if (!_checkpoints.empty())\
    \ {\n            _history.insert(pos, count);\n        }\n    }\n\n   public:\n\
    \    RollbackDynamicMonoidArray() = default;\n    explicit RollbackDynamicMonoidArray(int\
    \ n) : _data(n) {}\n    RollbackDynamicMonoidArray(int n, const T& value) : _data(n,\
    \ value) {}\n    explicit RollbackDynamicMonoidArray(const std::vector<T>& values)\
    \ : _data(values) {}\n    explicit RollbackDynamicMonoidArray(std::vector<T>&&\
    \ values) : _data(std::move(values)) {}\n\n    template <class U>\n        requires(!std::same_as<U,\
    \ T>)\n    explicit RollbackDynamicMonoidArray(const std::vector<U>& values) :\
    \ _data(values) {}\n\n    RollbackDynamicMonoidArray(std::initializer_list<T>\
    \ init) : _data(init) {}\n\n    int size() const { return _data.size(); }\n  \
    \  bool empty() const { return _data.empty(); }\n    std::size_t node_count()\
    \ const { return std::size_t(size()); }\n\n    void clear() {\n        if (!_checkpoints.empty())\
    \ _history.erase_range(0, _data.to_vector());\n        _data.clear();\n    }\n\
    \n    void insert(int pos, T value) {\n        _data.insert(pos, std::move(value));\n\
    \        record_insert(pos, 1);\n    }\n\n    void insert(int pos, const std::vector<T>&\
    \ values) {\n        _data.insert(pos, values);\n        record_insert(pos, int(values.size()));\n\
    \    }\n\n    void insert(int pos, std::vector<T>&& values) {\n        int count\
    \ = int(values.size());\n        _data.insert(pos, std::move(values));\n     \
    \   record_insert(pos, count);\n    }\n\n    void insert(int pos, std::initializer_list<T>\
    \ values) {\n        insert(pos, std::vector<T>(values));\n    }\n\n    void insert(int\
    \ pos, const RollbackDynamicMonoidArray& other) {\n        insert(pos, other._data);\n\
    \    }\n\n    void insert(int pos, const DynamicMonoidArray<Monoid>& other) {\n\
    \        int count = other.size();  // Capture the length before self-insertion.\n\
    \        _data.insert(pos, other);\n        record_insert(pos, count);\n    }\n\
    \n    void push_back(T value) { insert(size(), std::move(value)); }\n    void\
    \ push_front(T value) { insert(0, std::move(value)); }\n    void append(const\
    \ std::vector<T>& values) { insert(size(), values); }\n    void append(std::vector<T>&&\
    \ values) { insert(size(), std::move(values)); }\n    void append(const RollbackDynamicMonoidArray&\
    \ other) { insert(size(), other); }\n    void append(const DynamicMonoidArray<Monoid>&\
    \ other) { insert(size(), other); }\n\n    void erase(int pos) {\n        if (!_checkpoints.empty())\
    \ {\n            _history.erase(pos, _data.get(pos));\n        }\n        _data.erase(pos);\n\
    \    }\n\n    void erase(int left, int right) {\n        assert(0 <= left && left\
    \ <= right && right <= size());\n        if (left == right) return;\n        if\
    \ (right - left == 1) return erase(left);\n        if (!_checkpoints.empty())\
    \ _history.erase_range(left, _data.to_vector(left, right));\n        _data.erase(left,\
    \ right);\n    }\n\n    void pop_back() { assert(!empty()); erase(size() - 1);\
    \ }\n    void pop_front() { assert(!empty()); erase(0); }\n\n    T get(int pos)\
    \ const { return _data.get(pos); }\n    T operator[](int pos) const { return get(pos);\
    \ }\n    T front() const { assert(!empty()); return get(0); }\n    T back() const\
    \ { assert(!empty()); return get(size() - 1); }\n\n    void set(int pos, T value)\
    \ {\n        if (!_checkpoints.empty()) _history.set(pos, _data.get(pos));\n \
    \       _data.set(pos, std::move(value));\n    }\n\n    void set_inplace(int pos,\
    \ T value) { set(pos, std::move(value)); }\n\n    void reverse(int left, int right)\
    \ {\n        _data.reverse(left, right);\n        if (!_checkpoints.empty()) {\n\
    \            _history.reverse(left, right);\n        }\n    }\n\n    void reverse()\
    \ { reverse(0, size()); }\n\n    void rotate(int left, int middle, int right)\
    \ {\n        _data.rotate(left, middle, right);\n        if (!_checkpoints.empty())\
    \ {\n            _history.rotate(left, middle, right);\n        }\n    }\n\n \
    \   T prod(int left, int right) const { return _data.prod(left, right); }\n  \
    \  T all_prod() const { return _data.all_prod(); }\n    std::vector<T> to_vector()\
    \ { return _data.to_vector(); }\n    std::vector<T> to_vector() const {\n    \
    \    return _data.to_vector();\n    }\n    std::vector<T> to_vector(int left,\
    \ int right) { return _data.to_vector(left, right); }\n    std::vector<T> to_vector(int\
    \ left, int right) const {\n        return _data.to_vector(left, right);\n   \
    \ }\n\n    int snapshot() { _checkpoints.push_back(_history.size()); return int(_checkpoints.size());\
    \ }\n    int snapshot_count() const { return int(_checkpoints.size()); }\n   \
    \ void reserve_snapshots(int count) { assert(0 <= count); _checkpoints.reserve(count);\
    \ }\n\n    void rollback(int state) {\n        assert(1 <= state && state <= snapshot_count());\n\
    \        _history.restore(_data, _checkpoints[state - 1]);\n        _checkpoints.resize(state);\n\
    \    }\n    void clear_history() { _history.clear(); _checkpoints.clear(); }\n\
    \    void release() { _data.clear(); _history.clear(); _checkpoints.clear(); }\n\
    };\n\n}  // namespace ds\n}  // namespace m1une\n\n#endif  // M1UNE_DS_DYNAMIC_ARRAY_ROLLBACK_DYNAMIC_MONOID_ARRAY_HPP\n"
  dependsOn:
  - ds/detail/rollback_array_history.hpp
  - ds/dynamic_array/dynamic_monoid_array.hpp
  - monoid/concept.hpp
  - ds/detail/dynamic_array_common.hpp
  isVerificationFile: false
  path: ds/dynamic_array/rollback_dynamic_monoid_array.hpp
  requiredBy: []
  timestamp: '2026-12-20 19:03:22+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/ds/rollback_counterparts.test.cpp
documentation_of: ds/dynamic_array/rollback_dynamic_monoid_array.hpp
layout: document
title: Rollback Dynamic Monoid Array
---

## Overview

`RollbackDynamicMonoidArray<Monoid>` adds monoid range products to a rollback
sequence backed by a randomized binary search tree. `Monoid` must satisfy `m1une::monoid::IsMonoid`.

Here `T` is `Monoid::value_type`. Setting `Monoid::commutative = true` for a commutative monoid saves one product per node.

The sequence is stored in [`DynamicMonoidArray<Monoid>`](https://m1une.github.io/m1une_library/ds/dynamic_array/dynamic_monoid_array.hpp).
Erased slots are reused. With an active snapshot, erasing a range also
saves its values so that `rollback` can reinsert them. Inserting a range
only records its position and length, even for `a.append(a)`.

$N$ is the sequence length, $M$ the number of inserted values, and $K$
the number of erased or returned values. $V$ counts node slots including
those awaiting reuse. Bounds include amortized storage growth.

## Methods

Indices are zero-based and ranges are half-open.

| Method | Description | Complexity |
| --- | --- | --- |
| `RollbackDynamicMonoidArray()` | Builds an empty sequence. | $O(1)$ |
| `explicit RollbackDynamicMonoidArray(int n)`, `RollbackDynamicMonoidArray(int n, const T& value)` | Builds $N$ copies of the monoid identity or the given value. | $O(N)$ |
| `explicit RollbackDynamicMonoidArray(const std::vector<T>& values)`, `explicit RollbackDynamicMonoidArray(std::vector<T>&& values)`, `RollbackDynamicMonoidArray(std::initializer_list<T> init)` | Builds from a sequence. | $O(N)$ |
| `template <class U> explicit RollbackDynamicMonoidArray(const std::vector<U>& values)` | Converts another element type as in `DynamicMonoidArray`. | $O(N)$ |
| `int size() const`, `bool empty() const`, `std::size_t node_count() const` | Returns the length, emptiness, or live node count equal to $N$. | $O(1)$ |
| `T get(int pos) const` | Returns a copy of one value. | Expected $O(\log N)$ |
| `T operator[](int pos) const`, `T front() const`, `T back() const` | Reads one value. | Expected $O(\log N)$ |
| `T prod(int left, int right) const` | Returns the ordered product on `[left, right)`. | Expected $O(\log N)$ |
| `T all_prod() const` | Returns the product of the whole sequence. | $O(1)$ |
| `std::vector<T> to_vector()`, `std::vector<T> to_vector() const` | Copies the sequence. | $O(N)$ |
| `std::vector<T> to_vector(int left, int right)`, `std::vector<T> to_vector(int left, int right) const` | Copies only the requested range. | Expected $O(K + \log N)$ |
| `void clear()` | Clears the sequence and saves its contents if a snapshot is active. | $O(V)$ |
| `void insert(int pos, T value)` | Inserts one value. | Expected $O(\log N)$ |
| `void insert(int pos, const std::vector<T>& values)`, `void insert(int pos, std::vector<T>&& values)`, `void insert(int pos, std::initializer_list<T> values)` | Inserts $M$ values. | Expected $O(M + \log N)$ |
| `void insert(int pos, const RollbackDynamicMonoidArray& other)`, `void insert(int pos, const DynamicMonoidArray<Monoid>& other)` | Inserts another sequence. | Expected $O(M + \log N)$ |
| `void push_back(T value)`, `void push_front(T value)` | Inserts at one end. | Expected $O(\log N)$ |
| `void append(const std::vector<T>& values)`, `void append(std::vector<T>&& values)`, `void append(const RollbackDynamicMonoidArray& other)`, `void append(const DynamicMonoidArray<Monoid>& other)` | Appends a vector, rollback array, or ordinary array. | Same as `insert` |
| `void erase(int pos)`, `void pop_back()`, `void pop_front()` | Erases one value. | Expected $O(\log N)$ |
| `void erase(int left, int right)` | Erases `[left, right)`. | Expected $O(\log N)$ without snapshots, $O(K + \log N)$ with snapshots |
| `void set(int pos, T value)`, `void set_inplace(int pos, T value)` | Replaces one value. | Expected $O(\log N)$ |
| `void reverse(int left, int right)`, `void reverse()` | Reverses a range or the entire sequence. | Expected $O(\log N)$; whole range is $O(1)$ |
| `void rotate(int left, int middle, int right)` | Rotates a range. | Expected $O(\log N)$ |
| `int snapshot()` | Registers the current state and returns its token. | $O(1)$ |
| `int snapshot_count() const` | Returns the number of active snapshots. | $O(1)$ |
| `void reserve_snapshots(int count)` | Reserves snapshot tokens. | $O(H)$ |
| `void rollback(int state)` | Undoes updates back to the given snapshot. | Expected $O(U \log N + D + S)$ |
| `void clear_history()` | Keeps the sequence and discards all history. | $O(U + D + S)$ |
| `void release()` | Clears both sequence and history. | $O(V + U + D + S)$ |

$H$ is the number of active snapshots. For the last three methods,
$U$ counts discarded update records, $D$ counts values saved by erasures
and clears in those records, and $S$ counts discarded snapshots.
For `rollback`, use the maximum $N$ reached during restoration.
The history needs $O(U + D + H)$ space for all retained records.

## Snapshot Semantics

Updates made before the first `snapshot()` retain no rollback data. A snapshot token is positive and valid only on the current path. `rollback(state)` restores that registered state, keeps it active, and invalidates newer snapshots. `clear_history()` commits the current state and invalidates every token. No per-update reversal operation is provided.

## Example

<!-- verify-run -->
```cpp
#include <cassert>
#include <vector>
#include "ds/dynamic_array/rollback_dynamic_monoid_array.hpp"
#include "monoid/add.hpp"

using Add = m1une::monoid::Add<long long>;
int main() {
    m1une::ds::RollbackDynamicMonoidArray<Add> a({1, 2, 3});
    int state = a.snapshot();
    a.set(1, 8);
    a.rollback(state);
    assert(a.all_prod() == 6);
}
```
