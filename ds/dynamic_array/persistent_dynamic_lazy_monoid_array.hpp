#ifndef M1UNE_PERSISTENT_DYNAMIC_LAZY_MONOID_ARRAY_HPP
#define M1UNE_PERSISTENT_DYNAMIC_LAZY_MONOID_ARRAY_HPP 1

#include <cassert>
#include <chrono>
#include <concepts>
#include <cstddef>
#include <cstdint>
#include <initializer_list>
#include <limits>
#include <memory>
#include <utility>
#include <vector>

#include "../../acted_monoid/concept.hpp"
#include "../detail/dynamic_array_common.hpp"
#include "../detail/persistent_binary_node_pool.hpp"

namespace m1une {
namespace ds {

template <m1une::acted_monoid::IsActedMonoid ActedMonoid>
struct PersistentDynamicLazyMonoidArray {
    using T = typename ActedMonoid::value_type;
    using F = typename ActedMonoid::operator_type;

   private:
    static constexpr bool value_commutative = detail::array_commutative<ActedMonoid>;
    using ReverseProduct = detail::ArrayReverseProduct<ActedMonoid>;

    struct Node {
        T val, prod;
        [[no_unique_address]] ReverseProduct rprod;
        F lazy;
        int count;
        int l, r;
        bool rev;
        bool has_lazy;

        Node(T value, T product, ReverseProduct reverse_product, F lazy_value, int node_count, int left,
             int right, bool reversed, bool lazy_flag)
            : val(std::move(value)),
              prod(std::move(product)),
              rprod(std::move(reverse_product)),
              lazy(std::move(lazy_value)),
              count(node_count),
              l(left),
              r(right),
              rev(reversed),
              has_lazy(lazy_flag) {}
    };

    int root;
    std::uint32_t rng_state;
    using Pool = detail::PersistentBinaryNodePool<Node>;

    std::shared_ptr<Pool> pool;

    int subtree_size(int t) const {
        return t == -1 ? 0 : (*pool)[t].count;
    }

    T node_prod(int t) const {
        return t == -1 ? ActedMonoid::id() : (*pool)[t].prod;
    }

    T node_rprod(int t) const {
        return t == -1 ? ActedMonoid::id() : (*pool)[t].rprod;
    }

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

    F compose_for_child(const F& inherited, int t, bool reversed, long long ord) const {
        F shifted = shift_operator(inherited, ord);
        const Node& node = (*pool)[t];
        if (!node.has_lazy) return shifted;
        // A pending action follows this node's logical order. An ancestor
        // reversal changes its direction before the child offset is applied.
        F local = reversed ? reverse_operator(node.lazy, node.count) : node.lazy;
        return ActedMonoid::op_comp(shifted, shift_operator(local, ord));
    }

    int make_raw_node(T val, T prod, ReverseProduct rprod, F lazy, int count, bool rev, bool has_lazy, int l,
                      int r) const {
        return pool->emplace(std::move(val), std::move(prod), std::move(rprod), std::move(lazy), count,
                             l, r, rev, has_lazy);
    }

    int make_node(T val, bool rev, int l, int r) const {
        T prod = ActedMonoid::op(ActedMonoid::op(node_prod(l), val), node_prod(r));
        ReverseProduct rprod = [&]() -> ReverseProduct {
            if constexpr (value_commutative) return {};
            else return ActedMonoid::op(ActedMonoid::op(node_rprod(r), val), node_rprod(l));
        }();
        if constexpr (!value_commutative) {
            if (rev) std::swap(prod, rprod);
        }
        int count = 1 + subtree_size(l) + subtree_size(r);
        return make_raw_node(std::move(val), std::move(prod), std::move(rprod), ActedMonoid::op_id(),
                             count, rev, false, l, r);
    }

    int reversed_node(int t) const {
        if (t == -1) return -1;
        int result = pool->clone(t);
        reverse_node_inplace(result);
        return result;
    }

    void all_apply_to_node(int t, const F& f) const {
        Node& node = (*pool)[t];
        int left_count = node.rev ? subtree_size(node.r) : subtree_size(node.l);
        node.val = mapping_at(f, node.val, left_count);
        node.prod = mapping_at(f, node.prod, 0);
        if constexpr (!value_commutative) {
            node.rprod = mapping_at(reverse_operator(f, node.count), node.rprod, 0);
        }
        node.lazy = ActedMonoid::op_comp(f, node.lazy);
        node.has_lazy = true;
    }

    // Propagate both tags into one copy per child. The parent is a local
    // value because split and merge immediately rebuild it with a new edge.
    Node pushed(int t) const {
        Node node = (*pool)[t];
        if (!node.rev && !node.has_lazy) return node;
        if (node.rev) std::swap(node.l, node.r);
        auto propagate = [&](int& child, int offset) {
            if (child == -1) return;
            child = pool->clone(child);
            if (node.rev) reverse_node_inplace(child);
            if (node.has_lazy) all_apply_to_node(child, shift_operator(node.lazy, offset));
        };
        propagate(node.l, 0);
        propagate(node.r, subtree_size(node.l) + 1);
        return node;
    }

    int merge(int l, int r, std::uint32_t& state) const {
        if (l == -1 || r == -1) return l == -1 ? r : l;
        int left_size = subtree_size(l);
        assert(left_size <= std::numeric_limits<int>::max() - subtree_size(r));
        if (detail::array_random_rank(state, left_size + subtree_size(r)) < left_size) {
            Node node = pushed(l);
            int right = merge(node.r, r, state);
            return make_node(std::move(node.val), false, node.l, right);
        }
        Node node = pushed(r);
        int left = merge(l, node.l, state);
        return make_node(std::move(node.val), false, left, node.r);
    }

    PersistentDynamicLazyMonoidArray join(int a, int b, int c = -1, int d = -1) const {
        std::uint32_t state = rng_state;
        int left = merge(a, b, state);
        int right = merge(c, d, state);
        int result = merge(left, right, state);
        return make_version(result, state);
    }

    std::pair<int, int> split_node(int t, int pos) const {
        if (pos == 0) return {-1, t};
        if (pos == subtree_size(t)) return {t, -1};
        Node node = pushed(t);
        int left_count = subtree_size(node.l);
        if (pos <= left_count) {
            auto [a, b] = split_node(node.l, pos);
            return {a, make_node(std::move(node.val), false, b, node.r)};
        }
        auto [a, b] = split_node(node.r, pos - left_count - 1);
        return {make_node(std::move(node.val), false, node.l, a), b};
    }

    void reverse_node_inplace(int t) const {
        Node& node = (*pool)[t];
        if constexpr (!value_commutative) std::swap(node.prod, node.rprod);
        if (node.has_lazy) node.lazy = reverse_operator(node.lazy, node.count);
        node.rev = !node.rev;
    }

    void pull(int t) const {
        Node& node = (*pool)[t];
        node.prod = ActedMonoid::op(ActedMonoid::op(node_prod(node.l), node.val), node_prod(node.r));
        if constexpr (!value_commutative) {
            node.rprod = ActedMonoid::op(ActedMonoid::op(node_rprod(node.r), node.val), node_rprod(node.l));
            if (node.rev) std::swap(node.prod, node.rprod);
        }
    }

    void push_inplace(int t) const {
        Node& node = (*pool)[t];
        if (!node.rev && !node.has_lazy) return;
        // Swapping owning edges leaves both reference counts unchanged.
        if (node.rev) std::swap(node.l, node.r);
        auto propagate = [&](int& child, int offset) {
            if (child == -1) return;
            pool->replace(child, pool->clone_if_shared(child));
            if (node.rev) reverse_node_inplace(child);
            if (node.has_lazy) all_apply_to_node(child, shift_operator(node.lazy, offset));
        };
        propagate(node.l, 0);
        propagate(node.r, subtree_size(node.l) + 1);
        node.lazy = ActedMonoid::op_id();
        node.rev = false;
        node.has_lazy = false;
    }

    int set_node_inplace(int t, int pos, T val) const {
        t = pool->clone_if_shared(t);
        push_inplace(t);
        int left_count = subtree_size((*pool)[t].l);
        if (pos < left_count) {
            int child = set_node_inplace((*pool)[t].l, pos, std::move(val));
            pool->replace((*pool)[t].l, child);
        } else if (pos == left_count) {
            (*pool)[t].val = std::move(val);
        } else {
            int child = set_node_inplace((*pool)[t].r, pos - left_count - 1, std::move(val));
            pool->replace((*pool)[t].r, child);
        }
        pull(t);
        return t;
    }

    int apply_node_inplace(int t, int offset, int query_left, int query_right, const F& f) const {
        if (t == -1 || query_right <= offset || offset + subtree_size(t) <= query_left) return t;
        t = pool->clone_if_shared(t);
        if (query_left <= offset && offset + subtree_size(t) <= query_right) {
            all_apply_to_node(t, shift_operator(f, offset - query_left));
            return t;
        }
        push_inplace(t);
        int left_count = subtree_size((*pool)[t].l);
        int child = apply_node_inplace((*pool)[t].l, offset, query_left, query_right, f);
        pool->replace((*pool)[t].l, child);
        int position = offset + left_count;
        if (query_left <= position && position < query_right) {
            (*pool)[t].val = mapping_at(shift_operator(f, position - query_left), (*pool)[t].val, 0);
        }
        child = apply_node_inplace((*pool)[t].r, position + 1, query_left, query_right, f);
        pool->replace((*pool)[t].r, child);
        pull(t);
        return t;
    }

    T get_value(int t, int pos, F inherited, bool reversed = false) const {
        while (t != -1) {
            const Node& node = (*pool)[t];
            bool cur_reversed = reversed ^ node.rev;
            int l = cur_reversed ? node.r : node.l;
            int r = cur_reversed ? node.l : node.r;
            int left_count = subtree_size(l);
            if (pos < left_count) {
                inherited = compose_for_child(inherited, t, reversed, 0);
                t = l;
                reversed = cur_reversed;
            } else if (pos == left_count) {
                return mapping_at(inherited, node.val, left_count);
            } else {
                pos -= left_count + 1;
                inherited = compose_for_child(inherited, t, reversed, left_count + 1);
                t = r;
                reversed = cur_reversed;
            }
        }
        return ActedMonoid::id();
    }

    T prod_dfs(int t, int ql, int qr, int offset, const F& inherited, bool reversed = false) const {
        if (t == -1 || qr <= offset || offset + (*pool)[t].count <= ql) return ActedMonoid::id();
        const Node& node = (*pool)[t];
        bool cur_reversed = reversed ^ node.rev;
        if (ql <= offset && offset + node.count <= qr) {
            if constexpr (!value_commutative) {
                if (reversed) return mapping_at(inherited, node.rprod, 0);
            }
            return mapping_at(inherited, node.prod, 0);
        }
        int l = cur_reversed ? node.r : node.l;
        int r = cur_reversed ? node.l : node.r;
        int left_count = subtree_size(l);
        int node_pos = offset + left_count;
        T res = prod_dfs(l, ql, qr, offset, compose_for_child(inherited, t, reversed, 0), cur_reversed);
        if (ql <= node_pos && node_pos < qr) res = ActedMonoid::op(res, mapping_at(inherited, node.val, left_count));
        return ActedMonoid::op(
            res, prod_dfs(r, ql, qr, node_pos + 1, compose_for_child(inherited, t, reversed, left_count + 1),
                          cur_reversed));
    }

    void dump_dfs(int t, std::vector<T>& res, const F& inherited, bool reversed = false) const {
        if (t == -1) return;
        const Node& node = (*pool)[t];
        bool cur_reversed = reversed ^ node.rev;
        int l = cur_reversed ? node.r : node.l;
        int r = cur_reversed ? node.l : node.r;
        int left_count = subtree_size(l);
        dump_dfs(l, res, compose_for_child(inherited, t, reversed, 0), cur_reversed);
        res.push_back(mapping_at(inherited, node.val, left_count));
        dump_dfs(r, res, compose_for_child(inherited, t, reversed, left_count + 1), cur_reversed);
    }

    void dump_range_dfs(int t, int ql, int qr, int offset, std::vector<T>& res, const F& inherited,
                        bool reversed = false) const {
        if (t == -1 || qr <= offset || offset + (*pool)[t].count <= ql) return;
        const Node& node = (*pool)[t];
        bool cur_reversed = reversed ^ node.rev;
        int l = cur_reversed ? node.r : node.l;
        int r = cur_reversed ? node.l : node.r;
        int left_count = subtree_size(l);
        int node_pos = offset + left_count;
        dump_range_dfs(l, ql, qr, offset, res, compose_for_child(inherited, t, reversed, 0), cur_reversed);
        if (ql <= node_pos && node_pos < qr) res.push_back(mapping_at(inherited, node.val, left_count));
        dump_range_dfs(r, ql, qr, node_pos + 1, res, compose_for_child(inherited, t, reversed, left_count + 1),
                       cur_reversed);
    }

    template <class Get>
    int build(int first, int last, const Get& get) const {
        if (first == last) return -1;
        int mid = first + (last - first) / 2;
        int l = build(first, mid, get);
        int r = build(mid + 1, last, get);
        return make_node(get(mid), false, l, r);
    }

    int import_node(const PersistentDynamicLazyMonoidArray& other, int t) const {
        if (t == -1) return -1;
        if (pool == other.pool) return t;
        const Node& node = (*other.pool)[t];
        int l = import_node(other, node.l);
        int r = import_node(other, node.r);
        return make_raw_node(node.val, node.prod, node.rprod, node.lazy, node.count, node.rev,
                             node.has_lazy, l, r);
    }

    explicit PersistentDynamicLazyMonoidArray(int node, std::uint32_t state,
                                              std::shared_ptr<Pool> node_pool)
        : root(node), rng_state(state), pool(std::move(node_pool)) {
        pool->retain(root);
    }

    PersistentDynamicLazyMonoidArray make_version(int node, std::uint32_t state) const {
        PersistentDynamicLazyMonoidArray result(node, state, pool);
        pool->discard_unreferenced();
        return result;
    }

   public:
    PersistentDynamicLazyMonoidArray()
        : root(-1),
          rng_state(std::uint32_t(std::chrono::steady_clock::now().time_since_epoch().count())),
          pool(std::make_shared<Pool>()) {
        if (rng_state == 0) rng_state = 1;
    }

    explicit PersistentDynamicLazyMonoidArray(int n)
        : PersistentDynamicLazyMonoidArray(n, ActedMonoid::id()) {}

    PersistentDynamicLazyMonoidArray(int n, const T& value) : PersistentDynamicLazyMonoidArray() {
        assert(0 <= n);
        pool->reserve(n);
        root = build(0, n, [&](int) { return value; });
        pool->retain(root);
        pool->discard_unreferenced();
    }

    explicit PersistentDynamicLazyMonoidArray(const std::vector<T>& v)
        : PersistentDynamicLazyMonoidArray() {
        pool->reserve(v.size());
        root = build(0, int(v.size()), [&](int i) { return v[i]; });
        pool->retain(root);
        pool->discard_unreferenced();
    }

    explicit PersistentDynamicLazyMonoidArray(std::vector<T>&& v) : PersistentDynamicLazyMonoidArray() {
        pool->reserve(v.size());
        root = build(0, int(v.size()), [&](int i) { return std::move(v[i]); });
        pool->retain(root);
        pool->discard_unreferenced();
    }

    template <typename U>
        requires(!std::same_as<U, T>) &&
                (requires(U x) { ActedMonoid::make(x); } || std::convertible_to<U, T>)
    explicit PersistentDynamicLazyMonoidArray(const std::vector<U>& v)
        : PersistentDynamicLazyMonoidArray() {
        pool->reserve(v.size());
        root = build(0, int(v.size()), [&](int i) { return make_value(v[i]); });
        pool->retain(root);
        pool->discard_unreferenced();
    }

    PersistentDynamicLazyMonoidArray(std::initializer_list<T> init)
        : PersistentDynamicLazyMonoidArray(std::vector<T>(init)) {}

    PersistentDynamicLazyMonoidArray(const PersistentDynamicLazyMonoidArray& other)
        : root(other.root), rng_state(other.rng_state), pool(other.pool) {
        if (pool) pool->retain(root);
    }

    PersistentDynamicLazyMonoidArray(PersistentDynamicLazyMonoidArray&& other) noexcept
        : root(other.root), rng_state(other.rng_state), pool(std::move(other.pool)) {
        other.root = -1;
    }

    PersistentDynamicLazyMonoidArray& operator=(const PersistentDynamicLazyMonoidArray& other) {
        if (this == &other) return *this;
        if (other.pool) other.pool->retain(other.root);
        if (pool) pool->release(root);
        root = other.root;
        rng_state = other.rng_state;
        pool = other.pool;
        return *this;
    }

    PersistentDynamicLazyMonoidArray& operator=(PersistentDynamicLazyMonoidArray&& other) noexcept {
        if (this == &other) return *this;
        if (pool) pool->release(root);
        root = other.root;
        rng_state = other.rng_state;
        pool = std::move(other.pool);
        other.root = -1;
        return *this;
    }

    ~PersistentDynamicLazyMonoidArray() {
        if (pool) pool->release(root);
    }

    int size() const {
        return subtree_size(root);
    }

    bool empty() const {
        return size() == 0;
    }

    void release() {
        if (pool) pool->release(root);
        root = -1;
        pool = std::make_shared<Pool>();
    }

    std::size_t node_count() const { return pool ? pool->size() : 0; }

    PersistentDynamicLazyMonoidArray clear() const {
        return make_version(-1, rng_state);
    }

    PersistentDynamicLazyMonoidArray insert(int pos, T value) const {
        assert(0 <= pos && pos <= size());
        int node = make_node(std::move(value), false, -1, -1);
        auto [l, r] = split_node(root, pos);
        return join(l, node, r);
    }

    PersistentDynamicLazyMonoidArray insert(int pos, const std::vector<T>& v) const {
        assert(0 <= pos && pos <= size());
        if (v.empty()) return *this;
        int mid = build(0, int(v.size()), [&](int i) { return v[i]; });
        auto [l, r] = split_node(root, pos);
        return join(l, mid, r);
    }

    PersistentDynamicLazyMonoidArray insert(int pos, std::vector<T>&& v) const {
        assert(0 <= pos && pos <= size());
        if (v.empty()) return *this;
        int mid = build(0, int(v.size()), [&](int i) { return std::move(v[i]); });
        auto [l, r] = split_node(root, pos);
        return join(l, mid, r);
    }

    PersistentDynamicLazyMonoidArray insert(int pos, std::initializer_list<T> init) const {
        return insert(pos, std::vector<T>(init));
    }

    PersistentDynamicLazyMonoidArray insert(int pos, const PersistentDynamicLazyMonoidArray& other) const {
        assert(0 <= pos && pos <= size());
        if (other.empty()) return *this;
        int mid = import_node(other, other.root);
        auto [l, r] = split_node(root, pos);
        return join(l, mid, r);
    }

    PersistentDynamicLazyMonoidArray push_back(T value) const {
        return insert(size(), std::move(value));
    }

    PersistentDynamicLazyMonoidArray push_front(T value) const {
        return insert(0, std::move(value));
    }

    PersistentDynamicLazyMonoidArray append(const std::vector<T>& v) const {
        return insert(size(), v);
    }

    PersistentDynamicLazyMonoidArray append(std::vector<T>&& v) const {
        return insert(size(), std::move(v));
    }

    PersistentDynamicLazyMonoidArray append(const PersistentDynamicLazyMonoidArray& other) const {
        return insert(size(), other);
    }

    PersistentDynamicLazyMonoidArray erase(int pos) const {
        assert(0 <= pos && pos < size());
        auto [a, b] = split_node(root, pos);
        auto [mid, c] = split_node(b, 1);
        (void)mid;
        return join(a, c);
    }

    PersistentDynamicLazyMonoidArray erase(int l, int r) const {
        assert(0 <= l && l <= r && r <= size());
        if (l == r) return *this;
        auto [a, b] = split_node(root, l);
        auto [mid, c] = split_node(b, r - l);
        (void)mid;
        return join(a, c);
    }

    PersistentDynamicLazyMonoidArray pop_back() const {
        assert(!empty());
        return erase(size() - 1);
    }

    PersistentDynamicLazyMonoidArray pop_front() const {
        assert(!empty());
        return erase(0);
    }

    T get(int pos) const {
        assert(0 <= pos && pos < size());
        return get_value(root, pos, ActedMonoid::op_id());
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

    PersistentDynamicLazyMonoidArray set(int pos, T value) const {
        assert(0 <= pos && pos < size());
        auto result = *this;
        result.set_inplace(pos, std::move(value));
        return result;
    }

    void set_inplace(int pos, T value) {
        assert(0 <= pos && pos < size());
        int next_root = set_node_inplace(root, pos, std::move(value));
        pool->replace(root, next_root);
        pool->discard_unreferenced();
    }

    PersistentDynamicLazyMonoidArray reverse(int l, int r) const {
        assert(0 <= l && l <= r && r <= size());
        if (l == r) return *this;
        auto [a, b] = split_node(root, l);
        auto [mid, c] = split_node(b, r - l);
        return join(a, reversed_node(mid), c);
    }

    PersistentDynamicLazyMonoidArray reverse() const {
        return make_version(reversed_node(root), rng_state);
    }

    PersistentDynamicLazyMonoidArray rotate(int l, int m, int r) const {
        assert(0 <= l && l <= m && m <= r && r <= size());
        if (l == m || m == r) return *this;
        auto [a, b] = split_node(root, l);
        auto [c, d] = split_node(b, m - l);
        auto [e, f] = split_node(d, r - m);
        return join(a, e, c, f);
    }

    PersistentDynamicLazyMonoidArray apply(int pos, const F& f) const {
        assert(0 <= pos && pos < size());
        return apply(pos, pos + 1, f);
    }

    PersistentDynamicLazyMonoidArray apply(int l, int r, const F& f) const {
        assert(0 <= l && l <= r && r <= size());
        if (l == r) return *this;
        auto result = *this;
        result.apply_inplace(l, r, f);
        return result;
    }

    void apply_inplace(int pos, const F& f) {
        assert(0 <= pos && pos < size());
        apply_inplace(pos, pos + 1, f);
    }

    void apply_inplace(int l, int r, const F& f) {
        assert(0 <= l && l <= r && r <= size());
        if (l == r) return;
        int next_root = apply_node_inplace(root, 0, l, r, f);
        pool->replace(root, next_root);
        pool->discard_unreferenced();
    }

    T prod(int l, int r) const {
        assert(0 <= l && l <= r && r <= size());
        if (l == r) return ActedMonoid::id();
        return prod_dfs(root, l, r, 0, ActedMonoid::op_id());
    }

    T all_prod() const {
        return root == -1 ? ActedMonoid::id() : (*pool)[root].prod;
    }

    std::pair<PersistentDynamicLazyMonoidArray, PersistentDynamicLazyMonoidArray> split(int pos) const {
        assert(0 <= pos && pos <= size());
        auto [l, r] = split_node(root, pos);
        PersistentDynamicLazyMonoidArray left(l, rng_state, pool);
        PersistentDynamicLazyMonoidArray right(r, rng_state, pool);
        pool->discard_unreferenced();
        return {std::move(left), std::move(right)};
    }

    PersistentDynamicLazyMonoidArray split_off(int pos) const {
        assert(0 <= pos && pos <= size());
        return make_version(split_node(root, pos).second, rng_state);
    }

    std::vector<T> to_vector() const {
        std::vector<T> res;
        res.reserve(size());
        dump_dfs(root, res, ActedMonoid::op_id());
        return res;
    }

    std::vector<T> to_vector(int l, int r) const {
        assert(0 <= l && l <= r && r <= size());
        std::vector<T> res;
        res.reserve(r - l);
        dump_range_dfs(root, l, r, 0, res, ActedMonoid::op_id());
        return res;
    }
};

}  // namespace ds
}  // namespace m1une

#endif  // M1UNE_PERSISTENT_DYNAMIC_LAZY_MONOID_ARRAY_HPP
