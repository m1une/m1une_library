---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: acted_monoid/concept.hpp
    title: Acted Monoid Concept
  - icon: ':heavy_check_mark:'
    path: acted_monoid/range_add_range_min.hpp
    title: Range Add Range Min
  - icon: ':heavy_check_mark:'
    path: ds/range_query/linear_rmq.hpp
    title: Linear RMQ
  - icon: ':heavy_check_mark:'
    path: ds/segtree/lazy_segtree.hpp
    title: Lazy Segment Tree
  - icon: ':heavy_check_mark:'
    path: math/bit_ceil.hpp
    title: Bit Ceil
  _extendedRequiredBy:
  - icon: ':heavy_check_mark:'
    path: graph/all.hpp
    title: Graph All
  - icon: ':heavy_check_mark:'
    path: graph/tree/all.hpp
    title: Tree All
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/graph/graph_algorithms.test.cpp
    title: verify/graph/graph_algorithms.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/range_edge_graph.test.cpp
    title: verify/graph/range_edge_graph.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/tree/common_interval_decomposition_tree.test.cpp
    title: verify/graph/tree/common_interval_decomposition_tree.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/tree/tree_algorithms.test.cpp
    title: verify/graph/tree/tree_algorithms.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 1 \"graph/tree/common_interval_decomposition_tree.hpp\"\n\n\n\
    \n#include <algorithm>\n#include <cassert>\n#include <numeric>\n#include <utility>\n\
    #include <vector>\n\n#line 1 \"acted_monoid/range_add_range_min.hpp\"\n\n\n\n\
    #line 5 \"acted_monoid/range_add_range_min.hpp\"\n#include <limits>\n\nnamespace\
    \ m1une {\nnamespace acted_monoid {\n\ntemplate <typename T, T Id = std::numeric_limits<T>::max()>\n\
    struct RangeAddRangeMin {\n    using value_type = T;\n    using operator_type\
    \ = T;\n    static constexpr bool commutative = true;\n    static constexpr bool\
    \ operator_commutative = true;\n\n    // Value Monoid (Min)\n    static constexpr\
    \ value_type id() {\n        return Id;\n    }\n    static constexpr value_type\
    \ op(const value_type& a, const value_type& b) {\n        return std::min(a, b);\n\
    \    }\n\n    // Operator Monoid (Add)\n    static constexpr operator_type op_id()\
    \ {\n        return 0;\n    }\n    static constexpr operator_type op_comp(const\
    \ operator_type& f, const operator_type& g) {\n        return f + g;\n    }\n\n\
    \    // Mapping\n    static constexpr value_type mapping(const operator_type&\
    \ f, const value_type& x) {\n        if (x == id()) return x;  // Do not apply\
    \ the operator to the identity element\n        return x + f;\n    }\n};\n\n}\
    \  // namespace acted_monoid\n}  // namespace m1une\n\n\n#line 1 \"ds/range_query/linear_rmq.hpp\"\
    \n\n\n\n#include <bit>\n#line 9 \"ds/range_query/linear_rmq.hpp\"\n\nnamespace\
    \ m1une::ds {\n\ntemplate <class T>\nclass LinearRMQ {\n    std::vector<T> _values;\n\
    \    std::vector<unsigned> _mask;\n    std::vector<std::vector<int>> _table;\n\
    \    int _width = 1;\n\n    // Candidates are passed in interval order. Keep the\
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
    \n\n#line 1 \"ds/segtree/lazy_segtree.hpp\"\n\n\n\n#line 7 \"ds/segtree/lazy_segtree.hpp\"\
    \n#include <concepts>\n#line 10 \"ds/segtree/lazy_segtree.hpp\"\n\n#line 1 \"\
    acted_monoid/concept.hpp\"\n\n\n\n#line 5 \"acted_monoid/concept.hpp\"\n\nnamespace\
    \ m1une {\nnamespace acted_monoid {\n\n// Concept defining the requirements for\
    \ an Acted Monoid.\ntemplate <typename AM>\nconcept IsActedMonoid = requires(typename\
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
    \n\n#line 1 \"math/bit_ceil.hpp\"\n\n\n\n#line 5 \"math/bit_ceil.hpp\"\n#include\
    \ <type_traits>\n\nnamespace m1une {\nnamespace math {\n\ntemplate <typename T>\n\
    constexpr T bit_ceil(T n) {\n    if (n <= 1) return 1;\n    if constexpr (std::is_integral_v<T>\
    \ && !std::is_same_v<T, bool>) {\n        using U = std::make_unsigned_t<T>;\n\
    \        return static_cast<T>(std::bit_ceil(static_cast<U>(n)));\n    }\n   \
    \ // Preserve support for integer-like types with custom shift operators.\n  \
    \  T x = 1;\n    while (x < n) x <<= 1;\n    return x;\n}\n\n}  // namespace math\n\
    }  // namespace m1une\n\n\n#line 13 \"ds/segtree/lazy_segtree.hpp\"\n\nnamespace\
    \ m1une {\nnamespace ds {\n\n// A highly generic Lazy Segment Tree utilizing C++20\
    \ Concepts for type safety.\n// It operates on any Acted Monoid structure satisfying\
    \ the `m1une::acted_monoid::IsActedMonoid` concept.\ntemplate <m1une::acted_monoid::IsActedMonoid\
    \ ActedMonoid>\nstruct LazySegtree {\n    using T = typename ActedMonoid::value_type;\n\
    \    using F = typename ActedMonoid::operator_type;\n\n   private:\n    int _n,\
    \ _size, _log;\n    std::vector<T> _d;\n    std::vector<F> _lz;\n    // Only internal\
    \ nodes have pending updates. Tags need no equality test.\n    std::vector<unsigned\
    \ char> _pending;\n\n    // Recalculates the value of the node k from its children.\n\
    \    void update(int k) {\n        _d[k] = ActedMonoid::op(_d[2 * k], _d[2 * k\
    \ + 1]);\n    }\n\n    static T mapping_at(const F& f, const T& value, long long\
    \ ord) {\n        if constexpr (requires(F g, T x, long long i) { ActedMonoid::mapping(g,\
    \ x, i); }) {\n            return ActedMonoid::mapping(f, value, ord);\n     \
    \   } else {\n            return ActedMonoid::mapping(f, value);\n        }\n\
    \    }\n\n    static F shift_operator(const F& f, long long ord) {\n        if\
    \ constexpr (requires(F g, long long i) { ActedMonoid::op_shift(g, i); }) {\n\
    \            return ActedMonoid::op_shift(f, ord);\n        } else {\n       \
    \     return f;\n        }\n    }\n\n    int node_length(int k) const {\n    \
    \    int level = std::bit_width((unsigned int)k) - 1;\n        return _size >>\
    \ level;\n    }\n\n    int node_left(int k) const {\n        int level = std::bit_width((unsigned\
    \ int)k) - 1;\n        int len = _size >> level;\n        return (k - (1 << level))\
    \ * len;\n    }\n\n    // Applies the operator f to the node k and updates its\
    \ lazy tag if it's an internal node.\n    void all_apply(int k, F f) {\n     \
    \   _d[k] = mapping_at(f, _d[k], 0);\n        if (k < _size) {\n            _lz[k]\
    \ = ActedMonoid::op_comp(f, _lz[k]);\n            _pending[k] = 1;\n        }\n\
    \    }\n\n    // Propagates the lazy tag of the node k down to its children.\n\
    \    void push(int k) {\n        if (!_pending[k]) return;\n        _pending[k]\
    \ = 0;\n        all_apply(2 * k, _lz[k]);\n        all_apply(2 * k + 1, shift_operator(_lz[k],\
    \ node_length(k) / 2));\n        _lz[k] = ActedMonoid::op_id();\n    }\n\n   \
    \ // Visit the maximal aligned blocks inside [l, r) from the chosen end.\n   \
    \ // Only the first failing block needs a descent.\n    template <bool Reverse,\
    \ class Pred>\n    int bounded_search(int l, int r, Pred f) {\n        assert(0\
    \ <= l && l <= r && r <= _n);\n        T product = ActedMonoid::id();\n      \
    \  assert(f(product));\n        auto accept = [&](int node) {\n            T next\
    \ = Reverse ? ActedMonoid::op(_d[node], product) : ActedMonoid::op(product, _d[node]);\n\
    \            if (!f(next)) return false;\n            product = std::move(next);\n\
    \            return true;\n        };\n        l += _size;\n        r += _size;\n\
    \        if (l == r) return l - _size;\n        // Fully covered nodes are current\
    \ once both boundary paths are pushed.\n        for (int i = _log; i >= 1; --i)\
    \ {\n            if (((l >> i) << i) != l) push(l >> i);\n            if (((r\
    \ >> i) << i) != r) push((r - 1) >> i);\n        }\n        while (l < r) {\n\
    \            const unsigned end = Reverse ? r : l;\n            const int height\
    \ = std::min(std::countr_zero(end), int(std::bit_width(unsigned(r - l))) - 1);\n\
    \            int node = int(end >> height) - int(Reverse);\n            if (!accept(node))\
    \ {\n                while (node < _size) {\n                    push(node);\n\
    \                    node = node * 2 + int(Reverse);\n                    if (accept(node))\
    \ node += Reverse ? -1 : 1;\n                }\n                return node -\
    \ _size + int(Reverse);\n            }\n            if constexpr (Reverse) r -=\
    \ 1 << height;\n            else l += 1 << height;\n        }\n        return\
    \ l - _size;\n    }\n\n   public:\n    // Constructs an empty lazy segment tree.\n\
    \    LazySegtree() : LazySegtree(0) {}\n\n    // Constructs a lazy segment tree\
    \ of size `n`, initialized with the identity element.\n    explicit LazySegtree(int\
    \ n) : _n(n) {\n        assert(n >= 0);\n        _size = m1une::math::bit_ceil((unsigned\
    \ int)(_n));\n        _log = std::countr_zero(unsigned(_size));\n        _d.assign(2\
    \ * _size, ActedMonoid::id());\n        _lz.assign(_size, ActedMonoid::op_id());\n\
    \        _pending.assign(_size, 0);\n    }\n\n    // Constructs a lazy segment\
    \ tree from an existing vector.\n    explicit LazySegtree(const std::vector<T>&\
    \ v) : LazySegtree(int(v.size())) {\n        for (int i = 0; i < _n; i++) _d[_size\
    \ + i] = v[i];\n        for (int i = _size - 1; i >= 1; i--) update(i);\n    }\n\
    \    explicit LazySegtree(std::vector<T>&& v) : LazySegtree(int(v.size())) {\n\
    \        for (int i = 0; i < _n; i++) _d[_size + i] = std::move(v[i]);\n     \
    \   for (int i = _size - 1; i >= 1; i--) update(i);\n    }\n\n    // Constructs\
    \ a lazy segment tree from a vector of a different type U.\n    // It automatically\
    \ adapts to the Monoid's initialization requirements:\n    // 1. ActedMonoid::make(val)\
    \ if it exists.\n    // 2. ActedMonoid::make(val, index) if the monoid requires\
    \ global indices.\n    // 3. static_cast<T>(val) as a fallback for simple monoids.\n\
    \    template <typename U>\n    requires (!std::same_as<U, T>) && (\n        requires(U\
    \ x) { ActedMonoid::make(x); } ||\n        requires(U x, int i) { ActedMonoid::make(x,\
    \ i); } ||\n        std::convertible_to<U, T>\n    )\n    explicit LazySegtree(const\
    \ std::vector<U>& v) : LazySegtree(int(v.size())) {\n        for (int i = 0; i\
    \ < _n; i++) {\n            if constexpr (requires(U x) { ActedMonoid::make(x);\
    \ }) {\n                _d[_size + i] = ActedMonoid::make(v[i]);\n           \
    \ } else if constexpr (requires(U x, int idx) { ActedMonoid::make(x, idx); })\
    \ {\n                _d[_size + i] = ActedMonoid::make(v[i], i);\n           \
    \ } else {\n                _d[_size + i] = static_cast<T>(v[i]);\n          \
    \  }\n        }\n        for (int i = _size - 1; i >= 1; i--) update(i);\n   \
    \ }\n\n    // Returns the number of elements.\n    int size() const {\n      \
    \  return _n;\n    }\n\n    // Returns whether the tree is empty.\n    bool empty()\
    \ const {\n        return _n == 0;\n    }\n\n    // Assigns x to the p-th element.\n\
    \    void set(int p, T x) {\n        assert(0 <= p && p < _n);\n        p += _size;\n\
    \        for (int i = _log; i >= 1; i--) push(p >> i);\n        _d[p] = x;\n \
    \       for (int i = 1; i <= _log; i++) update(p >> i);\n    }\n\n    // Returns\
    \ the value of the p-th element.\n    T get(int p) {\n        assert(0 <= p &&\
    \ p < _n);\n        p += _size;\n        for (int i = _log; i >= 1; i--) push(p\
    \ >> i);\n        return _d[p];\n    }\n\n    // Returns the value of the p-th\
    \ element.\n    T operator[](int p) {\n        return get(p);\n    }\n\n    //\
    \ Returns the product (result of the monoid operation) in the range [l, r).\n\
    \    T prod(int l, int r) {\n        assert(0 <= l && l <= r && r <= _n);\n  \
    \      if (l == r) return ActedMonoid::id();\n\n        l += _size;\n        r\
    \ += _size;\n\n        for (int i = _log; i >= 1; i--) {\n            if (((l\
    \ >> i) << i) != l) push(l >> i);\n            if (((r >> i) << i) != r) push((r\
    \ - 1) >> i);\n        }\n\n        T sml = ActedMonoid::id(), smr = ActedMonoid::id();\n\
    \        while (l < r) {\n            if (l & 1) sml = ActedMonoid::op(sml, _d[l++]);\n\
    \            if (r & 1) smr = ActedMonoid::op(_d[--r], smr);\n            l >>=\
    \ 1;\n            r >>= 1;\n        }\n\n        return ActedMonoid::op(sml, smr);\n\
    \    }\n\n    // Returns the product of the entire array.\n    T all_prod() const\
    \ {\n        return _d[1];\n    }\n\n    // Returns all elements as a vector.\n\
    \    std::vector<T> to_vector() {\n        for (int k = 1; k < _size; k++) push(k);\n\
    \        std::vector<T> res;\n        res.reserve(_n);\n        for (int i = 0;\
    \ i < _n; i++) res.push_back(_d[_size + i]);\n        return res;\n    }\n\n \
    \   // Returns the elements in the range [l, r) as a vector.\n    std::vector<T>\
    \ to_vector(int l, int r) {\n        assert(0 <= l && l <= r && r <= _n);\n  \
    \      std::vector<T> res;\n        res.reserve(r - l);\n        for (int i =\
    \ l; i < r; i++) res.push_back(get(i));\n        return res;\n    }\n\n    //\
    \ Applies the operator f to the p-th element.\n    void apply(int p, F f) {\n\
    \        assert(0 <= p && p < _n);\n        p += _size;\n        for (int i =\
    \ _log; i >= 1; i--) push(p >> i);\n        _d[p] = mapping_at(f, _d[p], 0);\n\
    \        for (int i = 1; i <= _log; i++) update(p >> i);\n    }\n\n    // Applies\
    \ the operator f to all elements in the range [l, r).\n    void apply(int l, int\
    \ r, F f) {\n        assert(0 <= l && l <= r && r <= _n);\n        if (l == r)\
    \ return;\n\n        int base_l = l;\n        l += _size;\n        r += _size;\n\
    \n        for (int i = _log; i >= 1; i--) {\n            if (((l >> i) << i) !=\
    \ l) push(l >> i);\n            if (((r >> i) << i) != r) push((r - 1) >> i);\n\
    \        }\n\n        {\n            int l2 = l, r2 = r;\n            while (l\
    \ < r) {\n                if (l & 1) {\n                    all_apply(l, shift_operator(f,\
    \ node_left(l) - base_l));\n                    l++;\n                }\n    \
    \            if (r & 1) {\n                    --r;\n                    all_apply(r,\
    \ shift_operator(f, node_left(r) - base_l));\n                }\n            \
    \    l >>= 1;\n                r >>= 1;\n            }\n            l = l2;\n\
    \            r = r2;\n        }\n\n        for (int i = 1; i <= _log; i++) {\n\
    \            if (((l >> i) << i) != l) update(l >> i);\n            if (((r >>\
    \ i) << i) != r) update((r - 1) >> i);\n        }\n    }\n\n    template <class\
    \ Pred>\n    int max_right(int l, int r, Pred f) {\n        return bounded_search<false>(l,\
    \ r, std::move(f));\n    }\n\n    template <class Pred>\n    int min_left(int\
    \ l, int r, Pred f) {\n        return bounded_search<true>(l, r, std::move(f));\n\
    \    }\n\n    // Finds the largest r such that g(prod(l, r)) is true.\n    template\
    \ <class F_pred>\n    int max_right(int l, F_pred g) {\n        assert(0 <= l\
    \ && l <= _n);\n        assert(g(ActedMonoid::id()));\n        if (l == _n) return\
    \ _n;\n        l += _size;\n        for (int i = _log; i >= 1; i--) push(l >>\
    \ i);\n        T sm = ActedMonoid::id();\n        do {\n            l >>= std::countr_zero(unsigned(l));\n\
    \            if (!g(ActedMonoid::op(sm, _d[l]))) {\n                while (l <\
    \ _size) {\n                    push(l);\n                    l = (2 * l);\n \
    \                   if (g(ActedMonoid::op(sm, _d[l]))) {\n                   \
    \     sm = ActedMonoid::op(sm, _d[l]);\n                        l++;\n       \
    \             }\n                }\n                return l - _size;\n      \
    \      }\n            sm = ActedMonoid::op(sm, _d[l]);\n            l++;\n   \
    \     } while ((l & -l) != l);\n        return _n;\n    }\n\n    // Finds the\
    \ smallest l such that g(prod(l, r)) is true.\n    template <class F_pred>\n \
    \   int min_left(int r, F_pred g) {\n        assert(0 <= r && r <= _n);\n    \
    \    assert(g(ActedMonoid::id()));\n        if (r == 0) return 0;\n        r +=\
    \ _size;\n        for (int i = _log; i >= 1; i--) push((r - 1) >> i);\n      \
    \  T sm = ActedMonoid::id();\n        do {\n            r--;\n            // An\
    \ all-ones index climbs to the root, never past it.\n            r >>= std::countr_one(unsigned(r));\n\
    \            if (r == 0) r = 1;\n            if (!g(ActedMonoid::op(_d[r], sm)))\
    \ {\n                while (r < _size) {\n                    push(r);\n     \
    \               r = (2 * r + 1);\n                    if (g(ActedMonoid::op(_d[r],\
    \ sm))) {\n                        sm = ActedMonoid::op(_d[r], sm);\n        \
    \                r--;\n                    }\n                }\n            \
    \    return r + 1 - _size;\n            }\n            sm = ActedMonoid::op(_d[r],\
    \ sm);\n        } while ((r & -r) != r);\n        return 0;\n    }\n};\n\n}  //\
    \ namespace ds\n}  // namespace m1une\n\n\n#line 13 \"graph/tree/common_interval_decomposition_tree.hpp\"\
    \n\nnamespace m1une::tree {\n\n// Strong intervals of a permutation, ordered by\
    \ inclusion.\nstruct CommonIntervalDecompositionTree {\n    enum class Kind {\
    \ Leaf, Increasing, Decreasing, Prime };\n\n    struct Node {\n        int l,\
    \ r;    // Positions [l, r).\n        int lo, hi;  // Values [lo, hi).\n     \
    \   Kind kind;\n        int parent = -1;\n        std::vector<int> children =\
    \ {};\n\n        bool is_linear() const { return kind != Kind::Prime; }\n    };\n\
    \n    int root = -1;\n    std::vector<Node> nodes;\n    std::vector<int> leaf;\n\
    \n    CommonIntervalDecompositionTree() = default;\n    explicit CommonIntervalDecompositionTree(const\
    \ std::vector<int>& p) {\n        build(p);\n    }\n\n    int size() const { return\
    \ int(nodes.size()); }\n    bool empty() const { return nodes.empty(); }\n\n \
    \   long long count_common_intervals() const {\n        long long total = 0;\n\
    \        for (const auto& node : nodes) {\n            const long long k = node.children.size();\n\
    \            total += k && node.is_linear() ? k * (k - 1) / 2 : 1;\n        }\n\
    \        return total;\n    }\n\n    // Emit an interval at its smallest enclosing\
    \ strong node.\n    template <class F>\n    void for_each_common_interval(F f)\
    \ const {\n        for (const auto& node : nodes) {\n            const auto& children\
    \ = node.children;\n            if (children.empty() || !node.is_linear()) {\n\
    \                f(node.l, node.r);\n                continue;\n            }\n\
    \            const int k = int(children.size());\n            for (int i = 0;\
    \ i < k; ++i) {\n                for (int j = i + 1; j < k; ++j) {\n         \
    \           f(nodes[children[i]].l, nodes[children[j]].r);\n                }\n\
    \            }\n        }\n    }\n\n    void build(const std::vector<int>& p)\
    \ {\n        assert(p.size() <= (1u << 29));\n        const int n = int(p.size());\n\
    \        root = -1;\n        nodes.clear();\n        leaf.resize(n);\n       \
    \ if (n == 0) return;\n        nodes.reserve(2 * n - 1);\n        std::vector<int>\
    \ starts(n);\n        for (int x : p) {\n            assert(0 <= x && x < n &&\
    \ !starts[x]);\n            starts[x] = 1;\n        }\n        std::iota(starts.begin(),\
    \ starts.end(), 0);\n        using AddMin = m1une::acted_monoid::RangeAddRangeMin<int>;\n\
    \        m1une::ds::LazySegtree<AddMin> score(std::move(starts));\n        std::vector<int>\
    \ maxima, minima, forest;\n        for (int i = 0; i < n; ++i) {\n           \
    \ // For l <= i, score[l] = l + max(p[l..i]) - min(p[l..i]).\n            // This\
    \ is at least i, with equality exactly for common intervals.\n            auto\
    \ update = [&](std::vector<int>& stack, bool maximum) {\n                while\
    \ (!stack.empty() && (p[stack.back()] < p[i]) == maximum) {\n                \
    \    const int j = stack.back();\n                    stack.pop_back();\n    \
    \                const int l = stack.empty() ? 0 : stack.back() + 1;\n       \
    \             score.apply(l, j + 1, maximum ? p[i] - p[j] : p[j] - p[i]);\n  \
    \              }\n                stack.push_back(i);\n            };\n      \
    \      update(maxima, true);\n            update(minima, false);\n           \
    \ int cur = leaf[i] = size();\n            nodes.push_back({i, i + 1, p[i], p[i]\
    \ + 1, Kind::Leaf});\n            while (!forest.empty()) {\n                const\
    \ int prev = forest.back();\n                Node& a = nodes[prev];\n        \
    \        const Node& b = nodes[cur];\n                if (a.hi == b.lo || b.hi\
    \ == a.lo) {\n                    // Flatten consecutive joins of the same direction.\n\
    \                    const Kind kind = a.hi == b.lo ? Kind::Increasing : Kind::Decreasing;\n\
    \                    forest.pop_back();\n                    const int lo = std::min(a.lo,\
    \ b.lo), hi = std::max(a.hi, b.hi);\n                    if (a.kind == kind) {\n\
    \                        a.r = b.r;\n                        a.lo = lo;\n    \
    \                    a.hi = hi;\n                        a.children.push_back(cur);\n\
    \                        nodes[cur].parent = prev;\n                        cur\
    \ = prev;\n                    } else {\n                        const int id\
    \ = size();\n                        nodes.push_back({a.l, b.r, lo, hi, kind,\
    \ -1, {prev, cur}});\n                        nodes[prev].parent = nodes[cur].parent\
    \ = id;\n                        cur = id;\n                    }\n          \
    \          continue;\n                }\n\n                // The shortest longer\
    \ common suffix must take whole blocks.\n                // A cut inside a block\
    \ would give a shorter common suffix.\n                const int l = score.min_left(b.l,\
    \ [i](int x) { return x > i; }) - 1;\n                if (l < 0) break;\n    \
    \            int first = int(forest.size());\n                int lo = b.lo, hi\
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
    \                cur = id;\n            }\n            forest.push_back(cur);\n\
    \        }\n        assert(forest.size() == 1);\n        root = forest.front();\n\
    \    }\n};\n\n// Independent snapshot. Gap i separates positions i and i + 1.\n\
    // The widest node owning a gap in [l, r - 1) is the LCA of the endpoint\n// leaves.\
    \ First and last ties identify the two outermost children touched.\nclass CommonIntervalIndex\
    \ {\n    int _n;\n    std::vector<std::pair<int, int>> _bounds;\n    m1une::ds::LinearRMQ<int>\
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
    \ m1une::tree\n\n\n"
  code: "#ifndef M1UNE_TREE_COMMON_INTERVAL_DECOMPOSITION_TREE_HPP\n#define M1UNE_TREE_COMMON_INTERVAL_DECOMPOSITION_TREE_HPP\
    \ 1\n\n#include <algorithm>\n#include <cassert>\n#include <numeric>\n#include\
    \ <utility>\n#include <vector>\n\n#include \"../../acted_monoid/range_add_range_min.hpp\"\
    \n#include \"../../ds/range_query/linear_rmq.hpp\"\n#include \"../../ds/segtree/lazy_segtree.hpp\"\
    \n\nnamespace m1une::tree {\n\n// Strong intervals of a permutation, ordered by\
    \ inclusion.\nstruct CommonIntervalDecompositionTree {\n    enum class Kind {\
    \ Leaf, Increasing, Decreasing, Prime };\n\n    struct Node {\n        int l,\
    \ r;    // Positions [l, r).\n        int lo, hi;  // Values [lo, hi).\n     \
    \   Kind kind;\n        int parent = -1;\n        std::vector<int> children =\
    \ {};\n\n        bool is_linear() const { return kind != Kind::Prime; }\n    };\n\
    \n    int root = -1;\n    std::vector<Node> nodes;\n    std::vector<int> leaf;\n\
    \n    CommonIntervalDecompositionTree() = default;\n    explicit CommonIntervalDecompositionTree(const\
    \ std::vector<int>& p) {\n        build(p);\n    }\n\n    int size() const { return\
    \ int(nodes.size()); }\n    bool empty() const { return nodes.empty(); }\n\n \
    \   long long count_common_intervals() const {\n        long long total = 0;\n\
    \        for (const auto& node : nodes) {\n            const long long k = node.children.size();\n\
    \            total += k && node.is_linear() ? k * (k - 1) / 2 : 1;\n        }\n\
    \        return total;\n    }\n\n    // Emit an interval at its smallest enclosing\
    \ strong node.\n    template <class F>\n    void for_each_common_interval(F f)\
    \ const {\n        for (const auto& node : nodes) {\n            const auto& children\
    \ = node.children;\n            if (children.empty() || !node.is_linear()) {\n\
    \                f(node.l, node.r);\n                continue;\n            }\n\
    \            const int k = int(children.size());\n            for (int i = 0;\
    \ i < k; ++i) {\n                for (int j = i + 1; j < k; ++j) {\n         \
    \           f(nodes[children[i]].l, nodes[children[j]].r);\n                }\n\
    \            }\n        }\n    }\n\n    void build(const std::vector<int>& p)\
    \ {\n        assert(p.size() <= (1u << 29));\n        const int n = int(p.size());\n\
    \        root = -1;\n        nodes.clear();\n        leaf.resize(n);\n       \
    \ if (n == 0) return;\n        nodes.reserve(2 * n - 1);\n        std::vector<int>\
    \ starts(n);\n        for (int x : p) {\n            assert(0 <= x && x < n &&\
    \ !starts[x]);\n            starts[x] = 1;\n        }\n        std::iota(starts.begin(),\
    \ starts.end(), 0);\n        using AddMin = m1une::acted_monoid::RangeAddRangeMin<int>;\n\
    \        m1une::ds::LazySegtree<AddMin> score(std::move(starts));\n        std::vector<int>\
    \ maxima, minima, forest;\n        for (int i = 0; i < n; ++i) {\n           \
    \ // For l <= i, score[l] = l + max(p[l..i]) - min(p[l..i]).\n            // This\
    \ is at least i, with equality exactly for common intervals.\n            auto\
    \ update = [&](std::vector<int>& stack, bool maximum) {\n                while\
    \ (!stack.empty() && (p[stack.back()] < p[i]) == maximum) {\n                \
    \    const int j = stack.back();\n                    stack.pop_back();\n    \
    \                const int l = stack.empty() ? 0 : stack.back() + 1;\n       \
    \             score.apply(l, j + 1, maximum ? p[i] - p[j] : p[j] - p[i]);\n  \
    \              }\n                stack.push_back(i);\n            };\n      \
    \      update(maxima, true);\n            update(minima, false);\n           \
    \ int cur = leaf[i] = size();\n            nodes.push_back({i, i + 1, p[i], p[i]\
    \ + 1, Kind::Leaf});\n            while (!forest.empty()) {\n                const\
    \ int prev = forest.back();\n                Node& a = nodes[prev];\n        \
    \        const Node& b = nodes[cur];\n                if (a.hi == b.lo || b.hi\
    \ == a.lo) {\n                    // Flatten consecutive joins of the same direction.\n\
    \                    const Kind kind = a.hi == b.lo ? Kind::Increasing : Kind::Decreasing;\n\
    \                    forest.pop_back();\n                    const int lo = std::min(a.lo,\
    \ b.lo), hi = std::max(a.hi, b.hi);\n                    if (a.kind == kind) {\n\
    \                        a.r = b.r;\n                        a.lo = lo;\n    \
    \                    a.hi = hi;\n                        a.children.push_back(cur);\n\
    \                        nodes[cur].parent = prev;\n                        cur\
    \ = prev;\n                    } else {\n                        const int id\
    \ = size();\n                        nodes.push_back({a.l, b.r, lo, hi, kind,\
    \ -1, {prev, cur}});\n                        nodes[prev].parent = nodes[cur].parent\
    \ = id;\n                        cur = id;\n                    }\n          \
    \          continue;\n                }\n\n                // The shortest longer\
    \ common suffix must take whole blocks.\n                // A cut inside a block\
    \ would give a shorter common suffix.\n                const int l = score.min_left(b.l,\
    \ [i](int x) { return x > i; }) - 1;\n                if (l < 0) break;\n    \
    \            int first = int(forest.size());\n                int lo = b.lo, hi\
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
    \                cur = id;\n            }\n            forest.push_back(cur);\n\
    \        }\n        assert(forest.size() == 1);\n        root = forest.front();\n\
    \    }\n};\n\n// Independent snapshot. Gap i separates positions i and i + 1.\n\
    // The widest node owning a gap in [l, r - 1) is the LCA of the endpoint\n// leaves.\
    \ First and last ties identify the two outermost children touched.\nclass CommonIntervalIndex\
    \ {\n    int _n;\n    std::vector<std::pair<int, int>> _bounds;\n    m1une::ds::LinearRMQ<int>\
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
    \ m1une::tree\n\n#endif  // M1UNE_TREE_COMMON_INTERVAL_DECOMPOSITION_TREE_HPP\n"
  dependsOn:
  - acted_monoid/range_add_range_min.hpp
  - ds/range_query/linear_rmq.hpp
  - ds/segtree/lazy_segtree.hpp
  - acted_monoid/concept.hpp
  - math/bit_ceil.hpp
  isVerificationFile: false
  path: graph/tree/common_interval_decomposition_tree.hpp
  requiredBy:
  - graph/all.hpp
  - graph/tree/all.hpp
  timestamp: '2026-12-24 02:09:52+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/graph/range_edge_graph.test.cpp
  - verify/graph/tree/tree_algorithms.test.cpp
  - verify/graph/tree/common_interval_decomposition_tree.test.cpp
  - verify/graph/graph_algorithms.test.cpp
documentation_of: graph/tree/common_interval_decomposition_tree.hpp
layout: document
title: Common Interval Decomposition Tree
---

## Overview

`m1une::tree::CommonIntervalDecompositionTree` represents a permutation
by the inclusion tree of its strong common intervals. Use it to process
all consecutive-position segments whose values also form a consecutive
set, even when there are quadratically many such segments.

A common interval is **strong** if every other common interval is disjoint
from it, contains it, or is contained in it. Every singleton is strong.
For example, in `[0, 2, 1, 3]` the segment `[1, 3)` is strong. The common
interval `[0, 3)` overlaps `[1, 4)` and is represented by joining children
of the root.

## Requirements and output

The input must be a permutation of `[0, N)` with `N <= 2^29`. The empty
permutation is allowed. Treat the following public members as read-only.

| Member | Meaning |
| --- | --- |
| `int root` | Root node ID, or `-1` for an empty tree. |
| `std::vector<Node> nodes` | Nodes indexed by ID. Use child links to traverse the tree. |
| `std::vector<int> leaf` | `leaf[i]` is the ID for position `i`. |
| `int Node::l`, `int Node::r` | Half-open position interval `[l, r)`. |
| `int Node::lo`, `int Node::hi` | Half-open value interval `[lo, hi)`. |
| `int Node::parent` | Parent ID, or `-1` at the root. |
| `std::vector<int> Node::children` | Child IDs in increasing position order. |
| `Kind Node::kind` | `Kind::Leaf`, `Kind::Increasing`, `Kind::Decreasing` or `Kind::Prime`. |

At increasing and decreasing nodes the value intervals of consecutive
children touch in the indicated direction. Any nonempty run of children
forms a common interval. At a prime node only a single child or all
children together can form a common interval. These rules also describe
all common intervals recursively.

## Methods

| Method | Description | Time |
| --- | --- | --- |
| `CommonIntervalDecompositionTree()` | Creates an empty tree. | $O(1)$ |
| `explicit CommonIntervalDecompositionTree(const std::vector<int>& p)` | Builds from a permutation. | $O(N\log N)$ |
| `void build(const std::vector<int>& p)` | Replaces the tree, invalidating earlier IDs and references. | $O(N_{old}+N\log N)$ |
| `int size() const` | Returns the number of nodes, at most `2*N-1` for nonempty input. | $O(1)$ |
| `bool empty() const` | Tests whether the tree has no nodes. | $O(1)$ |
| `long long count_common_intervals() const` | Counts all nonempty common intervals, including singletons. | $O(N)$ |
| `template <class F> void for_each_common_interval(F f) const` | Calls `f(l, r)` exactly once per nonempty common interval `[l, r)`. | $O(M)$ for $M$ intervals and constant-time callbacks |
| `bool Node::is_linear() const` | True for leaves and both monotone kinds. | $O(1)$ |

Construction uses $O(N)$ space. During a sweep ending at position `i`,
two monotone stacks maintain changes to the maximum and minimum for each
possible start `l`. A lazy segment tree stores `l + max - min`. The value
equals `i` exactly for a common interval. Searching for the rightmost such
start before the current block finds the shortest larger common suffix.
The implementation merges blocks iteratively, including on deep trees.

## Counting and querying intervals

Each leaf contributes one interval. A prime node contributes only its full
interval. A monotone node with $k$ children contributes $k(k-1)/2$ runs
of at least two children. Each interval appears at its smallest enclosing
strong node. Enumeration uses constant extra space. The order is unspecified
and the output can be quadratic.

Construct `m1une::tree::CommonIntervalIndex` only for repeated queries.
It owns an independent snapshot that stays valid after rebuilding or
destroying the source tree. Its indices refer to positions in the input
permutation, and `size()` gives the permutation length.

| Method | Description | Time |
| --- | --- | --- |
| `explicit CommonIntervalIndex(const CommonIntervalDecompositionTree& tree)` | Builds the index using $O(N)$ extra space. | $O(N)$ |
| `int size() const` | Returns the number of original positions. | $O(1)$ |
| `bool is_common_interval(int l, int r) const` | Tests `[l, r)`. Empty intervals return `false`. | $O(1)$ |
| `std::pair<int, int> min_common_interval(int l, int r) const` | Returns the unique smallest common interval containing `[l, r)`. Requires `0 <= l < r <= size()`. | $O(1)$ |

For each gap between adjacent leaves, store the length of their lowest
common ancestor. The largest such length inside the query identifies the
smallest enclosing strong node. Two [linear RMQs](https://m1une.github.io/m1une_library/ds/range_query/linear_rmq.hpp)
on negated lengths, one in each direction, find the first and last gaps
with that length. For a monotone node take the run of children between
the two outer boundaries. For a prime node take the entire node.

## Example

<!-- verify-run -->
```cpp
#include "graph/tree/common_interval_decomposition_tree.hpp"
#include <cassert>

int main() {
    using Tree = m1une::tree::CommonIntervalDecompositionTree;
    Tree t({0, 2, 1, 3});
    const auto& root = t.nodes[t.root];
    assert(root.kind == Tree::Kind::Increasing && root.children.size() == 3);
    const auto& mid = t.nodes[root.children[1]];
    assert(mid.l == 1 && mid.r == 3 && mid.kind == Tree::Kind::Decreasing);
    assert(mid.children[0] == t.leaf[1]);
    assert(t.count_common_intervals() == 8);
    int count = 0;
    t.for_each_common_interval([&](int l, int r) { count += r - l >= 2; });
    assert(count == 4);
    m1une::tree::CommonIntervalIndex index(t);
    assert(index.is_common_interval(0, 3));
    assert(!index.is_common_interval(0, 2));
    auto [l, r] = index.min_common_interval(0, 2);
    assert(l == 0 && r == 3);
}
```
