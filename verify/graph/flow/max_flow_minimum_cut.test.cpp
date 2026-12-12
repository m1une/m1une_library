#define PROBLEM "https://yukicoder.me/problems/no/3668"

#include "../../../graph/flow/max_flow.hpp"
#include "../../../utilities/fast_io.hpp"

int main() {
    m1une::utilities::FastInput input;
    m1une::utilities::FastOutput output;

    int vertex_count, edge_count, source, sink;
    input >> vertex_count >> edge_count >> source >> sink;
    m1une::flow::MaxFlow<long long> flow(vertex_count);
    flow.reserve_edges(edge_count);
    for (int edge = 0; edge < edge_count; edge++) {
        int from, to;
        long long capacity;
        input >> from >> to >> capacity;
        flow.add_edge(from - 1, to - 1, capacity);
    }
    output << flow.max_flow(source - 1, sink - 1) << '\n';
}
