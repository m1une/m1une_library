#define PROBLEM "https://onlinejudge.u-aizu.ac.jp/problems/GRL_6_B"

#include "../../../graph/flow/min_cost_flow.hpp"
#include "../../../utilities/fast_io.hpp"

#include <cassert>
#include <limits>

template <class T>
void test_large_costs() {
    using Flow = m1une::flow::MinCostFlow<int, T>;
    const T large = std::numeric_limits<T>::max();
    Flow single(2);
    single.add_edge(0, 1, 1, large);
    assert(single.flow(0, 1) == std::make_pair(1, large));

    Flow cancel(2);
    cancel.add_edge(0, 1, 2, -large);
    cancel.add_edge(0, 1, 2, large);
    assert(cancel.flow(0, 1, 4) == std::make_pair(4, T(0)));

    for (T cost : {T(large / 5), T(large - 1)}) {
        Flow parallel(2);
        parallel.add_edge(0, 1, 1, -cost);
        parallel.add_edge(0, 1, 1, cost);
        auto split = parallel;
        auto curve = parallel.slope(0, 1, 2);
        assert(curve.size() == 3);
        assert(curve[1] == std::make_pair(1, T(-cost)));
        assert(curve.back() == std::make_pair(2, T(0)));
        assert(split.flow(0, 1, 1) == std::make_pair(1, T(-cost)));
        assert(split.flow(0, 1, 1) == std::make_pair(1, cost));
    }
}

int main() {
    test_large_costs<int>();
    test_large_costs<long long>();
    m1une::utilities::FastInput input;
    m1une::utilities::FastOutput output;

    int vertex_count, edge_count;
    long long required_flow;
    input >> vertex_count >> edge_count >> required_flow;
    m1une::flow::MinCostFlow<long long, long long> flow(vertex_count);
    flow.reserve_edges(edge_count);
    for (int edge = 0; edge < edge_count; edge++) {
        int from, to;
        long long capacity, cost;
        input >> from >> to >> capacity >> cost;
        flow.add_edge(from, to, capacity, cost);
    }
    auto [sent, cost] = flow.flow(0, vertex_count - 1, required_flow);
    output << (sent == required_flow ? cost : -1) << '\n';
}
