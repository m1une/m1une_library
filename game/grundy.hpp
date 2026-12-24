#ifndef M1UNE_GAME_GRUNDY_HPP
#define M1UNE_GAME_GRUNDY_HPP 1

#include <bit>
#include <cassert>
#include <cstdint>
#include <initializer_list>
#include <map>
#include <queue>
#include <utility>
#include <vector>

#include "../algo/sequence/mex.hpp"

namespace m1une {
namespace game {

// graph[v] contains the states reachable from v in one move.
// The graph must be a DAG.
template <typename Graph>
std::vector<int> grundy_numbers(const Graph& graph) {
    const int size = int(graph.size());
    std::vector<int> indegree(size);
    for (int vertex = 0; vertex < size; ++vertex) {
        for (int next : graph[vertex]) {
            assert(0 <= next && next < size);
            indegree[next]++;
        }
    }

    std::queue<int> queue;
    for (int vertex = 0; vertex < size; ++vertex) {
        if (indegree[vertex] == 0) queue.push(vertex);
    }
    std::vector<int> order;
    order.reserve(size);
    while (!queue.empty()) {
        const int vertex = queue.front();
        queue.pop();
        order.push_back(vertex);
        for (int next : graph[vertex]) {
            if (--indegree[next] == 0) queue.push(next);
        }
    }
    assert(int(order.size()) == size);

    std::vector<int> grundy(size);
    std::vector<int> seen(size + 1, -1);
    for (int position = size - 1; position >= 0; --position) {
        const int vertex = order[position];
        for (int next : graph[vertex]) {
            const int value = grundy[next];
            if (value <= size) seen[value] = vertex;
        }
        while (grundy[vertex] <= size && seen[grundy[vertex]] == vertex) {
            grundy[vertex]++;
        }
    }
    return grundy;
}

// Generate moves on demand for a finite acyclic game with ordered states.
template <class State, class Generate>
class MemoizedGrundy {
    Generate _generate;
    std::map<State, int> _table;

    // Each active state has its own mex. Copies of add share that state.
    struct Add {
        MemoizedGrundy& game;
        std::uint64_t& seen;
        std::vector<int>& large;

        void mark(int value) const {
            if (value < 64) seen |= std::uint64_t(1) << value;
            else large.push_back(value - 64);
        }

        void operator()(const State& next) const {
            mark(game(next));
        }

        // One move leaves independent games. Explicit State parameters let
        // callers use braced positions such as add({l, i}, {j, k}, {m, r}).
        void operator()(const State& a, const State& b) const {
            mark(game(a) ^ game(b));
        }

        void operator()(const State& a, const State& b, const State& c) const {
            mark(game(a) ^ game(b) ^ game(c));
        }

        template <class... Rest>
        void operator()(const State& a, const State& b, const State& c,
                        const State& d, const Rest&... rest) const {
            mark(game(a) ^ game(b) ^ game(c) ^ (game(d) ^ ... ^ game(rest)));
        }

        template <class Range = std::initializer_list<State>>
        void sum(Range&& states) const {
            int value = 0;
            for (const auto& state : states) value ^= game(state);
            mark(value);
        }
    };

   public:
    explicit MemoizedGrundy(Generate generate) : _generate(std::move(generate)) {}

    int operator()(const State& state) {
        // Map entries stay valid while recursive calls insert more states.
        auto [it, inserted] = _table.try_emplace(state, -1);
        if (!inserted) {
            assert(it->second >= 0 && "cyclic Grundy transition");
            return it->second;
        }
        std::uint64_t seen = 0;
        std::vector<int> large;
        _generate(it->first, Add{*this, seen, large});
        int value = std::countr_one(seen);
        if (value == 64) value += m1une::algo::mex(large);
        it->second = value;
        return value;
    }

    const std::map<State, int>& table() const {
        return _table;
    }
};

template <class State, class Generate>
MemoizedGrundy<State, Generate> make_grundy(Generate generate) {
    return MemoizedGrundy<State, Generate>(std::move(generate));
}

}  // namespace game
}  // namespace m1une

#endif  // M1UNE_GAME_GRUNDY_HPP
