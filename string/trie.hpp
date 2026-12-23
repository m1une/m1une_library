#ifndef M1UNE_STRING_TRIE_HPP
#define M1UNE_STRING_TRIE_HPP 1

#include <array>
#include <cassert>
#include <cstddef>
#include <limits>
#include <vector>

#include "detail/symbols.hpp"

namespace m1une {
namespace string {

// A multiset trie for a contiguous character alphabet.
template <int AlphabetSize = 26, int FirstCharacter = 'a', bool ReuseNodes = true>
struct Trie {
    static_assert(0 < AlphabetSize);

    using node_id = int;
    static constexpr node_id null_node = -1;

    struct Node {
        std::array<node_id, AlphabetSize> child;
        int subtree_count;
        int terminal_count;

        Node() : subtree_count(0), terminal_count(0) {
            child.fill(null_node);
        }
    };

   private:
    std::vector<Node> _nodes;
    int _distinct_size;
    node_id _free_head = null_node;

    template <class Symbol>
    static int symbol_index(const Symbol& symbol) {
        int index = detail::symbol_code<FirstCharacter>(symbol) - FirstCharacter;
        assert(0 <= index && index < AlphabetSize);
        return index;
    }

    node_id new_node() {
        if constexpr (ReuseNodes) {
            if (_free_head != null_node) {
                const node_id id = _free_head;
                _free_head = _nodes[id].terminal_count;
                _nodes[id].terminal_count = 0;
                return id;
            }
        }
        assert(_nodes.size() < std::size_t(std::numeric_limits<int>::max()));
        _nodes.emplace_back();
        return int(_nodes.size()) - 1;
    }

    template <class Sequence>
    node_id find_node(const Sequence& sequence) const {
        node_id node = 0;
        for (const auto& symbol : detail::symbols(sequence)) {
            node = _nodes[node].child[symbol_index(symbol)];
            if (node == null_node || _nodes[node].subtree_count == 0) {
                return null_node;
            }
        }
        return node;
    }

    template <class Sequence>
    int erase_impl(const Sequence& sequence, bool all) {
        const node_id end = find_node(sequence);
        if (end == null_node || _nodes[end].terminal_count == 0) return 0;
        const int removed = all ? _nodes[end].terminal_count : 1;
        _nodes[end].terminal_count -= removed;
        if (_nodes[end].terminal_count == 0) --_distinct_size;

        // Empty nodes form a suffix of this path. Detach them in one pass,
        // using the unused terminal counts as links until the next insertion.
        node_id node = root();
        _nodes[node].subtree_count -= removed;
        for (const auto& symbol : detail::symbols(sequence)) {
            const int index = symbol_index(symbol);
            const node_id child = _nodes[node].child[index];
            _nodes[child].subtree_count -= removed;
            if constexpr (ReuseNodes) {
                if (_nodes[child].subtree_count == 0) {
                    _nodes[node].child[index] = null_node;
                    _nodes[child].terminal_count = _free_head;
                    _free_head = child;
                }
            }
            node = child;
        }
        return removed;
    }

   public:
    Trie() : _nodes(1), _distinct_size(0) {}

    int size() const {
        return _nodes[0].subtree_count;
    }

    int distinct_size() const {
        return _distinct_size;
    }

    bool empty() const {
        return size() == 0;
    }

    node_id root() const {
        return 0;
    }

    const Node& node(node_id id) const {
        assert(0 <= id && std::size_t(id) < _nodes.size());
        if constexpr (ReuseNodes) assert(id == root() || _nodes[id].subtree_count > 0);
        return _nodes[id];
    }

    template <class Sequence>
    node_id find(const Sequence& sequence) const {
        return find_node(sequence);
    }

    std::size_t node_count() const {
        return _nodes.size();
    }

    void reserve(std::size_t node_capacity) {
        _nodes.reserve(node_capacity);
    }

    void clear() {
        _nodes.clear();
        _nodes.emplace_back();
        _distinct_size = 0;
        _free_head = null_node;
    }

    template <class Sequence>
    node_id insert(const Sequence& sequence, int multiplicity = 1) {
        assert(0 < multiplicity);
        node_id node = 0;
        _nodes[node].subtree_count += multiplicity;
        for (const auto& symbol : detail::symbols(sequence)) {
            int index = symbol_index(symbol);
            node_id child = _nodes[node].child[index];
            if (child == null_node) {
                child = new_node();
                _nodes[node].child[index] = child;
            }
            node = child;
            _nodes[node].subtree_count += multiplicity;
        }
        if (_nodes[node].terminal_count == 0) _distinct_size++;
        _nodes[node].terminal_count += multiplicity;
        return node;
    }

    template <class Sequence>
    int count(const Sequence& sequence) const {
        node_id node = find_node(sequence);
        return node == null_node ? 0 : _nodes[node].terminal_count;
    }

    template <class Sequence>
    bool contains(const Sequence& sequence) const {
        return count(sequence) != 0;
    }

    // Returns the number of stored strings beginning with prefix.
    template <class Sequence>
    int prefix_count(const Sequence& prefix) const {
        node_id node = find_node(prefix);
        return node == null_node ? 0 : _nodes[node].subtree_count;
    }

    template <class Sequence>
    bool starts_with(const Sequence& prefix) const {
        return prefix_count(prefix) != 0;
    }

    template <class Sequence>
    bool erase_one(const Sequence& sequence) {
        return erase_impl(sequence, false) != 0;
    }

    template <class Sequence>
    bool erase(const Sequence& sequence) {
        return erase_one(sequence);
    }

    template <class Sequence>
    int erase_all(const Sequence& sequence) {
        return erase_impl(sequence, true);
    }

    // Calls callback(length, multiplicity) for every stored prefix.
    // The empty prefix is reported with length 0 when it is stored.
    template <class Sequence, class Callback>
    void for_each_prefix(const Sequence& sequence, Callback callback) const {
        int node = 0;
        if (_nodes[node].terminal_count != 0) {
            callback(0, _nodes[node].terminal_count);
        }

        int length = 0;
        for (const auto& symbol : detail::symbols(sequence)) {
            node = _nodes[node].child[symbol_index(symbol)];
            if (node == null_node || _nodes[node].subtree_count == 0) return;
            length++;
            if (_nodes[node].terminal_count != 0) {
                callback(length, _nodes[node].terminal_count);
            }
        }
    }

    // Returns the length of the longest stored string that is a prefix.
    // Returns -1 when no stored prefix exists.
    template <class Sequence>
    int longest_prefix(const Sequence& sequence) const {
        int result = _nodes[0].terminal_count == 0 ? -1 : 0;
        for_each_prefix(sequence, [&result](int length, int) {
            result = length;
        });
        return result;
    }
};

}  // namespace string
}  // namespace m1une

#endif  // M1UNE_STRING_TRIE_HPP
