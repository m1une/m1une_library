#ifndef M1UNE_STRING_AHO_CORASICK_HPP
#define M1UNE_STRING_AHO_CORASICK_HPP 1

#include <algorithm>
#include <array>
#include <cassert>
#include <cstddef>
#include <iterator>
#include <limits>
#include <memory>
#include <span>
#include <vector>

#include "detail/symbols.hpp"

namespace m1une {
namespace string {

// Aho-Corasick automaton for a contiguous character alphabet.
template <int AlphabetSize = 26, int FirstCharacter = 'a'>
struct AhoCorasick {
    static_assert(0 < AlphabetSize);

    using node_id = int;
    static constexpr node_id null_node = -1;

    struct Node {
        // Completed automaton transitions. Valid after build().
        std::array<node_id, AlphabetSize> next;
        node_id failure;
        node_id output_link;
        node_id parent;
        int parent_symbol;
        int depth;
        // Read-only lists packed into a single allocation by build().
        std::span<const node_id> children;
        std::span<const node_id> failure_children;
        std::span<const int> pattern_ids;

        Node(
            node_id parent_value = null_node,
            int parent_symbol_value = -1,
            int depth_value = 0
        ) : failure(0),
            output_link(null_node),
            parent(parent_value),
            parent_symbol(parent_symbol_value),
            depth(depth_value) {
            next.fill(null_node);
        }
    };

   private:
    std::vector<Node> _nodes;
    std::vector<int> _pattern_length;
    std::vector<node_id> _pattern_node;
    std::vector<node_id> _bfs_order;
    // Copies of a built automaton share only this immutable backing array.
    std::shared_ptr<int[]> _links;
    bool _built;

    template <class Parent, class Item>
    void pack_lists(std::span<const int> Node::*field, int count,
                    Parent parent, Item item, std::vector<int>& offsets,
                    int* data) {
        std::fill(offsets.begin(), offsets.end(), 0);
        for (int i = 0; i < count; ++i) ++offsets[parent(i)];
        int offset = 0;
        for (std::size_t v = 0; v < _nodes.size(); ++v) {
            const int length = offsets[v];
            _nodes[v].*field = std::span<const int>(data + offset, length);
            offsets[v] = offset;
            offset += length;
        }
        for (int i = 0; i < count; ++i) data[offsets[parent(i)]++] = item(i);
    }

    template <class Symbol>
    static int symbol_index(const Symbol& symbol) {
        int index = detail::symbol_code<FirstCharacter>(symbol) - FirstCharacter;
        assert(0 <= index && index < AlphabetSize);
        return index;
    }

    node_id new_node(node_id parent, int parent_symbol) {
        assert(_nodes.size() < std::size_t(std::numeric_limits<int>::max()));
        assert(_nodes[parent].depth < std::numeric_limits<int>::max());
        _nodes.emplace_back(parent, parent_symbol, _nodes[parent].depth + 1);
        return int(_nodes.size()) - 1;
    }

   public:
    AhoCorasick() : _nodes(1), _built(false) {}

    node_id root() const {
        return 0;
    }

    bool built() const {
        return _built;
    }

    int pattern_count() const {
        return int(_pattern_length.size());
    }

    int pattern_length(int pattern_id) const {
        assert(0 <= pattern_id && pattern_id < pattern_count());
        return _pattern_length[pattern_id];
    }

    node_id pattern_node(int pattern_id) const {
        assert(0 <= pattern_id && pattern_id < pattern_count());
        return _pattern_node[pattern_id];
    }

    std::size_t node_count() const {
        return _nodes.size();
    }

    const std::vector<Node>& nodes() const {
        return _nodes;
    }

    const Node& node(node_id id) const {
        assert(0 <= id && std::size_t(id) < _nodes.size());
        return _nodes[id];
    }

    // Returns nodes in failure-link BFS order, beginning with the root.
    const std::vector<node_id>& bfs_order() const {
        assert(_built);
        return _bfs_order;
    }

    void reserve(std::size_t node_capacity) {
        assert(!_built);
        _nodes.reserve(node_capacity);
    }

    void clear() {
        _nodes.clear();
        _nodes.emplace_back();
        _pattern_length.clear();
        _pattern_node.clear();
        _bfs_order.clear();
        _links.reset();
        _built = false;
    }

    // Inserts a pattern and returns its insertion-order ID.
    template <class Sequence>
    int insert(const Sequence& pattern) {
        assert(!_built);
        int pattern_id = pattern_count();
        int length = 0;
        node_id state = root();
        const auto& input = detail::symbols(pattern);
        for (const auto& symbol : input) {
            assert(length < std::numeric_limits<int>::max());
            int index = symbol_index(symbol);
            if (_nodes[state].next[index] == null_node) {
                // After the first missing transition, the entire suffix is new.
                if constexpr (requires { std::size(input); }) {
                    if (_nodes.size() == _nodes.capacity()) {
                        const auto required = _nodes.size() + std::size(input) - length;
                        if (required > 2 * _nodes.capacity()) _nodes.reserve(required);
                    }
                }
                node_id child = new_node(state, index);
                _nodes[state].next[index] = child;
            }
            state = _nodes[state].next[index];
            length++;
        }
        _pattern_length.push_back(length);
        _pattern_node.push_back(state);
        return pattern_id;
    }

    // Builds failure links and completes every automaton transition.
    void build() {
        assert(!_built);
        const int edges = int(_nodes.size()) - 1;
        _links = std::make_shared_for_overwrite<int[]>(2 * std::size_t(edges) + _pattern_node.size());
        std::vector<int> offsets(_nodes.size());
        pack_lists(&Node::pattern_ids, pattern_count(),
                   [&](int i) { return _pattern_node[i]; },
                   [](int i) { return i; }, offsets, _links.get());
        int* children = _links.get() + pattern_count();
        pack_lists(&Node::children, edges,
                   [&](int i) { return _nodes[i + 1].parent; },
                   [](int i) { return i + 1; }, offsets, children);

        // The traversal order also serves as the BFS queue.
        _bfs_order.clear();
        _bfs_order.reserve(_nodes.size());
        _bfs_order.push_back(root());

        for (int symbol = 0; symbol < AlphabetSize; ++symbol) {
            node_id child = _nodes[root()].next[symbol];
            if (child == null_node) {
                _nodes[root()].next[symbol] = root();
            } else {
                _nodes[root()].next[symbol] = child;
                _nodes[child].failure = root();
                _nodes[child].output_link =
                    _nodes[root()].pattern_ids.empty() ? null_node : root();
                _bfs_order.push_back(child);
            }
        }

        for (std::size_t i = 1; i < _bfs_order.size(); ++i) {
            node_id state = _bfs_order[i];

            for (int symbol = 0; symbol < AlphabetSize; ++symbol) {
                node_id child = _nodes[state].next[symbol];
                if (child == null_node) {
                    _nodes[state].next[symbol] =
                        _nodes[_nodes[state].failure].next[symbol];
                    continue;
                }

                _nodes[state].next[symbol] = child;
                node_id failure =
                    _nodes[_nodes[state].failure].next[symbol];
                _nodes[child].failure = failure;
                _nodes[child].output_link =
                    _nodes[failure].pattern_ids.empty()
                        ? _nodes[failure].output_link
                        : failure;
                _bfs_order.push_back(child);
            }
        }
        pack_lists(&Node::failure_children, edges,
                   [&](int i) { return _nodes[_bfs_order[i + 1]].failure; },
                   [&](int i) { return _bfs_order[i + 1]; }, offsets, children + edges);
        _built = true;
    }

    template <class Symbol>
    node_id transition(node_id state, const Symbol& symbol) const {
        assert(_built);
        assert(0 <= state && std::size_t(state) < _nodes.size());
        return _nodes[state].next[symbol_index(symbol)];
    }

    // Calls callback(pattern_id) for every pattern ending at `state`.
    template <class Callback>
    void for_each_output(node_id state, Callback callback) const {
        assert(_built);
        assert(0 <= state && std::size_t(state) < _nodes.size());
        while (state != null_node) {
            for (int pattern_id : _nodes[state].pattern_ids) {
                callback(pattern_id);
            }
            state = _nodes[state].output_link;
        }
    }

    // Calls callback(end, pattern_id) for every occurrence. `end` is the
    // exclusive end position. Empty patterns occur at every text boundary.
    template <class Sequence, class Callback>
    void match(const Sequence& text, Callback callback) const {
        assert(_built);
        node_id state = root();
        for_each_output(state, [&callback](int pattern_id) {
            callback(0, pattern_id);
        });

        int end = 0;
        for (const auto& symbol : detail::symbols(text)) {
            state = transition(state, symbol);
            end++;
            for_each_output(state, [&callback, end](int pattern_id) {
                callback(end, pattern_id);
            });
        }
    }

    // Counts occurrences of every inserted pattern in linear time.
    template <class Sequence>
    std::vector<long long> count_occurrences(const Sequence& text) const {
        assert(_built);
        std::vector<long long> visits(_nodes.size(), 0);
        node_id state = root();
        visits[root()]++;
        for (const auto& symbol : detail::symbols(text)) {
            state = transition(state, symbol);
            visits[state]++;
        }

        for (std::size_t index = _bfs_order.size(); index-- > 1;) {
            node_id current = _bfs_order[index];
            visits[_nodes[current].failure] += visits[current];
        }

        std::vector<long long> result(pattern_count(), 0);
        for (node_id current : _bfs_order) {
            for (int pattern_id : _nodes[current].pattern_ids) {
                result[pattern_id] = visits[current];
            }
        }
        return result;
    }
};

}  // namespace string
}  // namespace m1une

#endif  // M1UNE_STRING_AHO_CORASICK_HPP
