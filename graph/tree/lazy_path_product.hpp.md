---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: acted_monoid/concept.hpp
    title: Acted Monoid Concept
  - icon: ':heavy_check_mark:'
    path: ds/segtree/lazy_segtree.hpp
    title: Lazy Segment Tree
  - icon: ':heavy_check_mark:'
    path: graph/graph.hpp
    title: Graph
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
    path: math/bit_ceil.hpp
    title: Bit Ceil
  - icon: ':heavy_check_mark:'
    path: monoid/bidirectional.hpp
    title: Bidirectional Monoid
  - icon: ':heavy_check_mark:'
    path: monoid/concept.hpp
    title: Monoid Concept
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
    path: verify/graph/tree/lazy_path_product.test.cpp
    title: verify/graph/tree/lazy_path_product.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/tree/tree_algorithms.test.cpp
    title: verify/graph/tree/tree_algorithms.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 1 \"graph/tree/lazy_path_product.hpp\"\n\n\n\n#include <cassert>\n\
    #include <concepts>\n#include <type_traits>\n#include <utility>\n#include <vector>\n\
    \n#line 1 \"ds/segtree/lazy_segtree.hpp\"\n\n\n\n#include <algorithm>\n#include\
    \ <bit>\n#line 10 \"ds/segtree/lazy_segtree.hpp\"\n\n#line 1 \"acted_monoid/concept.hpp\"\
    \n\n\n\n#line 5 \"acted_monoid/concept.hpp\"\n\nnamespace m1une {\nnamespace acted_monoid\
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
    };\n\n}  // namespace acted_monoid\n}  // namespace m1une\n\n\n#line 1 \"math/bit_ceil.hpp\"\
    \n\n\n\n#line 6 \"math/bit_ceil.hpp\"\n\nnamespace m1une {\nnamespace math {\n\
    \ntemplate <typename T>\nconstexpr T bit_ceil(T n) {\n    if (n <= 1) return 1;\n\
    \    if constexpr (std::is_integral_v<T> && !std::is_same_v<T, bool>) {\n    \
    \    using U = std::make_unsigned_t<T>;\n        return static_cast<T>(std::bit_ceil(static_cast<U>(n)));\n\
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
    \n}  // namespace m1une::tree\n\n\n"
  code: "#ifndef M1UNE_TREE_LAZY_PATH_PRODUCT_HPP\n#define M1UNE_TREE_LAZY_PATH_PRODUCT_HPP\
    \ 1\n\n#include <cassert>\n#include <concepts>\n#include <type_traits>\n#include\
    \ <utility>\n#include <vector>\n\n#include \"../../ds/segtree/lazy_segtree.hpp\"\
    \n#include \"../../monoid/bidirectional.hpp\"\n#include \"detail/path_search.hpp\"\
    \n#include \"heavy_light_decomposition.hpp\"\n\nnamespace m1une::tree {\n\ntemplate\
    \ <m1une::acted_monoid::IsActedMonoid AM, class EdgeCost = int, bool EdgeValues\
    \ = false>\nclass LazyTreePathProduct {\n   public:\n    using value_type = typename\
    \ AM::value_type;\n    using operator_type = typename AM::operator_type;\n\n \
    \  private:\n    using F = operator_type;\n    static constexpr bool shifted =\
    \ requires(F f) { AM::op_shift(f, 0LL); };\n    static_assert(!shifted || requires(F\
    \ f) { AM::op_reverse(f, 1LL); },\n                  \"position-dependent path\
    \ actions require op_reverse\");\n\n    struct Both : m1une::monoid::Bidirectional<AM>\
    \ {\n        using value_type = typename m1une::monoid::Bidirectional<AM>::value_type;\n\
    \        using operator_type = F;\n        static F op_id() { return AM::op_id();\
    \ }\n        static F op_comp(const F& f, const F& g) { return AM::op_comp(f,\
    \ g); }\n        static F op_shift(const F& f, long long i) requires shifted {\n\
    \            return AM::op_shift(f, i);\n        }\n        static value_type\
    \ mapping(const F& f, const value_type& x) {\n            if constexpr (shifted)\
    \ {\n                const auto len = [&] {\n                    if constexpr\
    \ (requires { AM::size(x.forward); }) return AM::size(x.forward);\n          \
    \          else return x.forward.size;\n                }();\n               \
    \ return {AM::mapping(f, x.forward), AM::mapping(AM::op_reverse(f, len), x.backward)};\n\
    \            } else {\n                return {AM::mapping(f, x.forward), AM::mapping(f,\
    \ x.backward)};\n            }\n        }\n    };\n\n    using Stored = std::conditional_t<Both::commutative,\
    \ AM, Both>;\n    using Node = typename Stored::value_type;\n    HeavyLightDecomposition<EdgeCost>\
    \ _hld;\n    std::vector<int> _edge_pos;\n    m1une::ds::LazySegtree<Stored> _tree;\n\
    \n    int position(int i) const {\n        assert(0 <= i && i < size());\n   \
    \     if constexpr (EdgeValues) return _edge_pos[i];\n        else return _hld.tin[i];\n\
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
    \n}  // namespace m1une::tree\n\n#endif  // M1UNE_TREE_LAZY_PATH_PRODUCT_HPP\n"
  dependsOn:
  - ds/segtree/lazy_segtree.hpp
  - acted_monoid/concept.hpp
  - math/bit_ceil.hpp
  - monoid/bidirectional.hpp
  - monoid/concept.hpp
  - graph/tree/detail/path_search.hpp
  - graph/tree/heavy_light_decomposition.hpp
  - graph/graph.hpp
  - graph/tree/detail/path_sum.hpp
  isVerificationFile: false
  path: graph/tree/lazy_path_product.hpp
  requiredBy:
  - graph/tree/all.hpp
  - graph/all.hpp
  timestamp: '2026-12-25 01:10:31+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/graph/range_edge_graph.test.cpp
  - verify/graph/tree/tree_algorithms.test.cpp
  - verify/graph/tree/lazy_path_product.test.cpp
  - verify/graph/graph_algorithms.test.cpp
documentation_of: graph/tree/lazy_path_product.hpp
layout: document
title: Lazy Tree Path Product
---

## Overview

`m1une::tree::LazyTreePathProduct<AM, EdgeCost>` applies updates to a path
or a subtree of a fixed tree and returns its ordered product. Use
`LazyTreeEdgePathProduct<AM, EdgeCost>` for edge values in edge ID order.
Both variants accept a different root for each subtree operation.

[Heavy-light decomposition](https://m1une.github.io/m1une_library/graph/tree/heavy_light_decomposition.hpp)
splits a path into directed intervals of a
[lazy segment tree](https://m1une.github.io/m1une_library/ds/segtree/lazy_segtree.hpp).
For point assignments alone see
[TreePathProduct](https://m1une.github.io/m1une_library/graph/tree/path_product.hpp).

## Requirements

- `AM` must satisfy [IsActedMonoid](https://m1une.github.io/m1une_library/acted_monoid/concept.hpp).
  Write `value_type` for `AM::value_type` and `F` for `AM::operator_type`.
  The action distributes over concatenation and `op_comp(f, g)` applies `g` first.
  When `AM::commutative` is true the tree stores one product per node.
  Otherwise it stores both directions.
- `EdgeCost` defaults to `int` and must hold all original root distances.
  Use a connected undirected tree built with `add_edge` and no deleted edges,
  or an empty tree. Set the third template argument `EdgeValues` to `true`
  via the edge alias. Give one value per vertex or edge in original ID order.
- Inputs of type `value_type` are stored directly. For other types the
  constructor and `set` try `AM::make(x)`, `AM::make(x, i)` with original
  ID `i`, then conversion to `value_type`.
- For position-dependent actions, provide `AM::op_shift(f, offset)` to
  start the action at the given offset and `AM::op_reverse(f, length)` to
  reverse a segment of the action. For bidirectional storage, the aggregate
  must also provide its length through `AM::size(x)` or `x.size`.
  [Arithmetic progression addition](https://m1une.github.io/m1une_library/acted_monoid/range_linear_add_range_sum.hpp)
  supports these operations.

## Order and roots

Paths run from `u` to `v`. A vertex path includes both endpoints.
An edge path uses the same value in either direction and is empty when
`u == v`. Products of empty paths return the identity.

Subtrees always use increasing positions in the **original** HLD order.
A different query root selects up to two intervals in this order. Edge
mode includes only edges with both endpoints inside the subtree. Action
offsets start at zero and continue across interval boundaries, including
when a path crosses several chains. Query roots leave the stored root unchanged.

## Methods

The structure uses $O(N)$ space assuming constant-size values and operators.
Times assume constant-time monoid operations. Updates mutate the object.
The non-`const` queries may push pending actions to child nodes.

| Method | Description | Time |
| --- | --- | --- |
| `template <class U = value_type> explicit LazyTreePathProduct(const m1une::graph::Graph<EdgeCost>& graph, const std::vector<U>& values, int root = 0)` | Builds from a tree and its initial values. | $O(N)$ |
| `int size() const` | Returns the number of values. | $O(1)$ |
| `const HeavyLightDecomposition<EdgeCost>& hld() const` | Returns the original decomposition. | $O(1)$ |
| `template <class U = value_type> void set(int i, const U& value)` | Replaces the value with ID `i`. | $O(\log N)$ |
| `value_type get(int i)` | Returns the current value with ID `i`. | $O(\log N)$ |
| `void apply(int i, const F& f)` | Applies `f` to a single value. | $O(\log N)$ |
| `void apply(int u, int v, const F& f)` | Applies `f` along the path. | $O(\log^2 N)$ |
| `value_type prod(int u, int v)` | Folds the path in traversal order. | $O(\log^2 N)$ |
| `void subtree_apply(int v, const F& f)` | Updates the original subtree of `v`. | $O(\log N)$ |
| `void subtree_apply(int v, int root, const F& f)` | Updates the subtree of `v` under `root`. | $O(\log N)$ |
| `value_type subtree_prod(int v)` | Folds the original subtree of `v`. | $O(\log N)$ |
| `value_type subtree_prod(int v, int root)` | Folds the subtree of `v` under `root`. | $O(\log N)$ |
| `template <class Pred> int max_prefix(int u, int v, Pred f)` | Returns the length of the longest accepted prefix starting at `u`. | $O(\log^2 N)$ |
| `template <class Pred> int first_false(int u, int v, Pred f)` | Returns the first failing vertex or edge ID, or `-1` if all prefixes pass. | $O(\log^2 N)$ |

## Searching after updates

The predicate must accept `AM::id()` and stay false once it fails along
the requested path. For instance, `sum <= limit` works when the values and
limit are nonnegative. The search tests only prefixes in traversal order,
even when a chain runs backward. In edge mode the result of `first_false`
is the original edge ID. For an empty edge path, the two methods return
`0` and `-1` respectively.

## Example

<!-- verify-run -->
```cpp
#include "graph/tree/lazy_path_product.hpp"
#include "acted_monoid/range_add_range_sum.hpp"
#include <cassert>
#include <vector>

int main() {
    m1une::graph::Graph<> g(4);
    g.add_edge(0, 1);
    g.add_edge(1, 2);
    g.add_edge(1, 3);
    using Sum = m1une::acted_monoid::RangeAddRangeSum<long long>;
    m1une::tree::LazyTreePathProduct<Sum> t(g, std::vector<int>{1, 2, 3, 4});
    t.apply(2, 3, 10);
    assert(t.prod(2, 3).sum == 39);
    auto fits = [](const auto& x) { return x.sum <= 25; };
    assert(t.max_prefix(2, 3, fits) == 2);   // 13 + 12 fits.
    assert(t.first_false(2, 3, fits) == 3);  // Adding vertex 3 exceeds 25.
    t.subtree_apply(1, 2, 5);  // Root 2 selects vertices 0, 1 and 3.
    assert(t.subtree_prod(1, 2).sum == 42);
    assert(t.get(2).sum == 13);

    m1une::tree::LazyTreeEdgePathProduct<Sum> edges(g, std::vector<int>{2, 3, 4});
    edges.apply(2, 3, 1);
    assert(edges.subtree_prod(1, 2).sum == 7);
}
```
