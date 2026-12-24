#ifndef M1UNE_DS_SEGTREE_ROLLBACK_LAZY_SEGTREE_HPP
#define M1UNE_DS_SEGTREE_ROLLBACK_LAZY_SEGTREE_HPP 1

#include <bit>
#include <cassert>
#include <concepts>
#include <utility>
#include <vector>

#include "../../acted_monoid/concept.hpp"
#include "../../math/bit_ceil.hpp"
#include "../detail/rollback_journal.hpp"

namespace m1une {
namespace ds {

template <m1une::acted_monoid::IsActedMonoid ActedMonoid>
struct RollbackLazySegtree {
    using T = typename ActedMonoid::value_type;
    using F = typename ActedMonoid::operator_type;

   private:
    struct Node {
        T value = ActedMonoid::id();
        F lazy = ActedMonoid::op_id();
        bool has_lazy = false;
    };

    int _n = 0;
    int _size = 1;
    int _log = 0;
    detail::RollbackJournal<Node> _journal;

    static T mapping_at(const F& f, const T& value, long long ordinal) {
        if constexpr (requires(F g, T x, long long i) { ActedMonoid::mapping(g, x, i); }) {
            return ActedMonoid::mapping(f, value, ordinal);
        } else {
            return ActedMonoid::mapping(f, value);
        }
    }

    static F shift_operator(const F& f, long long ordinal) {
        if constexpr (requires(F g, long long i) { ActedMonoid::op_shift(g, i); }) {
            return ActedMonoid::op_shift(f, ordinal);
        } else {
            return f;
        }
    }

    template <class U>
    static T make_value(const U& value, int index) {
        if constexpr (requires(U x) { ActedMonoid::make(x); }) {
            return ActedMonoid::make(value);
        } else if constexpr (requires(U x, int i) { ActedMonoid::make(x, i); }) {
            return ActedMonoid::make(value, index);
        } else {
            return static_cast<T>(value);
        }
    }

    int node_length(int node) const {
        int level = std::bit_width(static_cast<unsigned int>(node)) - 1;
        return _size >> level;
    }

    int node_left(int node) const {
        int level = std::bit_width(static_cast<unsigned int>(node)) - 1;
        int length = _size >> level;
        return (node - (1 << level)) * length;
    }

    void update(int node) {
        _journal.touch(node);
        _journal[node].value = ActedMonoid::op(
            _journal[node << 1].value,
            _journal[node << 1 | 1].value
        );
    }

    void all_apply(int node, const F& f) {
        _journal.touch(node);
        _journal[node].value = mapping_at(f, _journal[node].value, 0);
        if (node < _size) {
            _journal[node].lazy = _journal[node].has_lazy
                ? ActedMonoid::op_comp(f, _journal[node].lazy) : f;
            _journal[node].has_lazy = true;
        }
    }

    void push(int node) {
        if (!_journal[node].has_lazy) return;
        F lazy = _journal[node].lazy;
        all_apply(node << 1, lazy);
        all_apply(node << 1 | 1, shift_operator(lazy, node_length(node) / 2));
        _journal.touch(node);
        _journal[node].has_lazy = false;
    }

    // Ancestor tags are newer than the tags stored below them. Carry their
    // composition down instead of pushing (and journaling) nodes for a query.
    T prod_node(int node, int start, int length, int left, int right,
                const F& inherited, bool has_inherited) const {
        const Node& current = _journal[node];
        if (left <= start && start + length <= right) {
            return has_inherited ? mapping_at(inherited, current.value, 0) : current.value;
        }
        F lazy = inherited;
        bool has_lazy = has_inherited || current.has_lazy;
        if (current.has_lazy) {
            lazy = has_inherited ? ActedMonoid::op_comp(inherited, current.lazy) : current.lazy;
        }
        int half = length / 2;
        int middle = start + half;
        if (right <= middle) {
            return prod_node(node << 1, start, half, left, right, lazy, has_lazy);
        }
        F right_lazy = shift_operator(lazy, half);
        if (middle <= left) {
            return prod_node(node << 1 | 1, middle, half, left, right, right_lazy, has_lazy);
        }
        return ActedMonoid::op(
            prod_node(node << 1, start, half, left, right, lazy, has_lazy),
            prod_node(node << 1 | 1, middle, half, left, right, right_lazy, has_lazy)
        );
    }

    template <class U>
    void build(const std::vector<U>& values) {
        _n = int(values.size());
        _size = int(m1une::math::bit_ceil(static_cast<unsigned int>(_n)));
        _log = std::countr_zero(unsigned(_size));
        _journal.nodes.assign(2 * _size, Node());
        _journal.saved_epoch.assign(_journal.nodes.size(), 0);
        for (int index = 0; index < _n; ++index) {
            _journal[_size + index].value = make_value(values[index], index);
        }
        for (int node = _size - 1; node > 0; --node) {
            _journal[node].value = ActedMonoid::op(
                _journal[node << 1].value,
                _journal[node << 1 | 1].value
            );
        }
    }

   public:
    RollbackLazySegtree() { build(std::vector<T>()); }
    explicit RollbackLazySegtree(int n) {
        assert(0 <= n);
        build(std::vector<T>(n, ActedMonoid::id()));
    }
    explicit RollbackLazySegtree(const std::vector<T>& values) { build(values); }
    explicit RollbackLazySegtree(std::vector<T>&& values) { build(values); }

    template <class U>
        requires(!std::same_as<U, T>)
    explicit RollbackLazySegtree(const std::vector<U>& values) { build(values); }

    int size() const { return _n; }
    bool empty() const { return _n == 0; }
    std::size_t node_count() const { return _journal.nodes.size(); }

    void set(int pos, T value) {
        assert(0 <= pos && pos < _n);
        int node = pos + _size;
        for (int level = _log; level >= 1; --level) push(node >> level);
        _journal.touch(node);
        _journal[node].value = std::move(value);
        for (int level = 1; level <= _log; ++level) update(node >> level);
    }

    void set_inplace(int pos, T value) { set(pos, std::move(value)); }

    T get(int pos) const {
        assert(0 <= pos && pos < _n);
        return prod(pos, pos + 1);
    }

    T operator[](int pos) const { return get(pos); }

    T prod(int left, int right) const {
        assert(0 <= left && left <= right && right <= _n);
        if (left == right) return ActedMonoid::id();
        return prod_node(1, 0, _size, left, right, ActedMonoid::op_id(), false);
    }

    T all_prod() const { return _journal[1].value; }

    std::vector<T> to_vector() const { return to_vector(0, _n); }

    std::vector<T> to_vector(int left, int right) const {
        assert(0 <= left && left <= right && right <= _n);
        if (left == right) return {};
        std::vector<T> result;
        result.reserve(right - left);
        // Carry pending actions to the leaves without touching the journal.
        auto collect = [&](auto&& self, int node, int start, int length,
                           const F& inherited, bool active) -> void {
            const Node& current = _journal[node];
            if (length == 1) {
                result.push_back(active ? mapping_at(inherited, current.value, 0) : current.value);
                return;
            }
            F lazy = inherited;
            if (current.has_lazy) {
                lazy = active ? ActedMonoid::op_comp(inherited, current.lazy) : current.lazy;
                active = true;
            }
            int half = length / 2, middle = start + half;
            if (left < middle) self(self, node << 1, start, half, lazy, active);
            if (middle < right) {
                self(self, node << 1 | 1, middle, half,
                     active ? shift_operator(lazy, half) : lazy, active);
            }
        };
        collect(collect, 1, 0, _size, ActedMonoid::op_id(), false);
        return result;
    }

    void apply(int pos, const F& f) {
        assert(0 <= pos && pos < _n);
        int node = pos + _size;
        for (int level = _log; level >= 1; --level) push(node >> level);
        _journal.touch(node);
        _journal[node].value = mapping_at(f, _journal[node].value, 0);
        for (int level = 1; level <= _log; ++level) update(node >> level);
    }

    void apply(int left, int right, const F& f) {
        assert(0 <= left && left <= right && right <= _n);
        if (left == right) return;
        int base_left = left;
        left += _size;
        right += _size;
        for (int level = _log; level >= 1; --level) {
            if (((left >> level) << level) != left) push(left >> level);
            if (((right >> level) << level) != right) push((right - 1) >> level);
        }
        int saved_left = left;
        int saved_right = right;
        while (left < right) {
            if (left & 1) {
                all_apply(left, shift_operator(f, node_left(left) - base_left));
                ++left;
            }
            if (right & 1) {
                --right;
                all_apply(right, shift_operator(f, node_left(right) - base_left));
            }
            left >>= 1;
            right >>= 1;
        }
        left = saved_left;
        right = saved_right;
        for (int level = 1; level <= _log; ++level) {
            int left_node = left >> level;
            int right_node = (right - 1) >> level;
            bool update_left = (left_node << level) != left;
            if (update_left) update(left_node);
            if (((right >> level) << level) != right &&
                (!update_left || right_node != left_node)) update(right_node);
        }
    }

    void apply_inplace(int pos, const F& f) { apply(pos, f); }
    void apply_inplace(int left, int right, const F& f) { apply(left, right, f); }

    template <class Predicate>
    int max_right(int left, Predicate predicate) {
        assert(0 <= left && left <= _n);
        assert(predicate(ActedMonoid::id()));
        if (left == _n) return _n;
        int node = left + _size;
        for (int level = _log; level >= 1; --level) push(node >> level);
        T product = ActedMonoid::id();
        do {
            node >>= std::countr_zero(unsigned(node));
            T next = ActedMonoid::op(product, _journal[node].value);
            if (!predicate(next)) {
                while (node < _size) {
                    push(node);
                    node <<= 1;
                    next = ActedMonoid::op(product, _journal[node].value);
                    if (predicate(next)) {
                        product = std::move(next);
                        ++node;
                    }
                }
                return node - _size;
            }
            product = std::move(next);
            ++node;
        } while ((node & -node) != node);
        return _n;
    }

    template <class Predicate>
    int min_left(int right, Predicate predicate) {
        assert(0 <= right && right <= _n);
        assert(predicate(ActedMonoid::id()));
        if (right == 0) return 0;
        int node = right + _size;
        for (int level = _log; level >= 1; --level) push((node - 1) >> level);
        T product = ActedMonoid::id();
        do {
            --node;
            // An all-ones index climbs to the root, never past it.
            node >>= std::countr_one(unsigned(node));
            if (node == 0) node = 1;
            T next = ActedMonoid::op(_journal[node].value, product);
            if (!predicate(next)) {
                while (node < _size) {
                    push(node);
                    node = node << 1 | 1;
                    next = ActedMonoid::op(_journal[node].value, product);
                    if (predicate(next)) {
                        product = std::move(next);
                        --node;
                    }
                }
                return node + 1 - _size;
            }
            product = std::move(next);
        } while ((node & -node) != node);
        return 0;
    }

    int snapshot() { return _journal.snapshot(); }
    int snapshot_count() const { return _journal.snapshot_count(); }
    void reserve_snapshots(int count) { _journal.reserve_snapshots(count); }
    void rollback(int state) { _journal.rollback(state); }
    void clear_history() { _journal.clear_history(); }
    void release() { _n = 0; _size = 1; _log = 0; _journal.clear(); }
};

}  // namespace ds
}  // namespace m1une

#endif  // M1UNE_DS_SEGTREE_ROLLBACK_LAZY_SEGTREE_HPP
