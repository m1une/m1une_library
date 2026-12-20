#ifndef M1UNE_DS_DYNAMIC_ARRAY_ROLLBACK_DYNAMIC_LAZY_MONOID_ARRAY_HPP
#define M1UNE_DS_DYNAMIC_ARRAY_ROLLBACK_DYNAMIC_LAZY_MONOID_ARRAY_HPP 1

#include <cassert>
#include <chrono>
#include <concepts>
#include <cstdint>
#include <deque>
#include <initializer_list>
#include <type_traits>
#include <utility>
#include <vector>

#include "../../acted_monoid/concept.hpp"
#include "../detail/dynamic_array_common.hpp"
#include "../detail/rollback_journal.hpp"

namespace m1une {
namespace ds {

template <m1une::acted_monoid::IsActedMonoid ActedMonoid>
struct RollbackDynamicLazyMonoidArray {
    using T = typename ActedMonoid::value_type;
    using F = typename ActedMonoid::operator_type;

   private:
    static constexpr bool value_commutative = detail::array_commutative<ActedMonoid>;
    using ReverseProduct = detail::ArrayReverseProduct<ActedMonoid>;

    struct Node {
        T val;
        T prod;
        [[no_unique_address]] ReverseProduct rprod;
        F lazy;
        bool rev;
        bool has_lazy;
        int count;
        int l, r;

        Node()
            : val(ActedMonoid::id()),
              prod(ActedMonoid::id()),
              rprod(detail::array_reverse_product<ActedMonoid>(prod)),
              lazy(ActedMonoid::op_id()),
              rev(false),
              has_lazy(false),
              count(0),
              l(0),
              r(0) {}

        explicit Node(T value)
            : val(std::move(value)),
              prod(val),
              rprod(detail::array_reverse_product<ActedMonoid>(val)),
              lazy(ActedMonoid::op_id()),
              rev(false),
              has_lazy(false),
              count(1),
              l(0),
              r(0) {}
    };

    // A large change log must not double its storage at a capacity boundary.
    detail::RollbackJournal<Node, std::deque> _journal;
    struct StateCheckpoint { int root; int free_head; };
    std::vector<StateCheckpoint> _state_checkpoints;
    int root;
    int free_head;
    std::uint32_t rng_state;

    int node_count(int t) const { return _journal[t].count; }

    template <typename U>
    static T make_value(const U& value) {
        if constexpr (requires(U x) { ActedMonoid::make(x); }) {
            return ActedMonoid::make(value);
        } else {
            return static_cast<T>(value);
        }
    }

    static T mapping_at(const F& f, const T& value, long long ord) {
        if constexpr (requires(F g, T x, long long i) { ActedMonoid::mapping(g, x, i); }) {
            return ActedMonoid::mapping(f, value, ord);
        } else {
            return ActedMonoid::mapping(f, value);
        }
    }

    static F shift_operator(const F& f, long long ord) {
        if constexpr (requires(F g, long long i) { ActedMonoid::op_shift(g, i); }) {
            return ActedMonoid::op_shift(f, ord);
        } else {
            return f;
        }
    }

    static F reverse_operator(const F& f, long long size) {
        if constexpr (requires(F g, long long n) { ActedMonoid::op_reverse(g, n); }) {
            return ActedMonoid::op_reverse(f, size);
        } else {
            return f;
        }
    }

    // A detached root uses its count as the next free link. Journal each
    // overwritten link so even partial reuse can be rolled back.
    void release_subtree(int t) {
        if (!t) return;
        _journal.touch(t);
        _journal[t].count = free_head;
        free_head = t;
    }

    int add_node(Node node) {
        if (!free_head) return _journal.emplace(std::move(node));
        int t = free_head;
        _journal.touch(t);
        free_head = _journal[t].count;
        release_subtree(_journal[t].l);
        release_subtree(_journal[t].r);
        _journal[t] = std::move(node);
        return t;
    }

    int new_node(T value) { return add_node(Node(std::move(value))); }

    void update(int t) {
        if (!t) return;
        _journal.touch(t);
        int l = _journal[t].l;
        int r = _journal[t].r;
        _journal[t].count = 1 + node_count(l) + node_count(r);
        _journal[t].prod = ActedMonoid::op(ActedMonoid::op(_journal[l].prod, _journal[t].val), _journal[r].prod);
        if constexpr (!value_commutative) {
            _journal[t].rprod = ActedMonoid::op(ActedMonoid::op(_journal[r].rprod, _journal[t].val), _journal[l].rprod);
        }
    }

    void all_apply(int t, const F& f) {
        if (!t) return;
        _journal.touch(t);
        int left_count = node_count(_journal[t].l);
        _journal[t].val = mapping_at(f, _journal[t].val, left_count);
        _journal[t].prod = mapping_at(f, _journal[t].prod, 0);
        if constexpr (!value_commutative) {
            _journal[t].rprod = mapping_at(reverse_operator(f, node_count(t)), _journal[t].rprod, 0);
        }
        _journal[t].lazy = ActedMonoid::op_comp(f, _journal[t].lazy);
        _journal[t].has_lazy = true;
    }

    void apply_reverse(int t) {
        if (!t) return;
        _journal.touch(t);
        std::swap(_journal[t].l, _journal[t].r);
        _journal[t].rev = !_journal[t].rev;
        if constexpr (!value_commutative) {
            std::swap(_journal[t].prod, _journal[t].rprod);
        }
        if (_journal[t].has_lazy) {
            _journal[t].lazy = reverse_operator(_journal[t].lazy, node_count(t));
        }
    }

    void push(int t) {
        if (!t) return;
        _journal.touch(t);
        if (_journal[t].rev) {
            apply_reverse(_journal[t].l);
            apply_reverse(_journal[t].r);
            _journal[t].rev = false;
        }
        if (_journal[t].has_lazy) {
            all_apply(_journal[t].l, _journal[t].lazy);
            all_apply(_journal[t].r, shift_operator(_journal[t].lazy, node_count(_journal[t].l) + 1));
            _journal[t].lazy = ActedMonoid::op_id();
            _journal[t].has_lazy = false;
        }
    }

    void split(int t, int pos, int& l, int& r) {
        if (!t) {
            l = r = 0;
            return;
        }
        if (pos == 0) {
            l = 0;
            r = t;
            return;
        }
        if (pos == node_count(t)) {
            l = t;
            r = 0;
            return;
        }
        _journal.touch(t);
        push(t);
        int left_count = node_count(_journal[t].l);
        if (pos == left_count) {
            l = _journal[t].l;
            _journal[t].l = 0;
            update(t);
            r = t;
            return;
        }
        if (pos == left_count + 1) {
            r = _journal[t].r;
            _journal[t].r = 0;
            update(t);
            l = t;
            return;
        }
        if (pos <= left_count) {
            split(_journal[t].l, pos, l, _journal[t].l);
            r = t;
        } else {
            split(_journal[t].r, pos - left_count - 1, _journal[t].r, r);
            l = t;
        }
        update(t);
    }

    int merge(int l, int r) {
        if (!l || !r) return l ? l : r;
        int left = node_count(l);
        if (detail::array_random_rank(rng_state, left + node_count(r)) < left) {
            push(l);
            _journal.touch(l);
            if (_journal[l].r) {
                _journal[l].r = merge(_journal[l].r, r);
            } else {
                _journal[l].r = r;
            }
            update(l);
            return l;
        } else {
            push(r);
            _journal.touch(r);
            if (_journal[r].l) {
                _journal[r].l = merge(l, _journal[r].l);
            } else {
                _journal[r].l = l;
            }
            update(r);
            return r;
        }
    }

    void split_three(int t, int ql, int qr, int& a, int& b, int& c) {
        if (ql == qr) {
            split(t, ql, a, c);
            b = 0;
            return;
        }
        if (ql == 0 && qr == node_count(t)) {
            a = c = 0;
            b = t;
            return;
        }
        _journal.touch(t);
        push(t);
        int left_count = node_count(_journal[t].l);
        if (qr <= left_count) {
            split_three(_journal[t].l, ql, qr, a, b, _journal[t].l);
            c = t;
            update(t);
        } else if (left_count < ql) {
            split_three(_journal[t].r, ql - left_count - 1, qr - left_count - 1, _journal[t].r, b, c);
            a = t;
            update(t);
        } else {
            split(_journal[t].l, ql, a, _journal[t].l);
            split(_journal[t].r, qr - left_count - 1, _journal[t].r, c);
            b = t;
            update(t);
        }
    }

    int merge_three(int a, int b, int c) {
        if (!a) return merge(b, c);
        if (!b) return merge(a, c);
        if (!c) return merge(a, b);
        int left = node_count(a), middle = node_count(b);
        int rank = detail::array_random_rank(rng_state, left + middle + node_count(c));
        if (left <= rank && rank < left + middle) {
            push(b);
            _journal.touch(b);
            _journal[b].l = merge(a, _journal[b].l);
            _journal[b].r = merge(_journal[b].r, c);
            update(b);
            return b;
        }
        if (rank < left) {
            push(a);
            _journal.touch(a);
            _journal[a].r = merge_three(_journal[a].r, b, c);
            update(a);
            return a;
        }
        push(c);
        _journal.touch(c);
        _journal[c].l = merge_three(a, b, _journal[c].l);
        update(c);
        return c;
    }

    int insert_node(int t, int pos, int node) {
        if (!t) return node;
        if (detail::array_random_rank(rng_state, node_count(t) + 1) == 0) {
            _journal.touch(node);
            split(t, pos, _journal[node].l, _journal[node].r);
            update(node);
            return node;
        }
        push(t);
        _journal.touch(t);
        int left_count = node_count(_journal[t].l);
        if (pos <= left_count) {
            _journal[t].l = insert_node(_journal[t].l, pos, node);
        } else {
            _journal[t].r = insert_node(_journal[t].r, pos - left_count - 1, node);
        }
        update(t);
        return t;
    }

    int erase_node(int t, int pos) {
        push(t);
        _journal.touch(t);
        int left_count = node_count(_journal[t].l);
        if (pos < left_count) {
            _journal[t].l = erase_node(_journal[t].l, pos);
            update(t);
            return t;
        }
        if (pos == left_count) {
            int res = merge(_journal[t].l, _journal[t].r);
            _journal.touch(t);
            _journal[t].l = _journal[t].r = 0;
            release_subtree(t);
            return res;
        }
        _journal[t].r = erase_node(_journal[t].r, pos - left_count - 1);
        update(t);
        return t;
    }

    void set_node(int t, int pos, T value) {
        push(t);
        _journal.touch(t);
        int left_count = node_count(_journal[t].l);
        if (pos < left_count) {
            set_node(_journal[t].l, pos, std::move(value));
        } else if (pos == left_count) {
            _journal[t].val = std::move(value);
        } else {
            set_node(_journal[t].r, pos - left_count - 1, std::move(value));
        }
        update(t);
    }

    void apply_node(int t, int pos, const F& f) {
        push(t);
        _journal.touch(t);
        int left_count = node_count(_journal[t].l);
        if (pos < left_count) {
            apply_node(_journal[t].l, pos, f);
        } else if (pos == left_count) {
            _journal[t].val = mapping_at(f, _journal[t].val, 0);
        } else {
            apply_node(_journal[t].r, pos - left_count - 1, f);
        }
        update(t);
    }

    void apply_range(int t, int ql, int qr, const F& f) {
        if (ql == 0 && qr == node_count(t)) {
            all_apply(t, f);
            return;
        }
        push(t);
        _journal.touch(t);
        int left_count = node_count(_journal[t].l);
        if (qr <= left_count) {
            apply_range(_journal[t].l, ql, qr, f);
        } else if (left_count < ql) {
            apply_range(_journal[t].r, ql - left_count - 1, qr - left_count - 1, f);
        } else {
            if (ql < left_count) {
                apply_range(_journal[t].l, ql, left_count, f);
            }
            _journal[t].val = mapping_at(f, _journal[t].val, left_count - ql);
            if (left_count + 1 < qr) {
                apply_range(_journal[t].r, 0, qr - left_count - 1,
                            shift_operator(f, left_count + 1 - ql));
            }
        }
        update(t);
    }

    // Queries must not push tags into children and log changes. The node's
    // own reversal has already swapped its children, but is pending below.
    template <bool aggregate, class Emit>
    void visit_range(int t, int l, int r, const F& inherited, bool reversed, Emit& emit) const {
        const Node& node = _journal[t];
        if constexpr (aggregate) {
            if (l == 0 && r == node.count) {
                if constexpr (!value_commutative) {
                    if (reversed) {
                        emit(mapping_at(inherited, node.rprod, 0));
                        return;
                    }
                }
                emit(mapping_at(inherited, node.prod, 0));
                return;
            }
        }
        int left = reversed ? node.r : node.l;
        int right = reversed ? node.l : node.r;
        int mid = node_count(left);
        bool child_reversed = reversed ^ node.rev;
        F action = inherited;
        if (node.has_lazy) {
            F local = reversed ? reverse_operator(node.lazy, node.count) : node.lazy;
            action = ActedMonoid::op_comp(inherited, local);
        }
        if (l < mid) {
            visit_range<aggregate>(left, l, r < mid ? r : mid, action, child_reversed, emit);
        }
        if (l <= mid && mid < r) emit(mapping_at(inherited, node.val, mid));
        if (mid + 1 < r) {
            visit_range<aggregate>(right, l > mid ? l - mid - 1 : 0, r - mid - 1,
                                   shift_operator(action, mid + 1), child_reversed, emit);
        }
    }

    int clone_subtree_from(const RollbackDynamicLazyMonoidArray& other, int t) {
        if (!t) return 0;
        int res = add_node(other._journal[t]);
        _journal[res].l = clone_subtree_from(other, other._journal[t].l);
        _journal[res].r = clone_subtree_from(other, other._journal[t].r);
        return res;
    }

    // Build directly from returned ids, including reused noncontiguous slots.
    template <class Get>
    int build(int first, int last, const Get& get) {
        if (first == last) return 0;
        int mid = first + (last - first) / 2;
        int l = build(first, mid, get);
        int t = new_node(get(mid));
        int r = build(mid + 1, last, get);
        _journal[t].l = l;
        _journal[t].r = r;
        update(t);
        return t;
    }

    void reset_to_empty() {
        _journal.clear();
        _journal.emplace();
        root = 0;
        _state_checkpoints.clear();
        free_head = 0;
    }

   public:
    RollbackDynamicLazyMonoidArray()
        : root(0),
          free_head(0),
          rng_state(std::uint32_t(std::chrono::steady_clock::now().time_since_epoch().count())) {
        _journal.emplace();
        if (rng_state == 0) rng_state = 1;
    }

    RollbackDynamicLazyMonoidArray(const RollbackDynamicLazyMonoidArray& other)
        : root(other.root), free_head(other.free_head), rng_state(other.rng_state) {
        _journal.nodes = other._journal.nodes;
        _journal.saved_epoch.assign(_journal.nodes.size(), 0);
    }

    RollbackDynamicLazyMonoidArray(RollbackDynamicLazyMonoidArray&& other) noexcept
        : _journal(std::move(other._journal)),
          _state_checkpoints(std::move(other._state_checkpoints)),
          root(other.root),
          free_head(other.free_head),
          rng_state(other.rng_state) {
        other.reset_to_empty();
    }

    RollbackDynamicLazyMonoidArray& operator=(const RollbackDynamicLazyMonoidArray& other) {
        if (this != &other) {
            _journal.nodes = other._journal.nodes;
            _journal.saved_epoch.assign(_journal.nodes.size(), 0);
            _journal.changes.clear();
            _journal.checkpoints.clear();
            _state_checkpoints.clear();
            root = other.root;
            free_head = other.free_head;
            rng_state = other.rng_state;
        }
        return *this;
    }

    RollbackDynamicLazyMonoidArray& operator=(RollbackDynamicLazyMonoidArray&& other) noexcept {
        if (this != &other) {
            _journal = std::move(other._journal);
            _state_checkpoints = std::move(other._state_checkpoints);
            root = other.root;
            free_head = other.free_head;
            rng_state = other.rng_state;
            other.reset_to_empty();
        }
        return *this;
    }

    explicit RollbackDynamicLazyMonoidArray(int n)
        : RollbackDynamicLazyMonoidArray(n, ActedMonoid::id()) {}

    RollbackDynamicLazyMonoidArray(int n, const T& value) : RollbackDynamicLazyMonoidArray() {
        assert(0 <= n);
        _journal.nodes.reserve(n + 1);
        root = build(0, n, [&](int) { return value; });
    }

    explicit RollbackDynamicLazyMonoidArray(const std::vector<T>& v) : RollbackDynamicLazyMonoidArray() {
        _journal.nodes.reserve(v.size() + 1);
        root = build(0, int(v.size()), [&](int i) { return v[i]; });
    }

    explicit RollbackDynamicLazyMonoidArray(std::vector<T>&& v) : RollbackDynamicLazyMonoidArray() {
        _journal.nodes.reserve(v.size() + 1);
        root = build(0, int(v.size()), [&](int i) { return std::move(v[i]); });
    }

    template <typename U>
        requires(!std::same_as<U, T>) && (requires(U x) { ActedMonoid::make(x); } || std::convertible_to<U, T>)
    explicit RollbackDynamicLazyMonoidArray(const std::vector<U>& v) : RollbackDynamicLazyMonoidArray() {
        _journal.nodes.reserve(v.size() + 1);
        root = build(0, int(v.size()), [&](int i) { return make_value(v[i]); });
    }

    RollbackDynamicLazyMonoidArray(std::initializer_list<T> init) : RollbackDynamicLazyMonoidArray() {
        _journal.nodes.reserve(init.size() + 1);
        root = build(0, int(init.size()), [&](int i) { return init.begin()[i]; });
    }

    int size() const {
        return node_count(root);
    }

    std::size_t node_count() const { return _journal.nodes.size() - 1; }

    void reserve(std::size_t capacity) {
        _journal.nodes.reserve(capacity + 1);
        _journal.saved_epoch.reserve(capacity + 1);
    }

    bool empty() const {
        return size() == 0;
    }

    void clear() {
        release_subtree(root);
        root = 0;
    }

    void insert(int pos, T value) {
        assert(0 <= pos && pos <= size());
        root = insert_node(root, pos, new_node(std::move(value)));
    }

    void insert(int pos, const std::vector<T>& v) {
        assert(0 <= pos && pos <= size());
        int mid = build(0, int(v.size()), [&](int i) { return v[i]; });
        int l, r;
        split(root, pos, l, r);
        root = merge(merge(l, mid), r);
    }

    void insert(int pos, std::vector<T>&& v) {
        assert(0 <= pos && pos <= size());
        int mid = build(0, int(v.size()), [&](int i) { return std::move(v[i]); });
        int l, r;
        split(root, pos, l, r);
        root = merge(merge(l, mid), r);
    }

    void insert(int pos, std::initializer_list<T> init) {
        insert(pos, std::vector<T>(init));
    }

    void insert(int pos, const RollbackDynamicLazyMonoidArray& other) {
        assert(0 <= pos && pos <= size());
        if (other.empty()) return;
        int mid = clone_subtree_from(other, other.root);
        int l, r;
        split(root, pos, l, r);
        root = merge(merge(l, mid), r);
    }

    void push_back(T value) {
        insert(size(), std::move(value));
    }

    void push_front(T value) {
        insert(0, std::move(value));
    }

    void append(const std::vector<T>& v) {
        insert(size(), v);
    }

    void append(std::vector<T>&& v) {
        insert(size(), std::move(v));
    }

    void append(const RollbackDynamicLazyMonoidArray& other) {
        insert(size(), other);
    }

    void erase(int pos) {
        assert(0 <= pos && pos < size());
        root = erase_node(root, pos);
    }

    void erase(int l, int r) {
        assert(0 <= l && l <= r && r <= size());
        if (l == r) return;
        int a, b, c;
        split_three(root, l, r, a, b, c);
        release_subtree(b);
        root = merge(a, c);
    }

    void pop_back() {
        assert(!empty());
        erase(size() - 1);
    }

    void pop_front() {
        assert(!empty());
        erase(0);
    }

    T get(int pos) const {
        assert(0 <= pos && pos < size());
        return prod(pos, pos + 1);
    }

    T operator[](int pos) const {
        return get(pos);
    }

    T front() const {
        assert(!empty());
        return get(0);
    }

    T back() const {
        assert(!empty());
        return get(size() - 1);
    }

    void set(int pos, T value) {
        assert(0 <= pos && pos < size());
        set_node(root, pos, std::move(value));
    }

    void reverse(int l, int r) {
        assert(0 <= l && l <= r && r <= size());
        if (l == r) return;
        int a, b, c;
        split_three(root, l, r, a, b, c);
        apply_reverse(b);
        root = merge_three(a, b, c);
    }

    void reverse() {
        apply_reverse(root);
    }

    void rotate(int l, int m, int r) {
        assert(0 <= l && l <= m && m <= r && r <= size());
        if (l == m || m == r) return;
        int a, b, c, d;
        split(root, l, a, b);
        split(b, m - l, b, c);
        split(c, r - m, c, d);
        root = merge(merge(a, c), merge(b, d));
    }

    void apply(int pos, const F& f) {
        assert(0 <= pos && pos < size());
        apply_node(root, pos, f);
    }

    void apply(int l, int r, const F& f) {
        assert(0 <= l && l <= r && r <= size());
        if (l == r) return;
        apply_range(root, l, r, f);
    }

    T prod(int l, int r) const {
        assert(0 <= l && l <= r && r <= size());
        T result = ActedMonoid::id();
        auto collect = [&](const T& value) { result = ActedMonoid::op(result, value); };
        if (l != r) visit_range<true>(root, l, r, ActedMonoid::op_id(), false, collect);
        return result;
    }

    T all_prod() const {
        return _journal[root].prod;
    }

    std::vector<T> to_vector() const { return to_vector(0, size()); }

    std::vector<T> to_vector(int l, int r) const {
        assert(0 <= l && l <= r && r <= size());
        std::vector<T> res;
        res.reserve(r - l);
        auto collect = [&](T value) { res.push_back(std::move(value)); };
        if (l != r) visit_range<false>(root, l, r, ActedMonoid::op_id(), false, collect);
        return res;
    }

    RollbackDynamicLazyMonoidArray split_off(int pos) {
        assert(0 <= pos && pos <= size());
        int l, r;
        split(root, pos, l, r);
        root = l;

        RollbackDynamicLazyMonoidArray res;
        res._journal.nodes.reserve(node_count(r) + 1);
        res.root = res.clone_subtree_from(*this, r);
        release_subtree(r);
        return res;
    }

    void set_inplace(int pos, T value) { set(pos, std::move(value)); }
    void apply_inplace(int pos, const F& f) { apply(pos, f); }
    void apply_inplace(int left, int right, const F& f) { apply(left, right, f); }

    int snapshot() {
        int state = _journal.snapshot();
        _state_checkpoints.push_back(StateCheckpoint{root, free_head});
        assert(state == int(_state_checkpoints.size()));
        return state;
    }
    int snapshot_count() const { return int(_state_checkpoints.size()); }
    void reserve_snapshots(int count) {
        assert(0 <= count);
        _journal.reserve_snapshots(count);
        _state_checkpoints.reserve(count);
    }
    void rollback(int state) {
        assert(1 <= state && state <= snapshot_count());
        StateCheckpoint checkpoint = _state_checkpoints[state - 1];
        _journal.rollback(state);
        root = checkpoint.root;
        free_head = checkpoint.free_head;
        _state_checkpoints.resize(state);
    }
    void clear_history() {
        _journal.clear_history();
        _state_checkpoints.clear();
    }
    void release() { reset_to_empty(); }
};

}  // namespace ds
}  // namespace m1une

#endif  // M1UNE_DS_DYNAMIC_ARRAY_ROLLBACK_DYNAMIC_LAZY_MONOID_ARRAY_HPP
