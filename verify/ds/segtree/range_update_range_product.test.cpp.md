---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: acted_monoid/concept.hpp
    title: Acted Monoid Concept
  - icon: ':heavy_check_mark:'
    path: acted_monoid/concept.hpp
    title: Acted Monoid Concept
  - icon: ':heavy_check_mark:'
    path: acted_monoid/range_update_range_product.hpp
    title: Range Update Range Product
  - icon: ':heavy_check_mark:'
    path: ds/segtree/lazy_segtree.hpp
    title: Lazy Segment Tree
  - icon: ':heavy_check_mark:'
    path: math/bit_ceil.hpp
    title: Bit Ceil
  - icon: ':heavy_check_mark:'
    path: math/modint.hpp
    title: ModInt
  - icon: ':heavy_check_mark:'
    path: monoid/concept.hpp
    title: Monoid Concept
  - icon: ':heavy_check_mark:'
    path: monoid/concept.hpp
    title: Monoid Concept
  - icon: ':heavy_check_mark:'
    path: monoid/power.hpp
    title: Monoid Power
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
    PROBLEM: https://judge.yosupo.jp/problem/range_set_range_composite
    links:
    - https://judge.yosupo.jp/problem/range_set_range_composite
  bundledCode: "#line 1 \"verify/ds/segtree/range_update_range_product.test.cpp\"\n\
    #define PROBLEM \"https://judge.yosupo.jp/problem/range_set_range_composite\"\n\
    \n#line 1 \"acted_monoid/range_update_range_product.hpp\"\n\n\n\n#include <optional>\n\
    \n#line 1 \"monoid/concept.hpp\"\n\n\n\n#include <concepts>\n\nnamespace m1une\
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
    \ namespace m1une\n\n\n#line 1 \"monoid/power.hpp\"\n\n\n\n#include <cassert>\n\
    \n#line 7 \"monoid/power.hpp\"\n\nnamespace m1une {\nnamespace monoid {\n\n//\
    \ Computes a^n (a * a * ... * a, n times) for an element 'a' in Monoid 'M'.\n\
    // Uses binary exponentiation to achieve O(log n) time complexity.\n// The template\
    \ parameter 'M' is constrained by the 'IsMonoid' concept.\ntemplate <IsMonoid\
    \ M>\nconstexpr typename M::value_type power(typename M::value_type a, long long\
    \ n) {\n    assert(n >= 0);\n    typename M::value_type res = M::id();\n    while\
    \ (n > 0) {\n        if (n & 1) {\n            res = M::op(res, a);\n        }\n\
    \        n >>= 1;\n        if (n) a = M::op(a, a);\n    }\n    return res;\n}\n\
    \n}  // namespace monoid\n}  // namespace m1une\n\n\n#line 8 \"acted_monoid/range_update_range_product.hpp\"\
    \n\nnamespace m1une {\nnamespace acted_monoid {\n\ntemplate <m1une::monoid::IsMonoid\
    \ Monoid>\nstruct RangeUpdateRangeProductNode {\n    using base_type = typename\
    \ Monoid::value_type;\n\n    base_type product;\n    long long size;\n};\n\n//\
    \ Range assignment and range product for an arbitrary, possibly\n// noncommutative,\
    \ monoid.\ntemplate <m1une::monoid::IsMonoid Monoid>\nstruct RangeUpdateRangeProduct\
    \ {\n    using base_type = typename Monoid::value_type;\n    using value_type\
    \ = RangeUpdateRangeProductNode<Monoid>;\n    using operator_type = std::optional<base_type>;\n\
    \    static constexpr bool commutative = [] {\n        if constexpr (requires\
    \ { Monoid::commutative; }) {\n            return bool(Monoid::commutative);\n\
    \        } else {\n            return false;\n        }\n    }();\n    static\
    \ constexpr bool operator_commutative = false;\n\n    static constexpr value_type\
    \ id() {\n        return {Monoid::id(), 0};\n    }\n\n    static constexpr value_type\
    \ op(const value_type& a, const value_type& b) {\n        return {Monoid::op(a.product,\
    \ b.product), a.size + b.size};\n    }\n\n    static constexpr operator_type op_id()\
    \ {\n        return std::nullopt;\n    }\n\n    static constexpr operator_type\
    \ op_comp(const operator_type& f, const operator_type& g) {\n        return f.has_value()\
    \ ? f : g;\n    }\n\n    static constexpr value_type mapping(const operator_type&\
    \ f, const value_type& x) {\n        if (!f.has_value() || x.size == 0) return\
    \ x;\n        return {m1une::monoid::power<Monoid>(f.value(), x.size), x.size};\n\
    \    }\n\n    static constexpr value_type make(const base_type& value) {\n   \
    \     return {value, 1};\n    }\n};\n\n}  // namespace acted_monoid\n}  // namespace\
    \ m1une\n\n\n#line 1 \"ds/segtree/lazy_segtree.hpp\"\n\n\n\n#include <algorithm>\n\
    #include <bit>\n#line 8 \"ds/segtree/lazy_segtree.hpp\"\n#include <utility>\n\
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
    \      if (l == r) return {};\n        // Push intersecting nodes top down, visiting\
    \ each at most once.\n        for (int h = _log; h > 0; --h) {\n            int\
    \ first = (_size + l) >> h, last = (_size + r - 1) >> h;\n            for (int\
    \ k = first; k <= last; ++k) push(k);\n        }\n        std::vector<T> res;\n\
    \        res.reserve(r - l);\n        for (int i = l; i < r; i++) res.push_back(_d[_size\
    \ + i]);\n        return res;\n    }\n\n    // Applies the operator f to the p-th\
    \ element.\n    void apply(int p, F f) {\n        assert(0 <= p && p < _n);\n\
    \        p += _size;\n        for (int i = _log; i >= 1; i--) push(p >> i);\n\
    \        _d[p] = mapping_at(f, _d[p], 0);\n        for (int i = 1; i <= _log;\
    \ i++) update(p >> i);\n    }\n\n    // Applies the operator f to all elements\
    \ in the range [l, r).\n    void apply(int l, int r, F f) {\n        assert(0\
    \ <= l && l <= r && r <= _n);\n        if (l == r) return;\n\n        int base_l\
    \ = l;\n        l += _size;\n        r += _size;\n\n        for (int i = _log;\
    \ i >= 1; i--) {\n            if (((l >> i) << i) != l) push(l >> i);\n      \
    \      if (((r >> i) << i) != r) push((r - 1) >> i);\n        }\n\n        {\n\
    \            int l2 = l, r2 = r;\n            while (l < r) {\n              \
    \  if (l & 1) {\n                    all_apply(l, shift_operator(f, node_left(l)\
    \ - base_l));\n                    l++;\n                }\n                if\
    \ (r & 1) {\n                    --r;\n                    all_apply(r, shift_operator(f,\
    \ node_left(r) - base_l));\n                }\n                l >>= 1;\n    \
    \            r >>= 1;\n            }\n            l = l2;\n            r = r2;\n\
    \        }\n\n        for (int i = 1; i <= _log; i++) {\n            if (((l >>\
    \ i) << i) != l) update(l >> i);\n            if (((r >> i) << i) != r) update((r\
    \ - 1) >> i);\n        }\n    }\n\n    template <class Pred>\n    int max_right(int\
    \ l, int r, Pred f) {\n        return bounded_search<false>(l, r, std::move(f));\n\
    \    }\n\n    template <class Pred>\n    int min_left(int l, int r, Pred f) {\n\
    \        return bounded_search<true>(l, r, std::move(f));\n    }\n\n    // Finds\
    \ the largest r such that g(prod(l, r)) is true.\n    template <class F_pred>\n\
    \    int max_right(int l, F_pred g) {\n        assert(0 <= l && l <= _n);\n  \
    \      assert(g(ActedMonoid::id()));\n        if (l == _n) return _n;\n      \
    \  l += _size;\n        for (int i = _log; i >= 1; i--) push(l >> i);\n      \
    \  T sm = ActedMonoid::id();\n        do {\n            l >>= std::countr_zero(unsigned(l));\n\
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
    \ namespace ds\n}  // namespace m1une\n\n\n#line 5 \"verify/ds/segtree/range_update_range_product.test.cpp\"\
    \n\n#line 8 \"verify/ds/segtree/range_update_range_product.test.cpp\"\n#include\
    \ <cstdint>\n#line 11 \"verify/ds/segtree/range_update_range_product.test.cpp\"\
    \n\n#line 1 \"math/modint.hpp\"\n\n\n\n#include <array>\n#line 7 \"math/modint.hpp\"\
    \n#include <iostream>\n#line 10 \"math/modint.hpp\"\n\nnamespace m1une {\nnamespace\
    \ math {\nnamespace modint_detail {\n\n// Some standard libraries exclude the\
    \ 128-bit extension in strict C++ mode.\ntemplate <class T>\nconcept IntegerInput\
    \ = std::is_integral_v<T> || std::is_same_v<T, __int128_t>\n                 \
    \   || std::is_same_v<T, __uint128_t>;\n\ntemplate <IntegerInput T>\nconstexpr\
    \ uint32_t normalize(T value, uint32_t mod) noexcept {\n    if constexpr (std::is_signed_v<T>\
    \ || std::is_same_v<T, __int128_t>) {\n        using Wide = std::conditional_t<(sizeof(T)\
    \ > sizeof(int64_t)), T, int64_t>;\n        Wide x = static_cast<Wide>(value)\
    \ % static_cast<Wide>(mod);\n        if (x < 0) x += mod;\n        return static_cast<uint32_t>(x);\n\
    \    } else {\n        return static_cast<uint32_t>(value % mod);\n    }\n}\n\n\
    }  // namespace modint_detail\n\ntemplate <uint32_t Modulus>\nstruct ModInt {\n\
    \    static_assert(0 < Modulus, \"Modulus must be positive\");\n\n   private:\n\
    \    uint32_t _v;\n\n    // For moduli greater than one, zero marks a missing\
    \ inverse.\n    static constexpr uint32_t inverse_or_zero(uint32_t value) noexcept\
    \ {\n        int64_t a = Modulus, b = value, u = 0, v = 1;\n        while (b)\
    \ {\n            const int64_t t = a / b;\n            a -= t * b;\n         \
    \   std::swap(a, b);\n            u -= t * v;\n            std::swap(u, v);\n\
    \        }\n        if (a != 1) return 0;\n        if (u < 0) u += Modulus;\n\
    \        return static_cast<uint32_t>(u);\n    }\n\n    static constexpr auto\
    \ small_inverses = [] {\n        std::array<uint32_t, 16> table{};\n        for\
    \ (uint32_t i = 1; i <= table.size() && i < Modulus; ++i) {\n            table[i\
    \ - 1] = inverse_or_zero(i);\n        }\n        return table;\n    }();\n\n \
    \  public:\n    static constexpr uint32_t mod() {\n        return Modulus;\n \
    \   }\n\n    static constexpr ModInt raw(uint32_t v) noexcept {\n        ModInt\
    \ x;\n        x._v = v;\n        return x;\n    }\n\n    constexpr ModInt() noexcept\
    \ : _v(0) {}\n\n    template <modint_detail::IntegerInput Integer>\n    constexpr\
    \ ModInt(Integer v) noexcept : _v(modint_detail::normalize(v, Modulus)) {}\n\n\
    \    constexpr uint32_t val() const noexcept {\n        return _v;\n    }\n\n\
    \    constexpr ModInt& operator++() noexcept {\n        _v++;\n        if (_v\
    \ == Modulus) _v = 0;\n        return *this;\n    }\n\n    constexpr ModInt& operator--()\
    \ noexcept {\n        if (_v == 0) _v = Modulus;\n        _v--;\n        return\
    \ *this;\n    }\n\n    constexpr ModInt operator++(int) noexcept {\n        ModInt\
    \ res = *this;\n        ++*this;\n        return res;\n    }\n\n    constexpr\
    \ ModInt operator--(int) noexcept {\n        ModInt res = *this;\n        --*this;\n\
    \        return res;\n    }\n\n    constexpr ModInt& operator+=(const ModInt&\
    \ rhs) noexcept {\n        if constexpr (Modulus <= (uint32_t(1) << 31)) {\n \
    \           _v += rhs._v;\n            if (_v >= Modulus) _v -= Modulus;\n   \
    \     } else {\n            const uint64_t sum = uint64_t(_v) + rhs._v;\n    \
    \        _v = static_cast<uint32_t>(sum >= Modulus ? sum - Modulus : sum);\n \
    \       }\n        return *this;\n    }\n\n    constexpr ModInt& operator-=(const\
    \ ModInt& rhs) noexcept {\n        const bool borrow = _v < rhs._v;\n        _v\
    \ -= rhs._v;\n        if (borrow) _v += Modulus;\n        return *this;\n    }\n\
    \n    constexpr ModInt& operator*=(const ModInt& rhs) noexcept {\n        uint64_t\
    \ z = _v;\n        z *= rhs._v;\n        _v = static_cast<uint32_t>(z % Modulus);\n\
    \        return *this;\n    }\n\n    constexpr ModInt& operator/=(const ModInt&\
    \ rhs) noexcept {\n        return *this *= rhs.inv();\n    }\n\n    constexpr\
    \ ModInt operator-() const noexcept {\n        return raw(_v == 0 ? 0 : Modulus\
    \ - _v);\n    }\n\n    constexpr ModInt operator+(const ModInt& rhs) const noexcept\
    \ {\n        return ModInt(*this) += rhs;\n    }\n    constexpr ModInt operator-(const\
    \ ModInt& rhs) const noexcept {\n        return ModInt(*this) -= rhs;\n    }\n\
    \    constexpr ModInt operator*(const ModInt& rhs) const noexcept {\n        return\
    \ ModInt(*this) *= rhs;\n    }\n    constexpr ModInt operator/(const ModInt& rhs)\
    \ const noexcept {\n        return ModInt(*this) /= rhs;\n    }\n\n    constexpr\
    \ bool operator==(const ModInt& rhs) const noexcept {\n        return _v == rhs._v;\n\
    \    }\n    constexpr bool operator!=(const ModInt& rhs) const noexcept {\n  \
    \      return _v != rhs._v;\n    }\n\n    constexpr ModInt pow(long long n) const\
    \ noexcept {\n        ModInt res = raw(1 % Modulus);\n        ModInt x = n < 0\
    \ ? inv() : *this;\n        uint64_t exponent = n < 0 ? uint64_t(-(n + 1)) + 1\
    \ : uint64_t(n);\n        while (exponent > 0) {\n            if (exponent & 1)\
    \ res *= x;\n            x *= x;\n            exponent >>= 1;\n        }\n   \
    \     return res;\n    }\n\n    constexpr ModInt inv() const noexcept {\n    \
    \    const uint32_t index = _v - 1;\n        const uint32_t result = index < small_inverses.size()\n\
    \            ? small_inverses[index]\n            : inverse_or_zero(_v);\n   \
    \     assert(result != 0 || Modulus == 1);\n        return raw(result);\n    }\n\
    \n    friend std::ostream& operator<<(std::ostream& os, const ModInt& rhs) {\n\
    \        return os << rhs._v;\n    }\n\n    friend std::istream& operator>>(std::istream&\
    \ is, ModInt& rhs) {\n        long long v;\n        is >> v;\n        rhs = ModInt(v);\n\
    \        return is;\n    }\n};\n\nusing modint998244353 = ModInt<998244353>;\n\
    using modint1000000007 = ModInt<1000000007>;\n\ntemplate <int Id = 0>\nstruct\
    \ DynamicModInt {\n   private:\n    uint32_t _v;\n    inline static uint32_t _mod\
    \ = 1;\n\n   public:\n    static uint32_t mod() noexcept {\n        return _mod;\n\
    \    }\n\n    static void set_mod(uint32_t modulus) noexcept {\n        assert(modulus\
    \ > 0);\n        assert(modulus <= uint32_t(1) << 31);\n        _mod = modulus;\n\
    \    }\n\n    static DynamicModInt raw(uint32_t v) noexcept {\n        assert(v\
    \ < _mod);\n        DynamicModInt x;\n        x._v = v;\n        return x;\n \
    \   }\n\n    DynamicModInt() noexcept : _v(0) {}\n\n    template <modint_detail::IntegerInput\
    \ Integer>\n    DynamicModInt(Integer v) noexcept : _v(modint_detail::normalize(v,\
    \ _mod)) {}\n\n    uint32_t val() const noexcept {\n        return _v;\n    }\n\
    \n    DynamicModInt& operator++() noexcept {\n        _v++;\n        if (_v ==\
    \ _mod) _v = 0;\n        return *this;\n    }\n\n    DynamicModInt& operator--()\
    \ noexcept {\n        if (_v == 0) _v = _mod;\n        _v--;\n        return *this;\n\
    \    }\n\n    DynamicModInt operator++(int) noexcept {\n        DynamicModInt\
    \ result = *this;\n        ++*this;\n        return result;\n    }\n\n    DynamicModInt\
    \ operator--(int) noexcept {\n        DynamicModInt result = *this;\n        --*this;\n\
    \        return result;\n    }\n\n    DynamicModInt& operator+=(const DynamicModInt&\
    \ rhs) noexcept {\n        _v += rhs._v;\n        if (_v >= _mod) _v -= _mod;\n\
    \        return *this;\n    }\n\n    DynamicModInt& operator-=(const DynamicModInt&\
    \ rhs) noexcept {\n        _v -= rhs._v;\n        if (_v >= _mod) _v += _mod;\n\
    \        return *this;\n    }\n\n    DynamicModInt& operator*=(const DynamicModInt&\
    \ rhs) noexcept {\n        _v = static_cast<uint32_t>(uint64_t(_v) * rhs._v %\
    \ _mod);\n        return *this;\n    }\n\n    DynamicModInt& operator/=(const\
    \ DynamicModInt& rhs) noexcept {\n        return *this *= rhs.inv();\n    }\n\n\
    \    DynamicModInt operator-() const noexcept {\n        return raw(_v == 0 ?\
    \ 0 : _mod - _v);\n    }\n\n    DynamicModInt operator+(const DynamicModInt& rhs)\
    \ const noexcept {\n        return DynamicModInt(*this) += rhs;\n    }\n\n   \
    \ DynamicModInt operator-(const DynamicModInt& rhs) const noexcept {\n       \
    \ return DynamicModInt(*this) -= rhs;\n    }\n\n    DynamicModInt operator*(const\
    \ DynamicModInt& rhs) const noexcept {\n        return DynamicModInt(*this) *=\
    \ rhs;\n    }\n\n    DynamicModInt operator/(const DynamicModInt& rhs) const noexcept\
    \ {\n        return DynamicModInt(*this) /= rhs;\n    }\n\n    bool operator==(const\
    \ DynamicModInt& rhs) const noexcept {\n        return _v == rhs._v;\n    }\n\n\
    \    bool operator!=(const DynamicModInt& rhs) const noexcept {\n        return\
    \ _v != rhs._v;\n    }\n\n    DynamicModInt pow(long long exponent) const noexcept\
    \ {\n        DynamicModInt result = raw(1 % _mod);\n        DynamicModInt base\
    \ = exponent < 0 ? inv() : *this;\n        uint64_t magnitude =\n            exponent\
    \ < 0 ? uint64_t(-(exponent + 1)) + 1 : uint64_t(exponent);\n        while (magnitude\
    \ > 0) {\n            if (magnitude & 1) result *= base;\n            base *=\
    \ base;\n            magnitude >>= 1;\n        }\n        return result;\n   \
    \ }\n\n    DynamicModInt inv() const noexcept {\n        int64_t a = _v, b = _mod,\
    \ u = 1, v = 0;\n        while (b) {\n            int64_t quotient = a / b;\n\
    \            a -= quotient * b;\n            std::swap(a, b);\n            u -=\
    \ quotient * v;\n            std::swap(u, v);\n        }\n        assert(a ==\
    \ 1);\n        u %= _mod;\n        if (u < 0) u += _mod;\n        return raw(static_cast<uint32_t>(u));\n\
    \    }\n\n    friend std::ostream& operator<<(std::ostream& os, const DynamicModInt&\
    \ rhs) {\n        return os << rhs._v;\n    }\n\n    friend std::istream& operator>>(std::istream&\
    \ is, DynamicModInt& rhs) {\n        long long value;\n        is >> value;\n\
    \        rhs = DynamicModInt(value);\n        return is;\n    }\n};\n\n}  // namespace\
    \ math\n}  // namespace m1une\n\n\n#line 1 \"utilities/fast_io.hpp\"\n\n\n\n#line\
    \ 6 \"utilities/fast_io.hpp\"\n#include <cerrno>\n#include <charconv>\n#include\
    \ <cstddef>\n#include <cstdio>\n#include <cstdlib>\n#line 12 \"utilities/fast_io.hpp\"\
    \n#include <cstring>\n#include <iterator>\n#include <string>\n#include <sys/stat.h>\n\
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
    \ m1une\n\n\n#line 15 \"verify/ds/segtree/range_update_range_product.test.cpp\"\
    \n\nnamespace {\n\nusing Mint = m1une::math::modint998244353;\nusing Function\
    \ = std::pair<Mint, Mint>;\n\nstruct AffineComposition {\n    using value_type\
    \ = Function;\n\n    static value_type id() {\n        return {Mint(1), Mint(0)};\n\
    \    }\n\n    static value_type op(const value_type& left, const value_type& right)\
    \ {\n        return {\n            right.first * left.first,\n            right.first\
    \ * left.second + right.second\n        };\n    }\n};\n\nusing AM = m1une::acted_monoid::RangeUpdateRangeProduct<AffineComposition>;\n\
    static_assert(m1une::acted_monoid::IsActedMonoid<AM>);\n\nFunction naive_product(const\
    \ std::vector<Function>& values, int left, int right) {\n    Function result =\
    \ AffineComposition::id();\n    for (int i = left; i < right; i++) {\n       \
    \ result = AffineComposition::op(result, values[i]);\n    }\n    return result;\n\
    }\n\nvoid test_randomized() {\n    std::vector<Function> no_values;\n    m1une::ds::LazySegtree<AM>\
    \ empty(no_values);\n    assert(empty.empty());\n    assert(empty.prod(0, 0).product\
    \ == AffineComposition::id());\n    assert(empty.prod(0, 0).size == 0);\n\n  \
    \  std::uint64_t state = 20260716;\n    auto random = [&state]() {\n        state\
    \ ^= state << 7;\n        state ^= state >> 9;\n        return state;\n    };\n\
    \n    for (int trial = 0; trial < 120; trial++) {\n        int size = 1 + int(random()\
    \ % 25);\n        std::vector<Function> values(size);\n        for (Function&\
    \ value : values) {\n            value = Function{Mint(random() % 20), Mint(random()\
    \ % 20)};\n        }\n        m1une::ds::LazySegtree<AM> seg(values);\n\n    \
    \    for (int operation = 0; operation < 200; operation++) {\n            int\
    \ left = int(random() % (size + 1));\n            int right = int(random() % (size\
    \ + 1));\n            if (left > right) std::swap(left, right);\n\n          \
    \  if ((random() & 1U) == 0) {\n                Function value = {Mint(random()\
    \ % 20), Mint(random() % 20)};\n                seg.apply(left, right, value);\n\
    \                for (int i = left; i < right; i++) values[i] = value;\n     \
    \       } else {\n                auto actual = seg.prod(left, right);\n     \
    \           assert(actual.product == naive_product(values, left, right));\n  \
    \              assert(actual.size == right - left);\n            }\n\n       \
    \     auto all = seg.all_prod();\n            assert(all.product == naive_product(values,\
    \ 0, size));\n            assert(all.size == size);\n        }\n    }\n}\n\n}\
    \  // namespace\n\nint main() {\n    m1une::utilities::FastInput fast_input;\n\
    \    m1une::utilities::FastOutput fast_output;\n\n    test_randomized();\n\n \
    \   int n, q;\n    fast_input >> n >> q;\n    std::vector<Function> functions(n);\n\
    \    for (Function& function : functions) {\n        int a, b;\n        fast_input\
    \ >> a >> b;\n        function = Function{Mint(a), Mint(b)};\n    }\n\n    m1une::ds::LazySegtree<AM>\
    \ seg(functions);\n    while (q--) {\n        int type, left, right;\n       \
    \ fast_input >> type >> left >> right;\n        if (type == 0) {\n           \
    \ int c, d;\n            fast_input >> c >> d;\n            seg.apply(left, right,\
    \ Function{Mint(c), Mint(d)});\n        } else {\n            int x;\n       \
    \     fast_input >> x;\n            Function function = seg.prod(left, right).product;\n\
    \            fast_output << function.first * Mint(x) + function.second << '\\\
    n';\n        }\n    }\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/range_set_range_composite\"\
    \n\n#include \"../../../acted_monoid/range_update_range_product.hpp\"\n#include\
    \ \"../../../ds/segtree/lazy_segtree.hpp\"\n\n#include <algorithm>\n#include <cassert>\n\
    #include <cstdint>\n#include <utility>\n#include <vector>\n\n#include \"../../../acted_monoid/concept.hpp\"\
    \n#include \"../../../math/modint.hpp\"\n#include \"../../../utilities/fast_io.hpp\"\
    \n\nnamespace {\n\nusing Mint = m1une::math::modint998244353;\nusing Function\
    \ = std::pair<Mint, Mint>;\n\nstruct AffineComposition {\n    using value_type\
    \ = Function;\n\n    static value_type id() {\n        return {Mint(1), Mint(0)};\n\
    \    }\n\n    static value_type op(const value_type& left, const value_type& right)\
    \ {\n        return {\n            right.first * left.first,\n            right.first\
    \ * left.second + right.second\n        };\n    }\n};\n\nusing AM = m1une::acted_monoid::RangeUpdateRangeProduct<AffineComposition>;\n\
    static_assert(m1une::acted_monoid::IsActedMonoid<AM>);\n\nFunction naive_product(const\
    \ std::vector<Function>& values, int left, int right) {\n    Function result =\
    \ AffineComposition::id();\n    for (int i = left; i < right; i++) {\n       \
    \ result = AffineComposition::op(result, values[i]);\n    }\n    return result;\n\
    }\n\nvoid test_randomized() {\n    std::vector<Function> no_values;\n    m1une::ds::LazySegtree<AM>\
    \ empty(no_values);\n    assert(empty.empty());\n    assert(empty.prod(0, 0).product\
    \ == AffineComposition::id());\n    assert(empty.prod(0, 0).size == 0);\n\n  \
    \  std::uint64_t state = 20260716;\n    auto random = [&state]() {\n        state\
    \ ^= state << 7;\n        state ^= state >> 9;\n        return state;\n    };\n\
    \n    for (int trial = 0; trial < 120; trial++) {\n        int size = 1 + int(random()\
    \ % 25);\n        std::vector<Function> values(size);\n        for (Function&\
    \ value : values) {\n            value = Function{Mint(random() % 20), Mint(random()\
    \ % 20)};\n        }\n        m1une::ds::LazySegtree<AM> seg(values);\n\n    \
    \    for (int operation = 0; operation < 200; operation++) {\n            int\
    \ left = int(random() % (size + 1));\n            int right = int(random() % (size\
    \ + 1));\n            if (left > right) std::swap(left, right);\n\n          \
    \  if ((random() & 1U) == 0) {\n                Function value = {Mint(random()\
    \ % 20), Mint(random() % 20)};\n                seg.apply(left, right, value);\n\
    \                for (int i = left; i < right; i++) values[i] = value;\n     \
    \       } else {\n                auto actual = seg.prod(left, right);\n     \
    \           assert(actual.product == naive_product(values, left, right));\n  \
    \              assert(actual.size == right - left);\n            }\n\n       \
    \     auto all = seg.all_prod();\n            assert(all.product == naive_product(values,\
    \ 0, size));\n            assert(all.size == size);\n        }\n    }\n}\n\n}\
    \  // namespace\n\nint main() {\n    m1une::utilities::FastInput fast_input;\n\
    \    m1une::utilities::FastOutput fast_output;\n\n    test_randomized();\n\n \
    \   int n, q;\n    fast_input >> n >> q;\n    std::vector<Function> functions(n);\n\
    \    for (Function& function : functions) {\n        int a, b;\n        fast_input\
    \ >> a >> b;\n        function = Function{Mint(a), Mint(b)};\n    }\n\n    m1une::ds::LazySegtree<AM>\
    \ seg(functions);\n    while (q--) {\n        int type, left, right;\n       \
    \ fast_input >> type >> left >> right;\n        if (type == 0) {\n           \
    \ int c, d;\n            fast_input >> c >> d;\n            seg.apply(left, right,\
    \ Function{Mint(c), Mint(d)});\n        } else {\n            int x;\n       \
    \     fast_input >> x;\n            Function function = seg.prod(left, right).product;\n\
    \            fast_output << function.first * Mint(x) + function.second << '\\\
    n';\n        }\n    }\n}\n"
  dependsOn:
  - acted_monoid/range_update_range_product.hpp
  - monoid/concept.hpp
  - monoid/power.hpp
  - monoid/concept.hpp
  - ds/segtree/lazy_segtree.hpp
  - acted_monoid/concept.hpp
  - math/bit_ceil.hpp
  - acted_monoid/concept.hpp
  - math/modint.hpp
  - utilities/fast_io.hpp
  isVerificationFile: true
  path: verify/ds/segtree/range_update_range_product.test.cpp
  requiredBy: []
  timestamp: '2026-12-25 01:10:31+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/ds/segtree/range_update_range_product.test.cpp
layout: document
redirect_from:
- /verify/verify/ds/segtree/range_update_range_product.test.cpp
- /verify/verify/ds/segtree/range_update_range_product.test.cpp.html
title: verify/ds/segtree/range_update_range_product.test.cpp
---
