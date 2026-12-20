#ifndef M1UNE_PERSISTENT_DYNAMIC_ARRAY_HPP
#define M1UNE_PERSISTENT_DYNAMIC_ARRAY_HPP 1

#include <cassert>
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <deque>
#include <initializer_list>
#include <limits>
#include <memory>
#include <utility>
#include <vector>

#include "../detail/dynamic_array_common.hpp"
#include "../detail/persistent_binary_node_pool.hpp"

namespace m1une {
namespace ds {

template <typename T>
struct PersistentDynamicArray {
   private:
    struct Node {
        T val;
        int count;
        int l, r;
        bool rev;

        Node(T value, int node_count, int left, int right, bool reversed)
            : val(std::move(value)),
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

    int make_node(T val, bool rev, int l, int r) const {
        int count = 1 + subtree_size(l) + subtree_size(r);
        return pool->emplace(std::move(val), count, l, r, rev);
    }

    int reversed_node(int t) const {
        if (t == -1) return -1;
        const Node& node = (*pool)[t];
        return make_node(node.val, !node.rev, node.l, node.r);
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

    PersistentDynamicArray join(int a, int b, int c = -1, int d = -1) const {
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

    int import_node(const PersistentDynamicArray& other, int t) const {
        if (t == -1) return -1;
        if (pool == other.pool) return t;
        const Node& node = (*other.pool)[t];
        int l = import_node(other, node.l);
        int r = import_node(other, node.r);
        return make_node(node.val, node.rev, l, r);
    }

    explicit PersistentDynamicArray(int node, std::uint32_t state, std::shared_ptr<Pool> node_pool)
        : root(node), rng_state(state), pool(std::move(node_pool)) {
        pool->retain(root);
    }

    PersistentDynamicArray make_version(int node, std::uint32_t state) const {
        PersistentDynamicArray result(node, state, pool);
        pool->discard_unreferenced();
        return result;
    }

   public:
    PersistentDynamicArray()
        : root(-1),
          rng_state(std::uint32_t(std::chrono::steady_clock::now().time_since_epoch().count())),
          pool(std::make_shared<Pool>()) {
        if (rng_state == 0) rng_state = 1;
    }

    explicit PersistentDynamicArray(int n) : PersistentDynamicArray(n, T()) {}

    PersistentDynamicArray(int n, const T& value) : PersistentDynamicArray() {
        assert(0 <= n);
        root = build(0, n, [&](int) { return value; });
        pool->retain(root);
        pool->discard_unreferenced();
    }

    explicit PersistentDynamicArray(const std::vector<T>& v) : PersistentDynamicArray() {
        root = build(0, int(v.size()), [&](int i) { return v[i]; });
        pool->retain(root);
        pool->discard_unreferenced();
    }

    explicit PersistentDynamicArray(std::vector<T>&& v) : PersistentDynamicArray() {
        root = build(0, int(v.size()), [&](int i) { return std::move(v[i]); });
        pool->retain(root);
        pool->discard_unreferenced();
    }

    PersistentDynamicArray(std::initializer_list<T> init) : PersistentDynamicArray(std::vector<T>(init)) {}

    PersistentDynamicArray(const PersistentDynamicArray& other)
        : root(other.root), rng_state(other.rng_state), pool(other.pool) {
        if (pool) pool->retain(root);
    }

    PersistentDynamicArray(PersistentDynamicArray&& other) noexcept
        : root(other.root), rng_state(other.rng_state), pool(std::move(other.pool)) {
        other.root = -1;
    }

    PersistentDynamicArray& operator=(const PersistentDynamicArray& other) {
        if (this == &other) return *this;
        if (other.pool) other.pool->retain(other.root);
        if (pool) pool->release(root);
        root = other.root;
        rng_state = other.rng_state;
        pool = other.pool;
        return *this;
    }

    PersistentDynamicArray& operator=(PersistentDynamicArray&& other) noexcept {
        if (this == &other) return *this;
        if (pool) pool->release(root);
        root = other.root;
        rng_state = other.rng_state;
        pool = std::move(other.pool);
        other.root = -1;
        return *this;
    }

    ~PersistentDynamicArray() {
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

    PersistentDynamicArray clear() const {
        return make_version(-1, rng_state);
    }

    PersistentDynamicArray insert(int pos, T val) const {
        assert(0 <= pos && pos <= size());
        int node = make_node(std::move(val), false, -1, -1);
        auto [l, r] = split_node(root, pos);
        return join(l, node, r);
    }

    PersistentDynamicArray insert(int pos, const std::vector<T>& v) const {
        assert(0 <= pos && pos <= size());
        if (v.empty()) return *this;
        int mid = build(0, int(v.size()), [&](int i) { return v[i]; });
        auto [l, r] = split_node(root, pos);
        return join(l, mid, r);
    }

    PersistentDynamicArray insert(int pos, std::vector<T>&& v) const {
        assert(0 <= pos && pos <= size());
        if (v.empty()) return *this;
        int mid = build(0, int(v.size()), [&](int i) { return std::move(v[i]); });
        auto [l, r] = split_node(root, pos);
        return join(l, mid, r);
    }

    PersistentDynamicArray insert(int pos, std::initializer_list<T> init) const {
        return insert(pos, std::vector<T>(init));
    }

    PersistentDynamicArray insert(int pos, const PersistentDynamicArray& other) const {
        assert(0 <= pos && pos <= size());
        if (other.empty()) return *this;
        int mid = import_node(other, other.root);
        auto [l, r] = split_node(root, pos);
        return join(l, mid, r);
    }

    PersistentDynamicArray push_back(T val) const {
        return insert(size(), std::move(val));
    }

    PersistentDynamicArray push_front(T val) const {
        return insert(0, std::move(val));
    }

    PersistentDynamicArray append(const std::vector<T>& v) const {
        return insert(size(), v);
    }

    PersistentDynamicArray append(std::vector<T>&& v) const {
        return insert(size(), std::move(v));
    }

    PersistentDynamicArray append(const PersistentDynamicArray& other) const {
        return insert(size(), other);
    }

    PersistentDynamicArray erase(int pos) const {
        assert(0 <= pos && pos < size());
        auto [a, b] = split_node(root, pos);
        auto [mid, c] = split_node(b, 1);
        (void)mid;
        return join(a, c);
    }

    PersistentDynamicArray erase(int l, int r) const {
        assert(0 <= l && l <= r && r <= size());
        if (l == r) return *this;
        auto [a, b] = split_node(root, l);
        auto [mid, c] = split_node(b, r - l);
        (void)mid;
        return join(a, c);
    }

    PersistentDynamicArray pop_back() const {
        assert(!empty());
        return erase(size() - 1);
    }

    PersistentDynamicArray pop_front() const {
        assert(!empty());
        return erase(0);
    }

    const T& at(int pos) const {
        assert(0 <= pos && pos < size());
        return (*pool)[find_node(root, pos)].val;
    }

    const T& operator[](int pos) const {
        return at(pos);
    }

    const T& front() const {
        assert(!empty());
        return at(0);
    }

    const T& back() const {
        assert(!empty());
        return at(size() - 1);
    }

    T get(int pos) const {
        return at(pos);
    }

    PersistentDynamicArray set(int pos, T val) const {
        assert(0 <= pos && pos < size());
        return make_version(set_node(root, pos, std::move(val)), rng_state);
    }

    void set_inplace(int pos, T val) {
        assert(0 <= pos && pos < size());
        int next_root = set_node_inplace(root, pos, std::move(val));
        pool->replace(root, next_root);
        pool->discard_unreferenced();
    }

    PersistentDynamicArray reverse(int l, int r) const {
        assert(0 <= l && l <= r && r <= size());
        if (l == r) return *this;
        auto [a, b] = split_node(root, l);
        auto [mid, c] = split_node(b, r - l);
        return join(a, reversed_node(mid), c);
    }

    PersistentDynamicArray reverse() const {
        return make_version(reversed_node(root), rng_state);
    }

    PersistentDynamicArray rotate(int l, int m, int r) const {
        assert(0 <= l && l <= m && m <= r && r <= size());
        if (l == m || m == r) return *this;
        auto [a, b] = split_node(root, l);
        auto [c, d] = split_node(b, m - l);
        auto [e, f] = split_node(d, r - m);
        return join(a, e, c, f);
    }

    std::pair<PersistentDynamicArray, PersistentDynamicArray> split(int pos) const {
        assert(0 <= pos && pos <= size());
        auto [l, r] = split_node(root, pos);
        PersistentDynamicArray left(l, rng_state, pool);
        PersistentDynamicArray right(r, rng_state, pool);
        pool->discard_unreferenced();
        return {std::move(left), std::move(right)};
    }

    PersistentDynamicArray split_off(int pos) const {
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

#endif  // M1UNE_PERSISTENT_DYNAMIC_ARRAY_HPP
