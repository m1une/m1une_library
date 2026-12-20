---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: acted_monoid/concept.hpp
    title: Acted Monoid Concept
  - icon: ':heavy_check_mark:'
    path: ds/detail/dynamic_array_common.hpp
    title: ds/detail/dynamic_array_common.hpp
  - icon: ':heavy_check_mark:'
    path: ds/detail/rollback_journal.hpp
    title: ds/detail/rollback_journal.hpp
  _extendedRequiredBy: []
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/ds/rollback_counterparts.test.cpp
    title: verify/ds/rollback_counterparts.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 1 \"ds/dynamic_array/rollback_dynamic_lazy_monoid_array.hpp\"\
    \n\n\n\n#include <cassert>\n#include <chrono>\n#include <concepts>\n#include <cstdint>\n\
    #include <deque>\n#include <initializer_list>\n#include <type_traits>\n#include\
    \ <utility>\n#include <vector>\n\n#line 1 \"acted_monoid/concept.hpp\"\n\n\n\n\
    #line 5 \"acted_monoid/concept.hpp\"\n\nnamespace m1une {\nnamespace acted_monoid\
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
    };\n\n}  // namespace acted_monoid\n}  // namespace m1une\n\n\n#line 1 \"ds/detail/dynamic_array_common.hpp\"\
    \n\n\n\n#line 5 \"ds/detail/dynamic_array_common.hpp\"\n#include <cstddef>\n#line\
    \ 7 \"ds/detail/dynamic_array_common.hpp\"\n#include <limits>\n#line 11 \"ds/detail/dynamic_array_common.hpp\"\
    \n\nnamespace m1une {\nnamespace ds {\nnamespace detail {\n\ntemplate <class M>\n\
    inline constexpr bool array_commutative = [] {\n    if constexpr (requires { M::commutative;\
    \ }) return bool(M::commutative);\n    else return false;\n}();\n\nstruct EmptyArrayProduct\
    \ {};\n\ntemplate <class M>\nusing ArrayReverseProduct = std::conditional_t<array_commutative<M>,\
    \ EmptyArrayProduct, typename M::value_type>;\n\ntemplate <class M>\nArrayReverseProduct<M>\
    \ array_reverse_product(const typename M::value_type& value) {\n    if constexpr\
    \ (array_commutative<M>) return {};\n    else return value;\n}\n\n// Sample a\
    \ fresh rank for each join. Reusing fixed priorities would turn\n// repeated concatenation\
    \ of the same sequence into a chain.\ninline int array_random_rank(std::uint32_t&\
    \ state, int size) {\n    state ^= state << 13;\n    state ^= state >> 17;\n \
    \   state ^= state << 5;\n    return int((std::uint64_t(state) * size) >> 32);\n\
    }\n\n// An erased range is a detached tree. Reclaim one node per allocation\n\
    // without walking the entire range at erase time. Zero is the sentinel.\ntemplate\
    \ <class Node>\nclass DynamicArrayPool {\n    std::vector<Node> nodes;\n    int\
    \ free_head = 0;\n\n   public:\n    DynamicArrayPool() : nodes(1) {}\n\n    Node&\
    \ operator[](int t) { return nodes[t]; }\n    const Node& operator[](int t) const\
    \ { return nodes[t]; }\n\n    // Keep some growth room after a bulk build. Otherwise\
    \ inserting even\n    // one element can move the whole tree and briefly keep\
    \ two copies alive.\n    void reserve(std::size_t n) {\n        std::size_t extra\
    \ = n / 8;\n        if (n <= nodes.max_size() && extra <= nodes.max_size() - n)\
    \ n += extra;\n        nodes.reserve(n);\n    }\n\n    void clear() {\n      \
    \  nodes.clear();\n        nodes.emplace_back();\n        free_head = 0;\n   \
    \ }\n\n    void recycle(int root) {\n        if (!root) return;\n        // Only\
    \ detached roots use the count field as a free-list link.\n        nodes[root].count\
    \ = free_head;\n        free_head = root;\n    }\n\n    int add(Node node) {\n\
    \        if (!free_head) {\n            assert(nodes.size() < std::size_t(std::numeric_limits<int>::max()));\n\
    \            nodes.push_back(std::move(node));\n            return int(nodes.size())\
    \ - 1;\n        }\n        int t = free_head;\n        free_head = nodes[t].count;\n\
    \        recycle(nodes[t].l);\n        recycle(nodes[t].r);\n        nodes[t]\
    \ = std::move(node);\n        return t;\n    }\n};\n\n}  // namespace detail\n\
    }  // namespace ds\n}  // namespace m1une\n\n\n#line 1 \"ds/detail/rollback_journal.hpp\"\
    \n\n\n\n#include <algorithm>\n#line 11 \"ds/detail/rollback_journal.hpp\"\n\n\
    namespace m1une {\nnamespace ds {\nnamespace detail {\n\ntemplate <class Node,\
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
    \ ds\n}  // namespace m1une\n\n\n#line 17 \"ds/dynamic_array/rollback_dynamic_lazy_monoid_array.hpp\"\
    \n\nnamespace m1une {\nnamespace ds {\n\ntemplate <m1une::acted_monoid::IsActedMonoid\
    \ ActedMonoid>\nstruct RollbackDynamicLazyMonoidArray {\n    using T = typename\
    \ ActedMonoid::value_type;\n    using F = typename ActedMonoid::operator_type;\n\
    \n   private:\n    static constexpr bool value_commutative = detail::array_commutative<ActedMonoid>;\n\
    \    using ReverseProduct = detail::ArrayReverseProduct<ActedMonoid>;\n\n    struct\
    \ Node {\n        T val;\n        T prod;\n        [[no_unique_address]] ReverseProduct\
    \ rprod;\n        F lazy;\n        bool rev;\n        bool has_lazy;\n       \
    \ int count;\n        int l, r;\n\n        Node()\n            : val(ActedMonoid::id()),\n\
    \              prod(ActedMonoid::id()),\n              rprod(detail::array_reverse_product<ActedMonoid>(prod)),\n\
    \              lazy(ActedMonoid::op_id()),\n              rev(false),\n      \
    \        has_lazy(false),\n              count(0),\n              l(0),\n    \
    \          r(0) {}\n\n        explicit Node(T value)\n            : val(std::move(value)),\n\
    \              prod(val),\n              rprod(detail::array_reverse_product<ActedMonoid>(val)),\n\
    \              lazy(ActedMonoid::op_id()),\n              rev(false),\n      \
    \        has_lazy(false),\n              count(1),\n              l(0),\n    \
    \          r(0) {}\n    };\n\n    // A large change log must not double its storage\
    \ at a capacity boundary.\n    detail::RollbackJournal<Node, std::deque> _journal;\n\
    \    struct StateCheckpoint { int root; int free_head; };\n    std::vector<StateCheckpoint>\
    \ _state_checkpoints;\n    int root;\n    int free_head;\n    std::uint32_t rng_state;\n\
    \n    int node_count(int t) const { return _journal[t].count; }\n\n    template\
    \ <typename U>\n    static T make_value(const U& value) {\n        if constexpr\
    \ (requires(U x) { ActedMonoid::make(x); }) {\n            return ActedMonoid::make(value);\n\
    \        } else {\n            return static_cast<T>(value);\n        }\n    }\n\
    \n    static T mapping_at(const F& f, const T& value, long long ord) {\n     \
    \   if constexpr (requires(F g, T x, long long i) { ActedMonoid::mapping(g, x,\
    \ i); }) {\n            return ActedMonoid::mapping(f, value, ord);\n        }\
    \ else {\n            return ActedMonoid::mapping(f, value);\n        }\n    }\n\
    \n    static F shift_operator(const F& f, long long ord) {\n        if constexpr\
    \ (requires(F g, long long i) { ActedMonoid::op_shift(g, i); }) {\n          \
    \  return ActedMonoid::op_shift(f, ord);\n        } else {\n            return\
    \ f;\n        }\n    }\n\n    static F reverse_operator(const F& f, long long\
    \ size) {\n        if constexpr (requires(F g, long long n) { ActedMonoid::op_reverse(g,\
    \ n); }) {\n            return ActedMonoid::op_reverse(f, size);\n        } else\
    \ {\n            return f;\n        }\n    }\n\n    // A detached root uses its\
    \ count as the next free link. Journal each\n    // overwritten link so even partial\
    \ reuse can be rolled back.\n    void release_subtree(int t) {\n        if (!t)\
    \ return;\n        _journal.touch(t);\n        _journal[t].count = free_head;\n\
    \        free_head = t;\n    }\n\n    int add_node(Node node) {\n        if (!free_head)\
    \ return _journal.emplace(std::move(node));\n        int t = free_head;\n    \
    \    _journal.touch(t);\n        free_head = _journal[t].count;\n        release_subtree(_journal[t].l);\n\
    \        release_subtree(_journal[t].r);\n        _journal[t] = std::move(node);\n\
    \        return t;\n    }\n\n    int new_node(T value) { return add_node(Node(std::move(value)));\
    \ }\n\n    void update(int t) {\n        if (!t) return;\n        _journal.touch(t);\n\
    \        int l = _journal[t].l;\n        int r = _journal[t].r;\n        _journal[t].count\
    \ = 1 + node_count(l) + node_count(r);\n        _journal[t].prod = ActedMonoid::op(ActedMonoid::op(_journal[l].prod,\
    \ _journal[t].val), _journal[r].prod);\n        if constexpr (!value_commutative)\
    \ {\n            _journal[t].rprod = ActedMonoid::op(ActedMonoid::op(_journal[r].rprod,\
    \ _journal[t].val), _journal[l].rprod);\n        }\n    }\n\n    void all_apply(int\
    \ t, const F& f) {\n        if (!t) return;\n        _journal.touch(t);\n    \
    \    int left_count = node_count(_journal[t].l);\n        _journal[t].val = mapping_at(f,\
    \ _journal[t].val, left_count);\n        _journal[t].prod = mapping_at(f, _journal[t].prod,\
    \ 0);\n        if constexpr (!value_commutative) {\n            _journal[t].rprod\
    \ = mapping_at(reverse_operator(f, node_count(t)), _journal[t].rprod, 0);\n  \
    \      }\n        _journal[t].lazy = ActedMonoid::op_comp(f, _journal[t].lazy);\n\
    \        _journal[t].has_lazy = true;\n    }\n\n    void apply_reverse(int t)\
    \ {\n        if (!t) return;\n        _journal.touch(t);\n        std::swap(_journal[t].l,\
    \ _journal[t].r);\n        _journal[t].rev = !_journal[t].rev;\n        if constexpr\
    \ (!value_commutative) {\n            std::swap(_journal[t].prod, _journal[t].rprod);\n\
    \        }\n        if (_journal[t].has_lazy) {\n            _journal[t].lazy\
    \ = reverse_operator(_journal[t].lazy, node_count(t));\n        }\n    }\n\n \
    \   void push(int t) {\n        if (!t) return;\n        _journal.touch(t);\n\
    \        if (_journal[t].rev) {\n            apply_reverse(_journal[t].l);\n \
    \           apply_reverse(_journal[t].r);\n            _journal[t].rev = false;\n\
    \        }\n        if (_journal[t].has_lazy) {\n            all_apply(_journal[t].l,\
    \ _journal[t].lazy);\n            all_apply(_journal[t].r, shift_operator(_journal[t].lazy,\
    \ node_count(_journal[t].l) + 1));\n            _journal[t].lazy = ActedMonoid::op_id();\n\
    \            _journal[t].has_lazy = false;\n        }\n    }\n\n    void split(int\
    \ t, int pos, int& l, int& r) {\n        if (!t) {\n            l = r = 0;\n \
    \           return;\n        }\n        if (pos == 0) {\n            l = 0;\n\
    \            r = t;\n            return;\n        }\n        if (pos == node_count(t))\
    \ {\n            l = t;\n            r = 0;\n            return;\n        }\n\
    \        _journal.touch(t);\n        push(t);\n        int left_count = node_count(_journal[t].l);\n\
    \        if (pos == left_count) {\n            l = _journal[t].l;\n          \
    \  _journal[t].l = 0;\n            update(t);\n            r = t;\n          \
    \  return;\n        }\n        if (pos == left_count + 1) {\n            r = _journal[t].r;\n\
    \            _journal[t].r = 0;\n            update(t);\n            l = t;\n\
    \            return;\n        }\n        if (pos <= left_count) {\n          \
    \  split(_journal[t].l, pos, l, _journal[t].l);\n            r = t;\n        }\
    \ else {\n            split(_journal[t].r, pos - left_count - 1, _journal[t].r,\
    \ r);\n            l = t;\n        }\n        update(t);\n    }\n\n    int merge(int\
    \ l, int r) {\n        if (!l || !r) return l ? l : r;\n        int left = node_count(l);\n\
    \        if (detail::array_random_rank(rng_state, left + node_count(r)) < left)\
    \ {\n            push(l);\n            _journal.touch(l);\n            if (_journal[l].r)\
    \ {\n                _journal[l].r = merge(_journal[l].r, r);\n            } else\
    \ {\n                _journal[l].r = r;\n            }\n            update(l);\n\
    \            return l;\n        } else {\n            push(r);\n            _journal.touch(r);\n\
    \            if (_journal[r].l) {\n                _journal[r].l = merge(l, _journal[r].l);\n\
    \            } else {\n                _journal[r].l = l;\n            }\n   \
    \         update(r);\n            return r;\n        }\n    }\n\n    void split_three(int\
    \ t, int ql, int qr, int& a, int& b, int& c) {\n        if (ql == qr) {\n    \
    \        split(t, ql, a, c);\n            b = 0;\n            return;\n      \
    \  }\n        if (ql == 0 && qr == node_count(t)) {\n            a = c = 0;\n\
    \            b = t;\n            return;\n        }\n        _journal.touch(t);\n\
    \        push(t);\n        int left_count = node_count(_journal[t].l);\n     \
    \   if (qr <= left_count) {\n            split_three(_journal[t].l, ql, qr, a,\
    \ b, _journal[t].l);\n            c = t;\n            update(t);\n        } else\
    \ if (left_count < ql) {\n            split_three(_journal[t].r, ql - left_count\
    \ - 1, qr - left_count - 1, _journal[t].r, b, c);\n            a = t;\n      \
    \      update(t);\n        } else {\n            split(_journal[t].l, ql, a, _journal[t].l);\n\
    \            split(_journal[t].r, qr - left_count - 1, _journal[t].r, c);\n  \
    \          b = t;\n            update(t);\n        }\n    }\n\n    int merge_three(int\
    \ a, int b, int c) {\n        if (!a) return merge(b, c);\n        if (!b) return\
    \ merge(a, c);\n        if (!c) return merge(a, b);\n        int left = node_count(a),\
    \ middle = node_count(b);\n        int rank = detail::array_random_rank(rng_state,\
    \ left + middle + node_count(c));\n        if (left <= rank && rank < left + middle)\
    \ {\n            push(b);\n            _journal.touch(b);\n            _journal[b].l\
    \ = merge(a, _journal[b].l);\n            _journal[b].r = merge(_journal[b].r,\
    \ c);\n            update(b);\n            return b;\n        }\n        if (rank\
    \ < left) {\n            push(a);\n            _journal.touch(a);\n          \
    \  _journal[a].r = merge_three(_journal[a].r, b, c);\n            update(a);\n\
    \            return a;\n        }\n        push(c);\n        _journal.touch(c);\n\
    \        _journal[c].l = merge_three(a, b, _journal[c].l);\n        update(c);\n\
    \        return c;\n    }\n\n    int insert_node(int t, int pos, int node) {\n\
    \        if (!t) return node;\n        if (detail::array_random_rank(rng_state,\
    \ node_count(t) + 1) == 0) {\n            _journal.touch(node);\n            split(t,\
    \ pos, _journal[node].l, _journal[node].r);\n            update(node);\n     \
    \       return node;\n        }\n        push(t);\n        _journal.touch(t);\n\
    \        int left_count = node_count(_journal[t].l);\n        if (pos <= left_count)\
    \ {\n            _journal[t].l = insert_node(_journal[t].l, pos, node);\n    \
    \    } else {\n            _journal[t].r = insert_node(_journal[t].r, pos - left_count\
    \ - 1, node);\n        }\n        update(t);\n        return t;\n    }\n\n   \
    \ int erase_node(int t, int pos) {\n        push(t);\n        _journal.touch(t);\n\
    \        int left_count = node_count(_journal[t].l);\n        if (pos < left_count)\
    \ {\n            _journal[t].l = erase_node(_journal[t].l, pos);\n           \
    \ update(t);\n            return t;\n        }\n        if (pos == left_count)\
    \ {\n            int res = merge(_journal[t].l, _journal[t].r);\n            _journal.touch(t);\n\
    \            _journal[t].l = _journal[t].r = 0;\n            release_subtree(t);\n\
    \            return res;\n        }\n        _journal[t].r = erase_node(_journal[t].r,\
    \ pos - left_count - 1);\n        update(t);\n        return t;\n    }\n\n   \
    \ void set_node(int t, int pos, T value) {\n        push(t);\n        _journal.touch(t);\n\
    \        int left_count = node_count(_journal[t].l);\n        if (pos < left_count)\
    \ {\n            set_node(_journal[t].l, pos, std::move(value));\n        } else\
    \ if (pos == left_count) {\n            _journal[t].val = std::move(value);\n\
    \        } else {\n            set_node(_journal[t].r, pos - left_count - 1, std::move(value));\n\
    \        }\n        update(t);\n    }\n\n    void apply_node(int t, int pos, const\
    \ F& f) {\n        push(t);\n        _journal.touch(t);\n        int left_count\
    \ = node_count(_journal[t].l);\n        if (pos < left_count) {\n            apply_node(_journal[t].l,\
    \ pos, f);\n        } else if (pos == left_count) {\n            _journal[t].val\
    \ = mapping_at(f, _journal[t].val, 0);\n        } else {\n            apply_node(_journal[t].r,\
    \ pos - left_count - 1, f);\n        }\n        update(t);\n    }\n\n    void\
    \ apply_range(int t, int ql, int qr, const F& f) {\n        if (ql == 0 && qr\
    \ == node_count(t)) {\n            all_apply(t, f);\n            return;\n   \
    \     }\n        push(t);\n        _journal.touch(t);\n        int left_count\
    \ = node_count(_journal[t].l);\n        if (qr <= left_count) {\n            apply_range(_journal[t].l,\
    \ ql, qr, f);\n        } else if (left_count < ql) {\n            apply_range(_journal[t].r,\
    \ ql - left_count - 1, qr - left_count - 1, f);\n        } else {\n          \
    \  if (ql < left_count) {\n                apply_range(_journal[t].l, ql, left_count,\
    \ f);\n            }\n            _journal[t].val = mapping_at(f, _journal[t].val,\
    \ left_count - ql);\n            if (left_count + 1 < qr) {\n                apply_range(_journal[t].r,\
    \ 0, qr - left_count - 1,\n                            shift_operator(f, left_count\
    \ + 1 - ql));\n            }\n        }\n        update(t);\n    }\n\n    // Queries\
    \ must not push tags into children and log changes. The node's\n    // own reversal\
    \ has already swapped its children, but is pending below.\n    template <bool\
    \ aggregate, class Emit>\n    void visit_range(int t, int l, int r, const F& inherited,\
    \ bool reversed, Emit& emit) const {\n        const Node& node = _journal[t];\n\
    \        if constexpr (aggregate) {\n            if (l == 0 && r == node.count)\
    \ {\n                if constexpr (!value_commutative) {\n                   \
    \ if (reversed) {\n                        emit(mapping_at(inherited, node.rprod,\
    \ 0));\n                        return;\n                    }\n             \
    \   }\n                emit(mapping_at(inherited, node.prod, 0));\n          \
    \      return;\n            }\n        }\n        int left = reversed ? node.r\
    \ : node.l;\n        int right = reversed ? node.l : node.r;\n        int mid\
    \ = node_count(left);\n        bool child_reversed = reversed ^ node.rev;\n  \
    \      F action = inherited;\n        if (node.has_lazy) {\n            F local\
    \ = reversed ? reverse_operator(node.lazy, node.count) : node.lazy;\n        \
    \    action = ActedMonoid::op_comp(inherited, local);\n        }\n        if (l\
    \ < mid) {\n            visit_range<aggregate>(left, l, r < mid ? r : mid, action,\
    \ child_reversed, emit);\n        }\n        if (l <= mid && mid < r) emit(mapping_at(inherited,\
    \ node.val, mid));\n        if (mid + 1 < r) {\n            visit_range<aggregate>(right,\
    \ l > mid ? l - mid - 1 : 0, r - mid - 1,\n                                  \
    \ shift_operator(action, mid + 1), child_reversed, emit);\n        }\n    }\n\n\
    \    int clone_subtree_from(const RollbackDynamicLazyMonoidArray& other, int t)\
    \ {\n        if (!t) return 0;\n        int res = add_node(other._journal[t]);\n\
    \        _journal[res].l = clone_subtree_from(other, other._journal[t].l);\n \
    \       _journal[res].r = clone_subtree_from(other, other._journal[t].r);\n  \
    \      return res;\n    }\n\n    // Build directly from returned ids, including\
    \ reused noncontiguous slots.\n    template <class Get>\n    int build(int first,\
    \ int last, const Get& get) {\n        if (first == last) return 0;\n        int\
    \ mid = first + (last - first) / 2;\n        int l = build(first, mid, get);\n\
    \        int t = new_node(get(mid));\n        int r = build(mid + 1, last, get);\n\
    \        _journal[t].l = l;\n        _journal[t].r = r;\n        update(t);\n\
    \        return t;\n    }\n\n    void reset_to_empty() {\n        _journal.clear();\n\
    \        _journal.emplace();\n        root = 0;\n        _state_checkpoints.clear();\n\
    \        free_head = 0;\n    }\n\n   public:\n    RollbackDynamicLazyMonoidArray()\n\
    \        : root(0),\n          free_head(0),\n          rng_state(std::uint32_t(std::chrono::steady_clock::now().time_since_epoch().count()))\
    \ {\n        _journal.emplace();\n        if (rng_state == 0) rng_state = 1;\n\
    \    }\n\n    RollbackDynamicLazyMonoidArray(const RollbackDynamicLazyMonoidArray&\
    \ other)\n        : root(other.root), free_head(other.free_head), rng_state(other.rng_state)\
    \ {\n        _journal.nodes = other._journal.nodes;\n        _journal.saved_epoch.assign(_journal.nodes.size(),\
    \ 0);\n    }\n\n    RollbackDynamicLazyMonoidArray(RollbackDynamicLazyMonoidArray&&\
    \ other) noexcept\n        : _journal(std::move(other._journal)),\n          _state_checkpoints(std::move(other._state_checkpoints)),\n\
    \          root(other.root),\n          free_head(other.free_head),\n        \
    \  rng_state(other.rng_state) {\n        other.reset_to_empty();\n    }\n\n  \
    \  RollbackDynamicLazyMonoidArray& operator=(const RollbackDynamicLazyMonoidArray&\
    \ other) {\n        if (this != &other) {\n            _journal.nodes = other._journal.nodes;\n\
    \            _journal.saved_epoch.assign(_journal.nodes.size(), 0);\n        \
    \    _journal.changes.clear();\n            _journal.checkpoints.clear();\n  \
    \          _state_checkpoints.clear();\n            root = other.root;\n     \
    \       free_head = other.free_head;\n            rng_state = other.rng_state;\n\
    \        }\n        return *this;\n    }\n\n    RollbackDynamicLazyMonoidArray&\
    \ operator=(RollbackDynamicLazyMonoidArray&& other) noexcept {\n        if (this\
    \ != &other) {\n            _journal = std::move(other._journal);\n          \
    \  _state_checkpoints = std::move(other._state_checkpoints);\n            root\
    \ = other.root;\n            free_head = other.free_head;\n            rng_state\
    \ = other.rng_state;\n            other.reset_to_empty();\n        }\n       \
    \ return *this;\n    }\n\n    explicit RollbackDynamicLazyMonoidArray(int n)\n\
    \        : RollbackDynamicLazyMonoidArray(n, ActedMonoid::id()) {}\n\n    RollbackDynamicLazyMonoidArray(int\
    \ n, const T& value) : RollbackDynamicLazyMonoidArray() {\n        assert(0 <=\
    \ n);\n        _journal.nodes.reserve(n + 1);\n        root = build(0, n, [&](int)\
    \ { return value; });\n    }\n\n    explicit RollbackDynamicLazyMonoidArray(const\
    \ std::vector<T>& v) : RollbackDynamicLazyMonoidArray() {\n        _journal.nodes.reserve(v.size()\
    \ + 1);\n        root = build(0, int(v.size()), [&](int i) { return v[i]; });\n\
    \    }\n\n    explicit RollbackDynamicLazyMonoidArray(std::vector<T>&& v) : RollbackDynamicLazyMonoidArray()\
    \ {\n        _journal.nodes.reserve(v.size() + 1);\n        root = build(0, int(v.size()),\
    \ [&](int i) { return std::move(v[i]); });\n    }\n\n    template <typename U>\n\
    \        requires(!std::same_as<U, T>) && (requires(U x) { ActedMonoid::make(x);\
    \ } || std::convertible_to<U, T>)\n    explicit RollbackDynamicLazyMonoidArray(const\
    \ std::vector<U>& v) : RollbackDynamicLazyMonoidArray() {\n        _journal.nodes.reserve(v.size()\
    \ + 1);\n        root = build(0, int(v.size()), [&](int i) { return make_value(v[i]);\
    \ });\n    }\n\n    RollbackDynamicLazyMonoidArray(std::initializer_list<T> init)\
    \ : RollbackDynamicLazyMonoidArray() {\n        _journal.nodes.reserve(init.size()\
    \ + 1);\n        root = build(0, int(init.size()), [&](int i) { return init.begin()[i];\
    \ });\n    }\n\n    int size() const {\n        return node_count(root);\n   \
    \ }\n\n    std::size_t node_count() const { return _journal.nodes.size() - 1;\
    \ }\n\n    void reserve(std::size_t capacity) {\n        _journal.nodes.reserve(capacity\
    \ + 1);\n        _journal.saved_epoch.reserve(capacity + 1);\n    }\n\n    bool\
    \ empty() const {\n        return size() == 0;\n    }\n\n    void clear() {\n\
    \        release_subtree(root);\n        root = 0;\n    }\n\n    void insert(int\
    \ pos, T value) {\n        assert(0 <= pos && pos <= size());\n        root =\
    \ insert_node(root, pos, new_node(std::move(value)));\n    }\n\n    void insert(int\
    \ pos, const std::vector<T>& v) {\n        assert(0 <= pos && pos <= size());\n\
    \        int mid = build(0, int(v.size()), [&](int i) { return v[i]; });\n   \
    \     int l, r;\n        split(root, pos, l, r);\n        root = merge(merge(l,\
    \ mid), r);\n    }\n\n    void insert(int pos, std::vector<T>&& v) {\n       \
    \ assert(0 <= pos && pos <= size());\n        int mid = build(0, int(v.size()),\
    \ [&](int i) { return std::move(v[i]); });\n        int l, r;\n        split(root,\
    \ pos, l, r);\n        root = merge(merge(l, mid), r);\n    }\n\n    void insert(int\
    \ pos, std::initializer_list<T> init) {\n        insert(pos, std::vector<T>(init));\n\
    \    }\n\n    void insert(int pos, const RollbackDynamicLazyMonoidArray& other)\
    \ {\n        assert(0 <= pos && pos <= size());\n        if (other.empty()) return;\n\
    \        int mid = clone_subtree_from(other, other.root);\n        int l, r;\n\
    \        split(root, pos, l, r);\n        root = merge(merge(l, mid), r);\n  \
    \  }\n\n    void push_back(T value) {\n        insert(size(), std::move(value));\n\
    \    }\n\n    void push_front(T value) {\n        insert(0, std::move(value));\n\
    \    }\n\n    void append(const std::vector<T>& v) {\n        insert(size(), v);\n\
    \    }\n\n    void append(std::vector<T>&& v) {\n        insert(size(), std::move(v));\n\
    \    }\n\n    void append(const RollbackDynamicLazyMonoidArray& other) {\n   \
    \     insert(size(), other);\n    }\n\n    void erase(int pos) {\n        assert(0\
    \ <= pos && pos < size());\n        root = erase_node(root, pos);\n    }\n\n \
    \   void erase(int l, int r) {\n        assert(0 <= l && l <= r && r <= size());\n\
    \        if (l == r) return;\n        int a, b, c;\n        split_three(root,\
    \ l, r, a, b, c);\n        release_subtree(b);\n        root = merge(a, c);\n\
    \    }\n\n    void pop_back() {\n        assert(!empty());\n        erase(size()\
    \ - 1);\n    }\n\n    void pop_front() {\n        assert(!empty());\n        erase(0);\n\
    \    }\n\n    T get(int pos) const {\n        assert(0 <= pos && pos < size());\n\
    \        return prod(pos, pos + 1);\n    }\n\n    T operator[](int pos) const\
    \ {\n        return get(pos);\n    }\n\n    T front() const {\n        assert(!empty());\n\
    \        return get(0);\n    }\n\n    T back() const {\n        assert(!empty());\n\
    \        return get(size() - 1);\n    }\n\n    void set(int pos, T value) {\n\
    \        assert(0 <= pos && pos < size());\n        set_node(root, pos, std::move(value));\n\
    \    }\n\n    void reverse(int l, int r) {\n        assert(0 <= l && l <= r &&\
    \ r <= size());\n        if (l == r) return;\n        int a, b, c;\n        split_three(root,\
    \ l, r, a, b, c);\n        apply_reverse(b);\n        root = merge_three(a, b,\
    \ c);\n    }\n\n    void reverse() {\n        apply_reverse(root);\n    }\n\n\
    \    void rotate(int l, int m, int r) {\n        assert(0 <= l && l <= m && m\
    \ <= r && r <= size());\n        if (l == m || m == r) return;\n        int a,\
    \ b, c, d;\n        split(root, l, a, b);\n        split(b, m - l, b, c);\n  \
    \      split(c, r - m, c, d);\n        root = merge(merge(a, c), merge(b, d));\n\
    \    }\n\n    void apply(int pos, const F& f) {\n        assert(0 <= pos && pos\
    \ < size());\n        apply_node(root, pos, f);\n    }\n\n    void apply(int l,\
    \ int r, const F& f) {\n        assert(0 <= l && l <= r && r <= size());\n   \
    \     if (l == r) return;\n        apply_range(root, l, r, f);\n    }\n\n    T\
    \ prod(int l, int r) const {\n        assert(0 <= l && l <= r && r <= size());\n\
    \        T result = ActedMonoid::id();\n        auto collect = [&](const T& value)\
    \ { result = ActedMonoid::op(result, value); };\n        if (l != r) visit_range<true>(root,\
    \ l, r, ActedMonoid::op_id(), false, collect);\n        return result;\n    }\n\
    \n    T all_prod() const {\n        return _journal[root].prod;\n    }\n\n   \
    \ std::vector<T> to_vector() const { return to_vector(0, size()); }\n\n    std::vector<T>\
    \ to_vector(int l, int r) const {\n        assert(0 <= l && l <= r && r <= size());\n\
    \        std::vector<T> res;\n        res.reserve(r - l);\n        auto collect\
    \ = [&](T value) { res.push_back(std::move(value)); };\n        if (l != r) visit_range<false>(root,\
    \ l, r, ActedMonoid::op_id(), false, collect);\n        return res;\n    }\n\n\
    \    RollbackDynamicLazyMonoidArray split_off(int pos) {\n        assert(0 <=\
    \ pos && pos <= size());\n        int l, r;\n        split(root, pos, l, r);\n\
    \        root = l;\n\n        RollbackDynamicLazyMonoidArray res;\n        res._journal.nodes.reserve(node_count(r)\
    \ + 1);\n        res.root = res.clone_subtree_from(*this, r);\n        release_subtree(r);\n\
    \        return res;\n    }\n\n    void set_inplace(int pos, T value) { set(pos,\
    \ std::move(value)); }\n    void apply_inplace(int pos, const F& f) { apply(pos,\
    \ f); }\n    void apply_inplace(int left, int right, const F& f) { apply(left,\
    \ right, f); }\n\n    int snapshot() {\n        int state = _journal.snapshot();\n\
    \        _state_checkpoints.push_back(StateCheckpoint{root, free_head});\n   \
    \     assert(state == int(_state_checkpoints.size()));\n        return state;\n\
    \    }\n    int snapshot_count() const { return int(_state_checkpoints.size());\
    \ }\n    void reserve_snapshots(int count) {\n        assert(0 <= count);\n  \
    \      _journal.reserve_snapshots(count);\n        _state_checkpoints.reserve(count);\n\
    \    }\n    void rollback(int state) {\n        assert(1 <= state && state <=\
    \ snapshot_count());\n        StateCheckpoint checkpoint = _state_checkpoints[state\
    \ - 1];\n        _journal.rollback(state);\n        root = checkpoint.root;\n\
    \        free_head = checkpoint.free_head;\n        _state_checkpoints.resize(state);\n\
    \    }\n    void clear_history() {\n        _journal.clear_history();\n      \
    \  _state_checkpoints.clear();\n    }\n    void release() { reset_to_empty();\
    \ }\n};\n\n}  // namespace ds\n}  // namespace m1une\n\n\n"
  code: "#ifndef M1UNE_DS_DYNAMIC_ARRAY_ROLLBACK_DYNAMIC_LAZY_MONOID_ARRAY_HPP\n#define\
    \ M1UNE_DS_DYNAMIC_ARRAY_ROLLBACK_DYNAMIC_LAZY_MONOID_ARRAY_HPP 1\n\n#include\
    \ <cassert>\n#include <chrono>\n#include <concepts>\n#include <cstdint>\n#include\
    \ <deque>\n#include <initializer_list>\n#include <type_traits>\n#include <utility>\n\
    #include <vector>\n\n#include \"../../acted_monoid/concept.hpp\"\n#include \"\
    ../detail/dynamic_array_common.hpp\"\n#include \"../detail/rollback_journal.hpp\"\
    \n\nnamespace m1une {\nnamespace ds {\n\ntemplate <m1une::acted_monoid::IsActedMonoid\
    \ ActedMonoid>\nstruct RollbackDynamicLazyMonoidArray {\n    using T = typename\
    \ ActedMonoid::value_type;\n    using F = typename ActedMonoid::operator_type;\n\
    \n   private:\n    static constexpr bool value_commutative = detail::array_commutative<ActedMonoid>;\n\
    \    using ReverseProduct = detail::ArrayReverseProduct<ActedMonoid>;\n\n    struct\
    \ Node {\n        T val;\n        T prod;\n        [[no_unique_address]] ReverseProduct\
    \ rprod;\n        F lazy;\n        bool rev;\n        bool has_lazy;\n       \
    \ int count;\n        int l, r;\n\n        Node()\n            : val(ActedMonoid::id()),\n\
    \              prod(ActedMonoid::id()),\n              rprod(detail::array_reverse_product<ActedMonoid>(prod)),\n\
    \              lazy(ActedMonoid::op_id()),\n              rev(false),\n      \
    \        has_lazy(false),\n              count(0),\n              l(0),\n    \
    \          r(0) {}\n\n        explicit Node(T value)\n            : val(std::move(value)),\n\
    \              prod(val),\n              rprod(detail::array_reverse_product<ActedMonoid>(val)),\n\
    \              lazy(ActedMonoid::op_id()),\n              rev(false),\n      \
    \        has_lazy(false),\n              count(1),\n              l(0),\n    \
    \          r(0) {}\n    };\n\n    // A large change log must not double its storage\
    \ at a capacity boundary.\n    detail::RollbackJournal<Node, std::deque> _journal;\n\
    \    struct StateCheckpoint { int root; int free_head; };\n    std::vector<StateCheckpoint>\
    \ _state_checkpoints;\n    int root;\n    int free_head;\n    std::uint32_t rng_state;\n\
    \n    int node_count(int t) const { return _journal[t].count; }\n\n    template\
    \ <typename U>\n    static T make_value(const U& value) {\n        if constexpr\
    \ (requires(U x) { ActedMonoid::make(x); }) {\n            return ActedMonoid::make(value);\n\
    \        } else {\n            return static_cast<T>(value);\n        }\n    }\n\
    \n    static T mapping_at(const F& f, const T& value, long long ord) {\n     \
    \   if constexpr (requires(F g, T x, long long i) { ActedMonoid::mapping(g, x,\
    \ i); }) {\n            return ActedMonoid::mapping(f, value, ord);\n        }\
    \ else {\n            return ActedMonoid::mapping(f, value);\n        }\n    }\n\
    \n    static F shift_operator(const F& f, long long ord) {\n        if constexpr\
    \ (requires(F g, long long i) { ActedMonoid::op_shift(g, i); }) {\n          \
    \  return ActedMonoid::op_shift(f, ord);\n        } else {\n            return\
    \ f;\n        }\n    }\n\n    static F reverse_operator(const F& f, long long\
    \ size) {\n        if constexpr (requires(F g, long long n) { ActedMonoid::op_reverse(g,\
    \ n); }) {\n            return ActedMonoid::op_reverse(f, size);\n        } else\
    \ {\n            return f;\n        }\n    }\n\n    // A detached root uses its\
    \ count as the next free link. Journal each\n    // overwritten link so even partial\
    \ reuse can be rolled back.\n    void release_subtree(int t) {\n        if (!t)\
    \ return;\n        _journal.touch(t);\n        _journal[t].count = free_head;\n\
    \        free_head = t;\n    }\n\n    int add_node(Node node) {\n        if (!free_head)\
    \ return _journal.emplace(std::move(node));\n        int t = free_head;\n    \
    \    _journal.touch(t);\n        free_head = _journal[t].count;\n        release_subtree(_journal[t].l);\n\
    \        release_subtree(_journal[t].r);\n        _journal[t] = std::move(node);\n\
    \        return t;\n    }\n\n    int new_node(T value) { return add_node(Node(std::move(value)));\
    \ }\n\n    void update(int t) {\n        if (!t) return;\n        _journal.touch(t);\n\
    \        int l = _journal[t].l;\n        int r = _journal[t].r;\n        _journal[t].count\
    \ = 1 + node_count(l) + node_count(r);\n        _journal[t].prod = ActedMonoid::op(ActedMonoid::op(_journal[l].prod,\
    \ _journal[t].val), _journal[r].prod);\n        if constexpr (!value_commutative)\
    \ {\n            _journal[t].rprod = ActedMonoid::op(ActedMonoid::op(_journal[r].rprod,\
    \ _journal[t].val), _journal[l].rprod);\n        }\n    }\n\n    void all_apply(int\
    \ t, const F& f) {\n        if (!t) return;\n        _journal.touch(t);\n    \
    \    int left_count = node_count(_journal[t].l);\n        _journal[t].val = mapping_at(f,\
    \ _journal[t].val, left_count);\n        _journal[t].prod = mapping_at(f, _journal[t].prod,\
    \ 0);\n        if constexpr (!value_commutative) {\n            _journal[t].rprod\
    \ = mapping_at(reverse_operator(f, node_count(t)), _journal[t].rprod, 0);\n  \
    \      }\n        _journal[t].lazy = ActedMonoid::op_comp(f, _journal[t].lazy);\n\
    \        _journal[t].has_lazy = true;\n    }\n\n    void apply_reverse(int t)\
    \ {\n        if (!t) return;\n        _journal.touch(t);\n        std::swap(_journal[t].l,\
    \ _journal[t].r);\n        _journal[t].rev = !_journal[t].rev;\n        if constexpr\
    \ (!value_commutative) {\n            std::swap(_journal[t].prod, _journal[t].rprod);\n\
    \        }\n        if (_journal[t].has_lazy) {\n            _journal[t].lazy\
    \ = reverse_operator(_journal[t].lazy, node_count(t));\n        }\n    }\n\n \
    \   void push(int t) {\n        if (!t) return;\n        _journal.touch(t);\n\
    \        if (_journal[t].rev) {\n            apply_reverse(_journal[t].l);\n \
    \           apply_reverse(_journal[t].r);\n            _journal[t].rev = false;\n\
    \        }\n        if (_journal[t].has_lazy) {\n            all_apply(_journal[t].l,\
    \ _journal[t].lazy);\n            all_apply(_journal[t].r, shift_operator(_journal[t].lazy,\
    \ node_count(_journal[t].l) + 1));\n            _journal[t].lazy = ActedMonoid::op_id();\n\
    \            _journal[t].has_lazy = false;\n        }\n    }\n\n    void split(int\
    \ t, int pos, int& l, int& r) {\n        if (!t) {\n            l = r = 0;\n \
    \           return;\n        }\n        if (pos == 0) {\n            l = 0;\n\
    \            r = t;\n            return;\n        }\n        if (pos == node_count(t))\
    \ {\n            l = t;\n            r = 0;\n            return;\n        }\n\
    \        _journal.touch(t);\n        push(t);\n        int left_count = node_count(_journal[t].l);\n\
    \        if (pos == left_count) {\n            l = _journal[t].l;\n          \
    \  _journal[t].l = 0;\n            update(t);\n            r = t;\n          \
    \  return;\n        }\n        if (pos == left_count + 1) {\n            r = _journal[t].r;\n\
    \            _journal[t].r = 0;\n            update(t);\n            l = t;\n\
    \            return;\n        }\n        if (pos <= left_count) {\n          \
    \  split(_journal[t].l, pos, l, _journal[t].l);\n            r = t;\n        }\
    \ else {\n            split(_journal[t].r, pos - left_count - 1, _journal[t].r,\
    \ r);\n            l = t;\n        }\n        update(t);\n    }\n\n    int merge(int\
    \ l, int r) {\n        if (!l || !r) return l ? l : r;\n        int left = node_count(l);\n\
    \        if (detail::array_random_rank(rng_state, left + node_count(r)) < left)\
    \ {\n            push(l);\n            _journal.touch(l);\n            if (_journal[l].r)\
    \ {\n                _journal[l].r = merge(_journal[l].r, r);\n            } else\
    \ {\n                _journal[l].r = r;\n            }\n            update(l);\n\
    \            return l;\n        } else {\n            push(r);\n            _journal.touch(r);\n\
    \            if (_journal[r].l) {\n                _journal[r].l = merge(l, _journal[r].l);\n\
    \            } else {\n                _journal[r].l = l;\n            }\n   \
    \         update(r);\n            return r;\n        }\n    }\n\n    void split_three(int\
    \ t, int ql, int qr, int& a, int& b, int& c) {\n        if (ql == qr) {\n    \
    \        split(t, ql, a, c);\n            b = 0;\n            return;\n      \
    \  }\n        if (ql == 0 && qr == node_count(t)) {\n            a = c = 0;\n\
    \            b = t;\n            return;\n        }\n        _journal.touch(t);\n\
    \        push(t);\n        int left_count = node_count(_journal[t].l);\n     \
    \   if (qr <= left_count) {\n            split_three(_journal[t].l, ql, qr, a,\
    \ b, _journal[t].l);\n            c = t;\n            update(t);\n        } else\
    \ if (left_count < ql) {\n            split_three(_journal[t].r, ql - left_count\
    \ - 1, qr - left_count - 1, _journal[t].r, b, c);\n            a = t;\n      \
    \      update(t);\n        } else {\n            split(_journal[t].l, ql, a, _journal[t].l);\n\
    \            split(_journal[t].r, qr - left_count - 1, _journal[t].r, c);\n  \
    \          b = t;\n            update(t);\n        }\n    }\n\n    int merge_three(int\
    \ a, int b, int c) {\n        if (!a) return merge(b, c);\n        if (!b) return\
    \ merge(a, c);\n        if (!c) return merge(a, b);\n        int left = node_count(a),\
    \ middle = node_count(b);\n        int rank = detail::array_random_rank(rng_state,\
    \ left + middle + node_count(c));\n        if (left <= rank && rank < left + middle)\
    \ {\n            push(b);\n            _journal.touch(b);\n            _journal[b].l\
    \ = merge(a, _journal[b].l);\n            _journal[b].r = merge(_journal[b].r,\
    \ c);\n            update(b);\n            return b;\n        }\n        if (rank\
    \ < left) {\n            push(a);\n            _journal.touch(a);\n          \
    \  _journal[a].r = merge_three(_journal[a].r, b, c);\n            update(a);\n\
    \            return a;\n        }\n        push(c);\n        _journal.touch(c);\n\
    \        _journal[c].l = merge_three(a, b, _journal[c].l);\n        update(c);\n\
    \        return c;\n    }\n\n    int insert_node(int t, int pos, int node) {\n\
    \        if (!t) return node;\n        if (detail::array_random_rank(rng_state,\
    \ node_count(t) + 1) == 0) {\n            _journal.touch(node);\n            split(t,\
    \ pos, _journal[node].l, _journal[node].r);\n            update(node);\n     \
    \       return node;\n        }\n        push(t);\n        _journal.touch(t);\n\
    \        int left_count = node_count(_journal[t].l);\n        if (pos <= left_count)\
    \ {\n            _journal[t].l = insert_node(_journal[t].l, pos, node);\n    \
    \    } else {\n            _journal[t].r = insert_node(_journal[t].r, pos - left_count\
    \ - 1, node);\n        }\n        update(t);\n        return t;\n    }\n\n   \
    \ int erase_node(int t, int pos) {\n        push(t);\n        _journal.touch(t);\n\
    \        int left_count = node_count(_journal[t].l);\n        if (pos < left_count)\
    \ {\n            _journal[t].l = erase_node(_journal[t].l, pos);\n           \
    \ update(t);\n            return t;\n        }\n        if (pos == left_count)\
    \ {\n            int res = merge(_journal[t].l, _journal[t].r);\n            _journal.touch(t);\n\
    \            _journal[t].l = _journal[t].r = 0;\n            release_subtree(t);\n\
    \            return res;\n        }\n        _journal[t].r = erase_node(_journal[t].r,\
    \ pos - left_count - 1);\n        update(t);\n        return t;\n    }\n\n   \
    \ void set_node(int t, int pos, T value) {\n        push(t);\n        _journal.touch(t);\n\
    \        int left_count = node_count(_journal[t].l);\n        if (pos < left_count)\
    \ {\n            set_node(_journal[t].l, pos, std::move(value));\n        } else\
    \ if (pos == left_count) {\n            _journal[t].val = std::move(value);\n\
    \        } else {\n            set_node(_journal[t].r, pos - left_count - 1, std::move(value));\n\
    \        }\n        update(t);\n    }\n\n    void apply_node(int t, int pos, const\
    \ F& f) {\n        push(t);\n        _journal.touch(t);\n        int left_count\
    \ = node_count(_journal[t].l);\n        if (pos < left_count) {\n            apply_node(_journal[t].l,\
    \ pos, f);\n        } else if (pos == left_count) {\n            _journal[t].val\
    \ = mapping_at(f, _journal[t].val, 0);\n        } else {\n            apply_node(_journal[t].r,\
    \ pos - left_count - 1, f);\n        }\n        update(t);\n    }\n\n    void\
    \ apply_range(int t, int ql, int qr, const F& f) {\n        if (ql == 0 && qr\
    \ == node_count(t)) {\n            all_apply(t, f);\n            return;\n   \
    \     }\n        push(t);\n        _journal.touch(t);\n        int left_count\
    \ = node_count(_journal[t].l);\n        if (qr <= left_count) {\n            apply_range(_journal[t].l,\
    \ ql, qr, f);\n        } else if (left_count < ql) {\n            apply_range(_journal[t].r,\
    \ ql - left_count - 1, qr - left_count - 1, f);\n        } else {\n          \
    \  if (ql < left_count) {\n                apply_range(_journal[t].l, ql, left_count,\
    \ f);\n            }\n            _journal[t].val = mapping_at(f, _journal[t].val,\
    \ left_count - ql);\n            if (left_count + 1 < qr) {\n                apply_range(_journal[t].r,\
    \ 0, qr - left_count - 1,\n                            shift_operator(f, left_count\
    \ + 1 - ql));\n            }\n        }\n        update(t);\n    }\n\n    // Queries\
    \ must not push tags into children and log changes. The node's\n    // own reversal\
    \ has already swapped its children, but is pending below.\n    template <bool\
    \ aggregate, class Emit>\n    void visit_range(int t, int l, int r, const F& inherited,\
    \ bool reversed, Emit& emit) const {\n        const Node& node = _journal[t];\n\
    \        if constexpr (aggregate) {\n            if (l == 0 && r == node.count)\
    \ {\n                if constexpr (!value_commutative) {\n                   \
    \ if (reversed) {\n                        emit(mapping_at(inherited, node.rprod,\
    \ 0));\n                        return;\n                    }\n             \
    \   }\n                emit(mapping_at(inherited, node.prod, 0));\n          \
    \      return;\n            }\n        }\n        int left = reversed ? node.r\
    \ : node.l;\n        int right = reversed ? node.l : node.r;\n        int mid\
    \ = node_count(left);\n        bool child_reversed = reversed ^ node.rev;\n  \
    \      F action = inherited;\n        if (node.has_lazy) {\n            F local\
    \ = reversed ? reverse_operator(node.lazy, node.count) : node.lazy;\n        \
    \    action = ActedMonoid::op_comp(inherited, local);\n        }\n        if (l\
    \ < mid) {\n            visit_range<aggregate>(left, l, r < mid ? r : mid, action,\
    \ child_reversed, emit);\n        }\n        if (l <= mid && mid < r) emit(mapping_at(inherited,\
    \ node.val, mid));\n        if (mid + 1 < r) {\n            visit_range<aggregate>(right,\
    \ l > mid ? l - mid - 1 : 0, r - mid - 1,\n                                  \
    \ shift_operator(action, mid + 1), child_reversed, emit);\n        }\n    }\n\n\
    \    int clone_subtree_from(const RollbackDynamicLazyMonoidArray& other, int t)\
    \ {\n        if (!t) return 0;\n        int res = add_node(other._journal[t]);\n\
    \        _journal[res].l = clone_subtree_from(other, other._journal[t].l);\n \
    \       _journal[res].r = clone_subtree_from(other, other._journal[t].r);\n  \
    \      return res;\n    }\n\n    // Build directly from returned ids, including\
    \ reused noncontiguous slots.\n    template <class Get>\n    int build(int first,\
    \ int last, const Get& get) {\n        if (first == last) return 0;\n        int\
    \ mid = first + (last - first) / 2;\n        int l = build(first, mid, get);\n\
    \        int t = new_node(get(mid));\n        int r = build(mid + 1, last, get);\n\
    \        _journal[t].l = l;\n        _journal[t].r = r;\n        update(t);\n\
    \        return t;\n    }\n\n    void reset_to_empty() {\n        _journal.clear();\n\
    \        _journal.emplace();\n        root = 0;\n        _state_checkpoints.clear();\n\
    \        free_head = 0;\n    }\n\n   public:\n    RollbackDynamicLazyMonoidArray()\n\
    \        : root(0),\n          free_head(0),\n          rng_state(std::uint32_t(std::chrono::steady_clock::now().time_since_epoch().count()))\
    \ {\n        _journal.emplace();\n        if (rng_state == 0) rng_state = 1;\n\
    \    }\n\n    RollbackDynamicLazyMonoidArray(const RollbackDynamicLazyMonoidArray&\
    \ other)\n        : root(other.root), free_head(other.free_head), rng_state(other.rng_state)\
    \ {\n        _journal.nodes = other._journal.nodes;\n        _journal.saved_epoch.assign(_journal.nodes.size(),\
    \ 0);\n    }\n\n    RollbackDynamicLazyMonoidArray(RollbackDynamicLazyMonoidArray&&\
    \ other) noexcept\n        : _journal(std::move(other._journal)),\n          _state_checkpoints(std::move(other._state_checkpoints)),\n\
    \          root(other.root),\n          free_head(other.free_head),\n        \
    \  rng_state(other.rng_state) {\n        other.reset_to_empty();\n    }\n\n  \
    \  RollbackDynamicLazyMonoidArray& operator=(const RollbackDynamicLazyMonoidArray&\
    \ other) {\n        if (this != &other) {\n            _journal.nodes = other._journal.nodes;\n\
    \            _journal.saved_epoch.assign(_journal.nodes.size(), 0);\n        \
    \    _journal.changes.clear();\n            _journal.checkpoints.clear();\n  \
    \          _state_checkpoints.clear();\n            root = other.root;\n     \
    \       free_head = other.free_head;\n            rng_state = other.rng_state;\n\
    \        }\n        return *this;\n    }\n\n    RollbackDynamicLazyMonoidArray&\
    \ operator=(RollbackDynamicLazyMonoidArray&& other) noexcept {\n        if (this\
    \ != &other) {\n            _journal = std::move(other._journal);\n          \
    \  _state_checkpoints = std::move(other._state_checkpoints);\n            root\
    \ = other.root;\n            free_head = other.free_head;\n            rng_state\
    \ = other.rng_state;\n            other.reset_to_empty();\n        }\n       \
    \ return *this;\n    }\n\n    explicit RollbackDynamicLazyMonoidArray(int n)\n\
    \        : RollbackDynamicLazyMonoidArray(n, ActedMonoid::id()) {}\n\n    RollbackDynamicLazyMonoidArray(int\
    \ n, const T& value) : RollbackDynamicLazyMonoidArray() {\n        assert(0 <=\
    \ n);\n        _journal.nodes.reserve(n + 1);\n        root = build(0, n, [&](int)\
    \ { return value; });\n    }\n\n    explicit RollbackDynamicLazyMonoidArray(const\
    \ std::vector<T>& v) : RollbackDynamicLazyMonoidArray() {\n        _journal.nodes.reserve(v.size()\
    \ + 1);\n        root = build(0, int(v.size()), [&](int i) { return v[i]; });\n\
    \    }\n\n    explicit RollbackDynamicLazyMonoidArray(std::vector<T>&& v) : RollbackDynamicLazyMonoidArray()\
    \ {\n        _journal.nodes.reserve(v.size() + 1);\n        root = build(0, int(v.size()),\
    \ [&](int i) { return std::move(v[i]); });\n    }\n\n    template <typename U>\n\
    \        requires(!std::same_as<U, T>) && (requires(U x) { ActedMonoid::make(x);\
    \ } || std::convertible_to<U, T>)\n    explicit RollbackDynamicLazyMonoidArray(const\
    \ std::vector<U>& v) : RollbackDynamicLazyMonoidArray() {\n        _journal.nodes.reserve(v.size()\
    \ + 1);\n        root = build(0, int(v.size()), [&](int i) { return make_value(v[i]);\
    \ });\n    }\n\n    RollbackDynamicLazyMonoidArray(std::initializer_list<T> init)\
    \ : RollbackDynamicLazyMonoidArray() {\n        _journal.nodes.reserve(init.size()\
    \ + 1);\n        root = build(0, int(init.size()), [&](int i) { return init.begin()[i];\
    \ });\n    }\n\n    int size() const {\n        return node_count(root);\n   \
    \ }\n\n    std::size_t node_count() const { return _journal.nodes.size() - 1;\
    \ }\n\n    void reserve(std::size_t capacity) {\n        _journal.nodes.reserve(capacity\
    \ + 1);\n        _journal.saved_epoch.reserve(capacity + 1);\n    }\n\n    bool\
    \ empty() const {\n        return size() == 0;\n    }\n\n    void clear() {\n\
    \        release_subtree(root);\n        root = 0;\n    }\n\n    void insert(int\
    \ pos, T value) {\n        assert(0 <= pos && pos <= size());\n        root =\
    \ insert_node(root, pos, new_node(std::move(value)));\n    }\n\n    void insert(int\
    \ pos, const std::vector<T>& v) {\n        assert(0 <= pos && pos <= size());\n\
    \        int mid = build(0, int(v.size()), [&](int i) { return v[i]; });\n   \
    \     int l, r;\n        split(root, pos, l, r);\n        root = merge(merge(l,\
    \ mid), r);\n    }\n\n    void insert(int pos, std::vector<T>&& v) {\n       \
    \ assert(0 <= pos && pos <= size());\n        int mid = build(0, int(v.size()),\
    \ [&](int i) { return std::move(v[i]); });\n        int l, r;\n        split(root,\
    \ pos, l, r);\n        root = merge(merge(l, mid), r);\n    }\n\n    void insert(int\
    \ pos, std::initializer_list<T> init) {\n        insert(pos, std::vector<T>(init));\n\
    \    }\n\n    void insert(int pos, const RollbackDynamicLazyMonoidArray& other)\
    \ {\n        assert(0 <= pos && pos <= size());\n        if (other.empty()) return;\n\
    \        int mid = clone_subtree_from(other, other.root);\n        int l, r;\n\
    \        split(root, pos, l, r);\n        root = merge(merge(l, mid), r);\n  \
    \  }\n\n    void push_back(T value) {\n        insert(size(), std::move(value));\n\
    \    }\n\n    void push_front(T value) {\n        insert(0, std::move(value));\n\
    \    }\n\n    void append(const std::vector<T>& v) {\n        insert(size(), v);\n\
    \    }\n\n    void append(std::vector<T>&& v) {\n        insert(size(), std::move(v));\n\
    \    }\n\n    void append(const RollbackDynamicLazyMonoidArray& other) {\n   \
    \     insert(size(), other);\n    }\n\n    void erase(int pos) {\n        assert(0\
    \ <= pos && pos < size());\n        root = erase_node(root, pos);\n    }\n\n \
    \   void erase(int l, int r) {\n        assert(0 <= l && l <= r && r <= size());\n\
    \        if (l == r) return;\n        int a, b, c;\n        split_three(root,\
    \ l, r, a, b, c);\n        release_subtree(b);\n        root = merge(a, c);\n\
    \    }\n\n    void pop_back() {\n        assert(!empty());\n        erase(size()\
    \ - 1);\n    }\n\n    void pop_front() {\n        assert(!empty());\n        erase(0);\n\
    \    }\n\n    T get(int pos) const {\n        assert(0 <= pos && pos < size());\n\
    \        return prod(pos, pos + 1);\n    }\n\n    T operator[](int pos) const\
    \ {\n        return get(pos);\n    }\n\n    T front() const {\n        assert(!empty());\n\
    \        return get(0);\n    }\n\n    T back() const {\n        assert(!empty());\n\
    \        return get(size() - 1);\n    }\n\n    void set(int pos, T value) {\n\
    \        assert(0 <= pos && pos < size());\n        set_node(root, pos, std::move(value));\n\
    \    }\n\n    void reverse(int l, int r) {\n        assert(0 <= l && l <= r &&\
    \ r <= size());\n        if (l == r) return;\n        int a, b, c;\n        split_three(root,\
    \ l, r, a, b, c);\n        apply_reverse(b);\n        root = merge_three(a, b,\
    \ c);\n    }\n\n    void reverse() {\n        apply_reverse(root);\n    }\n\n\
    \    void rotate(int l, int m, int r) {\n        assert(0 <= l && l <= m && m\
    \ <= r && r <= size());\n        if (l == m || m == r) return;\n        int a,\
    \ b, c, d;\n        split(root, l, a, b);\n        split(b, m - l, b, c);\n  \
    \      split(c, r - m, c, d);\n        root = merge(merge(a, c), merge(b, d));\n\
    \    }\n\n    void apply(int pos, const F& f) {\n        assert(0 <= pos && pos\
    \ < size());\n        apply_node(root, pos, f);\n    }\n\n    void apply(int l,\
    \ int r, const F& f) {\n        assert(0 <= l && l <= r && r <= size());\n   \
    \     if (l == r) return;\n        apply_range(root, l, r, f);\n    }\n\n    T\
    \ prod(int l, int r) const {\n        assert(0 <= l && l <= r && r <= size());\n\
    \        T result = ActedMonoid::id();\n        auto collect = [&](const T& value)\
    \ { result = ActedMonoid::op(result, value); };\n        if (l != r) visit_range<true>(root,\
    \ l, r, ActedMonoid::op_id(), false, collect);\n        return result;\n    }\n\
    \n    T all_prod() const {\n        return _journal[root].prod;\n    }\n\n   \
    \ std::vector<T> to_vector() const { return to_vector(0, size()); }\n\n    std::vector<T>\
    \ to_vector(int l, int r) const {\n        assert(0 <= l && l <= r && r <= size());\n\
    \        std::vector<T> res;\n        res.reserve(r - l);\n        auto collect\
    \ = [&](T value) { res.push_back(std::move(value)); };\n        if (l != r) visit_range<false>(root,\
    \ l, r, ActedMonoid::op_id(), false, collect);\n        return res;\n    }\n\n\
    \    RollbackDynamicLazyMonoidArray split_off(int pos) {\n        assert(0 <=\
    \ pos && pos <= size());\n        int l, r;\n        split(root, pos, l, r);\n\
    \        root = l;\n\n        RollbackDynamicLazyMonoidArray res;\n        res._journal.nodes.reserve(node_count(r)\
    \ + 1);\n        res.root = res.clone_subtree_from(*this, r);\n        release_subtree(r);\n\
    \        return res;\n    }\n\n    void set_inplace(int pos, T value) { set(pos,\
    \ std::move(value)); }\n    void apply_inplace(int pos, const F& f) { apply(pos,\
    \ f); }\n    void apply_inplace(int left, int right, const F& f) { apply(left,\
    \ right, f); }\n\n    int snapshot() {\n        int state = _journal.snapshot();\n\
    \        _state_checkpoints.push_back(StateCheckpoint{root, free_head});\n   \
    \     assert(state == int(_state_checkpoints.size()));\n        return state;\n\
    \    }\n    int snapshot_count() const { return int(_state_checkpoints.size());\
    \ }\n    void reserve_snapshots(int count) {\n        assert(0 <= count);\n  \
    \      _journal.reserve_snapshots(count);\n        _state_checkpoints.reserve(count);\n\
    \    }\n    void rollback(int state) {\n        assert(1 <= state && state <=\
    \ snapshot_count());\n        StateCheckpoint checkpoint = _state_checkpoints[state\
    \ - 1];\n        _journal.rollback(state);\n        root = checkpoint.root;\n\
    \        free_head = checkpoint.free_head;\n        _state_checkpoints.resize(state);\n\
    \    }\n    void clear_history() {\n        _journal.clear_history();\n      \
    \  _state_checkpoints.clear();\n    }\n    void release() { reset_to_empty();\
    \ }\n};\n\n}  // namespace ds\n}  // namespace m1une\n\n#endif  // M1UNE_DS_DYNAMIC_ARRAY_ROLLBACK_DYNAMIC_LAZY_MONOID_ARRAY_HPP\n"
  dependsOn:
  - acted_monoid/concept.hpp
  - ds/detail/dynamic_array_common.hpp
  - ds/detail/rollback_journal.hpp
  isVerificationFile: false
  path: ds/dynamic_array/rollback_dynamic_lazy_monoid_array.hpp
  requiredBy: []
  timestamp: '2026-12-20 19:03:22+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/ds/rollback_counterparts.test.cpp
documentation_of: ds/dynamic_array/rollback_dynamic_lazy_monoid_array.hpp
layout: document
title: Rollback Dynamic Lazy Monoid Array
---

## Overview

`RollbackDynamicLazyMonoidArray<ActedMonoid>` is a randomized binary search tree indexed by position with
range actions and range products. `ActedMonoid` must satisfy
`m1une::acted_monoid::IsActedMonoid`. Saved states preserve lazy and reversal
tags without mutating earlier history.

## Methods

Constructors follow [`DynamicLazyMonoidArray`](https://m1une.github.io/m1une_library/ds/dynamic_array/dynamic_lazy_monoid_array.hpp).
Read-only queries carry pending actions down the tree without writing
to nodes or adding rollback records. If `ActedMonoid::commutative` is
`true`, the reversed product is omitted from both nodes and saved copies.
$N$ is the sequence length, $M$ the batch size, and $K$ the output length.

| Method | Description | Complexity |
| --- | --- | --- |
| `int size() const`, `bool empty() const` | Returns the length or checks for an empty sequence. | $O(1)$ |
| `T get(int pos) const`, `T operator[](int pos) const`, `T front() const`, `T back() const` | Reads a single value. | Expected $O(\log N)$ |
| `T prod(int l, int r) const` | Returns the ordered product on `[l, r)`. | Expected $O(\log N)$ |
| `T all_prod() const` | Returns the product of the whole sequence. | $O(1)$ |
| `std::vector<T> to_vector() const`, `std::vector<T> to_vector(int l, int r) const` | Copies all values or only `[l, r)`. | $O(N)$ for all values, expected $O(K + \log N)$ for a range |
| `std::size_t node_count() const` | Number of allocated slots including reusable ones. | $O(1)$ |
| `void reserve(std::size_t capacity)` | Reserves node storage. | $O(V)$ |
| `void clear()` | Detaches the tree and makes its nodes reusable. | $O(1)$ |
| `void insert(...)`, `void push_back(T value)`, `void push_front(T value)`, `void append(...)` | Inserts values. | Expected $O(\log N)$ for one element or $O(M + \log N)$ for a batch |
| `void erase(int pos)`, `void erase(int left, int right)`, `void pop_back()`, `void pop_front()` | Erases values. | Expected $O(\log N)$ |
| `void set(int pos, T value)`, `void set_inplace(int pos, T value)` | Replaces one value. | Expected $O(\log N)$ |
| `void apply(int pos, const F& f)`, `void apply(int left, int right, const F& f)` | Applies an action to one value or `[left, right)`. | Expected $O(\log N)$ |
| `void apply_inplace(...)` | Aliases of the `apply` overloads. | Expected $O(\log N)$ |
| `void reverse(int left, int right)`, `void reverse()` | Reverses a range or the whole sequence. | Expected $O(\log N)$; whole range is $O(1)$ |
| `void rotate(int left, int middle, int right)` | Rotates a range. | Expected $O(\log N)$ |
| `int snapshot()` | Registers the current state and returns its token. | $O(1)$ |
| `int snapshot_count() const` | Returns the number of active snapshots. | $O(1)$ |
| `void reserve_snapshots(int count)` | Reserves snapshot tokens. | $O(H)$ |
| `void rollback(int state)` | Restores the snapshot and discards newer ones. | $O(C + A + S)$ |
| `void clear_history()`, `void release()` | Discards all history, keeping or clearing the sequence respectively. | $O(V + C + H)$ |


Here $V$ counts allocated node slots, $H$ counts active snapshots, and
$C$ counts saved node changes discarded by the operation. For `rollback`,
$A$ counts newly allocated slots removed and $S$ counts newer snapshots.

Erasing a range detaches a subtree. Each subsequent insertion reuses available slots
one at a time. Rollback restores both values and the list of free slots.
Bounds include amortized storage growth.

## Snapshot Semantics

Updates made before the first `snapshot()` retain no rollback data. A snapshot token is positive and valid only on the current path. `rollback(state)` restores that registered state, keeps it active, and invalidates newer snapshots. `clear_history()` commits the current state and invalidates every token. No per-update reversal operation is provided.

Within one snapshot interval, a tree node is saved only before its first mutation; newly allocated nodes are truncated directly by rollback.

## Example

<!-- verify-run -->
```cpp
#include <cassert>
#include <vector>
#include "acted_monoid/range_add_range_sum.hpp"
#include "ds/dynamic_array/rollback_dynamic_lazy_monoid_array.hpp"

using AM = m1une::acted_monoid::RangeAddRangeSum<long long>;
int main() {
    m1une::ds::RollbackDynamicLazyMonoidArray<AM> a(std::vector<long long>{1, 2, 3});
    int state = a.snapshot();
    a.apply(0, 2, 5);
    a.erase(1);
    a.insert(1, {AM::make(7), AM::make(8)});
    assert(a.all_prod().sum == 24);
    a.rollback(state);
    assert(a.all_prod().sum == 6);
}
```
