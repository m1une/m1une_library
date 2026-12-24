---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: acted_monoid/concept.hpp
    title: Acted Monoid Concept
  - icon: ':heavy_check_mark:'
    path: ds/detail/rollback_journal.hpp
    title: ds/detail/rollback_journal.hpp
  - icon: ':heavy_check_mark:'
    path: math/bit_ceil.hpp
    title: Bit Ceil
  _extendedRequiredBy: []
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/ds/rollback_counterparts.test.cpp
    title: verify/ds/rollback_counterparts.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/ds/segtree/rollback_lazy_segtree.test.cpp
    title: verify/ds/segtree/rollback_lazy_segtree.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 1 \"ds/segtree/rollback_lazy_segtree.hpp\"\n\n\n\n#include <bit>\n\
    #include <cassert>\n#include <concepts>\n#include <utility>\n#include <vector>\n\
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
    \n\n#line 1 \"math/bit_ceil.hpp\"\n\n\n\n#line 5 \"math/bit_ceil.hpp\"\n#include\
    \ <type_traits>\n\nnamespace m1une {\nnamespace math {\n\ntemplate <typename T>\n\
    constexpr T bit_ceil(T n) {\n    if (n <= 1) return 1;\n    if constexpr (std::is_integral_v<T>\
    \ && !std::is_same_v<T, bool>) {\n        using U = std::make_unsigned_t<T>;\n\
    \        return static_cast<T>(std::bit_ceil(static_cast<U>(n)));\n    }\n   \
    \ // Preserve support for integer-like types with custom shift operators.\n  \
    \  T x = 1;\n    while (x < n) x <<= 1;\n    return x;\n}\n\n}  // namespace math\n\
    }  // namespace m1une\n\n\n#line 1 \"ds/detail/rollback_journal.hpp\"\n\n\n\n\
    #include <algorithm>\n#line 6 \"ds/detail/rollback_journal.hpp\"\n#include <cstddef>\n\
    #include <cstdint>\n#include <limits>\n#line 11 \"ds/detail/rollback_journal.hpp\"\
    \n\nnamespace m1une {\nnamespace ds {\nnamespace detail {\n\ntemplate <class Node,\
    \ template <class...> class ChangeStorage = std::vector>\nstruct RollbackJournal\
    \ {\n    struct Change {\n        int index;\n        Node value;\n    };\n\n\
    \    struct Checkpoint {\n        std::size_t change_size;\n        std::size_t\
    \ node_size;\n        std::uint64_t epoch;\n    };\n\n    std::vector<Node> nodes;\n\
    \    ChangeStorage<Change> changes;\n    std::vector<Checkpoint> checkpoints;\n\
    \    std::vector<std::uint64_t> saved_epoch;\n    std::uint64_t next_epoch = 1;\n\
    \n    std::uint64_t new_epoch() {\n        if (next_epoch == 0) {\n          \
    \  std::fill(saved_epoch.begin(), saved_epoch.end(), 0);\n            next_epoch\
    \ = 1;\n        }\n        return next_epoch++;\n    }\n\n    int size() const\
    \ { return int(nodes.size()); }\n\n    Node& operator[](int index) { return nodes[index];\
    \ }\n    const Node& operator[](int index) const { return nodes[index]; }\n\n\
    \    template <class... Args>\n    int emplace(Args&&... args) {\n        assert(nodes.size()\
    \ < std::size_t(std::numeric_limits<int>::max()));\n        int index = int(nodes.size());\n\
    \        nodes.emplace_back(std::forward<Args>(args)...);\n        saved_epoch.push_back(0);\n\
    \        return index;\n    }\n\n    int snapshot() {\n        assert(checkpoints.size()\
    \ < std::size_t(std::numeric_limits<int>::max()));\n        checkpoints.push_back(Checkpoint{changes.size(),\
    \ nodes.size(), new_epoch()});\n        return int(checkpoints.size());\n    }\n\
    \n    void touch(int index) {\n        assert(0 <= index && index < size());\n\
    \        if (checkpoints.empty()) return;\n        const Checkpoint& checkpoint\
    \ = checkpoints.back();\n        if (std::size_t(index) >= checkpoint.node_size)\
    \ return;\n        if (saved_epoch[index] == checkpoint.epoch) return;\n     \
    \   saved_epoch[index] = checkpoint.epoch;\n        changes.push_back(Change{index,\
    \ nodes[index]});\n    }\n\n    int snapshot_count() const { return int(checkpoints.size());\
    \ }\n\n    void reserve_snapshots(int count) {\n        assert(0 <= count);\n\
    \        checkpoints.reserve(count);\n    }\n\n    void reserve_changes(std::size_t\
    \ count) {\n        if constexpr (requires { changes.reserve(count); }) changes.reserve(count);\n\
    \    }\n\n    void rollback(int state) {\n        assert(1 <= state && state <=\
    \ snapshot_count());\n        Checkpoint checkpoint = checkpoints[state - 1];\n\
    \        while (changes.size() > checkpoint.change_size) {\n            Change\
    \ change = std::move(changes.back());\n            changes.pop_back();\n     \
    \       nodes[change.index] = std::move(change.value);\n        }\n        nodes.erase(nodes.begin()\
    \ + checkpoint.node_size, nodes.end());\n        saved_epoch.resize(checkpoint.node_size);\n\
    \        checkpoints.resize(state);\n        checkpoints.back().change_size =\
    \ changes.size();\n        checkpoints.back().node_size = nodes.size();\n    \
    \    checkpoints.back().epoch = new_epoch();\n    }\n\n    void clear_history()\
    \ {\n        changes.clear();\n        checkpoints.clear();\n        std::fill(saved_epoch.begin(),\
    \ saved_epoch.end(), 0);\n    }\n\n    void clear() {\n        nodes.clear();\n\
    \        changes.clear();\n        checkpoints.clear();\n        saved_epoch.clear();\n\
    \        next_epoch = 1;\n    }\n};\n\n}  // namespace detail\n}  // namespace\
    \ ds\n}  // namespace m1une\n\n\n#line 13 \"ds/segtree/rollback_lazy_segtree.hpp\"\
    \n\nnamespace m1une {\nnamespace ds {\n\ntemplate <m1une::acted_monoid::IsActedMonoid\
    \ ActedMonoid>\nstruct RollbackLazySegtree {\n    using T = typename ActedMonoid::value_type;\n\
    \    using F = typename ActedMonoid::operator_type;\n\n   private:\n    struct\
    \ Node {\n        T value = ActedMonoid::id();\n        F lazy = ActedMonoid::op_id();\n\
    \        bool has_lazy = false;\n    };\n\n    int _n = 0;\n    int _size = 1;\n\
    \    int _log = 0;\n    detail::RollbackJournal<Node> _journal;\n\n    static\
    \ T mapping_at(const F& f, const T& value, long long ordinal) {\n        if constexpr\
    \ (requires(F g, T x, long long i) { ActedMonoid::mapping(g, x, i); }) {\n   \
    \         return ActedMonoid::mapping(f, value, ordinal);\n        } else {\n\
    \            return ActedMonoid::mapping(f, value);\n        }\n    }\n\n    static\
    \ F shift_operator(const F& f, long long ordinal) {\n        if constexpr (requires(F\
    \ g, long long i) { ActedMonoid::op_shift(g, i); }) {\n            return ActedMonoid::op_shift(f,\
    \ ordinal);\n        } else {\n            return f;\n        }\n    }\n\n   \
    \ template <class U>\n    static T make_value(const U& value, int index) {\n \
    \       if constexpr (requires(U x) { ActedMonoid::make(x); }) {\n           \
    \ return ActedMonoid::make(value);\n        } else if constexpr (requires(U x,\
    \ int i) { ActedMonoid::make(x, i); }) {\n            return ActedMonoid::make(value,\
    \ index);\n        } else {\n            return static_cast<T>(value);\n     \
    \   }\n    }\n\n    int node_length(int node) const {\n        int level = std::bit_width(static_cast<unsigned\
    \ int>(node)) - 1;\n        return _size >> level;\n    }\n\n    int node_left(int\
    \ node) const {\n        int level = std::bit_width(static_cast<unsigned int>(node))\
    \ - 1;\n        int length = _size >> level;\n        return (node - (1 << level))\
    \ * length;\n    }\n\n    void update(int node) {\n        _journal.touch(node);\n\
    \        _journal[node].value = ActedMonoid::op(\n            _journal[node <<\
    \ 1].value,\n            _journal[node << 1 | 1].value\n        );\n    }\n\n\
    \    void all_apply(int node, const F& f) {\n        _journal.touch(node);\n \
    \       _journal[node].value = mapping_at(f, _journal[node].value, 0);\n     \
    \   if (node < _size) {\n            _journal[node].lazy = _journal[node].has_lazy\n\
    \                ? ActedMonoid::op_comp(f, _journal[node].lazy) : f;\n       \
    \     _journal[node].has_lazy = true;\n        }\n    }\n\n    void push(int node)\
    \ {\n        if (!_journal[node].has_lazy) return;\n        F lazy = _journal[node].lazy;\n\
    \        all_apply(node << 1, lazy);\n        all_apply(node << 1 | 1, shift_operator(lazy,\
    \ node_length(node) / 2));\n        _journal.touch(node);\n        _journal[node].has_lazy\
    \ = false;\n    }\n\n    // Ancestor tags are newer than the tags stored below\
    \ them. Carry their\n    // composition down instead of pushing (and journaling)\
    \ nodes for a query.\n    T prod_node(int node, int start, int length, int left,\
    \ int right,\n                const F& inherited, bool has_inherited) const {\n\
    \        const Node& current = _journal[node];\n        if (left <= start && start\
    \ + length <= right) {\n            return has_inherited ? mapping_at(inherited,\
    \ current.value, 0) : current.value;\n        }\n        F lazy = inherited;\n\
    \        bool has_lazy = has_inherited || current.has_lazy;\n        if (current.has_lazy)\
    \ {\n            lazy = has_inherited ? ActedMonoid::op_comp(inherited, current.lazy)\
    \ : current.lazy;\n        }\n        int half = length / 2;\n        int middle\
    \ = start + half;\n        if (right <= middle) {\n            return prod_node(node\
    \ << 1, start, half, left, right, lazy, has_lazy);\n        }\n        F right_lazy\
    \ = shift_operator(lazy, half);\n        if (middle <= left) {\n            return\
    \ prod_node(node << 1 | 1, middle, half, left, right, right_lazy, has_lazy);\n\
    \        }\n        return ActedMonoid::op(\n            prod_node(node << 1,\
    \ start, half, left, right, lazy, has_lazy),\n            prod_node(node << 1\
    \ | 1, middle, half, left, right, right_lazy, has_lazy)\n        );\n    }\n\n\
    \    template <class U>\n    void build(const std::vector<U>& values) {\n    \
    \    _n = int(values.size());\n        _size = int(m1une::math::bit_ceil(static_cast<unsigned\
    \ int>(_n)));\n        _log = std::countr_zero(unsigned(_size));\n        _journal.nodes.assign(2\
    \ * _size, Node());\n        _journal.saved_epoch.assign(_journal.nodes.size(),\
    \ 0);\n        for (int index = 0; index < _n; ++index) {\n            _journal[_size\
    \ + index].value = make_value(values[index], index);\n        }\n        for (int\
    \ node = _size - 1; node > 0; --node) {\n            _journal[node].value = ActedMonoid::op(\n\
    \                _journal[node << 1].value,\n                _journal[node <<\
    \ 1 | 1].value\n            );\n        }\n    }\n\n   public:\n    RollbackLazySegtree()\
    \ { build(std::vector<T>()); }\n    explicit RollbackLazySegtree(int n) {\n  \
    \      assert(0 <= n);\n        build(std::vector<T>(n, ActedMonoid::id()));\n\
    \    }\n    explicit RollbackLazySegtree(const std::vector<T>& values) { build(values);\
    \ }\n    explicit RollbackLazySegtree(std::vector<T>&& values) { build(values);\
    \ }\n\n    template <class U>\n        requires(!std::same_as<U, T>)\n    explicit\
    \ RollbackLazySegtree(const std::vector<U>& values) { build(values); }\n\n   \
    \ int size() const { return _n; }\n    bool empty() const { return _n == 0; }\n\
    \    std::size_t node_count() const { return _journal.nodes.size(); }\n\n    void\
    \ set(int pos, T value) {\n        assert(0 <= pos && pos < _n);\n        int\
    \ node = pos + _size;\n        for (int level = _log; level >= 1; --level) push(node\
    \ >> level);\n        _journal.touch(node);\n        _journal[node].value = std::move(value);\n\
    \        for (int level = 1; level <= _log; ++level) update(node >> level);\n\
    \    }\n\n    void set_inplace(int pos, T value) { set(pos, std::move(value));\
    \ }\n\n    T get(int pos) const {\n        assert(0 <= pos && pos < _n);\n   \
    \     return prod(pos, pos + 1);\n    }\n\n    T operator[](int pos) const { return\
    \ get(pos); }\n\n    T prod(int left, int right) const {\n        assert(0 <=\
    \ left && left <= right && right <= _n);\n        if (left == right) return ActedMonoid::id();\n\
    \        return prod_node(1, 0, _size, left, right, ActedMonoid::op_id(), false);\n\
    \    }\n\n    T all_prod() const { return _journal[1].value; }\n\n    std::vector<T>\
    \ to_vector() const { return to_vector(0, _n); }\n\n    std::vector<T> to_vector(int\
    \ left, int right) const {\n        assert(0 <= left && left <= right && right\
    \ <= _n);\n        if (left == right) return {};\n        std::vector<T> result;\n\
    \        result.reserve(right - left);\n        // Carry pending actions to the\
    \ leaves without touching the journal.\n        auto collect = [&](auto&& self,\
    \ int node, int start, int length,\n                           const F& inherited,\
    \ bool active) -> void {\n            const Node& current = _journal[node];\n\
    \            if (length == 1) {\n                result.push_back(active ? mapping_at(inherited,\
    \ current.value, 0) : current.value);\n                return;\n            }\n\
    \            F lazy = inherited;\n            if (current.has_lazy) {\n      \
    \          lazy = active ? ActedMonoid::op_comp(inherited, current.lazy) : current.lazy;\n\
    \                active = true;\n            }\n            int half = length\
    \ / 2, middle = start + half;\n            if (left < middle) self(self, node\
    \ << 1, start, half, lazy, active);\n            if (middle < right) {\n     \
    \           self(self, node << 1 | 1, middle, half,\n                     active\
    \ ? shift_operator(lazy, half) : lazy, active);\n            }\n        };\n \
    \       collect(collect, 1, 0, _size, ActedMonoid::op_id(), false);\n        return\
    \ result;\n    }\n\n    void apply(int pos, const F& f) {\n        assert(0 <=\
    \ pos && pos < _n);\n        int node = pos + _size;\n        for (int level =\
    \ _log; level >= 1; --level) push(node >> level);\n        _journal.touch(node);\n\
    \        _journal[node].value = mapping_at(f, _journal[node].value, 0);\n    \
    \    for (int level = 1; level <= _log; ++level) update(node >> level);\n    }\n\
    \n    void apply(int left, int right, const F& f) {\n        assert(0 <= left\
    \ && left <= right && right <= _n);\n        if (left == right) return;\n    \
    \    int base_left = left;\n        left += _size;\n        right += _size;\n\
    \        for (int level = _log; level >= 1; --level) {\n            if (((left\
    \ >> level) << level) != left) push(left >> level);\n            if (((right >>\
    \ level) << level) != right) push((right - 1) >> level);\n        }\n        int\
    \ saved_left = left;\n        int saved_right = right;\n        while (left <\
    \ right) {\n            if (left & 1) {\n                all_apply(left, shift_operator(f,\
    \ node_left(left) - base_left));\n                ++left;\n            }\n   \
    \         if (right & 1) {\n                --right;\n                all_apply(right,\
    \ shift_operator(f, node_left(right) - base_left));\n            }\n         \
    \   left >>= 1;\n            right >>= 1;\n        }\n        left = saved_left;\n\
    \        right = saved_right;\n        for (int level = 1; level <= _log; ++level)\
    \ {\n            int left_node = left >> level;\n            int right_node =\
    \ (right - 1) >> level;\n            bool update_left = (left_node << level) !=\
    \ left;\n            if (update_left) update(left_node);\n            if (((right\
    \ >> level) << level) != right &&\n                (!update_left || right_node\
    \ != left_node)) update(right_node);\n        }\n    }\n\n    void apply_inplace(int\
    \ pos, const F& f) { apply(pos, f); }\n    void apply_inplace(int left, int right,\
    \ const F& f) { apply(left, right, f); }\n\n    template <class Predicate>\n \
    \   int max_right(int left, Predicate predicate) {\n        assert(0 <= left &&\
    \ left <= _n);\n        assert(predicate(ActedMonoid::id()));\n        if (left\
    \ == _n) return _n;\n        int node = left + _size;\n        for (int level\
    \ = _log; level >= 1; --level) push(node >> level);\n        T product = ActedMonoid::id();\n\
    \        do {\n            node >>= std::countr_zero(unsigned(node));\n      \
    \      T next = ActedMonoid::op(product, _journal[node].value);\n            if\
    \ (!predicate(next)) {\n                while (node < _size) {\n             \
    \       push(node);\n                    node <<= 1;\n                    next\
    \ = ActedMonoid::op(product, _journal[node].value);\n                    if (predicate(next))\
    \ {\n                        product = std::move(next);\n                    \
    \    ++node;\n                    }\n                }\n                return\
    \ node - _size;\n            }\n            product = std::move(next);\n     \
    \       ++node;\n        } while ((node & -node) != node);\n        return _n;\n\
    \    }\n\n    template <class Predicate>\n    int min_left(int right, Predicate\
    \ predicate) {\n        assert(0 <= right && right <= _n);\n        assert(predicate(ActedMonoid::id()));\n\
    \        if (right == 0) return 0;\n        int node = right + _size;\n      \
    \  for (int level = _log; level >= 1; --level) push((node - 1) >> level);\n  \
    \      T product = ActedMonoid::id();\n        do {\n            --node;\n   \
    \         // An all-ones index climbs to the root, never past it.\n          \
    \  node >>= std::countr_one(unsigned(node));\n            if (node == 0) node\
    \ = 1;\n            T next = ActedMonoid::op(_journal[node].value, product);\n\
    \            if (!predicate(next)) {\n                while (node < _size) {\n\
    \                    push(node);\n                    node = node << 1 | 1;\n\
    \                    next = ActedMonoid::op(_journal[node].value, product);\n\
    \                    if (predicate(next)) {\n                        product =\
    \ std::move(next);\n                        --node;\n                    }\n \
    \               }\n                return node + 1 - _size;\n            }\n \
    \           product = std::move(next);\n        } while ((node & -node) != node);\n\
    \        return 0;\n    }\n\n    int snapshot() { return _journal.snapshot();\
    \ }\n    int snapshot_count() const { return _journal.snapshot_count(); }\n  \
    \  void reserve_snapshots(int count) { _journal.reserve_snapshots(count); }\n\
    \    void rollback(int state) { _journal.rollback(state); }\n    void clear_history()\
    \ { _journal.clear_history(); }\n    void release() { _n = 0; _size = 1; _log\
    \ = 0; _journal.clear(); }\n};\n\n}  // namespace ds\n}  // namespace m1une\n\n\
    \n"
  code: "#ifndef M1UNE_DS_SEGTREE_ROLLBACK_LAZY_SEGTREE_HPP\n#define M1UNE_DS_SEGTREE_ROLLBACK_LAZY_SEGTREE_HPP\
    \ 1\n\n#include <bit>\n#include <cassert>\n#include <concepts>\n#include <utility>\n\
    #include <vector>\n\n#include \"../../acted_monoid/concept.hpp\"\n#include \"\
    ../../math/bit_ceil.hpp\"\n#include \"../detail/rollback_journal.hpp\"\n\nnamespace\
    \ m1une {\nnamespace ds {\n\ntemplate <m1une::acted_monoid::IsActedMonoid ActedMonoid>\n\
    struct RollbackLazySegtree {\n    using T = typename ActedMonoid::value_type;\n\
    \    using F = typename ActedMonoid::operator_type;\n\n   private:\n    struct\
    \ Node {\n        T value = ActedMonoid::id();\n        F lazy = ActedMonoid::op_id();\n\
    \        bool has_lazy = false;\n    };\n\n    int _n = 0;\n    int _size = 1;\n\
    \    int _log = 0;\n    detail::RollbackJournal<Node> _journal;\n\n    static\
    \ T mapping_at(const F& f, const T& value, long long ordinal) {\n        if constexpr\
    \ (requires(F g, T x, long long i) { ActedMonoid::mapping(g, x, i); }) {\n   \
    \         return ActedMonoid::mapping(f, value, ordinal);\n        } else {\n\
    \            return ActedMonoid::mapping(f, value);\n        }\n    }\n\n    static\
    \ F shift_operator(const F& f, long long ordinal) {\n        if constexpr (requires(F\
    \ g, long long i) { ActedMonoid::op_shift(g, i); }) {\n            return ActedMonoid::op_shift(f,\
    \ ordinal);\n        } else {\n            return f;\n        }\n    }\n\n   \
    \ template <class U>\n    static T make_value(const U& value, int index) {\n \
    \       if constexpr (requires(U x) { ActedMonoid::make(x); }) {\n           \
    \ return ActedMonoid::make(value);\n        } else if constexpr (requires(U x,\
    \ int i) { ActedMonoid::make(x, i); }) {\n            return ActedMonoid::make(value,\
    \ index);\n        } else {\n            return static_cast<T>(value);\n     \
    \   }\n    }\n\n    int node_length(int node) const {\n        int level = std::bit_width(static_cast<unsigned\
    \ int>(node)) - 1;\n        return _size >> level;\n    }\n\n    int node_left(int\
    \ node) const {\n        int level = std::bit_width(static_cast<unsigned int>(node))\
    \ - 1;\n        int length = _size >> level;\n        return (node - (1 << level))\
    \ * length;\n    }\n\n    void update(int node) {\n        _journal.touch(node);\n\
    \        _journal[node].value = ActedMonoid::op(\n            _journal[node <<\
    \ 1].value,\n            _journal[node << 1 | 1].value\n        );\n    }\n\n\
    \    void all_apply(int node, const F& f) {\n        _journal.touch(node);\n \
    \       _journal[node].value = mapping_at(f, _journal[node].value, 0);\n     \
    \   if (node < _size) {\n            _journal[node].lazy = _journal[node].has_lazy\n\
    \                ? ActedMonoid::op_comp(f, _journal[node].lazy) : f;\n       \
    \     _journal[node].has_lazy = true;\n        }\n    }\n\n    void push(int node)\
    \ {\n        if (!_journal[node].has_lazy) return;\n        F lazy = _journal[node].lazy;\n\
    \        all_apply(node << 1, lazy);\n        all_apply(node << 1 | 1, shift_operator(lazy,\
    \ node_length(node) / 2));\n        _journal.touch(node);\n        _journal[node].has_lazy\
    \ = false;\n    }\n\n    // Ancestor tags are newer than the tags stored below\
    \ them. Carry their\n    // composition down instead of pushing (and journaling)\
    \ nodes for a query.\n    T prod_node(int node, int start, int length, int left,\
    \ int right,\n                const F& inherited, bool has_inherited) const {\n\
    \        const Node& current = _journal[node];\n        if (left <= start && start\
    \ + length <= right) {\n            return has_inherited ? mapping_at(inherited,\
    \ current.value, 0) : current.value;\n        }\n        F lazy = inherited;\n\
    \        bool has_lazy = has_inherited || current.has_lazy;\n        if (current.has_lazy)\
    \ {\n            lazy = has_inherited ? ActedMonoid::op_comp(inherited, current.lazy)\
    \ : current.lazy;\n        }\n        int half = length / 2;\n        int middle\
    \ = start + half;\n        if (right <= middle) {\n            return prod_node(node\
    \ << 1, start, half, left, right, lazy, has_lazy);\n        }\n        F right_lazy\
    \ = shift_operator(lazy, half);\n        if (middle <= left) {\n            return\
    \ prod_node(node << 1 | 1, middle, half, left, right, right_lazy, has_lazy);\n\
    \        }\n        return ActedMonoid::op(\n            prod_node(node << 1,\
    \ start, half, left, right, lazy, has_lazy),\n            prod_node(node << 1\
    \ | 1, middle, half, left, right, right_lazy, has_lazy)\n        );\n    }\n\n\
    \    template <class U>\n    void build(const std::vector<U>& values) {\n    \
    \    _n = int(values.size());\n        _size = int(m1une::math::bit_ceil(static_cast<unsigned\
    \ int>(_n)));\n        _log = std::countr_zero(unsigned(_size));\n        _journal.nodes.assign(2\
    \ * _size, Node());\n        _journal.saved_epoch.assign(_journal.nodes.size(),\
    \ 0);\n        for (int index = 0; index < _n; ++index) {\n            _journal[_size\
    \ + index].value = make_value(values[index], index);\n        }\n        for (int\
    \ node = _size - 1; node > 0; --node) {\n            _journal[node].value = ActedMonoid::op(\n\
    \                _journal[node << 1].value,\n                _journal[node <<\
    \ 1 | 1].value\n            );\n        }\n    }\n\n   public:\n    RollbackLazySegtree()\
    \ { build(std::vector<T>()); }\n    explicit RollbackLazySegtree(int n) {\n  \
    \      assert(0 <= n);\n        build(std::vector<T>(n, ActedMonoid::id()));\n\
    \    }\n    explicit RollbackLazySegtree(const std::vector<T>& values) { build(values);\
    \ }\n    explicit RollbackLazySegtree(std::vector<T>&& values) { build(values);\
    \ }\n\n    template <class U>\n        requires(!std::same_as<U, T>)\n    explicit\
    \ RollbackLazySegtree(const std::vector<U>& values) { build(values); }\n\n   \
    \ int size() const { return _n; }\n    bool empty() const { return _n == 0; }\n\
    \    std::size_t node_count() const { return _journal.nodes.size(); }\n\n    void\
    \ set(int pos, T value) {\n        assert(0 <= pos && pos < _n);\n        int\
    \ node = pos + _size;\n        for (int level = _log; level >= 1; --level) push(node\
    \ >> level);\n        _journal.touch(node);\n        _journal[node].value = std::move(value);\n\
    \        for (int level = 1; level <= _log; ++level) update(node >> level);\n\
    \    }\n\n    void set_inplace(int pos, T value) { set(pos, std::move(value));\
    \ }\n\n    T get(int pos) const {\n        assert(0 <= pos && pos < _n);\n   \
    \     return prod(pos, pos + 1);\n    }\n\n    T operator[](int pos) const { return\
    \ get(pos); }\n\n    T prod(int left, int right) const {\n        assert(0 <=\
    \ left && left <= right && right <= _n);\n        if (left == right) return ActedMonoid::id();\n\
    \        return prod_node(1, 0, _size, left, right, ActedMonoid::op_id(), false);\n\
    \    }\n\n    T all_prod() const { return _journal[1].value; }\n\n    std::vector<T>\
    \ to_vector() const { return to_vector(0, _n); }\n\n    std::vector<T> to_vector(int\
    \ left, int right) const {\n        assert(0 <= left && left <= right && right\
    \ <= _n);\n        if (left == right) return {};\n        std::vector<T> result;\n\
    \        result.reserve(right - left);\n        // Carry pending actions to the\
    \ leaves without touching the journal.\n        auto collect = [&](auto&& self,\
    \ int node, int start, int length,\n                           const F& inherited,\
    \ bool active) -> void {\n            const Node& current = _journal[node];\n\
    \            if (length == 1) {\n                result.push_back(active ? mapping_at(inherited,\
    \ current.value, 0) : current.value);\n                return;\n            }\n\
    \            F lazy = inherited;\n            if (current.has_lazy) {\n      \
    \          lazy = active ? ActedMonoid::op_comp(inherited, current.lazy) : current.lazy;\n\
    \                active = true;\n            }\n            int half = length\
    \ / 2, middle = start + half;\n            if (left < middle) self(self, node\
    \ << 1, start, half, lazy, active);\n            if (middle < right) {\n     \
    \           self(self, node << 1 | 1, middle, half,\n                     active\
    \ ? shift_operator(lazy, half) : lazy, active);\n            }\n        };\n \
    \       collect(collect, 1, 0, _size, ActedMonoid::op_id(), false);\n        return\
    \ result;\n    }\n\n    void apply(int pos, const F& f) {\n        assert(0 <=\
    \ pos && pos < _n);\n        int node = pos + _size;\n        for (int level =\
    \ _log; level >= 1; --level) push(node >> level);\n        _journal.touch(node);\n\
    \        _journal[node].value = mapping_at(f, _journal[node].value, 0);\n    \
    \    for (int level = 1; level <= _log; ++level) update(node >> level);\n    }\n\
    \n    void apply(int left, int right, const F& f) {\n        assert(0 <= left\
    \ && left <= right && right <= _n);\n        if (left == right) return;\n    \
    \    int base_left = left;\n        left += _size;\n        right += _size;\n\
    \        for (int level = _log; level >= 1; --level) {\n            if (((left\
    \ >> level) << level) != left) push(left >> level);\n            if (((right >>\
    \ level) << level) != right) push((right - 1) >> level);\n        }\n        int\
    \ saved_left = left;\n        int saved_right = right;\n        while (left <\
    \ right) {\n            if (left & 1) {\n                all_apply(left, shift_operator(f,\
    \ node_left(left) - base_left));\n                ++left;\n            }\n   \
    \         if (right & 1) {\n                --right;\n                all_apply(right,\
    \ shift_operator(f, node_left(right) - base_left));\n            }\n         \
    \   left >>= 1;\n            right >>= 1;\n        }\n        left = saved_left;\n\
    \        right = saved_right;\n        for (int level = 1; level <= _log; ++level)\
    \ {\n            int left_node = left >> level;\n            int right_node =\
    \ (right - 1) >> level;\n            bool update_left = (left_node << level) !=\
    \ left;\n            if (update_left) update(left_node);\n            if (((right\
    \ >> level) << level) != right &&\n                (!update_left || right_node\
    \ != left_node)) update(right_node);\n        }\n    }\n\n    void apply_inplace(int\
    \ pos, const F& f) { apply(pos, f); }\n    void apply_inplace(int left, int right,\
    \ const F& f) { apply(left, right, f); }\n\n    template <class Predicate>\n \
    \   int max_right(int left, Predicate predicate) {\n        assert(0 <= left &&\
    \ left <= _n);\n        assert(predicate(ActedMonoid::id()));\n        if (left\
    \ == _n) return _n;\n        int node = left + _size;\n        for (int level\
    \ = _log; level >= 1; --level) push(node >> level);\n        T product = ActedMonoid::id();\n\
    \        do {\n            node >>= std::countr_zero(unsigned(node));\n      \
    \      T next = ActedMonoid::op(product, _journal[node].value);\n            if\
    \ (!predicate(next)) {\n                while (node < _size) {\n             \
    \       push(node);\n                    node <<= 1;\n                    next\
    \ = ActedMonoid::op(product, _journal[node].value);\n                    if (predicate(next))\
    \ {\n                        product = std::move(next);\n                    \
    \    ++node;\n                    }\n                }\n                return\
    \ node - _size;\n            }\n            product = std::move(next);\n     \
    \       ++node;\n        } while ((node & -node) != node);\n        return _n;\n\
    \    }\n\n    template <class Predicate>\n    int min_left(int right, Predicate\
    \ predicate) {\n        assert(0 <= right && right <= _n);\n        assert(predicate(ActedMonoid::id()));\n\
    \        if (right == 0) return 0;\n        int node = right + _size;\n      \
    \  for (int level = _log; level >= 1; --level) push((node - 1) >> level);\n  \
    \      T product = ActedMonoid::id();\n        do {\n            --node;\n   \
    \         // An all-ones index climbs to the root, never past it.\n          \
    \  node >>= std::countr_one(unsigned(node));\n            if (node == 0) node\
    \ = 1;\n            T next = ActedMonoid::op(_journal[node].value, product);\n\
    \            if (!predicate(next)) {\n                while (node < _size) {\n\
    \                    push(node);\n                    node = node << 1 | 1;\n\
    \                    next = ActedMonoid::op(_journal[node].value, product);\n\
    \                    if (predicate(next)) {\n                        product =\
    \ std::move(next);\n                        --node;\n                    }\n \
    \               }\n                return node + 1 - _size;\n            }\n \
    \           product = std::move(next);\n        } while ((node & -node) != node);\n\
    \        return 0;\n    }\n\n    int snapshot() { return _journal.snapshot();\
    \ }\n    int snapshot_count() const { return _journal.snapshot_count(); }\n  \
    \  void reserve_snapshots(int count) { _journal.reserve_snapshots(count); }\n\
    \    void rollback(int state) { _journal.rollback(state); }\n    void clear_history()\
    \ { _journal.clear_history(); }\n    void release() { _n = 0; _size = 1; _log\
    \ = 0; _journal.clear(); }\n};\n\n}  // namespace ds\n}  // namespace m1une\n\n\
    #endif  // M1UNE_DS_SEGTREE_ROLLBACK_LAZY_SEGTREE_HPP\n"
  dependsOn:
  - acted_monoid/concept.hpp
  - math/bit_ceil.hpp
  - ds/detail/rollback_journal.hpp
  isVerificationFile: false
  path: ds/segtree/rollback_lazy_segtree.hpp
  requiredBy: []
  timestamp: '2026-12-25 01:10:31+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/ds/rollback_counterparts.test.cpp
  - verify/ds/segtree/rollback_lazy_segtree.test.cpp
documentation_of: ds/segtree/rollback_lazy_segtree.hpp
layout: document
title: Rollback Lazy Segment Tree
---

## Overview

`RollbackLazySegtree<ActedMonoid>` provides point assignment, range actions,
range products, and registered-snapshot rollback. `ActedMonoid` must satisfy
`m1une::acted_monoid::IsActedMonoid`.

## Methods

Constructors and read-only methods follow the corresponding mutable structure.

| Method | Description | Complexity |
| --- | --- | --- |
| `void set(int pos, T value)`, `void set_inplace(int pos, T value)` | Assigns one point. | $O(\log N)$ |
| `void apply(int pos, const F& f)`, `void apply(int left, int right, const F& f)` | Applies an action to a point or `[left, right)`. | $O(\log N)$ |
| `void apply_inplace(...)` | Aliases of `apply`. | $O(\log N)$ |
| `T get(int pos) const`, `T operator[](int pos) const` | Reads one point without pushing lazy tags or saving rollback data. | $O(\log N)$ |
| `T prod(int left, int right) const` | Returns the product on `[left, right)` without pushing lazy tags or saving rollback data. | $O(\log N)$ |
| `std::vector<T> to_vector() const` | Reads all leaves without saving rollback data. | $O(N)$ |
| `std::vector<T> to_vector(int left, int right) const` | Reads the leaves in `[left, right)` without saving rollback data. | $O(right-left+\log N)$ |
| `int snapshot()` | Registers the current state and returns its token. | $O(1)$ |
| `int snapshot_count() const` | Returns the number of active snapshots. | $O(1)$ |
| `void reserve_snapshots(int count)` | Reserves snapshot tokens. | $O(H)$ |
| `void rollback(int state)` | Restores a current-path snapshot. | $O(F)$ total |
| `void clear_history()`, `void release()` | Releases saved states, or all states. | $O(F)$ |


## Snapshot Semantics

Updates made before the first `snapshot()` retain no rollback data. A snapshot token is positive and valid only on the current path. `rollback(state)` restores that registered state, keeps it active, and invalidates newer snapshots. `clear_history()` commits the current state and invalidates every token. No per-update reversal operation is provided.

Within one snapshot interval, a tree node is saved only before its first mutation.
`get`, `operator[]`, `prod`, and `to_vector` carry pending actions through the query instead
of mutating nodes. Other traversal methods may still push lazy tags and save
nodes. Range updates recompute each affected ancestor at most once.

The bounds above count acted-monoid operations and copies as $O(1)$. For an
aggregate containing $B$ per-bit counts, for example, updates and range products
take $O(B\log N)$ time. Rollback storage is proportional to the number of nodes
saved across active snapshot intervals, multiplied by the node size.

## Example

```cpp
#include "acted_monoid/range_add_range_sum.hpp"
#include "ds/segtree/rollback_lazy_segtree.hpp"

#include <vector>

using AM = m1une::acted_monoid::RangeAddRangeSum<long long>;
m1une::ds::RollbackLazySegtree<AM> seg(std::vector<long long>{1, 2, 3});
int state = seg.snapshot();
seg.apply(0, 2, 5);
seg.rollback(state);
assert(seg.all_prod().sum == 6);
```
