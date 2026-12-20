#ifndef M1UNE_DS_DETAIL_DYNAMIC_ARRAY_COMMON_HPP
#define M1UNE_DS_DETAIL_DYNAMIC_ARRAY_COMMON_HPP 1

#include <cassert>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <type_traits>
#include <utility>
#include <vector>

namespace m1une {
namespace ds {
namespace detail {

template <class M>
inline constexpr bool array_commutative = [] {
    if constexpr (requires { M::commutative; }) return bool(M::commutative);
    else return false;
}();

struct EmptyArrayProduct {};

template <class M>
using ArrayReverseProduct = std::conditional_t<array_commutative<M>, EmptyArrayProduct, typename M::value_type>;

template <class M>
ArrayReverseProduct<M> array_reverse_product(const typename M::value_type& value) {
    if constexpr (array_commutative<M>) return {};
    else return value;
}

// Sample a fresh rank for each join. Reusing fixed priorities would turn
// repeated concatenation of the same sequence into a chain.
inline int array_random_rank(std::uint32_t& state, int size) {
    state ^= state << 13;
    state ^= state >> 17;
    state ^= state << 5;
    return int((std::uint64_t(state) * size) >> 32);
}

// An erased range is a detached tree. Reclaim one node per allocation
// without walking the entire range at erase time. Zero is the sentinel.
template <class Node>
class DynamicArrayPool {
    std::vector<Node> nodes;
    int free_head = 0;

   public:
    DynamicArrayPool() : nodes(1) {}

    Node& operator[](int t) { return nodes[t]; }
    const Node& operator[](int t) const { return nodes[t]; }

    // Keep some growth room after a bulk build. Otherwise inserting even
    // one element can move the whole tree and briefly keep two copies alive.
    void reserve(std::size_t n) {
        std::size_t extra = n / 8;
        if (n <= nodes.max_size() && extra <= nodes.max_size() - n) n += extra;
        nodes.reserve(n);
    }

    void clear() {
        nodes.clear();
        nodes.emplace_back();
        free_head = 0;
    }

    void recycle(int root) {
        if (!root) return;
        // Only detached roots use the count field as a free-list link.
        nodes[root].count = free_head;
        free_head = root;
    }

    int add(Node node) {
        if (!free_head) {
            assert(nodes.size() < std::size_t(std::numeric_limits<int>::max()));
            nodes.push_back(std::move(node));
            return int(nodes.size()) - 1;
        }
        int t = free_head;
        free_head = nodes[t].count;
        recycle(nodes[t].l);
        recycle(nodes[t].r);
        nodes[t] = std::move(node);
        return t;
    }
};

}  // namespace detail
}  // namespace ds
}  // namespace m1une

#endif  // M1UNE_DS_DETAIL_DYNAMIC_ARRAY_COMMON_HPP
