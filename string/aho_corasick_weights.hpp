#ifndef M1UNE_STRING_AHO_CORASICK_WEIGHTS_HPP
#define M1UNE_STRING_AHO_CORASICK_WEIGHTS_HPP 1

#include <cassert>
#include <vector>

#include "../ds/range_query/fenwick_tree.hpp"
#include "aho_corasick.hpp"

namespace m1une::string {

// A terminal matches exactly the states in its failure-tree subtree.
template <class T = long long>
class AhoCorasickWeights {
    using Cell = typename ds::detail::FenwickValue<T>::type;
    std::vector<int> tin, tout, terminal;
    std::vector<T> weight;
    ds::FenwickTree<Cell> bit;

public:
    template <int A, int F>
    explicit AhoCorasickWeights(const AhoCorasick<A, F>& ac)
        : tin(ac.node_count()), tout(ac.node_count()), terminal(ac.pattern_count()),
          weight(ac.pattern_count()), bit(int(ac.node_count())) {
        assert(ac.built());
        for (int id = 0; id < ac.pattern_count(); ++id) terminal[id] = ac.pattern_node(id);
        std::vector<int> stack = {ac.root()};
        int timer = 0;
        while (!stack.empty()) {
            int v = stack.back();
            stack.pop_back();
            if (v < 0) {
                tout[~v] = timer;
            } else {
                tin[v] = timer++;
                stack.push_back(~v);
                for (int u : ac.node(v).failure_children) stack.push_back(u);
            }
        }
    }

    T get(int id) const {
        assert(0 <= id && id < int(weight.size()));
        return weight[id];
    }

    void set(int id, T value) {
        Cell delta = Cell(value) - Cell(get(id));
        weight[id] = value;
        int v = terminal[id];
        bit.add(tin[v], delta);
        if (tout[v] < bit.size()) bit.add(tout[v], Cell{} - delta);
    }

    T sum(int state) const {
        assert(0 <= state && state < bit.size());
        return T(bit.sum(tin[state] + 1));
    }
};

}  // namespace m1une::string

#endif  // M1UNE_STRING_AHO_CORASICK_WEIGHTS_HPP
