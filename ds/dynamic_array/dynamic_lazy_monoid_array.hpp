#ifndef M1UNE_DYNAMIC_LAZY_MONOID_ARRAY_HPP
#define M1UNE_DYNAMIC_LAZY_MONOID_ARRAY_HPP 1

#include <cassert>
#include <algorithm>
#include <concepts>
#include <cstddef>
#include <initializer_list>
#include <type_traits>
#include <utility>
#include <vector>

#include "../../acted_monoid/concept.hpp"

#include "../detail/dynamic_array_common.hpp"

namespace m1une {
namespace ds {

template <m1une::acted_monoid::IsActedMonoid ActedMonoid>
struct DynamicLazyMonoidArray {
    using T = typename ActedMonoid::value_type;
    using F = typename ActedMonoid::operator_type;

   private:
    static constexpr bool value_commutative = detail::array_commutative<ActedMonoid>;
    using ReverseProduct = detail::ArrayReverseProduct<ActedMonoid>;

    // An AVL tree over short contiguous runs. Only a root leaf may be
    // less than half full. Internal nodes store no individual element.
    static constexpr int capacity = value_commutative && sizeof(T) <= 16 ? 32 : 16;
    struct Node {
        T prod = ActedMonoid::id();
        [[no_unique_address]] ReverseProduct rprod = detail::array_reverse_product<ActedMonoid>(prod);
        F lazy = ActedMonoid::op_id();
        int l = 0, r = 0;  // At a leaf, l is the index of its block.
        int count = 0;
        unsigned char height = 0;
        bool rev = false, has_lazy = false;
    };

    std::vector<Node> pool = std::vector<Node>(1);
    std::vector<T> values;
    int root = 0;
    int free_leaf = 0, free_branch = 0, detached = 0;

    int node_count(int t) const { return pool[t].count; }
    int height(int t) const { return pool[t].height; }

    auto block(int t) { return values.begin() + std::size_t(pool[t].l) * capacity; }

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

    void reserve_storage(std::size_t n) {
        if (n == 0) return;
        std::size_t leaves = (n + capacity - 1) / capacity;
        // Leave room for splitting full blocks without moving the pool.
        if (leaves > 1) leaves *= 2;
        pool.reserve(2 * leaves);
        values.reserve(capacity * leaves);
    }

    // Reuse count as a link only after the node has left the tree.
    void recycle(int& head, int t) {
        pool[t].count = head;
        head = t;
    }

    int take(int& head) {
        int t = head;
        head = pool[t].count;
        return t;
    }

    void detach(int t) {
        if (t) recycle(height(t) ? detached : free_leaf, t);
    }

    // Dismantle erased subtrees on demand. Reclaiming a branch exposes
    // two more roots, so a range deletion never scans the removed values.
    void reclaim_branch() {
        int t = take(detached);
        detach(pool[t].l);
        detach(pool[t].r);
        recycle(free_branch, t);
    }

    int new_leaf(int count) {
        while (!free_leaf && detached) reclaim_branch();
        int t;
        if (free_leaf) {
            t = take(free_leaf);
            pool[t].rev = pool[t].has_lazy = false;
        } else {
            t = int(pool.size());
            pool.emplace_back();
            pool[t].l = int(values.size() / capacity);
            values.resize(values.size() + capacity, ActedMonoid::id());
        }
        pool[t].count = count;
        return t;
    }

    int new_branch() {
        if (!free_branch && detached) reclaim_branch();
        if (free_branch) return take(free_branch);
        pool.emplace_back();
        return int(pool.size()) - 1;
    }

    void apply_reverse(int t) {
        if (!t || node_count(t) == 1) return;
        Node& node = pool[t];
        if (node.height) std::swap(node.l, node.r);
        node.rev = !node.rev;
        if constexpr (!value_commutative) std::swap(node.prod, node.rprod);
        if (node.has_lazy) node.lazy = reverse_operator(node.lazy, node.count);
    }

    void all_apply(int t, const F& f) {
        Node& node = pool[t];
        node.prod = mapping_at(f, node.prod, 0);
        if constexpr (!value_commutative) {
            node.rprod = mapping_at(reverse_operator(f, node.count), node.rprod, 0);
        }
        node.lazy = node.has_lazy ? ActedMonoid::op_comp(f, node.lazy) : f;
        node.has_lazy = true;
    }

    void push(int t) {
        Node& node = pool[t];
        if (node.rev) {
            apply_reverse(node.l);
            apply_reverse(node.r);
            node.rev = false;
        }
        if (node.has_lazy) {
            all_apply(node.l, node.lazy);
            all_apply(node.r, shift_operator(node.lazy, node_count(node.l)));
            node.has_lazy = false;
        }
    }

    // Materialize a block only when an operation needs individual values.
    void expose(int t) {
        Node& node = pool[t];
        auto first = block(t);
        if (node.rev) {
            std::reverse(first, first + node.count);
            node.rev = false;
        }
        if (node.has_lazy) {
            for (int i = 0; i < node.count; ++i) first[i] = mapping_at(node.lazy, first[i], i);
            node.has_lazy = false;
        }
    }

    T fold(int t, int l, int r) {
        auto first = block(t);
        T prod = first[l];
        for (int i = l + 1; i < r; ++i) prod = ActedMonoid::op(prod, first[i]);
        return prod;
    }

    int refresh(int t) {
        Node& node = pool[t];
        node.prod = fold(t, 0, node.count);
        if constexpr (!value_commutative) {
            auto first = block(t);
            node.rprod = first[node.count - 1];
            for (int i = node.count - 2; i >= 0; --i) {
                node.rprod = ActedMonoid::op(node.rprod, first[i]);
            }
        }
        return t;
    }

    void pull(int t) {
        Node& node = pool[t];
        node.prod = ActedMonoid::op(pool[node.l].prod, pool[node.r].prod);
        if constexpr (!value_commutative) {
            node.rprod = ActedMonoid::op(pool[node.r].rprod, pool[node.l].rprod);
        }
    }

    int link(int t, int l, int r) {
        Node& node = pool[t];
        node.l = l;
        node.r = r;
        node.count = node_count(l) + node_count(r);
        node.height = 1 + std::max(height(l), height(r));
        node.rev = node.has_lazy = false;
        pull(t);
        return t;
    }

    // Merge two boundary blocks or redistribute them evenly if they do not fit.
    int pack(int l, int r) {
        expose(l);
        expose(r);
        int m = node_count(l), n = node_count(r);
        auto x = block(l), y = block(r);
        if (m + n <= capacity) {
            std::move(y, y + n, x + m);
            pool[l].count += n;
            pool[l].prod = ActedMonoid::op(pool[l].prod, pool[r].prod);
            if constexpr (!value_commutative) {
                pool[l].rprod = ActedMonoid::op(pool[r].rprod, pool[l].rprod);
            }
            recycle(free_leaf, r);
            return l;
        }
        int mid = (m + n) / 2;
        if (mid > m) {
            auto cut = y + (mid - m);
            std::move(y, cut, x + m);
            std::move(cut, y + n, y);
        } else {
            std::move_backward(y, y + n, y + (m + n - mid));
            std::move(x + mid, x + m, y);
        }
        pool[l].count = mid;
        pool[r].count = m + n - mid;
        refresh(l);
        refresh(r);
        return link(new_branch(), l, r);
    }

    int balance(int t, int l, int r) {
        if (height(l) > height(r) + 1) {
            push(l);
            int a = pool[l].l, b = pool[l].r;
            if (height(a) >= height(b)) return link(l, a, link(t, b, r));
            push(b);
            return link(b, link(l, a, pool[b].l), link(t, pool[b].r, r));
        }
        if (height(r) > height(l) + 1) {
            push(r);
            int a = pool[r].l, b = pool[r].r;
            if (height(a) <= height(b)) return link(r, link(t, l, a), b);
            push(a);
            return link(a, link(t, l, pool[a].l), link(r, pool[a].r, b));
        }
        return link(t, l, r);
    }

    int join(int l, int r) {
        if (!l || !r) return l ? l : r;
        // Descend to the adjacent leaf if one side is an underfull block.
        if (height(l) > height(r) + 1 || (height(l) && node_count(r) < capacity / 2)) {
            push(l);
            int child = join(pool[l].r, r);
            return balance(l, pool[l].l, child);
        }
        if (height(r) > height(l) + 1 || (height(r) && node_count(l) < capacity / 2)) {
            push(r);
            int child = join(l, pool[r].l);
            return balance(r, child, pool[r].r);
        }
        if (node_count(l) < capacity / 2 || node_count(r) < capacity / 2) return pack(l, r);
        return link(new_branch(), l, r);
    }

    std::pair<int, int> split(int t, int pos) {
        if (pos == 0) return {0, t};
        if (pos == node_count(t)) return {t, 0};
        if (!height(t)) {
            expose(t);
            int r = new_leaf(node_count(t) - pos);
            std::move(block(t) + pos, block(t) + node_count(t), block(r));
            pool[t].count = pos;
            return {refresh(t), refresh(r)};
        }
        push(t);
        int l = pool[t].l, r = pool[t].r;
        recycle(free_branch, t);
        int mid = node_count(l);
        if (pos == mid) return {l, r};
        if (pos < mid) {
            auto [a, b] = split(l, pos);
            return {a, join(b, r)};
        }
        auto [a, b] = split(r, pos - mid);
        return {join(l, a), b};
    }

    int insert_node(int t, int pos, T value) {
        if (!t) {
            t = new_leaf(1);
            block(t)[0] = std::move(value);
            return refresh(t);
        }
        if (!height(t)) {
            expose(t);
            if (node_count(t) < capacity) {
                auto first = block(t);
                std::move_backward(first + pos, first + node_count(t), first + node_count(t) + 1);
                first[pos] = std::move(value);
                ++pool[t].count;
                return refresh(t);
            }
            auto [l, r] = split(t, capacity / 2);
            if (pos < capacity / 2) l = insert_node(l, pos, std::move(value));
            else r = insert_node(r, pos - capacity / 2, std::move(value));
            return link(new_branch(), l, r);
        }
        push(t);
        int l = pool[t].l, r = pool[t].r;
        if (pos < node_count(l)) l = insert_node(l, pos, std::move(value));
        else r = insert_node(r, pos - node_count(l), std::move(value));
        return balance(t, l, r);
    }

    int erase_node(int t, int pos) {
        if (!height(t)) {
            if (node_count(t) == 1) {
                recycle(free_leaf, t);
                return 0;
            }
            expose(t);
            auto first = block(t);
            std::move(first + pos + 1, first + node_count(t), first + pos);
            --pool[t].count;
            return refresh(t);
        }
        push(t);
        int l = pool[t].l, r = pool[t].r;
        if (pos < node_count(l)) l = erase_node(l, pos);
        else r = erase_node(r, pos - node_count(l));
        if (node_count(l) < capacity / 2 || node_count(r) < capacity / 2) {
            recycle(free_branch, t);
            return join(l, r);
        }
        return balance(t, l, r);
    }

    void set_node(int t, int pos, T value) {
        if (!height(t)) {
            expose(t);
            block(t)[pos] = std::move(value);
            refresh(t);
            return;
        }
        push(t);
        int mid = node_count(pool[t].l);
        if (pos < mid) set_node(pool[t].l, pos, std::move(value));
        else set_node(pool[t].r, pos - mid, std::move(value));
        pull(t);
    }

    void apply_range(int t, int l, int r, const F& f) {
        if (l == 0 && r == node_count(t)) {
            all_apply(t, f);
            return;
        }
        if (!height(t)) {
            expose(t);
            auto first = block(t);
            for (int i = l; i < r; ++i) first[i] = mapping_at(f, first[i], i - l);
            refresh(t);
            return;
        }
        push(t);
        int mid = node_count(pool[t].l);
        if (l < mid) apply_range(pool[t].l, l, std::min(r, mid), f);
        if (r > mid) {
            apply_range(pool[t].r, std::max(0, l - mid), r - mid, shift_operator(f, std::max(0, mid - l)));
        }
        pull(t);
    }

    T prod_range(int t, int l, int r) {
        if (l == 0 && r == node_count(t)) return pool[t].prod;
        if (!height(t)) {
            expose(t);
            return fold(t, l, r);
        }
        push(t);
        int mid = node_count(pool[t].l);
        if (r <= mid) return prod_range(pool[t].l, l, r);
        if (l >= mid) return prod_range(pool[t].r, l - mid, r - mid);
        return ActedMonoid::op(prod_range(pool[t].l, l, mid), prod_range(pool[t].r, 0, r - mid));
    }

    void dump(int t, int l, int r, std::vector<T>& result) {
        if (!height(t)) {
            expose(t);
            result.insert(result.end(), block(t) + l, block(t) + r);
            return;
        }
        push(t);
        int mid = node_count(pool[t].l);
        if (l < mid) dump(pool[t].l, l, std::min(r, mid), result);
        if (r > mid) dump(pool[t].r, std::max(0, l - mid), r - mid, result);
    }

    int clone_subtree_from(const DynamicLazyMonoidArray& other, int t) {
        if (!t) return 0;
        // Save indices, not references, across allocations during self-insertion.
        Node node = other.pool[t];
        if (!node.height) {
            int leaf = new_leaf(node.count);
            auto first = other.values.begin() + std::size_t(node.l) * capacity;
            std::copy_n(first, node.count, block(leaf));
            node.l = pool[leaf].l;
            pool[leaf] = std::move(node);
            return leaf;
        }
        node.l = clone_subtree_from(other, node.l);
        node.r = clone_subtree_from(other, node.r);
        int branch = new_branch();
        pool[branch] = std::move(node);
        return branch;
    }

    template <class Get>
    int build(int first, int last, const Get& get) {
        int n = last - first;
        if (!n) return 0;
        if (n <= capacity) {
            int t = new_leaf(n);
            auto out = block(t);
            for (int i = 0; i < n; ++i) out[i] = get(first + i);
            return refresh(t);
        }
        // Divide by the number of blocks so the last leaf is not a short tail.
        int leaves = (n - 1) / capacity + 1;
        int mid = first + int(1LL * n * (leaves / 2) / leaves);
        int l = build(first, mid, get);
        int r = build(mid, last, get);
        return link(new_branch(), l, r);
    }

    void insert_tree(int pos, int tree) {
        if (!tree) return;
        auto [l, r] = split(root, pos);
        root = join(join(l, tree), r);
    }

    void reset_to_empty() {
        pool.clear();
        pool.emplace_back();
        values.clear();
        root = free_leaf = free_branch = detached = 0;
    }

   public:
    DynamicLazyMonoidArray() = default;
    DynamicLazyMonoidArray(const DynamicLazyMonoidArray&) = default;
    DynamicLazyMonoidArray& operator=(const DynamicLazyMonoidArray&) = default;

    DynamicLazyMonoidArray(DynamicLazyMonoidArray&& other) noexcept
        : pool(std::move(other.pool)), values(std::move(other.values)), root(other.root),
          free_leaf(other.free_leaf), free_branch(other.free_branch), detached(other.detached) {
        other.reset_to_empty();
    }

    DynamicLazyMonoidArray& operator=(DynamicLazyMonoidArray&& other) noexcept {
        if (this != &other) {
            pool = std::move(other.pool);
            values = std::move(other.values);
            root = other.root;
            free_leaf = other.free_leaf;
            free_branch = other.free_branch;
            detached = other.detached;
            other.reset_to_empty();
        }
        return *this;
    }

    explicit DynamicLazyMonoidArray(int n) : DynamicLazyMonoidArray(n, ActedMonoid::id()) {}

    DynamicLazyMonoidArray(int n, const T& value) : DynamicLazyMonoidArray() {
        assert(0 <= n);
        reserve_storage(n);
        root = build(0, n, [&](int) { return value; });
    }

    explicit DynamicLazyMonoidArray(const std::vector<T>& v) : DynamicLazyMonoidArray() {
        reserve_storage(v.size());
        root = build(0, int(v.size()), [&](int i) { return v[i]; });
    }

    explicit DynamicLazyMonoidArray(std::vector<T>&& v) : DynamicLazyMonoidArray() {
        reserve_storage(v.size());
        root = build(0, int(v.size()), [&](int i) { return std::move(v[i]); });
    }

    template <typename U>
        requires(!std::same_as<U, T>) && (requires(U x) { ActedMonoid::make(x); } || std::convertible_to<U, T>)
    explicit DynamicLazyMonoidArray(const std::vector<U>& v) : DynamicLazyMonoidArray() {
        reserve_storage(v.size());
        root = build(0, int(v.size()), [&](int i) { return make_value(v[i]); });
    }

    DynamicLazyMonoidArray(std::initializer_list<T> init) : DynamicLazyMonoidArray() {
        reserve_storage(init.size());
        root = build(0, int(init.size()), [&](int i) { return init.begin()[i]; });
    }

    int size() const {
        return node_count(root);
    }

    bool empty() const {
        return size() == 0;
    }

    void clear() {
        reset_to_empty();
    }

    void insert(int pos, T value) {
        assert(0 <= pos && pos <= size());
        root = insert_node(root, pos, std::move(value));
    }

    void insert(int pos, const std::vector<T>& v) {
        assert(0 <= pos && pos <= size());
        int mid = build(0, int(v.size()), [&](int i) { return v[i]; });
        insert_tree(pos, mid);
    }

    void insert(int pos, std::vector<T>&& v) {
        assert(0 <= pos && pos <= size());
        int mid = build(0, int(v.size()), [&](int i) { return std::move(v[i]); });
        insert_tree(pos, mid);
    }

    void insert(int pos, std::initializer_list<T> init) {
        insert(pos, std::vector<T>(init));
    }

    void insert(int pos, const DynamicLazyMonoidArray& other) {
        assert(0 <= pos && pos <= size());
        if (other.empty()) return;
        int mid = clone_subtree_from(other, other.root);
        insert_tree(pos, mid);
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

    void append(const DynamicLazyMonoidArray& other) {
        insert(size(), other);
    }

    void erase(int pos) {
        assert(0 <= pos && pos < size());
        root = erase_node(root, pos);
    }

    void erase(int l, int r) {
        assert(0 <= l && l <= r && r <= size());
        if (l == r) return;
        auto [a, rest] = split(root, l);
        auto [b, c] = split(rest, r - l);
        detach(b);
        root = join(a, c);
    }

    void pop_back() {
        assert(!empty());
        erase(size() - 1);
    }

    void pop_front() {
        assert(!empty());
        erase(0);
    }

    T get(int pos) {
        assert(0 <= pos && pos < size());
        return prod_range(root, pos, pos + 1);
    }

    T operator[](int pos) {
        return get(pos);
    }

    T front() {
        assert(!empty());
        return get(0);
    }

    T back() {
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
        auto [a, rest] = split(root, l);
        auto [b, c] = split(rest, r - l);
        apply_reverse(b);
        root = join(join(a, b), c);
    }

    void reverse() {
        apply_reverse(root);
    }

    void rotate(int l, int m, int r) {
        assert(0 <= l && l <= m && m <= r && r <= size());
        if (l == m || m == r) return;
        auto [a, rest] = split(root, l);
        auto [b, tail] = split(rest, m - l);
        auto [c, d] = split(tail, r - m);
        root = join(join(a, c), join(b, d));
    }

    void apply(int pos, const F& f) {
        assert(0 <= pos && pos < size());
        apply_range(root, pos, pos + 1, f);
    }

    void apply(int l, int r, const F& f) {
        assert(0 <= l && l <= r && r <= size());
        if (l == r) return;
        apply_range(root, l, r, f);
    }

    T prod(int l, int r) {
        assert(0 <= l && l <= r && r <= size());
        if (l == r) return ActedMonoid::id();
        return prod_range(root, l, r);
    }

    T all_prod() const {
        return pool[root].prod;
    }

    std::vector<T> to_vector() {
        return to_vector(0, size());
    }

    std::vector<T> to_vector(int l, int r) {
        assert(0 <= l && l <= r && r <= size());
        std::vector<T> res;
        res.reserve(r - l);
        if (l != r) dump(root, l, r, res);
        return res;
    }

    DynamicLazyMonoidArray split_off(int pos) {
        assert(0 <= pos && pos <= size());
        auto [l, r] = split(root, pos);
        root = l;

        DynamicLazyMonoidArray res;
        res.reserve_storage(node_count(r));
        res.root = res.clone_subtree_from(*this, r);
        detach(r);
        return res;
    }
};

}  // namespace ds
}  // namespace m1une

#endif  // M1UNE_DYNAMIC_LAZY_MONOID_ARRAY_HPP
