---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: ds/range_query/disjoint_sparse_table.hpp
    title: Disjoint Sparse Table
  - icon: ':heavy_check_mark:'
    path: ds/range_query/sparse_table.hpp
    title: Sparse Table
  - icon: ':heavy_check_mark:'
    path: ds/range_query/sqrt_decomposition.hpp
    title: Square-Root Decomposition
  - icon: ':heavy_check_mark:'
    path: ds/segtree/segtree.hpp
    title: Segment Tree
  - icon: ':heavy_check_mark:'
    path: math/bit_ceil.hpp
    title: Bit Ceil
  - icon: ':heavy_check_mark:'
    path: monoid/concept.hpp
    title: Monoid Concept
  - icon: ':heavy_check_mark:'
    path: monoid/concept.hpp
    title: Monoid Concept
  - icon: ':heavy_check_mark:'
    path: monoid/gcd.hpp
    title: GCD Monoid
  - icon: ':heavy_check_mark:'
    path: monoid/max.hpp
    title: Max Monoid
  - icon: ':heavy_check_mark:'
    path: monoid/min.hpp
    title: Min Monoid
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
    PROBLEM: https://judge.yosupo.jp/problem/staticrmq
    links:
    - https://judge.yosupo.jp/problem/staticrmq
  bundledCode: "#line 1 \"verify/ds/range_query/sparse_table.test.cpp\"\n#define PROBLEM\
    \ \"https://judge.yosupo.jp/problem/staticrmq\"\n\n#line 1 \"ds/range_query/disjoint_sparse_table.hpp\"\
    \n\n\n\n#include <algorithm>\n#include <bit>\n#include <cassert>\n#include <concepts>\n\
    #include <utility>\n#include <vector>\n\n#line 1 \"monoid/concept.hpp\"\n\n\n\n\
    #line 5 \"monoid/concept.hpp\"\n\nnamespace m1une {\nnamespace monoid {\n\n//\
    \ Concept to check if a type satisfies the requirements of a Monoid.\n// A Monoid\
    \ must have a `value_type`, an identity element `id()`, and an associative binary\
    \ operation `op()`.\ntemplate <typename M>\nconcept IsMonoid = requires(typename\
    \ M::value_type a, typename M::value_type b) {\n    // 1. Must define `value_type`\n\
    \    typename M::value_type;\n\n    // 2. Must have a static method `id()` returning\
    \ `value_type`\n    { M::id() } -> std::same_as<typename M::value_type>;\n\n \
    \   // 3. Must have a static method `op(a, b)` returning `value_type`\n    { M::op(a,\
    \ b) } -> std::same_as<typename M::value_type>;\n};\n\n// Concept for groups.\
    \ A type satisfying this concept must also obey the group\n// laws; concepts can\
    \ check the interface but not the algebraic properties.\ntemplate <typename M>\n\
    concept IsGroup = IsMonoid<M> && requires(typename M::value_type a) {\n    { M::inv(a)\
    \ } -> std::same_as<typename M::value_type>;\n};\n\n// Concept for commutative\
    \ groups. Commutativity is a semantic requirement and\n// cannot be checked by\
    \ a C++ concept.\ntemplate <typename M>\nconcept IsCommutativeGroup = IsGroup<M>;\n\
    \n}  // namespace monoid\n}  // namespace m1une\n\n\n#line 12 \"ds/range_query/disjoint_sparse_table.hpp\"\
    \n\nnamespace m1une {\nnamespace ds {\n\n// A Disjoint Sparse Table for static\
    \ range queries.\n// It supports any associative monoid, including non-idempotent\
    \ and non-commutative ones.\ntemplate <m1une::monoid::IsMonoid Monoid>\nstruct\
    \ DisjointSparseTable {\n    using T = typename Monoid::value_type;\n\n   private:\n\
    \    int _n;\n    std::vector<std::vector<T>> _st;\n\n    void build(std::vector<T>\
    \ leaves) {\n        if (_n == 0) return;\n        const int levels = std::bit_width(unsigned(_n\
    \ - 1));\n        _st.reserve(std::max(1, levels));\n        _st.push_back(std::move(leaves));\n\
    \        // Level zero already holds the products of length one.\n        for\
    \ (int k = 1; k < levels; ++k) {\n            const int half = 1 << k;\n     \
    \       const auto& values = _st[0];\n            // A trailing unpaired half\
    \ has no query crossing its midpoint.\n            const int tail = unsigned(_n)\
    \ % (2u * half);\n            const int used = tail <= half ? _n - tail : _n;\n\
    \            auto& row = _st.emplace_back(values.begin(), values.begin() + used);\n\
    \            for (int start = 0; start < used; ) {\n                const int\
    \ mid = start + half;\n                const int end = mid + std::min(half, used\
    \ - mid);\n                for (int i = mid - 2; i >= start; --i) {\n        \
    \            row[i] = Monoid::op(values[i], row[i + 1]);\n                }\n\
    \                for (int i = mid + 1; i < end; ++i) {\n                    row[i]\
    \ = Monoid::op(row[i - 1], values[i]);\n                }\n                start\
    \ = end;\n            }\n        }\n    }\n\n   public:\n    DisjointSparseTable()\
    \ : _n(0) {}\n\n    explicit DisjointSparseTable(const std::vector<T>& v) : _n(int(v.size()))\
    \ {\n        build(v);\n    }\n\n    explicit DisjointSparseTable(std::vector<T>&&\
    \ v) : _n(int(v.size())) {\n        build(std::move(v));\n    }\n\n    // Constructs\
    \ a disjoint sparse table from a vector of a different type U.\n    // It automatically\
    \ adapts to the Monoid's initialization requirements:\n    // 1. Monoid::make(val)\
    \ if it exists.\n    // 2. Monoid::make(val, index) if the monoid requires global\
    \ indices.\n    // 3. static_cast<T>(val) as a fallback for simple monoids.\n\
    \    template <typename U>\n    requires (!std::same_as<U, T>) && (\n        requires(U\
    \ x) { Monoid::make(x); } ||\n        requires(U x, int i) { Monoid::make(x, i);\
    \ } ||\n        std::convertible_to<U, T>\n    )\n    explicit DisjointSparseTable(const\
    \ std::vector<U>& v) : _n(int(v.size())) {\n        std::vector<T> leaves;\n \
    \       leaves.reserve(_n);\n        for (int i = 0; i < _n; i++) {\n        \
    \    if constexpr (requires(U x) { Monoid::make(x); }) {\n                leaves.push_back(Monoid::make(v[i]));\n\
    \            } else if constexpr (requires(U x, int idx) { Monoid::make(x, idx);\
    \ }) {\n                leaves.push_back(Monoid::make(v[i], i));\n           \
    \ } else {\n                leaves.emplace_back(v[i]);\n            }\n      \
    \  }\n        build(std::move(leaves));\n    }\n\n    const std::vector<std::vector<T>>&\
    \ table() const {\n        return _st;\n    }\n\n    // Returns the product (result\
    \ of the monoid operation) in the range [l, r) in O(1) time.\n    T prod(int l,\
    \ int r) const {\n        assert(0 <= l && l <= r && r <= _n);\n        if (l\
    \ == r) return Monoid::id();\n\n        r--;\n        if (l == r) return _st[0][l];\n\
    \n        int k = std::bit_width((unsigned int)(l ^ r)) - 1;\n        return Monoid::op(_st[k][l],\
    \ _st[k][r]);\n    }\n};\n\n}  // namespace ds\n}  // namespace m1une\n\n\n#line\
    \ 1 \"ds/range_query/sparse_table.hpp\"\n\n\n\n#line 9 \"ds/range_query/sparse_table.hpp\"\
    \n\n#line 11 \"ds/range_query/sparse_table.hpp\"\n\nnamespace m1une {\nnamespace\
    \ ds {\n\n// A Sparse Table utilizing C++20 Concepts for type safety.\n// It requires\
    \ a Monoid struct that satisfies `m1une::monoid::IsMonoid`.\n// [IMPORTANT] For\
    \ O(1) range queries to work correctly, the monoid operation MUST be idempotent.\n\
    // i.e., Monoid::op(x, x) == x must hold (e.g., Min, Max, GCD, Bitwise AND/OR).\n\
    template <m1une::monoid::IsMonoid Monoid>\nstruct SparseTable {\n    using T =\
    \ typename Monoid::value_type;\n\n   private:\n    int _n;\n    std::vector<std::vector<T>>\
    \ _st;\n\n    void build(std::vector<T> leaves) {\n        if (_n == 0) return;\n\
    \        const int levels = std::bit_width(unsigned(_n));\n        _st.reserve(levels);\n\
    \        _st.push_back(std::move(leaves));\n        for (int k = 1; k < levels;\
    \ ++k) {\n            const int half = 1 << (k - 1);\n            const int count\
    \ = _n - (1 << k) + 1;\n            const auto& prev = _st[k - 1];\n         \
    \   auto& row = _st.emplace_back();\n            row.reserve(count);\n       \
    \     for (int i = 0; i < count; ++i) {\n                row.push_back(Monoid::op(prev[i],\
    \ prev[i + half]));\n            }\n        }\n    }\n\n   public:\n    SparseTable()\
    \ : _n(0) {}\n\n    explicit SparseTable(const std::vector<T>& v) : _n(int(v.size()))\
    \ {\n        build(v);\n    }\n\n    explicit SparseTable(std::vector<T>&& v)\
    \ : _n(int(v.size())) {\n        build(std::move(v));\n    }\n\n    // Constructs\
    \ a sparse table from a vector of a different type U.\n    // It automatically\
    \ adapts to the Monoid's initialization requirements:\n    // 1. Monoid::make(val)\
    \ if it exists.\n    // 2. Monoid::make(val, index) if the monoid requires global\
    \ indices.\n    // 3. static_cast<T>(val) as a fallback for simple monoids.\n\
    \    template <typename U>\n    requires (!std::same_as<U, T>) && (\n        requires(U\
    \ x) { Monoid::make(x); } ||\n        requires(U x, int i) { Monoid::make(x, i);\
    \ } ||\n        std::convertible_to<U, T>\n    )\n    explicit SparseTable(const\
    \ std::vector<U>& v) : _n(int(v.size())) {\n        std::vector<T> leaves;\n \
    \       leaves.reserve(_n);\n        for (int i = 0; i < _n; i++) {\n        \
    \    if constexpr (requires(U x) { Monoid::make(x); }) {\n                leaves.push_back(Monoid::make(v[i]));\n\
    \            } else if constexpr (requires(U x, int idx) { Monoid::make(x, idx);\
    \ }) {\n                leaves.push_back(Monoid::make(v[i], i));\n           \
    \ } else {\n                leaves.emplace_back(v[i]);\n            }\n      \
    \  }\n        build(std::move(leaves));\n    }\n\n    const std::vector<std::vector<T>>&\
    \ table() const {\n        return _st;\n    }\n\n    // Returns the product (result\
    \ of the monoid operation) in the range [l, r) in O(1) time.\n    // Requires\
    \ the monoid operation to be idempotent.\n    T prod(int l, int r) const {\n \
    \       assert(0 <= l && l <= r && r <= _n);\n        if (l == r) return Monoid::id();\n\
    \n        // Calculate the largest power of 2 less than or equal to the interval\
    \ length\n        int k = std::bit_width((unsigned int)(r - l)) - 1;\n       \
    \ return Monoid::op(_st[k][l], _st[k][r - (1 << k)]);\n    }\n};\n\n}  // namespace\
    \ ds\n}  // namespace m1une\n\n\n#line 1 \"ds/range_query/sqrt_decomposition.hpp\"\
    \n\n\n\n#line 6 \"ds/range_query/sqrt_decomposition.hpp\"\n#include <cmath>\n\
    #line 10 \"ds/range_query/sqrt_decomposition.hpp\"\n\n#line 12 \"ds/range_query/sqrt_decomposition.hpp\"\
    \n\nnamespace m1une {\nnamespace ds {\n\n// Mutable square-root decomposition\
    \ for point assignments and range products.\ntemplate <m1une::monoid::IsMonoid\
    \ Monoid>\nstruct SqrtDecomposition {\n    using T = typename Monoid::value_type;\n\
    \n   private:\n    int _n;\n    int _block_size;\n    int _block_count;\n    std::vector<T>\
    \ _values;\n    std::vector<T> _block_product;\n\n    template <class U>\n   \
    \ static T make_value(const U& value, int index) {\n        if constexpr (requires(U\
    \ x) { Monoid::make(x); }) {\n            return Monoid::make(value);\n      \
    \  } else if constexpr (requires(U x, int i) { Monoid::make(x, i); }) {\n    \
    \        return Monoid::make(value, index);\n        } else {\n            return\
    \ static_cast<T>(value);\n        }\n    }\n\n    void initialize_blocks() {\n\
    \        if (_n == 0) {\n            _block_size = 1;\n            _block_count\
    \ = 0;\n            _block_product.clear();\n            return;\n        }\n\
    \        _block_size = std::max(\n            1,\n            int(std::sqrt(static_cast<long\
    \ double>(_n)))\n        );\n        while (1LL * _block_size * _block_size <\
    \ _n) ++_block_size;\n        _block_count = 1 + (_n - 1) / _block_size;\n   \
    \     _block_product.assign(_block_count, Monoid::id());\n        for (int block\
    \ = 0; block < _block_count; ++block) {\n            rebuild_block(block);\n \
    \       }\n    }\n\n    void rebuild_block(int block) {\n        assert(0 <= block\
    \ && block < _block_count);\n        int left = block * _block_size;\n       \
    \ int right = left + std::min(_n - left, _block_size);\n        T product = Monoid::id();\n\
    \        for (int index = left; index < right; ++index) {\n            product\
    \ = Monoid::op(product, _values[index]);\n        }\n        _block_product[block]\
    \ = std::move(product);\n    }\n\n   public:\n    SqrtDecomposition()\n      \
    \  : _n(0), _block_size(1), _block_count(0) {}\n\n    explicit SqrtDecomposition(int\
    \ n)\n        : _n(n), _block_size(1), _block_count(0), _values(n, Monoid::id())\
    \ {\n        assert(0 <= n);\n        initialize_blocks();\n    }\n\n    explicit\
    \ SqrtDecomposition(const std::vector<T>& values)\n        : _n(int(values.size())),\n\
    \          _block_size(1),\n          _block_count(0),\n          _values(values)\
    \ {\n        initialize_blocks();\n    }\n\n    explicit SqrtDecomposition(std::vector<T>&&\
    \ values)\n        : _n(int(values.size())),\n          _block_size(1),\n    \
    \      _block_count(0),\n          _values(std::move(values)) {\n        initialize_blocks();\n\
    \    }\n\n    template <class U>\n    requires (!std::same_as<U, T>) && (\n  \
    \      requires(U x) { Monoid::make(x); } ||\n        requires(U x, int i) { Monoid::make(x,\
    \ i); } ||\n        std::convertible_to<U, T>\n    )\n    explicit SqrtDecomposition(const\
    \ std::vector<U>& values)\n        : _n(int(values.size())),\n          _block_size(1),\n\
    \          _block_count(0),\n          _values(values.size(), Monoid::id()) {\n\
    \        for (int index = 0; index < _n; ++index) {\n            _values[index]\
    \ = make_value(values[index], index);\n        }\n        initialize_blocks();\n\
    \    }\n\n    int size() const {\n        return _n;\n    }\n\n    bool empty()\
    \ const {\n        return _n == 0;\n    }\n\n    int block_size() const {\n  \
    \      return _block_size;\n    }\n\n    int block_count() const {\n        return\
    \ _block_count;\n    }\n\n    int block_of(int index) const {\n        assert(0\
    \ <= index && index < _n);\n        return index / _block_size;\n    }\n\n   \
    \ std::pair<int, int> block_range(int block) const {\n        assert(0 <= block\
    \ && block < _block_count);\n        int left = block * _block_size;\n       \
    \ return {left, left + std::min(_n - left, _block_size)};\n    }\n\n    const\
    \ std::vector<T>& values() const {\n        return _values;\n    }\n\n    const\
    \ std::vector<T>& block_products() const {\n        return _block_product;\n \
    \   }\n\n    typename std::vector<T>::const_reference get(int index) const {\n\
    \        assert(0 <= index && index < _n);\n        return _values[index];\n \
    \   }\n\n    typename std::vector<T>::const_reference operator[](int index) const\
    \ {\n        return get(index);\n    }\n\n    // Assigns one element and rebuilds\
    \ its block.\n    void set(int index, T value) {\n        assert(0 <= index &&\
    \ index < _n);\n        _values[index] = std::move(value);\n        rebuild_block(block_of(index));\n\
    \    }\n\n    // Returns the ordered monoid product over [left, right).\n    T\
    \ prod(int left, int right) const {\n        assert(0 <= left && left <= right\
    \ && right <= _n);\n        T result = Monoid::id();\n        while (left < right\
    \ && left % _block_size != 0) {\n            result = Monoid::op(result, _values[left++]);\n\
    \        }\n        while (_block_size <= right - left) {\n            result\
    \ = Monoid::op(\n                result,\n                _block_product[left\
    \ / _block_size]\n            );\n            left += _block_size;\n        }\n\
    \        while (left < right) {\n            result = Monoid::op(result, _values[left++]);\n\
    \        }\n        return result;\n    }\n\n    T all_prod() const {\n      \
    \  T result = Monoid::id();\n        for (const T& product : _block_product) {\n\
    \            result = Monoid::op(result, product);\n        }\n        return\
    \ result;\n    }\n};\n\n}  // namespace ds\n}  // namespace m1une\n\n\n#line 1\
    \ \"ds/segtree/segtree.hpp\"\n\n\n\n#line 10 \"ds/segtree/segtree.hpp\"\n\n#line\
    \ 1 \"math/bit_ceil.hpp\"\n\n\n\n#line 5 \"math/bit_ceil.hpp\"\n#include <type_traits>\n\
    \nnamespace m1une {\nnamespace math {\n\ntemplate <typename T>\nconstexpr T bit_ceil(T\
    \ n) {\n    if (n <= 1) return 1;\n    if constexpr (std::is_integral_v<T> &&\
    \ !std::is_same_v<T, bool>) {\n        using U = std::make_unsigned_t<T>;\n  \
    \      return static_cast<T>(std::bit_ceil(static_cast<U>(n)));\n    }\n    //\
    \ Preserve support for integer-like types with custom shift operators.\n    T\
    \ x = 1;\n    while (x < n) x <<= 1;\n    return x;\n}\n\n}  // namespace math\n\
    }  // namespace m1une\n\n\n#line 13 \"ds/segtree/segtree.hpp\"\n\nnamespace m1une\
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
    \ ds\n}  // namespace m1une\n\n\n#line 1 \"monoid/gcd.hpp\"\n\n\n\n#line 5 \"\
    monoid/gcd.hpp\"\n#include <limits>\n#include <numeric>\n#line 8 \"monoid/gcd.hpp\"\
    \n\nnamespace m1une {\nnamespace monoid {\n\n// Monoid for Greatest Common Divisor\
    \ (Range GCD).\ntemplate <typename T>\nstruct Gcd {\n    static_assert(std::is_integral_v<T>\
    \ && !std::is_same_v<T, bool>);\n    using value_type = T;\n    static constexpr\
    \ bool commutative = true;\n\n    // The identity element for GCD is 0.\n    static\
    \ constexpr T id() {\n        return T(0);\n    }\n\n    // Normalize signed inputs\
    \ before storing them as monoid elements.\n    static constexpr T make(T value)\
    \ {\n        if constexpr (std::is_signed_v<T>) {\n            assert(value !=\
    \ std::numeric_limits<T>::lowest());\n            if (value < 0) return -value;\n\
    \        }\n        return value;\n    }\n\n    // The monoid domain consists\
    \ of nonnegative integers.\n    static constexpr T op(const T& a, const T& b)\
    \ {\n        return std::gcd(a, b);\n    }\n};\n\n}  // namespace monoid\n}  //\
    \ namespace m1une\n\n\n#line 1 \"monoid/max.hpp\"\n\n\n\n#line 6 \"monoid/max.hpp\"\
    \n\nnamespace m1une {\nnamespace monoid {\n\n// Monoid for maximum (Range Maximum).\n\
    // The identity element defaults to the lowest possible value of type T, but can\
    \ be overridden.\ntemplate <typename T, T Id = std::numeric_limits<T>::lowest()>\n\
    struct Max {\n    using value_type = T;\n    static constexpr bool commutative\
    \ = true;\n\n    // Returns the identity element for maximum.\n    static constexpr\
    \ T id() {\n        return Id;\n    }\n\n    // Returns the maximum of a and b.\n\
    \    static constexpr T op(const T& a, const T& b) {\n        return std::max(a,\
    \ b);\n    }\n};\n\n}  // namespace monoid\n}  // namespace m1une\n\n\n#line 1\
    \ \"monoid/min.hpp\"\n\n\n\n#line 6 \"monoid/min.hpp\"\n\nnamespace m1une {\n\
    namespace monoid {\n\n// Monoid for minimum (Range Minimum).\n// The identity\
    \ element defaults to the maximum possible value of type T, but can be overridden.\n\
    template <typename T, T Id = std::numeric_limits<T>::max()>\nstruct Min {\n  \
    \  using value_type = T;\n    static constexpr bool commutative = true;\n\n  \
    \  // Returns the identity element for minimum.\n    static constexpr T id() {\n\
    \        return Id;\n    }\n\n    // Returns the minimum of a and b.\n    static\
    \ constexpr T op(const T& a, const T& b) {\n        return std::min(a, b);\n \
    \   }\n};\n\n}  // namespace monoid\n}  // namespace m1une\n\n\n#line 10 \"verify/ds/range_query/sparse_table.test.cpp\"\
    \n\n#line 1 \"utilities/fast_io.hpp\"\n\n\n\n#line 5 \"utilities/fast_io.hpp\"\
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
    \ m1une\n\n\n#line 15 \"verify/ds/range_query/sparse_table.test.cpp\"\n#include\
    \ <random>\n#line 18 \"verify/ds/range_query/sparse_table.test.cpp\"\n\nstruct\
    \ Minimum {\n    struct value_type {\n        int x;\n        explicit value_type(int\
    \ v) : x(v) {}\n    };\n    static value_type id() { return value_type(std::numeric_limits<int>::max());\
    \ }\n    static value_type op(value_type a, value_type b) { return a.x < b.x ?\
    \ a : b; }\n    static value_type make(int x, int i) { return value_type(x + i);\
    \ }\n};\n\nvoid check_constructors() {\n    using Table = m1une::ds::SparseTable<Minimum>;\n\
    \    std::mt19937 rng(42);\n    for (int n = 0; n <= 70; ++n) {\n        std::vector<int>\
    \ a(n);\n        std::vector<Minimum::value_type> leaves;\n        for (int i\
    \ = 0; i < n; ++i) {\n            a[i] = int(rng() % 100) - 50;\n            leaves.emplace_back(a[i]\
    \ + i);\n        }\n        Table copied(leaves), moved(std::move(leaves)), converted(a);\n\
    \        const auto& rows = copied.table();\n        assert(rows.empty() == (n\
    \ == 0));\n        for (int k = 0; k < int(rows.size()); k++) {\n            assert(int(rows[k].size())\
    \ == n - (1 << k) + 1);\n            for (int i = 0; i < int(rows[k].size());\
    \ i++) {\n                assert(rows[k][i].x == copied.prod(i, i + (1 << k)).x);\n\
    \            }\n        }\n        for (int l = 0; l <= n; ++l) {\n          \
    \  int best = Minimum::id().x;\n            for (int r = l; r <= n; ++r) {\n \
    \               if (r > l) best = std::min(best, a[r - 1] + r - 1);\n        \
    \        assert(copied.prod(l, r).x == best);\n                assert(moved.prod(l,\
    \ r).x == best);\n                assert(converted.prod(l, r).x == best);\n  \
    \          }\n        }\n    }\n}\n\ntemplate <class M>\nvoid check_idempotent_monoid(const\
    \ std::vector<int>& samples) {\n    using namespace m1une::ds;\n    for (int a\
    \ : samples) {\n        assert(M::op(a, M::id()) == a && M::op(M::id(), a) ==\
    \ a);\n        assert(M::op(a, a) == a);\n        for (int b : samples) {\n  \
    \          for (int c : samples) {\n                assert(M::op(M::op(a, b),\
    \ c) == M::op(a, M::op(b, c)));\n            }\n        }\n    }\n    for (int\
    \ n = 0; n <= int(samples.size()); ++n) {\n        const std::vector<int> values(samples.begin(),\
    \ samples.begin() + n);\n        const Segtree<M> tree(values);\n        const\
    \ SparseTable<M> sparse(values);\n        const DisjointSparseTable<M> disjoint(values);\n\
    \        const SqrtDecomposition<M> blocks(values);\n        for (int l = 0; l\
    \ <= n; ++l) {\n            int expected = M::id();\n            for (int r =\
    \ l; r <= n; ++r) {\n                if (r > l) expected = M::op(expected, values[r\
    \ - 1]);\n                assert(tree.prod(l, r) == expected && blocks.prod(l,\
    \ r) == expected);\n                assert(sparse.prod(l, r) == expected && disjoint.prod(l,\
    \ r) == expected);\n                if (l == 0 && r == n) {\n                \
    \    assert(tree.all_prod() == expected && blocks.all_prod() == expected);\n \
    \               }\n            }\n        }\n    }\n}\n\nint main() {\n    using\
    \ namespace m1une::monoid;\n    using G = Gcd<int>;\n    static_assert(G::make(-6)\
    \ == 6 && G::make(0) == 0);\n    static_assert(Gcd<unsigned>::make(7) == 7);\n\
    \    const int hi = std::numeric_limits<int>::max();\n    check_idempotent_monoid<G>({G::make(-6),\
    \ 0, 9, 12, 0, 18, 1, hi, hi});\n    const std::vector<int> samples = {hi, 0,\
    \ -2, -2, 7, std::numeric_limits<int>::lowest()};\n    check_idempotent_monoid<Min<int>>(samples);\n\
    \    check_idempotent_monoid<Max<int>>(samples);\n    check_constructors();\n\
    \    m1une::utilities::FastInput fast_input;\n    m1une::utilities::FastOutput\
    \ fast_output;\n\n    int N, Q;\n    fast_input >> N >> Q;\n\n    std::vector<long\
    \ long> A(N);\n    for (int i = 0; i < N; ++i) {\n        fast_input >> A[i];\n\
    \    }\n\n    m1une::ds::SparseTable<m1une::monoid::Min<long long>> st(A);\n\n\
    \    for (int q = 0; q < Q; ++q) {\n        int l, r;\n        fast_input >> l\
    \ >> r;\n\n        fast_output << st.prod(l, r) << \"\\n\";\n    }\n\n    return\
    \ 0;\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/staticrmq\"\n\n#include\
    \ \"../../../ds/range_query/disjoint_sparse_table.hpp\"\n#include \"../../../ds/range_query/sparse_table.hpp\"\
    \n#include \"../../../ds/range_query/sqrt_decomposition.hpp\"\n#include \"../../../ds/segtree/segtree.hpp\"\
    \n#include \"../../../monoid/gcd.hpp\"\n#include \"../../../monoid/max.hpp\"\n\
    #include \"../../../monoid/min.hpp\"\n\n#include \"../../../utilities/fast_io.hpp\"\
    \n#include <algorithm>\n#include <cassert>\n#include <limits>\n#include <random>\n\
    #include <utility>\n#include <vector>\n\nstruct Minimum {\n    struct value_type\
    \ {\n        int x;\n        explicit value_type(int v) : x(v) {}\n    };\n  \
    \  static value_type id() { return value_type(std::numeric_limits<int>::max());\
    \ }\n    static value_type op(value_type a, value_type b) { return a.x < b.x ?\
    \ a : b; }\n    static value_type make(int x, int i) { return value_type(x + i);\
    \ }\n};\n\nvoid check_constructors() {\n    using Table = m1une::ds::SparseTable<Minimum>;\n\
    \    std::mt19937 rng(42);\n    for (int n = 0; n <= 70; ++n) {\n        std::vector<int>\
    \ a(n);\n        std::vector<Minimum::value_type> leaves;\n        for (int i\
    \ = 0; i < n; ++i) {\n            a[i] = int(rng() % 100) - 50;\n            leaves.emplace_back(a[i]\
    \ + i);\n        }\n        Table copied(leaves), moved(std::move(leaves)), converted(a);\n\
    \        const auto& rows = copied.table();\n        assert(rows.empty() == (n\
    \ == 0));\n        for (int k = 0; k < int(rows.size()); k++) {\n            assert(int(rows[k].size())\
    \ == n - (1 << k) + 1);\n            for (int i = 0; i < int(rows[k].size());\
    \ i++) {\n                assert(rows[k][i].x == copied.prod(i, i + (1 << k)).x);\n\
    \            }\n        }\n        for (int l = 0; l <= n; ++l) {\n          \
    \  int best = Minimum::id().x;\n            for (int r = l; r <= n; ++r) {\n \
    \               if (r > l) best = std::min(best, a[r - 1] + r - 1);\n        \
    \        assert(copied.prod(l, r).x == best);\n                assert(moved.prod(l,\
    \ r).x == best);\n                assert(converted.prod(l, r).x == best);\n  \
    \          }\n        }\n    }\n}\n\ntemplate <class M>\nvoid check_idempotent_monoid(const\
    \ std::vector<int>& samples) {\n    using namespace m1une::ds;\n    for (int a\
    \ : samples) {\n        assert(M::op(a, M::id()) == a && M::op(M::id(), a) ==\
    \ a);\n        assert(M::op(a, a) == a);\n        for (int b : samples) {\n  \
    \          for (int c : samples) {\n                assert(M::op(M::op(a, b),\
    \ c) == M::op(a, M::op(b, c)));\n            }\n        }\n    }\n    for (int\
    \ n = 0; n <= int(samples.size()); ++n) {\n        const std::vector<int> values(samples.begin(),\
    \ samples.begin() + n);\n        const Segtree<M> tree(values);\n        const\
    \ SparseTable<M> sparse(values);\n        const DisjointSparseTable<M> disjoint(values);\n\
    \        const SqrtDecomposition<M> blocks(values);\n        for (int l = 0; l\
    \ <= n; ++l) {\n            int expected = M::id();\n            for (int r =\
    \ l; r <= n; ++r) {\n                if (r > l) expected = M::op(expected, values[r\
    \ - 1]);\n                assert(tree.prod(l, r) == expected && blocks.prod(l,\
    \ r) == expected);\n                assert(sparse.prod(l, r) == expected && disjoint.prod(l,\
    \ r) == expected);\n                if (l == 0 && r == n) {\n                \
    \    assert(tree.all_prod() == expected && blocks.all_prod() == expected);\n \
    \               }\n            }\n        }\n    }\n}\n\nint main() {\n    using\
    \ namespace m1une::monoid;\n    using G = Gcd<int>;\n    static_assert(G::make(-6)\
    \ == 6 && G::make(0) == 0);\n    static_assert(Gcd<unsigned>::make(7) == 7);\n\
    \    const int hi = std::numeric_limits<int>::max();\n    check_idempotent_monoid<G>({G::make(-6),\
    \ 0, 9, 12, 0, 18, 1, hi, hi});\n    const std::vector<int> samples = {hi, 0,\
    \ -2, -2, 7, std::numeric_limits<int>::lowest()};\n    check_idempotent_monoid<Min<int>>(samples);\n\
    \    check_idempotent_monoid<Max<int>>(samples);\n    check_constructors();\n\
    \    m1une::utilities::FastInput fast_input;\n    m1une::utilities::FastOutput\
    \ fast_output;\n\n    int N, Q;\n    fast_input >> N >> Q;\n\n    std::vector<long\
    \ long> A(N);\n    for (int i = 0; i < N; ++i) {\n        fast_input >> A[i];\n\
    \    }\n\n    m1une::ds::SparseTable<m1une::monoid::Min<long long>> st(A);\n\n\
    \    for (int q = 0; q < Q; ++q) {\n        int l, r;\n        fast_input >> l\
    \ >> r;\n\n        fast_output << st.prod(l, r) << \"\\n\";\n    }\n\n    return\
    \ 0;\n}\n"
  dependsOn:
  - ds/range_query/disjoint_sparse_table.hpp
  - monoid/concept.hpp
  - ds/range_query/sparse_table.hpp
  - ds/range_query/sqrt_decomposition.hpp
  - ds/segtree/segtree.hpp
  - math/bit_ceil.hpp
  - monoid/concept.hpp
  - monoid/gcd.hpp
  - monoid/max.hpp
  - monoid/min.hpp
  - utilities/fast_io.hpp
  isVerificationFile: true
  path: verify/ds/range_query/sparse_table.test.cpp
  requiredBy: []
  timestamp: '2026-12-24 16:05:29+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/ds/range_query/sparse_table.test.cpp
layout: document
redirect_from:
- /verify/verify/ds/range_query/sparse_table.test.cpp
- /verify/verify/ds/range_query/sparse_table.test.cpp.html
title: verify/ds/range_query/sparse_table.test.cpp
---
