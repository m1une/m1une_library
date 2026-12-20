#ifndef M1UNE_PERSISTENT_DYNAMIC_MONOID_ARRAY_HPP
#define M1UNE_PERSISTENT_DYNAMIC_MONOID_ARRAY_HPP 1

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

#include "../../monoid/concept.hpp"
#include "../detail/dynamic_array_common.hpp"
#include "../detail/persistent_binary_node_pool.hpp"

namespace m1une {
namespace ds {

template <m1une::monoid::IsMonoid Monoid>
struct PersistentDynamicMonoidArray {
    using T = typename Monoid::value_type;

   private:
    static constexpr bool value_commutative = detail::array_commutative<Monoid>;
    using ReverseProduct = detail::ArrayReverseProduct<Monoid>;

    struct Node {
        T val, prod;
        [[no_unique_address]] ReverseProduct rprod;
        int count;
        int l, r;
        bool rev;

        Node(T value, T product, ReverseProduct reverse_product, int node_count, int left, int right,
             bool reversed)
            : val(std::move(value)),
              prod(std::move(product)),
              rprod(std::move(reverse_product)),
              count(node_count),
              l(left),
              r(right),
              rev(reversed) {}
    };

    int root;
    std::uint32_t rng_state;
    using Pool = detail::PersistentBinaryNodePool<Node>;

    std::shared_ptr<Pool> pool;

    int subtree_size(int t) const {
        return t == -1 ? 0 : (*pool)[t].count;
    }

    T node_prod(int t) const {
        return t == -1 ? Monoid::id() : (*pool)[t].prod;
    }

    T node_rprod(int t) const {
        return t == -1 ? Monoid::id() : (*pool)[t].rprod;
    }

    template <typename U>
    static T make_value(const U& value) {
        if constexpr (requires(U x) { Monoid::make(x); }) {
            return Monoid::make(value);
        } else {
            return static_cast<T>(value);
        }
    }

    int make_node(T val, bool rev, int l, int r) const {
        T prod = Monoid::op(Monoid::op(node_prod(l), val), node_prod(r));
        ReverseProduct rprod = [&]() -> ReverseProduct {
            if constexpr (value_commutative) return {};
            else return Monoid::op(Monoid::op(node_rprod(r), val), node_rprod(l));
        }();
        if constexpr (!value_commutative) {
            if (rev) std::swap(prod, rprod);
        }
        int count = 1 + subtree_size(l) + subtree_size(r);
        return pool->emplace(std::move(val), std::move(prod), std::move(rprod), count, l, r, rev);
    }

    int reversed_node(int t) const {
        if (t == -1) return -1;
        int result = pool->clone(t);
        Node& node = (*pool)[result];
        node.rev = !node.rev;
        if constexpr (!value_commutative) std::swap(node.prod, node.rprod);
        return result;
    }

    Node pushed(int t) const {
        Node node = (*pool)[t];
        if (node.rev) {
            std::swap(node.l, node.r);
            node.l = reversed_node(node.l);
            node.r = reversed_node(node.r);
        }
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

    PersistentDynamicMonoidArray join(int a, int b, int c = -1, int d = -1) const {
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

    int set_node(int t, int pos, T val) const {
        Node node = pushed(t);
        int left_count = subtree_size(node.l);
        if (pos < left_count) {
            int l = set_node(node.l, pos, std::move(val));
            return make_node(std::move(node.val), false, l, node.r);
        }
        if (pos == left_count) {
            return make_node(std::move(val), false, node.l, node.r);
        }
        int r = set_node(node.r, pos - left_count - 1, std::move(val));
        return make_node(std::move(node.val), false, node.l, r);
    }

    void pull(int t) const {
        Node& node = (*pool)[t];
        node.prod = Monoid::op(Monoid::op(node_prod(node.l), node.val), node_prod(node.r));
        if constexpr (!value_commutative) {
            node.rprod = Monoid::op(Monoid::op(node_rprod(node.r), node.val), node_rprod(node.l));
            if (node.rev) std::swap(node.prod, node.rprod);
        }
    }

    int set_node_inplace(int t, int pos, T val, bool inherited_reversed = false) const {
        t = pool->clone_if_shared(t);
        const bool reversed = inherited_reversed ^ (*pool)[t].rev;
        const int logical_left = reversed ? (*pool)[t].r : (*pool)[t].l;
        const int left_count = subtree_size(logical_left);
        if (pos < left_count) {
            int child = set_node_inplace(logical_left, pos, std::move(val), reversed);
            if (reversed) {
                pool->replace((*pool)[t].r, child);
            } else {
                pool->replace((*pool)[t].l, child);
            }
        } else if (pos == left_count) {
            (*pool)[t].val = std::move(val);
        } else {
            const int logical_right = reversed ? (*pool)[t].l : (*pool)[t].r;
            int child = set_node_inplace(logical_right, pos - left_count - 1, std::move(val), reversed);
            if (reversed) {
                pool->replace((*pool)[t].l, child);
            } else {
                pool->replace((*pool)[t].r, child);
            }
        }
        pull(t);
        return t;
    }

    int find_node(int t, int pos) const {
        bool reversed = false;
        while (t != -1) {
            const Node& node = (*pool)[t];
            bool cur_reversed = reversed ^ node.rev;
            int l = cur_reversed ? node.r : node.l;
            int r = cur_reversed ? node.l : node.r;
            int left_count = subtree_size(l);
            if (pos < left_count) {
                t = l;
                reversed = cur_reversed;
            } else if (pos == left_count) {
                return t;
            } else {
                pos -= left_count + 1;
                t = r;
                reversed = cur_reversed;
            }
        }
        return -1;
    }

    T prod_dfs(int t, int ql, int qr, int offset, bool reversed = false) const {
        if (t == -1 || qr <= offset || offset + (*pool)[t].count <= ql) return Monoid::id();
        const Node& node = (*pool)[t];
        if (ql <= offset && offset + node.count <= qr) {
            if constexpr (!value_commutative) {
                if (reversed) return node.rprod;
            }
            return node.prod;
        }
        bool cur_reversed = reversed ^ node.rev;
        int l = cur_reversed ? node.r : node.l;
        int r = cur_reversed ? node.l : node.r;
        int left_count = subtree_size(l);
        int node_pos = offset + left_count;
        T res = prod_dfs(l, ql, qr, offset, cur_reversed);
        if (ql <= node_pos && node_pos < qr) res = Monoid::op(res, node.val);
        return Monoid::op(res, prod_dfs(r, ql, qr, node_pos + 1, cur_reversed));
    }

    void dump_dfs(int t, std::vector<T>& res, bool reversed = false) const {
        if (t == -1) return;
        const Node& node = (*pool)[t];
        bool cur_reversed = reversed ^ node.rev;
        int l = cur_reversed ? node.r : node.l;
        int r = cur_reversed ? node.l : node.r;
        dump_dfs(l, res, cur_reversed);
        res.push_back(node.val);
        dump_dfs(r, res, cur_reversed);
    }

    void dump_range_dfs(int t, int ql, int qr, int offset, std::vector<T>& res, bool reversed = false) const {
        if (t == -1 || qr <= offset || offset + (*pool)[t].count <= ql) return;
        const Node& node = (*pool)[t];
        bool cur_reversed = reversed ^ node.rev;
        int l = cur_reversed ? node.r : node.l;
        int r = cur_reversed ? node.l : node.r;
        int left_count = subtree_size(l);
        int node_pos = offset + left_count;
        dump_range_dfs(l, ql, qr, offset, res, cur_reversed);
        if (ql <= node_pos && node_pos < qr) res.push_back(node.val);
        dump_range_dfs(r, ql, qr, node_pos + 1, res, cur_reversed);
    }

    template <class Get>
    int build(int first, int last, const Get& get) const {
        if (first == last) return -1;
        int mid = first + (last - first) / 2;
        int l = build(first, mid, get);
        int r = build(mid + 1, last, get);
        return make_node(get(mid), false, l, r);
    }

    int import_node(const PersistentDynamicMonoidArray& other, int t) const {
        if (t == -1) return -1;
        if (pool == other.pool) return t;
        const Node& node = (*other.pool)[t];
        int l = import_node(other, node.l);
        int r = import_node(other, node.r);
        return make_node(node.val, node.rev, l, r);
    }

    explicit PersistentDynamicMonoidArray(int node, std::uint32_t state,
                                          std::shared_ptr<Pool> node_pool)
        : root(node), rng_state(state), pool(std::move(node_pool)) {
        pool->retain(root);
    }

    PersistentDynamicMonoidArray make_version(int node, std::uint32_t state) const {
        PersistentDynamicMonoidArray result(node, state, pool);
        pool->discard_unreferenced();
        return result;
    }

   public:
    PersistentDynamicMonoidArray()
        : root(-1),
          rng_state(std::uint32_t(std::chrono::steady_clock::now().time_since_epoch().count())),
          pool(std::make_shared<Pool>()) {
        if (rng_state == 0) rng_state = 1;
    }

    explicit PersistentDynamicMonoidArray(int n) : PersistentDynamicMonoidArray(n, Monoid::id()) {}

    PersistentDynamicMonoidArray(int n, const T& value) : PersistentDynamicMonoidArray() {
        assert(0 <= n);
        pool->reserve(n);
        root = build(0, n, [&](int) { return value; });
        pool->retain(root);
        pool->discard_unreferenced();
    }

    explicit PersistentDynamicMonoidArray(const std::vector<T>& v) : PersistentDynamicMonoidArray() {
        pool->reserve(v.size());
        root = build(0, int(v.size()), [&](int i) { return v[i]; });
        pool->retain(root);
        pool->discard_unreferenced();
    }

    explicit PersistentDynamicMonoidArray(std::vector<T>&& v) : PersistentDynamicMonoidArray() {
        pool->reserve(v.size());
        root = build(0, int(v.size()), [&](int i) { return std::move(v[i]); });
        pool->retain(root);
        pool->discard_unreferenced();
    }

    template <typename U>
        requires(!std::same_as<U, T>) && (requires(U x) { Monoid::make(x); } || std::convertible_to<U, T>)
    explicit PersistentDynamicMonoidArray(const std::vector<U>& v) : PersistentDynamicMonoidArray() {
        pool->reserve(v.size());
        root = build(0, int(v.size()), [&](int i) { return make_value(v[i]); });
        pool->retain(root);
        pool->discard_unreferenced();
    }

    PersistentDynamicMonoidArray(std::initializer_list<T> init)
        : PersistentDynamicMonoidArray(std::vector<T>(init)) {}

    PersistentDynamicMonoidArray(const PersistentDynamicMonoidArray& other)
        : root(other.root), rng_state(other.rng_state), pool(other.pool) {
        if (pool) pool->retain(root);
    }

    PersistentDynamicMonoidArray(PersistentDynamicMonoidArray&& other) noexcept
        : root(other.root), rng_state(other.rng_state), pool(std::move(other.pool)) {
        other.root = -1;
    }

    PersistentDynamicMonoidArray& operator=(const PersistentDynamicMonoidArray& other) {
        if (this == &other) return *this;
        if (other.pool) other.pool->retain(other.root);
        if (pool) pool->release(root);
        root = other.root;
        rng_state = other.rng_state;
        pool = other.pool;
        return *this;
    }

    PersistentDynamicMonoidArray& operator=(PersistentDynamicMonoidArray&& other) noexcept {
        if (this == &other) return *this;
        if (pool) pool->release(root);
        root = other.root;
        rng_state = other.rng_state;
        pool = std::move(other.pool);
        other.root = -1;
        return *this;
    }

    ~PersistentDynamicMonoidArray() {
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

    PersistentDynamicMonoidArray clear() const {
        return make_version(-1, rng_state);
    }

    PersistentDynamicMonoidArray insert(int pos, T value) const {
        assert(0 <= pos && pos <= size());
        int node = make_node(std::move(value), false, -1, -1);
        auto [l, r] = split_node(root, pos);
        return join(l, node, r);
    }

    PersistentDynamicMonoidArray insert(int pos, const std::vector<T>& v) const {
        assert(0 <= pos && pos <= size());
        if (v.empty()) return *this;
        int mid = build(0, int(v.size()), [&](int i) { return v[i]; });
        auto [l, r] = split_node(root, pos);
        return join(l, mid, r);
    }

    PersistentDynamicMonoidArray insert(int pos, std::vector<T>&& v) const {
        assert(0 <= pos && pos <= size());
        if (v.empty()) return *this;
        int mid = build(0, int(v.size()), [&](int i) { return std::move(v[i]); });
        auto [l, r] = split_node(root, pos);
        return join(l, mid, r);
    }

    PersistentDynamicMonoidArray insert(int pos, std::initializer_list<T> init) const {
        return insert(pos, std::vector<T>(init));
    }

    PersistentDynamicMonoidArray insert(int pos, const PersistentDynamicMonoidArray& other) const {
        assert(0 <= pos && pos <= size());
        if (other.empty()) return *this;
        int mid = import_node(other, other.root);
        auto [l, r] = split_node(root, pos);
        return join(l, mid, r);
    }

    PersistentDynamicMonoidArray push_back(T value) const {
        return insert(size(), std::move(value));
    }

    PersistentDynamicMonoidArray push_front(T value) const {
        return insert(0, std::move(value));
    }

    PersistentDynamicMonoidArray append(const std::vector<T>& v) const {
        return insert(size(), v);
    }

    PersistentDynamicMonoidArray append(std::vector<T>&& v) const {
        return insert(size(), std::move(v));
    }

    PersistentDynamicMonoidArray append(const PersistentDynamicMonoidArray& other) const {
        return insert(size(), other);
    }

    PersistentDynamicMonoidArray erase(int pos) const {
        assert(0 <= pos && pos < size());
        auto [a, b] = split_node(root, pos);
        auto [mid, c] = split_node(b, 1);
        (void)mid;
        return join(a, c);
    }

    PersistentDynamicMonoidArray erase(int l, int r) const {
        assert(0 <= l && l <= r && r <= size());
        if (l == r) return *this;
        auto [a, b] = split_node(root, l);
        auto [mid, c] = split_node(b, r - l);
        (void)mid;
        return join(a, c);
    }

    PersistentDynamicMonoidArray pop_back() const {
        assert(!empty());
        return erase(size() - 1);
    }

    PersistentDynamicMonoidArray pop_front() const {
        assert(!empty());
        return erase(0);
    }

    T get(int pos) const {
        assert(0 <= pos && pos < size());
        return (*pool)[find_node(root, pos)].val;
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

    PersistentDynamicMonoidArray set(int pos, T value) const {
        assert(0 <= pos && pos < size());
        return make_version(set_node(root, pos, std::move(value)), rng_state);
    }

    void set_inplace(int pos, T value) {
        assert(0 <= pos && pos < size());
        int next_root = set_node_inplace(root, pos, std::move(value));
        pool->replace(root, next_root);
        pool->discard_unreferenced();
    }

    PersistentDynamicMonoidArray reverse(int l, int r) const {
        assert(0 <= l && l <= r && r <= size());
        if (l == r) return *this;
        auto [a, b] = split_node(root, l);
        auto [mid, c] = split_node(b, r - l);
        return join(a, reversed_node(mid), c);
    }

    PersistentDynamicMonoidArray reverse() const {
        return make_version(reversed_node(root), rng_state);
    }

    PersistentDynamicMonoidArray rotate(int l, int m, int r) const {
        assert(0 <= l && l <= m && m <= r && r <= size());
        if (l == m || m == r) return *this;
        auto [a, b] = split_node(root, l);
        auto [c, d] = split_node(b, m - l);
        auto [e, f] = split_node(d, r - m);
        return join(a, e, c, f);
    }

    T prod(int l, int r) const {
        assert(0 <= l && l <= r && r <= size());
        if (l == r) return Monoid::id();
        return prod_dfs(root, l, r, 0);
    }

    T all_prod() const {
        return root == -1 ? Monoid::id() : (*pool)[root].prod;
    }

    std::pair<PersistentDynamicMonoidArray, PersistentDynamicMonoidArray> split(int pos) const {
        assert(0 <= pos && pos <= size());
        auto [l, r] = split_node(root, pos);
        PersistentDynamicMonoidArray left(l, rng_state, pool);
        PersistentDynamicMonoidArray right(r, rng_state, pool);
        pool->discard_unreferenced();
        return {std::move(left), std::move(right)};
    }

    PersistentDynamicMonoidArray split_off(int pos) const {
        assert(0 <= pos && pos <= size());
        return make_version(split_node(root, pos).second, rng_state);
    }

    std::vector<T> to_vector() const {
        std::vector<T> res;
        res.reserve(size());
        dump_dfs(root, res);
        return res;
    }

    std::vector<T> to_vector(int l, int r) const {
        assert(0 <= l && l <= r && r <= size());
        std::vector<T> res;
        res.reserve(r - l);
        dump_range_dfs(root, l, r, 0, res);
        return res;
    }
};

}  // namespace ds
}  // namespace m1une

#endif  // M1UNE_PERSISTENT_DYNAMIC_MONOID_ARRAY_HPP
