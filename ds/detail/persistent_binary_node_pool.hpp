#ifndef M1UNE_DS_DETAIL_PERSISTENT_BINARY_NODE_POOL_HPP
#define M1UNE_DS_DETAIL_PERSISTENT_BINARY_NODE_POOL_HPP 1

#include <cassert>
#include <cstddef>
#include <limits>
#include <memory>
#include <optional>
#include <utility>
#include <vector>

namespace m1une {
namespace ds {
namespace detail {

// Node must have integer `l` and `r` members. New nodes initially have no
// owner; discard_unreferenced() removes temporary path-copy nodes after the
// result roots have been retained.
template <class Node, int null_node = -1>
struct PersistentBinaryNodePool {
   private:
    // Growing the directory never moves a node. Keep reference counts in
    // the same block, and reuse them as free-list links for empty slots.
    static constexpr int block_size = 64;
    struct Block {
        std::optional<Node> values[block_size];
        int refs[block_size];
    };
    std::vector<std::unique_ptr<Block>> _blocks;
    int _end = null_node == 0 ? 1 : 0;
    std::vector<int> _unowned;
    int _first_free = -1;
    std::size_t _live_nodes = 0;

    std::optional<Node>& slot(int i) const {
        return _blocks[i / block_size]->values[i % block_size];
    }

    int& refs(int i) const {
        return _blocks[i / block_size]->refs[i % block_size];
    }

    void release_zero(int node) {
        auto& value = slot(node);
        assert(node != null_node && value.has_value());
        int left = value->l;
        int right = value->r;
        value.reset();
        refs(node) = _first_free;
        _first_free = node;
        --_live_nodes;
        if (left != null_node && --refs(left) == 0) release_zero(left);
        if (right != null_node && --refs(right) == 0) release_zero(right);
    }

   public:
    Node& operator[](int node) {
        assert(node != null_node && slot(node).has_value());
        return *slot(node);
    }

    const Node& operator[](int node) const {
        assert(node != null_node && slot(node).has_value());
        return *slot(node);
    }

    template <class... Args>
    int emplace(Args&&... args) {
        int result = next_index();
        if (_first_free == -1) {
            assert(_end < std::numeric_limits<int>::max());
            if (std::size_t(result / block_size) == _blocks.size()) {
                _blocks.push_back(std::make_unique<Block>());
            }
            ++_end;
        } else {
            _first_free = refs(result);
        }
        Node& value = slot(result).emplace(std::forward<Args>(args)...);
        refs(result) = 0;
        // In a postorder build the right child is the newest temporary.
        // Retain in reverse order to keep the pending stack proportional to depth.
        retain(value.r);
        retain(value.l);
        _unowned.push_back(result);
        ++_live_nodes;
        return result;
    }

    void retain(int node) {
        if (node == null_node) return;
        assert(slot(node).has_value());
        if (!_unowned.empty() && _unowned.back() == node) _unowned.pop_back();
        ++refs(node);
    }

    void release(int node) {
        if (node == null_node) return;
        assert(slot(node).has_value() && refs(node) > 0);
        if (--refs(node) == 0) release_zero(node);
    }

    bool unique(int node) const {
        return node == null_node || refs(node) == 1;
    }

    int clone(int node) {
        assert(node != null_node && slot(node).has_value());
        return emplace(*slot(node));
    }

    // Returns node itself when it has one owner, otherwise an unowned clone.
    // A returned clone becomes owned when a root or parent edge retains it.
    int clone_if_shared(int node) {
        if (unique(node)) return node;
        return clone(node);
    }

    void replace(int& edge, int node) {
        if (edge == node) return;
        retain(node);
        int old = edge;
        edge = node;
        release(old);
    }

    void discard_unreferenced() {
        while (!_unowned.empty()) {
            int node = _unowned.back();
            _unowned.pop_back();
            if (slot(node).has_value() && refs(node) == 0) release_zero(node);
        }
    }

    void reserve(std::size_t count) {
        _blocks.reserve((count + block_size - 1) / block_size);
    }

    int next_index() const { return _first_free == -1 ? _end : _first_free; }

    std::size_t size() const { return _live_nodes; }
};

}  // namespace detail
}  // namespace ds
}  // namespace m1une

#endif  // M1UNE_DS_DETAIL_PERSISTENT_BINARY_NODE_POOL_HPP
