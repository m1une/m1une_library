---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: acted_monoid/concept.hpp
    title: Acted Monoid Concept
  _extendedRequiredBy: []
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/ds/dynamic_tree/euler_tour_tree.test.cpp
    title: verify/ds/dynamic_tree/euler_tour_tree.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 1 \"ds/dynamic_tree/euler_tour_tree.hpp\"\n\n\n\n#include <cassert>\n\
    #include <concepts>\n#include <limits>\n#include <map>\n#include <utility>\n#include\
    \ <vector>\n\n#line 1 \"acted_monoid/concept.hpp\"\n\n\n\n#line 5 \"acted_monoid/concept.hpp\"\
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
    \ namespace m1une::ds\n\n\n"
  code: "#ifndef M1UNE_EULER_TOUR_TREE_HPP\n#define M1UNE_EULER_TOUR_TREE_HPP 1\n\n\
    #include <cassert>\n#include <concepts>\n#include <limits>\n#include <map>\n#include\
    \ <utility>\n#include <vector>\n\n#include \"../../acted_monoid/concept.hpp\"\n\
    \nnamespace m1une::ds {\n\n// Each tree is a cyclic tour with one marker per vertex\
    \ and two per edge.\n// Only vertex markers carry values. Subtree operations take\
    \ (parent, vertex).\ntemplate <m1une::acted_monoid::IsActedMonoid ActedMonoid>\n\
    struct EulerTourTree {\n    using T = typename ActedMonoid::value_type;\n    using\
    \ F = typename ActedMonoid::operator_type;\n\n    static_assert([] {\n       \
    \ if constexpr (requires { ActedMonoid::commutative; }) return bool(ActedMonoid::commutative);\n\
    \        return true;\n    }(), \"EulerTourTree requires a commutative value monoid\"\
    );\n    static_assert(!requires(F f) { ActedMonoid::op_shift(f, 0LL); },\n   \
    \               \"EulerTourTree requires position-independent actions\");\n\n\
    \   private:\n    struct Node {\n        int child[2] = {};\n        int parent\
    \ = 0;\n        int count = 0;\n        T prod = ActedMonoid::id();\n        F\
    \ lazy = ActedMonoid::op_id();\n        bool pending = false;\n    };\n\n    //\
    \ 0 is the empty sequence. Vertex v has marker v + 1.\n    std::vector<Node> _nodes;\n\
    \    std::vector<T> _values;\n    std::vector<int> _path, _free;\n    // For u\
    \ < v, the two markers are _edges[{u, v}] and its successor.\n    std::map<std::pair<int,\
    \ int>, int> _edges;\n\n    void init(int n) {\n        assert(0 <= n && n <=\
    \ std::numeric_limits<int>::max() / 3);\n        _nodes.reserve(n == 0 ? 1 : 3\
    \ * n - 1);\n        _nodes.resize(n + 1);\n        _values.reserve(n);\n    }\n\
    \n    void init_vertex(const T& value) {\n        _values.push_back(value);\n\
    \        Node& node = _nodes[size()];\n        node.count = 1;\n        node.prod\
    \ = value;\n    }\n\n    template <class U>\n    static T make_value(const U&\
    \ value, int i) {\n        if constexpr (std::same_as<U, T>) return value;\n \
    \       else if constexpr (requires { ActedMonoid::make(value); }) return ActedMonoid::make(value);\n\
    \        else if constexpr (requires { ActedMonoid::make(value, i); }) return\
    \ ActedMonoid::make(value, i);\n        else return static_cast<T>(value);\n \
    \   }\n\n    int marker(int v) const {\n        assert(0 <= v && v < size());\n\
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
    \ namespace m1une::ds\n\n#endif  // M1UNE_EULER_TOUR_TREE_HPP\n"
  dependsOn:
  - acted_monoid/concept.hpp
  isVerificationFile: false
  path: ds/dynamic_tree/euler_tour_tree.hpp
  requiredBy: []
  timestamp: '2026-12-24 01:05:35+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/ds/dynamic_tree/euler_tour_tree.test.cpp
documentation_of: ds/dynamic_tree/euler_tour_tree.hpp
layout: document
title: Euler Tour Tree
---

## Overview

`m1une::ds::EulerTourTree<ActedMonoid>` maintains a forest with vertex
values under edge insertions and deletions. Query or update a whole
connected component or one side of an edge in amortized $O(\log N)$ time.

**Subtree arguments are `(parent, v)`.** The vertices must be adjacent.
Imagine removing the edge between them and taking the component containing
`v`, including `v` itself. Swapping the arguments selects the other side.
The edge stays in the forest. There is no stored root.

If only the root changes, [Lca](https://m1une.github.io/m1une_library/graph/tree/lca.hpp#changing-the-root)
gives constant-time subtree ranges. For path updates in a changing forest,
see [LazyPathLinkCutTree](https://m1une.github.io/m1une_library/ds/dynamic_tree/lazy_path_link_cut_tree.hpp).

## Requirements

- `ActedMonoid` must satisfy [IsActedMonoid](https://m1une.github.io/m1une_library/acted_monoid/concept.hpp).
  Write `T` for `ActedMonoid::value_type` and `F` for `ActedMonoid::operator_type`.
- The value operation must be commutative. Inverses are optional, so
  [range add and minimum](https://m1une.github.io/m1une_library/acted_monoid/range_add_range_min.hpp)
  works as well as [range add and sum](https://m1une.github.io/m1une_library/acted_monoid/range_add_range_sum.hpp).
- Actions must distribute over the value operation and be independent of
  tour position. `op_comp(f, g)` applies `g` first, then `f`. Action
  composition may be noncommutative.
- Use vertices in `[0, N)` with `0 <= N <= INT_MAX / 3`. All values, products
  and composed actions must fit their types.

## Construction

For `RangeAddRangeSum<long long>`, initialize zero-valued vertices with
`EulerTourTree<Sum> tree(n, Sum::make(0))`. Each such vertex contributes
length one. The identity has length zero and stays unchanged under addition.

The vector constructor and `set` take `T` directly. Other inputs use
`ActedMonoid::make(value)`, then `ActedMonoid::make(value, v)` if only
the indexed form exists, or a conversion to `T`.

## Methods

Times assume constant-time monoid and action operations. Logarithmic bounds
are amortized. All updates mutate the forest in place. Non-`const` queries
can rearrange the internal splay trees while preserving the forest and values.

| Method | Description | Complexity |
| --- | --- | --- |
| `explicit EulerTourTree(int n, const T& value = ActedMonoid::id())` | Creates `n` isolated vertices with a common value. | $O(N)$ |
| `template <class U> explicit EulerTourTree(const std::vector<U>& values)` | Creates one isolated vertex per input element. | $O(N)$ |
| `int size() const` | Returns the vertex count. | $O(1)$ |
| `bool empty() const` | Tests if there are zero vertices. | $O(1)$ |
| `int edge_count() const` | Counts current edges. | $O(1)$ |
| `bool connected(int u, int v)` | Tests whether `u` and `v` are in the same tree. | $O(\log N)$ |
| `bool same(int u, int v)` | Equivalent to `connected(u, v)`. | $O(\log N)$ |
| `bool link(int u, int v)` | Inserts the edge and returns `true`. Returns `false` without changing the forest if already connected. | $O(\log N)$ |
| `bool cut(int u, int v)` | Removes the edge and returns `true`. Returns `false` without changing the forest if absent. | $O(\log N)$ |
| `T get(int v)` | Returns the current vertex value. | $O(\log N)$ |
| `void set(int v, const T& value)` | Replaces the vertex value. | $O(\log N)$ |
| `template <class U> requires (!std::same_as<U, T>) void set(int v, const U& value)` | Converts the input as in vector construction and replaces the value. | $O(\log N)$ |
| `void apply(int v, const F& f)` | Applies `f` to one vertex. | $O(\log N)$ |
| `int component_size(int v)` | Counts vertices in the tree containing `v`. | $O(\log N)$ |
| `T component_prod(int v)` | Aggregates that tree. | $O(\log N)$ |
| `void component_apply(int v, const F& f)` | Applies `f` to that tree. | $O(\log N)$ |
| `int subtree_size(int parent, int v)` | Counts vertices on the `v` side. | $O(\log N)$ |
| `T subtree_prod(int parent, int v)` | Aggregates the `v` side. | $O(\log N)$ |
| `void subtree_apply(int parent, int v, const F& f)` | Applies `f` to the `v` side. | $O(\log N)$ |

## Example

<!-- verify-run -->
```cpp
#include "acted_monoid/range_add_range_sum.hpp"
#include "ds/dynamic_tree/euler_tour_tree.hpp"
#include <cassert>
#include <vector>

int main() {
    using Sum = m1une::acted_monoid::RangeAddRangeSum<long long>;
    m1une::ds::EulerTourTree<Sum> tree(std::vector<int>{1, 2, 3, 4});
    tree.link(0, 1);
    tree.link(1, 2);
    tree.link(1, 3);
    tree.subtree_apply(0, 1, 10);  // Vertices 1, 2 and 3.
    assert(tree.subtree_prod(0, 1).sum == 39);
    assert(tree.subtree_prod(1, 0).sum == 1);

    tree.cut(1, 2);
    assert(tree.component_prod(0).sum == 27);
    tree.link(0, 2);
    assert(tree.subtree_prod(0, 2).sum == 13);
}
```

## Representation and space

Each tree has a cyclic Euler tour stored in a splay tree. A vertex contributes
its value once. Each edge contributes two directed markers with zero vertex
count. Rotating the tour to start at `parent -> v` makes the `v` side a
contiguous interval ending just before `v -> parent`. Lazy propagation can
therefore update all its vertices together.

A map locates both markers by the unordered pair of endpoints. Cuts release
marker pairs for reuse, so space stays $O(N)$ regardless of the number of
operations.
