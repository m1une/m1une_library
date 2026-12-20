---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: ds/detail/dynamic_array_common.hpp
    title: ds/detail/dynamic_array_common.hpp
  _extendedRequiredBy:
  - icon: ':heavy_check_mark:'
    path: ds/dynamic_array/rollback_dynamic_array.hpp
    title: Rollback Dynamic Array
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/ds/dynamic_array/dynamic_array.test.cpp
    title: verify/ds/dynamic_array/dynamic_array.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/ds/rollback_counterparts.test.cpp
    title: verify/ds/rollback_counterparts.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 1 \"ds/dynamic_array/dynamic_array.hpp\"\n\n\n\n#include <cassert>\n\
    #include <chrono>\n#include <cstdint>\n#include <initializer_list>\n#include <utility>\n\
    #include <vector>\n\n#line 1 \"ds/detail/dynamic_array_common.hpp\"\n\n\n\n#line\
    \ 5 \"ds/detail/dynamic_array_common.hpp\"\n#include <cstddef>\n#line 7 \"ds/detail/dynamic_array_common.hpp\"\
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
    }  // namespace ds\n}  // namespace m1une\n\n\n#line 12 \"ds/dynamic_array/dynamic_array.hpp\"\
    \n\nnamespace m1une {\nnamespace ds {\n\ntemplate <typename T>\nstruct DynamicArray\
    \ {\n   private:\n    struct Node {\n        T val;\n        // Sizes and recycled\
    \ slot indices fit in the nonnegative range of int.\n        unsigned count :\
    \ 31;\n        unsigned rev : 1;\n        int l, r;\n\n        Node() : val(T()),\
    \ count(0), rev(false), l(0), r(0) {}\n        explicit Node(T value)\n      \
    \      : val(std::move(value)), count(1), rev(false), l(0), r(0) {}\n    };\n\n\
    \    detail::DynamicArrayPool<Node> pool;\n    int root;\n    std::uint32_t rng_state;\n\
    \n    int node_count(int t) const { return pool[t].count; }\n\n    int new_node(T\
    \ value) {\n        return pool.add(Node(std::move(value)));\n    }\n\n    void\
    \ apply_reverse(int t) {\n        if (t) {\n            pool[t].rev = !pool[t].rev;\n\
    \        }\n    }\n\n    void push(int t) {\n        if (!t || !pool[t].rev) return;\n\
    \        std::swap(pool[t].l, pool[t].r);\n        apply_reverse(pool[t].l);\n\
    \        apply_reverse(pool[t].r);\n        pool[t].rev = false;\n    }\n\n  \
    \  void split(int t, int pos, int& l, int& r) {\n        if (!t) {\n         \
    \   l = r = 0;\n            return;\n        }\n        if (pos == 0) {\n    \
    \        l = 0;\n            r = t;\n            return;\n        }\n        if\
    \ (pos == node_count(t)) {\n            l = t;\n            r = 0;\n         \
    \   return;\n        }\n        push(t);\n        int left_count = pool[pool[t].l].count;\n\
    \        if (pos <= left_count) {\n            // The root stays on the right,\
    \ which loses exactly pos elements.\n            pool[t].count -= pos;\n     \
    \       split(pool[t].l, pos, l, pool[t].l);\n            r = t;\n        } else\
    \ {\n            pool[t].count = pos;\n            split(pool[t].r, pos - left_count\
    \ - 1, pool[t].r, r);\n            l = t;\n        }\n    }\n\n    int merge(int\
    \ l, int r) {\n        if (!l || !r) return l ? l : r;\n        int left = node_count(l);\n\
    \        int total = left + node_count(r);\n        if (detail::array_random_rank(rng_state,\
    \ total) < left) {\n            push(l);\n            if (pool[l].r) {\n     \
    \           pool[l].r = merge(pool[l].r, r);\n            } else {\n         \
    \       pool[l].r = r;\n            }\n            pool[l].count = total;\n  \
    \          return l;\n        } else {\n            push(r);\n            if (pool[r].l)\
    \ {\n                pool[r].l = merge(l, pool[r].l);\n            } else {\n\
    \                pool[r].l = l;\n            }\n            pool[r].count = total;\n\
    \            return r;\n        }\n    }\n\n    int insert_node(int t, int pos,\
    \ int node) {\n        if (!t) return node;\n        if (detail::array_random_rank(rng_state,\
    \ node_count(t) + 1) == 0) {\n            pool[node].count = node_count(t) + 1;\n\
    \            split(t, pos, pool[node].l, pool[node].r);\n            return node;\n\
    \        }\n        push(t);\n        int left_count = pool[pool[t].l].count;\n\
    \        if (pos <= left_count) {\n            pool[t].l = insert_node(pool[t].l,\
    \ pos, node);\n        } else {\n            pool[t].r = insert_node(pool[t].r,\
    \ pos - left_count - 1, node);\n        }\n        ++pool[t].count;\n        return\
    \ t;\n    }\n\n    int erase_node(int t, int pos) {\n        push(t);\n      \
    \  int left_count = pool[pool[t].l].count;\n        if (pos < left_count) {\n\
    \            pool[t].l = erase_node(pool[t].l, pos);\n            --pool[t].count;\n\
    \            return t;\n        }\n        if (pos == left_count) {\n        \
    \    int result = merge(pool[t].l, pool[t].r);\n            pool[t].l = pool[t].r\
    \ = 0;\n            pool.recycle(t);\n            return result;\n        }\n\
    \        pool[t].r = erase_node(pool[t].r, pos - left_count - 1);\n        --pool[t].count;\n\
    \        return t;\n    }\n\n    int find_node(int t, int pos) {\n        while\
    \ (t) {\n            push(t);\n            int left_count = pool[pool[t].l].count;\n\
    \            if (pos < left_count) {\n                t = pool[t].l;\n       \
    \     } else if (pos == left_count) {\n                return t;\n           \
    \ } else {\n                pos -= left_count + 1;\n                t = pool[t].r;\n\
    \            }\n        }\n        return 0;\n    }\n\n    int find_node(int t,\
    \ int pos, bool reversed) const {\n        while (t) {\n            bool cur_reversed\
    \ = reversed ^ pool[t].rev;\n            int left = cur_reversed ? pool[t].r :\
    \ pool[t].l;\n            int right = cur_reversed ? pool[t].l : pool[t].r;\n\
    \            int left_count = pool[left].count;\n            if (pos < left_count)\
    \ {\n                t = left;\n                reversed = cur_reversed;\n   \
    \         } else if (pos == left_count) {\n                return t;\n       \
    \     } else {\n                pos -= left_count + 1;\n                t = right;\n\
    \                reversed = cur_reversed;\n            }\n        }\n        return\
    \ 0;\n    }\n\n    void dump_dfs(int t, std::vector<T>& res, bool reversed = false)\
    \ const {\n        if (!t) return;\n        bool cur_reversed = reversed ^ pool[t].rev;\n\
    \        int left = cur_reversed ? pool[t].r : pool[t].l;\n        int right =\
    \ cur_reversed ? pool[t].l : pool[t].r;\n        dump_dfs(left, res, cur_reversed);\n\
    \        res.push_back(pool[t].val);\n        dump_dfs(right, res, cur_reversed);\n\
    \    }\n\n    void dump_range_dfs(int t, int ql, int qr, int offset, std::vector<T>&\
    \ res, bool reversed = false) const {\n        if (!t || qr <= offset || offset\
    \ + node_count(t) <= ql) return;\n        bool cur_reversed = reversed ^ pool[t].rev;\n\
    \        int left = cur_reversed ? pool[t].r : pool[t].l;\n        int right =\
    \ cur_reversed ? pool[t].l : pool[t].r;\n        int left_count = pool[left].count;\n\
    \        int node_pos = offset + left_count;\n        dump_range_dfs(left, ql,\
    \ qr, offset, res, cur_reversed);\n        if (ql <= node_pos && node_pos < qr)\
    \ {\n            res.push_back(pool[t].val);\n        }\n        dump_range_dfs(right,\
    \ ql, qr, node_pos + 1, res, cur_reversed);\n    }\n\n    int clone_subtree_from(const\
    \ DynamicArray& other, int t) {\n        if (!t) return 0;\n        int res =\
    \ pool.add(other.pool[t]);\n        pool[res].l = clone_subtree_from(other, other.pool[t].l);\n\
    \        pool[res].r = clone_subtree_from(other, other.pool[t].r);\n        return\
    \ res;\n    }\n\n    // Build directly from returned ids, including reused noncontiguous\
    \ slots.\n    template <class Get>\n    int build(int first, int last, const Get&\
    \ get) {\n        if (first == last) return 0;\n        int mid = first + (last\
    \ - first) / 2;\n        int l = build(first, mid, get);\n        int t = new_node(get(mid));\n\
    \        int r = build(mid + 1, last, get);\n        pool[t].l = l;\n        pool[t].r\
    \ = r;\n        pool[t].count = last - first;\n        return t;\n    }\n\n  \
    \  void reset_to_empty() {\n        pool.clear();\n        root = 0;\n    }\n\n\
    \   public:\n    DynamicArray() : root(0), rng_state(std::uint32_t(std::chrono::steady_clock::now().time_since_epoch().count()))\
    \ {\n        if (rng_state == 0) rng_state = 1;\n    }\n\n    DynamicArray(const\
    \ DynamicArray& other) : pool(other.pool), root(other.root), rng_state(other.rng_state)\
    \ {}\n\n    DynamicArray(DynamicArray&& other) noexcept\n        : pool(std::move(other.pool)),\
    \ root(other.root), rng_state(other.rng_state) {\n        other.reset_to_empty();\n\
    \    }\n\n    DynamicArray& operator=(const DynamicArray& other) {\n        if\
    \ (this != &other) {\n            pool = other.pool;\n            root = other.root;\n\
    \            rng_state = other.rng_state;\n        }\n        return *this;\n\
    \    }\n\n    DynamicArray& operator=(DynamicArray&& other) noexcept {\n     \
    \   if (this != &other) {\n            pool = std::move(other.pool);\n       \
    \     root = other.root;\n            rng_state = other.rng_state;\n         \
    \   other.reset_to_empty();\n        }\n        return *this;\n    }\n\n    explicit\
    \ DynamicArray(int n) : DynamicArray(n, T()) {}\n\n    DynamicArray(int n, const\
    \ T& value) : DynamicArray() {\n        assert(0 <= n);\n        pool.reserve(n\
    \ + 1);\n        root = build(0, n, [&](int) { return value; });\n    }\n\n  \
    \  explicit DynamicArray(const std::vector<T>& v) : DynamicArray() {\n       \
    \ pool.reserve(v.size() + 1);\n        root = build(0, int(v.size()), [&](int\
    \ i) { return v[i]; });\n    }\n\n    explicit DynamicArray(std::vector<T>&& v)\
    \ : DynamicArray() {\n        pool.reserve(v.size() + 1);\n        root = build(0,\
    \ int(v.size()), [&](int i) { return std::move(v[i]); });\n    }\n\n    DynamicArray(std::initializer_list<T>\
    \ init) : DynamicArray() {\n        pool.reserve(init.size() + 1);\n        root\
    \ = build(0, int(init.size()), [&](int i) { return init.begin()[i]; });\n    }\n\
    \n    int size() const {\n        return pool[root].count;\n    }\n\n    bool\
    \ empty() const {\n        return size() == 0;\n    }\n\n    void clear() {\n\
    \        reset_to_empty();\n    }\n\n    void insert(int pos, T val) {\n     \
    \   assert(0 <= pos && pos <= size());\n        root = insert_node(root, pos,\
    \ new_node(std::move(val)));\n    }\n\n    void insert(int pos, const std::vector<T>&\
    \ v) {\n        assert(0 <= pos && pos <= size());\n        int mid = build(0,\
    \ int(v.size()), [&](int i) { return v[i]; });\n        int l, r;\n        split(root,\
    \ pos, l, r);\n        root = merge(merge(l, mid), r);\n    }\n\n    void insert(int\
    \ pos, std::vector<T>&& v) {\n        assert(0 <= pos && pos <= size());\n   \
    \     int mid = build(0, int(v.size()), [&](int i) { return std::move(v[i]); });\n\
    \        int l, r;\n        split(root, pos, l, r);\n        root = merge(merge(l,\
    \ mid), r);\n    }\n\n    void insert(int pos, std::initializer_list<T> init)\
    \ {\n        insert(pos, std::vector<T>(init));\n    }\n\n    void insert(int\
    \ pos, const DynamicArray& other) {\n        assert(0 <= pos && pos <= size());\n\
    \        if (other.empty()) return;\n        int mid = clone_subtree_from(other,\
    \ other.root);\n        int l, r;\n        split(root, pos, l, r);\n        root\
    \ = merge(merge(l, mid), r);\n    }\n\n    void push_back(T val) {\n        insert(size(),\
    \ std::move(val));\n    }\n\n    void push_front(T val) {\n        insert(0, std::move(val));\n\
    \    }\n\n    void append(const std::vector<T>& v) {\n        insert(size(), v);\n\
    \    }\n\n    void append(std::vector<T>&& v) {\n        insert(size(), std::move(v));\n\
    \    }\n\n    void append(const DynamicArray& other) {\n        insert(size(),\
    \ other);\n    }\n\n    void erase(int pos) {\n        assert(0 <= pos && pos\
    \ < size());\n        root = erase_node(root, pos);\n    }\n\n    void erase(int\
    \ l, int r) {\n        assert(0 <= l && l <= r && r <= size());\n        if (l\
    \ == r) return;\n        int a, b, c;\n        split(root, l, a, b);\n       \
    \ split(b, r - l, b, c);\n        pool.recycle(b);\n        root = merge(a, c);\n\
    \    }\n\n    void pop_back() {\n        assert(!empty());\n        erase(size()\
    \ - 1);\n    }\n\n    void pop_front() {\n        assert(!empty());\n        erase(0);\n\
    \    }\n\n    T& at(int pos) {\n        assert(0 <= pos && pos < size());\n  \
    \      return pool[find_node(root, pos)].val;\n    }\n\n    const T& at(int pos)\
    \ const {\n        assert(0 <= pos && pos < size());\n        return pool[find_node(root,\
    \ pos, false)].val;\n    }\n\n    T& operator[](int pos) {\n        return at(pos);\n\
    \    }\n\n    const T& operator[](int pos) const {\n        return at(pos);\n\
    \    }\n\n    T& front() {\n        assert(!empty());\n        return at(0);\n\
    \    }\n\n    const T& front() const {\n        assert(!empty());\n        return\
    \ at(0);\n    }\n\n    T& back() {\n        assert(!empty());\n        return\
    \ at(size() - 1);\n    }\n\n    const T& back() const {\n        assert(!empty());\n\
    \        return at(size() - 1);\n    }\n\n    void reverse(int l, int r) {\n \
    \       assert(0 <= l && l <= r && r <= size());\n        if (l == r) return;\n\
    \        int a, b, c;\n        split(root, l, a, b);\n        split(b, r - l,\
    \ b, c);\n        apply_reverse(b);\n        root = merge(merge(a, b), c);\n \
    \   }\n\n    void reverse() {\n        apply_reverse(root);\n    }\n\n    void\
    \ rotate(int l, int m, int r) {\n        assert(0 <= l && l <= m && m <= r &&\
    \ r <= size());\n        if (l == m || m == r) return;\n        int a, b, c, d;\n\
    \        split(root, l, a, b);\n        split(b, m - l, b, c);\n        split(c,\
    \ r - m, c, d);\n        root = merge(merge(a, c), merge(b, d));\n    }\n\n  \
    \  T get(int pos) const {\n        return at(pos);\n    }\n\n    void set(int\
    \ pos, T val) {\n        at(pos) = std::move(val);\n    }\n\n    std::vector<T>\
    \ to_vector() const {\n        std::vector<T> res;\n        res.reserve(size());\n\
    \        dump_dfs(root, res);\n        return res;\n    }\n\n    std::vector<T>\
    \ to_vector(int l, int r) const {\n        assert(0 <= l && l <= r && r <= size());\n\
    \        std::vector<T> res;\n        res.reserve(r - l);\n        dump_range_dfs(root,\
    \ l, r, 0, res);\n        return res;\n    }\n\n    DynamicArray split_off(int\
    \ pos) {\n        assert(0 <= pos && pos <= size());\n        int l, r;\n    \
    \    split(root, pos, l, r);\n        root = l;\n\n        DynamicArray res;\n\
    \        res.pool.reserve(pool[r].count + 1);\n        res.root = res.clone_subtree_from(*this,\
    \ r);\n        pool.recycle(r);\n        return res;\n    }\n};\n\n}  // namespace\
    \ ds\n}  // namespace m1une\n\n\n"
  code: "#ifndef M1UNE_DYNAMIC_ARRAY_HPP\n#define M1UNE_DYNAMIC_ARRAY_HPP 1\n\n#include\
    \ <cassert>\n#include <chrono>\n#include <cstdint>\n#include <initializer_list>\n\
    #include <utility>\n#include <vector>\n\n#include \"../detail/dynamic_array_common.hpp\"\
    \n\nnamespace m1une {\nnamespace ds {\n\ntemplate <typename T>\nstruct DynamicArray\
    \ {\n   private:\n    struct Node {\n        T val;\n        // Sizes and recycled\
    \ slot indices fit in the nonnegative range of int.\n        unsigned count :\
    \ 31;\n        unsigned rev : 1;\n        int l, r;\n\n        Node() : val(T()),\
    \ count(0), rev(false), l(0), r(0) {}\n        explicit Node(T value)\n      \
    \      : val(std::move(value)), count(1), rev(false), l(0), r(0) {}\n    };\n\n\
    \    detail::DynamicArrayPool<Node> pool;\n    int root;\n    std::uint32_t rng_state;\n\
    \n    int node_count(int t) const { return pool[t].count; }\n\n    int new_node(T\
    \ value) {\n        return pool.add(Node(std::move(value)));\n    }\n\n    void\
    \ apply_reverse(int t) {\n        if (t) {\n            pool[t].rev = !pool[t].rev;\n\
    \        }\n    }\n\n    void push(int t) {\n        if (!t || !pool[t].rev) return;\n\
    \        std::swap(pool[t].l, pool[t].r);\n        apply_reverse(pool[t].l);\n\
    \        apply_reverse(pool[t].r);\n        pool[t].rev = false;\n    }\n\n  \
    \  void split(int t, int pos, int& l, int& r) {\n        if (!t) {\n         \
    \   l = r = 0;\n            return;\n        }\n        if (pos == 0) {\n    \
    \        l = 0;\n            r = t;\n            return;\n        }\n        if\
    \ (pos == node_count(t)) {\n            l = t;\n            r = 0;\n         \
    \   return;\n        }\n        push(t);\n        int left_count = pool[pool[t].l].count;\n\
    \        if (pos <= left_count) {\n            // The root stays on the right,\
    \ which loses exactly pos elements.\n            pool[t].count -= pos;\n     \
    \       split(pool[t].l, pos, l, pool[t].l);\n            r = t;\n        } else\
    \ {\n            pool[t].count = pos;\n            split(pool[t].r, pos - left_count\
    \ - 1, pool[t].r, r);\n            l = t;\n        }\n    }\n\n    int merge(int\
    \ l, int r) {\n        if (!l || !r) return l ? l : r;\n        int left = node_count(l);\n\
    \        int total = left + node_count(r);\n        if (detail::array_random_rank(rng_state,\
    \ total) < left) {\n            push(l);\n            if (pool[l].r) {\n     \
    \           pool[l].r = merge(pool[l].r, r);\n            } else {\n         \
    \       pool[l].r = r;\n            }\n            pool[l].count = total;\n  \
    \          return l;\n        } else {\n            push(r);\n            if (pool[r].l)\
    \ {\n                pool[r].l = merge(l, pool[r].l);\n            } else {\n\
    \                pool[r].l = l;\n            }\n            pool[r].count = total;\n\
    \            return r;\n        }\n    }\n\n    int insert_node(int t, int pos,\
    \ int node) {\n        if (!t) return node;\n        if (detail::array_random_rank(rng_state,\
    \ node_count(t) + 1) == 0) {\n            pool[node].count = node_count(t) + 1;\n\
    \            split(t, pos, pool[node].l, pool[node].r);\n            return node;\n\
    \        }\n        push(t);\n        int left_count = pool[pool[t].l].count;\n\
    \        if (pos <= left_count) {\n            pool[t].l = insert_node(pool[t].l,\
    \ pos, node);\n        } else {\n            pool[t].r = insert_node(pool[t].r,\
    \ pos - left_count - 1, node);\n        }\n        ++pool[t].count;\n        return\
    \ t;\n    }\n\n    int erase_node(int t, int pos) {\n        push(t);\n      \
    \  int left_count = pool[pool[t].l].count;\n        if (pos < left_count) {\n\
    \            pool[t].l = erase_node(pool[t].l, pos);\n            --pool[t].count;\n\
    \            return t;\n        }\n        if (pos == left_count) {\n        \
    \    int result = merge(pool[t].l, pool[t].r);\n            pool[t].l = pool[t].r\
    \ = 0;\n            pool.recycle(t);\n            return result;\n        }\n\
    \        pool[t].r = erase_node(pool[t].r, pos - left_count - 1);\n        --pool[t].count;\n\
    \        return t;\n    }\n\n    int find_node(int t, int pos) {\n        while\
    \ (t) {\n            push(t);\n            int left_count = pool[pool[t].l].count;\n\
    \            if (pos < left_count) {\n                t = pool[t].l;\n       \
    \     } else if (pos == left_count) {\n                return t;\n           \
    \ } else {\n                pos -= left_count + 1;\n                t = pool[t].r;\n\
    \            }\n        }\n        return 0;\n    }\n\n    int find_node(int t,\
    \ int pos, bool reversed) const {\n        while (t) {\n            bool cur_reversed\
    \ = reversed ^ pool[t].rev;\n            int left = cur_reversed ? pool[t].r :\
    \ pool[t].l;\n            int right = cur_reversed ? pool[t].l : pool[t].r;\n\
    \            int left_count = pool[left].count;\n            if (pos < left_count)\
    \ {\n                t = left;\n                reversed = cur_reversed;\n   \
    \         } else if (pos == left_count) {\n                return t;\n       \
    \     } else {\n                pos -= left_count + 1;\n                t = right;\n\
    \                reversed = cur_reversed;\n            }\n        }\n        return\
    \ 0;\n    }\n\n    void dump_dfs(int t, std::vector<T>& res, bool reversed = false)\
    \ const {\n        if (!t) return;\n        bool cur_reversed = reversed ^ pool[t].rev;\n\
    \        int left = cur_reversed ? pool[t].r : pool[t].l;\n        int right =\
    \ cur_reversed ? pool[t].l : pool[t].r;\n        dump_dfs(left, res, cur_reversed);\n\
    \        res.push_back(pool[t].val);\n        dump_dfs(right, res, cur_reversed);\n\
    \    }\n\n    void dump_range_dfs(int t, int ql, int qr, int offset, std::vector<T>&\
    \ res, bool reversed = false) const {\n        if (!t || qr <= offset || offset\
    \ + node_count(t) <= ql) return;\n        bool cur_reversed = reversed ^ pool[t].rev;\n\
    \        int left = cur_reversed ? pool[t].r : pool[t].l;\n        int right =\
    \ cur_reversed ? pool[t].l : pool[t].r;\n        int left_count = pool[left].count;\n\
    \        int node_pos = offset + left_count;\n        dump_range_dfs(left, ql,\
    \ qr, offset, res, cur_reversed);\n        if (ql <= node_pos && node_pos < qr)\
    \ {\n            res.push_back(pool[t].val);\n        }\n        dump_range_dfs(right,\
    \ ql, qr, node_pos + 1, res, cur_reversed);\n    }\n\n    int clone_subtree_from(const\
    \ DynamicArray& other, int t) {\n        if (!t) return 0;\n        int res =\
    \ pool.add(other.pool[t]);\n        pool[res].l = clone_subtree_from(other, other.pool[t].l);\n\
    \        pool[res].r = clone_subtree_from(other, other.pool[t].r);\n        return\
    \ res;\n    }\n\n    // Build directly from returned ids, including reused noncontiguous\
    \ slots.\n    template <class Get>\n    int build(int first, int last, const Get&\
    \ get) {\n        if (first == last) return 0;\n        int mid = first + (last\
    \ - first) / 2;\n        int l = build(first, mid, get);\n        int t = new_node(get(mid));\n\
    \        int r = build(mid + 1, last, get);\n        pool[t].l = l;\n        pool[t].r\
    \ = r;\n        pool[t].count = last - first;\n        return t;\n    }\n\n  \
    \  void reset_to_empty() {\n        pool.clear();\n        root = 0;\n    }\n\n\
    \   public:\n    DynamicArray() : root(0), rng_state(std::uint32_t(std::chrono::steady_clock::now().time_since_epoch().count()))\
    \ {\n        if (rng_state == 0) rng_state = 1;\n    }\n\n    DynamicArray(const\
    \ DynamicArray& other) : pool(other.pool), root(other.root), rng_state(other.rng_state)\
    \ {}\n\n    DynamicArray(DynamicArray&& other) noexcept\n        : pool(std::move(other.pool)),\
    \ root(other.root), rng_state(other.rng_state) {\n        other.reset_to_empty();\n\
    \    }\n\n    DynamicArray& operator=(const DynamicArray& other) {\n        if\
    \ (this != &other) {\n            pool = other.pool;\n            root = other.root;\n\
    \            rng_state = other.rng_state;\n        }\n        return *this;\n\
    \    }\n\n    DynamicArray& operator=(DynamicArray&& other) noexcept {\n     \
    \   if (this != &other) {\n            pool = std::move(other.pool);\n       \
    \     root = other.root;\n            rng_state = other.rng_state;\n         \
    \   other.reset_to_empty();\n        }\n        return *this;\n    }\n\n    explicit\
    \ DynamicArray(int n) : DynamicArray(n, T()) {}\n\n    DynamicArray(int n, const\
    \ T& value) : DynamicArray() {\n        assert(0 <= n);\n        pool.reserve(n\
    \ + 1);\n        root = build(0, n, [&](int) { return value; });\n    }\n\n  \
    \  explicit DynamicArray(const std::vector<T>& v) : DynamicArray() {\n       \
    \ pool.reserve(v.size() + 1);\n        root = build(0, int(v.size()), [&](int\
    \ i) { return v[i]; });\n    }\n\n    explicit DynamicArray(std::vector<T>&& v)\
    \ : DynamicArray() {\n        pool.reserve(v.size() + 1);\n        root = build(0,\
    \ int(v.size()), [&](int i) { return std::move(v[i]); });\n    }\n\n    DynamicArray(std::initializer_list<T>\
    \ init) : DynamicArray() {\n        pool.reserve(init.size() + 1);\n        root\
    \ = build(0, int(init.size()), [&](int i) { return init.begin()[i]; });\n    }\n\
    \n    int size() const {\n        return pool[root].count;\n    }\n\n    bool\
    \ empty() const {\n        return size() == 0;\n    }\n\n    void clear() {\n\
    \        reset_to_empty();\n    }\n\n    void insert(int pos, T val) {\n     \
    \   assert(0 <= pos && pos <= size());\n        root = insert_node(root, pos,\
    \ new_node(std::move(val)));\n    }\n\n    void insert(int pos, const std::vector<T>&\
    \ v) {\n        assert(0 <= pos && pos <= size());\n        int mid = build(0,\
    \ int(v.size()), [&](int i) { return v[i]; });\n        int l, r;\n        split(root,\
    \ pos, l, r);\n        root = merge(merge(l, mid), r);\n    }\n\n    void insert(int\
    \ pos, std::vector<T>&& v) {\n        assert(0 <= pos && pos <= size());\n   \
    \     int mid = build(0, int(v.size()), [&](int i) { return std::move(v[i]); });\n\
    \        int l, r;\n        split(root, pos, l, r);\n        root = merge(merge(l,\
    \ mid), r);\n    }\n\n    void insert(int pos, std::initializer_list<T> init)\
    \ {\n        insert(pos, std::vector<T>(init));\n    }\n\n    void insert(int\
    \ pos, const DynamicArray& other) {\n        assert(0 <= pos && pos <= size());\n\
    \        if (other.empty()) return;\n        int mid = clone_subtree_from(other,\
    \ other.root);\n        int l, r;\n        split(root, pos, l, r);\n        root\
    \ = merge(merge(l, mid), r);\n    }\n\n    void push_back(T val) {\n        insert(size(),\
    \ std::move(val));\n    }\n\n    void push_front(T val) {\n        insert(0, std::move(val));\n\
    \    }\n\n    void append(const std::vector<T>& v) {\n        insert(size(), v);\n\
    \    }\n\n    void append(std::vector<T>&& v) {\n        insert(size(), std::move(v));\n\
    \    }\n\n    void append(const DynamicArray& other) {\n        insert(size(),\
    \ other);\n    }\n\n    void erase(int pos) {\n        assert(0 <= pos && pos\
    \ < size());\n        root = erase_node(root, pos);\n    }\n\n    void erase(int\
    \ l, int r) {\n        assert(0 <= l && l <= r && r <= size());\n        if (l\
    \ == r) return;\n        int a, b, c;\n        split(root, l, a, b);\n       \
    \ split(b, r - l, b, c);\n        pool.recycle(b);\n        root = merge(a, c);\n\
    \    }\n\n    void pop_back() {\n        assert(!empty());\n        erase(size()\
    \ - 1);\n    }\n\n    void pop_front() {\n        assert(!empty());\n        erase(0);\n\
    \    }\n\n    T& at(int pos) {\n        assert(0 <= pos && pos < size());\n  \
    \      return pool[find_node(root, pos)].val;\n    }\n\n    const T& at(int pos)\
    \ const {\n        assert(0 <= pos && pos < size());\n        return pool[find_node(root,\
    \ pos, false)].val;\n    }\n\n    T& operator[](int pos) {\n        return at(pos);\n\
    \    }\n\n    const T& operator[](int pos) const {\n        return at(pos);\n\
    \    }\n\n    T& front() {\n        assert(!empty());\n        return at(0);\n\
    \    }\n\n    const T& front() const {\n        assert(!empty());\n        return\
    \ at(0);\n    }\n\n    T& back() {\n        assert(!empty());\n        return\
    \ at(size() - 1);\n    }\n\n    const T& back() const {\n        assert(!empty());\n\
    \        return at(size() - 1);\n    }\n\n    void reverse(int l, int r) {\n \
    \       assert(0 <= l && l <= r && r <= size());\n        if (l == r) return;\n\
    \        int a, b, c;\n        split(root, l, a, b);\n        split(b, r - l,\
    \ b, c);\n        apply_reverse(b);\n        root = merge(merge(a, b), c);\n \
    \   }\n\n    void reverse() {\n        apply_reverse(root);\n    }\n\n    void\
    \ rotate(int l, int m, int r) {\n        assert(0 <= l && l <= m && m <= r &&\
    \ r <= size());\n        if (l == m || m == r) return;\n        int a, b, c, d;\n\
    \        split(root, l, a, b);\n        split(b, m - l, b, c);\n        split(c,\
    \ r - m, c, d);\n        root = merge(merge(a, c), merge(b, d));\n    }\n\n  \
    \  T get(int pos) const {\n        return at(pos);\n    }\n\n    void set(int\
    \ pos, T val) {\n        at(pos) = std::move(val);\n    }\n\n    std::vector<T>\
    \ to_vector() const {\n        std::vector<T> res;\n        res.reserve(size());\n\
    \        dump_dfs(root, res);\n        return res;\n    }\n\n    std::vector<T>\
    \ to_vector(int l, int r) const {\n        assert(0 <= l && l <= r && r <= size());\n\
    \        std::vector<T> res;\n        res.reserve(r - l);\n        dump_range_dfs(root,\
    \ l, r, 0, res);\n        return res;\n    }\n\n    DynamicArray split_off(int\
    \ pos) {\n        assert(0 <= pos && pos <= size());\n        int l, r;\n    \
    \    split(root, pos, l, r);\n        root = l;\n\n        DynamicArray res;\n\
    \        res.pool.reserve(pool[r].count + 1);\n        res.root = res.clone_subtree_from(*this,\
    \ r);\n        pool.recycle(r);\n        return res;\n    }\n};\n\n}  // namespace\
    \ ds\n}  // namespace m1une\n\n#endif  // M1UNE_DYNAMIC_ARRAY_HPP\n"
  dependsOn:
  - ds/detail/dynamic_array_common.hpp
  isVerificationFile: false
  path: ds/dynamic_array/dynamic_array.hpp
  requiredBy:
  - ds/dynamic_array/rollback_dynamic_array.hpp
  timestamp: '2026-12-20 19:03:22+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/ds/rollback_counterparts.test.cpp
  - verify/ds/dynamic_array/dynamic_array.test.cpp
documentation_of: ds/dynamic_array/dynamic_array.hpp
layout: document
title: Dynamic Array
---

## Overview

`DynamicArray` stores a sequence in a randomized binary search tree
indexed by position. It supports insertion, deletion, reversal, rotation,
splitting, and concatenation.

Joining two sequences chooses a root with probability proportional to
each side's length. A batch is built in linear time, including when the
array reuses slots from earlier erasures. `a.append(a)` appends a copy of
the original sequence.

The subtree size and reversal flag share one 32-bit field. Splits and
joins update sizes directly from the split position and input lengths.

## Complexity Notation

In this document:

* $N$ is the current number of elements in the array.
* $M$ is the number of elements inserted or appended from another container.
* $K$ is the number of elements returned or moved into a newly returned array.
* $V$ is the current size of the internal memory pool, including erased nodes that have not been reused.

Tree operation bounds are expected and include amortized vector growth.
Erasing a range detaches the entire subtree. Later insertions reuse those
slots one at a time. The pool retains storage at its peak capacity, and
detached values may remain alive until overwritten or cleared.
A bulk constructor reserves about 12.5% extra slots to accommodate
insertions without immediately reallocating the entire pool.

## Template Parameters

* `T`: The underlying data type of the elements.

## Constructors and Assignment Operators

* `DynamicArray()`
  Constructs an empty dynamic array. ($O(1)$)

* `DynamicArray(int n)`
  Constructs a dynamic array with `n` value-initialized elements, like `std::vector<T>(n)`. ($O(N)$)

* `DynamicArray(int n, const T& value)`
  Constructs a dynamic array with `n` copies of `value`, like `std::vector<T>(n, value)`. ($O(N)$)

* `DynamicArray(const DynamicArray& other)`
  Copy constructor. Deep copies the array structure and memory pool. ($O(V)$)

* `DynamicArray(DynamicArray&& other)`
  Move constructor. Takes ownership of the other array's memory pool without reallocating. ($O(1)$)

* `DynamicArray(const std::vector<T>& v)`
  Constructs the dynamic array initialized with elements from `v`. ($O(N)$)

* `DynamicArray(std::vector<T>&& v)`
  Constructs the dynamic array by moving elements from an rvalue reference of a `std::vector`. ($O(N)$)

* `DynamicArray(std::initializer_list<T> init)`
  Constructs the dynamic array initialized with an initializer list. ($O(N)$)

* `operator=`
  Supports both copy and move assignment.

## Methods

| Method | Description | Complexity |
| --- | --- | --- |
| `int size() const` | Returns the current number of elements. | $O(1)$ |
| `bool empty() const` | Returns whether the array is empty. | $O(1)$ |
| `void clear()` | Destroys all stored values and keeps pool capacity. | $O(V)$ |
| `void push_back(T val)` | Appends `val` to the end. | $O(\log N)$ |
| `void push_front(T val)` | Inserts `val` at the beginning. | $O(\log N)$ |
| `void append(const std::vector<T>& v)` | Appends every element in `v`. | $O(M + \log N)$ |
| `void append(const DynamicArray& other)` | Appends a copy of another dynamic array. | $O(M + \log N)$ |
| `void insert(int pos, T val)` | Inserts `val` before index `pos`. | $O(\log N)$ |
| `void insert(int pos, const std::vector<T>& v)` | Inserts all elements of `v` before index `pos`. | $O(M + \log N)$ |
| `void insert(int pos, const DynamicArray& other)` | Inserts a copy of `other` before index `pos`. | $O(M + \log N)$ |
| `void erase(int pos)` | Removes the element at index `pos`. | $O(\log N)$ |
| `void erase(int l, int r)` | Removes the half-open range `[l, r)`. | $O(\log N)$ |
| `void pop_back()`, `void pop_front()` | Removes one element from the back or front. | $O(\log N)$ |
| `T& at(int pos)`, `const T& at(int pos) const` | Returns a reference to the element at `pos`. | $O(\log N)$ |
| `operator[]` | Alias for `at(pos)`. | $O(\log N)$ |
| `T& front()`, `T& back()` | Returns a reference to the first or last element. | $O(\log N)$ |
| `T get(int pos) const` | Returns a copy of the element at `pos`. | $O(\log N)$ |
| `void set(int pos, T val)` | Overwrites the element at index `pos` with `val`. | $O(\log N)$ |
| `void reverse(int l, int r)` | Reverses the half-open range `[l, r)` lazily. | $O(\log N)$ |
| `void reverse()` | Reverses the entire array lazily. | Amortized $O(1)$ |
| `void rotate(int l, int m, int r)` | Moves `[m, r)` before `[l, m)`, like `std::rotate`. | $O(\log N)$ |
| `std::vector<T> to_vector() const` | Dumps the entire array to `std::vector`. | $O(N)$ |
| `std::vector<T> to_vector(int l, int r) const` | Dumps `[l, r)` to `std::vector`, where $K = r - l$. | $O(K + \log N)$ |
| `DynamicArray split_off(int pos)` | Removes `[pos, N)` and returns it as a new array with its own pool, where $K = N - \mathrm{pos}$. | $O(K + \log N)$ |

## Example

<!-- verify-run -->
```cpp
#include <cassert>
#include "ds/dynamic_array/dynamic_array.hpp"
#include <vector>

using namespace m1une::ds;

int main() {
    DynamicArray<int> arr = {1, 2, 3, 4, 5};

    arr.reverse(1, 4);          // {1, 4, 3, 2, 5}
    arr.rotate(1, 3, 5);        // {1, 2, 5, 4, 3}
    arr.insert(2, {10, 11});    // {1, 2, 10, 11, 5, 4, 3}
    arr.erase(3, 5);            // {1, 2, 10, 4, 3}
    arr.push_front(0);          // {0, 1, 2, 10, 4, 3}

    DynamicArray<int> tail = arr.split_off(3);
    arr.append(tail);           // {0, 1, 2, 10, 4, 3}

    std::vector<int> expected = {0, 1, 2, 10, 4, 3};
    assert(arr.to_vector() == expected);
}
```
