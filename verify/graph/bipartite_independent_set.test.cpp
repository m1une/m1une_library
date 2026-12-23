#define PROBLEM "https://judge.yosupo.jp/problem/bipartite_independent_set"

#include "../../graph/bipartite.hpp"
#include "../../utilities/fast_io.hpp"

int main() {
    m1une::utilities::FastInput in;
    m1une::utilities::FastOutput out;
    int l, r, m;
    in >> l >> r >> m;
    m1une::graph::BipartiteMatching matching(l, r);
    while (m--) {
        int a, b;
        in >> a >> b;
        matching.add_edge(a, b);
    }
    auto result = matching.maximum_independent_set();
    out << result.left.size() + result.right.size() << '\n';
    for (int v : result.right) result.left.push_back(v + l);
    out.println(result.left);
}
