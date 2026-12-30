#ifndef M1UNE_DS_PERSISTENT_BINARY_TRIE_HPP
#define M1UNE_DS_PERSISTENT_BINARY_TRIE_HPP 1

#include <cassert>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <type_traits>
#include <vector>

#include "../segtree/dynamic_segtree_common.hpp"

namespace m1une::ds {

// Version 0 is empty. Every update branches from the supplied version.
// Selection between two versions requires a nonnegative multiset difference.
template <class UInt = std::uint32_t, int BitWidth = std::numeric_limits<UInt>::digits>
class PersistentBinaryTrie {
    static_assert(std::is_integral_v<UInt> && std::is_unsigned_v<UInt> &&
                  !std::is_same_v<UInt, bool>);
    static_assert(0 < BitWidth && BitWidth <= std::numeric_limits<UInt>::digits);

   public:
    using node_id = int;
    static constexpr node_id null_node = 0;

    struct Node {
        node_id child[2] = {};
        int count = 0;
    };

   private:
    struct Version {
        node_id root = null_node;
        UInt mask = 0;
    };
    detail::DynamicNodeStorage<Node> _nodes;
    std::vector<Version> _versions;

    static constexpr int bit(UInt x, int i) { return int((x >> i) & UInt(1)); }

    static constexpr bool fits(UInt x) {
        return x <= (std::numeric_limits<UInt>::max() >>
                     (std::numeric_limits<UInt>::digits - BitWidth));
    }

    Version version(int id) const {
        assert(0 <= id && id < version_count());
        return _versions[id];
    }

    int save(Version v) {
        assert(version_count() < std::numeric_limits<int>::max());
        _versions.push_back(v);
        return version_count() - 1;
    }

    // Copy bottom up so erased subtrees can collapse to the zero sentinel.
    int change(int id, UInt value, int delta, bool erase_all) {
        assert(fits(value));
        Version v = version(id);
        value ^= v.mask;
        node_id path[BitWidth + 1];
        path[BitWidth] = v.root;
        for (int i = BitWidth - 1; i >= 0; --i) {
            path[i] = _nodes[path[i + 1]].child[bit(value, i)];
        }
        if (erase_all) delta = -_nodes[path[0]].count;
        if (!delta || (delta < 0 && !path[0])) return save(v);
        assert(delta <= std::numeric_limits<int>::max() - _nodes[v.root].count);
        node_id child = null_node;
        for (int i = 0; i <= BitWidth; ++i) {
            Node copy = _nodes[path[i]];
            copy.count += delta;
            if (i) copy.child[bit(value, i - 1)] = child;
            if (copy.count == 0) continue;
            assert(_nodes.size() < std::size_t(std::numeric_limits<int>::max()));
            child = int(_nodes.size());
            _nodes.emplace_back(copy);
        }
        v.root = child;
        return save(v);
    }

   public:
    PersistentBinaryTrie() : _versions(1) { _nodes.emplace_back(); }

    // Version i contains the first i values.
    explicit PersistentBinaryTrie(const std::vector<UInt>& values) : PersistentBinaryTrie() {
        assert(values.size() < std::size_t(std::numeric_limits<int>::max()));
        _versions.reserve(values.size() + 1);
        for (UInt x : values) insert(version_count() - 1, x);
    }

    int version_count() const { return int(_versions.size()); }
    node_id root(int id) const { return version(id).root; }
    UInt xor_mask(int id) const { return version(id).mask; }
    int size(int id) const { return _nodes[root(id)].count; }
    bool empty(int id) const { return root(id) == null_node; }
    std::size_t node_count() const { return _nodes.size(); }

    const Node& node(node_id i) const {
        assert(i >= 0 && std::size_t(i) < node_count());
        return _nodes[i];
    }

    int insert(int id, UInt value, int multiplicity = 1) {
        assert(multiplicity > 0);
        return change(id, value, multiplicity, false);
    }

    int erase_one(int id, UInt value) { return change(id, value, -1, false); }
    int erase(int id, UInt value) { return erase_one(id, value); }
    int erase_all(int id, UInt value) { return change(id, value, 0, true); }

    int xor_all(int id, UInt value) {
        assert(fits(value));
        Version v = version(id);
        v.mask ^= value;
        return save(v);
    }

    node_id find(int id, UInt value) const {
        assert(fits(value));
        Version v = version(id);
        value ^= v.mask;
        int u = v.root;
        for (int i = BitWidth - 1; i >= 0 && u; --i) u = _nodes[u].child[bit(value, i)];
        return u;
    }

    int count(int id, UInt value) const { return _nodes[find(id, value)].count; }
    bool contains(int id, UInt value) const { return count(id, value) != 0; }

    UInt kth_xor(int before, int after, int k, UInt value) const {
        assert(fits(value));
        Version a = version(before), b = version(after);
        assert(0 <= k && k < _nodes[b.root].count - _nodes[a.root].count);
        a.mask ^= value;
        b.mask ^= value;
        UInt answer = 0;
        for (int i = BitWidth - 1; i >= 0; --i) {
            // The physical direction for a logical zero can differ by version.
            int x = bit(a.mask, i), y = bit(b.mask, i);
            int l = _nodes[a.root].child[x], r = _nodes[b.root].child[y];
            int zeros = _nodes[r].count - _nodes[l].count;
            assert(0 <= zeros && zeros <= _nodes[b.root].count - _nodes[a.root].count);
            if (k < zeros) {
                a.root = l;
                b.root = r;
            } else {
                k -= zeros;
                a.root = _nodes[a.root].child[x ^ 1];
                b.root = _nodes[b.root].child[y ^ 1];
                answer |= UInt(1) << i;
            }
        }
        return answer;
    }

    UInt kth_xor(int id, int k, UInt value) const { return kth_xor(0, id, k, value); }
    UInt kth(int before, int after, int k) const { return kth_xor(before, after, k, 0); }
    UInt kth(int id, int k) const { return kth(0, id, k); }
    UInt min(int id) const { return kth(id, 0); }
    UInt max(int id) const { return kth(id, size(id) - 1); }
    UInt min_xor(int before, int after, UInt value) const {
        return kth_xor(before, after, 0, value);
    }
    UInt max_xor(int before, int after, UInt value) const {
        return kth_xor(before, after, size(after) - size(before) - 1, value);
    }
    UInt min_xor(int id, UInt value) const { return min_xor(0, id, value); }
    UInt max_xor(int id, UInt value) const { return max_xor(0, id, value); }

    int count_xor_less(int id, UInt value, UInt upper) const {
        assert(fits(value));
        Version v = version(id);
        if (!fits(upper)) return _nodes[v.root].count;
        UInt mask = v.mask ^ value;
        int result = 0, u = v.root;
        for (int i = BitWidth - 1; i >= 0 && u; --i) {
            int zero = bit(mask, i);
            if (bit(upper, i)) result += _nodes[_nodes[u].child[zero]].count;
            u = _nodes[u].child[zero ^ bit(upper, i)];
        }
        return result;
    }

    int count_xor_less(int before, int after, UInt value, UInt upper) const {
        return count_xor_less(after, value, upper) - count_xor_less(before, value, upper);
    }

    int count_less(int id, UInt upper) const { return count_xor_less(id, 0, upper); }
    int count_less(int before, int after, UInt upper) const {
        return count_xor_less(before, after, 0, upper);
    }

    int count_xor_range(int id, UInt value, UInt lower, UInt upper) const {
        assert(lower <= upper);
        return count_xor_less(id, value, upper) - count_xor_less(id, value, lower);
    }

    int count_xor_range(int before, int after, UInt value, UInt lower, UInt upper) const {
        return count_xor_range(after, value, lower, upper) -
               count_xor_range(before, value, lower, upper);
    }
};

}  // namespace m1une::ds

#endif  // M1UNE_DS_PERSISTENT_BINARY_TRIE_HPP
