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
    path: graph/tree/common_interval_decomposition_tree.hpp
    title: Common Interval Decomposition Tree
  - icon: ':heavy_check_mark:'
    path: math/bit_ceil.hpp
    title: Bit Ceil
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
    PROBLEM: https://judge.yosupo.jp/problem/common_interval_decomposition_tree
    links:
    - https://judge.yosupo.jp/problem/common_interval_decomposition_tree
  bundledCode: "#line 1 \"verify/graph/tree/common_interval_decomposition_tree.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/common_interval_decomposition_tree\"\
    \n\n#line 1 \"graph/tree/common_interval_decomposition_tree.hpp\"\n\n\n\n#include\
    \ <algorithm>\n#include <cassert>\n#include <numeric>\n#include <utility>\n#include\
    \ <vector>\n\n#line 1 \"acted_monoid/range_add_range_min.hpp\"\n\n\n\n#line 5\
    \ \"acted_monoid/range_add_range_min.hpp\"\n#include <limits>\n\nnamespace m1une\
    \ {\nnamespace acted_monoid {\n\ntemplate <typename T, T Id = std::numeric_limits<T>::max()>\n\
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
    \ m1une::tree\n\n\n#line 1 \"utilities/fast_io.hpp\"\n\n\n\n#line 5 \"utilities/fast_io.hpp\"\
    \n#include <array>\n#include <cerrno>\n#include <charconv>\n#include <cstddef>\n\
    #include <cstdio>\n#include <cstdlib>\n#include <cstdint>\n#include <cstring>\n\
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
    \ m1une\n\n\n#line 5 \"verify/graph/tree/common_interval_decomposition_tree.test.cpp\"\
    \n\n#line 9 \"verify/graph/tree/common_interval_decomposition_tree.test.cpp\"\n\
    #include <random>\n#line 12 \"verify/graph/tree/common_interval_decomposition_tree.test.cpp\"\
    \n\nusing Tree = m1une::tree::CommonIntervalDecompositionTree;\n\nvoid check(const\
    \ std::vector<int>& p) {\n    const int n = int(p.size());\n    Tree tree(p);\n\
    \    assert(tree.root >= 0 && tree.size() <= 2 * n - 1);\n    std::vector<std::pair<int,\
    \ int>> intervals;\n    for (int l = 0; l < n; ++l) {\n        int lo = n, hi\
    \ = -1;\n        for (int r = l; r < n; ++r) {\n            lo = std::min(lo,\
    \ p[r]);\n            hi = std::max(hi, p[r]);\n            if (hi - lo == r -\
    \ l) intervals.emplace_back(l, r + 1);\n        }\n    }\n    assert(tree.count_common_intervals()\
    \ == static_cast<long long>(intervals.size()));\n    std::vector<std::pair<int,\
    \ int>> listed;\n    tree.for_each_common_interval([&](int l, int r) { listed.emplace_back(l,\
    \ r); });\n    std::sort(listed.begin(), listed.end());\n    assert(listed ==\
    \ intervals);\n    m1une::tree::CommonIntervalIndex index(tree);\n    assert(index.size()\
    \ == n);\n    for (int l = 0; l < n; ++l) {\n        assert(!index.is_common_interval(l,\
    \ l));\n        for (int r = l + 1; r <= n; ++r) {\n            std::pair<int,\
    \ int> best{0, n};\n            for (auto [a, b] : intervals) {\n            \
    \    if (a <= l && r <= b && b - a < best.second - best.first) best = {a, b};\n\
    \            }\n            assert(index.min_common_interval(l, r) == best);\n\
    \            assert(index.is_common_interval(l, r) == (best == std::pair(l, r)));\n\
    \        }\n    }\n    std::vector<std::pair<int, int>> strong, actual;\n    for\
    \ (auto [l, r] : intervals) {\n        bool ok = true;\n        for (auto [a,\
    \ b] : intervals) {\n            if ((a < l && l < b && b < r) || (l < a && a\
    \ < r && r < b)) ok = false;\n        }\n        if (ok) strong.emplace_back(l,\
    \ r);\n    }\n    for (int i = 0; i < tree.size(); ++i) {\n        const auto&\
    \ v = tree.nodes[i];\n        actual.emplace_back(v.l, v.r);\n        assert((v.parent\
    \ == -1) == (tree.root == i));\n        const auto [lo, hi] = std::minmax_element(p.begin()\
    \ + v.l, p.begin() + v.r);\n        assert(*lo == v.lo && *hi + 1 == v.hi);\n\
    \        if (v.r - v.l == 1) {\n            assert(v.kind == Tree::Kind::Leaf\
    \ && v.children.empty() && tree.leaf[v.l] == i);\n            continue;\n    \
    \    }\n        int pos = v.l, last = -1;\n        bool inc = true, dec = true;\n\
    \        for (int x : v.children) {\n            const auto& child = tree.nodes[x];\n\
    \            assert(child.l == pos && child.parent == i);\n            if (last\
    \ != -1) {\n                inc &= tree.nodes[last].hi == child.lo;\n        \
    \        dec &= tree.nodes[last].lo == child.hi;\n            }\n            last\
    \ = x;\n            pos = child.r;\n        }\n        assert(pos == v.r && v.children.size()\
    \ >= 2);\n        assert(v.kind == (inc ? Tree::Kind::Increasing : dec ? Tree::Kind::Decreasing\
    \ : Tree::Kind::Prime));\n    }\n    std::sort(actual.begin(), actual.end());\n\
    \    assert(actual == strong);\n}\n\nint main() {\n    Tree empty;\n    empty.build({0});\n\
    \    m1une::tree::CommonIntervalIndex snapshot(empty);\n    empty.build({});\n\
    \    assert(snapshot.is_common_interval(0, 1));\n    assert(!m1une::tree::CommonIntervalIndex(empty).is_common_interval(0,\
    \ 0));\n    assert(empty.empty() && empty.root == -1 && empty.leaf.empty());\n\
    \    std::mt19937 rng(9124);\n    for (int n = 1; n <= 16; ++n) {\n        std::vector<int>\
    \ p(n);\n        std::iota(p.begin(), p.end(), 0);\n        if (n <= 6) {\n  \
    \          do { check(p); } while (std::next_permutation(p.begin(), p.end()));\n\
    \        } else {\n            for (int k = 0; k < 60; ++k) {\n              \
    \  std::shuffle(p.begin(), p.end(), rng);\n                check(p);\n       \
    \     }\n        }\n    }\n    m1une::utilities::FastInput in;\n    m1une::utilities::FastOutput\
    \ out;\n    int n;\n    if (!in.read(n)) return 0;\n    std::vector<int> p(n);\n\
    \    in.read(p);\n    Tree tree(p);\n    if (n >= 100000 && std::is_sorted(p.begin(),\
    \ p.end())) {\n        assert(tree.count_common_intervals() == 1LL * n * (n +\
    \ 1) / 2);\n    }\n    out.println(tree.size());\n    std::vector<std::pair<int,\
    \ int>> stack;\n    stack.emplace_back(tree.root, -1);\n    int next = 0;\n  \
    \  while (!stack.empty()) {\n        auto [id, parent] = stack.back();\n     \
    \   stack.pop_back();\n        const auto& node = tree.nodes[id];\n        out.println(parent,\
    \ node.l, node.r - 1, node.is_linear() ? \"linear\" : \"prime\");\n        for\
    \ (auto it = node.children.rbegin(); it != node.children.rend(); ++it) {\n   \
    \         stack.emplace_back(*it, next);\n        }\n        ++next;\n    }\n\
    }\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/common_interval_decomposition_tree\"\
    \n\n#include \"../../../graph/tree/common_interval_decomposition_tree.hpp\"\n\
    #include \"../../../utilities/fast_io.hpp\"\n\n#include <algorithm>\n#include\
    \ <cassert>\n#include <numeric>\n#include <random>\n#include <utility>\n#include\
    \ <vector>\n\nusing Tree = m1une::tree::CommonIntervalDecompositionTree;\n\nvoid\
    \ check(const std::vector<int>& p) {\n    const int n = int(p.size());\n    Tree\
    \ tree(p);\n    assert(tree.root >= 0 && tree.size() <= 2 * n - 1);\n    std::vector<std::pair<int,\
    \ int>> intervals;\n    for (int l = 0; l < n; ++l) {\n        int lo = n, hi\
    \ = -1;\n        for (int r = l; r < n; ++r) {\n            lo = std::min(lo,\
    \ p[r]);\n            hi = std::max(hi, p[r]);\n            if (hi - lo == r -\
    \ l) intervals.emplace_back(l, r + 1);\n        }\n    }\n    assert(tree.count_common_intervals()\
    \ == static_cast<long long>(intervals.size()));\n    std::vector<std::pair<int,\
    \ int>> listed;\n    tree.for_each_common_interval([&](int l, int r) { listed.emplace_back(l,\
    \ r); });\n    std::sort(listed.begin(), listed.end());\n    assert(listed ==\
    \ intervals);\n    m1une::tree::CommonIntervalIndex index(tree);\n    assert(index.size()\
    \ == n);\n    for (int l = 0; l < n; ++l) {\n        assert(!index.is_common_interval(l,\
    \ l));\n        for (int r = l + 1; r <= n; ++r) {\n            std::pair<int,\
    \ int> best{0, n};\n            for (auto [a, b] : intervals) {\n            \
    \    if (a <= l && r <= b && b - a < best.second - best.first) best = {a, b};\n\
    \            }\n            assert(index.min_common_interval(l, r) == best);\n\
    \            assert(index.is_common_interval(l, r) == (best == std::pair(l, r)));\n\
    \        }\n    }\n    std::vector<std::pair<int, int>> strong, actual;\n    for\
    \ (auto [l, r] : intervals) {\n        bool ok = true;\n        for (auto [a,\
    \ b] : intervals) {\n            if ((a < l && l < b && b < r) || (l < a && a\
    \ < r && r < b)) ok = false;\n        }\n        if (ok) strong.emplace_back(l,\
    \ r);\n    }\n    for (int i = 0; i < tree.size(); ++i) {\n        const auto&\
    \ v = tree.nodes[i];\n        actual.emplace_back(v.l, v.r);\n        assert((v.parent\
    \ == -1) == (tree.root == i));\n        const auto [lo, hi] = std::minmax_element(p.begin()\
    \ + v.l, p.begin() + v.r);\n        assert(*lo == v.lo && *hi + 1 == v.hi);\n\
    \        if (v.r - v.l == 1) {\n            assert(v.kind == Tree::Kind::Leaf\
    \ && v.children.empty() && tree.leaf[v.l] == i);\n            continue;\n    \
    \    }\n        int pos = v.l, last = -1;\n        bool inc = true, dec = true;\n\
    \        for (int x : v.children) {\n            const auto& child = tree.nodes[x];\n\
    \            assert(child.l == pos && child.parent == i);\n            if (last\
    \ != -1) {\n                inc &= tree.nodes[last].hi == child.lo;\n        \
    \        dec &= tree.nodes[last].lo == child.hi;\n            }\n            last\
    \ = x;\n            pos = child.r;\n        }\n        assert(pos == v.r && v.children.size()\
    \ >= 2);\n        assert(v.kind == (inc ? Tree::Kind::Increasing : dec ? Tree::Kind::Decreasing\
    \ : Tree::Kind::Prime));\n    }\n    std::sort(actual.begin(), actual.end());\n\
    \    assert(actual == strong);\n}\n\nint main() {\n    Tree empty;\n    empty.build({0});\n\
    \    m1une::tree::CommonIntervalIndex snapshot(empty);\n    empty.build({});\n\
    \    assert(snapshot.is_common_interval(0, 1));\n    assert(!m1une::tree::CommonIntervalIndex(empty).is_common_interval(0,\
    \ 0));\n    assert(empty.empty() && empty.root == -1 && empty.leaf.empty());\n\
    \    std::mt19937 rng(9124);\n    for (int n = 1; n <= 16; ++n) {\n        std::vector<int>\
    \ p(n);\n        std::iota(p.begin(), p.end(), 0);\n        if (n <= 6) {\n  \
    \          do { check(p); } while (std::next_permutation(p.begin(), p.end()));\n\
    \        } else {\n            for (int k = 0; k < 60; ++k) {\n              \
    \  std::shuffle(p.begin(), p.end(), rng);\n                check(p);\n       \
    \     }\n        }\n    }\n    m1une::utilities::FastInput in;\n    m1une::utilities::FastOutput\
    \ out;\n    int n;\n    if (!in.read(n)) return 0;\n    std::vector<int> p(n);\n\
    \    in.read(p);\n    Tree tree(p);\n    if (n >= 100000 && std::is_sorted(p.begin(),\
    \ p.end())) {\n        assert(tree.count_common_intervals() == 1LL * n * (n +\
    \ 1) / 2);\n    }\n    out.println(tree.size());\n    std::vector<std::pair<int,\
    \ int>> stack;\n    stack.emplace_back(tree.root, -1);\n    int next = 0;\n  \
    \  while (!stack.empty()) {\n        auto [id, parent] = stack.back();\n     \
    \   stack.pop_back();\n        const auto& node = tree.nodes[id];\n        out.println(parent,\
    \ node.l, node.r - 1, node.is_linear() ? \"linear\" : \"prime\");\n        for\
    \ (auto it = node.children.rbegin(); it != node.children.rend(); ++it) {\n   \
    \         stack.emplace_back(*it, next);\n        }\n        ++next;\n    }\n\
    }\n"
  dependsOn:
  - graph/tree/common_interval_decomposition_tree.hpp
  - acted_monoid/range_add_range_min.hpp
  - ds/range_query/linear_rmq.hpp
  - ds/segtree/lazy_segtree.hpp
  - acted_monoid/concept.hpp
  - math/bit_ceil.hpp
  - utilities/fast_io.hpp
  isVerificationFile: true
  path: verify/graph/tree/common_interval_decomposition_tree.test.cpp
  requiredBy: []
  timestamp: '2026-12-24 16:05:29+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/graph/tree/common_interval_decomposition_tree.test.cpp
layout: document
redirect_from:
- /verify/verify/graph/tree/common_interval_decomposition_tree.test.cpp
- /verify/verify/graph/tree/common_interval_decomposition_tree.test.cpp.html
title: verify/graph/tree/common_interval_decomposition_tree.test.cpp
---
