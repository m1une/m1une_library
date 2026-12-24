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
    path: acted_monoid/range_add_range_sum.hpp
    title: Range Add Range Sum
  - icon: ':heavy_check_mark:'
    path: acted_monoid/range_affine_range_sum.hpp
    title: Range Affine Range Sum
  - icon: ':heavy_check_mark:'
    path: ds/dynamic_tree/euler_tour_tree.hpp
    title: Euler Tour Tree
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
    PROBLEM: https://judge.yosupo.jp/problem/dynamic_tree_subtree_add_subtree_sum
    links:
    - https://judge.yosupo.jp/problem/dynamic_tree_subtree_add_subtree_sum
  bundledCode: "#line 1 \"verify/ds/dynamic_tree/euler_tour_tree.test.cpp\"\n#define\
    \ PROBLEM \"https://judge.yosupo.jp/problem/dynamic_tree_subtree_add_subtree_sum\"\
    \n\n#line 1 \"acted_monoid/range_add_range_min.hpp\"\n\n\n\n#include <algorithm>\n\
    #include <limits>\n\nnamespace m1une {\nnamespace acted_monoid {\n\ntemplate <typename\
    \ T, T Id = std::numeric_limits<T>::max()>\nstruct RangeAddRangeMin {\n    using\
    \ value_type = T;\n    using operator_type = T;\n    static constexpr bool commutative\
    \ = true;\n    static constexpr bool operator_commutative = true;\n\n    // Value\
    \ Monoid (Min)\n    static constexpr value_type id() {\n        return Id;\n \
    \   }\n    static constexpr value_type op(const value_type& a, const value_type&\
    \ b) {\n        return std::min(a, b);\n    }\n\n    // Operator Monoid (Add)\n\
    \    static constexpr operator_type op_id() {\n        return 0;\n    }\n    static\
    \ constexpr operator_type op_comp(const operator_type& f, const operator_type&\
    \ g) {\n        return f + g;\n    }\n\n    // Mapping\n    static constexpr value_type\
    \ mapping(const operator_type& f, const value_type& x) {\n        if (x == id())\
    \ return x;  // Do not apply the operator to the identity element\n        return\
    \ x + f;\n    }\n};\n\n}  // namespace acted_monoid\n}  // namespace m1une\n\n\
    \n#line 1 \"acted_monoid/range_add_range_sum.hpp\"\n\n\n\nnamespace m1une {\n\
    namespace acted_monoid {\n\ntemplate <typename T>\nstruct RangeAddRangeSumNode\
    \ {\n    T sum;\n    long long size;\n};\n\ntemplate <typename T>\nstruct RangeAddRangeSum\
    \ {\n    using value_type = RangeAddRangeSumNode<T>;\n    using operator_type\
    \ = T;\n    static constexpr bool commutative = true;\n    static constexpr bool\
    \ operator_commutative = true;\n\n    // Value Monoid (Sum)\n    static constexpr\
    \ value_type id() {\n        return {T(0), 0};\n    }\n    static constexpr value_type\
    \ op(const value_type& a, const value_type& b) {\n        return {a.sum + b.sum,\
    \ a.size + b.size};\n    }\n    static constexpr value_type inv(const value_type&\
    \ x) {\n        return {-x.sum, -x.size};\n    }\n\n    // Operator Monoid (Add)\n\
    \    static constexpr operator_type op_id() {\n        return 0;\n    }\n    static\
    \ constexpr operator_type op_comp(const operator_type& f, const operator_type&\
    \ g) {\n        return f + g;\n    }\n\n    // Mapping (sum + f * size)\n    static\
    \ constexpr value_type mapping(const operator_type& f, const value_type& x) {\n\
    \        return {x.sum + f * x.size, x.size};\n    }\n\n    // Helper for initializing\
    \ a leaf node\n    static constexpr value_type make(const T& val) {\n        return\
    \ {val, 1};\n    }\n};\n\n}  // namespace acted_monoid\n}  // namespace m1une\n\
    \n\n#line 1 \"acted_monoid/range_affine_range_sum.hpp\"\n\n\n\n#include <utility>\n\
    \nnamespace m1une {\nnamespace acted_monoid {\n\ntemplate <typename T>\nstruct\
    \ RangeAffineRangeSumNode {\n    T sum;\n    long long size;\n};\n\n// Designed\
    \ to accept Modint or similar types as T\ntemplate <typename T>\nstruct RangeAffineRangeSum\
    \ {\n    using value_type = RangeAffineRangeSumNode<T>;\n    using operator_type\
    \ = std::pair<T, T>;  // {a, b} for ax + b\n    static constexpr bool commutative\
    \ = true;\n    static constexpr bool operator_commutative = false;\n\n    // Value\
    \ Monoid\n    static constexpr value_type id() {\n        return {T(0), 0};\n\
    \    }\n    static constexpr value_type op(const value_type& a, const value_type&\
    \ b) {\n        return {a.sum + b.sum, a.size + b.size};\n    }\n    static constexpr\
    \ long long size(const value_type& value) {\n        return value.size;\n    }\n\
    \n    // Operator Monoid (Affine Composition)\n    // f(x) = a1*x + b1, g(x) =\
    \ a2*x + b2\n    // f(g(x)) = a1*(a2*x + b2) + b1 = (a1*a2)*x + (a1*b2 + b1)\n\
    \    static constexpr operator_type op_id() {\n        return {T(1), T(0)};\n\
    \    }\n    static constexpr operator_type op_comp(const operator_type& f, const\
    \ operator_type& g) {\n        return {f.first * g.first, f.first * g.second +\
    \ f.second};\n    }\n\n    // Mapping\n    // \\sum (a*x_i + b) = a * \\sum x_i\
    \ + b * size\n    static constexpr value_type mapping(const operator_type& f,\
    \ const value_type& x) {\n        return {f.first * x.sum + f.second * T(x.size),\
    \ x.size};\n    }\n\n    // Helper for initializing a leaf node\n    static constexpr\
    \ value_type make(const T& val) {\n        return {val, 1};\n    }\n};\n\n}  //\
    \ namespace acted_monoid\n}  // namespace m1une\n\n\n#line 1 \"ds/dynamic_tree/euler_tour_tree.hpp\"\
    \n\n\n\n#include <cassert>\n#include <concepts>\n#line 7 \"ds/dynamic_tree/euler_tour_tree.hpp\"\
    \n#include <map>\n#line 9 \"ds/dynamic_tree/euler_tour_tree.hpp\"\n#include <vector>\n\
    \n#line 1 \"acted_monoid/concept.hpp\"\n\n\n\n#line 5 \"acted_monoid/concept.hpp\"\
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
    \n\n#line 12 \"ds/dynamic_tree/euler_tour_tree.hpp\"\n\nnamespace m1une::ds {\n\
    \n// Each tree is a cyclic tour with one marker per vertex and two per edge.\n\
    // Only vertex markers carry values. Subtree operations take (parent, vertex).\n\
    template <m1une::acted_monoid::IsActedMonoid ActedMonoid>\nstruct EulerTourTree\
    \ {\n    using T = typename ActedMonoid::value_type;\n    using F = typename ActedMonoid::operator_type;\n\
    \n    static_assert([] {\n        if constexpr (requires { ActedMonoid::commutative;\
    \ }) return bool(ActedMonoid::commutative);\n        return true;\n    }(), \"\
    EulerTourTree requires a commutative value monoid\");\n    static_assert(!requires(F\
    \ f) { ActedMonoid::op_shift(f, 0LL); },\n                  \"EulerTourTree requires\
    \ position-independent actions\");\n\n   private:\n    struct Node {\n       \
    \ int child[2] = {};\n        int parent = 0;\n        int count = 0;\n      \
    \  T prod = ActedMonoid::id();\n        F lazy = ActedMonoid::op_id();\n     \
    \   bool pending = false;\n    };\n\n    // 0 is the empty sequence. Vertex v\
    \ has marker v + 1.\n    std::vector<Node> _nodes;\n    std::vector<T> _values;\n\
    \    std::vector<int> _path, _free;\n    // For u < v, the two markers are _edges[{u,\
    \ v}] and its successor.\n    std::map<std::pair<int, int>, int> _edges;\n\n \
    \   void init(int n) {\n        assert(0 <= n && n <= std::numeric_limits<int>::max()\
    \ / 3);\n        _nodes.reserve(n == 0 ? 1 : 3 * n - 1);\n        _nodes.resize(n\
    \ + 1);\n        _values.reserve(n);\n    }\n\n    void init_vertex(const T& value)\
    \ {\n        _values.push_back(value);\n        Node& node = _nodes[size()];\n\
    \        node.count = 1;\n        node.prod = value;\n    }\n\n    template <class\
    \ U>\n    static T make_value(const U& value, int i) {\n        if constexpr (std::same_as<U,\
    \ T>) return value;\n        else if constexpr (requires { ActedMonoid::make(value);\
    \ }) return ActedMonoid::make(value);\n        else if constexpr (requires { ActedMonoid::make(value,\
    \ i); }) return ActedMonoid::make(value, i);\n        else return static_cast<T>(value);\n\
    \    }\n\n    int marker(int v) const {\n        assert(0 <= v && v < size());\n\
    \        return v + 1;\n    }\n\n    void pull(int x) {\n        Node& t = _nodes[x];\n\
    \        const Node& l = _nodes[t.child[0]];\n        const Node& r = _nodes[t.child[1]];\n\
    \        t.count = l.count + r.count + (x <= size());\n        t.prod = ActedMonoid::op(l.prod,\
    \ r.prod);\n        if (x <= size()) t.prod = ActedMonoid::op(t.prod, _values[x\
    \ - 1]);\n    }\n\n    void apply_all(int x, const F& f) {\n        Node& t =\
    \ _nodes[x];\n        if (!t.count) return;\n        t.prod = ActedMonoid::mapping(f,\
    \ t.prod);\n        if (x <= size()) _values[x - 1] = ActedMonoid::mapping(f,\
    \ _values[x - 1]);\n        if (!t.child[0] && !t.child[1]) return;\n        t.lazy\
    \ = t.pending ? ActedMonoid::op_comp(f, t.lazy) : f;\n        t.pending = true;\n\
    \    }\n\n    void push(int x) {\n        Node& t = _nodes[x];\n        if (!t.pending)\
    \ return;\n        apply_all(t.child[0], t.lazy);\n        apply_all(t.child[1],\
    \ t.lazy);\n        t.pending = false;\n    }\n\n    void attach(int x, int dir,\
    \ int child) {\n        _nodes[x].child[dir] = child;\n        if (child) _nodes[child].parent\
    \ = x;\n    }\n\n    int detach(int x, int dir) {\n        const int child = _nodes[x].child[dir];\n\
    \        if (child) {\n            _nodes[child].parent = 0;\n            _nodes[x].child[dir]\
    \ = 0;\n            pull(x);\n        }\n        return child;\n    }\n\n    int\
    \ side(int x) const {\n        return _nodes[_nodes[x].parent].child[1] == x;\n\
    \    }\n\n    void rotate(int x) {\n        const int y = _nodes[x].parent, z\
    \ = _nodes[y].parent;\n        const int dir = side(x);\n        if (z) attach(z,\
    \ side(y), x);\n        else _nodes[x].parent = 0;\n        attach(y, dir, _nodes[x].child[dir\
    \ ^ 1]);\n        attach(x, dir ^ 1, y);\n        pull(y);\n        pull(x);\n\
    \    }\n\n    void splay(int x) {\n        _path.clear();\n        for (int y\
    \ = x; y; y = _nodes[y].parent) _path.push_back(y);\n        for (auto it = _path.rbegin();\
    \ it != _path.rend(); ++it) push(*it);\n        while (int y = _nodes[x].parent)\
    \ {\n            if (_nodes[y].parent) rotate(side(x) == side(y) ? y : x);\n \
    \           rotate(x);\n        }\n    }\n\n    // Move the prefix before x to\
    \ the end. Lazy actions never change order.\n    int make_first(int x) {\n   \
    \     splay(x);\n        const int prefix = detach(x, 0);\n        if (!prefix)\
    \ return x;\n        int last = x;\n        while (_nodes[last].child[1]) last\
    \ = _nodes[last].child[1];\n        splay(last);\n        attach(last, 1, prefix);\n\
    \        pull(last);\n        return last;\n    }\n\n    static std::pair<int,\
    \ int> key(int u, int v) {\n        if (u > v) std::swap(u, v);\n        return\
    \ {u, v};\n    }\n\n    int allocate_edge() {\n        if (_free.empty()) {\n\
    \            const int x = int(_nodes.size());\n            _nodes.resize(x +\
    \ 2);\n            return x;\n        }\n        const int x = _free.back();\n\
    \        _free.pop_back();\n        return x;\n    }\n\n    // Start at parent\
    \ -> v and splay v -> parent. Its left child now\n    // contains exactly the\
    \ v side, plus the weightless opening marker.\n    int expose(int parent, int\
    \ v) {\n        const auto it = _edges.find(key(parent, v));\n        assert(it\
    \ != _edges.end());\n        const int x = it->second;\n        make_first(x +\
    \ (parent > v));\n        const int y = x + (parent < v);\n        splay(y);\n\
    \        return y;\n    }\n\n   public:\n    explicit EulerTourTree(int n, const\
    \ T& value = ActedMonoid::id()) {\n        init(n);\n        for (int v = 0; v\
    \ < n; ++v) init_vertex(value);\n    }\n\n    template <class U>\n    explicit\
    \ EulerTourTree(const std::vector<U>& values) {\n        assert(values.size()\
    \ <= std::numeric_limits<int>::max() / 3);\n        init(int(values.size()));\n\
    \        for (int v = 0; v < int(values.size()); ++v) init_vertex(make_value(values[v],\
    \ v));\n    }\n\n    int size() const { return int(_values.size()); }\n    bool\
    \ empty() const { return _values.empty(); }\n    int edge_count() const { return\
    \ int(_edges.size()); }\n\n    bool connected(int u, int v) {\n        const int\
    \ x = marker(u), y = marker(v);\n        if (x == y) return true;\n        splay(x);\n\
    \        splay(y);\n        return _nodes[x].parent != 0;\n    }\n\n    bool same(int\
    \ u, int v) { return connected(u, v); }\n\n    bool link(int u, int v) {\n   \
    \     if (connected(u, v)) return false;\n        const int a = make_first(marker(u)),\
    \ b = make_first(marker(v));\n        const int first = allocate_edge();\n   \
    \     _edges.emplace(key(u, v), first);\n        const int x = first + (u > v),\
    \ y = first + (u < v);\n        // Concatenate tour(u), u -> v, tour(v), v ->\
    \ u.\n        attach(x, 0, a);\n        attach(x, 1, b);\n        pull(x);\n \
    \       attach(y, 0, x);\n        pull(y);\n        return true;\n    }\n\n  \
    \  bool cut(int u, int v) {\n        assert(0 <= u && u < size() && 0 <= v &&\
    \ v < size());\n        const auto it = _edges.find(key(u, v));\n        if (it\
    \ == _edges.end()) return false;\n        // Split [x, one side, y, other side]\
    \ and recycle both edge markers.\n        const int x = it->second, y = x + 1;\n\
    \        make_first(x);\n        splay(y);\n        detach(y, 1);\n        detach(y,\
    \ 0);\n        splay(x);\n        detach(x, 1);\n        _edges.erase(it);\n \
    \       _free.push_back(x);\n        return true;\n    }\n\n    T get(int v) {\n\
    \        splay(marker(v));\n        return _values[v];\n    }\n\n    void set(int\
    \ v, const T& value) {\n        const int x = marker(v);\n        splay(x);\n\
    \        _values[v] = value;\n        pull(x);\n    }\n\n    template <class U>\n\
    \    requires (!std::same_as<U, T>)\n    void set(int v, const U& value) {\n \
    \       set(v, make_value(value, v));\n    }\n\n    void apply(int v, const F&\
    \ f) {\n        const int x = marker(v);\n        splay(x);\n        _values[v]\
    \ = ActedMonoid::mapping(f, _values[v]);\n        pull(x);\n    }\n\n    int component_size(int\
    \ v) {\n        const int x = marker(v);\n        splay(x);\n        return _nodes[x].count;\n\
    \    }\n\n    T component_prod(int v) {\n        const int x = marker(v);\n  \
    \      splay(x);\n        return _nodes[x].prod;\n    }\n\n    void component_apply(int\
    \ v, const F& f) {\n        const int x = marker(v);\n        splay(x);\n    \
    \    apply_all(x, f);\n    }\n\n    int subtree_size(int parent, int v) {\n  \
    \      const int y = expose(parent, v);\n        return _nodes[_nodes[y].child[0]].count;\n\
    \    }\n\n    T subtree_prod(int parent, int v) {\n        const int y = expose(parent,\
    \ v);\n        return _nodes[_nodes[y].child[0]].prod;\n    }\n\n    void subtree_apply(int\
    \ parent, int v, const F& f) {\n        const int y = expose(parent, v);\n   \
    \     apply_all(_nodes[y].child[0], f);\n        pull(y);\n    }\n};\n\n}  //\
    \ namespace m1une::ds\n\n\n#line 1 \"utilities/fast_io.hpp\"\n\n\n\n#line 5 \"\
    utilities/fast_io.hpp\"\n#include <array>\n#include <cerrno>\n#include <charconv>\n\
    #include <cstddef>\n#include <cstdio>\n#include <cstdlib>\n#include <cstdint>\n\
    #include <cstring>\n#include <iterator>\n#include <string>\n#include <sys/stat.h>\n\
    #include <type_traits>\n#line 18 \"utilities/fast_io.hpp\"\n#include <unistd.h>\n\
    #line 20 \"utilities/fast_io.hpp\"\n\nnamespace m1une {\nnamespace utilities {\n\
    \nstruct FastOutput;\n\nnamespace internal {\n\n// Shared with the convenience\
    \ helpers in template.hpp.\ninline FastOutput* standard_output_instance = nullptr;\n\
    \n// Detect std::begin(x), std::end(x).\ntemplate <class T, class = void>\nstruct\
    \ is_range : std::false_type {};\n\ntemplate <class T>\nstruct is_range<T, std::void_t<\n\
    \    decltype(std::begin(std::declval<T&>())),\n    decltype(std::end(std::declval<T&>()))\n\
    >> : std::true_type {};\n\ntemplate <class T>\ninline constexpr bool is_range_v\
    \ = is_range<T>::value;\n\ntemplate <class T>\nusing range_reference_t = decltype(*std::begin(std::declval<T&>()));\n\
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
    \ m1une\n\n\n#line 8 \"verify/ds/dynamic_tree/euler_tour_tree.test.cpp\"\n\n#line\
    \ 10 \"verify/ds/dynamic_tree/euler_tour_tree.test.cpp\"\n#include <random>\n\
    #line 13 \"verify/ds/dynamic_tree/euler_tour_tree.test.cpp\"\n\nusing m1une::ds::EulerTourTree;\n\
    using AddSum = m1une::acted_monoid::RangeAddRangeSum<long long>;\n\n#ifndef NDEBUG\n\
    void check_boundaries() {\n    EulerTourTree<AddSum> empty(0);\n    assert(empty.empty()\
    \ && empty.edge_count() == 0);\n    EulerTourTree<AddSum> t(5, AddSum::make(0));\n\
    \    assert(!t.link(0, 0) && !t.cut(0, 1));\n    t.link(0, 1);\n    t.link(1,\
    \ 2);\n    t.link(3, 4);\n    assert(!t.link(2, 0) && !t.cut(2, 0));\n    t.subtree_apply(0,\
    \ 1, 5);\n    t.component_apply(3, 11);\n    t.cut(2, 1);\n    t.link(2, 3);\n\
    \    assert(t.component_prod(1).sum == 5);\n    assert(t.component_prod(4).sum\
    \ == 27);\n    assert(t.subtree_prod(3, 2).sum == 5 && t.subtree_prod(2, 3).sum\
    \ == 22);\n\n    // A commutative value monoid without inverses.\n    using AddMin\
    \ = m1une::acted_monoid::RangeAddRangeMin<int>;\n    EulerTourTree<AddMin> m(std::vector<int>{3,\
    \ 8, 2, 1});\n    for (int x : {0, 2, 3}) m.link(1, x);\n    m.subtree_apply(3,\
    \ 1, -7);\n    assert(m.subtree_prod(1, 3) == 1 && m.component_prod(3) == -5);\n\
    \    m.cut(1, 2);\n    assert(m.component_prod(1) == -4 && m.get(2) == -5);\n\
    }\n\nvoid check_random() {\n    using Affine = m1une::acted_monoid::RangeAffineRangeSum<long\
    \ long>;\n    std::mt19937 rng(6702);\n    for (int n = 1; n <= 16; ++n) {\n \
    \       std::vector<long long> a(n);\n        std::vector<std::vector<int>> adj(n,\
    \ std::vector<int>(n));\n        std::vector<std::pair<int, int>> edges;\n   \
    \     EulerTourTree<Affine> t(a);\n        auto collect = [&](int v, int p = -1)\
    \ {\n            std::vector<int> seen(n), q = {v};\n            seen[v] = 1;\n\
    \            if (p != -1) seen[p] = 1;\n            for (int i = 0; i < int(q.size());\
    \ ++i) {\n                for (int u = 0; u < n; ++u) {\n                    if\
    \ (adj[q[i]][u] && !seen[u]) {\n                        seen[u] = 1;\n       \
    \                 q.push_back(u);\n                    }\n                }\n\
    \            }\n            return q;\n        };\n        auto sum = [&](const\
    \ std::vector<int>& vs) {\n            long long ans = 0;\n            for (int\
    \ x : vs) ans += a[x];\n            return ans;\n        };\n        for (int\
    \ step = 0; step < 800; ++step) {\n            int u = rng() % n, v = rng() %\
    \ n;\n            const int op = rng() % 10;\n            if (op <= 2) {\n   \
    \             bool connected = false;\n                for (int x : collect(u))\
    \ connected |= x == v;\n                assert(t.same(u, v) == connected);\n \
    \               const bool ok = t.link(u, v);\n                assert(ok == !connected);\n\
    \                if (ok) {\n                    edges.emplace_back(u, v);\n  \
    \                  adj[u][v] = adj[v][u] = 1;\n                }\n           \
    \ } else if (op == 3) {\n                if (!adj[u][v]) assert(!t.cut(u, v));\n\
    \            } else {\n                // Assignment, negation and addition exercise\
    \ composition order.\n                const int mul = int(rng() % 3) - 1, add\
    \ = int(rng() % 31) - 15;\n                if (op == 4) {\n                  \
    \  t.set(u, add);\n                    a[u] = add;\n                } else if\
    \ (op == 5) {\n                    t.apply(u, {mul, add});\n                 \
    \   a[u] = mul * a[u] + add;\n                } else if (op == 6) {\n        \
    \            t.component_apply(u, {mul, add});\n                    for (int x\
    \ : collect(u)) a[x] = mul * a[x] + add;\n                } else if (!edges.empty())\
    \ {\n                    int i = rng() % edges.size();\n                    auto\
    \ [p, w] = edges[i];\n                    if (rng() & 1) std::swap(p, w);\n  \
    \                  if (op == 7) {\n                        const bool ok = t.cut(p,\
    \ w);\n                        assert(ok);\n                        adj[p][w]\
    \ = adj[w][p] = 0;\n                        edges[i] = edges.back();\n       \
    \                 edges.pop_back();\n                    } else if (op == 8) {\n\
    \                        t.subtree_apply(p, w, {mul, add});\n                \
    \        for (int x : collect(w, p)) a[x] = mul * a[x] + add;\n              \
    \      } else {\n                        const auto side = collect(w, p);\n  \
    \                      assert(t.subtree_size(p, w) == int(side.size()));\n   \
    \                     assert(t.subtree_prod(p, w).sum == sum(side));\n       \
    \                 assert(t.subtree_prod(w, p).sum == sum(collect(p, w)));\n  \
    \                  }\n                }\n            }\n            assert(t.edge_count()\
    \ == int(edges.size()));\n            if (step % 23 == 0 || step == 799) {\n \
    \               for (int x = 0; x < n; ++x) {\n                    const auto\
    \ vs = collect(x);\n                    assert(t.component_size(x) == int(vs.size()));\n\
    \                    assert(t.component_prod(x).sum == sum(vs));\n           \
    \         assert(t.get(x).sum == a[x]);\n                }\n            }\n  \
    \      }\n    }\n}\n\n#endif\n\nint main() {\n#ifndef NDEBUG\n    check_boundaries();\n\
    \    check_random();\n#endif\n    m1une::utilities::FastInput in;\n    m1une::utilities::FastOutput\
    \ out;\n    int n, q;\n    if (!in.read(n, q)) return 0;\n    std::vector<long\
    \ long> a(n);\n    for (auto& x : a) in >> x;\n    EulerTourTree<AddSum> tree(a);\n\
    \    for (int i = 1; i < n; ++i) {\n        int u, v;\n        in >> u >> v;\n\
    \        tree.link(u, v);\n    }\n    while (q--) {\n        int type, v, p;\n\
    \        in >> type >> v >> p;\n        if (type == 0) {\n            int w, x;\n\
    \            in >> w >> x;\n            tree.cut(v, p);\n            tree.link(w,\
    \ x);\n        } else if (type == 1) {\n            long long x;\n           \
    \ in >> x;\n            tree.subtree_apply(p, v, x);\n        } else {\n     \
    \       out.println(tree.subtree_prod(p, v).sum);\n        }\n    }\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/dynamic_tree_subtree_add_subtree_sum\"\
    \n\n#include \"../../../acted_monoid/range_add_range_min.hpp\"\n#include \"../../../acted_monoid/range_add_range_sum.hpp\"\
    \n#include \"../../../acted_monoid/range_affine_range_sum.hpp\"\n#include \"../../../ds/dynamic_tree/euler_tour_tree.hpp\"\
    \n#include \"../../../utilities/fast_io.hpp\"\n\n#include <cassert>\n#include\
    \ <random>\n#include <utility>\n#include <vector>\n\nusing m1une::ds::EulerTourTree;\n\
    using AddSum = m1une::acted_monoid::RangeAddRangeSum<long long>;\n\n#ifndef NDEBUG\n\
    void check_boundaries() {\n    EulerTourTree<AddSum> empty(0);\n    assert(empty.empty()\
    \ && empty.edge_count() == 0);\n    EulerTourTree<AddSum> t(5, AddSum::make(0));\n\
    \    assert(!t.link(0, 0) && !t.cut(0, 1));\n    t.link(0, 1);\n    t.link(1,\
    \ 2);\n    t.link(3, 4);\n    assert(!t.link(2, 0) && !t.cut(2, 0));\n    t.subtree_apply(0,\
    \ 1, 5);\n    t.component_apply(3, 11);\n    t.cut(2, 1);\n    t.link(2, 3);\n\
    \    assert(t.component_prod(1).sum == 5);\n    assert(t.component_prod(4).sum\
    \ == 27);\n    assert(t.subtree_prod(3, 2).sum == 5 && t.subtree_prod(2, 3).sum\
    \ == 22);\n\n    // A commutative value monoid without inverses.\n    using AddMin\
    \ = m1une::acted_monoid::RangeAddRangeMin<int>;\n    EulerTourTree<AddMin> m(std::vector<int>{3,\
    \ 8, 2, 1});\n    for (int x : {0, 2, 3}) m.link(1, x);\n    m.subtree_apply(3,\
    \ 1, -7);\n    assert(m.subtree_prod(1, 3) == 1 && m.component_prod(3) == -5);\n\
    \    m.cut(1, 2);\n    assert(m.component_prod(1) == -4 && m.get(2) == -5);\n\
    }\n\nvoid check_random() {\n    using Affine = m1une::acted_monoid::RangeAffineRangeSum<long\
    \ long>;\n    std::mt19937 rng(6702);\n    for (int n = 1; n <= 16; ++n) {\n \
    \       std::vector<long long> a(n);\n        std::vector<std::vector<int>> adj(n,\
    \ std::vector<int>(n));\n        std::vector<std::pair<int, int>> edges;\n   \
    \     EulerTourTree<Affine> t(a);\n        auto collect = [&](int v, int p = -1)\
    \ {\n            std::vector<int> seen(n), q = {v};\n            seen[v] = 1;\n\
    \            if (p != -1) seen[p] = 1;\n            for (int i = 0; i < int(q.size());\
    \ ++i) {\n                for (int u = 0; u < n; ++u) {\n                    if\
    \ (adj[q[i]][u] && !seen[u]) {\n                        seen[u] = 1;\n       \
    \                 q.push_back(u);\n                    }\n                }\n\
    \            }\n            return q;\n        };\n        auto sum = [&](const\
    \ std::vector<int>& vs) {\n            long long ans = 0;\n            for (int\
    \ x : vs) ans += a[x];\n            return ans;\n        };\n        for (int\
    \ step = 0; step < 800; ++step) {\n            int u = rng() % n, v = rng() %\
    \ n;\n            const int op = rng() % 10;\n            if (op <= 2) {\n   \
    \             bool connected = false;\n                for (int x : collect(u))\
    \ connected |= x == v;\n                assert(t.same(u, v) == connected);\n \
    \               const bool ok = t.link(u, v);\n                assert(ok == !connected);\n\
    \                if (ok) {\n                    edges.emplace_back(u, v);\n  \
    \                  adj[u][v] = adj[v][u] = 1;\n                }\n           \
    \ } else if (op == 3) {\n                if (!adj[u][v]) assert(!t.cut(u, v));\n\
    \            } else {\n                // Assignment, negation and addition exercise\
    \ composition order.\n                const int mul = int(rng() % 3) - 1, add\
    \ = int(rng() % 31) - 15;\n                if (op == 4) {\n                  \
    \  t.set(u, add);\n                    a[u] = add;\n                } else if\
    \ (op == 5) {\n                    t.apply(u, {mul, add});\n                 \
    \   a[u] = mul * a[u] + add;\n                } else if (op == 6) {\n        \
    \            t.component_apply(u, {mul, add});\n                    for (int x\
    \ : collect(u)) a[x] = mul * a[x] + add;\n                } else if (!edges.empty())\
    \ {\n                    int i = rng() % edges.size();\n                    auto\
    \ [p, w] = edges[i];\n                    if (rng() & 1) std::swap(p, w);\n  \
    \                  if (op == 7) {\n                        const bool ok = t.cut(p,\
    \ w);\n                        assert(ok);\n                        adj[p][w]\
    \ = adj[w][p] = 0;\n                        edges[i] = edges.back();\n       \
    \                 edges.pop_back();\n                    } else if (op == 8) {\n\
    \                        t.subtree_apply(p, w, {mul, add});\n                \
    \        for (int x : collect(w, p)) a[x] = mul * a[x] + add;\n              \
    \      } else {\n                        const auto side = collect(w, p);\n  \
    \                      assert(t.subtree_size(p, w) == int(side.size()));\n   \
    \                     assert(t.subtree_prod(p, w).sum == sum(side));\n       \
    \                 assert(t.subtree_prod(w, p).sum == sum(collect(p, w)));\n  \
    \                  }\n                }\n            }\n            assert(t.edge_count()\
    \ == int(edges.size()));\n            if (step % 23 == 0 || step == 799) {\n \
    \               for (int x = 0; x < n; ++x) {\n                    const auto\
    \ vs = collect(x);\n                    assert(t.component_size(x) == int(vs.size()));\n\
    \                    assert(t.component_prod(x).sum == sum(vs));\n           \
    \         assert(t.get(x).sum == a[x]);\n                }\n            }\n  \
    \      }\n    }\n}\n\n#endif\n\nint main() {\n#ifndef NDEBUG\n    check_boundaries();\n\
    \    check_random();\n#endif\n    m1une::utilities::FastInput in;\n    m1une::utilities::FastOutput\
    \ out;\n    int n, q;\n    if (!in.read(n, q)) return 0;\n    std::vector<long\
    \ long> a(n);\n    for (auto& x : a) in >> x;\n    EulerTourTree<AddSum> tree(a);\n\
    \    for (int i = 1; i < n; ++i) {\n        int u, v;\n        in >> u >> v;\n\
    \        tree.link(u, v);\n    }\n    while (q--) {\n        int type, v, p;\n\
    \        in >> type >> v >> p;\n        if (type == 0) {\n            int w, x;\n\
    \            in >> w >> x;\n            tree.cut(v, p);\n            tree.link(w,\
    \ x);\n        } else if (type == 1) {\n            long long x;\n           \
    \ in >> x;\n            tree.subtree_apply(p, v, x);\n        } else {\n     \
    \       out.println(tree.subtree_prod(p, v).sum);\n        }\n    }\n}\n"
  dependsOn:
  - acted_monoid/range_add_range_min.hpp
  - acted_monoid/range_add_range_sum.hpp
  - acted_monoid/range_affine_range_sum.hpp
  - ds/dynamic_tree/euler_tour_tree.hpp
  - acted_monoid/concept.hpp
  - utilities/fast_io.hpp
  isVerificationFile: true
  path: verify/ds/dynamic_tree/euler_tour_tree.test.cpp
  requiredBy: []
  timestamp: '2026-12-24 16:05:29+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/ds/dynamic_tree/euler_tour_tree.test.cpp
layout: document
redirect_from:
- /verify/verify/ds/dynamic_tree/euler_tour_tree.test.cpp
- /verify/verify/ds/dynamic_tree/euler_tour_tree.test.cpp.html
title: verify/ds/dynamic_tree/euler_tour_tree.test.cpp
---
