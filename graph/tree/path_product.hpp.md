---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: ds/segtree/segtree.hpp
    title: Segment Tree
  - icon: ':heavy_check_mark:'
    path: graph/graph.hpp
    title: Graph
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
    path: verify/graph/tree/tree_algorithms.test.cpp
    title: verify/graph/tree/tree_algorithms.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/tree/vertex_add_path_sum.test.cpp
    title: verify/graph/tree/vertex_add_path_sum.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/graph/tree/vertex_set_path_composite.test.cpp
    title: verify/graph/tree/vertex_set_path_composite.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 1 \"graph/tree/path_product.hpp\"\n\n\n\n#include <cassert>\n\
    #include <type_traits>\n#include <utility>\n#include <vector>\n\n#line 1 \"ds/segtree/segtree.hpp\"\
    \n\n\n\n#include <algorithm>\n#include <bit>\n#line 7 \"ds/segtree/segtree.hpp\"\
    \n#include <concepts>\n#line 10 \"ds/segtree/segtree.hpp\"\n\n#line 1 \"math/bit_ceil.hpp\"\
    \n\n\n\n#line 6 \"math/bit_ceil.hpp\"\n\nnamespace m1une {\nnamespace math {\n\
    \ntemplate <typename T>\nconstexpr T bit_ceil(T n) {\n    if (n <= 1) return 1;\n\
    \    if constexpr (std::is_integral_v<T> && !std::is_same_v<T, bool>) {\n    \
    \    using U = std::make_unsigned_t<T>;\n        return static_cast<T>(std::bit_ceil(static_cast<U>(n)));\n\
    \    }\n    // Preserve support for integer-like types with custom shift operators.\n\
    \    T x = 1;\n    while (x < n) x <<= 1;\n    return x;\n}\n\n}  // namespace\
    \ math\n}  // namespace m1une\n\n\n#line 1 \"monoid/concept.hpp\"\n\n\n\n#line\
    \ 5 \"monoid/concept.hpp\"\n\nnamespace m1une {\nnamespace monoid {\n\n// Concept\
    \ to check if a type satisfies the requirements of a Monoid.\n// A Monoid must\
    \ have a `value_type`, an identity element `id()`, and an associative binary operation\
    \ `op()`.\ntemplate <typename M>\nconcept IsMonoid = requires(typename M::value_type\
    \ a, typename M::value_type b) {\n    // 1. Must define `value_type`\n    typename\
    \ M::value_type;\n\n    // 2. Must have a static method `id()` returning `value_type`\n\
    \    { M::id() } -> std::same_as<typename M::value_type>;\n\n    // 3. Must have\
    \ a static method `op(a, b)` returning `value_type`\n    { M::op(a, b) } -> std::same_as<typename\
    \ M::value_type>;\n};\n\n// Concept for groups. A type satisfying this concept\
    \ must also obey the group\n// laws; concepts can check the interface but not\
    \ the algebraic properties.\ntemplate <typename M>\nconcept IsGroup = IsMonoid<M>\
    \ && requires(typename M::value_type a) {\n    { M::inv(a) } -> std::same_as<typename\
    \ M::value_type>;\n};\n\n// Concept for commutative groups. Commutativity is a\
    \ semantic requirement and\n// cannot be checked by a C++ concept.\ntemplate <typename\
    \ M>\nconcept IsCommutativeGroup = IsGroup<M>;\n\n}  // namespace monoid\n}  //\
    \ namespace m1une\n\n\n#line 13 \"ds/segtree/segtree.hpp\"\n\nnamespace m1une\
    \ {\nnamespace ds {\n\n// A generic Segment Tree utilizing C++20 Concepts for\
    \ type safety.\n// It requires a Monoid struct that satisfies `m1une::monoid::IsMonoid`.\n\
    template <m1une::monoid::IsMonoid Monoid>\nstruct Segtree {\n    using T = typename\
    \ Monoid::value_type;\n\n   private:\n    int _n, _size, _log;\n    std::vector<T>\
    \ _d;\n\n    void update(int k) {\n        _d[k] = Monoid::op(_d[2 * k], _d[2\
    \ * k + 1]);\n    }\n\n    // Visit the maximal aligned blocks inside [l, r) from\
    \ the chosen end.\n    // Only the first failing block needs a descent.\n    template\
    \ <bool Reverse, class F>\n    int bounded_search(int l, int r, F f) const {\n\
    \        assert(0 <= l && l <= r && r <= _n);\n        T product = Monoid::id();\n\
    \        assert(f(product));\n        auto accept = [&](int node) {\n        \
    \    T next = Reverse ? Monoid::op(_d[node], product) : Monoid::op(product, _d[node]);\n\
    \            if (!f(next)) return false;\n            product = std::move(next);\n\
    \            return true;\n        };\n        l += _size;\n        r += _size;\n\
    \        while (l < r) {\n            const unsigned end = Reverse ? r : l;\n\
    \            const int height = std::min(std::countr_zero(end), int(std::bit_width(unsigned(r\
    \ - l))) - 1);\n            int node = int(end >> height) - int(Reverse);\n  \
    \          if (!accept(node)) {\n                while (node < _size) {\n    \
    \                node = node * 2 + int(Reverse);\n                    if (accept(node))\
    \ node += Reverse ? -1 : 1;\n                }\n                return node -\
    \ _size + int(Reverse);\n            }\n            if constexpr (Reverse) r -=\
    \ 1 << height;\n            else l += 1 << height;\n        }\n        return\
    \ l - _size;\n    }\n\n   public:\n    // Constructs an empty segment tree.\n\
    \    Segtree() : Segtree(0) {}\n\n    // Constructs a segment tree of size `n`,\
    \ initialized with the identity element.\n    explicit Segtree(int n) : _n(n)\
    \ {\n        assert(0 <= n);\n        _size = m1une::math::bit_ceil(unsigned(n));\n\
    \        _log = std::countr_zero(unsigned(_size));\n        _d.assign(2 * _size,\
    \ Monoid::id());\n    }\n\n    // Constructs a segment tree from an existing vector.\n\
    \    explicit Segtree(const std::vector<T>& v) : Segtree(int(v.size())) {\n  \
    \      for (int i = 0; i < _n; i++) _d[_size + i] = v[i];\n        for (int i\
    \ = _size - 1; i >= 1; i--) update(i);\n    }\n    explicit Segtree(std::vector<T>&&\
    \ v) : Segtree(int(v.size())) {\n        for (int i = 0; i < _n; i++) _d[_size\
    \ + i] = std::move(v[i]);\n        for (int i = _size - 1; i >= 1; i--) update(i);\n\
    \    }\n\n    // Constructs a segment tree from a vector of a different type U.\n\
    \    // It automatically adapts to the Monoid's initialization requirements:\n\
    \    // 1. Monoid::make(val) if it exists.\n    // 2. Monoid::make(val, index)\
    \ if the monoid requires global indices.\n    // 3. static_cast<T>(val) as a fallback\
    \ for simple monoids.\n    template <typename U>\n    requires (!std::same_as<U,\
    \ T>) && (\n        requires(U x) { Monoid::make(x); } ||\n        requires(U\
    \ x, int i) { Monoid::make(x, i); } ||\n        std::convertible_to<U, T>\n  \
    \  )\n    explicit Segtree(const std::vector<U>& v) : _n(int(v.size())) {\n  \
    \      _size = m1une::math::bit_ceil((unsigned int)(_n));\n        _log = std::countr_zero(unsigned(_size));\n\
    \        _d.assign(2 * _size, Monoid::id());\n        for (int i = 0; i < _n;\
    \ i++) {\n            if constexpr (requires(U x) { Monoid::make(x); }) {\n  \
    \              _d[_size + i] = Monoid::make(v[i]);\n            } else if constexpr\
    \ (requires(U x, int idx) { Monoid::make(x, idx); }) {\n                _d[_size\
    \ + i] = Monoid::make(v[i], i);\n            } else {\n                _d[_size\
    \ + i] = static_cast<T>(v[i]);\n            }\n        }\n        for (int i =\
    \ _size - 1; i >= 1; i--) update(i);\n    }\n\n    // Returns the number of elements.\n\
    \    int size() const {\n        return _n;\n    }\n\n    // Returns whether the\
    \ tree is empty.\n    bool empty() const {\n        return _n == 0;\n    }\n\n\
    \    // Sets the value of the element at index `p` to `x`.\n    void set(int p,\
    \ T x) {\n        assert(0 <= p && p < _n);\n        p += _size;\n        _d[p]\
    \ = x;\n        for (int i = 1; i <= _log; i++) update(p >> i);\n    }\n\n   \
    \ // Returns the value of the element at index `p`.\n    T get(int p) const {\n\
    \        assert(0 <= p && p < _n);\n        return _d[p + _size];\n    }\n\n \
    \   // Returns the value of the element at index `p`.\n    T operator[](int p)\
    \ const {\n        return get(p);\n    }\n\n    // Returns the product (result\
    \ of the monoid operation) in the range [l, r).\n    T prod(int l, int r) const\
    \ {\n        assert(0 <= l && l <= r && r <= _n);\n        T sml = Monoid::id(),\
    \ smr = Monoid::id();\n        l += _size;\n        r += _size;\n        while\
    \ (l < r) {\n            if (l & 1) sml = Monoid::op(sml, _d[l++]);\n        \
    \    if (r & 1) smr = Monoid::op(_d[--r], smr);\n            l >>= 1;\n      \
    \      r >>= 1;\n        }\n        return Monoid::op(sml, smr);\n    }\n\n  \
    \  // Returns the product of the entire array.\n    T all_prod() const {\n   \
    \     return _d[1];\n    }\n\n    // Returns all elements as a vector.\n    std::vector<T>\
    \ to_vector() const {\n        return to_vector(0, _n);\n    }\n\n    // Returns\
    \ the elements in the range [l, r) as a vector.\n    std::vector<T> to_vector(int\
    \ l, int r) const {\n        assert(0 <= l && l <= r && r <= _n);\n        std::vector<T>\
    \ res;\n        res.reserve(r - l);\n        for (int i = l; i < r; i++) res.push_back(_d[_size\
    \ + i]);\n        return res;\n    }\n\n    // These overloads never call f on\
    \ a product outside [l, r).\n    template <class F>\n    int max_right(int l,\
    \ int r, F f) const {\n        return bounded_search<false>(l, r, std::move(f));\n\
    \    }\n\n    template <class F>\n    int min_left(int l, int r, F f) const {\n\
    \        return bounded_search<true>(l, r, std::move(f));\n    }\n\n    // Finds\
    \ the largest `r` such that `f(prod(l, r))` is true.\n    // Uses a custom functor\
    \ or lambda `f`.\n    template <class F>\n    int max_right(int l, F f) const\
    \ {\n        assert(0 <= l && l <= _n);\n        assert(f(Monoid::id()));\n  \
    \      if (l == _n) return _n;\n        l += _size;\n        T sm = Monoid::id();\n\
    \        do {\n            l >>= std::countr_zero(unsigned(l));\n            if\
    \ (!f(Monoid::op(sm, _d[l]))) {\n                while (l < _size) {\n       \
    \             l = (2 * l);\n                    if (f(Monoid::op(sm, _d[l])))\
    \ {\n                        sm = Monoid::op(sm, _d[l]);\n                   \
    \     l++;\n                    }\n                }\n                return l\
    \ - _size;\n            }\n            sm = Monoid::op(sm, _d[l]);\n         \
    \   l++;\n        } while ((l & -l) != l);\n        return _n;\n    }\n\n    //\
    \ Finds the smallest `l` such that `f(prod(l, r))` is true.\n    template <class\
    \ F>\n    int min_left(int r, F f) const {\n        assert(0 <= r && r <= _n);\n\
    \        assert(f(Monoid::id()));\n        if (r == 0) return 0;\n        r +=\
    \ _size;\n        T sm = Monoid::id();\n        do {\n            r--;\n     \
    \       // An all-ones index climbs to the root, never past it.\n            r\
    \ >>= std::countr_one(unsigned(r));\n            if (r == 0) r = 1;\n        \
    \    if (!f(Monoid::op(_d[r], sm))) {\n                while (r < _size) {\n \
    \                   r = (2 * r + 1);\n                    if (f(Monoid::op(_d[r],\
    \ sm))) {\n                        sm = Monoid::op(_d[r], sm);\n             \
    \           r--;\n                    }\n                }\n                return\
    \ r + 1 - _size;\n            }\n            sm = Monoid::op(_d[r], sm);\n   \
    \     } while ((r & -r) != r);\n        return 0;\n    }\n};\n\n}  // namespace\
    \ ds\n}  // namespace m1une\n\n\n#line 1 \"monoid/bidirectional.hpp\"\n\n\n\n\
    #line 5 \"monoid/bidirectional.hpp\"\n\nnamespace m1une::monoid {\n\ntemplate\
    \ <IsMonoid Monoid>\nstruct Bidirectional {\n    using T = typename Monoid::value_type;\n\
    \    struct value_type {\n        T forward, backward;\n    };\n\n    static constexpr\
    \ bool commutative = [] {\n        if constexpr (requires { Monoid::commutative;\
    \ }) return Monoid::commutative;\n        else return false;\n    }();\n\n   \
    \ static constexpr value_type make(const T& x) { return {x, x}; }\n    static\
    \ constexpr value_type id() { return make(Monoid::id()); }\n\n    static constexpr\
    \ value_type op(const value_type& left, const value_type& right) {\n        return\
    \ {Monoid::op(left.forward, right.forward),\n                Monoid::op(right.backward,\
    \ left.backward)};\n    }\n};\n\n}  // namespace m1une::monoid\n\n\n#line 1 \"\
    graph/tree/heavy_light_decomposition.hpp\"\n\n\n\n#line 5 \"graph/tree/heavy_light_decomposition.hpp\"\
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
    \ namespace tree\n}  // namespace m1une\n\n\n#line 12 \"graph/tree/path_product.hpp\"\
    \n\nnamespace m1une::tree {\n\ntemplate <m1une::monoid::IsMonoid Monoid, class\
    \ EdgeCost = int, bool EdgeValues = false>\nclass TreePathProduct {\n   public:\n\
    \    using value_type = typename Monoid::value_type;\n\n   private:\n    using\
    \ Both = m1une::monoid::Bidirectional<Monoid>;\n    // No reverse aggregate is\
    \ needed for a commutative monoid.\n    using Stored = std::conditional_t<Both::commutative,\
    \ Monoid, Both>;\n    using Node = typename Stored::value_type;\n    HeavyLightDecomposition<EdgeCost>\
    \ _hld;\n    std::vector<int> _edge_pos;\n    m1une::ds::Segtree<Stored> _tree;\n\
    \n    static Node make(const value_type& value) {\n        if constexpr (Both::commutative)\
    \ return value;\n        else return Both::make(value);\n    }\n\n    int position(int\
    \ i) const {\n        assert(0 <= i && i < size());\n        if constexpr (EdgeValues)\
    \ return _edge_pos[i];\n        else return _hld.tin[i];\n    }\n\n    static\
    \ value_type read(Node node, bool reversed) {\n        if constexpr (Both::commutative)\
    \ return node;\n        else return reversed ? std::move(node.backward) : std::move(node.forward);\n\
    \    }\n\n    template <class F>\n    std::pair<int, int> search_path(int u, int\
    \ v, F& f) const {\n        value_type prefix = Monoid::id();\n        assert(f(prefix));\n\
    \        int length = 0, failure = -1;\n        _hld.for_each_path(u, v, [&](int\
    \ l, int r, bool reversed) {\n            if (failure != -1) return;\n       \
    \     auto next = Monoid::op(prefix, read(_tree.prod(l, r), reversed));\n    \
    \        if (f(next)) {\n                prefix = std::move(next);\n         \
    \       length += r - l;\n                return;\n            }\n           \
    \ // The predicate is monotone only along this path. Restrict even\n         \
    \   // speculative products to this chain segment.\n            auto fits = [&](const\
    \ Node& node) {\n                return f(Monoid::op(prefix, read(node, reversed)));\n\
    \            };\n            const int pos = reversed ? _tree.min_left(l, r, fits)\
    \ - 1\n                                     : _tree.max_right(l, r, fits);\n \
    \           length += reversed ? r - 1 - pos : pos - l;\n            failure =\
    \ _hld.order[pos];\n            if constexpr (EdgeValues) failure = _hld.parent_edge[failure];\n\
    \        }, EdgeValues);\n        return {length, failure};\n    }\n\n   public:\n\
    \    explicit TreePathProduct(const m1une::graph::Graph<EdgeCost>& graph,\n  \
    \                           const std::vector<value_type>& values, int root =\
    \ 0)\n        : _hld(graph, root) {\n        const int n = graph.size();\n   \
    \     assert(graph.edge_count() == (n ? n - 1 : 0));\n        assert(int(_hld.order.size())\
    \ == n);\n        if constexpr (EdgeValues) {\n            _edge_pos.resize(graph.edge_count());\n\
    \            for (int v : _hld.order) {\n                if (v != root) _edge_pos[_hld.parent_edge[v]]\
    \ = _hld.tin[v];\n            }\n        }\n        assert(int(values.size())\
    \ == size());\n        std::vector<Node> base(n, Stored::id());\n        for (int\
    \ i = 0; i < size(); ++i) base[position(i)] = make(values[i]);\n        _tree\
    \ = m1une::ds::Segtree<Stored>(std::move(base));\n    }\n\n    int size() const\
    \ { return EdgeValues ? int(_edge_pos.size()) : _hld.size(); }\n    const HeavyLightDecomposition<EdgeCost>&\
    \ hld() const { return _hld; }\n    void set(int i, const value_type& value) {\
    \ _tree.set(position(i), make(value)); }\n    value_type get(int i) const { return\
    \ read(_tree.get(position(i)), false); }\n\n    // Append segments in traversal\
    \ order without allocating a segment list.\n    value_type prod(int u, int v)\
    \ const {\n        value_type result = Monoid::id();\n        _hld.for_each_path(u,\
    \ v, [&](int l, int r, bool reversed) {\n            result = Monoid::op(result,\
    \ read(_tree.prod(l, r), reversed));\n        }, EdgeValues);\n        return\
    \ result;\n    }\n\n    // f must accept the identity and be monotone on prefixes\
    \ from u to v.\n    template <class F>\n    int max_prefix(int u, int v, F f)\
    \ const {\n        return search_path(u, v, f).first;\n    }\n\n    // Original\
    \ vertex or edge ID, or -1 if the entire path is accepted.\n    template <class\
    \ F>\n    int first_false(int u, int v, F f) const {\n        return search_path(u,\
    \ v, f).second;\n    }\n\n    value_type subtree_prod(int v) const {\n       \
    \ const auto [l, r] = _hld.subtree_range(v, EdgeValues);\n        return read(_tree.prod(l,\
    \ r), false);\n    }\n\n    value_type subtree_prod(int v, int root) const {\n\
    \        auto [a, b] = _hld.subtree_ranges(v, root, EdgeValues);\n        auto\
    \ result = read(_tree.prod(a.first, a.second), false);\n        if (b.first ==\
    \ b.second) return result;\n        return Monoid::op(result, read(_tree.prod(b.first,\
    \ b.second), false));\n    }\n};\n\ntemplate <m1une::monoid::IsMonoid Monoid,\
    \ class EdgeCost = int>\nusing TreeEdgePathProduct = TreePathProduct<Monoid, EdgeCost,\
    \ true>;\n\n}  // namespace m1une::tree\n\n\n"
  code: "#ifndef M1UNE_TREE_PATH_PRODUCT_HPP\n#define M1UNE_TREE_PATH_PRODUCT_HPP\
    \ 1\n\n#include <cassert>\n#include <type_traits>\n#include <utility>\n#include\
    \ <vector>\n\n#include \"../../ds/segtree/segtree.hpp\"\n#include \"../../monoid/bidirectional.hpp\"\
    \n#include \"heavy_light_decomposition.hpp\"\n\nnamespace m1une::tree {\n\ntemplate\
    \ <m1une::monoid::IsMonoid Monoid, class EdgeCost = int, bool EdgeValues = false>\n\
    class TreePathProduct {\n   public:\n    using value_type = typename Monoid::value_type;\n\
    \n   private:\n    using Both = m1une::monoid::Bidirectional<Monoid>;\n    //\
    \ No reverse aggregate is needed for a commutative monoid.\n    using Stored =\
    \ std::conditional_t<Both::commutative, Monoid, Both>;\n    using Node = typename\
    \ Stored::value_type;\n    HeavyLightDecomposition<EdgeCost> _hld;\n    std::vector<int>\
    \ _edge_pos;\n    m1une::ds::Segtree<Stored> _tree;\n\n    static Node make(const\
    \ value_type& value) {\n        if constexpr (Both::commutative) return value;\n\
    \        else return Both::make(value);\n    }\n\n    int position(int i) const\
    \ {\n        assert(0 <= i && i < size());\n        if constexpr (EdgeValues)\
    \ return _edge_pos[i];\n        else return _hld.tin[i];\n    }\n\n    static\
    \ value_type read(Node node, bool reversed) {\n        if constexpr (Both::commutative)\
    \ return node;\n        else return reversed ? std::move(node.backward) : std::move(node.forward);\n\
    \    }\n\n    template <class F>\n    std::pair<int, int> search_path(int u, int\
    \ v, F& f) const {\n        value_type prefix = Monoid::id();\n        assert(f(prefix));\n\
    \        int length = 0, failure = -1;\n        _hld.for_each_path(u, v, [&](int\
    \ l, int r, bool reversed) {\n            if (failure != -1) return;\n       \
    \     auto next = Monoid::op(prefix, read(_tree.prod(l, r), reversed));\n    \
    \        if (f(next)) {\n                prefix = std::move(next);\n         \
    \       length += r - l;\n                return;\n            }\n           \
    \ // The predicate is monotone only along this path. Restrict even\n         \
    \   // speculative products to this chain segment.\n            auto fits = [&](const\
    \ Node& node) {\n                return f(Monoid::op(prefix, read(node, reversed)));\n\
    \            };\n            const int pos = reversed ? _tree.min_left(l, r, fits)\
    \ - 1\n                                     : _tree.max_right(l, r, fits);\n \
    \           length += reversed ? r - 1 - pos : pos - l;\n            failure =\
    \ _hld.order[pos];\n            if constexpr (EdgeValues) failure = _hld.parent_edge[failure];\n\
    \        }, EdgeValues);\n        return {length, failure};\n    }\n\n   public:\n\
    \    explicit TreePathProduct(const m1une::graph::Graph<EdgeCost>& graph,\n  \
    \                           const std::vector<value_type>& values, int root =\
    \ 0)\n        : _hld(graph, root) {\n        const int n = graph.size();\n   \
    \     assert(graph.edge_count() == (n ? n - 1 : 0));\n        assert(int(_hld.order.size())\
    \ == n);\n        if constexpr (EdgeValues) {\n            _edge_pos.resize(graph.edge_count());\n\
    \            for (int v : _hld.order) {\n                if (v != root) _edge_pos[_hld.parent_edge[v]]\
    \ = _hld.tin[v];\n            }\n        }\n        assert(int(values.size())\
    \ == size());\n        std::vector<Node> base(n, Stored::id());\n        for (int\
    \ i = 0; i < size(); ++i) base[position(i)] = make(values[i]);\n        _tree\
    \ = m1une::ds::Segtree<Stored>(std::move(base));\n    }\n\n    int size() const\
    \ { return EdgeValues ? int(_edge_pos.size()) : _hld.size(); }\n    const HeavyLightDecomposition<EdgeCost>&\
    \ hld() const { return _hld; }\n    void set(int i, const value_type& value) {\
    \ _tree.set(position(i), make(value)); }\n    value_type get(int i) const { return\
    \ read(_tree.get(position(i)), false); }\n\n    // Append segments in traversal\
    \ order without allocating a segment list.\n    value_type prod(int u, int v)\
    \ const {\n        value_type result = Monoid::id();\n        _hld.for_each_path(u,\
    \ v, [&](int l, int r, bool reversed) {\n            result = Monoid::op(result,\
    \ read(_tree.prod(l, r), reversed));\n        }, EdgeValues);\n        return\
    \ result;\n    }\n\n    // f must accept the identity and be monotone on prefixes\
    \ from u to v.\n    template <class F>\n    int max_prefix(int u, int v, F f)\
    \ const {\n        return search_path(u, v, f).first;\n    }\n\n    // Original\
    \ vertex or edge ID, or -1 if the entire path is accepted.\n    template <class\
    \ F>\n    int first_false(int u, int v, F f) const {\n        return search_path(u,\
    \ v, f).second;\n    }\n\n    value_type subtree_prod(int v) const {\n       \
    \ const auto [l, r] = _hld.subtree_range(v, EdgeValues);\n        return read(_tree.prod(l,\
    \ r), false);\n    }\n\n    value_type subtree_prod(int v, int root) const {\n\
    \        auto [a, b] = _hld.subtree_ranges(v, root, EdgeValues);\n        auto\
    \ result = read(_tree.prod(a.first, a.second), false);\n        if (b.first ==\
    \ b.second) return result;\n        return Monoid::op(result, read(_tree.prod(b.first,\
    \ b.second), false));\n    }\n};\n\ntemplate <m1une::monoid::IsMonoid Monoid,\
    \ class EdgeCost = int>\nusing TreeEdgePathProduct = TreePathProduct<Monoid, EdgeCost,\
    \ true>;\n\n}  // namespace m1une::tree\n\n#endif  // M1UNE_TREE_PATH_PRODUCT_HPP\n"
  dependsOn:
  - ds/segtree/segtree.hpp
  - math/bit_ceil.hpp
  - monoid/concept.hpp
  - monoid/bidirectional.hpp
  - monoid/concept.hpp
  - graph/tree/heavy_light_decomposition.hpp
  - graph/graph.hpp
  - graph/tree/detail/path_sum.hpp
  isVerificationFile: false
  path: graph/tree/path_product.hpp
  requiredBy:
  - graph/tree/all.hpp
  - graph/all.hpp
  timestamp: '2026-12-24 01:33:37+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/graph/range_edge_graph.test.cpp
  - verify/graph/tree/vertex_add_path_sum.test.cpp
  - verify/graph/tree/tree_algorithms.test.cpp
  - verify/graph/tree/vertex_set_path_composite.test.cpp
  - verify/graph/graph_algorithms.test.cpp
documentation_of: graph/tree/path_product.hpp
layout: document
title: Tree Path Product
---

## Overview

`m1une::tree::TreePathProduct<Monoid, EdgeCost>` supports point assignments
and ordered products on paths of a fixed tree. Use
`TreeEdgePathProduct<Monoid, EdgeCost>` for values indexed by **edge id**.
Both variants also support subtree products in heavy-light order, including
a per-query root. For whole-path updates see
[`LazyTreePathProduct`](https://m1une.github.io/m1une_library/graph/tree/lazy_path_product.hpp).

[Heavy-light decomposition](https://m1une.github.io/m1une_library/graph/tree/heavy_light_decomposition.hpp)
splits the path into ordered intervals. A segment tree stores
[bidirectional products](https://m1une.github.io/m1une_library/monoid/bidirectional.hpp)
for noncommutative operations. If `Monoid::commutative` is `true`, each
node stores just one product.

## Requirements

`Monoid` must satisfy [`IsMonoid`](https://m1une.github.io/m1une_library/monoid/concept.hpp).
`value_type` denotes `Monoid::value_type`. The bounds assume constant-time
monoid operations and copies. `EdgeCost` defaults to `int` and must hold
root distances. The graph must be a connected undirected tree built with
`add_edge`, with no deleted edges. An empty tree is also allowed.

In `TreePathProduct<Monoid, EdgeCost, EdgeValues>`, `EdgeValues` defaults
to `false`. With `true`, the edge alias stores each edge at the deeper
endpoint and uses the same value in either direction. Give one initial
value per vertex or per edge, in id order. The structure uses $O(N)$ space.

## Methods

| Method | Description | Time |
| --- | --- | --- |
| `explicit TreePathProduct(const m1une::graph::Graph<EdgeCost>& graph, const std::vector<value_type>& values, int root = 0)` | Builds the decomposition and segment tree. | $O(N)$ |
| `int size() const` | Number of stored values, counting edges in edge mode. | $O(1)$ |
| `const HeavyLightDecomposition<EdgeCost>& hld() const` | Returns the decomposition by reference. | $O(1)$ |
| `void set(int i, const value_type& value)` | Replaces the value of vertex or edge `i`. | $O(\log N)$ |
| `value_type get(int i) const` | Returns the value of vertex or edge `i`. | $O(1)$ |
| `value_type prod(int u, int v) const` | Folds in order from `u` to `v`. Vertex mode includes both endpoints. Edge mode returns the identity for `u == v`. | $O(\log^2 N)$ |
| `value_type subtree_prod(int v) const` | Folds in increasing HLD position. Edge mode includes only edges inside the subtree. | $O(\log N)$ |
| `value_type subtree_prod(int v, int root) const` | Folds the subtree under the given root in increasing original HLD position. Edge mode includes only internal edges. | $O(\log N)$ |
| `template <class F> int max_prefix(int u, int v, F f) const` | Number of vertices or edges in the longest accepted prefix from `u`. | $O(\log^2 N)$ |
| `template <class F> int first_false(int u, int v, F f) const` | Original vertex or edge ID that first causes failure, or `-1` if the whole path passes. | $O(\log^2 N)$ |

## Searching a path

`f` must accept the identity. Once a prefix fails, all longer prefixes of
the same path must fail. The predicate sees only path prefixes in traversal
order. An empty edge path has length zero and no failing edge. Each search
tests whole chains, then descends inside the first failing chain.

<!-- verify-run -->
```cpp
#include "graph/tree/path_product.hpp"
#include "monoid/add.hpp"
#include <cassert>

int main() {
    m1une::graph::Graph<> g(3);
    g.add_edge(0, 1);
    g.add_edge(0, 2);
    m1une::tree::TreePathProduct<m1une::monoid::Add<int>> tree(g, {2, 4, 6});
    assert(tree.subtree_prod(0, 1) == 8);
    auto fits = [](int sum) { return sum <= 6; };
    assert(tree.max_prefix(1, 2, fits) == 2);
    assert(tree.first_false(1, 2, fits) == 2);
    assert(tree.first_false(2, 1, fits) == 0);
}
```

## Example

[`Affine::op(f, g)`](https://m1une.github.io/m1une_library/monoid/affine.hpp)
means $f\circ g$. To **apply** maps while walking from `u` to `v`, request
`prod(v, u)`. For ordinary concatenation in walking order, use `prod(u, v)`.

<!-- verify-run -->
```cpp
#include "graph/tree/path_product.hpp"
#include "monoid/affine.hpp"
#include <cassert>
#include <vector>

int main() {
    using F = m1une::monoid::Affine<long long>;
    m1une::graph::Graph<> g(3);
    g.add_edge(0, 1);
    g.add_edge(0, 2);
    std::vector<F::value_type> f = {F::id(), F::make_add(1), F::make_mul(3)};
    m1une::tree::TreePathProduct<F> tree(g, f);
    auto [a, b] = tree.prod(2, 1);  // Apply 1 -> 0 -> 2.
    assert(a * 4 + b == 15);
    tree.set(0, F::make_add(2));
    assert(tree.prod(2, 1).second == 9);
}
```
