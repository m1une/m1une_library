---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: acted_monoid/concept.hpp
    title: Acted Monoid Concept
  - icon: ':heavy_check_mark:'
    path: acted_monoid/range_add_range_sum.hpp
    title: Range Add Range Sum
  - icon: ':heavy_check_mark:'
    path: acted_monoid/range_affine_range_sum.hpp
    title: Range Affine Range Sum
  - icon: ':heavy_check_mark:'
    path: acted_monoid/range_flip_range_binary_inversion.hpp
    title: Range Flip Range Binary Inversion
  - icon: ':heavy_check_mark:'
    path: acted_monoid/range_linear_add_range_sum.hpp
    title: Range Linear Add Range Sum
  - icon: ':heavy_check_mark:'
    path: ds/segtree/lazy_segtree.hpp
    title: Lazy Segment Tree
  - icon: ':heavy_check_mark:'
    path: graph/graph.hpp
    title: Graph
  - icon: ':heavy_check_mark:'
    path: graph/tree/detail/level_ancestor.hpp
    title: graph/tree/detail/level_ancestor.hpp
  - icon: ':heavy_check_mark:'
    path: graph/tree/detail/path_search.hpp
    title: graph/tree/detail/path_search.hpp
  - icon: ':heavy_check_mark:'
    path: graph/tree/detail/path_sum.hpp
    title: graph/tree/detail/path_sum.hpp
  - icon: ':heavy_check_mark:'
    path: graph/tree/heavy_light_decomposition.hpp
    title: Heavy Light Decomposition
  - icon: ':heavy_check_mark:'
    path: graph/tree/lazy_path_product.hpp
    title: Lazy Tree Path Product
  - icon: ':heavy_check_mark:'
    path: graph/tree/rooted_tree.hpp
    title: Rooted Tree
  - icon: ':heavy_check_mark:'
    path: math/bit_ceil.hpp
    title: Bit Ceil
  - icon: ':heavy_check_mark:'
    path: monoid/bidirectional.hpp
    title: Bidirectional Monoid
  - icon: ':heavy_check_mark:'
    path: monoid/binary_inversion.hpp
    title: Binary Inversion Monoid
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
    PROBLEM: https://judge.yosupo.jp/problem/vertex_add_path_sum
    links:
    - https://judge.yosupo.jp/problem/vertex_add_path_sum
  bundledCode: "#line 1 \"verify/graph/tree/lazy_path_product.test.cpp\"\n#define\
    \ PROBLEM \"https://judge.yosupo.jp/problem/vertex_add_path_sum\"\n\n#line 1 \"\
    acted_monoid/range_add_range_sum.hpp\"\n\n\n\nnamespace m1une {\nnamespace acted_monoid\
    \ {\n\ntemplate <typename T>\nstruct RangeAddRangeSumNode {\n    T sum;\n    long\
    \ long size;\n};\n\ntemplate <typename T>\nstruct RangeAddRangeSum {\n    using\
    \ value_type = RangeAddRangeSumNode<T>;\n    using operator_type = T;\n    static\
    \ constexpr bool commutative = true;\n    static constexpr bool operator_commutative\
    \ = true;\n\n    // Value Monoid (Sum)\n    static constexpr value_type id() {\n\
    \        return {T(0), 0};\n    }\n    static constexpr value_type op(const value_type&\
    \ a, const value_type& b) {\n        return {a.sum + b.sum, a.size + b.size};\n\
    \    }\n    static constexpr value_type inv(const value_type& x) {\n        return\
    \ {-x.sum, -x.size};\n    }\n\n    // Operator Monoid (Add)\n    static constexpr\
    \ operator_type op_id() {\n        return 0;\n    }\n    static constexpr operator_type\
    \ op_comp(const operator_type& f, const operator_type& g) {\n        return f\
    \ + g;\n    }\n\n    // Mapping (sum + f * size)\n    static constexpr value_type\
    \ mapping(const operator_type& f, const value_type& x) {\n        return {x.sum\
    \ + f * x.size, x.size};\n    }\n\n    // Helper for initializing a leaf node\n\
    \    static constexpr value_type make(const T& val) {\n        return {val, 1};\n\
    \    }\n};\n\n}  // namespace acted_monoid\n}  // namespace m1une\n\n\n#line 1\
    \ \"acted_monoid/range_affine_range_sum.hpp\"\n\n\n\n#include <utility>\n\nnamespace\
    \ m1une {\nnamespace acted_monoid {\n\ntemplate <typename T>\nstruct RangeAffineRangeSumNode\
    \ {\n    T sum;\n    long long size;\n};\n\n// Designed to accept Modint or similar\
    \ types as T\ntemplate <typename T>\nstruct RangeAffineRangeSum {\n    using value_type\
    \ = RangeAffineRangeSumNode<T>;\n    using operator_type = std::pair<T, T>;  //\
    \ {a, b} for ax + b\n    static constexpr bool commutative = true;\n    static\
    \ constexpr bool operator_commutative = false;\n\n    // Value Monoid\n    static\
    \ constexpr value_type id() {\n        return {T(0), 0};\n    }\n    static constexpr\
    \ value_type op(const value_type& a, const value_type& b) {\n        return {a.sum\
    \ + b.sum, a.size + b.size};\n    }\n    static constexpr long long size(const\
    \ value_type& value) {\n        return value.size;\n    }\n\n    // Operator Monoid\
    \ (Affine Composition)\n    // f(x) = a1*x + b1, g(x) = a2*x + b2\n    // f(g(x))\
    \ = a1*(a2*x + b2) + b1 = (a1*a2)*x + (a1*b2 + b1)\n    static constexpr operator_type\
    \ op_id() {\n        return {T(1), T(0)};\n    }\n    static constexpr operator_type\
    \ op_comp(const operator_type& f, const operator_type& g) {\n        return {f.first\
    \ * g.first, f.first * g.second + f.second};\n    }\n\n    // Mapping\n    //\
    \ \\sum (a*x_i + b) = a * \\sum x_i + b * size\n    static constexpr value_type\
    \ mapping(const operator_type& f, const value_type& x) {\n        return {f.first\
    \ * x.sum + f.second * T(x.size), x.size};\n    }\n\n    // Helper for initializing\
    \ a leaf node\n    static constexpr value_type make(const T& val) {\n        return\
    \ {val, 1};\n    }\n};\n\n}  // namespace acted_monoid\n}  // namespace m1une\n\
    \n\n#line 1 \"acted_monoid/range_linear_add_range_sum.hpp\"\n\n\n\n#line 5 \"\
    acted_monoid/range_linear_add_range_sum.hpp\"\n\nnamespace m1une {\nnamespace\
    \ acted_monoid {\n\ntemplate <typename T>\nstruct RangeLinearAddRangeSumNode {\n\
    \    T sum;\n    long long size;\n    T ord_sum;\n};\n\ntemplate <typename T>\n\
    struct RangeLinearAddRangeSum {\n    using value_type = RangeLinearAddRangeSumNode<T>;\n\
    \    using operator_type = std::pair<T, T>;  // {a, b} for adding a * i + b\n\
    \    static constexpr bool commutative = false;\n    static constexpr bool operator_commutative\
    \ = true;\n\n    // Value Monoid (Sum)\n    static constexpr value_type id() {\n\
    \        return {T(0), 0, T(0)};\n    }\n    static constexpr value_type op(const\
    \ value_type& a, const value_type& b) {\n        return {a.sum + b.sum, a.size\
    \ + b.size, a.ord_sum + b.ord_sum + T(a.size) * T(b.size)};\n    }\n\n    // Operator\
    \ Monoid (Add)\n    static constexpr operator_type op_id() {\n        return {T(0),\
    \ T(0)};\n    }\n    static constexpr operator_type op_comp(const operator_type&\
    \ f, const operator_type& g) {\n        return {f.first + g.first, f.second +\
    \ g.second};\n    }\n\n    static constexpr value_type mapping(const operator_type&\
    \ f, const value_type& x) {\n        return mapping(f, x, 0);\n    }\n\n    static\
    \ constexpr value_type mapping(const operator_type& f, const value_type& x, long\
    \ long ord) {\n        return {x.sum + f.first * (x.ord_sum + T(ord) * T(x.size))\
    \ + f.second * T(x.size), x.size, x.ord_sum};\n    }\n\n    static constexpr operator_type\
    \ op_shift(const operator_type& f, long long ord) {\n        return {f.first,\
    \ f.second + f.first * T(ord)};\n    }\n\n    static constexpr operator_type op_reverse(const\
    \ operator_type& f, long long size) {\n        return {-f.first, f.second + f.first\
    \ * T(size - 1)};\n    }\n\n    static constexpr value_type make(const T& val)\
    \ {\n        return {val, 1, T(0)};\n    }\n};\n\n}  // namespace acted_monoid\n\
    }  // namespace m1une\n\n\n#line 1 \"acted_monoid/range_flip_range_binary_inversion.hpp\"\
    \n\n\n\n#line 1 \"monoid/binary_inversion.hpp\"\n\n\n\nnamespace m1une {\nnamespace\
    \ monoid {\n\ntemplate <typename T = long long>\nstruct BinaryInversionNode {\n\
    \    long long zeros;\n    long long ones;\n    T inversions;\n};\n\n// Monoid\
    \ for counting zeros, ones, and inversions (1s before 0s) in a binary array.\n\
    template <typename T = long long>\nstruct BinaryInversion {\n    using value_type\
    \ = BinaryInversionNode<T>;\n    static constexpr bool commutative = false;\n\n\
    \    // The identity element has 0 zeros, 0 ones, and 0 inversions.\n    static\
    \ constexpr value_type id() {\n        return {0, 0, 0};\n    }\n\n    // Merges\
    \ two segments and calculates the new inversions.\n    // New inversions = left\
    \ inversions + right inversions + (ones in left * zeros in right)\n    static\
    \ constexpr value_type op(const value_type& a, const value_type& b) {\n      \
    \  return {a.zeros + b.zeros, a.ones + b.ones, a.inversions + b.inversions + a.ones\
    \ * b.zeros};\n    }\n\n    // Helper to securely create a leaf node from a value\
    \ (0 or 1).\n    static constexpr value_type make(int val) {\n        if (val\
    \ == 0) return {1, 0, 0};\n        return {0, 1, 0};\n    }\n};\n\n}  // namespace\
    \ monoid\n}  // namespace m1une\n\n\n#line 5 \"acted_monoid/range_flip_range_binary_inversion.hpp\"\
    \n\nnamespace m1une {\nnamespace acted_monoid {\n\ntemplate <typename T = long\
    \ long>\nstruct RangeFlipRangeBinaryInversion {\n    using value_type = m1une::monoid::BinaryInversionNode<T>;\n\
    \    using operator_type = bool;\n    static constexpr bool commutative = false;\n\
    \    static constexpr bool operator_commutative = true;\n\n    static constexpr\
    \ value_type id() {\n        return {0, 0, 0};\n    }\n    static constexpr value_type\
    \ op(const value_type& a, const value_type& b) {\n        return {a.zeros + b.zeros,\
    \ a.ones + b.ones, a.inversions + b.inversions + a.ones * b.zeros};\n    }\n\n\
    \    static constexpr operator_type op_id() {\n        return false;\n    }\n\
    \    static constexpr operator_type op_comp(const operator_type& f, const operator_type&\
    \ g) {\n        return f ^ g;\n    }\n\n    static constexpr value_type mapping(const\
    \ operator_type& f, const value_type& x) {\n        if (!f) return x;\n      \
    \  return {x.ones, x.zeros, x.zeros * x.ones - x.inversions};\n    }\n\n    static\
    \ constexpr value_type make(int val) {\n        if (val == 0) return {1, 0, 0};\n\
    \        return {0, 1, 0};\n    }\n};\n\n}  // namespace acted_monoid\n}  // namespace\
    \ m1une\n\n\n#line 1 \"graph/tree/lazy_path_product.hpp\"\n\n\n\n#include <cassert>\n\
    #include <concepts>\n#include <type_traits>\n#line 8 \"graph/tree/lazy_path_product.hpp\"\
    \n#include <vector>\n\n#line 1 \"ds/segtree/lazy_segtree.hpp\"\n\n\n\n#include\
    \ <algorithm>\n#include <bit>\n#line 10 \"ds/segtree/lazy_segtree.hpp\"\n\n#line\
    \ 1 \"acted_monoid/concept.hpp\"\n\n\n\n#line 5 \"acted_monoid/concept.hpp\"\n\
    \nnamespace m1une {\nnamespace acted_monoid {\n\n// Concept defining the requirements\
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
    \n\n#line 1 \"math/bit_ceil.hpp\"\n\n\n\n#line 6 \"math/bit_ceil.hpp\"\n\nnamespace\
    \ m1une {\nnamespace math {\n\ntemplate <typename T>\nconstexpr T bit_ceil(T n)\
    \ {\n    if (n <= 1) return 1;\n    if constexpr (std::is_integral_v<T> && !std::is_same_v<T,\
    \ bool>) {\n        using U = std::make_unsigned_t<T>;\n        return static_cast<T>(std::bit_ceil(static_cast<U>(n)));\n\
    \    }\n    // Preserve support for integer-like types with custom shift operators.\n\
    \    T x = 1;\n    while (x < n) x <<= 1;\n    return x;\n}\n\n}  // namespace\
    \ math\n}  // namespace m1une\n\n\n#line 13 \"ds/segtree/lazy_segtree.hpp\"\n\n\
    namespace m1une {\nnamespace ds {\n\n// A highly generic Lazy Segment Tree utilizing\
    \ C++20 Concepts for type safety.\n// It operates on any Acted Monoid structure\
    \ satisfying the `m1une::acted_monoid::IsActedMonoid` concept.\ntemplate <m1une::acted_monoid::IsActedMonoid\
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
    \ namespace ds\n}  // namespace m1une\n\n\n#line 1 \"monoid/bidirectional.hpp\"\
    \n\n\n\n#line 1 \"monoid/concept.hpp\"\n\n\n\n#line 5 \"monoid/concept.hpp\"\n\
    \nnamespace m1une {\nnamespace monoid {\n\n// Concept to check if a type satisfies\
    \ the requirements of a Monoid.\n// A Monoid must have a `value_type`, an identity\
    \ element `id()`, and an associative binary operation `op()`.\ntemplate <typename\
    \ M>\nconcept IsMonoid = requires(typename M::value_type a, typename M::value_type\
    \ b) {\n    // 1. Must define `value_type`\n    typename M::value_type;\n\n  \
    \  // 2. Must have a static method `id()` returning `value_type`\n    { M::id()\
    \ } -> std::same_as<typename M::value_type>;\n\n    // 3. Must have a static method\
    \ `op(a, b)` returning `value_type`\n    { M::op(a, b) } -> std::same_as<typename\
    \ M::value_type>;\n};\n\n// Concept for groups. A type satisfying this concept\
    \ must also obey the group\n// laws; concepts can check the interface but not\
    \ the algebraic properties.\ntemplate <typename M>\nconcept IsGroup = IsMonoid<M>\
    \ && requires(typename M::value_type a) {\n    { M::inv(a) } -> std::same_as<typename\
    \ M::value_type>;\n};\n\n// Concept for commutative groups. Commutativity is a\
    \ semantic requirement and\n// cannot be checked by a C++ concept.\ntemplate <typename\
    \ M>\nconcept IsCommutativeGroup = IsGroup<M>;\n\n}  // namespace monoid\n}  //\
    \ namespace m1une\n\n\n#line 5 \"monoid/bidirectional.hpp\"\n\nnamespace m1une::monoid\
    \ {\n\ntemplate <IsMonoid Monoid>\nstruct Bidirectional {\n    using T = typename\
    \ Monoid::value_type;\n    struct value_type {\n        T forward, backward;\n\
    \    };\n\n    static constexpr bool commutative = [] {\n        if constexpr\
    \ (requires { Monoid::commutative; }) return Monoid::commutative;\n        else\
    \ return false;\n    }();\n\n    static constexpr value_type make(const T& x)\
    \ { return {x, x}; }\n    static constexpr value_type id() { return make(Monoid::id());\
    \ }\n\n    static constexpr value_type op(const value_type& left, const value_type&\
    \ right) {\n        return {Monoid::op(left.forward, right.forward),\n       \
    \         Monoid::op(right.backward, left.backward)};\n    }\n};\n\n}  // namespace\
    \ m1une::monoid\n\n\n#line 1 \"graph/tree/detail/path_search.hpp\"\n\n\n\n#line\
    \ 6 \"graph/tree/detail/path_search.hpp\"\n\nnamespace m1une::tree::internal {\n\
    \n// Both segment tree variants search whole chains, then descend in one chain.\n\
    template <bool EdgeValues, class Monoid, class Hld, class Tree, class F, class\
    \ Read>\nstd::pair<int, int> search_path(const Hld& hld, Tree& tree, int u, int\
    \ v, F& f, Read read) {\n    auto prefix = Monoid::id();\n    assert(f(prefix));\n\
    \    int length = 0, failure = -1;\n    hld.for_each_path(u, v, [&](int l, int\
    \ r, bool reversed) {\n        if (failure != -1) return;\n        auto next =\
    \ Monoid::op(prefix, read(tree.prod(l, r), reversed));\n        if (f(next)) {\n\
    \            prefix = std::move(next);\n            length += r - l;\n       \
    \     return;\n        }\n        // The predicate is monotone only along this\
    \ path. Restrict even\n        // speculative products to this chain segment.\n\
    \        auto fits = [&](const auto& node) {\n            return f(Monoid::op(prefix,\
    \ read(node, reversed)));\n        };\n        const int pos = reversed ? tree.min_left(l,\
    \ r, fits) - 1\n                                 : tree.max_right(l, r, fits);\n\
    \        length += reversed ? r - 1 - pos : pos - l;\n        failure = hld.order[pos];\n\
    \        if constexpr (EdgeValues) failure = hld.parent_edge[failure];\n    },\
    \ EdgeValues);\n    return {length, failure};\n}\n\n}  // namespace m1une::tree::internal\n\
    \n\n#line 1 \"graph/tree/heavy_light_decomposition.hpp\"\n\n\n\n#line 5 \"graph/tree/heavy_light_decomposition.hpp\"\
    \n#include <array>\n#line 7 \"graph/tree/heavy_light_decomposition.hpp\"\n#include\
    \ <limits>\n#line 10 \"graph/tree/heavy_light_decomposition.hpp\"\n\n#line 1 \"\
    graph/graph.hpp\"\n\n\n\n#line 10 \"graph/graph.hpp\"\n\nnamespace m1une {\nnamespace\
    \ graph {\n\ntemplate <class T = int>\nstruct Edge {\n    using cost_type = T;\n\
    \n    int from;\n    int to;\n    T cost;\n    int id;\n    bool alive;\n\n  \
    \  Edge() : from(-1), to(-1), cost(T()), id(-1), alive(true) {}\n    Edge(int\
    \ from_, int to_, T cost_ = T(1), int id_ = -1, bool alive_ = true)\n        :\
    \ from(from_), to(to_), cost(cost_), id(id_), alive(alive_) {}\n\n    int other(int\
    \ v) const {\n        assert(v == from || v == to);\n        return from ^ to\
    \ ^ v;\n    }\n};\n\ntemplate <class T = int>\nstruct Graph {\n    using edge_type\
    \ = Edge<T>;\n    using cost_type = T;\n\n   private:\n    struct EdgePositions\
    \ {\n        std::array<std::pair<int, int>, 2> value{};\n        int size = 0;\n\
    \n        void push_back(std::pair<int, int> position) {\n            assert(size\
    \ < 2);\n            value[size++] = position;\n        }\n    };\n\n    int _n;\n\
    \    int _edge_count;\n    std::vector<std::vector<edge_type>> _g;\n    std::vector<EdgePositions>\
    \ _edge_positions;\n\n   public:\n    Graph() : _n(0), _edge_count(0) {}\n   \
    \ explicit Graph(int n) : _n(n), _edge_count(0), _g(n) {\n        assert(0 <=\
    \ n);\n    }\n\n    int size() const {\n        return _n;\n    }\n\n    bool\
    \ empty() const {\n        return _n == 0;\n    }\n\n    int edge_count() const\
    \ {\n        return _edge_count;\n    }\n\n    int add_vertex() {\n        _g.emplace_back();\n\
    \        return _n++;\n    }\n\n    int add_directed_edge(int from, int to, T\
    \ cost = T(1)) {\n        assert(0 <= from && from < _n);\n        assert(0 <=\
    \ to && to < _n);\n        assert(_edge_count < std::numeric_limits<int>::max());\n\
    \        int id = _edge_count++;\n        int idx = int(_g[from].size());\n  \
    \      _g[from].push_back(edge_type(from, to, cost, id));\n        _edge_positions.emplace_back();\n\
    \        _edge_positions.back().push_back({from, idx});\n        return id;\n\
    \    }\n\n    int add_edge(int u, int v, T cost = T(1)) {\n        assert(0 <=\
    \ u && u < _n);\n        assert(0 <= v && v < _n);\n        assert(_edge_count\
    \ < std::numeric_limits<int>::max());\n        int id = _edge_count++;\n     \
    \   int u_idx = int(_g[u].size());\n        _g[u].push_back(edge_type(u, v, cost,\
    \ id));\n        int v_idx = int(_g[v].size());\n        _g[v].push_back(edge_type(v,\
    \ u, cost, id));\n        _edge_positions.emplace_back();\n        _edge_positions.back().push_back({u,\
    \ u_idx});\n        _edge_positions.back().push_back({v, v_idx});\n        return\
    \ id;\n    }\n\n    // Rebuild the edge-id index after sorting, including both\
    \ arcs of a loop.\n    template <class Compare>\n    void sort_adjacency(Compare\
    \ comp) {\n        for (auto& arcs : _g) std::sort(arcs.begin(), arcs.end(), comp);\n\
    \        for (auto& positions : _edge_positions) positions.size = 0;\n       \
    \ for (int v = 0; v < _n; ++v) {\n            for (int i = 0; i < int(_g[v].size());\
    \ ++i) {\n                _edge_positions[_g[v][i].id].push_back({v, i});\n  \
    \          }\n        }\n    }\n\n    void set_edge_alive(int id, bool alive)\
    \ {\n        assert(0 <= id && id < _edge_count);\n        for (int i = 0; i <\
    \ _edge_positions[id].size; ++i) {\n            auto [v, idx] = _edge_positions[id].value[i];\n\
    \            _g[v][idx].alive = alive;\n        }\n    }\n\n    void erase_edge(int\
    \ id) {\n        set_edge_alive(id, false);\n    }\n\n    void revive_edge(int\
    \ id) {\n        set_edge_alive(id, true);\n    }\n\n    bool is_edge_alive(int\
    \ id) const {\n        assert(0 <= id && id < _edge_count);\n        assert(_edge_positions[id].size\
    \ != 0);\n        auto [v, idx] = _edge_positions[id].value[0];\n        return\
    \ _g[v][idx].alive;\n    }\n\n    const std::vector<edge_type>& operator[](int\
    \ v) const {\n        assert(0 <= v && v < _n);\n        return _g[v];\n    }\n\
    \n    std::vector<edge_type>& operator[](int v) {\n        assert(0 <= v && v\
    \ < _n);\n        return _g[v];\n    }\n\n    const std::vector<std::vector<edge_type>>&\
    \ adjacency() const {\n        return _g;\n    }\n\n    std::vector<std::vector<edge_type>>&\
    \ adjacency() {\n        return _g;\n    }\n\n    std::vector<edge_type> edges(bool\
    \ include_inactive = false) const {\n        std::vector<edge_type> result;\n\
    \        result.reserve(_edge_count);\n        std::vector<char> used(_edge_count,\
    \ false);\n        for (int v = 0; v < _n; v++) {\n            for (const auto&\
    \ e : _g[v]) {\n                if (!include_inactive && !e.alive) continue;\n\
    \                if (0 <= e.id && e.id < _edge_count) {\n                    if\
    \ (used[e.id]) continue;\n                    used[e.id] = true;\n           \
    \     }\n                result.push_back(e);\n            }\n        }\n    \
    \    return result;\n    }\n\n    Graph reversed() const {\n        Graph result(_n);\n\
    \        result._edge_count = _edge_count;\n        result._edge_positions.assign(_edge_count,\
    \ {});\n        for (int v = 0; v < _n; v++) {\n            for (const auto& e\
    \ : _g[v]) {\n                int idx = int(result._g[e.to].size());\n       \
    \         result._g[e.to].push_back(edge_type(e.to, e.from, e.cost, e.id, e.alive));\n\
    \                if (0 <= e.id && e.id < _edge_count) result._edge_positions[e.id].push_back({e.to,\
    \ idx});\n            }\n        }\n        return result;\n    }\n};\n\n}  //\
    \ namespace graph\n}  // namespace m1une\n\n\n#line 1 \"graph/tree/detail/path_sum.hpp\"\
    \n\n\n\n#line 7 \"graph/tree/detail/path_sum.hpp\"\n\nnamespace m1une::tree::internal\
    \ {\n\n// Cancel each branch's shared prefix before adding the two contributions.\n\
    // With signed weights even a single branch may exceed T before cancellation.\n\
    template <class T>\nT path_sum(const T& first, const T& second, const T& above_first,\
    \ const T& above_second) {\n    if constexpr (std::numeric_limits<T>::is_integer\
    \ && sizeof(T) <= 8) {\n        using Wide = std::conditional_t<(sizeof(T) <=\
    \ 4), long long, __int128_t>;\n        const Wide sum = (Wide(first) - above_first)\
    \ + (Wide(second) - above_second);\n        assert(std::numeric_limits<T>::lowest()\
    \ <= sum && sum <= std::numeric_limits<T>::max());\n        return T(sum);\n \
    \   } else {\n        return (first - above_first) + (second - above_second);\n\
    \    }\n}\n\n}  // namespace m1une::tree::internal\n\n\n#line 13 \"graph/tree/heavy_light_decomposition.hpp\"\
    \n\nnamespace m1une {\nnamespace tree {\n\nstruct HldPathSegment {\n    int l;\n\
    \    int r;\n    bool reversed;\n};\n\ntemplate <class T = int>\nstruct HeavyLightDecomposition\
    \ {\n    using cost_type = T;\n    using edge_type = m1une::graph::Edge<T>;\n\n\
    \    int root;\n    std::vector<int> parent;\n    std::vector<int> parent_edge;\n\
    \    std::vector<int> depth;\n    std::vector<T> dist;\n    std::vector<int> subtree_size;\n\
    \    std::vector<int> heavy;\n    std::vector<int> head;\n    std::vector<int>\
    \ tin;\n    std::vector<int> tout;\n    std::vector<int> order;\n\n   private:\n\
    \    int _n;\n\n    void check_vertex(int v) const {\n        assert(0 <= v &&\
    \ v < _n);\n        assert(tin[v] != -1);\n    }\n\n   public:\n    HeavyLightDecomposition()\
    \ : root(-1), _n(0) {}\n    explicit HeavyLightDecomposition(const m1une::graph::Graph<T>&\
    \ g, int root_ = 0) {\n        build(g, root_);\n    }\n\n    void build(const\
    \ m1une::graph::Graph<T>& g, int root_ = 0) {\n        _n = g.size();\n      \
    \  root = _n == 0 ? -1 : root_;\n        parent.assign(_n, -2);\n        parent_edge.assign(_n,\
    \ -1);\n        depth.assign(_n, 0);\n        dist.assign(_n, T(0));\n       \
    \ subtree_size.assign(_n, 1);\n        heavy.assign(_n, -1);\n        head.assign(_n,\
    \ -1);\n        tin.assign(_n, -1);\n        tout.assign(_n, -1);\n        order.clear();\n\
    \        order.reserve(_n);\n        if (_n == 0) return;\n        assert(0 <=\
    \ root && root < _n);\n\n        std::vector<int> dfs_order;\n        dfs_order.reserve(_n);\n\
    \        std::vector<int> stack = {root};\n        parent[root] = -1;\n      \
    \  while (!stack.empty()) {\n            int v = stack.back();\n            stack.pop_back();\n\
    \            dfs_order.push_back(v);\n            for (const auto& e : g[v]) {\n\
    \                if (!e.alive) continue;\n                if (parent[e.to] !=\
    \ -2) continue;\n                parent[e.to] = v;\n                parent_edge[e.to]\
    \ = e.id;\n                depth[e.to] = depth[v] + 1;\n                dist[e.to]\
    \ = dist[v] + e.cost;\n                stack.push_back(e.to);\n            }\n\
    \        }\n\n        for (int i = int(dfs_order.size()) - 1; i >= 0; i--) {\n\
    \            int v = dfs_order[i];\n            if (parent[v] == -1) continue;\n\
    \            int p = parent[v];\n            subtree_size[p] += subtree_size[v];\n\
    \            if (heavy[p] == -1 || subtree_size[heavy[p]] < subtree_size[v]) heavy[p]\
    \ = v;\n        }\n\n        order.assign(dfs_order.size(), -1);\n        int\
    \ timer = 0;\n        std::vector<std::pair<int, int>> starts = {std::pair<int,\
    \ int>{root, root}};\n        while (!starts.empty()) {\n            auto [start,\
    \ h] = starts.back();\n            starts.pop_back();\n            for (int v\
    \ = start; v != -1; v = heavy[v]) {\n                head[v] = h;\n          \
    \      tin[v] = timer;\n                order[timer++] = v;\n                for\
    \ (auto it = g[v].rbegin(); it != g[v].rend(); ++it) {\n                    if\
    \ (!it->alive) continue;\n                    int to = it->to;\n             \
    \       if (parent[to] != v || to == heavy[v]) continue;\n                   \
    \ starts.push_back({to, to});\n                }\n            }\n        }\n \
    \       for (int i = int(dfs_order.size()) - 1; i >= 0; i--) {\n            int\
    \ v = dfs_order[i];\n            tout[v] = tin[v] + subtree_size[v];\n       \
    \ }\n    }\n\n    int size() const {\n        return _n;\n    }\n\n    bool empty()\
    \ const {\n        return _n == 0;\n    }\n\n    bool is_ancestor(int u, int v)\
    \ const {\n        check_vertex(u);\n        check_vertex(v);\n        return\
    \ tin[u] <= tin[v] && tout[v] <= tout[u];\n    }\n\n    int lca(int u, int v)\
    \ const {\n        check_vertex(u);\n        check_vertex(v);\n        while (head[u]\
    \ != head[v]) {\n            if (depth[head[u]] < depth[head[v]]) std::swap(u,\
    \ v);\n            u = parent[head[u]];\n        }\n        return depth[u] <\
    \ depth[v] ? u : v;\n    }\n\n    int lca(int u, int v, int r) const {\n     \
    \   const int x = lca(u, v);\n        if (!is_ancestor(x, r)) return x;\n    \
    \    const int y = lca(u, r);\n        return x == y ? lca(v, r) : y;\n    }\n\
    \n    int parent_with_root(int v, int r) const {\n        if (!is_ancestor(v,\
    \ r)) return parent[v];\n        if (v == r) return -1;\n        return kth_ancestor(r,\
    \ depth[r] - depth[v] - 1);\n    }\n\n    int subtree_size_with_root(int v, int\
    \ r) const {\n        const int p = parent_with_root(v, r);\n        if (p ==\
    \ -1) return int(order.size());\n        if (p == parent[v]) return subtree_size[v];\n\
    \        return int(order.size()) - subtree_size[p];\n    }\n\n    int dist_edges(int\
    \ u, int v) const {\n        int w = lca(u, v);\n        return depth[u] + depth[v]\
    \ - 2 * depth[w];\n    }\n\n    T dist_cost(int u, int v) const {\n        int\
    \ w = lca(u, v);\n        return internal::path_sum(dist[u], dist[v], dist[w],\
    \ dist[w]);\n    }\n\n    int kth_ancestor(int v, int k) const {\n        check_vertex(v);\n\
    \        assert(0 <= k);\n        while (v != -1) {\n            int h = head[v];\n\
    \            int len = depth[v] - depth[h];\n            if (k <= len) return\
    \ order[tin[v] - k];\n            k -= len + 1;\n            v = parent[h];\n\
    \        }\n        return -1;\n    }\n\n    int jump(int from, int to, int k)\
    \ const {\n        check_vertex(from);\n        check_vertex(to);\n        assert(0\
    \ <= k);\n        int w = lca(from, to);\n        int up_len = depth[from] - depth[w];\n\
    \        int down_len = depth[to] - depth[w];\n        if (up_len + down_len <\
    \ k) return -1;\n        if (k <= up_len) return kth_ancestor(from, k);\n    \
    \    return kth_ancestor(to, down_len - (k - up_len));\n    }\n\n    std::pair<int,\
    \ int> subtree_range(int v, bool edge = false) const {\n        check_vertex(v);\n\
    \        return {tin[v] + (edge ? 1 : 0), tout[v]};\n    }\n\n    std::array<std::pair<int,\
    \ int>, 2> subtree_ranges(int v, int r, bool edge = false) const {\n        const\
    \ int p = parent_with_root(v, r);\n        const int n = int(order.size());\n\
    \        if (p == -1) return {std::pair{int(edge), n}, std::pair{n, n}};\n   \
    \     if (p == parent[v]) return {subtree_range(v, edge), std::pair{n, n}};\n\
    \        // In edge mode position 0 is unused and tin[p] is the boundary edge.\n\
    \        return {std::pair{int(edge), tin[p]}, std::pair{tout[p], n}};\n    }\n\
    \n    template <class F>\n    void for_each_path(int u, int v, F f, bool edge\
    \ = false) const {\n        check_vertex(u);\n        check_vertex(v);\n     \
    \   // Every light edge at least doubles the subtree size on the way up.\n   \
    \     std::array<HldPathSegment, std::numeric_limits<unsigned>::digits> down;\n\
    \        int count = 0;\n        while (head[u] != head[v]) {\n            if\
    \ (depth[head[u]] >= depth[head[v]]) {\n                f(tin[head[u]], tin[u]\
    \ + 1, true);\n                u = parent[head[u]];\n            } else {\n  \
    \              down[count++] = {tin[head[v]], tin[v] + 1, false};\n          \
    \      v = parent[head[v]];\n            }\n        }\n\n        if (depth[u]\
    \ >= depth[v]) {\n            if (!edge || u != v) f(tin[v] + int(edge), tin[u]\
    \ + 1, true);\n        } else {\n            f(tin[u] + int(edge), tin[v] + 1,\
    \ false);\n        }\n        while (count > 0) {\n            const auto& segment\
    \ = down[--count];\n            f(segment.l, segment.r, segment.reversed);\n \
    \       }\n    }\n\n    std::vector<HldPathSegment> path_segments(int u, int v,\
    \ bool edge = false) const {\n        std::vector<HldPathSegment> result;\n  \
    \      for_each_path(u, v, [&](int l, int r, bool reversed) {\n            result.push_back({l,\
    \ r, reversed});\n        }, edge);\n        return result;\n    }\n};\n\n}  //\
    \ namespace tree\n}  // namespace m1une\n\n\n#line 14 \"graph/tree/lazy_path_product.hpp\"\
    \n\nnamespace m1une::tree {\n\ntemplate <m1une::acted_monoid::IsActedMonoid AM,\
    \ class EdgeCost = int, bool EdgeValues = false>\nclass LazyTreePathProduct {\n\
    \   public:\n    using value_type = typename AM::value_type;\n    using operator_type\
    \ = typename AM::operator_type;\n\n   private:\n    using F = operator_type;\n\
    \    static constexpr bool shifted = requires(F f) { AM::op_shift(f, 0LL); };\n\
    \    static_assert(!shifted || requires(F f) { AM::op_reverse(f, 1LL); },\n  \
    \                \"position-dependent path actions require op_reverse\");\n\n\
    \    struct Both : m1une::monoid::Bidirectional<AM> {\n        using value_type\
    \ = typename m1une::monoid::Bidirectional<AM>::value_type;\n        using operator_type\
    \ = F;\n        static F op_id() { return AM::op_id(); }\n        static F op_comp(const\
    \ F& f, const F& g) { return AM::op_comp(f, g); }\n        static F op_shift(const\
    \ F& f, long long i) requires shifted {\n            return AM::op_shift(f, i);\n\
    \        }\n        static value_type mapping(const F& f, const value_type& x)\
    \ {\n            if constexpr (shifted) {\n                const auto len = [&]\
    \ {\n                    if constexpr (requires { AM::size(x.forward); }) return\
    \ AM::size(x.forward);\n                    else return x.forward.size;\n    \
    \            }();\n                return {AM::mapping(f, x.forward), AM::mapping(AM::op_reverse(f,\
    \ len), x.backward)};\n            } else {\n                return {AM::mapping(f,\
    \ x.forward), AM::mapping(f, x.backward)};\n            }\n        }\n    };\n\
    \n    using Stored = std::conditional_t<Both::commutative, AM, Both>;\n    using\
    \ Node = typename Stored::value_type;\n    HeavyLightDecomposition<EdgeCost> _hld;\n\
    \    std::vector<int> _edge_pos;\n    m1une::ds::LazySegtree<Stored> _tree;\n\n\
    \    int position(int i) const {\n        assert(0 <= i && i < size());\n    \
    \    if constexpr (EdgeValues) return _edge_pos[i];\n        else return _hld.tin[i];\n\
    \    }\n\n    template <class U>\n    static Node make(const U& x, int i) {\n\
    \        value_type value = [&]() -> value_type {\n            if constexpr (std::same_as<U,\
    \ value_type>) return x;\n            else if constexpr (requires { AM::make(x);\
    \ }) return AM::make(x);\n            else if constexpr (requires { AM::make(x,\
    \ i); }) return AM::make(x, i);\n            else return static_cast<value_type>(x);\n\
    \        }();\n        if constexpr (Both::commutative) return value;\n      \
    \  else return Both::make(value);\n    }\n\n    static value_type read(Node node,\
    \ bool reversed = false) {\n        if constexpr (Both::commutative) return node;\n\
    \        else return reversed ? std::move(node.backward) : std::move(node.forward);\n\
    \    }\n\n    // Offsets follow the requested traversal, even across chain boundaries.\n\
    \    void apply_segment(int l, int r, bool reversed, const F& f, int offset) {\n\
    \        if (l == r) return;\n        if constexpr (shifted) {\n            F\
    \ tag = AM::op_shift(f, offset);\n            if (reversed) tag = AM::op_reverse(tag,\
    \ r - l);\n            _tree.apply(l, r, tag);\n        } else {\n           \
    \ _tree.apply(l, r, f);\n        }\n    }\n\n   public:\n    template <class U\
    \ = value_type>\n    explicit LazyTreePathProduct(const m1une::graph::Graph<EdgeCost>&\
    \ graph,\n                                 const std::vector<U>& values, int root\
    \ = 0)\n        : _hld(graph, root) {\n        const int n = graph.size();\n \
    \       assert(graph.edge_count() == (n ? n - 1 : 0));\n        assert(int(_hld.order.size())\
    \ == n);\n        if constexpr (EdgeValues) {\n            _edge_pos.resize(graph.edge_count());\n\
    \            for (int v : _hld.order) {\n                if (v != root) _edge_pos[_hld.parent_edge[v]]\
    \ = _hld.tin[v];\n            }\n        }\n        assert(int(values.size())\
    \ == size());\n        std::vector<Node> base(n, Stored::id());\n        for (int\
    \ i = 0; i < size(); ++i) base[position(i)] = make(values[i], i);\n        _tree\
    \ = m1une::ds::LazySegtree<Stored>(std::move(base));\n    }\n\n    int size()\
    \ const { return EdgeValues ? int(_edge_pos.size()) : _hld.size(); }\n    const\
    \ HeavyLightDecomposition<EdgeCost>& hld() const { return _hld; }\n\n    template\
    \ <class U = value_type>\n    void set(int i, const U& value) {\n        _tree.set(position(i),\
    \ make(value, i));\n    }\n\n    value_type get(int i) { return read(_tree.get(position(i)));\
    \ }\n    void apply(int i, const F& f) { _tree.apply(position(i), f); }\n\n  \
    \  void apply(int u, int v, const F& f) {\n        int offset = 0;\n        _hld.for_each_path(u,\
    \ v, [&](int l, int r, bool reversed) {\n            apply_segment(l, r, reversed,\
    \ f, offset);\n            offset += r - l;\n        }, EdgeValues);\n    }\n\n\
    \    value_type prod(int u, int v) {\n        value_type result = AM::id();\n\
    \        _hld.for_each_path(u, v, [&](int l, int r, bool reversed) {\n       \
    \     result = AM::op(result, read(_tree.prod(l, r), reversed));\n        }, EdgeValues);\n\
    \        return result;\n    }\n\n    template <class Pred>\n    int max_prefix(int\
    \ u, int v, Pred f) {\n        return internal::search_path<EdgeValues, AM>(_hld,\
    \ _tree, u, v, f, read).first;\n    }\n\n    template <class Pred>\n    int first_false(int\
    \ u, int v, Pred f) {\n        return internal::search_path<EdgeValues, AM>(_hld,\
    \ _tree, u, v, f, read).second;\n    }\n\n    void subtree_apply(int v, const\
    \ F& f) {\n        auto [l, r] = _hld.subtree_range(v, EdgeValues);\n        apply_segment(l,\
    \ r, false, f, 0);\n    }\n\n    void subtree_apply(int v, int root, const F&\
    \ f) {\n        int offset = 0;\n        for (auto [l, r] : _hld.subtree_ranges(v,\
    \ root, EdgeValues)) {\n            apply_segment(l, r, false, f, offset);\n \
    \           offset += r - l;\n        }\n    }\n\n    value_type subtree_prod(int\
    \ v) {\n        auto [l, r] = _hld.subtree_range(v, EdgeValues);\n        return\
    \ read(_tree.prod(l, r));\n    }\n\n    value_type subtree_prod(int v, int root)\
    \ {\n        auto [a, b] = _hld.subtree_ranges(v, root, EdgeValues);\n       \
    \ auto result = read(_tree.prod(a.first, a.second));\n        if (b.first == b.second)\
    \ return result;\n        return AM::op(result, read(_tree.prod(b.first, b.second)));\n\
    \    }\n};\n\ntemplate <m1une::acted_monoid::IsActedMonoid AM, class EdgeCost\
    \ = int>\nusing LazyTreeEdgePathProduct = LazyTreePathProduct<AM, EdgeCost, true>;\n\
    \n}  // namespace m1une::tree\n\n\n#line 1 \"graph/tree/rooted_tree.hpp\"\n\n\n\
    \n#line 7 \"graph/tree/rooted_tree.hpp\"\n\n#line 1 \"graph/tree/detail/level_ancestor.hpp\"\
    \n\n\n\n#line 6 \"graph/tree/detail/level_ancestor.hpp\"\n\nnamespace m1une::tree::internal\
    \ {\n\n// A longest-child decomposition with each chain extended upward by its\n\
    // own length. Roots have depth zero, even when their parent is on a cycle.\n\
    class AncestorLadders {\n    std::vector<int> position, ladder;\n\n   public:\n\
    \    // Parents precede their children in order.\n    void build(const std::vector<int>&\
    \ order, const std::vector<int>& parent,\n               const std::vector<int>&\
    \ depth) {\n        position.assign(parent.size(), 0);\n        ladder.clear();\n\
    \        ladder.reserve(2 * order.size());\n        std::vector<int> child(parent.size(),\
    \ -1);\n        // Reuse position for the height until all longest children are\
    \ known.\n        for (auto it = order.rbegin(); it != order.rend(); ++it) {\n\
    \            int v = *it;\n            if (depth[v] == 0) continue;\n        \
    \    int p = parent[v];\n            if (position[p] <= position[v]) {\n     \
    \           position[p] = position[v] + 1;\n                child[p] = v;\n  \
    \          }\n        }\n        for (int leaf : order) {\n            if (child[leaf]\
    \ != -1) continue;\n            int v = leaf;\n            while (true) {\n  \
    \              position[v] = int(ladder.size());\n                ladder.push_back(v);\n\
    \                if (!depth[v] || child[parent[v]] != v) break;\n            \
    \    v = parent[v];\n            }\n            int length = depth[leaf] - depth[v]\
    \ + 1;\n            while (length-- && depth[v]) {\n                v = parent[v];\n\
    \                ladder.push_back(v);\n            }\n        }\n    }\n\n   \
    \ // Requires 0 <= k <= depth[v]. The first jump lands at a vertex\n    // of\
    \ height >= 2^bit, so its ladder covers the whole remainder.\n    int ancestor(const\
    \ std::vector<std::vector<int>>& up, int v, int k) const {\n        if (!k) return\
    \ v;\n        int bit = std::bit_width(unsigned(k)) - 1;\n        int u = up[bit][v];\n\
    \        return ladder[position[u] + (k - (1 << bit))];\n    }\n};\n\n}  // namespace\
    \ m1une::tree::internal\n\n\n#line 11 \"graph/tree/rooted_tree.hpp\"\n\nnamespace\
    \ m1une {\nnamespace tree {\n\ntemplate <class T = int>\nstruct RootedTree {\n\
    \    using cost_type = T;\n    using edge_type = m1une::graph::Edge<T>;\n\n  \
    \  int root;\n    std::vector<int> parent;\n    std::vector<int> parent_edge;\n\
    \    std::vector<int> depth;\n    std::vector<T> dist;\n    std::vector<int> subtree_size;\n\
    \    std::vector<int> tin;\n    std::vector<int> tout;\n    std::vector<int> order;\n\
    \    std::vector<std::vector<int>> up;\n\n   private:\n    int _n;\n    int _log;\n\
    \    internal::AncestorLadders _ladders;\n\n    void check_vertex(int v) const\
    \ {\n        assert(0 <= v && v < _n);\n        assert(tin[v] != -1);\n    }\n\
    \n   public:\n    RootedTree() : root(-1), _n(0), _log(0) {}\n    explicit RootedTree(const\
    \ m1une::graph::Graph<T>& g, int root_ = 0) {\n        build(g, root_);\n    }\n\
    \n    void build(const m1une::graph::Graph<T>& g, int root_ = 0) {\n        _n\
    \ = g.size();\n        root = _n == 0 ? -1 : root_;\n        _log = 1;\n     \
    \   while ((1U << _log) <= (unsigned int)(std::max(1, _n))) _log++;\n\n      \
    \  parent.assign(_n, -1);\n        parent_edge.assign(_n, -1);\n        depth.assign(_n,\
    \ 0);\n        dist.assign(_n, T(0));\n        subtree_size.assign(_n, 0);\n \
    \       tin.assign(_n, -1);\n        tout.assign(_n, -1);\n        order.clear();\n\
    \        order.reserve(_n);\n        up.assign(_log, std::vector<int>(_n, -1));\n\
    \n        if (_n == 0) {\n            _ladders = {};\n            return;\n  \
    \      }\n        assert(0 <= root && root < _n);\n\n        struct Frame {\n\
    \            int v;\n            int state;\n        };\n\n        std::vector<char>\
    \ visited(_n, false);\n        std::vector<Frame> stack;\n        stack.push_back({root,\
    \ 0});\n        visited[root] = true;\n        int timer = 0;\n\n        while\
    \ (!stack.empty()) {\n            Frame frame = stack.back();\n            stack.pop_back();\n\
    \            int v = frame.v;\n            if (frame.state == 0) {\n         \
    \       tin[v] = timer++;\n                order.push_back(v);\n             \
    \   up[0][v] = parent[v];\n                for (int k = 1; k < _log; k++) {\n\
    \                    int p = up[k - 1][v];\n                    up[k][v] = p ==\
    \ -1 ? -1 : up[k - 1][p];\n                }\n\n                stack.push_back({v,\
    \ 1});\n                const auto& adj = g[v];\n                for (int i =\
    \ int(adj.size()) - 1; i >= 0; i--) {\n                    const auto& e = adj[i];\n\
    \                    if (!e.alive) continue;\n                    if (visited[e.to])\
    \ continue;\n                    visited[e.to] = true;\n                    parent[e.to]\
    \ = v;\n                    parent_edge[e.to] = e.id;\n                    depth[e.to]\
    \ = depth[v] + 1;\n                    dist[e.to] = dist[v] + e.cost;\n      \
    \              stack.push_back({e.to, 0});\n                }\n            } else\
    \ {\n                subtree_size[v]++;\n                if (parent[v] != -1)\
    \ subtree_size[parent[v]] += subtree_size[v];\n                tout[v] = timer;\n\
    \            }\n        }\n        _ladders.build(order, parent, depth);\n   \
    \ }\n\n    int size() const {\n        return _n;\n    }\n\n    bool empty() const\
    \ {\n        return _n == 0;\n    }\n\n    int log() const {\n        return _log;\n\
    \    }\n\n    bool is_ancestor(int u, int v) const {\n        check_vertex(u);\n\
    \        check_vertex(v);\n        return tin[u] <= tin[v] && tout[v] <= tout[u];\n\
    \    }\n\n    bool in_subtree(int v, int u) const {\n        return is_ancestor(u,\
    \ v);\n    }\n\n    int kth_ancestor(int v, int k) const {\n        check_vertex(v);\n\
    \        assert(0 <= k);\n        if (k > depth[v]) return -1;\n        return\
    \ _ladders.ancestor(up, v, k);\n    }\n\n    int lca(int u, int v) const {\n \
    \       check_vertex(u);\n        check_vertex(v);\n        if (depth[u] < depth[v])\
    \ std::swap(u, v);\n        u = kth_ancestor(u, depth[u] - depth[v]);\n      \
    \  if (u == v) return u;\n        for (int k = _log - 1; k >= 0; k--) {\n    \
    \        if (up[k][u] != up[k][v]) {\n                u = up[k][u];\n        \
    \        v = up[k][v];\n            }\n        }\n        return parent[u];\n\
    \    }\n\n    int dist_edges(int u, int v) const {\n        int w = lca(u, v);\n\
    \        return depth[u] + depth[v] - 2 * depth[w];\n    }\n\n    T dist_cost(int\
    \ u, int v) const {\n        int w = lca(u, v);\n        return internal::path_sum(dist[u],\
    \ dist[v], dist[w], dist[w]);\n    }\n\n    int jump(int from, int to, int k)\
    \ const {\n        check_vertex(from);\n        check_vertex(to);\n        assert(0\
    \ <= k);\n        int w = lca(from, to);\n        int up_len = depth[from] - depth[w];\n\
    \        int down_len = depth[to] - depth[w];\n        if (up_len + down_len <\
    \ k) return -1;\n        if (k <= up_len) return kth_ancestor(from, k);\n    \
    \    return kth_ancestor(to, down_len - (k - up_len));\n    }\n\n    std::vector<int>\
    \ path(int u, int v) const {\n        check_vertex(u);\n        check_vertex(v);\n\
    \        int w = lca(u, v);\n        std::vector<int> a, b;\n        for (int\
    \ x = u; x != w; x = parent[x]) a.push_back(x);\n        a.push_back(w);\n   \
    \     for (int x = v; x != w; x = parent[x]) b.push_back(x);\n        std::reverse(b.begin(),\
    \ b.end());\n        a.insert(a.end(), b.begin(), b.end());\n        return a;\n\
    \    }\n\n    std::vector<int> path_edges(int u, int v) const {\n        check_vertex(u);\n\
    \        check_vertex(v);\n        int w = lca(u, v);\n        std::vector<int>\
    \ a, b;\n        for (int x = u; x != w; x = parent[x]) a.push_back(parent_edge[x]);\n\
    \        for (int x = v; x != w; x = parent[x]) b.push_back(parent_edge[x]);\n\
    \        std::reverse(b.begin(), b.end());\n        a.insert(a.end(), b.begin(),\
    \ b.end());\n        return a;\n    }\n\n    std::pair<int, int> subtree_range(int\
    \ v) const {\n        check_vertex(v);\n        return {tin[v], tout[v]};\n  \
    \  }\n\n    std::vector<int> subtree_vertices(int v) const {\n        check_vertex(v);\n\
    \        return std::vector<int>(order.begin() + tin[v], order.begin() + tout[v]);\n\
    \    }\n};\n\n}  // namespace tree\n}  // namespace m1une\n\n\n#line 1 \"utilities/fast_io.hpp\"\
    \n\n\n\n#line 6 \"utilities/fast_io.hpp\"\n#include <cerrno>\n#include <charconv>\n\
    #include <cstddef>\n#include <cstdio>\n#include <cstdlib>\n#include <cstdint>\n\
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
    \ m1une\n\n\n#line 10 \"verify/graph/tree/lazy_path_product.test.cpp\"\n\n#line\
    \ 12 \"verify/graph/tree/lazy_path_product.test.cpp\"\n#include <random>\n#line\
    \ 14 \"verify/graph/tree/lazy_path_product.test.cpp\"\n\nusing namespace m1une::tree;\n\
    using namespace m1une::acted_monoid;\n\ntemplate <bool Edge>\nvoid check() {\n\
    \    std::mt19937 rng(6029 + Edge);\n    for (int n = 1; n <= 24; ++n) {\n   \
    \     m1une::graph::Graph<> g(n);\n        for (int i = 1; i < n; ++i) g.add_edge(i,\
    \ rng() % i);\n        const int root = rng() % n;\n        RootedTree ref(g,\
    \ root);\n        std::vector<long long> a(n - Edge), b(n - Edge);\n        std::vector<int>\
    \ bits(n - Edge);\n        LazyTreePathProduct<RangeAffineRangeSum<long long>,\
    \ int, Edge> affine(g, a, root);\n        LazyTreePathProduct<RangeLinearAddRangeSum<long\
    \ long>, int, Edge> linear(g, b, root);\n        LazyTreePathProduct<RangeFlipRangeBinaryInversion<>,\
    \ int, Edge> flip(g, bits, root);\n        for (int step = 0; step < 300; ++step)\
    \ {\n            int u = rng() % n, v = rng() % n;\n            const int kind\
    \ = rng() % 3;\n            if (kind == 1) v = root;\n            std::vector<int>\
    \ ids;\n            if (kind == 0) {\n                ids = Edge ? ref.path_edges(u,\
    \ v) : ref.path(u, v);\n            } else {\n                RootedTree rerooted(g,\
    \ v);\n                for (int x : affine.hld().order) {\n                  \
    \  if (!rerooted.is_ancestor(u, x)) continue;\n                    if (!Edge)\
    \ ids.push_back(x);\n                    else if (x != root && rerooted.is_ancestor(u,\
    \ ref.parent[x])) {\n                        ids.push_back(ref.parent_edge[x]);\n\
    \                    }\n                }\n            }\n            if (step\
    \ % 11 == 0 && !a.empty()) {\n                const int i = rng() % a.size();\n\
    \                affine.set(i, a[i] = step);\n                linear.apply(i,\
    \ {1, 7});\n                b[i] += 7;\n                flip.set(i, bits[i] =\
    \ rng() % 2);\n                assert(affine.get(i).sum == a[i] && linear.get(i).sum\
    \ == b[i]);\n                assert(flip.get(i).ones == bits[i]);\n          \
    \  }\n            if (kind == 0) {\n                // Inversion counts are monotone,\
    \ but depend on path direction.\n                long long limit = rng() % 8;\n\
    \                long long ones = 0, inv = 0;\n                int length = 0;\n\
    \                for (int i : ids) {\n                    if (bits[i]) ++ones;\n\
    \                    else inv += ones;\n                    if (inv > limit) break;\n\
    \                    ++length;\n                }\n                auto fits =\
    \ [&](const auto& x) {\n                    assert(x.ones + x.zeros <= int(ids.size()));\n\
    \                    return x.inversions <= limit;\n                };\n     \
    \           assert(flip.max_prefix(u, v, fits) == length);\n                assert(flip.first_false(u,\
    \ v, fits) == (length == int(ids.size()) ? -1 : ids[length]));\n             \
    \   int k = rng() % (ids.size() + 1);\n                auto short_enough = [&](const\
    \ auto& x) {\n                    long long sum = 0;\n                    assert(x.size\
    \ <= int(ids.size()));\n                    for (int j = 0; j < x.size; ++j) sum\
    \ += b[ids[j]];\n                    assert(x.sum == sum);\n                 \
    \   return x.size <= k;\n                };\n                assert(linear.max_prefix(u,\
    \ v, short_enough) == k);\n                assert(linear.first_false(u, v, short_enough)\
    \ == (k == int(ids.size()) ? -1 : ids[k]));\n            }\n            if (rng()\
    \ % 2) {\n                int mul = int(rng() % 3) - 1, add = int(rng() % 31)\
    \ - 15;\n                auto update = [&](auto& tree, auto f) {\n           \
    \         if (kind == 0) tree.apply(u, v, f);\n                    if (kind ==\
    \ 1) tree.subtree_apply(u, f);\n                    if (kind == 2) tree.subtree_apply(u,\
    \ v, f);\n                };\n                update(affine, std::pair{mul, add});\n\
    \                update(linear, std::pair{add, mul});\n                update(flip,\
    \ true);\n                int j = 0;\n                for (int i : ids) {\n  \
    \                  a[i] = mul * a[i] + add;\n                    b[i] += add *\
    \ j++ + mul;\n                    bits[i] ^= 1;\n                }\n         \
    \   } else {\n                auto query = [&](auto& tree) {\n               \
    \     if (kind == 0) return tree.prod(u, v);\n                    if (kind ==\
    \ 1) return tree.subtree_prod(u);\n                    return tree.subtree_prod(u,\
    \ v);\n                };\n                long long sa = 0, sb = 0, ones = 0,\
    \ inv = 0;\n                for (int i : ids) {\n                    sa += a[i];\n\
    \                    sb += b[i];\n                    if (bits[i]) ++ones;\n \
    \                   else inv += ones;\n                }\n                assert(query(affine).sum\
    \ == sa && query(linear).sum == sb);\n                const auto x = query(flip);\n\
    \                assert(x.ones == ones && x.inversions == inv && x.zeros + ones\
    \ == int(ids.size()));\n            }\n        }\n    }\n}\n\nint main() {\n \
    \   check<false>();\n    check<true>();\n    m1une::utilities::FastInput in;\n\
    \    m1une::utilities::FastOutput out;\n    int n, q;\n    if (!in.read(n, q))\
    \ return 0;\n    std::vector<long long> values(n);\n    in.read(values);\n   \
    \ m1une::graph::Graph<> graph(n);\n    for (int i = 1; i < n; ++i) {\n       \
    \ int u, v;\n        in >> u >> v;\n        graph.add_edge(u, v);\n    }\n   \
    \ LazyTreePathProduct<RangeAddRangeSum<long long>> tree(graph, values);\n    while\
    \ (q--) {\n        int t, u, x;\n        in >> t >> u >> x;\n        if (t ==\
    \ 0) tree.apply(u, u, x);\n        else out.println(tree.prod(u, x).sum);\n  \
    \  }\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/vertex_add_path_sum\"\n\
    \n#include \"../../../acted_monoid/range_add_range_sum.hpp\"\n#include \"../../../acted_monoid/range_affine_range_sum.hpp\"\
    \n#include \"../../../acted_monoid/range_linear_add_range_sum.hpp\"\n#include\
    \ \"../../../acted_monoid/range_flip_range_binary_inversion.hpp\"\n#include \"\
    ../../../graph/tree/lazy_path_product.hpp\"\n#include \"../../../graph/tree/rooted_tree.hpp\"\
    \n#include \"../../../utilities/fast_io.hpp\"\n\n#include <cassert>\n#include\
    \ <random>\n#include <vector>\n\nusing namespace m1une::tree;\nusing namespace\
    \ m1une::acted_monoid;\n\ntemplate <bool Edge>\nvoid check() {\n    std::mt19937\
    \ rng(6029 + Edge);\n    for (int n = 1; n <= 24; ++n) {\n        m1une::graph::Graph<>\
    \ g(n);\n        for (int i = 1; i < n; ++i) g.add_edge(i, rng() % i);\n     \
    \   const int root = rng() % n;\n        RootedTree ref(g, root);\n        std::vector<long\
    \ long> a(n - Edge), b(n - Edge);\n        std::vector<int> bits(n - Edge);\n\
    \        LazyTreePathProduct<RangeAffineRangeSum<long long>, int, Edge> affine(g,\
    \ a, root);\n        LazyTreePathProduct<RangeLinearAddRangeSum<long long>, int,\
    \ Edge> linear(g, b, root);\n        LazyTreePathProduct<RangeFlipRangeBinaryInversion<>,\
    \ int, Edge> flip(g, bits, root);\n        for (int step = 0; step < 300; ++step)\
    \ {\n            int u = rng() % n, v = rng() % n;\n            const int kind\
    \ = rng() % 3;\n            if (kind == 1) v = root;\n            std::vector<int>\
    \ ids;\n            if (kind == 0) {\n                ids = Edge ? ref.path_edges(u,\
    \ v) : ref.path(u, v);\n            } else {\n                RootedTree rerooted(g,\
    \ v);\n                for (int x : affine.hld().order) {\n                  \
    \  if (!rerooted.is_ancestor(u, x)) continue;\n                    if (!Edge)\
    \ ids.push_back(x);\n                    else if (x != root && rerooted.is_ancestor(u,\
    \ ref.parent[x])) {\n                        ids.push_back(ref.parent_edge[x]);\n\
    \                    }\n                }\n            }\n            if (step\
    \ % 11 == 0 && !a.empty()) {\n                const int i = rng() % a.size();\n\
    \                affine.set(i, a[i] = step);\n                linear.apply(i,\
    \ {1, 7});\n                b[i] += 7;\n                flip.set(i, bits[i] =\
    \ rng() % 2);\n                assert(affine.get(i).sum == a[i] && linear.get(i).sum\
    \ == b[i]);\n                assert(flip.get(i).ones == bits[i]);\n          \
    \  }\n            if (kind == 0) {\n                // Inversion counts are monotone,\
    \ but depend on path direction.\n                long long limit = rng() % 8;\n\
    \                long long ones = 0, inv = 0;\n                int length = 0;\n\
    \                for (int i : ids) {\n                    if (bits[i]) ++ones;\n\
    \                    else inv += ones;\n                    if (inv > limit) break;\n\
    \                    ++length;\n                }\n                auto fits =\
    \ [&](const auto& x) {\n                    assert(x.ones + x.zeros <= int(ids.size()));\n\
    \                    return x.inversions <= limit;\n                };\n     \
    \           assert(flip.max_prefix(u, v, fits) == length);\n                assert(flip.first_false(u,\
    \ v, fits) == (length == int(ids.size()) ? -1 : ids[length]));\n             \
    \   int k = rng() % (ids.size() + 1);\n                auto short_enough = [&](const\
    \ auto& x) {\n                    long long sum = 0;\n                    assert(x.size\
    \ <= int(ids.size()));\n                    for (int j = 0; j < x.size; ++j) sum\
    \ += b[ids[j]];\n                    assert(x.sum == sum);\n                 \
    \   return x.size <= k;\n                };\n                assert(linear.max_prefix(u,\
    \ v, short_enough) == k);\n                assert(linear.first_false(u, v, short_enough)\
    \ == (k == int(ids.size()) ? -1 : ids[k]));\n            }\n            if (rng()\
    \ % 2) {\n                int mul = int(rng() % 3) - 1, add = int(rng() % 31)\
    \ - 15;\n                auto update = [&](auto& tree, auto f) {\n           \
    \         if (kind == 0) tree.apply(u, v, f);\n                    if (kind ==\
    \ 1) tree.subtree_apply(u, f);\n                    if (kind == 2) tree.subtree_apply(u,\
    \ v, f);\n                };\n                update(affine, std::pair{mul, add});\n\
    \                update(linear, std::pair{add, mul});\n                update(flip,\
    \ true);\n                int j = 0;\n                for (int i : ids) {\n  \
    \                  a[i] = mul * a[i] + add;\n                    b[i] += add *\
    \ j++ + mul;\n                    bits[i] ^= 1;\n                }\n         \
    \   } else {\n                auto query = [&](auto& tree) {\n               \
    \     if (kind == 0) return tree.prod(u, v);\n                    if (kind ==\
    \ 1) return tree.subtree_prod(u);\n                    return tree.subtree_prod(u,\
    \ v);\n                };\n                long long sa = 0, sb = 0, ones = 0,\
    \ inv = 0;\n                for (int i : ids) {\n                    sa += a[i];\n\
    \                    sb += b[i];\n                    if (bits[i]) ++ones;\n \
    \                   else inv += ones;\n                }\n                assert(query(affine).sum\
    \ == sa && query(linear).sum == sb);\n                const auto x = query(flip);\n\
    \                assert(x.ones == ones && x.inversions == inv && x.zeros + ones\
    \ == int(ids.size()));\n            }\n        }\n    }\n}\n\nint main() {\n \
    \   check<false>();\n    check<true>();\n    m1une::utilities::FastInput in;\n\
    \    m1une::utilities::FastOutput out;\n    int n, q;\n    if (!in.read(n, q))\
    \ return 0;\n    std::vector<long long> values(n);\n    in.read(values);\n   \
    \ m1une::graph::Graph<> graph(n);\n    for (int i = 1; i < n; ++i) {\n       \
    \ int u, v;\n        in >> u >> v;\n        graph.add_edge(u, v);\n    }\n   \
    \ LazyTreePathProduct<RangeAddRangeSum<long long>> tree(graph, values);\n    while\
    \ (q--) {\n        int t, u, x;\n        in >> t >> u >> x;\n        if (t ==\
    \ 0) tree.apply(u, u, x);\n        else out.println(tree.prod(u, x).sum);\n  \
    \  }\n}\n"
  dependsOn:
  - acted_monoid/range_add_range_sum.hpp
  - acted_monoid/range_affine_range_sum.hpp
  - acted_monoid/range_linear_add_range_sum.hpp
  - acted_monoid/range_flip_range_binary_inversion.hpp
  - monoid/binary_inversion.hpp
  - graph/tree/lazy_path_product.hpp
  - ds/segtree/lazy_segtree.hpp
  - acted_monoid/concept.hpp
  - math/bit_ceil.hpp
  - monoid/bidirectional.hpp
  - monoid/concept.hpp
  - graph/tree/detail/path_search.hpp
  - graph/tree/heavy_light_decomposition.hpp
  - graph/graph.hpp
  - graph/tree/detail/path_sum.hpp
  - graph/tree/rooted_tree.hpp
  - graph/tree/detail/level_ancestor.hpp
  - utilities/fast_io.hpp
  isVerificationFile: true
  path: verify/graph/tree/lazy_path_product.test.cpp
  requiredBy: []
  timestamp: '2026-12-25 01:10:31+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/graph/tree/lazy_path_product.test.cpp
layout: document
redirect_from:
- /verify/verify/graph/tree/lazy_path_product.test.cpp
- /verify/verify/graph/tree/lazy_path_product.test.cpp.html
title: verify/graph/tree/lazy_path_product.test.cpp
---
