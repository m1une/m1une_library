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
    path: algo/offline/parallel_binary_search.hpp
    title: Parallel Binary Search
  - icon: ':heavy_check_mark:'
    path: ds/detail/fenwick_value.hpp
    title: ds/detail/fenwick_value.hpp
  - icon: ':heavy_check_mark:'
    path: ds/detail/persistent_point_index.hpp
    title: ds/detail/persistent_point_index.hpp
  - icon: ':heavy_check_mark:'
    path: ds/detail/static_rectangle_coordinates.hpp
    title: ds/detail/static_rectangle_coordinates.hpp
  - icon: ':heavy_check_mark:'
    path: ds/detail/wavelet_matrix_bit_vector.hpp
    title: ds/detail/wavelet_matrix_bit_vector.hpp
  - icon: ':heavy_check_mark:'
    path: ds/detail/wavelet_matrix_bit_vector.hpp
    title: ds/detail/wavelet_matrix_bit_vector.hpp
  - icon: ':heavy_check_mark:'
    path: ds/range_query/fenwick_tree.hpp
    title: Fenwick Tree (Binary Indexed Tree)
  - icon: ':heavy_check_mark:'
    path: ds/range_query/linear_rmq.hpp
    title: Linear RMQ
  - icon: ':heavy_check_mark:'
    path: ds/range_query/sparse_table.hpp
    title: Sparse Table
  - icon: ':heavy_check_mark:'
    path: ds/range_query/static_rectangle_count.hpp
    title: Static Rectangle Count
  - icon: ':heavy_check_mark:'
    path: ds/segtree/dynamic_lazy_segtree.hpp
    title: Dynamic Lazy Segment Tree
  - icon: ':heavy_check_mark:'
    path: ds/segtree/dynamic_segtree_common.hpp
    title: ds/segtree/dynamic_segtree_common.hpp
  - icon: ':heavy_check_mark:'
    path: ds/segtree/dynamic_segtree_common.hpp
    title: ds/segtree/dynamic_segtree_common.hpp
  - icon: ':heavy_check_mark:'
    path: ds/segtree/lazy_segtree.hpp
    title: Lazy Segment Tree
  - icon: ':heavy_check_mark:'
    path: ds/segtree/persistent_dynamic_lazy_segtree.hpp
    title: Persistent Dynamic Lazy Segment Tree
  - icon: ':heavy_check_mark:'
    path: ds/segtree/persistent_frequency_segtree.hpp
    title: Persistent Frequency Segment Tree
  - icon: ':heavy_check_mark:'
    path: ds/segtree/persistent_node_pool.hpp
    title: ds/segtree/persistent_node_pool.hpp
  - icon: ':heavy_check_mark:'
    path: ds/segtree/persistent_segtree.hpp
    title: Persistent Segment Tree
  - icon: ':heavy_check_mark:'
    path: ds/segtree/segtree.hpp
    title: Segment Tree
  - icon: ':heavy_check_mark:'
    path: ds/wavelet_matrix/offline_point_update_wavelet_matrix_sum.hpp
    title: Offline Point Update Wavelet Matrix with Sums
  - icon: ':heavy_check_mark:'
    path: ds/wavelet_matrix/wavelet_matrix.hpp
    title: Wavelet Matrix
  - icon: ':heavy_check_mark:'
    path: math/bit_ceil.hpp
    title: Bit Ceil
  - icon: ':heavy_check_mark:'
    path: math/fps/convolution.hpp
    title: Convolution
  - icon: ':heavy_check_mark:'
    path: math/fps/internal/ntt998_faster.hpp
    title: math/fps/internal/ntt998_faster.hpp
  - icon: ':heavy_check_mark:'
    path: math/modint.hpp
    title: ModInt
  - icon: ':heavy_check_mark:'
    path: monoid/add.hpp
    title: Add Monoid
  - icon: ':heavy_check_mark:'
    path: monoid/concept.hpp
    title: Monoid Concept
  - icon: ':heavy_check_mark:'
    path: monoid/concept.hpp
    title: Monoid Concept
  - icon: ':heavy_check_mark:'
    path: monoid/min.hpp
    title: Min Monoid
  - icon: ':heavy_check_mark:'
    path: string/prefix_substring_lcs.hpp
    title: Prefix-Substring LCS
  - icon: ':heavy_check_mark:'
    path: utilities/fast_io.hpp
    title: Fast IO
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 1 \"benchmarks/library.cpp\"\n// Run each workload in its own\
    \ process to keep peak RSS independent.\n#include <algorithm>\n#include <chrono>\n\
    #include <cstdio>\n#include <random>\n#include <string_view>\n#include <string>\n\
    #include <utility>\n#include <vector>\n#if defined(__APPLE__) || defined(__linux__)\n\
    #include <sys/resource.h>\n#endif\n\n#line 1 \"algo/offline/parallel_binary_search.hpp\"\
    \n\n\n\n#line 5 \"algo/offline/parallel_binary_search.hpp\"\n#include <cassert>\n\
    #include <limits>\n#include <numeric>\n#line 9 \"algo/offline/parallel_binary_search.hpp\"\
    \n\nnamespace m1une {\nnamespace algo {\n\ntemplate <class Apply, class Check,\
    \ class Reset>\nstd::vector<int> parallel_binary_search(\n    int query_count,\n\
    \    int event_count,\n    Apply apply,\n    Check check,\n    Reset reset\n)\
    \ {\n    assert(0 <= query_count);\n    assert(0 <= event_count && event_count\
    \ < std::numeric_limits<int>::max());\n    if (query_count == 0) return {};\n\n\
    \    std::vector<int> low(query_count, -1);\n    std::vector<int> high(query_count,\
    \ event_count + 1);\n    std::vector<int> head(event_count + 1, -1), next(query_count);\n\
    \n    while (true) {\n        int last = -1;\n        // Link in reverse so checks\
    \ at the same prefix keep query order.\n        for (int query = query_count -\
    \ 1; query >= 0; --query) {\n            if (low[query] + 1 == high[query]) continue;\n\
    \            const int middle = std::midpoint(low[query], high[query]);\n    \
    \        next[query] = head[middle];\n            head[middle] = query;\n    \
    \        last = std::max(last, middle);\n        }\n        if (last < 0) break;\n\
    \n        reset();\n        for (int middle = 0; middle <= last; ++middle) {\n\
    \            if (middle > 0) apply(middle - 1);\n            for (int query =\
    \ head[middle]; query != -1; query = next[query]) {\n                if (check(query))\
    \ high[query] = middle;\n                else low[query] = middle;\n         \
    \   }\n            head[middle] = -1;\n        }\n    }\n\n    return high;\n\
    }\n\n}  // namespace algo\n}  // namespace m1une\n\n\n#line 1 \"string/prefix_substring_lcs.hpp\"\
    \n\n\n\n#line 6 \"string/prefix_substring_lcs.hpp\"\n#include <type_traits>\n\
    #line 9 \"string/prefix_substring_lcs.hpp\"\n\nnamespace m1une {\nnamespace string\
    \ {\n\n// Answers LCS-length queries between a prefix of the first sequence and\
    \ a\n// substring of the second sequence. Queries are evaluated as one offline\
    \ batch.\ntemplate <class FirstSequence, class SecondSequence>\nclass PrefixSubstringLcs\
    \ {\n   private:\n    struct Query {\n        int first_prefix;\n        int second_left;\n\
    \        int second_right;\n    };\n\n    FirstSequence _first;\n    SecondSequence\
    \ _second;\n    std::vector<Query> _queries;\n\n   public:\n    PrefixSubstringLcs(FirstSequence\
    \ first, SecondSequence second)\n        : _first(std::move(first)), _second(std::move(second))\
    \ {}\n\n    int first_size() const {\n        return int(_first.size());\n   \
    \ }\n\n    int second_size() const {\n        return int(_second.size());\n  \
    \  }\n\n    int query_count() const {\n        return int(_queries.size());\n\
    \    }\n\n    bool empty() const {\n        return _queries.empty();\n    }\n\n\
    \    void reserve(int query_capacity) {\n        assert(0 <= query_capacity);\n\
    \        _queries.reserve(query_capacity);\n    }\n\n    void clear() {\n    \
    \    _queries.clear();\n    }\n\n    // Adds LCS(first[0..first_prefix), second[second_left..second_right))\
    \ and\n    // returns its insertion-order ID.\n    int add_query(int first_prefix,\
    \ int second_left, int second_right) {\n        assert(0 <= first_prefix && first_prefix\
    \ <= first_size());\n        assert(0 <= second_left && second_left <= second_right);\n\
    \        assert(second_right <= second_size());\n        const int id = query_count();\n\
    \        _queries.push_back(Query{first_prefix, second_left, second_right});\n\
    \        return id;\n    }\n\n    std::vector<int> calculate() const {\n     \
    \   const int count = query_count();\n        std::vector<int> answers(count,\
    \ 0);\n        // Translate all nonempty queries to the smallest enclosing window.\n\
    \        int first_length = 0, offset = second_size(), end = 0;\n        for (const\
    \ Query& query : _queries) {\n            if (query.first_prefix == 0 || query.second_left\
    \ == query.second_right) continue;\n            first_length = std::max(first_length,\
    \ query.first_prefix);\n            offset = std::min(offset, query.second_left);\n\
    \            end = std::max(end, query.second_right);\n        }\n        if (first_length\
    \ == 0) return answers;\n        const int second_length = end - offset;\n\n \
    \       std::vector<std::vector<int>> queries_by_prefix(first_length + 1);\n \
    \       for (int id = 0; id < count; id++) {\n            const Query& query =\
    \ _queries[id];\n            if (query.first_prefix > 0 &&\n                query.second_left\
    \ < query.second_right) {\n                queries_by_prefix[query.first_prefix].push_back(id);\n\
    \            }\n        }\n\n        // seaweed[j] is the bottom endpoint of the\
    \ seaweed entering at j for\n        // the current prefix of the first sequence.\
    \ -1 denotes the left edge.\n        std::vector<int> seaweed(second_length);\n\
    \        for (int j = 0; j < second_length; j++) seaweed[j] = j;\n\n        std::vector<int>\
    \ heads(second_length + 1, -1);\n        std::vector<int> next(count, -1);\n \
    \       std::vector<int> fenwick(second_length + 1, 0);\n\n        for (int i\
    \ = 0; i < first_length; i++) {\n            int displaced = -1;\n           \
    \ for (int j = 0; j < second_length; j++) {\n                if (_first[i] ==\
    \ _second[offset + j] || seaweed[j] < displaced) {\n                    std::swap(seaweed[j],\
    \ displaced);\n                }\n            }\n\n            const std::vector<int>&\
    \ prefix_queries = queries_by_prefix[i + 1];\n            if (prefix_queries.empty())\
    \ continue;\n\n            std::fill(heads.begin(), heads.end(), -1);\n      \
    \      for (int id : prefix_queries) {\n                const int right = _queries[id].second_right\
    \ - offset;\n                next[id] = heads[right];\n                heads[right]\
    \ = id;\n            }\n            std::fill(fenwick.begin(), fenwick.end(),\
    \ 0);\n\n            int inserted = 0;\n            for (int right = 1; right\
    \ <= second_length; right++) {\n                const int endpoint = seaweed[right\
    \ - 1];\n                if (endpoint >= 0) {\n                    inserted++;\n\
    \                    for (int position = endpoint + 1;\n                     \
    \    position <= second_length;\n                         position += position\
    \ & -position) {\n                        fenwick[position]++;\n             \
    \       }\n                }\n\n                for (int id = heads[right]; id\
    \ != -1; id = next[id]) {\n                    const int left = _queries[id].second_left\
    \ - offset;\n                    int below_left = 0;\n                    for\
    \ (int position = left; position > 0;\n                         position -= position\
    \ & -position) {\n                        below_left += fenwick[position];\n \
    \                   }\n                    const int crossing = inserted - below_left;\n\
    \                    answers[id] = (right - left) - crossing;\n              \
    \  }\n            }\n        }\n        return answers;\n    }\n};\n\ntemplate\
    \ <class FirstSequence, class SecondSequence>\nPrefixSubstringLcs(FirstSequence&&,\
    \ SecondSequence&&)\n    -> PrefixSubstringLcs<\n        std::decay_t<FirstSequence>,\n\
    \        std::decay_t<SecondSequence>\n    >;\n\n}  // namespace string\n}  //\
    \ namespace m1une\n\n\n#line 1 \"acted_monoid/range_affine_range_sum.hpp\"\n\n\
    \n\n#line 5 \"acted_monoid/range_affine_range_sum.hpp\"\n\nnamespace m1une {\n\
    namespace acted_monoid {\n\ntemplate <typename T>\nstruct RangeAffineRangeSumNode\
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
    \n\n#line 1 \"ds/range_query/fenwick_tree.hpp\"\n\n\n\n#include <bit>\n#line 6\
    \ \"ds/range_query/fenwick_tree.hpp\"\n#include <cstddef>\n#line 9 \"ds/range_query/fenwick_tree.hpp\"\
    \n\n#line 1 \"ds/detail/fenwick_value.hpp\"\n\n\n\n#line 5 \"ds/detail/fenwick_value.hpp\"\
    \n\nnamespace m1une::ds::detail {\n\n// Signed Fenwick cells and partial sums\
    \ can exceed T before cancellation.\n// Compute modulo 2^w and convert back to\
    \ T only at the public boundary.\ntemplate <class T, bool = std::is_integral_v<T>\
    \ && std::is_signed_v<T>>\nstruct FenwickValue {\n    using type = T;\n};\n\n\
    template <class T>\nstruct FenwickValue<T, true> {\n    using type = std::make_unsigned_t<T>;\n\
    };\n\n}  // namespace m1une::ds::detail\n\n\n#line 11 \"ds/range_query/fenwick_tree.hpp\"\
    \n\nnamespace m1une {\nnamespace ds {\n\ntemplate <typename T>\nstruct FenwickTree\
    \ {\n   private:\n    using Cell = typename detail::FenwickValue<T>::type;\n \
    \   // The unsuccessful lower_bound result n + 1 must fit in int.\n    static\
    \ int checked_size(std::size_t n) {\n        assert(n < std::numeric_limits<int>::max());\n\
    \        return int(n);\n    }\n\n    int _n;\n    int _max_power;\n    std::vector<Cell>\
    \ _data;\n\n    Cell prefix_sum(int r) const {\n        Cell result{};\n     \
    \   const Cell* data = _data.data();\n        while (r > 0) {\n            result\
    \ += data[r];\n            r -= r & -r;\n        }\n        return result;\n \
    \   }\n\n   public:\n    FenwickTree() : _n(0), _max_power(0) {}\n\n    explicit\
    \ FenwickTree(int n)\n        : _n(checked_size(n)), _max_power(std::bit_floor(unsigned(_n))),\n\
    \          _data(_n + 1, Cell{}) {}\n\n    explicit FenwickTree(const std::vector<T>&\
    \ a)\n        : _n(checked_size(a.size())),\n          _max_power(std::bit_floor(unsigned(_n))),\n\
    \          _data(a.size() + 1, Cell{}) {\n        for (unsigned i = 1; i <= unsigned(_n);\
    \ ++i) {\n            _data[i] += a[i - 1];\n            const unsigned p = i\
    \ + (i & -i);\n            if (p <= unsigned(_n)) {\n                _data[p]\
    \ += _data[i];\n            }\n        }\n    }\n\n    int size() const {\n  \
    \      return _n;\n    }\n\n    bool empty() const {\n        return _n == 0;\n\
    \    }\n\n    // Adds `x` to the element at zero-based index `p`.\n    void add(int\
    \ p, const T& x) {\n        assert(0 <= p && p < _n);\n        unsigned i = unsigned(p)\
    \ + 1;\n        Cell* data = _data.data();\n        while (i <= unsigned(_n))\
    \ {\n            data[i] += x;\n            i += i & -i;\n        }\n    }\n\n\
    \    // Returns the sum of elements in the range [0, r).\n    T sum(int r) const\
    \ {\n        assert(0 <= r && r <= _n);\n        return prefix_sum(r);\n    }\n\
    \n    // Returns the sum of elements in the range [l, r).\n    T sum(int l, int\
    \ r) const {\n        assert(0 <= l && l <= r && r <= _n);\n        return prefix_sum(r)\
    \ - prefix_sum(l);\n    }\n\n    // Returns the minimum index `r` such that the\
    \ sum of [0, r) >= w.\n    // Requires all elements in the tree to be non-negative.\n\
    \    int lower_bound(T w) const {\n        if (w <= 0) return 0;\n        Cell\
    \ target = w;\n        int x = 0;\n        const Cell* data = _data.data();\n\
    \        for (int k = _max_power; k > 0; k >>= 1) {\n            if (x + k <=\
    \ _n && data[x + k] < target) {\n                target -= data[x + k];\n    \
    \            x += k;\n            }\n        }\n        return x + 1;\n    }\n\
    };\n\n}  // namespace ds\n}  // namespace m1une\n\n\n#line 1 \"ds/range_query/linear_rmq.hpp\"\
    \n\n\n\n#line 9 \"ds/range_query/linear_rmq.hpp\"\n\nnamespace m1une::ds {\n\n\
    template <class T>\nclass LinearRMQ {\n    std::vector<T> _values;\n    std::vector<unsigned>\
    \ _mask;\n    std::vector<std::vector<int>> _table;\n    int _width = 1;\n\n \
    \   // Candidates are passed in interval order. Keep the first on ties.\n    int\
    \ better(int a, int b) const {\n        return _values[b] < _values[a] ? b : a;\n\
    \    }\n\n    // The stack at r contains exactly the suffix minima of its block\
    \ up to r.\n    int within(int base, int l, int r) const {\n        return base\
    \ + std::countr_zero(_mask[r] & (~0u << (l - base)));\n    }\n\n   public:\n \
    \   LinearRMQ() = default;\n\n    explicit LinearRMQ(std::vector<T> values) :\
    \ _values(std::move(values)) {\n        assert(_values.size() <= std::numeric_limits<int>::max());\n\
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
    \n\n#line 1 \"ds/range_query/sparse_table.hpp\"\n\n\n\n#line 6 \"ds/range_query/sparse_table.hpp\"\
    \n#include <concepts>\n#line 9 \"ds/range_query/sparse_table.hpp\"\n\n#line 1\
    \ \"monoid/concept.hpp\"\n\n\n\n#line 5 \"monoid/concept.hpp\"\n\nnamespace m1une\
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
    \ namespace m1une\n\n\n#line 11 \"ds/range_query/sparse_table.hpp\"\n\nnamespace\
    \ m1une {\nnamespace ds {\n\n// A Sparse Table utilizing C++20 Concepts for type\
    \ safety.\n// It requires a Monoid struct that satisfies `m1une::monoid::IsMonoid`.\n\
    // [IMPORTANT] For O(1) range queries to work correctly, the monoid operation\
    \ MUST be idempotent.\n// i.e., Monoid::op(x, x) == x must hold (e.g., Min, Max,\
    \ GCD, Bitwise AND/OR).\ntemplate <m1une::monoid::IsMonoid Monoid>\nstruct SparseTable\
    \ {\n    using T = typename Monoid::value_type;\n\n   private:\n    int _n;\n\
    \    std::vector<std::vector<T>> _st;\n\n    void build(std::vector<T> leaves)\
    \ {\n        if (_n == 0) return;\n        const int levels = std::bit_width(unsigned(_n));\n\
    \        _st.reserve(levels);\n        _st.push_back(std::move(leaves));\n   \
    \     for (int k = 1; k < levels; ++k) {\n            const int half = 1 << (k\
    \ - 1);\n            const int count = _n - (1 << k) + 1;\n            const auto&\
    \ prev = _st[k - 1];\n            auto& row = _st.emplace_back();\n          \
    \  row.reserve(count);\n            for (int i = 0; i < count; ++i) {\n      \
    \          row.push_back(Monoid::op(prev[i], prev[i + half]));\n            }\n\
    \        }\n    }\n\n   public:\n    SparseTable() : _n(0) {}\n\n    explicit\
    \ SparseTable(const std::vector<T>& v) : _n(int(v.size())) {\n        build(v);\n\
    \    }\n\n    explicit SparseTable(std::vector<T>&& v) : _n(int(v.size())) {\n\
    \        build(std::move(v));\n    }\n\n    // Constructs a sparse table from\
    \ a vector of a different type U.\n    // It automatically adapts to the Monoid's\
    \ initialization requirements:\n    // 1. Monoid::make(val) if it exists.\n  \
    \  // 2. Monoid::make(val, index) if the monoid requires global indices.\n   \
    \ // 3. static_cast<T>(val) as a fallback for simple monoids.\n    template <typename\
    \ U>\n    requires (!std::same_as<U, T>) && (\n        requires(U x) { Monoid::make(x);\
    \ } ||\n        requires(U x, int i) { Monoid::make(x, i); } ||\n        std::convertible_to<U,\
    \ T>\n    )\n    explicit SparseTable(const std::vector<U>& v) : _n(int(v.size()))\
    \ {\n        std::vector<T> leaves;\n        leaves.reserve(_n);\n        for\
    \ (int i = 0; i < _n; i++) {\n            if constexpr (requires(U x) { Monoid::make(x);\
    \ }) {\n                leaves.push_back(Monoid::make(v[i]));\n            } else\
    \ if constexpr (requires(U x, int idx) { Monoid::make(x, idx); }) {\n        \
    \        leaves.push_back(Monoid::make(v[i], i));\n            } else {\n    \
    \            leaves.emplace_back(v[i]);\n            }\n        }\n        build(std::move(leaves));\n\
    \    }\n\n    const std::vector<std::vector<T>>& table() const {\n        return\
    \ _st;\n    }\n\n    // Returns the product (result of the monoid operation) in\
    \ the range [l, r) in O(1) time.\n    // Requires the monoid operation to be idempotent.\n\
    \    T prod(int l, int r) const {\n        assert(0 <= l && l <= r && r <= _n);\n\
    \        if (l == r) return Monoid::id();\n\n        // Calculate the largest\
    \ power of 2 less than or equal to the interval length\n        int k = std::bit_width((unsigned\
    \ int)(r - l)) - 1;\n        return Monoid::op(_st[k][l], _st[k][r - (1 << k)]);\n\
    \    }\n};\n\n}  // namespace ds\n}  // namespace m1une\n\n\n#line 1 \"ds/range_query/static_rectangle_count.hpp\"\
    \n\n\n\n#line 5 \"ds/range_query/static_rectangle_count.hpp\"\n#include <tuple>\n\
    #line 8 \"ds/range_query/static_rectangle_count.hpp\"\n\n#line 1 \"ds/detail/static_rectangle_coordinates.hpp\"\
    \n\n\n\n#line 9 \"ds/detail/static_rectangle_coordinates.hpp\"\n\nnamespace m1une::ds::detail\
    \ {\n\ntemplate <class X, class Y>\nclass StaticRectangleCoordinates {\n    std::vector<X>\
    \ _xs;\n    std::vector<Y> _ys;\n\n    template <class T>\n    static int rank(const\
    \ std::vector<T>& values, const T& value) {\n        return int(std::lower_bound(values.begin(),\
    \ values.end(), value) -\n                   values.begin());\n    }\n\n   public:\n\
    \    // Sort the whole records so weights stay aligned with the returned ranks.\n\
    \    template <class Point>\n    std::vector<int> build(std::vector<Point>& points)\
    \ {\n        std::sort(points.begin(), points.end(), [](const Point& a, const\
    \ Point& b) {\n            return std::get<0>(a) < std::get<0>(b);\n        });\n\
    \n        _xs.clear();\n        _ys.clear();\n        _xs.reserve(points.size());\n\
    \        _ys.reserve(points.size());\n        for (const auto& point : points)\
    \ {\n            _xs.push_back(std::get<0>(point));\n            _ys.push_back(std::get<1>(point));\n\
    \        }\n        std::sort(_ys.begin(), _ys.end());\n        auto equal = [](const\
    \ Y& a, const Y& b) {\n            return !(a < b) && !(b < a);\n        };\n\
    \        _ys.erase(std::unique(_ys.begin(), _ys.end(), equal), _ys.end());\n\n\
    \        std::vector<int> ranks;\n        ranks.reserve(points.size());\n    \
    \    for (const auto& point : points) {\n            ranks.push_back(rank(_ys,\
    \ std::get<1>(point)));\n        }\n        return ranks;\n    }\n\n    std::tuple<int,\
    \ int, int, int> bounds(\n        const X& left,\n        const X& right,\n  \
    \      const Y& lower,\n        const Y& upper\n    ) const {\n        assert(!(right\
    \ < left));\n        assert(!(upper < lower));\n        // Keep repeated x values\
    \ so both bounds land on group boundaries.\n        return {rank(_xs, left), rank(_xs,\
    \ right), rank(_ys, lower), rank(_ys, upper)};\n    }\n};\n\n}  // namespace m1une::ds::detail\n\
    \n\n#line 1 \"ds/wavelet_matrix/wavelet_matrix.hpp\"\n\n\n\n#line 8 \"ds/wavelet_matrix/wavelet_matrix.hpp\"\
    \n#include <cstdint>\n#line 10 \"ds/wavelet_matrix/wavelet_matrix.hpp\"\n#include\
    \ <optional>\n#line 14 \"ds/wavelet_matrix/wavelet_matrix.hpp\"\n\n#line 1 \"\
    ds/detail/wavelet_matrix_bit_vector.hpp\"\n\n\n\n#line 8 \"ds/detail/wavelet_matrix_bit_vector.hpp\"\
    \n\n#if defined(__AVX2__) || defined(__BMI2__)\n#include <immintrin.h>\n#endif\n\
    \nnamespace m1une {\nnamespace ds {\nnamespace detail {\n\nstruct WaveletMatrixBitVector\
    \ {\n    std::vector<std::uint64_t> bits;\n    std::vector<int> prefix;\n\n  \
    \  WaveletMatrixBitVector() = default;\n\n    explicit WaveletMatrixBitVector(int\
    \ n)\n        : bits(((std::size_t(n) + 63) >> 6) + 1, 0),\n          prefix(bits.size(),\
    \ 0) {}\n\n    // Pack one bit from each of at most 64 keys, lowest index first.\n\
    \    template <class Word>\n    static std::uint64_t extract_bits(\n        const\
    \ Word* values,\n        int count,\n        int shift\n    ) {\n        std::uint64_t\
    \ result = 0;\n        int i = 0;\n#if defined(__AVX2__)\n        if constexpr\
    \ (sizeof(Word) == 8) {\n            __m128i left = _mm_cvtsi32_si128(63 - shift);\n\
    \            for (; i + 4 <= count; i += 4) {\n                __m256i data =\
    \ _mm256_loadu_si256(\n                    reinterpret_cast<const __m256i*>(values\
    \ + i)\n                );\n                data = _mm256_sll_epi64(data, left);\n\
    \                int mask = _mm256_movemask_pd(_mm256_castsi256_pd(data));\n \
    \               result |= std::uint64_t(mask) << i;\n            }\n        }\
    \ else if constexpr (sizeof(Word) == 4) {\n            __m128i left = _mm_cvtsi32_si128(31\
    \ - shift);\n            for (; i + 8 <= count; i += 8) {\n                __m256i\
    \ data = _mm256_loadu_si256(\n                    reinterpret_cast<const __m256i*>(values\
    \ + i)\n                );\n                data = _mm256_sll_epi32(data, left);\n\
    \                int mask = _mm256_movemask_ps(_mm256_castsi256_ps(data));\n \
    \               result |= std::uint64_t(mask) << i;\n            }\n        }\n\
    #endif\n        for (; i < count; i++) {\n            result |= std::uint64_t((values[i]\
    \ >> shift) & Word(1))\n                      << i;\n        }\n        return\
    \ result;\n    }\n\n    void build() {\n        for (std::size_t i = 0; i + 1\
    \ < bits.size(); i++) {\n            prefix[i + 1] = prefix[i] + std::popcount(bits[i]);\n\
    \        }\n    }\n\n    bool get(int p) const {\n        return (bits[std::size_t(p)\
    \ >> 6] >> (p & 63)) & 1;\n    }\n\n    int rank1(int r) const {\n        std::size_t\
    \ word = std::size_t(r) >> 6;\n        int offset = r & 63;\n        int result\
    \ = prefix[word];\n#if defined(__BMI2__)\n        result += std::popcount(\n \
    \           _bzhi_u64(bits[word], static_cast<unsigned int>(offset))\n       \
    \ );\n#else\n        if (offset != 0) {\n            result += std::popcount(\n\
    \                bits[word] & ((std::uint64_t(1) << offset) - 1)\n           \
    \ );\n        }\n#endif\n        return result;\n    }\n};\n\n}  // namespace\
    \ detail\n}  // namespace ds\n}  // namespace m1une\n\n\n#line 16 \"ds/wavelet_matrix/wavelet_matrix.hpp\"\
    \n\nnamespace m1une {\nnamespace ds {\n\n// A static wavelet matrix for integral\
    \ values.\ntemplate <std::integral T>\nrequires(!std::same_as<std::remove_cv_t<T>,\
    \ bool>)\nstruct WaveletMatrix {\n    using value_type = T;\n    using unsigned_type\
    \ = std::make_unsigned_t<T>;\n\n   private:\n    static constexpr int value_bit_width\
    \ =\n        std::numeric_limits<unsigned_type>::digits;\n    static constexpr\
    \ unsigned_type sign_mask = [] {\n        if constexpr (std::signed_integral<T>)\
    \ {\n            return unsigned_type(1) << (value_bit_width - 1);\n        }\
    \ else {\n            return unsigned_type(0);\n        }\n    }();\n\n    using\
    \ BitVector = detail::WaveletMatrixBitVector;\n\n    int _n;\n    int _log;\n\
    \    unsigned_type _base;\n    unsigned_type _min_key;\n    unsigned_type _max_key;\n\
    \    std::vector<BitVector> _matrix;\n    std::vector<int> _zero_count;\n\n  \
    \  static unsigned_type encode(T value) {\n        unsigned_type bits;\n     \
    \   if constexpr (std::signed_integral<T>) {\n            bits = std::bit_cast<unsigned_type>(value);\n\
    \        } else {\n            bits = value;\n        }\n        return bits ^\
    \ sign_mask;\n    }\n\n    static T decode(unsigned_type key) {\n        unsigned_type\
    \ bits = key ^ sign_mask;\n        if constexpr (std::signed_integral<T>) {\n\
    \            return std::bit_cast<T>(bits);\n        } else {\n            return\
    \ bits;\n        }\n    }\n\n    bool bit(unsigned_type value, int level) const\
    \ {\n        return (value >> (_log - 1 - level)) & unsigned_type(1);\n    }\n\
    \n    int count_less_encoded(int l, int r, unsigned_type upper) const {\n    \
    \    if (_n == 0 || upper <= _min_key) return 0;\n        if (upper > _max_key)\
    \ return r - l;\n        upper -= _base;\n\n        int result = 0;\n        for\
    \ (int level = 0; level < _log; level++) {\n            int l1 = _matrix[level].rank1(l);\n\
    \            int r1 = _matrix[level].rank1(r);\n            if (bit(upper, level))\
    \ {\n                result += (r - l) - (r1 - l1);\n                l = _zero_count[level]\
    \ + l1;\n                r = _zero_count[level] + r1;\n            } else {\n\
    \                l -= l1;\n                r -= r1;\n            }\n        }\n\
    \        return result;\n    }\n\n   public:\n    WaveletMatrix()\n        : _n(0),\n\
    \          _log(0),\n          _base(0),\n          _min_key(0),\n          _max_key(0)\
    \ {}\n\n    explicit WaveletMatrix(const std::vector<T>& values)\n        : _n(int(values.size())),\n\
    \          _log(0),\n          _base(0),\n          _min_key(0),\n          _max_key(0)\
    \ {\n        std::vector<unsigned_type> current(_n);\n        std::vector<unsigned_type>\
    \ next(_n);\n        for (int i = 0; i < _n; i++) current[i] = encode(values[i]);\n\
    \        if (_n == 0) return;\n\n        _min_key = current[0];\n        _max_key\
    \ = current[0];\n        for (unsigned_type key : current) {\n            if (key\
    \ < _min_key) _min_key = key;\n            if (_max_key < key) _max_key = key;\n\
    \        }\n        // Only rebase the input if doing so eliminates a level. Otherwise\n\
    \        // the low bits already encode offsets from a shared aligned base.\n\
    \        _log = int(std::bit_width(unsigned_type(_max_key - _min_key)));\n   \
    \     if (_log < int(std::bit_width(unsigned_type(_min_key ^ _max_key)))) {\n\
    \            _base = _min_key;\n            for (auto& key : current) key -= _base;\n\
    \        } else if (_log < value_bit_width) {\n            _base = unsigned_type((_min_key\
    \ >> _log) << _log);\n        }\n        _zero_count.assign(_log, 0);\n\n    \
    \    _matrix.reserve(_log);\n        for (int level = 0; level < _log; level++)\
    \ {\n            _matrix.emplace_back(_n);\n            BitVector& bit_vector\
    \ = _matrix.back();\n            int shift = _log - 1 - level;\n            int\
    \ zeros = 0;\n            for (int base = 0; base < _n; base += 64) {\n      \
    \          int count = std::min(64, _n - base);\n                std::uint64_t\
    \ word = BitVector::extract_bits(\n                    current.data() + base,\n\
    \                    count,\n                    shift\n                );\n \
    \               bit_vector.bits[std::size_t(base) >> 6] = word;\n            \
    \    zeros += count - std::popcount(word);\n            }\n            bit_vector.build();\n\
    \n            _zero_count[level] = zeros;\n            int zero_pos = 0;\n   \
    \         int one_pos = zeros;\n            for (int base = 0; base < _n; base\
    \ += 64) {\n                int count = std::min(64, _n - base);\n           \
    \     std::uint64_t ones = bit_vector.bits[std::size_t(base) >> 6];\n        \
    \        std::uint64_t valid = count == 64\n                                 \
    \         ? ~std::uint64_t(0)\n                                          : (std::uint64_t(1)\
    \ << count) - 1;\n                std::uint64_t zeroes = (~ones) & valid;\n  \
    \              while (zeroes != 0) {\n                    int offset = std::countr_zero(zeroes);\n\
    \                    next[zero_pos++] = current[base + offset];\n            \
    \        zeroes &= zeroes - 1;\n                }\n                while (ones\
    \ != 0) {\n                    int offset = std::countr_zero(ones);\n        \
    \            next[one_pos++] = current[base + offset];\n                    ones\
    \ &= ones - 1;\n                }\n            }\n            current.swap(next);\n\
    \        }\n    }\n\n    int size() const {\n        return _n;\n    }\n\n   \
    \ bool empty() const {\n        return _n == 0;\n    }\n\n    T access(int p)\
    \ const {\n        assert(0 <= p && p < _n);\n        unsigned_type key = 0;\n\
    \        for (int level = 0; level < _log; level++) {\n            int ones_before\
    \ = _matrix[level].rank1(p);\n            bool one = _matrix[level].get(p);\n\
    \            if (one) {\n                key |= unsigned_type(1) << (_log - 1\
    \ - level);\n                p = _zero_count[level] + ones_before;\n         \
    \   } else {\n                p -= ones_before;\n            }\n        }\n  \
    \      return decode(unsigned_type(key + _base));\n    }\n\n    T operator[](int\
    \ p) const {\n        return access(p);\n    }\n\n    int rank(T value, int r)\
    \ const {\n        assert(0 <= r && r <= _n);\n        return rank(value, 0, r);\n\
    \    }\n\n    int rank(T value, int l, int r) const {\n        assert(0 <= l &&\
    \ l <= r && r <= _n);\n        unsigned_type key = encode(value);\n        if\
    \ (_n == 0 || key < _min_key || _max_key < key) return 0;\n        key -= _base;\n\
    \        for (int level = 0; level < _log; level++) {\n            int l1 = _matrix[level].rank1(l);\n\
    \            int r1 = _matrix[level].rank1(r);\n            if (bit(key, level))\
    \ {\n                l = _zero_count[level] + l1;\n                r = _zero_count[level]\
    \ + r1;\n            } else {\n                l -= l1;\n                r -=\
    \ r1;\n            }\n        }\n        return r - l;\n    }\n\n    T kth_smallest(int\
    \ l, int r, int k) const {\n        assert(0 <= l && l <= r && r <= _n);\n   \
    \     assert(0 <= k && k < r - l);\n        unsigned_type key = 0;\n        for\
    \ (int level = 0; level < _log; level++) {\n            int l1 = _matrix[level].rank1(l);\n\
    \            int r1 = _matrix[level].rank1(r);\n            int l0 = l - l1;\n\
    \            int r0 = r - r1;\n            int zeros = r0 - l0;\n            if\
    \ (k < zeros) {\n                l = l0;\n                r = r0;\n          \
    \  } else {\n                k -= zeros;\n                key |= unsigned_type(1)\
    \ << (_log - 1 - level);\n                l = _zero_count[level] + l1;\n     \
    \           r = _zero_count[level] + r1;\n            }\n        }\n        return\
    \ decode(unsigned_type(key + _base));\n    }\n\n    T kth_largest(int l, int r,\
    \ int k) const {\n        assert(0 <= l && l <= r && r <= _n);\n        assert(0\
    \ <= k && k < r - l);\n        return kth_smallest(l, r, r - l - 1 - k);\n   \
    \ }\n\n    int range_freq(int l, int r, T upper) const {\n        assert(0 <=\
    \ l && l <= r && r <= _n);\n        return count_less_encoded(l, r, encode(upper));\n\
    \    }\n\n    int range_freq(int l, int r, T lower, T upper) const {\n       \
    \ assert(0 <= l && l <= r && r <= _n);\n        if (upper <= lower) return 0;\n\
    \        return range_freq(l, r, upper) - range_freq(l, r, lower);\n    }\n\n\
    \    std::optional<T> prev_value(int l, int r, T upper) const {\n        assert(0\
    \ <= l && l <= r && r <= _n);\n        int count = range_freq(l, r, upper);\n\
    \        if (count == 0) return std::nullopt;\n        return kth_smallest(l,\
    \ r, count - 1);\n    }\n\n    std::optional<T> next_value(int l, int r, T lower)\
    \ const {\n        assert(0 <= l && l <= r && r <= _n);\n        int count = range_freq(l,\
    \ r, lower);\n        if (count == r - l) return std::nullopt;\n        return\
    \ kth_smallest(l, r, count);\n    }\n};\n\n}  // namespace ds\n}  // namespace\
    \ m1une\n\n\n#line 11 \"ds/range_query/static_rectangle_count.hpp\"\n\nnamespace\
    \ m1une {\nnamespace ds {\n\ntemplate <class X, class Y = X>\nclass StaticRectangleCount\
    \ {\n   public:\n    using x_type = X;\n    using y_type = Y;\n    using point_type\
    \ = std::pair<X, Y>;\n\n   private:\n    detail::StaticRectangleCoordinates<X,\
    \ Y> _coordinates;\n    WaveletMatrix<int> _matrix;\n\n   public:\n    StaticRectangleCount()\
    \ = default;\n\n    explicit StaticRectangleCount(const std::vector<point_type>&\
    \ points) {\n        build(points);\n    }\n\n    StaticRectangleCount(\n    \
    \    const std::vector<X>& x_coordinates,\n        const std::vector<Y>& y_coordinates\n\
    \    ) {\n        build(x_coordinates, y_coordinates);\n    }\n\n    void build(std::vector<point_type>\
    \ points) {\n        _matrix = WaveletMatrix<int>(_coordinates.build(points));\n\
    \    }\n\n    void build(\n        const std::vector<X>& x_coordinates,\n    \
    \    const std::vector<Y>& y_coordinates\n    ) {\n        assert(x_coordinates.size()\
    \ == y_coordinates.size());\n        std::vector<point_type> points;\n       \
    \ points.reserve(x_coordinates.size());\n        for (int index = 0; index < int(x_coordinates.size());\
    \ index++) {\n            points.emplace_back(x_coordinates[index], y_coordinates[index]);\n\
    \        }\n        build(std::move(points));\n    }\n\n    int size() const {\n\
    \        return _matrix.size();\n    }\n\n    bool empty() const {\n        return\
    \ size() == 0;\n    }\n\n    int count(\n        const X& left,\n        const\
    \ X& right,\n        const Y& lower,\n        const Y& upper\n    ) const {\n\
    \        auto [l, r, d, u] = _coordinates.bounds(left, right, lower, upper);\n\
    \        return _matrix.range_freq(l, r, d, u);\n    }\n};\n\n}  // namespace\
    \ ds\n}  // namespace m1une\n\n\n#line 1 \"ds/segtree/dynamic_lazy_segtree.hpp\"\
    \n\n\n\n#line 11 \"ds/segtree/dynamic_lazy_segtree.hpp\"\n\n#line 1 \"acted_monoid/concept.hpp\"\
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
    };\n\n}  // namespace acted_monoid\n}  // namespace m1une\n\n\n#line 1 \"ds/segtree/dynamic_segtree_common.hpp\"\
    \n\n\n\n#line 14 \"ds/segtree/dynamic_segtree_common.hpp\"\n\nnamespace m1une\
    \ {\nnamespace ds {\nnamespace detail {\n\n// Keep integer node ids while growing\
    \ without copying the whole tree.\n// The first block grows on demand so even\
    \ tiny trees stay inexpensive.\ntemplate <class Node>\nclass DynamicNodeStorage\
    \ {\n    static constexpr std::size_t block_size =\n        std::max<std::size_t>(1,\
    \ std::bit_floor(128 * 1024 / sizeof(Node)));\n    std::vector<std::vector<Node>>\
    \ blocks;\n    std::size_t count = 0;\n\n   public:\n    std::size_t size() const\
    \ { return count; }\n\n    Node& operator[](std::size_t id) {\n        return\
    \ blocks[id / block_size][id % block_size];\n    }\n\n    const Node& operator[](std::size_t\
    \ id) const {\n        return blocks[id / block_size][id % block_size];\n    }\n\
    \n    template <class... Args>\n    void emplace_back(Args&&... args) {\n    \
    \    std::size_t i = count / block_size;\n        if (i == blocks.size()) {\n\
    \            blocks.emplace_back();\n            if (i) blocks.back().reserve(block_size);\n\
    \        }\n        blocks[i].emplace_back(std::forward<Args>(args)...);\n   \
    \     ++count;\n    }\n\n    void reserve(std::size_t n) {\n        if (n <= count)\
    \ return;\n        std::size_t total = 1 + (n - 1) / block_size;\n        if (blocks.size()\
    \ < total) blocks.resize(total);\n        for (std::size_t i = count / block_size;\
    \ i < total; ++i) {\n            blocks[i].reserve(i == 0 && n < block_size ?\
    \ n : block_size);\n        }\n    }\n\n    // Keep the sentinel at index zero\
    \ and reuse allocated blocks.\n    void clear_nodes() {\n        for (std::size_t\
    \ i = (count - 1) / block_size; i > 0; --i) blocks[i].clear();\n        blocks[0].erase(blocks[0].begin()\
    \ + 1, blocks[0].end());\n        count = 1;\n    }\n};\n\ntemplate <std::integral\
    \ Index>\nusing dynamic_size_type = std::make_unsigned_t<Index>;\n\ntemplate <std::integral\
    \ Index>\nconstexpr dynamic_size_type<Index> dynamic_distance(Index left, Index\
    \ right) {\n    return static_cast<dynamic_size_type<Index>>(right) - static_cast<dynamic_size_type<Index>>(left);\n\
    }\n\ntemplate <class Monoid, class Size>\ntypename Monoid::value_type monoid_repeat(typename\
    \ Monoid::value_type value, Size count) {\n    typename Monoid::value_type result\
    \ = Monoid::id();\n    while (count != 0) {\n        if (count & 1) result = Monoid::op(result,\
    \ value);\n        count >>= 1;\n        if (count != 0) value = Monoid::op(value,\
    \ value);\n    }\n    return result;\n}\n\ntemplate <class ActedMonoid>\ntypename\
    \ ActedMonoid::value_type dynamic_mapping(\n    const typename ActedMonoid::operator_type&\
    \ f,\n    const typename ActedMonoid::value_type& value\n) {\n    using F = typename\
    \ ActedMonoid::operator_type;\n    using T = typename ActedMonoid::value_type;\n\
    \    if constexpr (requires(F g, T x, long long ord) { ActedMonoid::mapping(g,\
    \ x, ord); }) {\n        return ActedMonoid::mapping(f, value, 0);\n    } else\
    \ {\n        return ActedMonoid::mapping(f, value);\n    }\n}\n\ntemplate <class\
    \ ActedMonoid, class Size>\ntypename ActedMonoid::operator_type dynamic_shift(\n\
    \    const typename ActedMonoid::operator_type& f,\n    Size offset\n) {\n   \
    \ using F = typename ActedMonoid::operator_type;\n    if constexpr (requires(F\
    \ g, long long ord) { ActedMonoid::op_shift(g, ord); }) {\n        assert(offset\
    \ <= static_cast<Size>(std::numeric_limits<long long>::max()));\n        return\
    \ ActedMonoid::op_shift(f, static_cast<long long>(offset));\n    } else {\n  \
    \      return f;\n    }\n}\n\ntemplate <class Monoid, std::integral Index>\nclass\
    \ UniformMonoidDomain {\n   public:\n    using T = typename Monoid::value_type;\n\
    \    using size_type = dynamic_size_type<Index>;\n\n   private:\n    struct Level\
    \ {\n        size_type small_length;\n        T small_value;\n        T large_value;\n\
    \    };\n\n    Index _left;\n    Index _right;\n    T _initial_value;\n    std::vector<Level>\
    \ _levels;\n\n   public:\n    UniformMonoidDomain(Index left, Index right, T initial_value)\n\
    \        : _left(left), _right(right), _initial_value(std::move(initial_value))\
    \ {\n        assert(left <= right);\n        size_type n = size();\n        constexpr\
    \ int digits = std::numeric_limits<size_type>::digits;\n        _levels.reserve(digits\
    \ + 1);\n        for (int depth = 0; depth <= digits; depth++) {\n           \
    \ size_type small = depth == digits ? 0 : n >> depth;\n            size_type large\
    \ = small;\n            if (depth != 0) {\n                bool has_remainder;\n\
    \                if (depth == digits) {\n                    has_remainder = n\
    \ != 0;\n                } else {\n                    size_type mask = (size_type(1)\
    \ << depth) - 1;\n                    has_remainder = (n & mask) != 0;\n     \
    \           }\n                if (has_remainder) large++;\n            }\n  \
    \          _levels.push_back(Level{\n                small,\n                monoid_repeat<Monoid>(_initial_value,\
    \ small),\n                monoid_repeat<Monoid>(_initial_value, large),\n   \
    \         });\n        }\n    }\n\n    Index left_bound() const {\n        return\
    \ _left;\n    }\n\n    Index right_bound() const {\n        return _right;\n \
    \   }\n\n    size_type size() const {\n        return dynamic_distance(_left,\
    \ _right);\n    }\n\n    bool empty() const {\n        return _left == _right;\n\
    \    }\n\n    const T& initial_value() const {\n        return _initial_value;\n\
    \    }\n\n    const T& default_product(int depth, Index left, Index right) const\
    \ {\n        assert(0 <= depth && depth < int(_levels.size()));\n        const\
    \ Level& level = _levels[depth];\n        size_type length = dynamic_distance(left,\
    \ right);\n        if (length == level.small_length) return level.small_value;\n\
    \        assert(length == level.small_length + 1);\n        return level.large_value;\n\
    \    }\n};\n\n}  // namespace detail\n}  // namespace ds\n}  // namespace m1une\n\
    \n\n#line 14 \"ds/segtree/dynamic_lazy_segtree.hpp\"\n\nnamespace m1une {\nnamespace\
    \ ds {\n\n// A sparse lazy segment tree over an integral half-open interval.\n\
    template <m1une::acted_monoid::IsActedMonoid ActedMonoid, std::integral Index\
    \ = long long>\nrequires(!std::same_as<std::remove_cv_t<Index>, bool>)\nstruct\
    \ DynamicLazySegtree {\n    using T = typename ActedMonoid::value_type;\n    using\
    \ F = typename ActedMonoid::operator_type;\n    using index_type = Index;\n  \
    \  using size_type = detail::dynamic_size_type<Index>;\n\n   private:\n    struct\
    \ Node {\n        T val;\n        F lazy;\n        // A node id is a nonnegative\
    \ int, leaving one bit for the flag.\n        unsigned left : std::numeric_limits<int>::digits;\n\
    \        unsigned has_lazy : 1;\n        int right;\n\n        explicit Node(T\
    \ value)\n            : val(std::move(value)),\n              lazy(ActedMonoid::op_id()),\n\
    \              left(0),\n              has_lazy(false),\n              right(0)\
    \ {}\n    };\n\n    detail::UniformMonoidDomain<ActedMonoid, Index> _domain;\n\
    \    int _root;\n    detail::DynamicNodeStorage<Node> _nodes;\n\n    int new_node(Index\
    \ left, Index right, int depth) {\n        assert(_nodes.size() < std::size_t(std::numeric_limits<int>::max()));\n\
    \        _nodes.emplace_back(_domain.default_product(depth, left, right));\n \
    \       return int(_nodes.size()) - 1;\n    }\n\n    const T& value(int t, Index\
    \ left, Index right, int depth) const {\n        if (t) return _nodes[t].val;\n\
    \        return _domain.default_product(depth, left, right);\n    }\n\n    void\
    \ all_apply(int& t, Index left, Index right, int depth, const F& f) {\n      \
    \  if (!t) t = new_node(left, right, depth);\n        Node& node = _nodes[t];\n\
    \        node.val = detail::dynamic_mapping<ActedMonoid>(f, node.val);\n     \
    \   if (std::midpoint(left, right) != left) {\n            node.lazy = ActedMonoid::op_comp(f,\
    \ node.lazy);\n            node.has_lazy = true;\n        }\n    }\n\n    void\
    \ push(int t, Index left, Index right, int depth) {\n        if (!_nodes[t].has_lazy)\
    \ return;\n        Index middle = std::midpoint(left, right);\n        if (middle\
    \ == left) return;\n\n        F lazy = _nodes[t].lazy;\n        int left_child\
    \ = _nodes[t].left;\n        int right_child = _nodes[t].right;\n        all_apply(left_child,\
    \ left, middle, depth + 1, lazy);\n        all_apply(\n            right_child,\n\
    \            middle,\n            right,\n            depth + 1,\n           \
    \ detail::dynamic_shift<ActedMonoid>(lazy, detail::dynamic_distance(left, middle))\n\
    \        );\n\n        Node& node = _nodes[t];\n        node.left = left_child;\n\
    \        node.right = right_child;\n        node.lazy = ActedMonoid::op_id();\n\
    \        node.has_lazy = false;\n    }\n\n    void update(int t, Index left, Index\
    \ right, int depth) {\n        Index middle = std::midpoint(left, right);\n  \
    \      _nodes[t].val = ActedMonoid::op(\n            value(_nodes[t].left, left,\
    \ middle, depth + 1),\n            value(_nodes[t].right, middle, right, depth\
    \ + 1)\n        );\n    }\n\n    int set_node(int t, Index left, Index right,\
    \ int depth, Index p, T x) {\n        if (!t) t = new_node(left, right, depth);\n\
    \        Index middle = std::midpoint(left, right);\n        if (middle == left)\
    \ {\n            Node& node = _nodes[t];\n            node.val = std::move(x);\n\
    \            node.lazy = ActedMonoid::op_id();\n            node.has_lazy = false;\n\
    \            return t;\n        }\n\n        push(t, left, right, depth);\n  \
    \      if (p < middle) {\n            int child = set_node(_nodes[t].left, left,\
    \ middle, depth + 1, p, std::move(x));\n            _nodes[t].left = child;\n\
    \        } else {\n            int child = set_node(_nodes[t].right, middle, right,\
    \ depth + 1, p, std::move(x));\n            _nodes[t].right = child;\n       \
    \ }\n        update(t, left, right, depth);\n        return t;\n    }\n\n    int\
    \ apply_node(\n        int t,\n        Index left,\n        Index right,\n   \
    \     int depth,\n        Index query_left,\n        Index query_right,\n    \
    \    const F& f\n    ) {\n        if (query_right <= left || right <= query_left)\
    \ return t;\n        if (query_left <= left && right <= query_right) {\n     \
    \       all_apply(\n                t,\n                left,\n              \
    \  right,\n                depth,\n                detail::dynamic_shift<ActedMonoid>(f,\
    \ detail::dynamic_distance(query_left, left))\n            );\n            return\
    \ t;\n        }\n\n        if (!t) t = new_node(left, right, depth);\n       \
    \ push(t, left, right, depth);\n        Index middle = std::midpoint(left, right);\n\
    \        int left_child = apply_node(_nodes[t].left, left, middle, depth + 1,\
    \ query_left, query_right, f);\n        int right_child = apply_node(_nodes[t].right,\
    \ middle, right, depth + 1, query_left, query_right, f);\n        _nodes[t].left\
    \ = left_child;\n        _nodes[t].right = right_child;\n        update(t, left,\
    \ right, depth);\n        return t;\n    }\n\n    F compose_for_child(const F&\
    \ inherited, int t, size_type offset) const {\n        F shifted = detail::dynamic_shift<ActedMonoid>(inherited,\
    \ offset);\n        if (!t || !_nodes[t].has_lazy) return shifted;\n        return\
    \ ActedMonoid::op_comp(\n            shifted,\n            detail::dynamic_shift<ActedMonoid>(_nodes[t].lazy,\
    \ offset)\n        );\n    }\n\n    T prod_node(\n        int t,\n        Index\
    \ left,\n        Index right,\n        int depth,\n        Index query_left,\n\
    \        Index query_right,\n        const F& inherited\n    ) const {\n     \
    \   if (query_right <= left || right <= query_left) return ActedMonoid::id();\n\
    \        if (query_left <= left && right <= query_right) {\n            return\
    \ detail::dynamic_mapping<ActedMonoid>(\n                inherited,\n        \
    \        value(t, left, right, depth)\n            );\n        }\n        Index\
    \ middle = std::midpoint(left, right);\n        return ActedMonoid::op(\n    \
    \        prod_node(\n                t ? _nodes[t].left : 0,\n               \
    \ left,\n                middle,\n                depth + 1,\n               \
    \ query_left,\n                query_right,\n                compose_for_child(inherited,\
    \ t, 0)\n            ),\n            prod_node(\n                t ? _nodes[t].right\
    \ : 0,\n                middle,\n                right,\n                depth\
    \ + 1,\n                query_left,\n                query_right,\n          \
    \      compose_for_child(inherited, t, detail::dynamic_distance(left, middle))\n\
    \            )\n        );\n    }\n\n    template <class G>\n    Index max_right_node(\n\
    \        int t,\n        Index left,\n        Index right,\n        int depth,\n\
    \        Index query_left,\n        T& product,\n        const F& inherited,\n\
    \        G& predicate\n    ) const {\n        if (right <= query_left) return\
    \ right;\n        if (query_left <= left) {\n            T next = ActedMonoid::op(\n\
    \                product,\n                detail::dynamic_mapping<ActedMonoid>(\n\
    \                    inherited,\n                    value(t, left, right, depth)\n\
    \                )\n            );\n            if (predicate(next)) {\n     \
    \           product = std::move(next);\n                return right;\n      \
    \      }\n            Index middle = std::midpoint(left, right);\n           \
    \ if (middle == left) return left;\n        }\n        Index middle = std::midpoint(left,\
    \ right);\n        Index result = max_right_node(\n            t ? _nodes[t].left\
    \ : 0,\n            left,\n            middle,\n            depth + 1,\n     \
    \       query_left,\n            product,\n            compose_for_child(inherited,\
    \ t, 0),\n            predicate\n        );\n        if (result < middle) return\
    \ result;\n        return max_right_node(\n            t ? _nodes[t].right : 0,\n\
    \            middle,\n            right,\n            depth + 1,\n           \
    \ query_left,\n            product,\n            compose_for_child(inherited,\
    \ t, detail::dynamic_distance(left, middle)),\n            predicate\n       \
    \ );\n    }\n\n    template <class G>\n    Index min_left_node(\n        int t,\n\
    \        Index left,\n        Index right,\n        int depth,\n        Index\
    \ query_right,\n        T& product,\n        const F& inherited,\n        G& predicate\n\
    \    ) const {\n        if (query_right <= left) return left;\n        if (right\
    \ <= query_right) {\n            T next = ActedMonoid::op(\n                detail::dynamic_mapping<ActedMonoid>(\n\
    \                    inherited,\n                    value(t, left, right, depth)\n\
    \                ),\n                product\n            );\n            if (predicate(next))\
    \ {\n                product = std::move(next);\n                return left;\n\
    \            }\n            Index middle = std::midpoint(left, right);\n     \
    \       if (middle == left) return right;\n        }\n        Index middle = std::midpoint(left,\
    \ right);\n        Index result = min_left_node(\n            t ? _nodes[t].right\
    \ : 0,\n            middle,\n            right,\n            depth + 1,\n    \
    \        query_right,\n            product,\n            compose_for_child(inherited,\
    \ t, detail::dynamic_distance(left, middle)),\n            predicate\n       \
    \ );\n        if (middle < result) return result;\n        return min_left_node(\n\
    \            t ? _nodes[t].left : 0,\n            left,\n            middle,\n\
    \            depth + 1,\n            query_right,\n            product,\n    \
    \        compose_for_child(inherited, t, 0),\n            predicate\n        );\n\
    \    }\n\n   public:\n    DynamicLazySegtree()\n        : DynamicLazySegtree(Index(0),\
    \ Index(0), ActedMonoid::id()) {}\n\n    explicit DynamicLazySegtree(Index n)\n\
    \        : DynamicLazySegtree(Index(0), n, ActedMonoid::id()) {\n        if constexpr\
    \ (std::signed_integral<Index>) assert(Index(0) <= n);\n    }\n\n    DynamicLazySegtree(Index\
    \ left, Index right)\n        : DynamicLazySegtree(left, right, ActedMonoid::id())\
    \ {}\n\n    DynamicLazySegtree(Index left, Index right, T initial_value)\n   \
    \     : _domain(left, right, std::move(initial_value)), _root(0) {\n        _nodes.emplace_back(ActedMonoid::id());\n\
    \    }\n\n    size_type size() const {\n        return _domain.size();\n    }\n\
    \n    bool empty() const {\n        return _domain.empty();\n    }\n\n    Index\
    \ left_bound() const {\n        return _domain.left_bound();\n    }\n\n    Index\
    \ right_bound() const {\n        return _domain.right_bound();\n    }\n\n    const\
    \ T& initial_value() const {\n        return _domain.initial_value();\n    }\n\
    \n    void reserve(std::size_t node_capacity) {\n        assert(node_capacity\
    \ < std::numeric_limits<std::size_t>::max());\n        _nodes.reserve(node_capacity\
    \ + 1);\n    }\n\n    std::size_t node_count() const {\n        return _nodes.size()\
    \ - 1;\n    }\n\n    void clear() {\n        _root = 0;\n        _nodes.clear_nodes();\n\
    \    }\n\n    void set(Index p, T x) {\n        assert(left_bound() <= p && p\
    \ < right_bound());\n        _root = set_node(_root, left_bound(), right_bound(),\
    \ 0, p, std::move(x));\n    }\n\n    T get(Index p) const {\n        assert(left_bound()\
    \ <= p && p < right_bound());\n        return prod(p, p + 1);\n    }\n\n    T\
    \ operator[](Index p) const {\n        return get(p);\n    }\n\n    T prod(Index\
    \ left, Index right) const {\n        assert(left_bound() <= left && left <= right\
    \ && right <= right_bound());\n        if (left == right) return ActedMonoid::id();\n\
    \        return prod_node(\n            _root,\n            left_bound(),\n  \
    \          right_bound(),\n            0,\n            left,\n            right,\n\
    \            ActedMonoid::op_id()\n        );\n    }\n\n    T all_prod() const\
    \ {\n        return value(_root, left_bound(), right_bound(), 0);\n    }\n\n \
    \   void apply(Index p, const F& f) {\n        assert(left_bound() <= p && p <\
    \ right_bound());\n        apply(p, p + 1, f);\n    }\n\n    void apply(Index\
    \ left, Index right, const F& f) {\n        assert(left_bound() <= left && left\
    \ <= right && right <= right_bound());\n        if (left == right) return;\n \
    \       _root = apply_node(\n            _root,\n            left_bound(),\n \
    \           right_bound(),\n            0,\n            left,\n            right,\n\
    \            f\n        );\n    }\n\n    template <class G>\n    Index max_right(Index\
    \ left, G predicate) const {\n        assert(left_bound() <= left && left <= right_bound());\n\
    \        assert(predicate(ActedMonoid::id()));\n        if (left == right_bound())\
    \ return right_bound();\n        T product = ActedMonoid::id();\n        return\
    \ max_right_node(\n            _root,\n            left_bound(),\n           \
    \ right_bound(),\n            0,\n            left,\n            product,\n  \
    \          ActedMonoid::op_id(),\n            predicate\n        );\n    }\n\n\
    \    template <class G>\n    Index min_left(Index right, G predicate) const {\n\
    \        assert(left_bound() <= right && right <= right_bound());\n        assert(predicate(ActedMonoid::id()));\n\
    \        if (right == left_bound()) return left_bound();\n        T product =\
    \ ActedMonoid::id();\n        return min_left_node(\n            _root,\n    \
    \        left_bound(),\n            right_bound(),\n            0,\n         \
    \   right,\n            product,\n            ActedMonoid::op_id(),\n        \
    \    predicate\n        );\n    }\n};\n\n}  // namespace ds\n}  // namespace m1une\n\
    \n\n#line 1 \"ds/segtree/lazy_segtree.hpp\"\n\n\n\n#line 10 \"ds/segtree/lazy_segtree.hpp\"\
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
    \ namespace ds\n}  // namespace m1une\n\n\n#line 1 \"ds/segtree/persistent_frequency_segtree.hpp\"\
    \n\n\n\n#line 7 \"ds/segtree/persistent_frequency_segtree.hpp\"\n\n#line 1 \"\
    ds/detail/persistent_point_index.hpp\"\n\n\n\n#line 6 \"ds/detail/persistent_point_index.hpp\"\
    \n\n#line 8 \"ds/detail/persistent_point_index.hpp\"\n\nnamespace m1une::ds::detail\
    \ {\n\n// Append-only path copying. Node 0 represents an untouched interval of\
    \ zeros.\nclass PersistentPointIndex {\n    struct Node {\n        int left =\
    \ 0, right = 0, value = 0;\n    };\n    DynamicNodeStorage<Node> nodes;\n\n  \
    \ public:\n    PersistentPointIndex() { nodes.emplace_back(); }\n\n    const Node&\
    \ operator[](int id) const { return nodes[id]; }\n\n    template <class Update,\
    \ class Merge>\n    int update(int root, int l, int r, int pos, Update leaf, Merge\
    \ merge) {\n        Node node = nodes[root];\n        if (r - l == 1) {\n    \
    \        node.value = leaf(node.value);\n        } else {\n            const int\
    \ mid = l + (r - l) / 2;\n            if (pos < mid) node.left = update(node.left,\
    \ l, mid, pos, leaf, merge);\n            else node.right = update(node.right,\
    \ mid, r, pos, leaf, merge);\n            node.value = merge(nodes[node.left].value,\
    \ nodes[node.right].value);\n        }\n        assert(nodes.size() < std::numeric_limits<int>::max());\n\
    \        nodes.emplace_back(node);\n        return int(nodes.size()) - 1;\n  \
    \  }\n};\n\n}  // namespace m1une::ds::detail\n\n\n#line 9 \"ds/segtree/persistent_frequency_segtree.hpp\"\
    \n\nnamespace m1une::ds {\n\n// Version zero is empty. Compare two prefix histograms\
    \ by descending both\n// roots together. For selection the difference must be\
    \ nonnegative at every key.\nclass PersistentFrequencySegtree {\n    int _sigma;\n\
    \    detail::PersistentPointIndex _tree;\n    std::vector<int> _roots = {0};\n\
    \n    int root(int version) const {\n        assert(0 <= version && version <\
    \ version_count());\n        return _roots[version];\n    }\n\n    int prefix(int\
    \ a, int b, int upper) const {\n        int l = 0, r = _sigma, result = 0;\n \
    \       while (l < upper && a != b) {\n            if (r <= upper) return result\
    \ + (_tree[b].value - _tree[a].value);\n            const int mid = l + (r - l)\
    \ / 2;\n            if (upper <= mid) {\n                a = _tree[a].left;\n\
    \                b = _tree[b].left;\n                r = mid;\n            } else\
    \ {\n                result += _tree[_tree[b].left].value - _tree[_tree[a].left].value;\n\
    \                a = _tree[a].right;\n                b = _tree[b].right;\n  \
    \              l = mid;\n            }\n        }\n        return result;\n  \
    \  }\n\n   public:\n    explicit PersistentFrequencySegtree(int sigma) : _sigma(sigma)\
    \ {\n        assert(sigma >= 0);\n    }\n\n    PersistentFrequencySegtree(int\
    \ sigma, const std::vector<int>& values)\n        : PersistentFrequencySegtree(sigma)\
    \ {\n        _roots.reserve(values.size() + 1);\n        for (int x : values)\
    \ add(version_count() - 1, x);\n    }\n\n    int version_count() const { return\
    \ int(_roots.size()); }\n    int size(int version) const { return _tree[root(version)].value;\
    \ }\n\n    int add(int version, int x, int count = 1) {\n        assert(0 <= x\
    \ && x < _sigma);\n        assert(0 < count && count <= std::numeric_limits<int>::max()\
    \ - size(version));\n        assert(version_count() < std::numeric_limits<int>::max());\n\
    \        int id = _tree.update(root(version), 0, _sigma, x,\n                \
    \              [count](int old) { return old + count; },\n                   \
    \           [](int a, int b) { return a + b; });\n        _roots.push_back(id);\n\
    \        return version_count() - 1;\n    }\n\n    int range_freq(int before,\
    \ int after, int lower, int upper) const {\n        assert(0 <= lower && lower\
    \ <= upper && upper <= _sigma);\n        const int a = root(before), b = root(after);\n\
    \        return prefix(a, b, upper) - prefix(a, b, lower);\n    }\n\n    int kth_smallest(int\
    \ before, int after, int k) const {\n        int a = root(before), b = root(after);\n\
    \        assert(0 <= k && k < _tree[b].value - _tree[a].value);\n        int l\
    \ = 0, r = _sigma;\n        while (r - l > 1) {\n            const int mid = l\
    \ + (r - l) / 2;\n            int left_a = _tree[a].left, left_b = _tree[b].left;\n\
    \            const int count = _tree[left_b].value - _tree[left_a].value;\n  \
    \          if (k < count) {\n                a = left_a;\n                b =\
    \ left_b;\n                r = mid;\n            } else {\n                k -=\
    \ count;\n                a = _tree[a].right;\n                b = _tree[b].right;\n\
    \                l = mid;\n            }\n        }\n        return l;\n    }\n\
    };\n\n}  // namespace m1une::ds\n\n\n#line 1 \"ds/segtree/persistent_segtree.hpp\"\
    \n\n\n\n#line 6 \"ds/segtree/persistent_segtree.hpp\"\n#include <memory>\n#line\
    \ 9 \"ds/segtree/persistent_segtree.hpp\"\n\n#line 1 \"ds/segtree/persistent_node_pool.hpp\"\
    \n\n\n\n#line 9 \"ds/segtree/persistent_node_pool.hpp\"\n\nnamespace m1une {\n\
    namespace ds {\nnamespace detail {\n\n// Node must have integer `left`, `right`,\
    \ and `references` members.\ntemplate <class Node, class Storage = std::vector<Node>>\n\
    struct PersistentNodePool {\n    Storage nodes;\n    int first_free = 0;\n   \
    \ std::size_t live_nodes = 0;\n\n   private:\n    void release_zero(int node)\
    \ {\n        int left = nodes[node].left;\n        int right = nodes[node].right;\n\
    \        nodes[node] = Node();\n        nodes[node].left = first_free;\n     \
    \   first_free = node;\n        --live_nodes;\n        if (left && --nodes[left].references\
    \ == 0) release_zero(left);\n        if (right && --nodes[right].references ==\
    \ 0) release_zero(right);\n    }\n\n   public:\n    PersistentNodePool() { nodes.emplace_back();\
    \ }\n\n    void reserve(std::size_t capacity) { nodes.reserve(capacity + 1); }\n\
    \n    Node& operator[](int node) { return nodes[node]; }\n\n    const Node& operator[](int\
    \ node) const { return nodes[node]; }\n\n    void retain(int node) {\n       \
    \ if (node) ++nodes[node].references;\n    }\n\n    void release(int node) {\n\
    \        if (!node) return;\n        assert(nodes[node].references > 0);\n   \
    \     if (--nodes[node].references == 0) release_zero(node);\n    }\n\n    template\
    \ <class... Args>\n    int emplace(Args&&... args) {\n        int result;\n  \
    \      if (!first_free) {\n            assert(nodes.size() < std::size_t(std::numeric_limits<int>::max()));\n\
    \            nodes.emplace_back(std::forward<Args>(args)...);\n            result\
    \ = int(nodes.size()) - 1;\n        } else {\n            result = first_free;\n\
    \            first_free = nodes[result].left;\n            nodes[result] = Node(std::forward<Args>(args)...);\n\
    \        }\n        Node& node = nodes[result];\n        node.references = 0;\n\
    \        retain(node.left);\n        retain(node.right);\n        ++live_nodes;\n\
    \        return result;\n    }\n\n    int clone(int node) {\n        assert(node);\n\
    \        Node copy = nodes[node];\n        return emplace(std::move(copy));\n\
    \    }\n\n    bool unique(int node) const {\n        return !node || nodes[node].references\
    \ == 1;\n    }\n\n    // Returns node itself when it has one owner, otherwise\
    \ an unowned clone.\n    // The caller must attach a returned clone with replace()\
    \ before it can be\n    // released or exposed as a root.\n    int clone_if_shared(int\
    \ node) {\n        if (unique(node)) return node;\n        return clone(node);\n\
    \    }\n\n    void replace(int& edge, int node) {\n        if (edge == node) return;\n\
    \        retain(node);\n        int old = edge;\n        edge = node;\n      \
    \  release(old);\n    }\n\n    std::size_t size() const { return live_nodes; }\n\
    };\n\n}  // namespace detail\n}  // namespace ds\n}  // namespace m1une\n\n\n\
    #line 12 \"ds/segtree/persistent_segtree.hpp\"\n\nnamespace m1une {\nnamespace\
    \ ds {\n\ntemplate <m1une::monoid::IsMonoid Monoid>\nstruct PersistentSegtree\
    \ {\n    using T = typename Monoid::value_type;\n\n   private:\n    struct Node\
    \ {\n        T val;\n        int left, right;\n        int references;\n\n   \
    \     Node() : val(Monoid::id()), left(0), right(0), references(0) {}\n      \
    \  explicit Node(T value) : val(std::move(value)), left(0), right(0), references(0)\
    \ {}\n        Node(T value, int left_child, int right_child)\n            : val(std::move(value)),\
    \ left(left_child), right(right_child), references(0) {}\n    };\n\n    using\
    \ Pool = detail::PersistentNodePool<Node>;\n\n    int _n;\n    int _root;\n  \
    \  std::shared_ptr<Pool> _pool;\n\n    explicit PersistentSegtree(int n, int root,\
    \ std::shared_ptr<Pool> pool)\n        : _n(n), _root(root), _pool(std::move(pool))\
    \ {\n        _pool->retain(_root);\n    }\n\n    int new_node(const Node& node)\
    \ const { return _pool->emplace(node); }\n\n    int new_node(Node&& node) const\
    \ { return _pool->emplace(std::move(node)); }\n\n    template <typename U>\n \
    \   static T make_value(const U& value, int index) {\n        if constexpr (requires(U\
    \ x) { Monoid::make(x); }) {\n            return Monoid::make(value);\n      \
    \  } else if constexpr (requires(U x, int i) { Monoid::make(x, i); }) {\n    \
    \        return Monoid::make(value, index);\n        } else {\n            return\
    \ static_cast<T>(value);\n        }\n    }\n\n    int build(int l, int r, const\
    \ std::vector<T>& v) const {\n        if (l == r) return 0;\n        if (r - l\
    \ == 1) return new_node(Node(v[l]));\n        int m = (l + r) >> 1;\n        int\
    \ left = build(l, m, v);\n        int right = build(m, r, v);\n        return\
    \ new_node(Node(Monoid::op(_pool->nodes[left].val, _pool->nodes[right].val), left,\
    \ right));\n    }\n\n    int build(int l, int r, std::vector<T>& v) const {\n\
    \        if (l == r) return 0;\n        if (r - l == 1) return new_node(Node(std::move(v[l])));\n\
    \        int m = (l + r) >> 1;\n        int left = build(l, m, v);\n        int\
    \ right = build(m, r, v);\n        return new_node(Node(Monoid::op(_pool->nodes[left].val,\
    \ _pool->nodes[right].val), left, right));\n    }\n\n    template <typename U>\n\
    \    int build_from_values(int l, int r, const std::vector<U>& v) const {\n  \
    \      if (l == r) return 0;\n        if (r - l == 1) return new_node(Node(make_value(v[l],\
    \ l)));\n        int m = (l + r) >> 1;\n        int left = build_from_values(l,\
    \ m, v);\n        int right = build_from_values(m, r, v);\n        return new_node(Node(Monoid::op(_pool->nodes[left].val,\
    \ _pool->nodes[right].val), left, right));\n    }\n\n    int set_node(int t, int\
    \ l, int r, int p, T value, bool copy_on_write = false) const {\n        if (copy_on_write)\
    \ t = _pool->clone_if_shared(t);\n        if (r - l == 1) {\n            if (copy_on_write)\
    \ {\n                _pool->nodes[t].val = std::move(value);\n               \
    \ return t;\n            }\n            return new_node(Node(std::move(value)));\n\
    \        }\n        int m = (l + r) >> 1;\n        int left = _pool->nodes[t].left;\n\
    \        int right = _pool->nodes[t].right;\n        if (p < m) {\n          \
    \  left = set_node(left, l, m, p, std::move(value), copy_on_write);\n        }\
    \ else {\n            right = set_node(right, m, r, p, std::move(value), copy_on_write);\n\
    \        }\n        T product = Monoid::op(_pool->nodes[left].val, _pool->nodes[right].val);\n\
    \        if (copy_on_write) {\n            _pool->replace(_pool->nodes[t].left,\
    \ left);\n            _pool->replace(_pool->nodes[t].right, right);\n        \
    \    _pool->nodes[t].val = std::move(product);\n            return t;\n      \
    \  }\n        return new_node(Node(std::move(product), left, right));\n    }\n\
    \n    T prod_node(int t, int l, int r, int ql, int qr) const {\n        if (!t\
    \ || qr <= l || r <= ql) return Monoid::id();\n        if (ql <= l && r <= qr)\
    \ return _pool->nodes[t].val;\n        int m = (l + r) >> 1;\n        return Monoid::op(prod_node(_pool->nodes[t].left,\
    \ l, m, ql, qr),\n                          prod_node(_pool->nodes[t].right, m,\
    \ r, ql, qr));\n    }\n\n    void collect_node(int t, int l, int r, int ql, int\
    \ qr, std::vector<T>& res) const {\n        if (!t || qr <= l || r <= ql) return;\n\
    \        if (r - l == 1) {\n            res.push_back(_pool->nodes[t].val);\n\
    \            return;\n        }\n        int m = (l + r) >> 1;\n        collect_node(_pool->nodes[t].left,\
    \ l, m, ql, qr, res);\n        collect_node(_pool->nodes[t].right, m, r, ql, qr,\
    \ res);\n    }\n\n    template <class F>\n    int max_right_node(int t, int l,\
    \ int r, int ql, T& sm, F& f) const {\n        if (r <= ql) return r;\n      \
    \  if (ql <= l) {\n            T nxt = Monoid::op(sm, _pool->nodes[t].val);\n\
    \            if (f(nxt)) {\n                sm = std::move(nxt);\n           \
    \     return r;\n            }\n            if (r - l == 1) return l;\n      \
    \  }\n        int m = (l + r) >> 1;\n        int res = max_right_node(_pool->nodes[t].left,\
    \ l, m, ql, sm, f);\n        if (res < m) return res;\n        return max_right_node(_pool->nodes[t].right,\
    \ m, r, ql, sm, f);\n    }\n\n    template <class F>\n    int min_left_node(int\
    \ t, int l, int r, int qr, T& sm, F& f) const {\n        if (qr <= l) return l;\n\
    \        if (r <= qr) {\n            T nxt = Monoid::op(_pool->nodes[t].val, sm);\n\
    \            if (f(nxt)) {\n                sm = std::move(nxt);\n           \
    \     return l;\n            }\n            if (r - l == 1) return r;\n      \
    \  }\n        int m = (l + r) >> 1;\n        int res = min_left_node(_pool->nodes[t].right,\
    \ m, r, qr, sm, f);\n        if (m < res) return res;\n        return min_left_node(_pool->nodes[t].left,\
    \ l, m, qr, sm, f);\n    }\n\n   public:\n    PersistentSegtree() : PersistentSegtree(0)\
    \ {}\n\n    explicit PersistentSegtree(int n) : _n(n), _root(0), _pool(std::make_shared<Pool>())\
    \ {\n        assert(0 <= n);\n        if (_n > 0) _root = build(0, _n, std::vector<T>(_n,\
    \ Monoid::id()));\n        _pool->retain(_root);\n    }\n\n    explicit PersistentSegtree(const\
    \ std::vector<T>& v) : _n(int(v.size())), _root(0), _pool(std::make_shared<Pool>())\
    \ {\n        _pool->reserve(v.size() * 2);\n        if (_n > 0) _root = build(0,\
    \ _n, v);\n        _pool->retain(_root);\n    }\n\n    explicit PersistentSegtree(std::vector<T>&&\
    \ v) : _n(int(v.size())), _root(0), _pool(std::make_shared<Pool>()) {\n      \
    \  _pool->reserve(v.size() * 2);\n        if (_n > 0) _root = build(0, _n, v);\n\
    \        _pool->retain(_root);\n    }\n\n    template <typename U>\n        requires(!std::same_as<U,\
    \ T>) &&\n                (requires(U x) { Monoid::make(x); } || requires(U x,\
    \ int i) { Monoid::make(x, i); } ||\n                 std::convertible_to<U, T>)\n\
    \    explicit PersistentSegtree(const std::vector<U>& v)\n        : _n(int(v.size())),\
    \ _root(0), _pool(std::make_shared<Pool>()) {\n        _pool->reserve(v.size()\
    \ * 2);\n        if (_n > 0) _root = build_from_values(0, _n, v);\n        _pool->retain(_root);\n\
    \    }\n\n    PersistentSegtree(const PersistentSegtree& other) : _n(other._n),\
    \ _root(other._root), _pool(other._pool) {\n        if (_pool) _pool->retain(_root);\n\
    \    }\n\n    PersistentSegtree(PersistentSegtree&& other) noexcept\n        :\
    \ _n(other._n), _root(other._root), _pool(std::move(other._pool)) {\n        other._n\
    \ = 0;\n        other._root = 0;\n    }\n\n    PersistentSegtree& operator=(const\
    \ PersistentSegtree& other) {\n        if (this == &other) return *this;\n   \
    \     if (other._pool) other._pool->retain(other._root);\n        if (_pool) _pool->release(_root);\n\
    \        _n = other._n;\n        _root = other._root;\n        _pool = other._pool;\n\
    \        return *this;\n    }\n\n    PersistentSegtree& operator=(PersistentSegtree&&\
    \ other) noexcept {\n        if (this == &other) return *this;\n        if (_pool)\
    \ _pool->release(_root);\n        _n = other._n;\n        _root = other._root;\n\
    \        _pool = std::move(other._pool);\n        other._n = 0;\n        other._root\
    \ = 0;\n        return *this;\n    }\n\n    ~PersistentSegtree() {\n        if\
    \ (_pool) _pool->release(_root);\n    }\n\n    int size() const { return _n; }\n\
    \n    bool empty() const { return _n == 0; }\n\n    // Drops this version immediately.\
    \ Other versions and shared nodes stay valid.\n    void release() {\n        if\
    \ (_pool) _pool->release(_root);\n        _pool = std::make_shared<Pool>();\n\
    \        _root = 0;\n        _n = 0;\n    }\n\n    std::size_t node_count() const\
    \ { return _pool ? _pool->size() : 0; }\n\n    PersistentSegtree set(int p, T\
    \ x) const {\n        assert(0 <= p && p < _n);\n        return PersistentSegtree(_n,\
    \ set_node(_root, 0, _n, p, std::move(x)), _pool);\n    }\n\n    void set_inplace(int\
    \ p, T x) {\n        assert(0 <= p && p < _n);\n        int root = set_node(_root,\
    \ 0, _n, p, std::move(x), true);\n        _pool->replace(_root, root);\n    }\n\
    \n    T get(int p) const {\n        assert(0 <= p && p < _n);\n        int t =\
    \ _root;\n        int l = 0, r = _n;\n        while (r - l > 1) {\n          \
    \  int m = (l + r) >> 1;\n            if (p < m) {\n                t = _pool->nodes[t].left;\n\
    \                r = m;\n            } else {\n                t = _pool->nodes[t].right;\n\
    \                l = m;\n            }\n        }\n        return _pool->nodes[t].val;\n\
    \    }\n\n    T operator[](int p) const { return get(p); }\n\n    T prod(int l,\
    \ int r) const {\n        assert(0 <= l && l <= r && r <= _n);\n        if (l\
    \ == r) return Monoid::id();\n        return prod_node(_root, 0, _n, l, r);\n\
    \    }\n\n    T all_prod() const { return _root ? _pool->nodes[_root].val : Monoid::id();\
    \ }\n\n    std::vector<T> to_vector() const { return to_vector(0, _n); }\n\n \
    \   std::vector<T> to_vector(int l, int r) const {\n        assert(0 <= l && l\
    \ <= r && r <= _n);\n        std::vector<T> res;\n        res.reserve(r - l);\n\
    \        collect_node(_root, 0, _n, l, r, res);\n        return res;\n    }\n\n\
    \    template <class F>\n    int max_right(int l, F f) const {\n        assert(0\
    \ <= l && l <= _n);\n        assert(f(Monoid::id()));\n        if (l == _n) return\
    \ _n;\n        T sm = Monoid::id();\n        return max_right_node(_root, 0, _n,\
    \ l, sm, f);\n    }\n\n    template <class F>\n    int min_left(int r, F f) const\
    \ {\n        assert(0 <= r && r <= _n);\n        assert(f(Monoid::id()));\n  \
    \      if (r == 0) return 0;\n        T sm = Monoid::id();\n        return min_left_node(_root,\
    \ 0, _n, r, sm, f);\n    }\n};\n\n}  // namespace ds\n}  // namespace m1une\n\n\
    \n#line 1 \"ds/segtree/segtree.hpp\"\n\n\n\n#line 10 \"ds/segtree/segtree.hpp\"\
    \n\n#line 13 \"ds/segtree/segtree.hpp\"\n\nnamespace m1une {\nnamespace ds {\n\
    \n// A generic Segment Tree utilizing C++20 Concepts for type safety.\n// It requires\
    \ a Monoid struct that satisfies `m1une::monoid::IsMonoid`.\ntemplate <m1une::monoid::IsMonoid\
    \ Monoid>\nstruct Segtree {\n    using T = typename Monoid::value_type;\n\n  \
    \ private:\n    int _n, _size, _log;\n    std::vector<T> _d;\n\n    void update(int\
    \ k) {\n        _d[k] = Monoid::op(_d[2 * k], _d[2 * k + 1]);\n    }\n\n    //\
    \ Visit the maximal aligned blocks inside [l, r) from the chosen end.\n    //\
    \ Only the first failing block needs a descent.\n    template <bool Reverse, class\
    \ F>\n    int bounded_search(int l, int r, F f) const {\n        assert(0 <= l\
    \ && l <= r && r <= _n);\n        T product = Monoid::id();\n        assert(f(product));\n\
    \        auto accept = [&](int node) {\n            T next = Reverse ? Monoid::op(_d[node],\
    \ product) : Monoid::op(product, _d[node]);\n            if (!f(next)) return\
    \ false;\n            product = std::move(next);\n            return true;\n \
    \       };\n        l += _size;\n        r += _size;\n        while (l < r) {\n\
    \            const unsigned end = Reverse ? r : l;\n            const int height\
    \ = std::min(std::countr_zero(end), int(std::bit_width(unsigned(r - l))) - 1);\n\
    \            int node = int(end >> height) - int(Reverse);\n            if (!accept(node))\
    \ {\n                while (node < _size) {\n                    node = node *\
    \ 2 + int(Reverse);\n                    if (accept(node)) node += Reverse ? -1\
    \ : 1;\n                }\n                return node - _size + int(Reverse);\n\
    \            }\n            if constexpr (Reverse) r -= 1 << height;\n       \
    \     else l += 1 << height;\n        }\n        return l - _size;\n    }\n\n\
    \   public:\n    // Constructs an empty segment tree.\n    Segtree() : Segtree(0)\
    \ {}\n\n    // Constructs a segment tree of size `n`, initialized with the identity\
    \ element.\n    explicit Segtree(int n) : _n(n) {\n        assert(0 <= n);\n \
    \       _size = m1une::math::bit_ceil(unsigned(n));\n        _log = std::countr_zero(unsigned(_size));\n\
    \        _d.assign(2 * _size, Monoid::id());\n    }\n\n    // Constructs a segment\
    \ tree from an existing vector.\n    explicit Segtree(const std::vector<T>& v)\
    \ : Segtree(int(v.size())) {\n        for (int i = 0; i < _n; i++) _d[_size +\
    \ i] = v[i];\n        for (int i = _size - 1; i >= 1; i--) update(i);\n    }\n\
    \    explicit Segtree(std::vector<T>&& v) : Segtree(int(v.size())) {\n       \
    \ for (int i = 0; i < _n; i++) _d[_size + i] = std::move(v[i]);\n        for (int\
    \ i = _size - 1; i >= 1; i--) update(i);\n    }\n\n    // Constructs a segment\
    \ tree from a vector of a different type U.\n    // It automatically adapts to\
    \ the Monoid's initialization requirements:\n    // 1. Monoid::make(val) if it\
    \ exists.\n    // 2. Monoid::make(val, index) if the monoid requires global indices.\n\
    \    // 3. static_cast<T>(val) as a fallback for simple monoids.\n    template\
    \ <typename U>\n    requires (!std::same_as<U, T>) && (\n        requires(U x)\
    \ { Monoid::make(x); } ||\n        requires(U x, int i) { Monoid::make(x, i);\
    \ } ||\n        std::convertible_to<U, T>\n    )\n    explicit Segtree(const std::vector<U>&\
    \ v) : _n(int(v.size())) {\n        _size = m1une::math::bit_ceil((unsigned int)(_n));\n\
    \        _log = std::countr_zero(unsigned(_size));\n        _d.assign(2 * _size,\
    \ Monoid::id());\n        for (int i = 0; i < _n; i++) {\n            if constexpr\
    \ (requires(U x) { Monoid::make(x); }) {\n                _d[_size + i] = Monoid::make(v[i]);\n\
    \            } else if constexpr (requires(U x, int idx) { Monoid::make(x, idx);\
    \ }) {\n                _d[_size + i] = Monoid::make(v[i], i);\n            }\
    \ else {\n                _d[_size + i] = static_cast<T>(v[i]);\n            }\n\
    \        }\n        for (int i = _size - 1; i >= 1; i--) update(i);\n    }\n\n\
    \    // Returns the number of elements.\n    int size() const {\n        return\
    \ _n;\n    }\n\n    // Returns whether the tree is empty.\n    bool empty() const\
    \ {\n        return _n == 0;\n    }\n\n    // Sets the value of the element at\
    \ index `p` to `x`.\n    void set(int p, T x) {\n        assert(0 <= p && p <\
    \ _n);\n        p += _size;\n        _d[p] = x;\n        for (int i = 1; i <=\
    \ _log; i++) update(p >> i);\n    }\n\n    // Returns the value of the element\
    \ at index `p`.\n    T get(int p) const {\n        assert(0 <= p && p < _n);\n\
    \        return _d[p + _size];\n    }\n\n    // Returns the value of the element\
    \ at index `p`.\n    T operator[](int p) const {\n        return get(p);\n   \
    \ }\n\n    // Returns the product (result of the monoid operation) in the range\
    \ [l, r).\n    T prod(int l, int r) const {\n        assert(0 <= l && l <= r &&\
    \ r <= _n);\n        T sml = Monoid::id(), smr = Monoid::id();\n        l += _size;\n\
    \        r += _size;\n        while (l < r) {\n            if (l & 1) sml = Monoid::op(sml,\
    \ _d[l++]);\n            if (r & 1) smr = Monoid::op(_d[--r], smr);\n        \
    \    l >>= 1;\n            r >>= 1;\n        }\n        return Monoid::op(sml,\
    \ smr);\n    }\n\n    // Returns the product of the entire array.\n    T all_prod()\
    \ const {\n        return _d[1];\n    }\n\n    // Returns all elements as a vector.\n\
    \    std::vector<T> to_vector() const {\n        return to_vector(0, _n);\n  \
    \  }\n\n    // Returns the elements in the range [l, r) as a vector.\n    std::vector<T>\
    \ to_vector(int l, int r) const {\n        assert(0 <= l && l <= r && r <= _n);\n\
    \        std::vector<T> res;\n        res.reserve(r - l);\n        for (int i\
    \ = l; i < r; i++) res.push_back(_d[_size + i]);\n        return res;\n    }\n\
    \n    // These overloads never call f on a product outside [l, r).\n    template\
    \ <class F>\n    int max_right(int l, int r, F f) const {\n        return bounded_search<false>(l,\
    \ r, std::move(f));\n    }\n\n    template <class F>\n    int min_left(int l,\
    \ int r, F f) const {\n        return bounded_search<true>(l, r, std::move(f));\n\
    \    }\n\n    // Finds the largest `r` such that `f(prod(l, r))` is true.\n  \
    \  // Uses a custom functor or lambda `f`.\n    template <class F>\n    int max_right(int\
    \ l, F f) const {\n        assert(0 <= l && l <= _n);\n        assert(f(Monoid::id()));\n\
    \        if (l == _n) return _n;\n        l += _size;\n        T sm = Monoid::id();\n\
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
    \ ds\n}  // namespace m1une\n\n\n#line 1 \"monoid/add.hpp\"\n\n\n\nnamespace m1une\
    \ {\nnamespace monoid {\n\n// Monoid for addition (Range Sum).\ntemplate <typename\
    \ T>\nstruct Add {\n    using value_type = T;\n    static constexpr bool commutative\
    \ = true;\n\n    // Returns the identity element for addition, which is 0.\n \
    \   static constexpr T id() {\n        return T(0);\n    }\n\n    // Returns the\
    \ sum of a and b.\n    static constexpr T op(const T& a, const T& b) {\n     \
    \   return a + b;\n    }\n\n    static constexpr T inv(const T& x) {\n       \
    \ return -x;\n    }\n};\n\n}  // namespace monoid\n}  // namespace m1une\n\n\n\
    #line 1 \"monoid/min.hpp\"\n\n\n\n#line 6 \"monoid/min.hpp\"\n\nnamespace m1une\
    \ {\nnamespace monoid {\n\n// Monoid for minimum (Range Minimum).\n// The identity\
    \ element defaults to the maximum possible value of type T, but can be overridden.\n\
    template <typename T, T Id = std::numeric_limits<T>::max()>\nstruct Min {\n  \
    \  using value_type = T;\n    static constexpr bool commutative = true;\n\n  \
    \  // Returns the identity element for minimum.\n    static constexpr T id() {\n\
    \        return Id;\n    }\n\n    // Returns the minimum of a and b.\n    static\
    \ constexpr T op(const T& a, const T& b) {\n        return std::min(a, b);\n \
    \   }\n};\n\n}  // namespace monoid\n}  // namespace m1une\n\n\n#line 1 \"ds/segtree/persistent_dynamic_lazy_segtree.hpp\"\
    \n\n\n\n#line 13 \"ds/segtree/persistent_dynamic_lazy_segtree.hpp\"\n\n#line 17\
    \ \"ds/segtree/persistent_dynamic_lazy_segtree.hpp\"\n\nnamespace m1une {\nnamespace\
    \ ds {\n\n// A persistent sparse lazy segment tree over an integral half-open\
    \ interval.\ntemplate <m1une::acted_monoid::IsActedMonoid ActedMonoid, std::integral\
    \ Index = long long>\n    requires(!std::same_as<std::remove_cv_t<Index>, bool>)\n\
    struct PersistentDynamicLazySegtree {\n    using T = typename ActedMonoid::value_type;\n\
    \    using F = typename ActedMonoid::operator_type;\n    using index_type = Index;\n\
    \    using size_type = detail::dynamic_size_type<Index>;\n\n   private:\n    struct\
    \ Node {\n        T val;\n        F lazy;\n        int left;\n        int right;\n\
    \        int references;\n        bool has_lazy;\n\n        Node()\n         \
    \   : val(ActedMonoid::id()), lazy(ActedMonoid::op_id()), left(0), right(0), references(0),\
    \ has_lazy(false) {}\n        explicit Node(T value)\n            : val(std::move(value)),\
    \ lazy(ActedMonoid::op_id()), left(0), right(0), references(0), has_lazy(false)\
    \ {}\n    };\n\n    struct Config {\n        detail::UniformMonoidDomain<ActedMonoid,\
    \ Index> domain;\n\n        Config(Index left, Index right, T initial_value) :\
    \ domain(left, right, std::move(initial_value)) {}\n    };\n\n    std::shared_ptr<const\
    \ Config> _config;\n    using Pool = detail::PersistentNodePool<Node, detail::DynamicNodeStorage<Node>>;\n\
    \    std::shared_ptr<Pool> _pool;\n    int _root;\n\n    PersistentDynamicLazySegtree(std::shared_ptr<const\
    \ Config> config, std::shared_ptr<Pool> pool, int root)\n        : _config(std::move(config)),\
    \ _pool(std::move(pool)), _root(root) {\n        _pool->retain(_root);\n    }\n\
    \n    int new_node(Index left, Index right, int depth) const {\n        return\
    \ _pool->emplace(_config->domain.default_product(depth, left, right));\n    }\n\
    \n    int clone_or_new(int t, Index left, Index right, int depth, bool copy_on_write\
    \ = false) const {\n        if (!t) return new_node(left, right, depth);\n   \
    \     return copy_on_write ? _pool->clone_if_shared(t) : _pool->clone(t);\n  \
    \  }\n\n    const T& value(int t, Index left, Index right, int depth) const {\n\
    \        if (t) return (*_pool)[t].val;\n        return _config->domain.default_product(depth,\
    \ left, right);\n    }\n\n    void all_apply_to_node(int t, Index left, Index\
    \ right, const F& f) const {\n        Node& node = (*_pool)[t];\n        node.val\
    \ = detail::dynamic_mapping<ActedMonoid>(f, node.val);\n        if (std::midpoint(left,\
    \ right) != left) {\n            node.lazy = ActedMonoid::op_comp(f, node.lazy);\n\
    \            node.has_lazy = true;\n        }\n    }\n\n    int all_apply_clone(int\
    \ t, Index left, Index right, int depth, const F& f,\n                       \
    \ bool copy_on_write = false) const {\n        int result = clone_or_new(t, left,\
    \ right, depth, copy_on_write);\n        all_apply_to_node(result, left, right,\
    \ f);\n        return result;\n    }\n\n    void push(int t, Index left, Index\
    \ right, int depth, bool copy_on_write = false) const {\n        if (!(*_pool)[t].has_lazy)\
    \ return;\n        Index middle = std::midpoint(left, right);\n        if (middle\
    \ == left) return;\n\n        F lazy = (*_pool)[t].lazy;\n        int left_child\
    \ = all_apply_clone((*_pool)[t].left, left, middle, depth + 1, lazy, copy_on_write);\n\
    \        int right_child =\n            all_apply_clone((*_pool)[t].right, middle,\
    \ right, depth + 1,\n                            detail::dynamic_shift<ActedMonoid>(lazy,\
    \ detail::dynamic_distance(left, middle)),\n                            copy_on_write);\n\
    \n        Node& node = (*_pool)[t];\n        _pool->replace(node.left, left_child);\n\
    \        _pool->replace(node.right, right_child);\n        node.lazy = ActedMonoid::op_id();\n\
    \        node.has_lazy = false;\n    }\n\n    void update(int t, Index left, Index\
    \ right, int depth) const {\n        Index middle = std::midpoint(left, right);\n\
    \        Node& node = (*_pool)[t];\n        node.val =\n            ActedMonoid::op(value(node.left,\
    \ left, middle, depth + 1), value(node.right, middle, right, depth + 1));\n  \
    \  }\n\n    int set_node(int t, Index left, Index right, int depth, Index p, T\
    \ x,\n                 bool copy_on_write = false) const {\n        t = clone_or_new(t,\
    \ left, right, depth, copy_on_write);\n        Index middle = std::midpoint(left,\
    \ right);\n        if (middle == left) {\n            Node& node = (*_pool)[t];\n\
    \            node.val = std::move(x);\n            node.lazy = ActedMonoid::op_id();\n\
    \            node.has_lazy = false;\n            return t;\n        }\n\n    \
    \    push(t, left, right, depth, copy_on_write);\n        if (p < middle) {\n\
    \            int child = set_node((*_pool)[t].left, left, middle, depth + 1, p,\
    \ std::move(x), copy_on_write);\n            _pool->replace((*_pool)[t].left,\
    \ child);\n        } else {\n            int child = set_node((*_pool)[t].right,\
    \ middle, right, depth + 1, p, std::move(x), copy_on_write);\n            _pool->replace((*_pool)[t].right,\
    \ child);\n        }\n        update(t, left, right, depth);\n        return t;\n\
    \    }\n\n    int apply_node(int t, Index left, Index right, int depth, Index\
    \ query_left, Index query_right, const F& f,\n                   bool copy_on_write\
    \ = false) const {\n        if (query_right <= left || right <= query_left) return\
    \ t;\n        if (query_left <= left && right <= query_right) {\n            return\
    \ all_apply_clone(t, left, right, depth,\n                                   detail::dynamic_shift<ActedMonoid>(f,\
    \ detail::dynamic_distance(query_left, left)),\n                             \
    \      copy_on_write);\n        }\n\n        t = clone_or_new(t, left, right,\
    \ depth, copy_on_write);\n        push(t, left, right, depth, copy_on_write);\n\
    \        Index middle = std::midpoint(left, right);\n        int left_child =\
    \ apply_node((*_pool)[t].left, left, middle, depth + 1, query_left, query_right,\
    \ f,\n                                    copy_on_write);\n        int right_child\
    \ = apply_node((*_pool)[t].right, middle, right, depth + 1, query_left, query_right,\
    \ f,\n                                     copy_on_write);\n        _pool->replace((*_pool)[t].left,\
    \ left_child);\n        _pool->replace((*_pool)[t].right, right_child);\n    \
    \    update(t, left, right, depth);\n        return t;\n    }\n\n    F compose_for_child(const\
    \ F& inherited, int t, size_type offset) const {\n        F shifted = detail::dynamic_shift<ActedMonoid>(inherited,\
    \ offset);\n        if (!t || !(*_pool)[t].has_lazy) return shifted;\n       \
    \ return ActedMonoid::op_comp(shifted, detail::dynamic_shift<ActedMonoid>((*_pool)[t].lazy,\
    \ offset));\n    }\n\n    T prod_node(int t, Index left, Index right, int depth,\
    \ Index query_left, Index query_right,\n                const F& inherited) const\
    \ {\n        if (query_right <= left || right <= query_left) return ActedMonoid::id();\n\
    \        if (query_left <= left && right <= query_right) {\n            return\
    \ detail::dynamic_mapping<ActedMonoid>(inherited, value(t, left, right, depth));\n\
    \        }\n        Index middle = std::midpoint(left, right);\n        return\
    \ ActedMonoid::op(prod_node(t ? (*_pool)[t].left : 0, left, middle, depth + 1,\
    \ query_left, query_right,\n                                         compose_for_child(inherited,\
    \ t, 0)),\n                               prod_node(t ? (*_pool)[t].right : 0,\
    \ middle, right, depth + 1, query_left, query_right,\n                       \
    \                  compose_for_child(inherited, t, detail::dynamic_distance(left,\
    \ middle))));\n    }\n\n    template <class G>\n    Index max_right_node(int t,\
    \ Index left, Index right, int depth, Index query_left, T& product, const F& inherited,\n\
    \                         G& predicate) const {\n        if (right <= query_left)\
    \ return right;\n        if (query_left <= left) {\n            T next =\n   \
    \             ActedMonoid::op(product, detail::dynamic_mapping<ActedMonoid>(inherited,\
    \ value(t, left, right, depth)));\n            if (predicate(next)) {\n      \
    \          product = std::move(next);\n                return right;\n       \
    \     }\n            Index middle = std::midpoint(left, right);\n            if\
    \ (middle == left) return left;\n        }\n        Index middle = std::midpoint(left,\
    \ right);\n        Index result = max_right_node(t ? (*_pool)[t].left : 0, left,\
    \ middle, depth + 1, query_left, product,\n                                  \
    \    compose_for_child(inherited, t, 0), predicate);\n        if (result < middle)\
    \ return result;\n        return max_right_node(t ? (*_pool)[t].right : 0, middle,\
    \ right, depth + 1, query_left, product,\n                              compose_for_child(inherited,\
    \ t, detail::dynamic_distance(left, middle)), predicate);\n    }\n\n    template\
    \ <class G>\n    Index min_left_node(int t, Index left, Index right, int depth,\
    \ Index query_right, T& product, const F& inherited,\n                       \
    \ G& predicate) const {\n        if (query_right <= left) return left;\n     \
    \   if (right <= query_right) {\n            T next =\n                ActedMonoid::op(detail::dynamic_mapping<ActedMonoid>(inherited,\
    \ value(t, left, right, depth)), product);\n            if (predicate(next)) {\n\
    \                product = std::move(next);\n                return left;\n  \
    \          }\n            Index middle = std::midpoint(left, right);\n       \
    \     if (middle == left) return right;\n        }\n        Index middle = std::midpoint(left,\
    \ right);\n        Index result =\n            min_left_node(t ? (*_pool)[t].right\
    \ : 0, middle, right, depth + 1, query_right, product,\n                     \
    \     compose_for_child(inherited, t, detail::dynamic_distance(left, middle)),\
    \ predicate);\n        if (middle < result) return result;\n        return min_left_node(t\
    \ ? (*_pool)[t].left : 0, left, middle, depth + 1, query_right, product,\n   \
    \                          compose_for_child(inherited, t, 0), predicate);\n \
    \   }\n\n   public:\n    PersistentDynamicLazySegtree() : PersistentDynamicLazySegtree(Index(0),\
    \ Index(0), ActedMonoid::id()) {}\n\n    explicit PersistentDynamicLazySegtree(Index\
    \ n) : PersistentDynamicLazySegtree(Index(0), n, ActedMonoid::id()) {\n      \
    \  if constexpr (std::signed_integral<Index>) assert(Index(0) <= n);\n    }\n\n\
    \    PersistentDynamicLazySegtree(Index left, Index right)\n        : PersistentDynamicLazySegtree(left,\
    \ right, ActedMonoid::id()) {}\n\n    PersistentDynamicLazySegtree(Index left,\
    \ Index right, T initial_value)\n        : _config(std::make_shared<Config>(left,\
    \ right, std::move(initial_value))),\n          _pool(std::make_shared<Pool>()),\n\
    \          _root(0) {}\n\n    PersistentDynamicLazySegtree(const PersistentDynamicLazySegtree&\
    \ other)\n        : _config(other._config), _pool(other._pool), _root(other._root)\
    \ {\n        if (_pool) _pool->retain(_root);\n    }\n    PersistentDynamicLazySegtree(PersistentDynamicLazySegtree&&\
    \ other) noexcept\n        : _config(std::move(other._config)), _pool(std::move(other._pool)),\
    \ _root(other._root) {\n        other._root = 0;\n    }\n    PersistentDynamicLazySegtree&\
    \ operator=(const PersistentDynamicLazySegtree& other) {\n        if (this ==\
    \ &other) return *this;\n        if (other._pool) other._pool->retain(other._root);\n\
    \        if (_pool) _pool->release(_root);\n        _config = other._config;\n\
    \        _pool = other._pool;\n        _root = other._root;\n        return *this;\n\
    \    }\n    PersistentDynamicLazySegtree& operator=(PersistentDynamicLazySegtree&&\
    \ other) noexcept {\n        if (this == &other) return *this;\n        if (_pool)\
    \ _pool->release(_root);\n        _config = std::move(other._config);\n      \
    \  _pool = std::move(other._pool);\n        _root = other._root;\n        other._root\
    \ = 0;\n        return *this;\n    }\n    ~PersistentDynamicLazySegtree() {\n\
    \        if (_pool) _pool->release(_root);\n    }\n\n    size_type size() const\
    \ { return _config->domain.size(); }\n\n    bool empty() const { return _config->domain.empty();\
    \ }\n\n    Index left_bound() const { return _config->domain.left_bound(); }\n\
    \n    Index right_bound() const { return _config->domain.right_bound(); }\n\n\
    \    const T& initial_value() const { return _config->domain.initial_value();\
    \ }\n\n    void reserve(std::size_t node_capacity) const {\n        assert(node_capacity\
    \ < std::numeric_limits<std::size_t>::max());\n        _pool->reserve(node_capacity);\n\
    \    }\n\n    std::size_t node_count() const { return _pool->size(); }\n\n   \
    \ void release() {\n        if (_pool) _pool->release(_root);\n        _pool =\
    \ std::make_shared<Pool>();\n        _root = 0;\n    }\n\n    PersistentDynamicLazySegtree\
    \ set(Index p, T x) const {\n        assert(left_bound() <= p && p < right_bound());\n\
    \        return PersistentDynamicLazySegtree(_config, _pool,\n               \
    \                             set_node(_root, left_bound(), right_bound(), 0,\
    \ p, std::move(x)));\n    }\n\n    void set_inplace(Index p, T x) {\n        assert(left_bound()\
    \ <= p && p < right_bound());\n        int root = set_node(_root, left_bound(),\
    \ right_bound(), 0, p, std::move(x), true);\n        _pool->replace(_root, root);\n\
    \    }\n\n    T get(Index p) const {\n        assert(left_bound() <= p && p <\
    \ right_bound());\n        return prod(p, p + 1);\n    }\n\n    T operator[](Index\
    \ p) const { return get(p); }\n\n    T prod(Index left, Index right) const {\n\
    \        assert(left_bound() <= left && left <= right && right <= right_bound());\n\
    \        if (left == right) return ActedMonoid::id();\n        return prod_node(_root,\
    \ left_bound(), right_bound(), 0, left, right, ActedMonoid::op_id());\n    }\n\
    \n    T all_prod() const { return value(_root, left_bound(), right_bound(), 0);\
    \ }\n\n    PersistentDynamicLazySegtree apply(Index p, const F& f) const {\n \
    \       assert(left_bound() <= p && p < right_bound());\n        return apply(p,\
    \ p + 1, f);\n    }\n\n    PersistentDynamicLazySegtree apply(Index left, Index\
    \ right, const F& f) const {\n        assert(left_bound() <= left && left <= right\
    \ && right <= right_bound());\n        if (left == right) return *this;\n    \
    \    return PersistentDynamicLazySegtree(_config, _pool,\n                   \
    \                         apply_node(_root, left_bound(), right_bound(), 0, left,\
    \ right, f));\n    }\n\n    void apply_inplace(Index p, const F& f) {\n      \
    \  assert(left_bound() <= p && p < right_bound());\n        apply_inplace(p, p\
    \ + 1, f);\n    }\n\n    void apply_inplace(Index left, Index right, const F&\
    \ f) {\n        assert(left_bound() <= left && left <= right && right <= right_bound());\n\
    \        if (left == right) return;\n        int root = apply_node(_root, left_bound(),\
    \ right_bound(), 0, left, right, f, true);\n        _pool->replace(_root, root);\n\
    \    }\n\n    template <class G>\n    Index max_right(Index left, G predicate)\
    \ const {\n        assert(left_bound() <= left && left <= right_bound());\n  \
    \      assert(predicate(ActedMonoid::id()));\n        if (left == right_bound())\
    \ return right_bound();\n        T product = ActedMonoid::id();\n        return\
    \ max_right_node(_root, left_bound(), right_bound(), 0, left, product, ActedMonoid::op_id(),\
    \ predicate);\n    }\n\n    template <class G>\n    Index min_left(Index right,\
    \ G predicate) const {\n        assert(left_bound() <= right && right <= right_bound());\n\
    \        assert(predicate(ActedMonoid::id()));\n        if (right == left_bound())\
    \ return left_bound();\n        T product = ActedMonoid::id();\n        return\
    \ min_left_node(_root, left_bound(), right_bound(), 0, right, product, ActedMonoid::op_id(),\
    \ predicate);\n    }\n};\n\n}  // namespace ds\n}  // namespace m1une\n\n\n#line\
    \ 1 \"ds/wavelet_matrix/offline_point_update_wavelet_matrix_sum.hpp\"\n\n\n\n\
    #line 15 \"ds/wavelet_matrix/offline_point_update_wavelet_matrix_sum.hpp\"\n\n\
    #ifdef M1UNE_OFFLINE_POINT_UPDATE_WAVELET_MATRIX_SUM_PROFILE\n#line 18 \"ds/wavelet_matrix/offline_point_update_wavelet_matrix_sum.hpp\"\
    \n#endif\n\n#line 21 \"ds/wavelet_matrix/offline_point_update_wavelet_matrix_sum.hpp\"\
    \n\nnamespace m1une {\nnamespace ds {\n\nnamespace offline_point_update_wavelet_matrix_sum_detail\
    \ {\n\n#ifdef M1UNE_OFFLINE_POINT_UPDATE_WAVELET_MATRIX_SUM_PROFILE\nstruct ConstructionProfile\
    \ {\n    std::int64_t registration_nanoseconds = 0;\n    std::int64_t flatten_nanoseconds\
    \ = 0;\n    std::int64_t handle_nanoseconds = 0;\n    std::int64_t initialization_nanoseconds\
    \ = 0;\n};\n\ninline ConstructionProfile construction_profile;\n\ninline ConstructionProfile\
    \ get_construction_profile() {\n    return construction_profile;\n}\n#endif\n\n\
    }  // namespace offline_point_update_wavelet_matrix_sum_detail\n\n// Fixed-length\
    \ point updates and range order statistics with offline keys.\ntemplate <class\
    \ T, class Sum = std::conditional_t<\n                       std::is_integral_v<T>\
    \ && (sizeof(T) <= 4), long long, T>>\nclass OfflinePointUpdateWaveletMatrixSum\
    \ {\n   private:\n    // Unsigned arithmetic avoids signed overflow in transient\
    \ BIT sums,\n    // e.g. when replacing LLONG_MIN. Returned results must fit Sum.\n\
    \    using Acc =\n        typename std::conditional_t<std::is_integral_v<Sum>\
    \ && std::is_signed_v<Sum>,\n                                    std::make_unsigned<Sum>,\n\
    \                                    std::type_identity<Sum>>::type;\n\n    static\
    \ bool equiv(const T& x, const T& y) {\n        return !(x < y) && !(y < x);\n\
    \    }\n\n    static bool unchanged(const Acc& x, const Acc& y) {\n        if\
    \ constexpr (requires { bool(x == y); }) return bool(x == y);\n        return\
    \ false;\n    }\n\n    struct Aggregate {\n        int count = 0;\n        Acc\
    \ sum{};\n    };\n    struct Level {\n        detail::WaveletMatrixBitVector routing;\n\
    \        std::vector<int> count;\n        std::vector<Acc> sum;\n        // Natural\
    \ key prefix -> physical block in bit-reversed WM order.\n        struct Block\
    \ {\n            int start = 0, length = 0;\n        };\n        std::vector<Block>\
    \ blocks;\n        int mid = 0;\n\n        explicit Level(int m)\n           \
    \ : routing(m), count(std::size_t(m) + 1), sum(count.size()) {}\n        int map(int\
    \ i, bool bit) const {\n            int r = routing.rank1(i);\n            return\
    \ bit ? mid + r : i - r;\n        }\n\n        void build() {\n            routing.build();\n\
    \            for (auto [start, length] : blocks)\n                for (int i =\
    \ 1; i < length; ++i) {\n                    if ((i & -i) <= length - i) {\n \
    \                       int j = i + (i & -i);\n                        count[start\
    \ + j] += count[start + i];\n                        sum[start + j] = sum[start\
    \ + j] + sum[start + i];\n                    }\n                }\n        }\n\
    \n        // Sorted Fenwick paths. Advance the smaller index until both meet or\
    \ exit.\n        void move_in_block(int i, int j, Acc old, Acc now, int key, bool\
    \ same_weight) {\n            auto [s, n] = blocks[key];\n            unsigned\
    \ x = i - s + 1, y = j - s + 1;\n            while (x != y && (x <= unsigned(n)\
    \ || y <= unsigned(n))) {\n                if (x < y) {\n                    --count[s\
    \ + x];\n                    sum[s + x] = sum[s + x] - old;\n                \
    \    x += x & -x;\n                } else {\n                    ++count[s + y];\n\
    \                    sum[s + y] = sum[s + y] + now;\n                    y +=\
    \ y & -y;\n                }\n            }\n            if (!same_weight)\n \
    \               for (; x <= unsigned(n); x += x & -x)\n                    sum[s\
    \ + x] = (sum[s + x] - old) + now;\n        }\n\n        void change(int i, int\
    \ dc, Acc old, Acc now, int key) {\n            auto [start, length] = blocks[key];\n\
    \            for (unsigned z = i - start + 1; z <= unsigned(length); z += z &\
    \ -z) {\n                i = start + z;\n                count[i] += dc;\n   \
    \             sum[i] = (sum[i] - old) + now;\n            }\n        }\n\n   \
    \     template <bool C = true, bool S = true>\n        Aggregate range(int l,\
    \ int r, int key) const {\n            if (l == r) return {};\n            int\
    \ start = blocks[key].start;\n            l -= start;\n            r -= start;\n\
    \            assert(0 <= l && l < r && r <= blocks[key].length);\n           \
    \ Aggregate a;\n            for (; r; r &= r - 1) {\n                if constexpr\
    \ (C) a.count += count[start + r];\n                if constexpr (S) a.sum = a.sum\
    \ + sum[start + r];\n            }\n            for (; l; l &= l - 1) {\n    \
    \            if constexpr (C) a.count -= count[start + l];\n                if\
    \ constexpr (S) a.sum = a.sum - sum[start + l];\n            }\n            return\
    \ a;\n        }\n\n        // Longest block-local prefix accepted by a monotone\
    \ predicate.\n        template <class Predicate>\n        Aggregate max_prefix(int\
    \ key, Predicate accept) const {\n            auto [start, length] = blocks[key];\n\
    \            Aggregate a;\n            int i = 0;\n            for (int step =\
    \ std::bit_floor(unsigned(length)); step; step >>= 1) {\n                int j\
    \ = i + step;\n                if (j > length) continue;\n                Aggregate\
    \ next = a;\n                next.sum = next.sum + sum[start + j];\n         \
    \       next.count += count[start + j];\n                if (accept(next)) {\n\
    \                    i = j;\n                    a = next;\n                }\n\
    \            }\n            return a;\n        }\n    };\n    // With few levels,\
    \ two rank operations per level are cheaper than\n    // binary searches in long\
    \ leaves. The cutoff is a tuning parameter.\n    static constexpr int shallow_levels\
    \ = 6;\n    std::vector<T> keys;\n    // States for position i occupy [offset[i],\
    \ offset[i+1]) in key order.\n    std::vector<int> offset, code, current;\n  \
    \  std::vector<int> leaf_position;\n    std::vector<Acc> weights;\n    std::vector<Level>\
    \ levels;\n    // At the root every position is active: a sum-only BIT suffices.\n\
    \    std::vector<Acc> root;\n    void root_change(int i, Acc old, Acc now) {\n\
    \        for (unsigned j = i + 1; j < root.size(); j += j & -j)\n            root[j]\
    \ = (root[j] - old) + now;\n    }\n\n    Acc root_sum(int l, int r) const {\n\
    \        Acc ans{};\n        for (; r; r &= r - 1) ans = ans + root[r];\n    \
    \    for (; l; l &= l - 1) ans = ans - root[l];\n        return ans;\n    }\n\n\
    \    void check_range(int l, int r) const {\n        assert(0 <= l && l <= r &&\
    \ r <= size());\n        (void)l;\n        (void)r;\n    }\n\n    void check_index(int\
    \ i) const {\n        assert(0 <= i && i < size());\n        (void)i;\n    }\n\
    \n    int lower(const T& x) const {\n        return std::lower_bound(keys.begin(),\
    \ keys.end(), x) - keys.begin();\n    }\n\n    template <bool C, bool S>\n   \
    \ Aggregate below(int l, int r, const T& x) const {\n        int v = lower(x);\n\
    \        if (!v) return {};\n        if (v == int(keys.size())) return {r - l,\
    \ S ? root_sum(l, r) : Acc{}};\n        l = offset[l];\n        r = offset[r];\n\
    \        int d = int(levels.size());\n        Aggregate res;\n        for (auto&\
    \ a : levels) {\n            int i = a.routing.rank1(l), j = a.routing.rank1(r);\n\
    \            if ((v >> --d) & 1) {\n                auto b = a.template range<C,\
    \ S>(l - i, r - j, (v >> d) ^ 1);\n                res.count += b.count;\n   \
    \             res.sum = res.sum + b.sum;\n                l = a.mid + i;\n   \
    \             r = a.mid + j;\n            } else {\n                l -= i;\n\
    \                r -= j;\n            }\n        }\n\n        return res;\n  \
    \  }\n\n    enum class Selection { Key, SumK, MinCount };\n    // k is one-based\
    \ for key selection and a count for SumK.\n    template <Selection Mode, bool\
    \ Desc>\n    auto select(int l, int r, int k, Acc target = {}) const {\n     \
    \   l = offset[l];\n        r = offset[r];\n        int v = 0, used = 0;\n   \
    \     Acc acc{};\n        for (auto& a : levels) {\n            int i = a.routing.rank1(l),\
    \ j = a.routing.rank1(r);\n            int l0 = l - i, r0 = r - j, l1 = a.mid\
    \ + i, r1 = a.mid + j;\n            auto first = a.template range<true, Mode !=\
    \ Selection::Key>(\n                Desc ? l1 : l0, Desc ? r1 : r0, 2 * v + Desc);\n\
    \            bool skip;\n            if constexpr (Mode == Selection::MinCount)\n\
    \                skip = first.sum < target;\n            else\n              \
    \  skip = first.count < k;\n            if (skip) {\n                if constexpr\
    \ (Mode == Selection::MinCount) {\n                    used += first.count;\n\
    \                    target = target - first.sum;\n                } else {\n\
    \                    k -= first.count;\n                    if constexpr (Mode\
    \ == Selection::SumK) acc = acc + first.sum;\n                }\n            }\n\
    \            bool bit = Desc != skip;\n            v = 2 * v + bit;\n        \
    \    l = bit ? l1 : l0;\n            r = bit ? r1 : r0;\n        }\n\n       \
    \ if constexpr (Mode == Selection::Key)\n            return T(keys[v]);\n    \
    \    else {\n            // Equal keys retain original position order; descending\
    \ reverses ties.\n            auto& a = levels.back();\n            auto base\
    \ = a.range(a.blocks[v].start, Desc ? r : l, v);\n            if constexpr (Mode\
    \ == Selection::SumK) {\n                int limit = base.count + (Desc ? -k :\
    \ k);\n                auto cut = a.max_prefix(\n                    v, [&](const\
    \ Aggregate& x) { return x.count <= limit; });\n                return Acc(acc\
    \ + (Desc ? base.sum - cut.sum : cut.sum - base.sum));\n            } else if\
    \ constexpr (Desc) {\n                Acc limit = base.sum - target;\n       \
    \         auto cut = a.max_prefix(\n                    v, [&](const Aggregate&\
    \ x) { return !(limit < x.sum); });\n                return used + (base.count\
    \ - cut.count);\n            } else {\n                // A strict comparison\
    \ stops before the first qualifying prefix.\n                Acc limit = base.sum\
    \ + target;\n                auto cut =\n                    a.max_prefix(v, [&](const\
    \ Aggregate& x) { return x.sum < limit; });\n                return used + (cut.count\
    \ - base.count) + 1;\n            }\n        }\n    }\n\n    template <class Weight>\n\
    \    void build(const std::vector<T>& initial_keys,\n               const std::vector<Weight>&\
    \ initial_weights,\n               const std::vector<std::pair<int, T>>& update_candidates)\
    \ {\n#ifdef M1UNE_OFFLINE_POINT_UPDATE_WAVELET_MATRIX_SUM_PROFILE\n        using\
    \ ProfileClock = std::chrono::steady_clock;\n        using namespace offline_point_update_wavelet_matrix_sum_detail;\n\
    \        construction_profile = ConstructionProfile();\n        auto start = ProfileClock::now();\n\
    \        auto elapsed = [&] {\n            auto end = ProfileClock::now();\n \
    \           auto duration = end - start;\n            start = end;\n         \
    \   return std::chrono::duration_cast<std::chrono::nanoseconds>(duration)\n  \
    \              .count();\n        };\n#endif\n        assert(initial_keys.size()\
    \ == initial_weights.size());\n        assert(initial_keys.size() <= std::size_t(std::numeric_limits<int>::max()));\n\
    \        const auto& init = initial_keys;\n        const auto& candidates = update_candidates;\n\
    \        int n = int(init.size());\n        offset.resize(init.size() + 1);\n\
    \        current.resize(init.size());\n        weights.reserve(n);\n        for\
    \ (const auto& value : initial_weights)\n            weights.push_back(static_cast<Sum>(value));\n\
    \        root.resize(init.size() + 1);\n        std::vector<std::pair<int, T>>\
    \ pairs;\n        pairs.reserve(init.size() + candidates.size());\n        pairs.insert(pairs.end(),\
    \ candidates.begin(), candidates.end());\n        for (int i = 0; i < n; ++i)\
    \ pairs.emplace_back(i, init[i]);\n        std::sort(pairs.begin(), pairs.end(),\
    \ [](const auto& a, const auto& b) {\n            return a.first != b.first ?\
    \ a.first < b.first : a.second < b.second;\n        });\n        pairs.erase(std::unique(pairs.begin(),\
    \ pairs.end(),\n                                [](const auto& a, const auto&\
    \ b) {\n                                    return a.first == b.first &&\n   \
    \                                        equiv(a.second, b.second);\n        \
    \                        }),\n                    pairs.end());\n        assert(pairs.size()\
    \ <= std::size_t(std::numeric_limits<int>::max()));\n        int m = int(pairs.size());\n\
    \        keys.reserve(m);\n        for (auto& [i, x] : pairs) {\n            assert(0\
    \ <= i && i < n);\n            keys.push_back(x);\n        }\n\n        std::sort(keys.begin(),\
    \ keys.end());\n        keys.erase(std::unique(keys.begin(), keys.end(), equiv),\
    \ keys.end());\n#ifdef M1UNE_OFFLINE_POINT_UPDATE_WAVELET_MATRIX_SUM_PROFILE\n\
    \        construction_profile.registration_nanoseconds = elapsed();\n#endif\n\
    \        code.resize(m);\n        std::vector<int> order(m), next(m);\n      \
    \  for (int p = 0; p < m; ++p) {\n            const auto& [i, x] = pairs[p];\n\
    \            ++offset[i + 1];\n            code[p] = lower(x);\n            order[p]\
    \ = p;\n            if (equiv(init[i], x)) current[i] = p;\n        }\n#ifdef\
    \ M1UNE_OFFLINE_POINT_UPDATE_WAVELET_MATRIX_SUM_PROFILE\n        construction_profile.flatten_nanoseconds\
    \ = elapsed();\n#endif\n        for (int i = 0; i < n; ++i) {\n            offset[i\
    \ + 1] += offset[i];\n            root[i + 1] = root[i + 1] + weights[i];\n  \
    \          int step = (i + 1) & -(i + 1);\n            if (step <= n - (i + 1))\n\
    \                root[i + 1 + step] = root[i + 1 + step] + root[i + 1];\n    \
    \    }\n\n#ifdef M1UNE_OFFLINE_POINT_UPDATE_WAVELET_MATRIX_SUM_PROFILE\n     \
    \   construction_profile.handle_nanoseconds = elapsed();\n#endif\n        const\
    \ int max_key = std::max(0, int(keys.size()) - 1);\n        const int h = std::max(1,\
    \ int(std::bit_width(unsigned(max_key))));\n        levels.reserve(h);\n     \
    \   for (int d = h - 1; d >= 0; --d) {\n            auto& a = levels.emplace_back(m);\n\
    \            for (int i = 0; i < m; ++i) {\n                if ((code[order[i]]\
    \ >> d) & 1)\n                    a.routing.bits[i / 64] |= std::uint64_t(1) <<\
    \ (i % 64);\n                else\n                    ++a.mid;\n            }\n\
    \            int dest[] = {0, a.mid};\n            for (int p : order) {\n   \
    \             int j = dest[(code[p] >> d) & 1]++;\n                next[j] = p;\n\
    \                int i = pairs[p].first;\n                if (current[i] == p)\
    \ {\n                    a.count[j + 1] = 1;\n                    a.sum[j + 1]\
    \ = weights[i];\n                }\n            }\n            // Equal prefixes\
    \ occupy contiguous runs after stable partition.\n            a.blocks.resize(1\
    \ + (max_key >> d));\n            for (int j = 0; j < m; ++j) {\n            \
    \    auto& b = a.blocks[code[next[j]] >> d];\n                if (b.length ==\
    \ 0) b.start = j;\n                assert(b.start + b.length == j);\n        \
    \        ++b.length;\n            }\n            a.build();\n            order.swap(next);\n\
    \        }\n\n        // Within a leaf, positions are sorted and unique. Reuse\
    \ the\n        // construction permutation for direct rank queries.\n        if\
    \ (h > shallow_levels) {\n            for (int& p : order) p = pairs[p].first;\n\
    \            leaf_position.swap(order);\n        }\n#ifdef M1UNE_OFFLINE_POINT_UPDATE_WAVELET_MATRIX_SUM_PROFILE\n\
    \        construction_profile.initialization_nanoseconds = elapsed();\n#endif\n\
    \    }\n\n    void replace(int i, int p, const Sum& value, bool keep_weight =\
    \ false) {\n        const Acc w = value;\n        const Acc old = weights[i];\n\
    \        const bool same_weight = keep_weight || unchanged(old, w);\n        if\
    \ (p == current[i]) {\n            if (same_weight) return;\n            int key\
    \ = code[p], d = int(levels.size());\n            for (auto& level : levels) {\n\
    \                int prefix = key >> --d;\n                p = level.map(p, prefix\
    \ & 1);\n                level.change(p, 0, old, w, prefix);\n            }\n\
    \            root_change(i, old, w);\n            weights[i] = w;\n          \
    \  return;\n        }\n\n        int q = current[i], next = p;\n        int d\
    \ = int(levels.size()), x0 = code[q], x1 = code[p];\n        // Both keys follow\
    \ the same prefix above their highest differing bit.\n        const int h = std::bit_width(unsigned(x0\
    \ ^ x1));\n        // Candidates of one position are consecutive and sorted by\
    \ key.\n        // Every intervening candidate has this common prefix too. Each\n\
    \        // stable partition therefore preserves their signed distance.\n    \
    \    const int gap = p - q;\n        auto a = levels.begin();\n        for (;\
    \ d > h; ++a) {\n            --d;\n            const int prefix = x0 >> d;\n \
    \           q = a->map(q, prefix & 1);\n#ifdef M1UNE_CHECK_WM_GAP\n          \
    \  assert(q + gap == a->map(next, prefix & 1));\n#endif\n            next = q\
    \ + gap;\n            a->move_in_block(q, next, old, w, prefix, same_weight);\n\
    \        }\n\n        for (; d > 0; ++a) {\n            --d;\n            q =\
    \ a->map(q, (x0 >> d) & 1);\n            next = a->map(next, (x1 >> d) & 1);\n\
    \            a->change(q, -1, old, {}, x0 >> d);\n            a->change(next,\
    \ 1, {}, w, x1 >> d);\n        }\n\n        if (!same_weight) root_change(i, old,\
    \ w);\n        current[i] = p;\n        weights[i] = w;\n    }\n\n    int find_candidate_state(int\
    \ position, const T& key) const {\n        auto first = code.begin() + offset[position];\n\
    \        auto last = code.begin() + offset[position + 1];\n        auto iterator\
    \ = std::lower_bound(\n            first, last, key,\n            [&](int key_index,\
    \ const T& value) { return keys[key_index] < value; });\n        if (iterator\
    \ == last || !equiv(keys[*iterator], key)) {\n            return -1;\n       \
    \ }\n\n        return int(iterator - code.begin());\n    }\n\n   public:\n   \
    \ using value_type = T;\n    using sum_type = Sum;\n\n    OfflinePointUpdateWaveletMatrixSum(\n\
    \        const std::vector<T>& initial_values,\n        const std::vector<std::pair<int,\
    \ T>>& update_candidates)\n        requires std::convertible_to<T, Sum>\n    {\n\
    \        build(initial_values, initial_values, update_candidates);\n    }\n\n\
    \    template <class Weight = Sum>\n        requires(std::same_as<Weight, Sum>\
    \ ||\n                 (std::same_as<Weight, T> && std::integral<T> && sizeof(T)\
    \ <= 4 &&\n                  std::same_as<Sum, long long>))\n    OfflinePointUpdateWaveletMatrixSum(\n\
    \        const std::vector<T>& initial_keys, const std::vector<Weight>& initial_weights,\n\
    \        const std::vector<std::pair<int, T>>& update_candidates) {\n        build(initial_keys,\
    \ initial_weights, update_candidates);\n    }\n\n    int size() const {\n    \
    \    return int(current.size());\n    }\n\n    bool empty() const {\n        return\
    \ current.empty();\n    }\n\n    T access(int position) const {\n        check_index(position);\n\
    \        return keys[code[current[position]]];\n    }\n\n    T operator[](int\
    \ position) const {\n        return access(position);\n    }\n\n    Sum weight(int\
    \ position) const {\n        check_index(position);\n        return weights[position];\n\
    \    }\n\n    std::pair<T, Sum> get(int position) const {\n        check_index(position);\n\
    \        return std::pair<T, Sum>(access(position), weight(position));\n    }\n\
    \n    void set(int position, T key)\n        requires std::convertible_to<T, Sum>\n\
    \    {\n        set(position, key, static_cast<Sum>(key));\n    }\n\n    void\
    \ set(int position, T key, const Sum& new_weight) {\n        check_index(position);\n\
    \        int state = find_candidate_state(position, key);\n        assert(state\
    \ != -1);\n        if (state == -1) return;\n        replace(position, state,\
    \ new_weight);\n    }\n\n    void set_value(int position, T key) {\n        check_index(position);\n\
    \        int state = find_candidate_state(position, key);\n        assert(state\
    \ != -1);\n        if (state == -1) return;\n        if (state == current[position])\
    \ return;\n        replace(position, state, weights[position], true);\n    }\n\
    \n    void set_weight(int position, const Sum& new_weight) {\n        check_index(position);\n\
    \        replace(position, current[position], new_weight);\n    }\n\n    void\
    \ add_weight(int position, const Sum& delta) {\n        check_index(position);\n\
    \        set_weight(position, Sum(weights[position] + Acc(delta)));\n    }\n\n\
    \    int rank(T x, int l, int r) const {\n        check_range(l, r);\n       \
    \ int v = lower(x);\n        if (v == int(keys.size()) || !equiv(keys[v], x))\
    \ return 0;\n        const auto& a = levels.back();\n        if (leaf_position.empty())\
    \ {\n            l = offset[l];\n            r = offset[r];\n            int d\
    \ = int(levels.size());\n            for (const auto& level : levels) {\n    \
    \            bool bit = (v >> --d) & 1;\n                l = level.map(l, bit);\n\
    \                r = level.map(r, bit);\n            }\n            return a.template\
    \ range<true, false>(l, r, v).count;\n        }\n\n        auto [start, len] =\
    \ a.blocks[v];\n        auto first = leaf_position.begin() + start;\n        auto\
    \ last = first + len;\n        auto left = std::lower_bound(first, last, l);\n\
    \        auto right = std::lower_bound(left, last, r);\n        return a\n   \
    \         .template range<true, false>(int(left - leaf_position.begin()),\n  \
    \                                       int(right - leaf_position.begin()), v)\n\
    \            .count;\n    }\n\n    int rank(T x, int r) const {\n        return\
    \ rank(x, 0, r);\n    }\n\n    int range_freq(int l, int r, T x) const {\n   \
    \     check_range(l, r);\n        return below<true, false>(l, r, x).count;\n\
    \    }\n\n    int range_freq(int l, int r, T x, T y) const {\n        check_range(l,\
    \ r);\n        if (!(x < y)) return 0;\n        return range_freq(l, r, y) - range_freq(l,\
    \ r, x);\n    }\n\n    Sum range_sum(int l, int r) const {\n        check_range(l,\
    \ r);\n        return Sum(root_sum(l, r));\n    }\n\n    Sum range_sum(int l,\
    \ int r, T x) const {\n        check_range(l, r);\n        return Sum(below<false,\
    \ true>(l, r, x).sum);\n    }\n\n    Sum range_sum(int l, int r, T x, T y) const\
    \ {\n        check_range(l, r);\n        if (!(x < y)) return {};\n        return\
    \ Sum(below<false, true>(l, r, y).sum - below<false, true>(l, r, x).sum);\n  \
    \  }\n\n    T kth_smallest(int l, int r, int k) const {\n        check_range(l,\
    \ r);\n        assert(0 <= k && k < r - l);\n        return select<Selection::Key,\
    \ false>(l, r, k + 1);\n    }\n\n    T kth_largest(int l, int r, int k) const\
    \ {\n        check_range(l, r);\n        assert(0 <= k && k < r - l);\n      \
    \  return select<Selection::Key, true>(l, r, k + 1);\n    }\n\n    Sum sum_k_smallest(int\
    \ l, int r, int k) const {\n        check_range(l, r);\n        assert(0 <= k\
    \ && k <= r - l);\n        return k ? Sum(select<Selection::SumK, false>(l, r,\
    \ k)) : Sum{};\n    }\n\n    Sum sum_k_largest(int l, int r, int k) const {\n\
    \        check_range(l, r);\n        assert(0 <= k && k <= r - l);\n        return\
    \ k ? Sum(select<Selection::SumK, true>(l, r, k)) : Sum{};\n    }\n\n    std::optional<T>\
    \ prev_value(int l, int r, T x) const {\n        int k = range_freq(l, r, x);\n\
    \        if (!k) return {};\n        return kth_smallest(l, r, k - 1);\n    }\n\
    \n    std::optional<T> next_value(int l, int r, T x) const {\n        int k =\
    \ range_freq(l, r, x);\n        if (k == r - l) return {};\n        return kth_smallest(l,\
    \ r, k);\n    }\n\n    std::optional<int> min_count_smallest_sum_at_least(int\
    \ l, int r,\n                                                       const Sum&\
    \ t) const {\n        check_range(l, r);\n        assert(Sum{} < t);\n       \
    \ if (range_sum(l, r) < t) return {};\n        return select<Selection::MinCount,\
    \ false>(l, r, 0, t);\n    }\n\n    std::optional<int> min_count_largest_sum_at_least(int\
    \ l, int r,\n                                                      const Sum&\
    \ t) const {\n        check_range(l, r);\n        assert(Sum{} < t);\n       \
    \ if (range_sum(l, r) < t) return {};\n        return select<Selection::MinCount,\
    \ true>(l, r, 0, t);\n    }\n};\n\ntemplate <class T, class Weight>\n    requires(!std::same_as<T,\
    \ Weight>)\nOfflinePointUpdateWaveletMatrixSum(const std::vector<T>&, const std::vector<Weight>&,\n\
    \                                   const std::vector<std::pair<int, T>>&)\n \
    \   -> OfflinePointUpdateWaveletMatrixSum<T, Weight>;\n\n}  // namespace ds\n\
    }  // namespace m1une\n\n\n#line 1 \"math/fps/convolution.hpp\"\n\n\n\n#line 5\
    \ \"math/fps/convolution.hpp\"\n#include <array>\n#line 8 \"math/fps/convolution.hpp\"\
    \n#include <cstring>\n#include <new>\n#line 13 \"math/fps/convolution.hpp\"\n\n\
    #if defined(__GNUC__) && !defined(__clang__) && \\\n    (defined(__x86_64__) ||\
    \ defined(__i386__)) && \\\n    !defined(M1UNE_FPS_DISABLE_X86_SIMD)\n#include\
    \ <immintrin.h>\n#define M1UNE_FPS_HAS_X86_SIMD 1\n// Defer target selection until\
    \ compilation. The documentation bundler uses\n// -fpreprocessed -dD, where a\
    \ target pragma can inject extra macro lines.\n#pragma GCC push_options\n_Pragma(\"\
    GCC target(\\\"avx2,bmi\\\")\")\n#endif\n\n#line 1 \"math/fps/internal/ntt998_faster.hpp\"\
    \n\n\n\n#ifdef M1UNE_FPS_HAS_X86_SIMD\n\n#line 9 \"math/fps/internal/ntt998_faster.hpp\"\
    \n\n#include <immintrin.h>\n\nnamespace m1une {\nnamespace fps {\nnamespace internal\
    \ {\nnamespace fast998_v2 {\n\n// Fixed-modulus AVX2 transform with an in-register\
    \ degree-8 residue product.\n\nusing u32=unsigned;\nusing u64=unsigned long long;\n\
    using idt=std::size_t;\nusing I256=__m256i;\ninline void store256(void*p,I256\
    \ x){\n    _mm256_store_si256((I256*)p,x);\n}\ninline I256 load256(const void*p){\n\
    \    return _mm256_load_si256((const I256*)p);\n}\nconstexpr u32 shrk(u32 x,u32\
    \ M){\n    return std::min(x,x-M);\n}\nconstexpr u32 dilt(u32 x,u32 M){\n    return\
    \ std::min(x,x+M);\n}\nconstexpr u32 reduce(u64 x,u32 niv,u32 M){\n    return\
    \ (x+u64(u32(x)*niv)*M)>>32;\n}\nconstexpr u32 mul(u32 x,u32 y,u32 niv,u32 M){\n\
    \    return reduce(u64(x)*y,niv,M);\n}\nconstexpr u32 mul_s(u32 x,u32 y,u32 niv,u32\
    \ M){\n    return shrk(reduce(u64(x)*y,niv,M),M);\n}\nconstexpr u32 qpw(u32 a,u32\
    \ b,u32 niv,u32 M,u32 r){\n    for(;b;b>>=1,a=mul(a,a,niv,M)){\n        if(b&1){\n\
    \            r=mul(r,a,niv,M);\n        }\n    }\n    return r;\n}\nconstexpr\
    \ u32 qpw_s(u32 a,u32 b,u32 niv,u32 M,u32 r){\n    return shrk(qpw(a,b,niv,M,r),M);\n\
    }\ninline I256 shrk32(I256 x,I256 M){\n    return _mm256_min_epu32(x,_mm256_sub_epi32(x,M));\n\
    }\ninline I256 dilt32(I256 x,I256 M){\n    return _mm256_min_epu32(x,_mm256_add_epi32(x,M));\n\
    }\ninline I256 Ladd32(I256 x,I256 y,I256){\n    return _mm256_add_epi32(x,y);\n\
    }\ninline I256 Lsub32(I256 x,I256 y,I256 M){\n    return _mm256_add_epi32(_mm256_sub_epi32(x,y),M);\n\
    }\ninline I256 add32(I256 x,I256 y,I256 M){\n    return shrk32(_mm256_add_epi32(x,y),M);\n\
    }\ninline I256 sub32(I256 x,I256 y,I256 M){\n    return dilt32(_mm256_sub_epi32(x,y),M);\n\
    }\ntemplate<int msk>inline I256 neg32_m(I256 x,I256 M){\n    return _mm256_blend_epi32(x,_mm256_sub_epi32(M,x),msk);\n\
    }\ninline I256 reduce(I256 a,I256 b,I256 niv,I256 M){\n    I256 c=_mm256_mul_epu32(a,niv),d=_mm256_mul_epu32(b,niv);\n\
    \    c=_mm256_mul_epu32(c,M),d=_mm256_mul_epu32(d,M);\n    return _mm256_blend_epi32(_mm256_srli_epi64(_mm256_add_epi64(a,c),32),_mm256_add_epi64(b,d),0xaa);\n\
    }\ninline I256 mul(I256 a,I256 b,I256 niv,I256 M){\n    return reduce(_mm256_mul_epu32(a,b),_mm256_mul_epu32(_mm256_srli_epi64(a,32),_mm256_srli_epi64(b,32)),niv,M);\n\
    }\ninline I256 mul_s(I256 a,I256 b,I256 niv,I256 M){\n    return shrk32(mul(a,b,niv,M),M);\n\
    }\ninline I256 mul_bsm(I256 a,I256 b,I256 niv,I256 M){\n    return reduce(_mm256_mul_epu32(a,b),_mm256_mul_epu32(_mm256_srli_epi64(a,32),b),niv,M);\n\
    }\ninline I256 mul_bsmfxd(I256 a,I256 b,I256 bniv,I256 M){\n    I256 cc=_mm256_mul_epu32(a,bniv),dd=_mm256_mul_epu32(_mm256_srli_epi64(a,32),bniv);\n\
    \    I256 c=_mm256_mul_epu32(a,b),d=_mm256_mul_epu32(_mm256_srli_epi64(a,32),b);\n\
    \    cc=_mm256_mul_epu32(cc,M),dd=_mm256_mul_epu32(dd,M);\n    return _mm256_blend_epi32(_mm256_srli_epi64(_mm256_add_epi64(c,cc),32),_mm256_add_epi64(d,dd),0xaa);\n\
    }\ninline I256 mul_bfxd(I256 a,I256 b,I256 bniv,I256 M){\n    I256 cc=_mm256_mul_epu32(a,bniv),dd=_mm256_mul_epu32(_mm256_srli_epi64(a,32),_mm256_srli_epi64(bniv,32));\n\
    \    I256 c=_mm256_mul_epu32(a,b),d=_mm256_mul_epu32(_mm256_srli_epi64(a,32),_mm256_srli_epi64(b,32));\n\
    \    cc=_mm256_mul_epu32(cc,M),dd=_mm256_mul_epu32(dd,M);\n    return _mm256_blend_epi32(_mm256_srli_epi64(_mm256_add_epi64(c,cc),32),_mm256_add_epi64(d,dd),0xaa);\n\
    }\ninline I256 mul_upd_rt(I256 a,I256 bu,I256 M){\n    I256 cc=_mm256_mul_epu32(a,bu),c=_mm256_mul_epu32(a,_mm256_srli_epi64(bu,32));\n\
    \    cc=_mm256_mul_epu32(cc,M);\n    return shrk32(_mm256_srli_epi64(_mm256_add_epi64(c,cc),32),M);\n\
    }\nconstexpr auto _mxlg=26,_lg_itth=6;\nconstexpr auto _itth=idt(1)<<_lg_itth;\n\
    static_assert(_lg_itth%2==0);\nstruct FNTT32_info{\n    u32 mod,mod2,niv,one,r2,r3,img,imgniv,RT1[_mxlg];\n\
    \    alignas(32) std::array<u32,8> rt3[_mxlg-2],rt3i[_mxlg-2],bwbr,bwb,bwbi,rt4[_mxlg-3],rt4niv[_mxlg-3],rt4i[_mxlg-3],rt4iniv[_mxlg-3],pr2,pr4,pr2niv,pr4niv,pr2i,pr2iniv,pr4i,pr4iniv;\n\
    \    constexpr FNTT32_info(const u32 m):mod(m),mod2(m*2),niv([&]{u32 n=2+m;for(int\
    \ i=0;i<4;++i){n*=2+m*n;}return n;}()),one((-m)%m),r2((-u64(m))%m),r3(mul_s(r2,r2,niv,m)),img{},imgniv{},RT1{},rt3{},rt3i{},bwbr{},bwb{},bwbi{},rt4{},rt4niv{},rt4i{},rt4iniv{},pr2{},pr4{},pr2niv{},pr4niv{},pr2i{},pr2iniv{},pr4i{},pr4iniv{}{\n\
    \        const int k=__builtin_ctz(m-1);\n\t\tu32 _g=mul(3,r2,niv,mod);\n    \
    \    for(;;++_g){\n            if(qpw_s(_g,mod>>1,niv,mod,one)!=one){\n      \
    \          break;\n            }\n        }\n\t\t_g=qpw(_g,mod>>k,niv,mod,one);\n\
    \        u32 rt1[_mxlg-1],rt1i[_mxlg-1];\n        rt1[k-2]=_g,rt1i[k-2]=qpw(_g,mod-2,niv,mod,one);\n\
    \        for(int i=k-2;i>0;--i){\n            rt1[i-1]=mul(rt1[i],rt1[i],niv,mod);\n\
    \            rt1i[i-1]=mul(rt1i[i],rt1i[i],niv,mod);\n        }\n        RT1[k-1]=qpw_s(_g,3,niv,mod,one);\n\
    \        for(int i=k-1;i>0;--i){\n\t\t\tRT1[i-1]=mul_s(RT1[i],RT1[i],niv,mod);\n\
    \        }\n        img=rt1[0],imgniv=img*niv;\n        bwbr={one,0,one,0,one};\n\
    \        bwb={rt1[1],0,rt1[0],0,mod-mul_s(rt1[0],rt1[1],niv,mod)};\n        bwbi={rt1i[1],0,rt1i[0],0,mul_s(rt1i[0],rt1i[1],niv,mod)};\n\
    \        u32 pr=one,pri=one;\n        for(int i=0;i<k-2;++i){\n            const\
    \ u32 r=mul_s(pr,rt1[i+1],niv,mod),ri=mul_s(pri,rt1i[i+1],niv,mod);\n        \
    \    const u32 r2=mul_s(r,r,niv,mod),r2i=mul_s(ri,ri,niv,mod);\n            const\
    \ u32 r3=mul_s(r,r2,niv,mod),r3i=mul_s(ri,r2i,niv,mod);\n            rt3[i]={r*niv,r,r2*niv,r2,r3*niv,r3};\n\
    \            rt3i[i]={ri*niv,ri,r2i*niv,r2i,r3i*niv,r3i};\n            pr=mul(pr,rt1i[i+1],niv,mod),pri=mul(pri,rt1[i+1],niv,mod);\n\
    \        }\n        pr=one,pri=one;\n        for(int i=0;i<k-3;++i){\n       \
    \     const u32 r=mul_s(pr,rt1[i+2],niv,mod),ri=mul_s(pri,rt1i[i+2],niv,mod);\n\
    \            rt4[i][0]=rt4i[i][0]=one;\n            for(int j=1;j<8;++j){\n  \
    \              rt4[i][j]=mul_s(rt4[i][j-1],r,niv,mod);\n                rt4i[i][j]=mul_s(rt4i[i][j-1],ri,niv,mod);\n\
    \            }\n            for(int j=0;j<8;++j){\n                rt4niv[i][j]=rt4[i][j]*niv;\n\
    \                rt4iniv[i][j]=rt4i[i][j]*niv;\n            }\n            pr=mul(pr,rt1i[i+2],niv,mod),pri=mul(pri,rt1[i+2],niv,mod);\n\
    \        }\n        pr2={one,one,one,img,one,one,one,img};\n        pr4={one,one,one,one,one,rt1[1],img,mul_s(img,rt1[1],niv,mod)};\n\
    \        const u32 nr2=mod-r2,imgr2=mul_s(img,r2,niv,mod);\n        pr2i={nr2,nr2,nr2,imgr2,nr2,nr2,nr2,imgr2};\n\
    \        pr4i={one,one,one,one,one,rt1i[1],rt1i[0],mul_s(rt1i[0],rt1i[1],niv,mod)};\n\
    \        for(int j=0;j<8;++j){\n            pr2niv[j]=pr2[j]*niv,pr4niv[j]=pr4[j]*niv;\n\
    \            pr2iniv[j]=pr2i[j]*niv,pr4iniv[j]=pr4i[j]*niv;\n        }\n    }\n\
    };\ninline void vector_dif(I256*const f,const idt n,const FNTT32_info*info){\n\
    \    alignas(32) std::array<u32,8> st_1[_mxlg>>1];\n    const I256 Mod=_mm256_set1_epi32(info->mod),Mod2=_mm256_set1_epi32(info->mod2),Niv=_mm256_set1_epi32(info->niv);\n\
    \    const I256 Img=_mm256_set1_epi32(info->img),ImgNiv=_mm256_set1_epi32(info->imgniv),id=_mm256_setr_epi32(0,2,0,4,0,2,0,4);\n\
    \    const int lgn=__builtin_ctzll(n);\n    std::fill(st_1,st_1+(lgn>>1),info->bwb);\n\
    \    const idt nn=n>>(lgn&1),m=std::min(n,_itth),mm=std::min(nn,_itth);\n    //\
    \ I256 rr=_mm256_set1_epi32(info->one);\n    if(nn!=n){\n        for(idt i=0;i<nn;++i){\n\
    \            auto const p0=f+i,p1=f+nn+i;\n            const auto f0=load256(p0),f1=load256(p1);\n\
    \            const auto g0=add32(f0,f1,Mod2),g1=Lsub32(f0,f1,Mod2);\n        \
    \    store256(p0,g0),store256(p1,g1);\n        }\n    }\n    for(idt L=nn>>2;L>0;L>>=2){\n\
    \        for(idt i=0;i<L;++i){\n            auto const p0=f+i,p1=p0+L,p2=p1+L,p3=p2+L;\n\
    \            const auto f1=load256(p1),f3=load256(p3),f2=load256(p2),f0=load256(p0);\n\
    \            const auto g3=mul_bsmfxd(Lsub32(f1,f3,Mod2),Img,ImgNiv,Mod),g1=add32(f1,f3,Mod2);\n\
    \            const auto g0=add32(f0,f2,Mod2),g2=sub32(f0,f2,Mod2);\n         \
    \   const auto h0=add32(g0,g1,Mod2),h1=Lsub32(g0,g1,Mod2);\n            const\
    \ auto h2=Ladd32(g2,g3,Mod2),h3=Lsub32(g2,g3,Mod2);\n            store256(p0,h0),store256(p1,h1),store256(p2,h2),store256(p3,h3);\n\
    \        }\n    }\n    for(idt j=0;j<n;j+=m){\n        int t=((j==0)?std::min(_lg_itth,lgn):__builtin_ctzll(j))&-2,p=(t-2)>>1;\n\
    \        for(idt L=(idt(1)<<t)>>2;L>=_itth;L>>=2,t-=2,--p){\n            auto\
    \ rt=load256(st_1+p);\n            const auto r1=_mm256_permutevar8x32_epi32(rt,id);\n\
    \            const auto r1Niv=_mm256_permutevar8x32_epi32(_mm256_mul_epu32(rt,Niv),id);\n\
    \            rt=mul_upd_rt(rt,load256(info->rt3+__builtin_ctzll(~j>>t)),Mod);\n\
    \            const auto r2=_mm256_shuffle_epi32(r1,_MM_PERM_BBBB),nr3=_mm256_shuffle_epi32(r1,_MM_PERM_DDDD);\n\
    \            const auto r2Niv=_mm256_shuffle_epi32(r1Niv,_MM_PERM_BBBB),nr3Niv=_mm256_shuffle_epi32(r1Niv,_MM_PERM_DDDD);\n\
    \            store256(st_1+p,rt);\n            for(idt i=0;i<L;++i){\n       \
    \         auto const p0=f+i+j,p1=p0+L,p2=p1+L,p3=p2+L;\n                const\
    \ auto f1=load256(p1),f3=load256(p3),f2=load256(p2),f0=load256(p0);\n        \
    \        const auto g1=mul_bsmfxd(f1,r1,r1Niv,Mod),ng3=mul_bsmfxd(f3,nr3,nr3Niv,Mod);\n\
    \                const auto g2=mul_bsmfxd(f2,r2,r2Niv,Mod),g0=shrk32(f0,Mod2);\n\
    \                const auto h3=mul_bsmfxd(Ladd32(g1,ng3,Mod2),Img,ImgNiv,Mod),h1=sub32(g1,ng3,Mod2);\n\
    \                const auto h0=add32(g0,g2,Mod2),h2=sub32(g0,g2,Mod2);\n     \
    \           const auto u0=Ladd32(h0,h1,Mod2),u1=Lsub32(h0,h1,Mod2);\n        \
    \        const auto u2=Ladd32(h2,h3,Mod2),u3=Lsub32(h2,h3,Mod2);\n           \
    \     store256(p0,u0),store256(p1,u1),store256(p2,u2),store256(p3,u3);\n     \
    \       }\n        }\n        I256*const g=f+j;\n        for(idt l=mm,L=mm>>2;L;l=L,L>>=2,t-=2,--p){\n\
    \            auto rt=load256(st_1+p);\n            for(idt i=(j==0?l:0),k=(j+i)>>t;i<m;i+=l,++k){\n\
    \                const auto r1=_mm256_permutevar8x32_epi32(rt,id);\n         \
    \       const auto r2=_mm256_shuffle_epi32(r1,_MM_PERM_BBBB);\n              \
    \  const auto nr3=_mm256_shuffle_epi32(r1,_MM_PERM_DDDD);\n                for(idt\
    \ j=0;j<L;++j){\n                    auto const p0=g+i+j,p1=p0+L,p2=p1+L,p3=p2+L;\n\
    \                    const auto f1=load256(p1),f3=load256(p3),f2=load256(p2),f0=load256(p0);\n\
    \                    const auto g1=mul_bsm(f1,r1,Niv,Mod),ng3=mul_bsm(f3,nr3,Niv,Mod);\n\
    \                    const auto g2=mul_bsm(f2,r2,Niv,Mod),g0=shrk32(f0,Mod2);\n\
    \                    const auto h3=mul_bsmfxd(Ladd32(g1,ng3,Mod2),Img,ImgNiv,Mod),h1=sub32(g1,ng3,Mod2);\n\
    \                    const auto h0=add32(g0,g2,Mod2),h2=sub32(g0,g2,Mod2);\n \
    \                   const auto u0=Ladd32(h0,h1,Mod2),u1=Lsub32(h0,h1,Mod2);\n\
    \                    const auto u2=Ladd32(h2,h3,Mod2),u3=Lsub32(h2,h3,Mod2);\n\
    \                    store256(p0,u0),store256(p1,u1),store256(p2,u2),store256(p3,u3);\n\
    \                }\n                rt=mul_upd_rt(rt,load256(info->rt3+__builtin_ctzll(~k)),Mod);\n\
    \            }\n            store256(st_1+p,rt);\n        }\n        // const\
    \ auto pr2=load256(&info->pr2),pr4=load256(&info->pr4);\n        // const auto\
    \ pr2Niv=load256(&info->pr2niv),pr4Niv=load256(&info->pr4niv);\n        // for(idt\
    \ i=j;i<j+m;++i){\n        //     auto fi=load256(f+i);\n        //     fi=mul(fi,rr,Niv,Mod);\n\
    \        //     rr=shrk32(mul_bfxd(rr,load256(info->rt4+__builtin_ctzll(~i)),load256(info->rt4niv+__builtin_ctzll(~i)),Mod),Mod);\n\
    \        //     fi=mul_bfxd(Ladd32(neg32_m<0xf0>(fi,Mod2),_mm256_permute2x128_si256(fi,fi,1),Mod2),pr4,pr4Niv,Mod);\n\
    \        //     fi=mul_bfxd(Ladd32(neg32_m<0xcc>(fi,Mod2),_mm256_shuffle_epi32(fi,0x4e),Mod2),pr2,pr2Niv,Mod);\n\
    \        //     fi=sub32(_mm256_shuffle_epi32(fi,0xb1),neg32_m<0x55>(fi,Mod2),Mod2);\n\
    \        //     store256(f+i,fi);\n        // }\n    }\n}\ntemplate<bool shrk=false>inline\
    \ void vector_dit(I256*const f,idt n,const FNTT32_info*const info){\n    alignas(32)\
    \ std::array<u32,8> st_1[_mxlg>>1];\n    const I256 Mod=_mm256_set1_epi32(info->mod),Mod2=_mm256_set1_epi32(info->mod2),Niv=_mm256_set1_epi32(info->niv);\n\
    \    const I256 Img=_mm256_set1_epi32(info->img),ImgNiv=_mm256_set1_epi32(info->imgniv),id=_mm256_setr_epi32(0,2,0,4,0,2,0,4);\n\
    \    const int lgn=__builtin_ctzll(n);\n    std::fill(st_1,st_1+(_lg_itth>>1),info->bwbr);\n\
    \    std::fill(st_1+(_lg_itth>>1),st_1+(_mxlg>>1),info->bwbi);\n    const idt\
    \ nn=n>>(lgn&1),mm=std::min(nn,_itth);\n    // I256 rr=_mm256_set1_epi32((info->mod-1)>>(lgn+3));\n\
    \    for(idt j=0;j<n;j+=mm){\n        // const auto pr2=load256(&info->pr2i),pr4=load256(&info->pr4i);\n\
    \        // const auto pr2Niv=load256(&info->pr2iniv),pr4Niv=load256(&info->pr4iniv);\n\
    \        // for(idt i=j;i<j+mm;++i){\n        //     auto fi=load256(f+i);\n \
    \       //     const auto rt=rr;\n        //     rr=shrk32(mul_bfxd(rr,load256(info->rt4i+__builtin_ctzll(~i)),load256(info->rt4iniv+__builtin_ctzll(~i)),Mod),Mod);\n\
    \        //     fi=mul_bfxd(Ladd32(neg32_m<0xaa>(fi,Mod2),_mm256_shuffle_epi32(fi,0xb1),Mod2),pr2,pr2Niv,Mod);\n\
    \        //     fi=mul_bfxd(Ladd32(neg32_m<0xcc>(fi,Mod2),_mm256_shuffle_epi32(fi,0x4e),Mod2),pr4,pr4Niv,Mod);\n\
    \        //     fi=mul(Ladd32(neg32_m<0xf0>(fi,Mod2),_mm256_permute2x128_si256(fi,fi,1),Mod2),rt,Niv,Mod);\n\
    \        //     store256(f+i,fi);\n        // }\n        I256*const g=f+j;\n \
    \       int t=2,p=0;\n        for(idt l=4,L=1;l<=mm;L=l,l<<=2,t+=2,++p){\n   \
    \         auto rt=load256(st_1+p);\n            for(idt i=0,k=j>>t;i<mm;i+=l,++k){\n\
    \                const auto r1=_mm256_permutevar8x32_epi32(rt,id);\n         \
    \       const auto r2=_mm256_shuffle_epi32(r1,_MM_PERM_BBBB);\n              \
    \  const auto r3=_mm256_shuffle_epi32(r1,_MM_PERM_DDDD);\n                for(idt\
    \ j=0;j<L;++j){\n                    auto const p0=g+i+j,p1=p0+L,p2=p1+L,p3=p2+L;\n\
    \                    const auto f0=load256(p0),f1=load256(p1),f2=load256(p2),f3=load256(p3);\n\
    \                    const auto g0=add32(f0,f1,Mod2),g1=sub32(f0,f1,Mod2);\n \
    \                   const auto g2=add32(f2,f3,Mod2),g3=mul_bsmfxd(Lsub32(f3,f2,Mod2),Img,ImgNiv,Mod);\n\
    \                    const auto h0=Ladd32(g0,g2,Mod2),h1=Ladd32(g1,g3,Mod2);\n\
    \                    const auto h2=Lsub32(g0,g2,Mod2),h3=Lsub32(g1,g3,Mod2);\n\
    \                    const auto u0=shrk32(h0,Mod2),u1=mul_bsm(h1,r1,Niv,Mod);\n\
    \                    const auto u2=mul_bsm(h2,r2,Niv,Mod),u3=mul_bsm(h3,r3,Niv,Mod);\n\
    \                    store256(p0,u0),store256(p1,u1),store256(p2,u2),store256(p3,u3);\n\
    \                }\n                rt=mul_upd_rt(rt,load256(info->rt3i+__builtin_ctzll(~k)),Mod);\n\
    \            }\n            store256(st_1+p,rt);\n        }\n        int tt=std::min(__builtin_ctzll(~(j>>_lg_itth))+_lg_itth,lgn);\n\
    \        for(idt L=_itth,l=L<<2;t<=tt;L=l,l<<=2,t+=2,++p){\n            if((j+_itth)==l){\n\
    \                if(shrk && l==n){\n                    for(idt i=0;i<L;++i){\n\
    \                        auto const p0=f+i,p1=p0+L,p2=p1+L,p3=p2+L;\n        \
    \                const auto f2=load256(p2),f3=load256(p3),f0=load256(p0),f1=load256(p1);\n\
    \                        const auto g3=mul_bsmfxd(Lsub32(f3,f2,Mod2),Img,ImgNiv,Mod),g2=add32(f2,f3,Mod2);\n\
    \                        const auto g0=add32(f0,f1,Mod2),g1=sub32(f0,f1,Mod2);\n\
    \                        const auto h0=add32(g0,g2,Mod2),h1=add32(g1,g3,Mod2);\n\
    \                        const auto h2=sub32(g0,g2,Mod2),h3=sub32(g1,g3,Mod2);\n\
    \                        const auto u0=shrk32(h0,Mod),u1=shrk32(h1,Mod);\n   \
    \                     const auto u2=shrk32(h2,Mod),u3=shrk32(h3,Mod);\n      \
    \                  store256(p0,u0),store256(p1,u1),store256(p2,u2),store256(p3,u3);\n\
    \                    }\n                }\n                else{\n           \
    \         for(idt i=0;i<L;++i){\n                        auto const p0=f+i,p1=p0+L,p2=p1+L,p3=p2+L;\n\
    \                        const auto f2=load256(p2),f3=load256(p3),f0=load256(p0),f1=load256(p1);\n\
    \                        const auto g3=mul_bsmfxd(Lsub32(f3,f2,Mod2),Img,ImgNiv,Mod),g2=add32(f2,f3,Mod2);\n\
    \                        const auto g0=add32(f0,f1,Mod2),g1=sub32(f0,f1,Mod2);\n\
    \                        const auto h0=add32(g0,g2,Mod2),h1=add32(g1,g3,Mod2);\n\
    \                        const auto h2=sub32(g0,g2,Mod2),h3=sub32(g1,g3,Mod2);\n\
    \                        store256(p0,h0),store256(p1,h1),store256(p2,h2),store256(p3,h3);\n\
    \                    }\n                }\n            }\n            else{\n\
    \                auto rt=load256(st_1+p);\n                const auto r1=_mm256_permutevar8x32_epi32(rt,id);\n\
    \                const auto r1Niv=_mm256_permutevar8x32_epi32(_mm256_mul_epu32(rt,Niv),id);\n\
    \                rt=mul_upd_rt(rt,load256(info->rt3i+__builtin_ctzll(~j>>t)),Mod);\n\
    \                const auto r2=_mm256_shuffle_epi32(r1,_MM_PERM_BBBB),r3=_mm256_shuffle_epi32(r1,_MM_PERM_DDDD);\n\
    \                const auto r2Niv=_mm256_shuffle_epi32(r1Niv,_MM_PERM_BBBB),r3Niv=_mm256_shuffle_epi32(r1Niv,_MM_PERM_DDDD);\n\
    \                store256(st_1+p,rt);\n                for(idt i=0;i<L;++i){\n\
    \                    auto const p0=f+j+_itth-l+i,p1=p0+L,p2=p1+L,p3=p2+L;\n  \
    \                  const auto f0=load256(p0),f1=load256(p1),f2=load256(p2),f3=load256(p3);\n\
    \                    const auto g0=add32(f0,f1,Mod2),g1=sub32(f0,f1,Mod2);\n \
    \                   const auto g2=add32(f2,f3,Mod2),g3=mul_bsmfxd(Lsub32(f3,f2,Mod2),Img,ImgNiv,Mod);\n\
    \                    const auto h0=Ladd32(g0,g2,Mod2),h1=Ladd32(g1,g3,Mod2);\n\
    \                    const auto h2=Lsub32(g0,g2,Mod2),h3=Lsub32(g1,g3,Mod2);\n\
    \                    const auto u0=shrk32(h0,Mod2),u1=mul_bsmfxd(h1,r1,r1Niv,Mod);\n\
    \                    const auto u2=mul_bsmfxd(h2,r2,r2Niv,Mod),u3=mul_bsmfxd(h3,r3,r3Niv,Mod);\n\
    \                    store256(p0,u0),store256(p1,u1),store256(p2,u2),store256(p3,u3);\n\
    \                }\n            }\n        }\n    }\n    if(shrk && nn==n && n<=_itth){\n\
    \        for(idt i=0;i<n;++i){\n            const auto f0=load256(f+i);\n    \
    \        store256(f+i,shrk32(f0,Mod));\n        }\n    }\n    if(nn!=n){\n   \
    \     for(idt i=0;i<nn;++i){\n            auto const p0=f+i,p1=f+nn+i;\n     \
    \       const auto f0=load256(p0),f1=load256(p1);\n            const auto g0=add32(f0,f1,Mod2),g1=sub32(f0,f1,Mod2);\n\
    \            if constexpr(shrk){\n                const auto h0=shrk32(g0,Mod),h1=shrk32(g1,Mod);\n\
    \                store256(p0,h0),store256(p1,h1);\n            }\n           \
    \ else{\n                store256(p0,g0),store256(p1,g1);\n            }\n   \
    \     }\n    }\n}\n// Returns fx * f[0,8) * g[0,8) (mod x^8 - ww).\n[[gnu::always_inline]]\
    \ inline I256 convolve8(const I256*f,const I256*g,I256 ww,I256 fx,I256 Niv,I256\
    \ Mod,I256 Mod2){\n    const auto raa=load256(f),rbb=load256(g);\n    const auto\
    \ taa=shrk32(raa,Mod2),bb=shrk32(mul_bsm(rbb,fx,Niv,Mod),Mod);\n    const auto\
    \ aw=shrk32(mul_bsm(taa,ww,Niv,Mod),Mod);\n    const auto aa=shrk32(taa,Mod);\n\
    \    const auto awa=_mm256_permute2x128_si256(aa,aw,3);\n    \n    const auto\
    \ b0=_mm256_permute4x64_epi64(bb,0x00),b1=_mm256_shuffle_epi32(b0,_MM_PERM_CDAB);\n\
    \    const auto a0=aa,a1=_mm256_srli_epi64(a0,32);\n    const auto aw7=_mm256_alignr_epi8(aa,awa,12);\n\
    \    auto res00=_mm256_mul_epu32(a0,b0);\n    auto res01=_mm256_mul_epu32(a1,b0);\n\
    \    auto res10=_mm256_mul_epu32(aw7,b1);\n    auto res11=_mm256_mul_epu32(a0,b1);\n\
    \n    const auto b2=_mm256_permute4x64_epi64(bb,0x55),b3=_mm256_shuffle_epi32(b2,_MM_PERM_CDAB);\n\
    \    const auto aw6=_mm256_alignr_epi8(aa,awa,8);\n    const auto aw5=_mm256_alignr_epi8(aa,awa,4);\n\
    \    res00=_mm256_add_epi64(res00,_mm256_mul_epu32(aw6,b2));\n    res01=_mm256_add_epi64(res01,_mm256_mul_epu32(aw7,b2));\n\
    \    res10=_mm256_add_epi64(res10,_mm256_mul_epu32(aw5,b3));\n    res11=_mm256_add_epi64(res11,_mm256_mul_epu32(aw6,b3));\n\
    \n    const auto b4=_mm256_permute4x64_epi64(bb,0xaa),b5=_mm256_shuffle_epi32(b4,_MM_PERM_CDAB);\n\
    \    const auto aw3=_mm256_alignr_epi8(awa,aw,12);\n    res00=_mm256_add_epi64(res00,_mm256_mul_epu32(awa,b4));\n\
    \    res01=_mm256_add_epi64(res01,_mm256_mul_epu32(aw5,b4));\n    res10=_mm256_add_epi64(res10,_mm256_mul_epu32(aw3,b5));\n\
    \    res11=_mm256_add_epi64(res11,_mm256_mul_epu32(awa,b5));\n\n    const auto\
    \ b6=_mm256_permute4x64_epi64(bb,0xff),b7=_mm256_shuffle_epi32(b6,_MM_PERM_CDAB);\n\
    \    const auto aw2=_mm256_alignr_epi8(awa,aw,8);\n    const auto aw1=_mm256_alignr_epi8(awa,aw,4);\n\
    \    res00=_mm256_add_epi64(res00,_mm256_mul_epu32(aw2,b6));\n    res01=_mm256_add_epi64(res01,_mm256_mul_epu32(aw3,b6));\n\
    \    res10=_mm256_add_epi64(res10,_mm256_mul_epu32(aw1,b7));\n    res11=_mm256_add_epi64(res11,_mm256_mul_epu32(aw2,b7));\n\
    \n    res00=_mm256_add_epi64(res00,res10);\n    res01=_mm256_add_epi64(res01,res11);\n\
    \n    return shrk32(reduce(res00,res01,Niv,Mod),Mod2);\n}\ninline void vector_convolution_direct(I256*f,const\
    \ I256*g,idt lm,const FNTT32_info*const info){\n    u32 RR=info->one;\n    const\
    \ auto mod=info->mod,niv=info->niv;\n    const auto Fx=_mm256_set1_epi32(mul_s((mod-((mod-1)>>(__builtin_ctzll(lm)))),info->r3,niv,mod));\n\
    \    const auto Niv=_mm256_set1_epi32(niv),Mod=_mm256_set1_epi32(mod),Mod2=_mm256_set1_epi32(info->mod2);\n\
    \    for(idt i=0;i<lm;++i){\n        store256(f+i,convolve8(f+i,g+i,_mm256_set1_epi32(RR),Fx,Niv,Mod,Mod2));\n\
    \        RR=mul(RR,info->RT1[__builtin_ctzll(~i)],niv,mod);\n    }\n}\ninline\
    \ void vector_convolution_accumulate(I256*const result,const I256*const f,\n \
    \                                         const I256*const g,idt lm,\n       \
    \                                   const FNTT32_info*const info){\n    u32 RR=info->one;\n\
    \    const auto mod=info->mod,niv=info->niv;\n    const auto Fx=_mm256_set1_epi32(mul_s((mod-((mod-1)>>(__builtin_ctzll(lm)))),info->r3,niv,mod));\n\
    \    const auto Niv=_mm256_set1_epi32(niv),Mod=_mm256_set1_epi32(mod),Mod2=_mm256_set1_epi32(info->mod2);\n\
    \    for(idt i=0;i<lm;++i){\n        const auto product=convolve8(f+i,g+i,_mm256_set1_epi32(RR),Fx,Niv,Mod,Mod2);\n\
    \        store256(result+i,add32(load256(result+i),product,Mod2));\n        RR=mul(RR,info->RT1[__builtin_ctzll(~i)],niv,mod);\n\
    \    }\n}\n\n}  // namespace fast998_v2\n}  // namespace internal\n}  // namespace\
    \ fps\n}  // namespace m1une\n\n#endif  // M1UNE_FPS_HAS_X86_SIMD\n\n\n#line 26\
    \ \"math/fps/convolution.hpp\"\n#ifdef M1UNE_FPS_HAS_X86_SIMD\n#pragma GCC pop_options\n\
    #endif\n\n#line 1 \"math/modint.hpp\"\n\n\n\n#line 7 \"math/modint.hpp\"\n#include\
    \ <iostream>\n#line 10 \"math/modint.hpp\"\n\nnamespace m1une {\nnamespace math\
    \ {\nnamespace modint_detail {\n\n// Some standard libraries exclude the 128-bit\
    \ extension in strict C++ mode.\ntemplate <class T>\nconcept IntegerInput = std::is_integral_v<T>\
    \ || std::is_same_v<T, __int128_t>\n                    || std::is_same_v<T, __uint128_t>;\n\
    \ntemplate <IntegerInput T>\nconstexpr uint32_t normalize(T value, uint32_t mod)\
    \ noexcept {\n    if constexpr (std::is_signed_v<T> || std::is_same_v<T, __int128_t>)\
    \ {\n        using Wide = std::conditional_t<(sizeof(T) > sizeof(int64_t)), T,\
    \ int64_t>;\n        Wide x = static_cast<Wide>(value) % static_cast<Wide>(mod);\n\
    \        if (x < 0) x += mod;\n        return static_cast<uint32_t>(x);\n    }\
    \ else {\n        return static_cast<uint32_t>(value % mod);\n    }\n}\n\n}  //\
    \ namespace modint_detail\n\ntemplate <uint32_t Modulus>\nstruct ModInt {\n  \
    \  static_assert(0 < Modulus, \"Modulus must be positive\");\n\n   private:\n\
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
    \ math\n}  // namespace m1une\n\n\n#line 31 \"math/fps/convolution.hpp\"\n\nnamespace\
    \ m1une {\nnamespace fps {\n\nnamespace internal {\n\ntemplate <class Mint, class\
    \ = void>\nstruct has_static_modulus : std::false_type {};\n\ntemplate <class\
    \ Mint>\nstruct has_static_modulus<\n    Mint, std::void_t<decltype(std::integral_constant<uint32_t,\
    \ Mint::mod()>{})>>\n    : std::true_type {};\n\nconstexpr uint32_t primitive_root_constexpr(uint32_t\
    \ mod) {\n    if (mod == 2) return 1;\n    if (mod == 167772161) return 3;\n \
    \   if (mod == 469762049) return 3;\n    if (mod == 754974721) return 11;\n  \
    \  if (mod == 998244353) return 3;\n    if (mod == 1224736769) return 3;\n\n \
    \   uint32_t divisors[32] = {};\n    int count = 0;\n    uint32_t x = mod - 1;\n\
    \    for (uint32_t p = 2; uint64_t(p) * p <= x; p++) {\n        if (x % p != 0)\
    \ continue;\n        divisors[count++] = p;\n        while (x % p == 0) x /= p;\n\
    \    }\n    if (x > 1) divisors[count++] = x;\n\n    for (uint32_t g = 2;; g++)\
    \ {\n        bool ok = true;\n        for (int i = 0; i < count; i++) {\n    \
    \        uint64_t value = 1;\n            uint64_t base = g;\n            uint32_t\
    \ exponent = (mod - 1) / divisors[i];\n            while (exponent > 0) {\n  \
    \              if (exponent & 1) value = value * base % mod;\n               \
    \ base = base * base % mod;\n                exponent >>= 1;\n            }\n\
    \            if (value == 1) {\n                ok = false;\n                break;\n\
    \            }\n        }\n        if (ok) return g;\n    }\n}\n\nconstexpr int\
    \ two_adic_order(uint32_t x) {\n    int result = 0;\n    while ((x & 1) == 0)\
    \ {\n        x >>= 1;\n        result++;\n    }\n    return result;\n}\n\ntemplate\
    \ <class Mint>\nstruct NttRoots {\n    static constexpr int max_base = two_adic_order(Mint::mod()\
    \ - 1);\n    std::array<Mint, max_base + 1> root;\n    std::array<Mint, max_base\
    \ + 1> inverse_root;\n    std::array<Mint, max_base> rate;\n    std::array<Mint,\
    \ max_base> inverse_rate;\n    std::array<Mint, max_base> rate_radix4;\n    std::array<Mint,\
    \ max_base> inverse_rate_radix4;\n\n    NttRoots() {\n        constexpr uint32_t\
    \ primitive_root = primitive_root_constexpr(Mint::mod());\n        for (int level\
    \ = 1; level <= max_base; level++) {\n            root[level] = Mint(primitive_root).pow((Mint::mod()\
    \ - 1) >> level);\n            inverse_root[level] = root[level].inv();\n    \
    \    }\n        Mint product = 1;\n        Mint inverse_product = 1;\n       \
    \ for (int i = 0; i + 1 < max_base; i++) {\n            rate[i] = root[i + 2]\
    \ * product;\n            inverse_rate[i] = inverse_root[i + 2] * inverse_product;\n\
    \            product *= inverse_root[i + 2];\n            inverse_product *= root[i\
    \ + 2];\n        }\n        product = 1;\n        inverse_product = 1;\n     \
    \   for (int i = 0; i + 2 < max_base; i++) {\n            rate_radix4[i] = root[i\
    \ + 3] * product;\n            inverse_rate_radix4[i] = inverse_root[i + 3] *\
    \ inverse_product;\n            product *= inverse_root[i + 3];\n            inverse_product\
    \ *= root[i + 3];\n        }\n    }\n};\n\ntemplate <class Mint>\nconst NttRoots<Mint>&\
    \ ntt_roots() {\n    static const NttRoots<Mint> roots;\n    return roots;\n}\n\
    \ntemplate <class Mint>\nvoid ntt(std::vector<Mint>& a, bool inverse, bool normalize\
    \ = true) {\n    const int n = int(a.size());\n    assert(n > 0 && (n & (n - 1))\
    \ == 0);\n    assert((Mint::mod() - 1) % uint32_t(n) == 0);\n\n    const auto&\
    \ roots = ntt_roots<Mint>();\n    const int height = two_adic_order(uint32_t(n));\n\
    \    if (!inverse) {\n        int phase = 0;\n        while (phase < height) {\n\
    \            if (height - phase == 1) {\n                const int width = 1 <<\
    \ (height - phase - 1);\n                Mint twiddle = 1;\n                for\
    \ (int block = 0; block < (1 << phase); block++) {\n                    const\
    \ int offset = block << (height - phase);\n                    for (int i = 0;\
    \ i < width; i++) {\n                        const Mint left = a[offset + i];\n\
    \                        const Mint right = a[offset + i + width] * twiddle;\n\
    \                        a[offset + i] = left + right;\n                     \
    \   a[offset + i + width] = left - right;\n                    }\n           \
    \         if (block + 1 != (1 << phase))\n                        twiddle *= roots.rate[__builtin_ctz(~uint32_t(block))];\n\
    \                }\n                phase++;\n                continue;\n    \
    \        }\n\n            const int width = 1 << (height - phase - 2);\n     \
    \       Mint twiddle = 1;\n            const Mint imaginary = roots.root[2];\n\
    \            for (int block = 0; block < (1 << phase); block++) {\n          \
    \      const Mint twiddle2 = twiddle * twiddle;\n                const Mint twiddle3\
    \ = twiddle2 * twiddle;\n                const int offset = block << (height -\
    \ phase);\n                for (int i = 0; i < width; i++) {\n               \
    \     const uint64_t mod2 = uint64_t(Mint::mod()) * Mint::mod();\n           \
    \         const uint64_t a0 = a[offset + i].val();\n                    const\
    \ uint64_t a1 = uint64_t(a[offset + i + width].val()) * twiddle.val();\n     \
    \               const uint64_t a2 =\n                        uint64_t(a[offset\
    \ + i + 2 * width].val()) * twiddle2.val();\n                    const uint64_t\
    \ a3 =\n                        uint64_t(a[offset + i + 3 * width].val()) * twiddle3.val();\n\
    \                    const uint64_t a1na3i =\n                        uint64_t(Mint(a1\
    \ + mod2 - a3).val()) * imaginary.val();\n                    const uint64_t negative_a2\
    \ = mod2 - a2;\n                    a[offset + i] = Mint(a0 + a2 + a1 + a3);\n\
    \                    a[offset + i + width] = Mint(a0 + a2 + 2 * mod2 - a1 - a3);\n\
    \                    a[offset + i + 2 * width] = Mint(a0 + negative_a2 + a1na3i);\n\
    \                    a[offset + i + 3 * width] = Mint(a0 + negative_a2 + mod2\
    \ - a1na3i);\n                }\n                if (block + 1 != (1 << phase))\n\
    \                    twiddle *= roots.rate_radix4[__builtin_ctz(~uint32_t(block))];\n\
    \            }\n            phase += 2;\n        }\n    } else {\n        int\
    \ phase = height;\n        while (phase > 0) {\n            if (phase == 1) {\n\
    \                const int width = 1 << (height - phase);\n                Mint\
    \ twiddle = 1;\n                for (int block = 0; block < (1 << (phase - 1));\
    \ block++) {\n                    const int offset = block << (height - phase\
    \ + 1);\n                    for (int i = 0; i < width; i++) {\n             \
    \           const Mint left = a[offset + i];\n                        const Mint\
    \ right = a[offset + i + width];\n                        a[offset + i] = left\
    \ + right;\n                        a[offset + i + width] = (left - right) * twiddle;\n\
    \                    }\n                    if (block + 1 != (1 << (phase - 1)))\n\
    \                        twiddle *= roots.inverse_rate[__builtin_ctz(~uint32_t(block))];\n\
    \                }\n                phase--;\n                continue;\n    \
    \        }\n\n            const int width = 1 << (height - phase);\n         \
    \   Mint twiddle = 1;\n            const Mint inverse_imaginary = roots.inverse_root[2];\n\
    \            for (int block = 0; block < (1 << (phase - 2)); block++) {\n    \
    \            const Mint twiddle2 = twiddle * twiddle;\n                const Mint\
    \ twiddle3 = twiddle2 * twiddle;\n                const int offset = block <<\
    \ (height - phase + 2);\n                for (int i = 0; i < width; i++) {\n \
    \                   const uint64_t a0 = a[offset + i].val();\n               \
    \     const uint64_t a1 = a[offset + i + width].val();\n                    const\
    \ uint64_t a2 = a[offset + i + 2 * width].val();\n                    const uint64_t\
    \ a3 = a[offset + i + 3 * width].val();\n                    const uint64_t a2na3i\
    \ =\n                        uint64_t(Mint((Mint::mod() + a2 - a3) * inverse_imaginary.val()).val());\n\
    \                    a[offset + i] = Mint(a0 + a1 + a2 + a3);\n              \
    \      a[offset + i + width] =\n                        Mint((a0 + Mint::mod()\
    \ - a1 + a2na3i) * twiddle.val());\n                    a[offset + i + 2 * width]\
    \ = Mint(\n                        (a0 + a1 + 2ULL * Mint::mod() - a2 - a3) *\
    \ twiddle2.val());\n                    a[offset + i + 3 * width] = Mint(\n  \
    \                      (a0 + Mint::mod() - a1 + Mint::mod() - a2na3i) * twiddle3.val());\n\
    \                }\n                if (block + 1 != (1 << (phase - 2)))\n   \
    \                 twiddle *= roots.inverse_rate_radix4[__builtin_ctz(~uint32_t(block))];\n\
    \            }\n            phase -= 2;\n        }\n        if (normalize) {\n\
    \            const Mint inverse_n = Mint(n).inv();\n            for (Mint& value\
    \ : a) value *= inverse_n;\n        }\n    }\n}\n\n#ifdef M1UNE_FPS_HAS_X86_SIMD\n\
    \n#pragma GCC push_options\n_Pragma(\"GCC target(\\\"avx2,bmi\\\")\")\n\ntemplate\
    \ <class Mint>\n__attribute__((target(\"avx2,bmi\"), hot))\nstd::vector<Mint>\
    \ convolution_998244353_simd(const std::vector<Mint>& a,\n                   \
    \                          const std::vector<Mint>& b) {\n    const int result_size\
    \ = int(a.size() + b.size() - 1);\n    int n = 1;\n    while (n < result_size)\
    \ n <<= 1;\n    const bool squaring = &a == &b;\n    auto* transformed_a = static_cast<uint32_t*>(\n\
    \        ::operator new[](sizeof(uint32_t) * n, std::align_val_t(32)));\n    auto*\
    \ transformed_b = squaring\n                              ? transformed_a\n  \
    \                            : static_cast<uint32_t*>(::operator new[](\n    \
    \                                sizeof(uint32_t) * n, std::align_val_t(32)));\n\
    \    if constexpr (std::is_same_v<Mint, math::ModInt<998244353>>) {\n        static_assert(sizeof(Mint)\
    \ == sizeof(uint32_t) && std::is_trivially_copyable_v<Mint>);\n        std::memcpy(transformed_a,\
    \ a.data(), sizeof(uint32_t) * a.size());\n        if (!squaring)\n          \
    \  std::memcpy(transformed_b, b.data(), sizeof(uint32_t) * b.size());\n    } else\
    \ {\n        for (int i = 0; i < int(a.size()); i++) transformed_a[i] = a[i].val();\n\
    \        if (!squaring)\n            for (int i = 0; i < int(b.size()); i++) transformed_b[i]\
    \ = b[i].val();\n    }\n    std::memset(transformed_a + a.size(), 0, sizeof(uint32_t)\
    \ * (n - a.size()));\n    if (!squaring)\n        std::memset(transformed_b +\
    \ b.size(), 0, sizeof(uint32_t) * (n - b.size()));\n\n    static constexpr fast998_v2::FNTT32_info\
    \ transform(998244353);\n    const std::size_t vector_size = std::size_t(n) >>\
    \ 3;\n    fast998_v2::vector_dif(reinterpret_cast<__m256i*>(transformed_a), vector_size,\
    \ &transform);\n    if (!squaring)\n        fast998_v2::vector_dif(reinterpret_cast<__m256i*>(transformed_b),\
    \ vector_size,\n                              &transform);\n    fast998_v2::vector_convolution_direct(\n\
    \        reinterpret_cast<__m256i*>(transformed_a),\n        reinterpret_cast<const\
    \ __m256i*>(transformed_b), vector_size, &transform);\n    fast998_v2::vector_dit<true>(reinterpret_cast<__m256i*>(transformed_a),\
    \ vector_size,\n                                 &transform);\n\n    std::vector<Mint>\
    \ result(result_size);\n    for (int j = 0; j < result_size; j++) result[j] =\
    \ Mint::raw(transformed_a[j]);\n    ::operator delete[](transformed_a, std::align_val_t(32));\n\
    \    if (!squaring) ::operator delete[](transformed_b, std::align_val_t(32));\n\
    \    return result;\n}\n\n#pragma GCC pop_options\n\n#endif\n\n}  // namespace\
    \ internal\n\ntemplate <class Mint>\nstd::vector<Mint> convolution_naive(const\
    \ std::vector<Mint>& a, const std::vector<Mint>& b) {\n    if (a.empty() || b.empty())\
    \ return {};\n    std::vector<Mint> result(a.size() + b.size() - 1);\n    if (a.size()\
    \ < b.size()) {\n        for (int i = 0; i < int(a.size()); i++) {\n         \
    \   for (int j = 0; j < int(b.size()); j++) result[i + j] += a[i] * b[j];\n  \
    \      }\n    } else {\n        for (int j = 0; j < int(b.size()); j++) {\n  \
    \          for (int i = 0; i < int(a.size()); i++) result[i + j] += a[i] * b[j];\n\
    \        }\n    }\n    return result;\n}\n\ntemplate <class Mint>\nstd::vector<Mint>\
    \ convolution_ntt(const std::vector<Mint>& a, const std::vector<Mint>& b) {\n\
    \    const int result_size = int(a.size() + b.size() - 1);\n    int n = 1;\n \
    \   while (n < result_size) n <<= 1;\n    assert((Mint::mod() - 1) % uint32_t(n)\
    \ == 0);\n\n#ifdef M1UNE_FPS_HAS_X86_SIMD\n    if constexpr (Mint::mod() == 998244353)\
    \ {\n        if (n >= 64 && __builtin_cpu_supports(\"avx2\"))\n            return\
    \ internal::convolution_998244353_simd(a, b);\n    }\n#endif\n\n    // Allocate\
    \ the padded buffers directly.  Constructing from the inputs and\n    // then\
    \ resizing used to allocate and copy both large operands twice.\n    const bool\
    \ squaring = &a == &b;\n    std::vector<Mint> fa(n);\n    std::copy(a.begin(),\
    \ a.end(), fa.begin());\n    internal::ntt(fa, false);\n    const Mint inverse_n\
    \ = Mint(n).inv();\n    if (squaring) {\n        for (int i = 0; i < n; i++) fa[i]\
    \ *= fa[i] * inverse_n;\n    } else {\n        std::vector<Mint> fb(n);\n    \
    \    std::copy(b.begin(), b.end(), fb.begin());\n        internal::ntt(fb, false);\n\
    \        for (int i = 0; i < n; i++) fa[i] *= fb[i] * inverse_n;\n    }\n    internal::ntt(fa,\
    \ true, false);\n    fa.resize(result_size);\n    return fa;\n}\n\nnamespace internal\
    \ {\n\ntemplate <class Mint>\nstd::vector<Mint> convolution_998244353_blocked_scalar(const\
    \ std::vector<Mint>& a,\n                                                    \
    \   const std::vector<Mint>& b,\n                                            \
    \           int transform_size) {\n    assert(Mint::mod() == 998244353);\n   \
    \ assert(transform_size >= 2 && (transform_size & (transform_size - 1)) == 0);\n\
    \    assert((Mint::mod() - 1) % uint32_t(transform_size) == 0);\n\n    const int\
    \ block_size = transform_size / 2;\n    const int a_blocks = int((a.size() + block_size\
    \ - 1) / block_size);\n    const int b_blocks = int((b.size() + block_size - 1)\
    \ / block_size);\n\n    auto transform_blocks = [&](const std::vector<Mint>& values,\
    \ int block_count) {\n        std::vector<std::vector<Mint>> blocks;\n       \
    \ blocks.reserve(block_count);\n        for (int block = 0; block < block_count;\
    \ block++) {\n            const int begin = block * block_size;\n            const\
    \ int count = std::min(block_size, int(values.size()) - begin);\n            std::vector<Mint>\
    \ transformed(transform_size);\n            std::copy_n(values.begin() + begin,\
    \ count, transformed.begin());\n            ntt(transformed, false);\n       \
    \     blocks.emplace_back(std::move(transformed));\n        }\n        return\
    \ blocks;\n    };\n\n    std::vector<std::vector<Mint>> transformed_a = transform_blocks(a,\
    \ a_blocks);\n    std::vector<std::vector<Mint>> transformed_b = transform_blocks(b,\
    \ b_blocks);\n    const int result_size = int(a.size() + b.size() - 1);\n    std::vector<Mint>\
    \ result(result_size);\n    std::vector<Mint> transformed_result(transform_size);\n\
    \    for (int diagonal = 0; diagonal < a_blocks + b_blocks - 1; diagonal++) {\n\
    \        std::fill(transformed_result.begin(), transformed_result.end(), Mint(0));\n\
    \        const int first_a = std::max(0, diagonal - (b_blocks - 1));\n       \
    \ const int last_a = std::min(a_blocks - 1, diagonal);\n        for (int a_block\
    \ = first_a; a_block <= last_a; a_block++) {\n            const int b_block =\
    \ diagonal - a_block;\n            for (int i = 0; i < transform_size; i++)\n\
    \                transformed_result[i] +=\n                    transformed_a[a_block][i]\
    \ * transformed_b[b_block][i];\n        }\n        ntt(transformed_result, true);\n\
    \n        const int output_offset = diagonal * block_size;\n        const int\
    \ output_count = std::min(transform_size, result_size - output_offset);\n    \
    \    for (int i = 0; i < output_count; i++)\n            result[output_offset\
    \ + i] += transformed_result[i];\n    }\n    return result;\n}\n\n#ifdef M1UNE_FPS_HAS_X86_SIMD\n\
    \nclass AlignedUint32Buffer {\n   private:\n    uint32_t* data_;\n\n   public:\n\
    \    explicit AlignedUint32Buffer(std::size_t size)\n        : data_(static_cast<uint32_t*>(\n\
    \              ::operator new[](sizeof(uint32_t) * size, std::align_val_t(32))))\
    \ {}\n\n    AlignedUint32Buffer(const AlignedUint32Buffer&) = delete;\n    AlignedUint32Buffer&\
    \ operator=(const AlignedUint32Buffer&) = delete;\n\n    AlignedUint32Buffer(AlignedUint32Buffer&&\
    \ other) noexcept : data_(other.data_) {\n        other.data_ = nullptr;\n   \
    \ }\n\n    AlignedUint32Buffer& operator=(AlignedUint32Buffer&& other) noexcept\
    \ {\n        if (this == &other) return *this;\n        ::operator delete[](data_,\
    \ std::align_val_t(32));\n        data_ = other.data_;\n        other.data_ =\
    \ nullptr;\n        return *this;\n    }\n\n    ~AlignedUint32Buffer() {\n   \
    \     ::operator delete[](data_, std::align_val_t(32));\n    }\n\n    uint32_t*\
    \ data() {\n        return data_;\n    }\n\n    const uint32_t* data() const {\n\
    \        return data_;\n    }\n};\n\ntemplate <class Mint>\n__attribute__((target(\"\
    avx2,bmi\"), hot))\nstd::vector<Mint> convolution_998244353_blocked_simd(const\
    \ std::vector<Mint>& a,\n                                                    \
    \ const std::vector<Mint>& b,\n                                              \
    \       int transform_size) {\n    assert(Mint::mod() == 998244353);\n    assert(transform_size\
    \ >= 64 && (transform_size & (transform_size - 1)) == 0);\n    assert((Mint::mod()\
    \ - 1) % uint32_t(transform_size) == 0);\n\n    const int block_size = transform_size\
    \ / 2;\n    const int a_blocks = int((a.size() + block_size - 1) / block_size);\n\
    \    const int b_blocks = int((b.size() + block_size - 1) / block_size);\n   \
    \ static constexpr fast998_v2::FNTT32_info transform(998244353);\n    const std::size_t\
    \ vector_size = std::size_t(transform_size) / 8;\n\n    auto transform_blocks\
    \ = [&](const std::vector<Mint>& values, int block_count) {\n        std::vector<AlignedUint32Buffer>\
    \ blocks;\n        blocks.reserve(block_count);\n        for (int block = 0; block\
    \ < block_count; block++) {\n            const int begin = block * block_size;\n\
    \            const int count = std::min(block_size, int(values.size()) - begin);\n\
    \            AlignedUint32Buffer transformed(transform_size);\n            if\
    \ constexpr (std::is_same_v<Mint, math::ModInt<998244353>>) {\n              \
    \  static_assert(sizeof(Mint) == sizeof(uint32_t) &&\n                       \
    \       std::is_trivially_copyable_v<Mint>);\n                std::memcpy(transformed.data(),\
    \ values.data() + begin,\n                            sizeof(uint32_t) * count);\n\
    \            } else {\n                for (int i = 0; i < count; i++)\n     \
    \               transformed.data()[i] = values[begin + i].val();\n           \
    \ }\n            std::memset(transformed.data() + count, 0,\n                \
    \        sizeof(uint32_t) * (transform_size - count));\n            fast998_v2::vector_dif(reinterpret_cast<__m256i*>(transformed.data()),\n\
    \                                   vector_size, &transform);\n            blocks.emplace_back(std::move(transformed));\n\
    \        }\n        return blocks;\n    };\n\n    std::vector<AlignedUint32Buffer>\
    \ transformed_a = transform_blocks(a, a_blocks);\n    std::vector<AlignedUint32Buffer>\
    \ transformed_b = transform_blocks(b, b_blocks);\n    const int result_size =\
    \ int(a.size() + b.size() - 1);\n    std::vector<Mint> result(result_size);\n\
    \    AlignedUint32Buffer transformed_result(transform_size);\n    for (int diagonal\
    \ = 0; diagonal < a_blocks + b_blocks - 1; diagonal++) {\n        std::memset(transformed_result.data(),\
    \ 0, sizeof(uint32_t) * transform_size);\n        const int first_a = std::max(0,\
    \ diagonal - (b_blocks - 1));\n        const int last_a = std::min(a_blocks -\
    \ 1, diagonal);\n        for (int a_block = first_a; a_block <= last_a; a_block++)\
    \ {\n            const int b_block = diagonal - a_block;\n            fast998_v2::vector_convolution_accumulate(\n\
    \                reinterpret_cast<__m256i*>(transformed_result.data()),\n    \
    \            reinterpret_cast<const __m256i*>(transformed_a[a_block].data()),\n\
    \                reinterpret_cast<const __m256i*>(transformed_b[b_block].data()),\n\
    \                vector_size, &transform);\n        }\n        fast998_v2::vector_dit<true>(\n\
    \            reinterpret_cast<__m256i*>(transformed_result.data()), vector_size,\n\
    \            &transform);\n\n        const int output_offset = diagonal * block_size;\n\
    \        const int output_count = std::min(transform_size, result_size - output_offset);\n\
    \        for (int i = 0; i < output_count; i++) {\n            uint32_t value\
    \ = result[output_offset + i].val() + transformed_result.data()[i];\n        \
    \    if (value >= Mint::mod()) value -= Mint::mod();\n            result[output_offset\
    \ + i] = Mint::raw(value);\n        }\n    }\n    return result;\n}\n\n#endif\n\
    \ntemplate <class Mint>\nstd::vector<Mint> convolution_998244353_blocked(const\
    \ std::vector<Mint>& a,\n                                                const\
    \ std::vector<Mint>& b,\n                                                int transform_size\
    \ = 1 << 23) {\n#ifdef M1UNE_FPS_HAS_X86_SIMD\n    if (transform_size >= 64 &&\
    \ __builtin_cpu_supports(\"avx2\"))\n        return convolution_998244353_blocked_simd(a,\
    \ b, transform_size);\n#endif\n    return convolution_998244353_blocked_scalar(a,\
    \ b, transform_size);\n}\n\n}  // namespace internal\n\ntemplate <class Mint>\n\
    std::vector<Mint> convolution(const std::vector<Mint>& a, const std::vector<Mint>&\
    \ b) {\n    if (a.empty() || b.empty()) return {};\n    if (std::min(a.size(),\
    \ b.size()) <= 32) return convolution_naive(a, b);\n\n    const int result_size\
    \ = int(a.size() + b.size() - 1);\n    int n = 1;\n    while (n < result_size)\
    \ n <<= 1;\n    if constexpr (internal::has_static_modulus<Mint>::value) {\n \
    \       if constexpr (Mint::mod() == 998244353) {\n            if (n > (1 << 23))\n\
    \                return internal::convolution_998244353_blocked(a, b);\n     \
    \   }\n        if ((Mint::mod() - 1) % uint32_t(n) == 0) return convolution_ntt(a,\
    \ b);\n    }\n\n    using Mint1 = math::ModInt<167772161>;\n    using Mint2 =\
    \ math::ModInt<469762049>;\n    using Mint3 = math::ModInt<754974721>;\n    assert(n\
    \ <= (1 << 24));\n\n    [[maybe_unused]] const unsigned __int128 coefficient_bound\
    \ =\n        static_cast<unsigned __int128>(std::min(a.size(), b.size())) * (Mint::mod()\
    \ - 1) *\n        (Mint::mod() - 1);\n    [[maybe_unused]] const unsigned __int128\
    \ crt_modulus =\n        static_cast<unsigned __int128>(Mint1::mod()) * Mint2::mod()\
    \ * Mint3::mod();\n    assert(coefficient_bound < crt_modulus);\n\n    auto converted_convolution\
    \ = [&]<class OtherMint>() {\n        std::vector<OtherMint> converted_a(a.size());\n\
    \        std::vector<OtherMint> converted_b(b.size());\n        for (int i = 0;\
    \ i < int(a.size()); i++) converted_a[i] = OtherMint(a[i].val());\n        for\
    \ (int i = 0; i < int(b.size()); i++) converted_b[i] = OtherMint(b[i].val());\n\
    \        return convolution_ntt(converted_a, converted_b);\n    };\n    std::vector<Mint1>\
    \ c1 = converted_convolution.template operator()<Mint1>();\n    std::vector<Mint2>\
    \ c2 = converted_convolution.template operator()<Mint2>();\n    std::vector<Mint3>\
    \ c3 = converted_convolution.template operator()<Mint3>();\n    static const uint64_t\
    \ inverse_mod1_mod2 = Mint2(Mint1::mod()).inv().val();\n    static const uint64_t\
    \ mod1_mod3 = Mint1::mod() % Mint3::mod();\n    static const uint64_t mod1_mod2_mod3\
    \ =\n        mod1_mod3 * (Mint2::mod() % Mint3::mod()) % Mint3::mod();\n    static\
    \ const uint64_t inverse_mod1_mod2_mod3 = Mint3(uint32_t(mod1_mod2_mod3)).inv().val();\n\
    \n    const uint64_t target_mod = Mint::mod();\n    const uint64_t mod1_target\
    \ = Mint1::mod() % target_mod;\n    const uint64_t mod1_mod2_target = mod1_target\
    \ * (Mint2::mod() % target_mod) % target_mod;\n    std::vector<Mint> result(result_size);\n\
    \    for (int i = 0; i < result_size; i++) {\n        const uint64_t r1 = c1[i].val();\n\
    \        const uint64_t r2 = c2[i].val();\n        const uint64_t r3 = c3[i].val();\n\
    \        const uint64_t first =\n            (r2 + Mint2::mod() - r1 % Mint2::mod())\
    \ % Mint2::mod() * inverse_mod1_mod2 %\n            Mint2::mod();\n        const\
    \ uint64_t combined_mod3 =\n            (r1 % Mint3::mod() + mod1_mod3 * (first\
    \ % Mint3::mod())) % Mint3::mod();\n        const uint64_t second =\n        \
    \    (r3 + Mint3::mod() - combined_mod3) % Mint3::mod() * inverse_mod1_mod2_mod3\
    \ %\n            Mint3::mod();\n\n        uint64_t value = r1 % target_mod;\n\
    \        value = (value + mod1_target * (first % target_mod)) % target_mod;\n\
    \        value = (value + mod1_mod2_target * (second % target_mod)) % target_mod;\n\
    \        result[i] = Mint::raw(uint32_t(value));\n    }\n    return result;\n\
    }\n\n}  // namespace fps\n}  // namespace m1une\n\n#ifdef M1UNE_FPS_HAS_X86_SIMD\n\
    #undef M1UNE_FPS_HAS_X86_SIMD\n#endif\n\n\n#line 1 \"utilities/fast_io.hpp\"\n\
    \n\n\n#line 6 \"utilities/fast_io.hpp\"\n#include <cerrno>\n#include <charconv>\n\
    #line 10 \"utilities/fast_io.hpp\"\n#include <cstdlib>\n#line 13 \"utilities/fast_io.hpp\"\
    \n#include <iterator>\n#line 15 \"utilities/fast_io.hpp\"\n#include <sys/stat.h>\n\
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
    \ m1une\n\n\n#line 32 \"benchmarks/library.cpp\"\n\nusing Mint = m1une::math::modint998244353;\n\
    using AM = m1une::acted_monoid::RangeAffineRangeSum<Mint>;\nusing Clock = std::chrono::steady_clock;\n\
    using Checksum = unsigned long long;\n\ndouble peak_mib() {\n#if defined(__APPLE__)\
    \ || defined(__linux__)\n    rusage usage{};\n    if (getrusage(RUSAGE_SELF, &usage)\
    \ != 0) return -1;\n#ifdef __APPLE__\n    return usage.ru_maxrss / 1048576.0;\n\
    #else\n    return usage.ru_maxrss / 1024.0;\n#endif\n#else\n    return -1;\n#endif\n\
    }\n\nvoid report(Clock::time_point start, Checksum checksum, std::size_t nodes\
    \ = 0) {\n    double ms = std::chrono::duration<double, std::milli>(Clock::now()\
    \ - start).count();\n    std::printf(\"ms=%.2f peak_MiB=%.2f nodes=%zu checksum=%llu\\\
    n\", ms, peak_mib(), nodes, checksum);\n}\n\ntemplate <class Tree>\nint tree(bool\
    \ from_input) {\n    std::mt19937 rng(42);\n    m1une::utilities::FastInput input;\n\
    \    int n = 1000000000, q = 100000;\n    if (from_input && !input.read(n, q))\
    \ return 1;\n    auto start = Clock::now();\n    Tree seg(0, n, AM::make(0));\n\
    \    Checksum checksum = 0;\n    for (int i = 0; i < q; ++i) {\n        int t,\
    \ l, r;\n        if (from_input) {\n            if (!input.read(t, l, r)) return\
    \ 1;\n        } else {\n            t = i % 4 == 3;\n            l = rng() % n;\n\
    \            r = rng() % n;\n            if (l > r) std::swap(l, r);\n       \
    \     ++r;\n        }\n        if (t == 0) {\n            int b, c;\n        \
    \    if (from_input) {\n                if (!input.read(b, c)) return 1;\n   \
    \         } else {\n                b = rng() % Mint::mod();\n               \
    \ c = rng() % Mint::mod();\n            }\n            AM::operator_type f{b,\
    \ c};\n            if constexpr (requires { seg.apply_inplace(l, r, f); }) seg.apply_inplace(l,\
    \ r, f);\n            else seg.apply(l, r, f);\n        } else {\n           \
    \ checksum = checksum * 1000003 + seg.prod(l, r).sum.val();\n        }\n    }\n\
    \    report(start, checksum, seg.node_count());\n    return 0;\n}\n\n// One process\
    \ per distribution and seed. Times are in milliseconds.\n// near preserves weights\
    \ in the mixed workload, near_w replaces them.\nint wavelet_matrix(const std::string&\
    \ mode, unsigned seed) {\n    using WM = m1une::ds::OfflinePointUpdateWaveletMatrixSum<int>;\n\
    \    constexpr int n = 200000, u = n, q = n;\n    struct Query {\n        int\
    \ l, r, k, x;\n    };\n    if (mode != \"wide\" && mode != \"tiny\" && mode !=\
    \ \"hot\" && mode != \"near\" &&\n        mode != \"near_w\")\n        return\
    \ 1;\n    std::puts(\n        \"mode,seed,build,set,set_value,set_weight,kth_smallest,sum_k_smallest,\"\
    \n        \"range_freq,range_sum,rank,mixed,peak_MiB,checksum\");\n    std::printf(\"\
    %s,%u\", mode.c_str(), seed);\n    std::mt19937 g(seed);\n    int v = mode ==\
    \ \"tiny\" ? 16 : 1000000000;\n    std::vector<int> a(n), w(n);\n    std::vector<std::pair<int,\
    \ int>> c(u);\n    std::vector<Query> queries(q);\n    auto key = [&]() { return\
    \ int(g() % v); };\n    for (int& x : a) x = key();\n    for (int& x : w) x =\
    \ g() % 1000;\n    for (auto& [i, x] : c) {\n        i = g() % (mode == \"hot\"\
    \ ? n / 100 : n);\n        x = (mode == \"near\" || mode == \"near_w\") ? a[i]\
    \ + 1 + int(g() % 4) : key();\n    }\n    for (auto& [l, r, k, x] : queries) {\n\
    \        l = g() % n;\n        r = g() % n;\n        if (l > r) std::swap(l, r);\n\
    \        ++r;\n        k = g() % (r - l);\n        x = key();\n    }\n    const\
    \ bool near = mode == \"near\";\n\n    Clock::time_point start;\n    auto lap\
    \ = [&] {\n        auto end = Clock::now();\n        std::printf(\",%.3f\",\n\
    \                    std::chrono::duration<double, std::milli>(end - start).count());\n\
    \        start = Clock::now();\n    };\n\n    start = Clock::now();\n    WM wm(a,\
    \ w, c);\n    lap();\n    Checksum hash = 0;\n    auto take = [&](long long x)\
    \ { hash = hash * 1000003 + x; };\n    auto reset = [&] {\n        for (auto [i,\
    \ x] : c) {\n            take(wm[i]);\n            take(wm.weight(i));\n     \
    \   }\n        for (auto [i, x] : c) wm.set(i, a[i], w[i]);\n        start = Clock::now();\n\
    \    };\n    for (auto [i, x] : c) wm.set(i, x, x % 1000);\n    lap();\n    reset();\n\
    \    for (auto [i, x] : c) wm.set_value(i, x);\n    lap();\n    reset();\n   \
    \ for (auto [i, x] : c) wm.set_weight(i, x % 1000);\n    lap();\n    reset();\n\
    \    for (auto [l, r, k, x] : queries) take(wm.kth_smallest(l, r, k));\n    lap();\n\
    \    for (auto [l, r, k, x] : queries) take(wm.sum_k_smallest(l, r, k));\n   \
    \ lap();\n    for (auto [l, r, k, x] : queries) take(wm.range_freq(l, r, x));\n\
    \    lap();\n    for (auto [l, r, k, x] : queries) take(wm.range_sum(l, r, x));\n\
    \    lap();\n    for (auto [l, r, k, x] : queries) take(wm.rank(a[l], l, r));\n\
    \    lap();\n    for (int j = 0; j < u; ++j) {\n        auto [i, y] = c[j];\n\
    \        if (near)\n            wm.set_value(i, y);\n        else\n          \
    \  wm.set(i, y, y % 1000);\n        auto [l, r, k, x] = queries[j];\n        switch\
    \ (j % 4) {\n            case 0:\n                take(wm.kth_smallest(l, r, k));\n\
    \                break;\n            case 1:\n                take(wm.sum_k_smallest(l,\
    \ r, k));\n                break;\n            case 2:\n                take(wm.range_freq(l,\
    \ r, x));\n                break;\n            case 3:\n                take(wm.range_sum(l,\
    \ r, x));\n                break;\n        }\n    }\n    lap();\n    std::printf(\"\
    ,%.2f,%llu\\n\", peak_mib(), hash);\n    return 0;\n}\n\n// Use identical inputs\
    \ for each implementation and time construction plus queries.\nint compare_ranges(std::string_view\
    \ mode) {\n    using namespace m1une::ds;\n    using Add = m1une::monoid::Add<int>;\n\
    \    using Min = m1une::monoid::Min<int>;\n    constexpr int n = 100000;\n   \
    \ std::mt19937 rng(42);\n    std::vector<int> a(n);\n    for (auto& x : a) x =\
    \ rng() % n;\n    struct Query { int l, r, k; };\n    std::vector<Query> queries(n);\n\
    \    for (auto& [l, r, k] : queries) {\n        l = rng() % n;\n        r = rng()\
    \ % n;\n        if (r < l) std::swap(l, r);\n        ++r;\n        k = rng() %\
    \ (r - l);\n    }\n    Checksum hash = 0;\n    auto take = [&](int x) { hash =\
    \ hash * 1000003 + x; };\n    auto start = Clock::now();\n    auto minimum = [&](const\
    \ auto& rmq) {\n        for (auto q : queries) take(rmq.prod(q.l, q.r));\n   \
    \     report(start, hash);\n    };\n    auto sums = [&](auto&& tree) {\n     \
    \   for (auto [l, r, k] : queries) {\n            if (k % 2) {\n             \
    \   if constexpr (requires { tree.add(l, 1); }) tree.add(l, 1);\n            \
    \    else tree.set(l, tree.get(l) + 1);\n            } else {\n              \
    \  if constexpr (requires { tree.sum(l, r); }) take(tree.sum(l, r));\n       \
    \         else take(tree.prod(l, r));\n            }\n        }\n        report(start,\
    \ hash);\n    };\n    auto affine = [&](auto&& tree) {\n        for (auto [l,\
    \ r, k] : queries) {\n            if (k % 2) {\n                AM::operator_type\
    \ f{k, l};\n                if constexpr (requires { tree.apply_inplace(l, r,\
    \ f); }) tree.apply_inplace(l, r, f);\n                else tree.apply(l, r, f);\n\
    \            } else take(tree.prod(l, r).sum.val());\n        }\n        report(start,\
    \ hash);\n    };\n    if (mode == \"rmq-linear\") minimum(LinearRMQ<int>(a));\n\
    \    else if (mode == \"rmq-sparse\") minimum(SparseTable<Min>(a));\n    else\
    \ if (mode == \"rmq-seg\") minimum(Segtree<Min>(a));\n    else if (mode == \"\
    sum-bit\") sums(FenwickTree<int>(n));\n    else if (mode == \"sum-seg\") sums(Segtree<Add>(n));\n\
    \    else if (mode == \"affine-lazy\") affine(LazySegtree<AM>(std::vector<AM::value_type>(n,\
    \ AM::make(0))));\n    else if (mode == \"affine-dynamic\") affine(DynamicLazySegtree<AM,\
    \ int>(0, n, AM::make(0)));\n    else if (mode == \"affine-persistent\") affine(PersistentDynamicLazySegtree<AM,\
    \ int>(0, n, AM::make(0)));\n    else if (mode == \"kth-wm\") {\n        WaveletMatrix<int>\
    \ wm(a);\n        for (auto [l, r, k] : queries) take(wm.kth_smallest(l, r, k));\n\
    \        report(start, hash);\n    } else if (mode == \"kth-frequency\") {\n \
    \       PersistentFrequencySegtree tree(n, a);\n        for (auto [l, r, k] :\
    \ queries) take(tree.kth_smallest(l, r, k));\n        report(start, hash);\n \
    \   } else if (mode == \"kth-persistent\") {\n        // Prefix histograms. The\
    \ public prod API gives O(log^2 n) selection.\n        std::vector<PersistentSegtree<Add>>\
    \ versions;\n        versions.reserve(n + 1);\n        versions.emplace_back(n);\n\
    \        for (int x : a) {\n            const auto& prev = versions.back();\n\
    \            versions.push_back(prev.set(x, prev.get(x) + 1));\n        }\n  \
    \      for (auto [l, r, k] : queries) {\n            int low = 0, high = n;\n\
    \            while (high - low > 1) {\n                int mid = (low + high)\
    \ / 2;\n                if (versions[r].prod(0, mid) - versions[l].prod(0, mid)\
    \ <= k) low = mid;\n                else high = mid;\n            }\n        \
    \    take(low);\n        }\n        report(start, hash);\n    } else if (mode\
    \ == \"rect-wm\") {\n        std::vector<std::pair<int, int>> points;\n      \
    \  points.reserve(n);\n        for (int i = 0; i < n; ++i) points.emplace_back(i,\
    \ a[i]);\n        StaticRectangleCount<int> index(points);\n        for (auto\
    \ [l, r, k] : queries) take(index.count(l, r, k, k + n / 2));\n        report(start,\
    \ hash);\n    } else if (mode == \"rect-bit\") {\n        struct Event { int x,\
    \ id, sign; };\n        std::vector<Event> events;\n        events.reserve(2 *\
    \ n);\n        for (int i = 0; i < n; ++i) {\n            events.push_back({queries[i].l,\
    \ i, -1});\n            events.push_back({queries[i].r, i, 1});\n        }\n \
    \       std::sort(events.begin(), events.end(), [](Event u, Event v) { return\
    \ u.x < v.x; });\n        FenwickTree<int> bit(n);\n        std::vector<int> answers(n);\n\
    \        int pos = 0;\n        for (auto [x, id, sign] : events) {\n         \
    \   while (pos < x) bit.add(a[pos++], 1);\n            int k = queries[id].k;\n\
    \            answers[id] += sign * bit.sum(k, std::min(n, k + n / 2));\n     \
    \   }\n        for (int x : answers) take(x);\n        report(start, hash);\n\
    \    } else return 1;\n    return 0;\n}\n\nint offline_queries(std::string_view\
    \ mode) {\n    std::mt19937 rng(42);\n    Checksum checksum = 0;\n    if (mode\
    \ == \"pbs-early\" || mode == \"pbs-wide\") {\n        std::vector<int> events(1000000),\
    \ targets(100000);\n        for (int& x : events) x = 1 + rng() % 2;\n       \
    \ for (int& x : targets) x = rng() % (mode == \"pbs-early\" ? 1000 : 1500000);\n\
    \        int current = 0, applied = 0;\n        auto start = Clock::now();\n \
    \       auto answers = m1une::algo::parallel_binary_search(\n            int(targets.size()),\
    \ int(events.size()),\n            [&](int i) { current += events[i]; ++applied;\
    \ },\n            [&](int i) { return current >= targets[i]; },\n            [&]\
    \ { current = 0; }\n        );\n        for (int x : answers) checksum = checksum\
    \ * 1000003 + x;\n        std::printf(\"applied=%d \", applied);\n        report(start,\
    \ checksum);\n    } else if (mode == \"lcs-window\" || mode == \"lcs-full\") {\n\
    \        std::string first(10000, 'a'), second(10000, 'a');\n        for (char&\
    \ c : first) c = char('a' + rng() % 5);\n        for (char& c : second) c = char('a'\
    \ + rng() % 5);\n        m1une::string::PrefixSubstringLcs solver(std::move(first),\
    \ std::move(second));\n        if (mode == \"lcs-window\") solver.add_query(100,\
    \ 9500, 9600);\n        else solver.add_query(10000, 0, 10000);\n        auto\
    \ start = Clock::now();\n        auto answers = solver.calculate();\n        report(start,\
    \ answers.front());\n    } else return 1;\n    return 0;\n}\n\nint main(int argc,\
    \ char** argv) {\n    std::string_view mode = argc > 1 ? argv[1] : \"\";\n   \
    \ if (argc == 3 && mode == \"offline\") return offline_queries(argv[2]);\n   \
    \ if (argc == 3 && mode == \"compare\") return compare_ranges(argv[2]);\n    if\
    \ (argc == 4 && mode == \"wm\") {\n        return wavelet_matrix(argv[2], std::stoul(argv[3]));\n\
    \    }\n    bool input = argc == 3 && std::string_view(argv[2]) == \"--stdin\"\
    ;\n    if (argc == 2 || input) {\n        if (mode == \"dynamic\") return tree<m1une::ds::DynamicLazySegtree<AM,\
    \ int>>(input);\n        if (mode == \"persistent\") return tree<m1une::ds::PersistentDynamicLazySegtree<AM,\
    \ int>>(input);\n    }\n    if (argc == 2 && mode == \"convolution\") {\n    \
    \    std::mt19937 rng(42);\n        std::vector<Mint> a(1 << 19), b(a.size());\n\
    \        for (auto& v : a) v = rng();\n        for (auto& v : b) v = rng();\n\
    \        auto start = Clock::now();\n        auto c = m1une::fps::convolution(a,\
    \ b);\n        Checksum checksum = 0;\n        for (auto x : c) checksum = checksum\
    \ * 1000003 + x.val();\n        report(start, checksum);\n        return 0;\n\
    \    }\n    if (argc == 2 && mode == \"modint\") {\n        Mint a = 42, b = 43,\
    \ c = 44, d = 45;\n        auto start = Clock::now();\n        for (int i = 0;\
    \ i < 10000000; ++i) {\n            a += b;\n            b -= c;\n           \
    \ c += d;\n            d -= a;\n        }\n        report(start, (a + b + c +\
    \ d).val());\n        return 0;\n    }\n    std::fputs(\"Usage: library {dynamic|persistent}\
    \ [--stdin] | {convolution|modint}\\n\"\n               \"       library offline\
    \ {pbs-early|pbs-wide|lcs-window|lcs-full}\\n\"\n               \"       library\
    \ compare MODE (see guide for workloads)\\n\"\n               \"       library\
    \ wm {wide|tiny|hot|near|near_w} SEED\\n\", stderr);\n    return 1;\n}\n"
  code: "// Run each workload in its own process to keep peak RSS independent.\n#include\
    \ <algorithm>\n#include <chrono>\n#include <cstdio>\n#include <random>\n#include\
    \ <string_view>\n#include <string>\n#include <utility>\n#include <vector>\n#if\
    \ defined(__APPLE__) || defined(__linux__)\n#include <sys/resource.h>\n#endif\n\
    \n#include \"../algo/offline/parallel_binary_search.hpp\"\n#include \"../string/prefix_substring_lcs.hpp\"\
    \n#include \"../acted_monoid/range_affine_range_sum.hpp\"\n#include \"../ds/range_query/fenwick_tree.hpp\"\
    \n#include \"../ds/range_query/linear_rmq.hpp\"\n#include \"../ds/range_query/sparse_table.hpp\"\
    \n#include \"../ds/range_query/static_rectangle_count.hpp\"\n#include \"../ds/segtree/dynamic_lazy_segtree.hpp\"\
    \n#include \"../ds/segtree/lazy_segtree.hpp\"\n#include \"../ds/segtree/persistent_frequency_segtree.hpp\"\
    \n#include \"../ds/segtree/persistent_segtree.hpp\"\n#include \"../ds/segtree/segtree.hpp\"\
    \n#include \"../monoid/add.hpp\"\n#include \"../monoid/min.hpp\"\n#include \"\
    ../ds/segtree/persistent_dynamic_lazy_segtree.hpp\"\n#include \"../ds/wavelet_matrix/offline_point_update_wavelet_matrix_sum.hpp\"\
    \n#include \"../math/fps/convolution.hpp\"\n#include \"../utilities/fast_io.hpp\"\
    \n\nusing Mint = m1une::math::modint998244353;\nusing AM = m1une::acted_monoid::RangeAffineRangeSum<Mint>;\n\
    using Clock = std::chrono::steady_clock;\nusing Checksum = unsigned long long;\n\
    \ndouble peak_mib() {\n#if defined(__APPLE__) || defined(__linux__)\n    rusage\
    \ usage{};\n    if (getrusage(RUSAGE_SELF, &usage) != 0) return -1;\n#ifdef __APPLE__\n\
    \    return usage.ru_maxrss / 1048576.0;\n#else\n    return usage.ru_maxrss /\
    \ 1024.0;\n#endif\n#else\n    return -1;\n#endif\n}\n\nvoid report(Clock::time_point\
    \ start, Checksum checksum, std::size_t nodes = 0) {\n    double ms = std::chrono::duration<double,\
    \ std::milli>(Clock::now() - start).count();\n    std::printf(\"ms=%.2f peak_MiB=%.2f\
    \ nodes=%zu checksum=%llu\\n\", ms, peak_mib(), nodes, checksum);\n}\n\ntemplate\
    \ <class Tree>\nint tree(bool from_input) {\n    std::mt19937 rng(42);\n    m1une::utilities::FastInput\
    \ input;\n    int n = 1000000000, q = 100000;\n    if (from_input && !input.read(n,\
    \ q)) return 1;\n    auto start = Clock::now();\n    Tree seg(0, n, AM::make(0));\n\
    \    Checksum checksum = 0;\n    for (int i = 0; i < q; ++i) {\n        int t,\
    \ l, r;\n        if (from_input) {\n            if (!input.read(t, l, r)) return\
    \ 1;\n        } else {\n            t = i % 4 == 3;\n            l = rng() % n;\n\
    \            r = rng() % n;\n            if (l > r) std::swap(l, r);\n       \
    \     ++r;\n        }\n        if (t == 0) {\n            int b, c;\n        \
    \    if (from_input) {\n                if (!input.read(b, c)) return 1;\n   \
    \         } else {\n                b = rng() % Mint::mod();\n               \
    \ c = rng() % Mint::mod();\n            }\n            AM::operator_type f{b,\
    \ c};\n            if constexpr (requires { seg.apply_inplace(l, r, f); }) seg.apply_inplace(l,\
    \ r, f);\n            else seg.apply(l, r, f);\n        } else {\n           \
    \ checksum = checksum * 1000003 + seg.prod(l, r).sum.val();\n        }\n    }\n\
    \    report(start, checksum, seg.node_count());\n    return 0;\n}\n\n// One process\
    \ per distribution and seed. Times are in milliseconds.\n// near preserves weights\
    \ in the mixed workload, near_w replaces them.\nint wavelet_matrix(const std::string&\
    \ mode, unsigned seed) {\n    using WM = m1une::ds::OfflinePointUpdateWaveletMatrixSum<int>;\n\
    \    constexpr int n = 200000, u = n, q = n;\n    struct Query {\n        int\
    \ l, r, k, x;\n    };\n    if (mode != \"wide\" && mode != \"tiny\" && mode !=\
    \ \"hot\" && mode != \"near\" &&\n        mode != \"near_w\")\n        return\
    \ 1;\n    std::puts(\n        \"mode,seed,build,set,set_value,set_weight,kth_smallest,sum_k_smallest,\"\
    \n        \"range_freq,range_sum,rank,mixed,peak_MiB,checksum\");\n    std::printf(\"\
    %s,%u\", mode.c_str(), seed);\n    std::mt19937 g(seed);\n    int v = mode ==\
    \ \"tiny\" ? 16 : 1000000000;\n    std::vector<int> a(n), w(n);\n    std::vector<std::pair<int,\
    \ int>> c(u);\n    std::vector<Query> queries(q);\n    auto key = [&]() { return\
    \ int(g() % v); };\n    for (int& x : a) x = key();\n    for (int& x : w) x =\
    \ g() % 1000;\n    for (auto& [i, x] : c) {\n        i = g() % (mode == \"hot\"\
    \ ? n / 100 : n);\n        x = (mode == \"near\" || mode == \"near_w\") ? a[i]\
    \ + 1 + int(g() % 4) : key();\n    }\n    for (auto& [l, r, k, x] : queries) {\n\
    \        l = g() % n;\n        r = g() % n;\n        if (l > r) std::swap(l, r);\n\
    \        ++r;\n        k = g() % (r - l);\n        x = key();\n    }\n    const\
    \ bool near = mode == \"near\";\n\n    Clock::time_point start;\n    auto lap\
    \ = [&] {\n        auto end = Clock::now();\n        std::printf(\",%.3f\",\n\
    \                    std::chrono::duration<double, std::milli>(end - start).count());\n\
    \        start = Clock::now();\n    };\n\n    start = Clock::now();\n    WM wm(a,\
    \ w, c);\n    lap();\n    Checksum hash = 0;\n    auto take = [&](long long x)\
    \ { hash = hash * 1000003 + x; };\n    auto reset = [&] {\n        for (auto [i,\
    \ x] : c) {\n            take(wm[i]);\n            take(wm.weight(i));\n     \
    \   }\n        for (auto [i, x] : c) wm.set(i, a[i], w[i]);\n        start = Clock::now();\n\
    \    };\n    for (auto [i, x] : c) wm.set(i, x, x % 1000);\n    lap();\n    reset();\n\
    \    for (auto [i, x] : c) wm.set_value(i, x);\n    lap();\n    reset();\n   \
    \ for (auto [i, x] : c) wm.set_weight(i, x % 1000);\n    lap();\n    reset();\n\
    \    for (auto [l, r, k, x] : queries) take(wm.kth_smallest(l, r, k));\n    lap();\n\
    \    for (auto [l, r, k, x] : queries) take(wm.sum_k_smallest(l, r, k));\n   \
    \ lap();\n    for (auto [l, r, k, x] : queries) take(wm.range_freq(l, r, x));\n\
    \    lap();\n    for (auto [l, r, k, x] : queries) take(wm.range_sum(l, r, x));\n\
    \    lap();\n    for (auto [l, r, k, x] : queries) take(wm.rank(a[l], l, r));\n\
    \    lap();\n    for (int j = 0; j < u; ++j) {\n        auto [i, y] = c[j];\n\
    \        if (near)\n            wm.set_value(i, y);\n        else\n          \
    \  wm.set(i, y, y % 1000);\n        auto [l, r, k, x] = queries[j];\n        switch\
    \ (j % 4) {\n            case 0:\n                take(wm.kth_smallest(l, r, k));\n\
    \                break;\n            case 1:\n                take(wm.sum_k_smallest(l,\
    \ r, k));\n                break;\n            case 2:\n                take(wm.range_freq(l,\
    \ r, x));\n                break;\n            case 3:\n                take(wm.range_sum(l,\
    \ r, x));\n                break;\n        }\n    }\n    lap();\n    std::printf(\"\
    ,%.2f,%llu\\n\", peak_mib(), hash);\n    return 0;\n}\n\n// Use identical inputs\
    \ for each implementation and time construction plus queries.\nint compare_ranges(std::string_view\
    \ mode) {\n    using namespace m1une::ds;\n    using Add = m1une::monoid::Add<int>;\n\
    \    using Min = m1une::monoid::Min<int>;\n    constexpr int n = 100000;\n   \
    \ std::mt19937 rng(42);\n    std::vector<int> a(n);\n    for (auto& x : a) x =\
    \ rng() % n;\n    struct Query { int l, r, k; };\n    std::vector<Query> queries(n);\n\
    \    for (auto& [l, r, k] : queries) {\n        l = rng() % n;\n        r = rng()\
    \ % n;\n        if (r < l) std::swap(l, r);\n        ++r;\n        k = rng() %\
    \ (r - l);\n    }\n    Checksum hash = 0;\n    auto take = [&](int x) { hash =\
    \ hash * 1000003 + x; };\n    auto start = Clock::now();\n    auto minimum = [&](const\
    \ auto& rmq) {\n        for (auto q : queries) take(rmq.prod(q.l, q.r));\n   \
    \     report(start, hash);\n    };\n    auto sums = [&](auto&& tree) {\n     \
    \   for (auto [l, r, k] : queries) {\n            if (k % 2) {\n             \
    \   if constexpr (requires { tree.add(l, 1); }) tree.add(l, 1);\n            \
    \    else tree.set(l, tree.get(l) + 1);\n            } else {\n              \
    \  if constexpr (requires { tree.sum(l, r); }) take(tree.sum(l, r));\n       \
    \         else take(tree.prod(l, r));\n            }\n        }\n        report(start,\
    \ hash);\n    };\n    auto affine = [&](auto&& tree) {\n        for (auto [l,\
    \ r, k] : queries) {\n            if (k % 2) {\n                AM::operator_type\
    \ f{k, l};\n                if constexpr (requires { tree.apply_inplace(l, r,\
    \ f); }) tree.apply_inplace(l, r, f);\n                else tree.apply(l, r, f);\n\
    \            } else take(tree.prod(l, r).sum.val());\n        }\n        report(start,\
    \ hash);\n    };\n    if (mode == \"rmq-linear\") minimum(LinearRMQ<int>(a));\n\
    \    else if (mode == \"rmq-sparse\") minimum(SparseTable<Min>(a));\n    else\
    \ if (mode == \"rmq-seg\") minimum(Segtree<Min>(a));\n    else if (mode == \"\
    sum-bit\") sums(FenwickTree<int>(n));\n    else if (mode == \"sum-seg\") sums(Segtree<Add>(n));\n\
    \    else if (mode == \"affine-lazy\") affine(LazySegtree<AM>(std::vector<AM::value_type>(n,\
    \ AM::make(0))));\n    else if (mode == \"affine-dynamic\") affine(DynamicLazySegtree<AM,\
    \ int>(0, n, AM::make(0)));\n    else if (mode == \"affine-persistent\") affine(PersistentDynamicLazySegtree<AM,\
    \ int>(0, n, AM::make(0)));\n    else if (mode == \"kth-wm\") {\n        WaveletMatrix<int>\
    \ wm(a);\n        for (auto [l, r, k] : queries) take(wm.kth_smallest(l, r, k));\n\
    \        report(start, hash);\n    } else if (mode == \"kth-frequency\") {\n \
    \       PersistentFrequencySegtree tree(n, a);\n        for (auto [l, r, k] :\
    \ queries) take(tree.kth_smallest(l, r, k));\n        report(start, hash);\n \
    \   } else if (mode == \"kth-persistent\") {\n        // Prefix histograms. The\
    \ public prod API gives O(log^2 n) selection.\n        std::vector<PersistentSegtree<Add>>\
    \ versions;\n        versions.reserve(n + 1);\n        versions.emplace_back(n);\n\
    \        for (int x : a) {\n            const auto& prev = versions.back();\n\
    \            versions.push_back(prev.set(x, prev.get(x) + 1));\n        }\n  \
    \      for (auto [l, r, k] : queries) {\n            int low = 0, high = n;\n\
    \            while (high - low > 1) {\n                int mid = (low + high)\
    \ / 2;\n                if (versions[r].prod(0, mid) - versions[l].prod(0, mid)\
    \ <= k) low = mid;\n                else high = mid;\n            }\n        \
    \    take(low);\n        }\n        report(start, hash);\n    } else if (mode\
    \ == \"rect-wm\") {\n        std::vector<std::pair<int, int>> points;\n      \
    \  points.reserve(n);\n        for (int i = 0; i < n; ++i) points.emplace_back(i,\
    \ a[i]);\n        StaticRectangleCount<int> index(points);\n        for (auto\
    \ [l, r, k] : queries) take(index.count(l, r, k, k + n / 2));\n        report(start,\
    \ hash);\n    } else if (mode == \"rect-bit\") {\n        struct Event { int x,\
    \ id, sign; };\n        std::vector<Event> events;\n        events.reserve(2 *\
    \ n);\n        for (int i = 0; i < n; ++i) {\n            events.push_back({queries[i].l,\
    \ i, -1});\n            events.push_back({queries[i].r, i, 1});\n        }\n \
    \       std::sort(events.begin(), events.end(), [](Event u, Event v) { return\
    \ u.x < v.x; });\n        FenwickTree<int> bit(n);\n        std::vector<int> answers(n);\n\
    \        int pos = 0;\n        for (auto [x, id, sign] : events) {\n         \
    \   while (pos < x) bit.add(a[pos++], 1);\n            int k = queries[id].k;\n\
    \            answers[id] += sign * bit.sum(k, std::min(n, k + n / 2));\n     \
    \   }\n        for (int x : answers) take(x);\n        report(start, hash);\n\
    \    } else return 1;\n    return 0;\n}\n\nint offline_queries(std::string_view\
    \ mode) {\n    std::mt19937 rng(42);\n    Checksum checksum = 0;\n    if (mode\
    \ == \"pbs-early\" || mode == \"pbs-wide\") {\n        std::vector<int> events(1000000),\
    \ targets(100000);\n        for (int& x : events) x = 1 + rng() % 2;\n       \
    \ for (int& x : targets) x = rng() % (mode == \"pbs-early\" ? 1000 : 1500000);\n\
    \        int current = 0, applied = 0;\n        auto start = Clock::now();\n \
    \       auto answers = m1une::algo::parallel_binary_search(\n            int(targets.size()),\
    \ int(events.size()),\n            [&](int i) { current += events[i]; ++applied;\
    \ },\n            [&](int i) { return current >= targets[i]; },\n            [&]\
    \ { current = 0; }\n        );\n        for (int x : answers) checksum = checksum\
    \ * 1000003 + x;\n        std::printf(\"applied=%d \", applied);\n        report(start,\
    \ checksum);\n    } else if (mode == \"lcs-window\" || mode == \"lcs-full\") {\n\
    \        std::string first(10000, 'a'), second(10000, 'a');\n        for (char&\
    \ c : first) c = char('a' + rng() % 5);\n        for (char& c : second) c = char('a'\
    \ + rng() % 5);\n        m1une::string::PrefixSubstringLcs solver(std::move(first),\
    \ std::move(second));\n        if (mode == \"lcs-window\") solver.add_query(100,\
    \ 9500, 9600);\n        else solver.add_query(10000, 0, 10000);\n        auto\
    \ start = Clock::now();\n        auto answers = solver.calculate();\n        report(start,\
    \ answers.front());\n    } else return 1;\n    return 0;\n}\n\nint main(int argc,\
    \ char** argv) {\n    std::string_view mode = argc > 1 ? argv[1] : \"\";\n   \
    \ if (argc == 3 && mode == \"offline\") return offline_queries(argv[2]);\n   \
    \ if (argc == 3 && mode == \"compare\") return compare_ranges(argv[2]);\n    if\
    \ (argc == 4 && mode == \"wm\") {\n        return wavelet_matrix(argv[2], std::stoul(argv[3]));\n\
    \    }\n    bool input = argc == 3 && std::string_view(argv[2]) == \"--stdin\"\
    ;\n    if (argc == 2 || input) {\n        if (mode == \"dynamic\") return tree<m1une::ds::DynamicLazySegtree<AM,\
    \ int>>(input);\n        if (mode == \"persistent\") return tree<m1une::ds::PersistentDynamicLazySegtree<AM,\
    \ int>>(input);\n    }\n    if (argc == 2 && mode == \"convolution\") {\n    \
    \    std::mt19937 rng(42);\n        std::vector<Mint> a(1 << 19), b(a.size());\n\
    \        for (auto& v : a) v = rng();\n        for (auto& v : b) v = rng();\n\
    \        auto start = Clock::now();\n        auto c = m1une::fps::convolution(a,\
    \ b);\n        Checksum checksum = 0;\n        for (auto x : c) checksum = checksum\
    \ * 1000003 + x.val();\n        report(start, checksum);\n        return 0;\n\
    \    }\n    if (argc == 2 && mode == \"modint\") {\n        Mint a = 42, b = 43,\
    \ c = 44, d = 45;\n        auto start = Clock::now();\n        for (int i = 0;\
    \ i < 10000000; ++i) {\n            a += b;\n            b -= c;\n           \
    \ c += d;\n            d -= a;\n        }\n        report(start, (a + b + c +\
    \ d).val());\n        return 0;\n    }\n    std::fputs(\"Usage: library {dynamic|persistent}\
    \ [--stdin] | {convolution|modint}\\n\"\n               \"       library offline\
    \ {pbs-early|pbs-wide|lcs-window|lcs-full}\\n\"\n               \"       library\
    \ compare MODE (see guide for workloads)\\n\"\n               \"       library\
    \ wm {wide|tiny|hot|near|near_w} SEED\\n\", stderr);\n    return 1;\n}\n"
  dependsOn:
  - algo/offline/parallel_binary_search.hpp
  - string/prefix_substring_lcs.hpp
  - acted_monoid/range_affine_range_sum.hpp
  - ds/range_query/fenwick_tree.hpp
  - ds/detail/fenwick_value.hpp
  - ds/range_query/linear_rmq.hpp
  - ds/range_query/sparse_table.hpp
  - monoid/concept.hpp
  - ds/range_query/static_rectangle_count.hpp
  - ds/detail/static_rectangle_coordinates.hpp
  - ds/wavelet_matrix/wavelet_matrix.hpp
  - ds/detail/wavelet_matrix_bit_vector.hpp
  - ds/segtree/dynamic_lazy_segtree.hpp
  - acted_monoid/concept.hpp
  - ds/segtree/dynamic_segtree_common.hpp
  - ds/segtree/lazy_segtree.hpp
  - math/bit_ceil.hpp
  - ds/segtree/persistent_frequency_segtree.hpp
  - ds/detail/persistent_point_index.hpp
  - ds/segtree/dynamic_segtree_common.hpp
  - ds/segtree/persistent_segtree.hpp
  - monoid/concept.hpp
  - ds/segtree/persistent_node_pool.hpp
  - ds/segtree/segtree.hpp
  - monoid/add.hpp
  - monoid/min.hpp
  - ds/segtree/persistent_dynamic_lazy_segtree.hpp
  - ds/wavelet_matrix/offline_point_update_wavelet_matrix_sum.hpp
  - ds/detail/wavelet_matrix_bit_vector.hpp
  - math/fps/convolution.hpp
  - math/fps/internal/ntt998_faster.hpp
  - math/modint.hpp
  - utilities/fast_io.hpp
  isVerificationFile: false
  path: benchmarks/library.cpp
  requiredBy: []
  timestamp: '2026-12-25 01:10:31+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: benchmarks/library.cpp
layout: document
redirect_from:
- /library/benchmarks/library.cpp
- /library/benchmarks/library.cpp.html
title: benchmarks/library.cpp
---
