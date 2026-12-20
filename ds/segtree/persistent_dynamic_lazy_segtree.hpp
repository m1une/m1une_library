#ifndef M1UNE_PERSISTENT_DYNAMIC_LAZY_SEGTREE_HPP
#define M1UNE_PERSISTENT_DYNAMIC_LAZY_SEGTREE_HPP 1

#include <cassert>
#include <concepts>
#include <cstddef>
#include <limits>
#include <memory>
#include <numeric>
#include <type_traits>
#include <utility>
#include <vector>

#include "../../acted_monoid/concept.hpp"
#include "dynamic_segtree_common.hpp"
#include "persistent_node_pool.hpp"

namespace m1une {
namespace ds {

// A persistent sparse lazy segment tree over an integral half-open interval.
template <m1une::acted_monoid::IsActedMonoid ActedMonoid, std::integral Index = long long>
    requires(!std::same_as<std::remove_cv_t<Index>, bool>)
struct PersistentDynamicLazySegtree {
    using T = typename ActedMonoid::value_type;
    using F = typename ActedMonoid::operator_type;
    using index_type = Index;
    using size_type = detail::dynamic_size_type<Index>;

   private:
    struct Node {
        T val;
        F lazy;
        int left;
        int right;
        int references;
        bool has_lazy;

        Node()
            : val(ActedMonoid::id()), lazy(ActedMonoid::op_id()), left(0), right(0), references(0), has_lazy(false) {}
        explicit Node(T value)
            : val(std::move(value)), lazy(ActedMonoid::op_id()), left(0), right(0), references(0), has_lazy(false) {}
    };

    struct Config {
        detail::UniformMonoidDomain<ActedMonoid, Index> domain;

        Config(Index left, Index right, T initial_value) : domain(left, right, std::move(initial_value)) {}
    };

    std::shared_ptr<const Config> _config;
    using Pool = detail::PersistentNodePool<Node, detail::DynamicNodeStorage<Node>>;
    std::shared_ptr<Pool> _pool;
    int _root;

    PersistentDynamicLazySegtree(std::shared_ptr<const Config> config, std::shared_ptr<Pool> pool, int root)
        : _config(std::move(config)), _pool(std::move(pool)), _root(root) {
        _pool->retain(_root);
    }

    int new_node(Index left, Index right, int depth) const {
        return _pool->emplace(_config->domain.default_product(depth, left, right));
    }

    int clone_or_new(int t, Index left, Index right, int depth, bool copy_on_write = false) const {
        if (!t) return new_node(left, right, depth);
        return copy_on_write ? _pool->clone_if_shared(t) : _pool->clone(t);
    }

    const T& value(int t, Index left, Index right, int depth) const {
        if (t) return (*_pool)[t].val;
        return _config->domain.default_product(depth, left, right);
    }

    void all_apply_to_node(int t, Index left, Index right, const F& f) const {
        Node& node = (*_pool)[t];
        node.val = detail::dynamic_mapping<ActedMonoid>(f, node.val);
        if (std::midpoint(left, right) != left) {
            node.lazy = ActedMonoid::op_comp(f, node.lazy);
            node.has_lazy = true;
        }
    }

    int all_apply_clone(int t, Index left, Index right, int depth, const F& f,
                        bool copy_on_write = false) const {
        int result = clone_or_new(t, left, right, depth, copy_on_write);
        all_apply_to_node(result, left, right, f);
        return result;
    }

    void push(int t, Index left, Index right, int depth, bool copy_on_write = false) const {
        if (!(*_pool)[t].has_lazy) return;
        Index middle = std::midpoint(left, right);
        if (middle == left) return;

        F lazy = (*_pool)[t].lazy;
        int left_child = all_apply_clone((*_pool)[t].left, left, middle, depth + 1, lazy, copy_on_write);
        int right_child =
            all_apply_clone((*_pool)[t].right, middle, right, depth + 1,
                            detail::dynamic_shift<ActedMonoid>(lazy, detail::dynamic_distance(left, middle)),
                            copy_on_write);

        Node& node = (*_pool)[t];
        _pool->replace(node.left, left_child);
        _pool->replace(node.right, right_child);
        node.lazy = ActedMonoid::op_id();
        node.has_lazy = false;
    }

    void update(int t, Index left, Index right, int depth) const {
        Index middle = std::midpoint(left, right);
        Node& node = (*_pool)[t];
        node.val =
            ActedMonoid::op(value(node.left, left, middle, depth + 1), value(node.right, middle, right, depth + 1));
    }

    int set_node(int t, Index left, Index right, int depth, Index p, T x,
                 bool copy_on_write = false) const {
        t = clone_or_new(t, left, right, depth, copy_on_write);
        Index middle = std::midpoint(left, right);
        if (middle == left) {
            Node& node = (*_pool)[t];
            node.val = std::move(x);
            node.lazy = ActedMonoid::op_id();
            node.has_lazy = false;
            return t;
        }

        push(t, left, right, depth, copy_on_write);
        if (p < middle) {
            int child = set_node((*_pool)[t].left, left, middle, depth + 1, p, std::move(x), copy_on_write);
            _pool->replace((*_pool)[t].left, child);
        } else {
            int child = set_node((*_pool)[t].right, middle, right, depth + 1, p, std::move(x), copy_on_write);
            _pool->replace((*_pool)[t].right, child);
        }
        update(t, left, right, depth);
        return t;
    }

    int apply_node(int t, Index left, Index right, int depth, Index query_left, Index query_right, const F& f,
                   bool copy_on_write = false) const {
        if (query_right <= left || right <= query_left) return t;
        if (query_left <= left && right <= query_right) {
            return all_apply_clone(t, left, right, depth,
                                   detail::dynamic_shift<ActedMonoid>(f, detail::dynamic_distance(query_left, left)),
                                   copy_on_write);
        }

        t = clone_or_new(t, left, right, depth, copy_on_write);
        push(t, left, right, depth, copy_on_write);
        Index middle = std::midpoint(left, right);
        int left_child = apply_node((*_pool)[t].left, left, middle, depth + 1, query_left, query_right, f,
                                    copy_on_write);
        int right_child = apply_node((*_pool)[t].right, middle, right, depth + 1, query_left, query_right, f,
                                     copy_on_write);
        _pool->replace((*_pool)[t].left, left_child);
        _pool->replace((*_pool)[t].right, right_child);
        update(t, left, right, depth);
        return t;
    }

    F compose_for_child(const F& inherited, int t, size_type offset) const {
        F shifted = detail::dynamic_shift<ActedMonoid>(inherited, offset);
        if (!t || !(*_pool)[t].has_lazy) return shifted;
        return ActedMonoid::op_comp(shifted, detail::dynamic_shift<ActedMonoid>((*_pool)[t].lazy, offset));
    }

    T prod_node(int t, Index left, Index right, int depth, Index query_left, Index query_right,
                const F& inherited) const {
        if (query_right <= left || right <= query_left) return ActedMonoid::id();
        if (query_left <= left && right <= query_right) {
            return detail::dynamic_mapping<ActedMonoid>(inherited, value(t, left, right, depth));
        }
        Index middle = std::midpoint(left, right);
        return ActedMonoid::op(prod_node(t ? (*_pool)[t].left : 0, left, middle, depth + 1, query_left, query_right,
                                         compose_for_child(inherited, t, 0)),
                               prod_node(t ? (*_pool)[t].right : 0, middle, right, depth + 1, query_left, query_right,
                                         compose_for_child(inherited, t, detail::dynamic_distance(left, middle))));
    }

    template <class G>
    Index max_right_node(int t, Index left, Index right, int depth, Index query_left, T& product, const F& inherited,
                         G& predicate) const {
        if (right <= query_left) return right;
        if (query_left <= left) {
            T next =
                ActedMonoid::op(product, detail::dynamic_mapping<ActedMonoid>(inherited, value(t, left, right, depth)));
            if (predicate(next)) {
                product = std::move(next);
                return right;
            }
            Index middle = std::midpoint(left, right);
            if (middle == left) return left;
        }
        Index middle = std::midpoint(left, right);
        Index result = max_right_node(t ? (*_pool)[t].left : 0, left, middle, depth + 1, query_left, product,
                                      compose_for_child(inherited, t, 0), predicate);
        if (result < middle) return result;
        return max_right_node(t ? (*_pool)[t].right : 0, middle, right, depth + 1, query_left, product,
                              compose_for_child(inherited, t, detail::dynamic_distance(left, middle)), predicate);
    }

    template <class G>
    Index min_left_node(int t, Index left, Index right, int depth, Index query_right, T& product, const F& inherited,
                        G& predicate) const {
        if (query_right <= left) return left;
        if (right <= query_right) {
            T next =
                ActedMonoid::op(detail::dynamic_mapping<ActedMonoid>(inherited, value(t, left, right, depth)), product);
            if (predicate(next)) {
                product = std::move(next);
                return left;
            }
            Index middle = std::midpoint(left, right);
            if (middle == left) return right;
        }
        Index middle = std::midpoint(left, right);
        Index result =
            min_left_node(t ? (*_pool)[t].right : 0, middle, right, depth + 1, query_right, product,
                          compose_for_child(inherited, t, detail::dynamic_distance(left, middle)), predicate);
        if (middle < result) return result;
        return min_left_node(t ? (*_pool)[t].left : 0, left, middle, depth + 1, query_right, product,
                             compose_for_child(inherited, t, 0), predicate);
    }

   public:
    PersistentDynamicLazySegtree() : PersistentDynamicLazySegtree(Index(0), Index(0), ActedMonoid::id()) {}

    explicit PersistentDynamicLazySegtree(Index n) : PersistentDynamicLazySegtree(Index(0), n, ActedMonoid::id()) {
        if constexpr (std::signed_integral<Index>) assert(Index(0) <= n);
    }

    PersistentDynamicLazySegtree(Index left, Index right)
        : PersistentDynamicLazySegtree(left, right, ActedMonoid::id()) {}

    PersistentDynamicLazySegtree(Index left, Index right, T initial_value)
        : _config(std::make_shared<Config>(left, right, std::move(initial_value))),
          _pool(std::make_shared<Pool>()),
          _root(0) {}

    PersistentDynamicLazySegtree(const PersistentDynamicLazySegtree& other)
        : _config(other._config), _pool(other._pool), _root(other._root) {
        if (_pool) _pool->retain(_root);
    }
    PersistentDynamicLazySegtree(PersistentDynamicLazySegtree&& other) noexcept
        : _config(std::move(other._config)), _pool(std::move(other._pool)), _root(other._root) {
        other._root = 0;
    }
    PersistentDynamicLazySegtree& operator=(const PersistentDynamicLazySegtree& other) {
        if (this == &other) return *this;
        if (other._pool) other._pool->retain(other._root);
        if (_pool) _pool->release(_root);
        _config = other._config;
        _pool = other._pool;
        _root = other._root;
        return *this;
    }
    PersistentDynamicLazySegtree& operator=(PersistentDynamicLazySegtree&& other) noexcept {
        if (this == &other) return *this;
        if (_pool) _pool->release(_root);
        _config = std::move(other._config);
        _pool = std::move(other._pool);
        _root = other._root;
        other._root = 0;
        return *this;
    }
    ~PersistentDynamicLazySegtree() {
        if (_pool) _pool->release(_root);
    }

    size_type size() const { return _config->domain.size(); }

    bool empty() const { return _config->domain.empty(); }

    Index left_bound() const { return _config->domain.left_bound(); }

    Index right_bound() const { return _config->domain.right_bound(); }

    const T& initial_value() const { return _config->domain.initial_value(); }

    void reserve(std::size_t node_capacity) const {
        assert(node_capacity < std::numeric_limits<std::size_t>::max());
        _pool->reserve(node_capacity);
    }

    std::size_t node_count() const { return _pool->size(); }

    void release() {
        if (_pool) _pool->release(_root);
        _pool = std::make_shared<Pool>();
        _root = 0;
    }

    PersistentDynamicLazySegtree set(Index p, T x) const {
        assert(left_bound() <= p && p < right_bound());
        return PersistentDynamicLazySegtree(_config, _pool,
                                            set_node(_root, left_bound(), right_bound(), 0, p, std::move(x)));
    }

    void set_inplace(Index p, T x) {
        assert(left_bound() <= p && p < right_bound());
        int root = set_node(_root, left_bound(), right_bound(), 0, p, std::move(x), true);
        _pool->replace(_root, root);
    }

    T get(Index p) const {
        assert(left_bound() <= p && p < right_bound());
        return prod(p, p + 1);
    }

    T operator[](Index p) const { return get(p); }

    T prod(Index left, Index right) const {
        assert(left_bound() <= left && left <= right && right <= right_bound());
        if (left == right) return ActedMonoid::id();
        return prod_node(_root, left_bound(), right_bound(), 0, left, right, ActedMonoid::op_id());
    }

    T all_prod() const { return value(_root, left_bound(), right_bound(), 0); }

    PersistentDynamicLazySegtree apply(Index p, const F& f) const {
        assert(left_bound() <= p && p < right_bound());
        return apply(p, p + 1, f);
    }

    PersistentDynamicLazySegtree apply(Index left, Index right, const F& f) const {
        assert(left_bound() <= left && left <= right && right <= right_bound());
        if (left == right) return *this;
        return PersistentDynamicLazySegtree(_config, _pool,
                                            apply_node(_root, left_bound(), right_bound(), 0, left, right, f));
    }

    void apply_inplace(Index p, const F& f) {
        assert(left_bound() <= p && p < right_bound());
        apply_inplace(p, p + 1, f);
    }

    void apply_inplace(Index left, Index right, const F& f) {
        assert(left_bound() <= left && left <= right && right <= right_bound());
        if (left == right) return;
        int root = apply_node(_root, left_bound(), right_bound(), 0, left, right, f, true);
        _pool->replace(_root, root);
    }

    template <class G>
    Index max_right(Index left, G predicate) const {
        assert(left_bound() <= left && left <= right_bound());
        assert(predicate(ActedMonoid::id()));
        if (left == right_bound()) return right_bound();
        T product = ActedMonoid::id();
        return max_right_node(_root, left_bound(), right_bound(), 0, left, product, ActedMonoid::op_id(), predicate);
    }

    template <class G>
    Index min_left(Index right, G predicate) const {
        assert(left_bound() <= right && right <= right_bound());
        assert(predicate(ActedMonoid::id()));
        if (right == left_bound()) return left_bound();
        T product = ActedMonoid::id();
        return min_left_node(_root, left_bound(), right_bound(), 0, right, product, ActedMonoid::op_id(), predicate);
    }
};

}  // namespace ds
}  // namespace m1une

#endif  // M1UNE_PERSISTENT_DYNAMIC_LAZY_SEGTREE_HPP
