#ifndef M1UNE_ORDERED_MULTISET_HPP
#define M1UNE_ORDERED_MULTISET_HPP 1

#include <cassert>
#include <cstdint>
#include <functional>
#include <initializer_list>
#include <memory>
#include <type_traits>
#include <utility>
#include <vector>

namespace m1une {
namespace ds {

template <typename T, typename Compare = std::less<T>, typename Sum = void>
struct OrderedMultiset {
   private:
    static constexpr bool summed = !std::is_void_v<Sum>;
    static_assert(!summed || std::is_same_v<Compare, std::less<T>>);
    static_assert(!summed || std::is_integral_v<Sum> || std::is_same_v<Sum, __int128_t>
                  || std::is_same_v<Sum, __uint128_t>);
    static_assert(!summed || std::is_integral_v<T> || std::is_same_v<T, __int128_t>
                  || std::is_same_v<T, __uint128_t>);
    struct Empty {};
    // Unsigned intermediates allow cancellation even across the signed limit.
    using Wide = std::conditional_t<std::is_same_v<Sum, __int128_t> ||
                                    std::is_same_v<Sum, __uint128_t>,
                                    __uint128_t, unsigned long long>;
    using Cell = std::conditional_t<summed, Wide, Empty>;

    struct Node {
        T key;
        int count;
        int size;
        int distinct_size;
        Node* l;
        Node* r;
        [[no_unique_address]] Cell sum;

        Node(T value, int multiplicity)
            : key(std::move(value)),
              count(multiplicity),
              size(multiplicity),
              distinct_size(1),
              l(nullptr),
              r(nullptr) {
            if constexpr (summed) sum = Cell(key) * count;
        }
    };

    static constexpr int pool_block_size = 1 << 14;

    struct Pool {
        std::vector<std::vector<Node>> blocks;
        std::vector<Node*> free_nodes;

        template <class... Args>
        Node* emplace(Args&&... args) {
            if (!free_nodes.empty()) {
                Node* result = free_nodes.back();
                free_nodes.pop_back();
                std::destroy_at(result);
                std::construct_at(result, std::forward<Args>(args)...);
                return result;
            }
            if (blocks.empty() || int(blocks.back().size()) == pool_block_size) {
                blocks.emplace_back();
                blocks.back().reserve(pool_block_size);
            }
            blocks.back().emplace_back(std::forward<Args>(args)...);
            return &blocks.back().back();
        }

        void recycle(Node* node) {
            free_nodes.push_back(node);
        }
    };

    inline static Pool pool;

    Node* root;
    Compare comp;

    static int subtree_size(const Node* t) {
        return t == nullptr ? 0 : t->size;
    }

    static int subtree_distinct_size(const Node* t) {
        return t == nullptr ? 0 : t->distinct_size;
    }

    bool equal(const T& a, const T& b) const {
        return !comp(a, b) && !comp(b, a);
    }

    Node* new_node(T key, int multiplicity) {
        return pool.emplace(std::move(key), multiplicity);
    }

    static Cell total(const Node* t) {
        return t ? t->sum : Cell{};
    }

    static void update(Node* t) {
        if constexpr (summed) t->sum = total(t->l) + Cell(t->key) * t->count + total(t->r);
        t->size = t->count + subtree_size(t->l) + subtree_size(t->r);
        t->distinct_size = 1 + subtree_distinct_size(t->l) + subtree_distinct_size(t->r);
    }

    static Node* rotate_right(Node* t) {
        Node* s = t->l;
        t->l = s->r;
        s->r = t;
        update(t);
        update(s);
        return s;
    }

    static Node* rotate_left(Node* t) {
        Node* s = t->r;
        t->r = s->l;
        s->l = t;
        update(t);
        update(s);
        return s;
    }

    static Node* balance(Node* t) {
        if (t == nullptr) return nullptr;
        const int left_size = subtree_distinct_size(t->l);
        const int right_size = subtree_distinct_size(t->r);
        if (left_size + right_size > 1 && left_size > 3LL * right_size) {
            if (subtree_distinct_size(t->l->r) >= 2LL * subtree_distinct_size(t->l->l)) {
                t->l = rotate_left(t->l);
            }
            return rotate_right(t);
        }
        if (left_size + right_size > 1 && right_size > 3LL * left_size) {
            if (subtree_distinct_size(t->r->l) >= 2LL * subtree_distinct_size(t->r->r)) {
                t->r = rotate_right(t->r);
            }
            return rotate_left(t);
        }
        update(t);
        return t;
    }

    static Node* join_with_root(Node* l, Node* middle, Node* r) {
        const int left_size = subtree_distinct_size(l);
        const int right_size = subtree_distinct_size(r);
        if (left_size > 3LL * (right_size + 1)) {
            l->r = join_with_root(l->r, middle, r);
            return balance(l);
        }
        if (right_size > 3LL * (left_size + 1)) {
            r->l = join_with_root(l, middle, r->l);
            return balance(r);
        }
        middle->l = l;
        middle->r = r;
        return balance(middle);
    }

    static Node* detach_max(Node* t, Node*& maximum) {
        if (t->r == nullptr) {
            maximum = t;
            return t->l;
        }
        t->r = detach_max(t->r, maximum);
        return balance(t);
    }

    static Node* merge_nodes(Node* l, Node* r) {
        if (l == nullptr || r == nullptr) return l == nullptr ? r : l;
        Node* middle;
        l = detach_max(l, middle);
        return join_with_root(l, middle, r);
    }

    std::pair<Node*, Node*> split_nodes(Node* t, const T& key) {
        if (t == nullptr) return {nullptr, nullptr};
        Node* left = t->l;
        Node* right = t->r;
        t->l = nullptr;
        t->r = nullptr;
        if (comp(t->key, key)) {
            auto [l, r] = split_nodes(right, key);
            return {join_with_root(left, t, l), r};
        }
        auto [l, r] = split_nodes(left, key);
        return {l, join_with_root(r, t, right)};
    }

    Node* insert_impl(Node* t, T& key, int multiplicity, bool& new_key) {
        if (t == nullptr) {
            new_key = true;
            return new_node(std::move(key), multiplicity);
        }
        if (comp(key, t->key)) {
            t->l = insert_impl(t->l, key, multiplicity, new_key);
        } else if (comp(t->key, key)) {
            t->r = insert_impl(t->r, key, multiplicity, new_key);
        } else {
            t->count += multiplicity;
            if constexpr (summed) t->sum += Cell(key) * multiplicity;
            t->size += multiplicity;
            new_key = false;
            return t;
        }
        if (!new_key) {
            if constexpr (summed) t->sum += Cell(key) * multiplicity;
            t->size += multiplicity;
            return t;
        }
        return balance(t);
    }

    Node* erase_impl(Node* t, const T& key, bool erase_all,
                     int& erased, bool& removed_key) {
        if (t == nullptr) return nullptr;
        if (comp(key, t->key)) {
            t->l = erase_impl(t->l, key, erase_all, erased, removed_key);
        } else if (comp(t->key, key)) {
            t->r = erase_impl(t->r, key, erase_all, erased, removed_key);
        } else if (!erase_all && t->count > 1) {
            --t->count;
            if constexpr (summed) t->sum -= Cell(key);
            --t->size;
            erased = 1;
            removed_key = false;
            return t;
        } else {
            erased = t->count;
            removed_key = true;
            Node* l = t->l;
            Node* r = t->r;
            pool.recycle(t);
            return merge_nodes(l, r);
        }
        if (erased == 0) return t;
        if (!removed_key) {
            if constexpr (summed) t->sum -= Cell(key);
            t->size -= erased;
            return t;
        }
        return balance(t);
    }

    static const T* kth_impl(const Node* t, int k) {
        while (t != nullptr) {
            const int left_size = subtree_size(t->l);
            if (k < left_size) {
                t = t->l;
            } else if (k < left_size + t->count) {
                return &t->key;
            } else {
                k -= left_size + t->count;
                t = t->r;
            }
        }
        return nullptr;
    }

    int count_impl(const Node* t, const T& key) const {
        while (t != nullptr) {
            if (comp(key, t->key)) {
                t = t->l;
            } else if (comp(t->key, key)) {
                t = t->r;
            } else {
                return t->count;
            }
        }
        return 0;
    }

    int order_of_key_impl(const Node* t, const T& key, bool upper) const {
        int result = 0;
        while (t != nullptr) {
            const bool take = upper ? !comp(key, t->key) : comp(t->key, key);
            if (take) {
                result += subtree_size(t->l) + t->count;
                t = t->r;
            } else {
                t = t->l;
            }
        }
        return result;
    }

    const T* lower_bound_impl(const Node* t, const T& key, bool strict) const {
        const T* result = nullptr;
        while (t != nullptr) {
            const bool candidate = strict ? comp(key, t->key) : !comp(t->key, key);
            if (candidate) {
                result = &t->key;
                t = t->l;
            } else {
                t = t->r;
            }
        }
        return result;
    }

    const T* max_less_impl(const Node* t, const T& key, bool strict) const {
        const T* result = nullptr;
        while (t != nullptr) {
            const bool candidate = strict ? comp(t->key, key) : !comp(key, t->key);
            if (candidate) {
                result = &t->key;
                t = t->r;
            } else {
                t = t->l;
            }
        }
        return result;
    }

    static void dump_impl(const Node* t, std::vector<T>& result) {
        if (t == nullptr) return;
        dump_impl(t->l, result);
        for (int i = 0; i < t->count; ++i) result.push_back(t->key);
        dump_impl(t->r, result);
    }

    static void recycle_impl(Node* t) {
        if (t == nullptr) return;
        recycle_impl(t->l);
        recycle_impl(t->r);
        pool.recycle(t);
    }

    Node* clone_impl(const Node* t) {
        if (t == nullptr) return nullptr;
        Node* result = new_node(t->key, t->count);
        result->l = clone_impl(t->l);
        result->r = clone_impl(t->r);
        update(result);
        return result;
    }

    OrderedMultiset(Node* node, Compare compare) : root(node), comp(std::move(compare)) {}

    Cell prefix_sum(int k) const requires (summed) {
        assert(0 <= k && k <= size());
        Cell result{};
        for (const Node* t = root; k > 0;) {
            int left = subtree_size(t->l);
            if (k <= left) {
                t = t->l;
            } else {
                result += total(t->l);
                k -= left;
                if (k <= t->count) return result + Cell(t->key) * k;
                result += Cell(t->key) * t->count;
                k -= t->count;
                t = t->r;
            }
        }
        return result;
    }

   public:
    explicit OrderedMultiset(Compare compare) : root(nullptr), comp(std::move(compare)) {}
    OrderedMultiset() : OrderedMultiset(Compare()) {}

    OrderedMultiset(std::initializer_list<T> init, Compare compare = Compare())
        : OrderedMultiset(std::move(compare)) {
        for (const T& x : init) insert(x);
    }

    template <typename Iterator>
    OrderedMultiset(Iterator first, Iterator last, Compare compare = Compare())
        : OrderedMultiset(std::move(compare)) {
        while (first != last) insert(*first++);
    }

    OrderedMultiset(const OrderedMultiset& other) : root(nullptr), comp(other.comp) {
        root = clone_impl(other.root);
    }

    OrderedMultiset(OrderedMultiset&& other) noexcept
        : root(std::exchange(other.root, nullptr)), comp(std::move(other.comp)) {}

    ~OrderedMultiset() {
        recycle_impl(root);
    }

    OrderedMultiset& operator=(OrderedMultiset other) {
        swap(other);
        return *this;
    }

    void swap(OrderedMultiset& other) noexcept {
        using std::swap;
        swap(root, other.root);
        swap(comp, other.comp);
    }

    int size() const { return subtree_size(root); }
    int unique_size() const { return subtree_distinct_size(root); }
    bool empty() const { return root == nullptr; }

    void clear() {
        recycle_impl(root);
        root = nullptr;
    }

    void insert(T key, int multiplicity = 1) {
        assert(multiplicity > 0);
        bool new_key = false;
        root = insert_impl(root, key, multiplicity, new_key);
    }

    bool erase_one(const T& key) {
        int erased = 0;
        bool removed_key = false;
        root = erase_impl(root, key, false, erased, removed_key);
        return erased != 0;
    }

    bool erase(const T& key) { return erase_one(key); }

    int erase_all(const T& key) {
        int erased = 0;
        bool removed_key = false;
        root = erase_impl(root, key, true, erased, removed_key);
        return erased;
    }

    bool contains(const T& key) const { return count(key) > 0; }
    int count(const T& key) const { return count_impl(root, key); }

    const T* find_by_order(int k) const {
        assert(0 <= k && k < size());
        return kth_impl(root, k);
    }

    T kth(int k) const { return *find_by_order(k); }
    T median() const {
        assert(!empty());
        return kth((size() - 1) / 2);
    }

    Sum sum() const requires (summed) { return Sum(total(root)); }
    Sum sum_k_smallest(int k) const requires (summed) { return Sum(prefix_sum(k)); }
    Sum sum_k_largest(int k) const requires (summed) {
        assert(0 <= k && k <= size());
        return Sum(total(root) - prefix_sum(size() - k));
    }

    Sum sum_abs_diff(const T& x) const requires (summed) {
        int k = count_less(x);
        Cell left = prefix_sum(k);
        return Sum((Cell(x) * k - left) + (total(root) - left - Cell(x) * (size() - k)));
    }

    Sum min_abs_diff_sum() const requires (summed) {
        if (empty()) return Sum{};
        int k = size() / 2;
        return Sum(total(root) - prefix_sum(size() - k) - prefix_sum(k));
    }

    int order_of_key(const T& key) const { return order_of_key_impl(root, key, false); }
    int count_less(const T& key) const { return order_of_key(key); }
    int count_less_equal(const T& key) const { return order_of_key_impl(root, key, true); }
    int count_greater(const T& key) const { return size() - count_less_equal(key); }
    int count_greater_equal(const T& key) const { return size() - count_less(key); }
    const T* lower_bound(const T& key) const { return lower_bound_impl(root, key, false); }
    const T* upper_bound(const T& key) const { return lower_bound_impl(root, key, true); }
    const T* min_ge(const T& key) const { return lower_bound(key); }
    const T* min_gt(const T& key) const { return upper_bound(key); }
    const T* max_le(const T& key) const { return max_less_impl(root, key, false); }
    const T* max_lt(const T& key) const { return max_less_impl(root, key, true); }
    const T* min() const { return empty() ? nullptr : kth_impl(root, 0); }
    const T* max() const { return empty() ? nullptr : kth_impl(root, size() - 1); }

    std::pair<OrderedMultiset, OrderedMultiset> split(const T& key) && {
        auto [l, r] = split_nodes(root, key);
        root = nullptr;
        return {OrderedMultiset(l, comp), OrderedMultiset(r, std::move(comp))};
    }

    OrderedMultiset merge(OrderedMultiset other) && {
        assert(empty() || other.empty() || comp(*max(), *other.min()));
        root = merge_nodes(root, other.root);
        other.root = nullptr;
        return std::move(*this);
    }

    std::vector<T> to_vector() const {
        std::vector<T> result;
        result.reserve(size());
        dump_impl(root, result);
        return result;
    }
};

template <class T, class Sum = long long>
using OrderedMultisetSum = OrderedMultiset<T, std::less<T>, Sum>;

}  // namespace ds
}  // namespace m1une

#endif  // M1UNE_ORDERED_MULTISET_HPP
