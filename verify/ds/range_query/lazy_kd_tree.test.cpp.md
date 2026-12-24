---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: acted_monoid/concept.hpp
    title: Acted Monoid Concept
  - icon: ':heavy_check_mark:'
    path: acted_monoid/range_affine_range_sum.hpp
    title: Range Affine Range Sum
  - icon: ':heavy_check_mark:'
    path: ds/range_query/lazy_kd_tree.hpp
    title: Lazy K-d Tree
  - icon: ':heavy_check_mark:'
    path: math/modint.hpp
    title: ModInt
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
    PROBLEM: https://judge.yosupo.jp/problem/dynamic_point_set_rectangle_affine_rectangle_sum
    links:
    - https://judge.yosupo.jp/problem/dynamic_point_set_rectangle_affine_rectangle_sum
  bundledCode: "#line 1 \"verify/ds/range_query/lazy_kd_tree.test.cpp\"\n#define PROBLEM\
    \ \"https://judge.yosupo.jp/problem/dynamic_point_set_rectangle_affine_rectangle_sum\"\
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
    \ namespace acted_monoid\n}  // namespace m1une\n\n\n#line 1 \"ds/range_query/lazy_kd_tree.hpp\"\
    \n\n\n\n#include <algorithm>\n#include <array>\n#include <cassert>\n#include <concepts>\n\
    #include <cstddef>\n#include <limits>\n#include <numeric>\n#include <vector>\n\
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
    \n\n#line 14 \"ds/range_query/lazy_kd_tree.hpp\"\n\nnamespace m1une::ds {\n\n\
    // Register coordinates once. Only active points participate in box operations.\n\
    template <m1une::acted_monoid::IsActedMonoid AM, class Coord = int, std::size_t\
    \ K = 2>\nclass LazyKdTree {\n   public:\n    using point_type = std::array<Coord,\
    \ K>;\n    using T = typename AM::value_type;\n    using F = typename AM::operator_type;\n\
    \n   private:\n    static_assert(K > 0);\n    static_assert([] {\n        if constexpr\
    \ (requires { AM::commutative; }) return bool(AM::commutative);\n        return\
    \ true;\n    }(), \"LazyKdTree requires a commutative value monoid\");\n    static_assert(!requires(F\
    \ f) { AM::op_shift(f, 0LL); },\n                  \"LazyKdTree requires position-independent\
    \ actions\");\n\n    struct Aggregate {\n        T value = AM::id();\n       \
    \ int count = 0;\n    };\n\n    // Preorder numbering puts the left child immediately\
    \ after its parent.\n    struct Node {\n        point_type lo, hi;\n        Aggregate\
    \ data;\n        int parent = -1, right = -1;\n        F lazy = AM::op_id();\n\
    \        bool pending = false;\n    };\n    std::vector<Node> _nodes;\n    std::vector<int>\
    \ _leaf;\n\n    template <class U>\n    static T make(const U& x, int i) {\n \
    \       if constexpr (std::same_as<T, U>) return x;\n        else if constexpr\
    \ (requires { AM::make(x); }) return AM::make(x);\n        else if constexpr (requires\
    \ { AM::make(x, i); }) return AM::make(x, i);\n        else return static_cast<T>(x);\n\
    \    }\n\n    static Aggregate combine(const Aggregate& a, const Aggregate& b)\
    \ {\n        return {AM::op(a.value, b.value), a.count + b.count};\n    }\n\n\
    \    void pull(int t) {\n        _nodes[t].data = combine(_nodes[t + 1].data,\
    \ _nodes[_nodes[t].right].data);\n    }\n\n    template <class U>\n    void build(int\
    \ t, int l, int r, std::size_t axis, std::vector<int>& ids,\n               const\
    \ std::vector<point_type>& points, const std::vector<U>& values) {\n        Node&\
    \ node = _nodes[t];\n        if (r - l == 1) {\n            const int i = ids[l];\n\
    \            _leaf[i] = t;\n            node.lo = node.hi = points[i];\n     \
    \       if (i < int(values.size())) node.data = {make(values[i], i), 1};\n   \
    \         return;\n        }\n        const int mid = l + (r - l) / 2;\n     \
    \   std::nth_element(ids.begin() + l, ids.begin() + mid, ids.begin() + r, [&](int\
    \ i, int j) {\n            const auto& a = points[i][axis];\n            const\
    \ auto& b = points[j][axis];\n            return a < b || (!(b < a) && i < j);\n\
    \        });\n        node.right = t + 2 * (mid - l);\n        Node& left = _nodes[t\
    \ + 1];\n        Node& right = _nodes[node.right];\n        left.parent = right.parent\
    \ = t;\n        build(t + 1, l, mid, (axis + 1) % K, ids, points, values);\n \
    \       build(node.right, mid, r, (axis + 1) % K, ids, points, values);\n    \
    \    for (std::size_t j = 0; j < K; ++j) {\n            node.lo[j] = std::min(left.lo[j],\
    \ right.lo[j]);\n            node.hi[j] = std::max(left.hi[j], right.hi[j]);\n\
    \        }\n        pull(t);\n    }\n\n    void apply_all(int t, const F& f) {\n\
    \        Node& node = _nodes[t];\n        if (!node.data.count) return;\n    \
    \    node.data.value = AM::mapping(f, node.data.value);\n        if (node.right\
    \ != -1) {\n            node.lazy = node.pending ? AM::op_comp(f, node.lazy) :\
    \ f;\n            node.pending = true;\n        }\n    }\n\n    void push(int\
    \ t) {\n        Node& node = _nodes[t];\n        if (!node.pending) return;\n\
    \        apply_all(t + 1, node.lazy);\n        apply_all(node.right, node.lazy);\n\
    \        node.pending = false;\n    }\n\n    void replace(int t, const Aggregate&\
    \ data) {\n        // Push before activation so past updates cannot reach the\
    \ new point.\n        int v = 0;\n        while (v != t) {\n            push(v);\n\
    \            v = t < _nodes[v].right ? v + 1 : _nodes[v].right;\n        }\n \
    \       _nodes[t].data = data;\n        for (v = _nodes[t].parent; v != -1; v\
    \ = _nodes[v].parent) pull(v);\n    }\n\n    enum class Cover { None, Partial,\
    \ Full };\n\n    static Cover cover(const Node& node, const point_type& l, const\
    \ point_type& r) {\n        if (!node.data.count) return Cover::None;\n      \
    \  bool full = true;\n        for (std::size_t j = 0; j < K; ++j) {\n        \
    \    if (node.hi[j] < l[j] || !(node.lo[j] < r[j])) return Cover::None;\n    \
    \        if (node.lo[j] < l[j] || !(node.hi[j] < r[j])) full = false;\n      \
    \  }\n        return full ? Cover::Full : Cover::Partial;\n    }\n\n    void update(int\
    \ t, const point_type& l, const point_type& r, const F& f) {\n        const Cover\
    \ c = cover(_nodes[t], l, r);\n        if (c == Cover::None) return;\n       \
    \ if (c == Cover::Full) return apply_all(t, f);\n        push(t);\n        update(t\
    \ + 1, l, r, f);\n        update(_nodes[t].right, l, r, f);\n        pull(t);\n\
    \    }\n\n    Aggregate query(int t, const point_type& l, const point_type& r)\
    \ const {\n        const Node& node = _nodes[t];\n        const Cover c = cover(node,\
    \ l, r);\n        if (c == Cover::None) return {};\n        if (c == Cover::Full)\
    \ return node.data;\n        auto result = combine(query(t + 1, l, r), query(node.right,\
    \ l, r));\n        // A pending parent action is newer than the actions below\
    \ it.\n        if (node.pending && result.count) result.value = AM::mapping(node.lazy,\
    \ result.value);\n        return result;\n    }\n\n    bool empty_box(const point_type&\
    \ l, const point_type& r) const {\n        bool skip = empty();\n        for (std::size_t\
    \ j = 0; j < K; ++j) {\n            assert(!(r[j] < l[j]));\n            if (!(l[j]\
    \ < r[j])) skip = true;\n        }\n        return skip;\n    }\n\n    int leaf(int\
    \ i) const {\n        assert(0 <= i && i < size());\n        return _leaf[i];\n\
    \    }\n\n   public:\n    template <class U = T>\n    explicit LazyKdTree(const\
    \ std::vector<point_type>& points, const std::vector<U>& values = {}) {\n    \
    \    assert(points.size() <= std::numeric_limits<int>::max() / 2);\n        assert(values.size()\
    \ <= points.size());\n        _leaf.resize(points.size());\n        if (empty())\
    \ return;\n        _nodes.resize(2 * size() - 1);\n        std::vector<int> ids(size());\n\
    \        std::iota(ids.begin(), ids.end(), 0);\n        build(0, 0, size(), 0,\
    \ ids, points, values);\n    }\n\n    int size() const { return int(_leaf.size());\
    \ }\n    bool empty() const { return _leaf.empty(); }\n    int active_count()\
    \ const { return empty() ? 0 : _nodes[0].data.count; }\n    bool active(int i)\
    \ const { return _nodes[leaf(i)].data.count != 0; }\n\n    template <class U =\
    \ T>\n    void set(int i, const U& value) {\n        replace(leaf(i), {make(value,\
    \ i), 1});\n    }\n\n    void erase(int i) { replace(leaf(i), {}); }\n\n    T\
    \ get(int i) const {\n        const int t = leaf(i);\n        if (!_nodes[t].data.count)\
    \ return AM::id();\n        T value = _nodes[t].data.value;\n        for (int\
    \ v = _nodes[t].parent; v != -1; v = _nodes[v].parent) {\n            if (_nodes[v].pending)\
    \ value = AM::mapping(_nodes[v].lazy, value);\n        }\n        return value;\n\
    \    }\n\n    void apply(const point_type& l, const point_type& r, const F& f)\
    \ {\n        if (!empty_box(l, r)) update(0, l, r, f);\n    }\n\n    T prod(const\
    \ point_type& l, const point_type& r) const {\n        return empty_box(l, r)\
    \ ? AM::id() : query(0, l, r).value;\n    }\n};\n\n}  // namespace m1une::ds\n\
    \n\n#line 1 \"math/modint.hpp\"\n\n\n\n#line 6 \"math/modint.hpp\"\n#include <cstdint>\n\
    #include <iostream>\n#include <type_traits>\n#line 10 \"math/modint.hpp\"\n\n\
    namespace m1une {\nnamespace math {\nnamespace modint_detail {\n\n// Some standard\
    \ libraries exclude the 128-bit extension in strict C++ mode.\ntemplate <class\
    \ T>\nconcept IntegerInput = std::is_integral_v<T> || std::is_same_v<T, __int128_t>\n\
    \                    || std::is_same_v<T, __uint128_t>;\n\ntemplate <IntegerInput\
    \ T>\nconstexpr uint32_t normalize(T value, uint32_t mod) noexcept {\n    if constexpr\
    \ (std::is_signed_v<T> || std::is_same_v<T, __int128_t>) {\n        using Wide\
    \ = std::conditional_t<(sizeof(T) > sizeof(int64_t)), T, int64_t>;\n        Wide\
    \ x = static_cast<Wide>(value) % static_cast<Wide>(mod);\n        if (x < 0) x\
    \ += mod;\n        return static_cast<uint32_t>(x);\n    } else {\n        return\
    \ static_cast<uint32_t>(value % mod);\n    }\n}\n\n}  // namespace modint_detail\n\
    \ntemplate <uint32_t Modulus>\nstruct ModInt {\n    static_assert(0 < Modulus,\
    \ \"Modulus must be positive\");\n\n   private:\n    uint32_t _v;\n\n    // For\
    \ moduli greater than one, zero marks a missing inverse.\n    static constexpr\
    \ uint32_t inverse_or_zero(uint32_t value) noexcept {\n        int64_t a = Modulus,\
    \ b = value, u = 0, v = 1;\n        while (b) {\n            const int64_t t =\
    \ a / b;\n            a -= t * b;\n            std::swap(a, b);\n            u\
    \ -= t * v;\n            std::swap(u, v);\n        }\n        if (a != 1) return\
    \ 0;\n        if (u < 0) u += Modulus;\n        return static_cast<uint32_t>(u);\n\
    \    }\n\n    static constexpr auto small_inverses = [] {\n        std::array<uint32_t,\
    \ 16> table{};\n        for (uint32_t i = 1; i <= table.size() && i < Modulus;\
    \ ++i) {\n            table[i - 1] = inverse_or_zero(i);\n        }\n        return\
    \ table;\n    }();\n\n   public:\n    static constexpr uint32_t mod() {\n    \
    \    return Modulus;\n    }\n\n    static constexpr ModInt raw(uint32_t v) noexcept\
    \ {\n        ModInt x;\n        x._v = v;\n        return x;\n    }\n\n    constexpr\
    \ ModInt() noexcept : _v(0) {}\n\n    template <modint_detail::IntegerInput Integer>\n\
    \    constexpr ModInt(Integer v) noexcept : _v(modint_detail::normalize(v, Modulus))\
    \ {}\n\n    constexpr uint32_t val() const noexcept {\n        return _v;\n  \
    \  }\n\n    constexpr ModInt& operator++() noexcept {\n        _v++;\n       \
    \ if (_v == Modulus) _v = 0;\n        return *this;\n    }\n\n    constexpr ModInt&\
    \ operator--() noexcept {\n        if (_v == 0) _v = Modulus;\n        _v--;\n\
    \        return *this;\n    }\n\n    constexpr ModInt operator++(int) noexcept\
    \ {\n        ModInt res = *this;\n        ++*this;\n        return res;\n    }\n\
    \n    constexpr ModInt operator--(int) noexcept {\n        ModInt res = *this;\n\
    \        --*this;\n        return res;\n    }\n\n    constexpr ModInt& operator+=(const\
    \ ModInt& rhs) noexcept {\n        if constexpr (Modulus <= (uint32_t(1) << 31))\
    \ {\n            _v += rhs._v;\n            if (_v >= Modulus) _v -= Modulus;\n\
    \        } else {\n            const uint64_t sum = uint64_t(_v) + rhs._v;\n \
    \           _v = static_cast<uint32_t>(sum >= Modulus ? sum - Modulus : sum);\n\
    \        }\n        return *this;\n    }\n\n    constexpr ModInt& operator-=(const\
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
    \ 6 \"utilities/fast_io.hpp\"\n#include <cerrno>\n#include <charconv>\n#line 9\
    \ \"utilities/fast_io.hpp\"\n#include <cstdio>\n#include <cstdlib>\n#line 12 \"\
    utilities/fast_io.hpp\"\n#include <cstring>\n#include <iterator>\n#include <string>\n\
    #include <sys/stat.h>\n#line 18 \"utilities/fast_io.hpp\"\n#include <unistd.h>\n\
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
    \ m1une\n\n\n#line 7 \"verify/ds/range_query/lazy_kd_tree.test.cpp\"\n\n#line\
    \ 10 \"verify/ds/range_query/lazy_kd_tree.test.cpp\"\n#include <random>\n#line\
    \ 12 \"verify/ds/range_query/lazy_kd_tree.test.cpp\"\n\nusing Mint = m1une::math::modint998244353;\n\
    template <class T, int K>\nusing Tree = m1une::ds::LazyKdTree<m1une::acted_monoid::RangeAffineRangeSum<T>,\
    \ int, K>;\n\ntemplate <int K>\nvoid check() {\n    using Point = typename Tree<long\
    \ long, K>::point_type;\n    std::mt19937 rng(373 + K);\n    for (int n = 0; n\
    \ <= 32; ++n) {\n        std::vector<Point> points(n);\n        for (auto& p :\
    \ points) for (int& x : p) x = int(rng() % 5) - 2;\n        std::vector<long long>\
    \ a(n / 2, 3);\n        Tree<long long, K> tree(points, a);\n        a.resize(n);\n\
    \        std::vector<int> active(n);\n        std::fill_n(active.begin(), n /\
    \ 2, 1);\n        for (int step = 0; step < 300; ++step) {\n            Point\
    \ l, r;\n            for (int j = 0; j < K; ++j) {\n                l[j] = int(rng()\
    \ % 7) - 3;\n                r[j] = int(rng() % 7) - 3;\n                if (l[j]\
    \ > r[j]) std::swap(l[j], r[j]);\n            }\n            if (step % 9 == 0)\
    \ l.fill(-3), r.fill(3);\n            auto inside = [&](int i) {\n           \
    \     for (int j = 0; j < K; ++j) {\n                    if (points[i][j] < l[j]\
    \ || points[i][j] >= r[j]) return false;\n                }\n                return\
    \ true;\n            };\n            int mul = int(rng() % 3) - 1, b = int(rng()\
    \ % 21) - 10;\n            if (n && step % 4 == 1) {\n                int i =\
    \ rng() % n;\n                if (rng() % 3) {\n                    tree.set(i,\
    \ b);\n                    a[i] = b;\n                    active[i] = 1;\n   \
    \             } else {\n                    tree.erase(i);\n                 \
    \   active[i] = 0;\n                }\n            } else if (step % 3 != 2) {\n\
    \                tree.apply(l, r, {mul, b});\n                for (int i = 0;\
    \ i < n; ++i) if (active[i] && inside(i)) a[i] = mul * a[i] + b;\n           \
    \ }\n            int count = 0, total = 0;\n            long long sum = 0;\n \
    \           for (int i = 0; i < n; ++i) {\n                assert(tree.active(i)\
    \ == bool(active[i]));\n                assert(tree.get(i).sum == (active[i] ?\
    \ a[i] : 0));\n                total += active[i];\n                if (active[i]\
    \ && inside(i)) sum += a[i], ++count;\n            }\n            const auto result\
    \ = tree.prod(l, r);\n            assert(tree.active_count() == total && result.sum\
    \ == sum && result.size == count);\n        }\n    }\n}\n\nint main() {\n    check<1>();\n\
    \    check<2>();\n    check<3>();\n    m1une::utilities::FastInput in;\n    m1une::utilities::FastOutput\
    \ out;\n    int n, q;\n    if (!in.read(n, q)) return 0;\n    using Point = Tree<Mint,\
    \ 2>::point_type;\n    struct Query {\n        int type, index, a, b;\n      \
    \  Point l, r;\n    };\n    std::vector<Point> points(n);\n    std::vector<int>\
    \ weights(n);\n    for (int i = 0; i < n; ++i) in >> points[i][0] >> points[i][1]\
    \ >> weights[i];\n    std::vector<Query> queries(q);\n    for (auto& x : queries)\
    \ {\n        in >> x.type;\n        if (x.type == 0) {\n            in >> x.l[0]\
    \ >> x.l[1] >> x.a;\n            x.index = int(points.size());\n            points.push_back(x.l);\n\
    \        } else if (x.type == 1) {\n            in >> x.index >> x.a;\n      \
    \  } else {\n            in >> x.l[0] >> x.l[1] >> x.r[0] >> x.r[1];\n       \
    \     if (x.type == 3) in >> x.a >> x.b;\n        }\n    }\n    Tree<Mint, 2>\
    \ tree(points, weights);\n    for (const auto& x : queries) {\n        if (x.type\
    \ <= 1) tree.set(x.index, x.a);\n        else if (x.type == 2) out.println(tree.prod(x.l,\
    \ x.r).sum);\n        else tree.apply(x.l, x.r, {x.a, x.b});\n    }\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/dynamic_point_set_rectangle_affine_rectangle_sum\"\
    \n\n#include \"../../../acted_monoid/range_affine_range_sum.hpp\"\n#include \"\
    ../../../ds/range_query/lazy_kd_tree.hpp\"\n#include \"../../../math/modint.hpp\"\
    \n#include \"../../../utilities/fast_io.hpp\"\n\n#include <algorithm>\n#include\
    \ <cassert>\n#include <random>\n#include <vector>\n\nusing Mint = m1une::math::modint998244353;\n\
    template <class T, int K>\nusing Tree = m1une::ds::LazyKdTree<m1une::acted_monoid::RangeAffineRangeSum<T>,\
    \ int, K>;\n\ntemplate <int K>\nvoid check() {\n    using Point = typename Tree<long\
    \ long, K>::point_type;\n    std::mt19937 rng(373 + K);\n    for (int n = 0; n\
    \ <= 32; ++n) {\n        std::vector<Point> points(n);\n        for (auto& p :\
    \ points) for (int& x : p) x = int(rng() % 5) - 2;\n        std::vector<long long>\
    \ a(n / 2, 3);\n        Tree<long long, K> tree(points, a);\n        a.resize(n);\n\
    \        std::vector<int> active(n);\n        std::fill_n(active.begin(), n /\
    \ 2, 1);\n        for (int step = 0; step < 300; ++step) {\n            Point\
    \ l, r;\n            for (int j = 0; j < K; ++j) {\n                l[j] = int(rng()\
    \ % 7) - 3;\n                r[j] = int(rng() % 7) - 3;\n                if (l[j]\
    \ > r[j]) std::swap(l[j], r[j]);\n            }\n            if (step % 9 == 0)\
    \ l.fill(-3), r.fill(3);\n            auto inside = [&](int i) {\n           \
    \     for (int j = 0; j < K; ++j) {\n                    if (points[i][j] < l[j]\
    \ || points[i][j] >= r[j]) return false;\n                }\n                return\
    \ true;\n            };\n            int mul = int(rng() % 3) - 1, b = int(rng()\
    \ % 21) - 10;\n            if (n && step % 4 == 1) {\n                int i =\
    \ rng() % n;\n                if (rng() % 3) {\n                    tree.set(i,\
    \ b);\n                    a[i] = b;\n                    active[i] = 1;\n   \
    \             } else {\n                    tree.erase(i);\n                 \
    \   active[i] = 0;\n                }\n            } else if (step % 3 != 2) {\n\
    \                tree.apply(l, r, {mul, b});\n                for (int i = 0;\
    \ i < n; ++i) if (active[i] && inside(i)) a[i] = mul * a[i] + b;\n           \
    \ }\n            int count = 0, total = 0;\n            long long sum = 0;\n \
    \           for (int i = 0; i < n; ++i) {\n                assert(tree.active(i)\
    \ == bool(active[i]));\n                assert(tree.get(i).sum == (active[i] ?\
    \ a[i] : 0));\n                total += active[i];\n                if (active[i]\
    \ && inside(i)) sum += a[i], ++count;\n            }\n            const auto result\
    \ = tree.prod(l, r);\n            assert(tree.active_count() == total && result.sum\
    \ == sum && result.size == count);\n        }\n    }\n}\n\nint main() {\n    check<1>();\n\
    \    check<2>();\n    check<3>();\n    m1une::utilities::FastInput in;\n    m1une::utilities::FastOutput\
    \ out;\n    int n, q;\n    if (!in.read(n, q)) return 0;\n    using Point = Tree<Mint,\
    \ 2>::point_type;\n    struct Query {\n        int type, index, a, b;\n      \
    \  Point l, r;\n    };\n    std::vector<Point> points(n);\n    std::vector<int>\
    \ weights(n);\n    for (int i = 0; i < n; ++i) in >> points[i][0] >> points[i][1]\
    \ >> weights[i];\n    std::vector<Query> queries(q);\n    for (auto& x : queries)\
    \ {\n        in >> x.type;\n        if (x.type == 0) {\n            in >> x.l[0]\
    \ >> x.l[1] >> x.a;\n            x.index = int(points.size());\n            points.push_back(x.l);\n\
    \        } else if (x.type == 1) {\n            in >> x.index >> x.a;\n      \
    \  } else {\n            in >> x.l[0] >> x.l[1] >> x.r[0] >> x.r[1];\n       \
    \     if (x.type == 3) in >> x.a >> x.b;\n        }\n    }\n    Tree<Mint, 2>\
    \ tree(points, weights);\n    for (const auto& x : queries) {\n        if (x.type\
    \ <= 1) tree.set(x.index, x.a);\n        else if (x.type == 2) out.println(tree.prod(x.l,\
    \ x.r).sum);\n        else tree.apply(x.l, x.r, {x.a, x.b});\n    }\n}\n"
  dependsOn:
  - acted_monoid/range_affine_range_sum.hpp
  - ds/range_query/lazy_kd_tree.hpp
  - acted_monoid/concept.hpp
  - math/modint.hpp
  - utilities/fast_io.hpp
  isVerificationFile: true
  path: verify/ds/range_query/lazy_kd_tree.test.cpp
  requiredBy: []
  timestamp: '2026-12-24 16:05:29+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/ds/range_query/lazy_kd_tree.test.cpp
layout: document
redirect_from:
- /verify/verify/ds/range_query/lazy_kd_tree.test.cpp
- /verify/verify/ds/range_query/lazy_kd_tree.test.cpp.html
title: verify/ds/range_query/lazy_kd_tree.test.cpp
---
