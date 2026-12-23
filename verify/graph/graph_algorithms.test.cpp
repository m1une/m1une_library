#define PROBLEM "https://judge.yosupo.jp/problem/aplusb"

#include <random>
#include <algorithm>
#include <cassert>
#include "../../utilities/fast_io.hpp"
#include <set>
#include <string>
#include <vector>

#include "../../graph/all.hpp"

using m1une::graph::Graph;

void test_graph_container() {
    Graph<int> g(2);
    assert(g.size() == 2);
    int added = g.add_vertex();
    assert(added == 2);
    int e0 = g.add_directed_edge(0, 1, 4);
    int e1 = g.add_edge(1, 2, 5);
    assert(e0 == 0);
    assert(e1 == 1);
    assert(g.edge_count() == 2);
    assert(g[1].size() == 1);
    assert(g.edges().size() == 2);
    auto rev = g.reversed();
    assert(rev[1][0].to == 0);
}

void test_edge_alive() {
    Graph<int> g(4);
    int e01 = g.add_edge(0, 1);
    int e12 = g.add_edge(1, 2);
    int e23 = g.add_edge(2, 3);
    (void)e01;
    (void)e23;

    assert(g.edge_count() == 3);
    assert(g.edges().size() == 3);
    auto res = m1une::graph::bfs(g, 0);
    assert(res.dist[3] == 3);

    g.erase_edge(e12);
    assert(!g.is_edge_alive(e12));
    assert(g.edges().size() == 2);
    assert(g.edges(true).size() == 3);
    auto cut = m1une::graph::bfs(g, 0);
    assert(!cut.reachable(3));

    auto rev = g.reversed();
    assert(!rev.is_edge_alive(e12));
    assert(rev.edges().size() == 2);

    g.revive_edge(e12);
    assert(g.is_edge_alive(e12));
    auto restored = m1une::graph::bfs(g, 0);
    assert(restored.dist[3] == 3);
}

void test_bfs() {
    Graph<int> g(5);
    g.add_directed_edge(0, 1);
    g.add_directed_edge(0, 2);
    g.add_directed_edge(1, 3);
    g.add_directed_edge(2, 3);
    g.add_directed_edge(3, 4);

    auto res = m1une::graph::bfs(g, 0);
    assert(res.dist[0] == 0);
    assert(res.dist[3] == 2);
    assert(res.dist[4] == 3);
    auto path = res.path(4);
    assert(path.front() == 0);
    assert(path.back() == 4);
    assert(path.size() == 4);
}

void test_dijkstra() {
    Graph<long long> g(5);
    g.add_directed_edge(0, 1, 4);
    g.add_directed_edge(0, 2, 1);
    g.add_directed_edge(2, 1, 2);
    g.add_directed_edge(1, 3, 1);
    g.add_directed_edge(2, 3, 7);
    g.add_directed_edge(3, 4, 3);

    auto res = m1une::graph::dijkstra(g, 0);
    assert(res.dist[1] == 3);
    assert(res.dist[4] == 7);
    assert((res.path(4) == std::vector<int>{0, 2, 1, 3, 4}));
}

void test_zero_one_bfs() {
    Graph<int> g(6);
    g.add_directed_edge(0, 1, 1);
    g.add_directed_edge(0, 2, 0);
    g.add_directed_edge(2, 1, 0);
    g.add_directed_edge(1, 3, 1);
    g.add_directed_edge(2, 3, 1);
    g.add_directed_edge(3, 4, 0);

    auto res = m1une::graph::zero_one_bfs(g, 0);
    assert(res.dist[0] == 0);
    assert(res.dist[1] == 0);
    assert(res.dist[3] == 1);
    assert(res.dist[4] == 1);
    assert(!res.reachable(5));
    assert((res.path(4) == std::vector<int>{0, 2, 3, 4}));

    auto multi = m1une::graph::zero_one_bfs(g, std::vector<int>{1, 5});
    assert(multi.dist[1] == 0);
    assert(multi.dist[4] == 1);
    assert(multi.dist[5] == 0);
}

void test_bellman_ford() {
    Graph<long long> g(5);
    g.add_directed_edge(0, 1, 1);
    g.add_directed_edge(1, 2, -3);
    g.add_directed_edge(2, 3, 1);
    g.add_directed_edge(3, 1, 1);
    g.add_directed_edge(0, 4, 5);

    auto res = m1une::graph::bellman_ford(g, 0);
    assert(res.has_negative_cycle);
    assert(res.affected_by_negative_cycle(1));
    assert(res.affected_by_negative_cycle(2));
    assert(res.affected_by_negative_cycle(3));
    assert(!res.affected_by_negative_cycle(4));
    assert(res.dist[4] == 5);
}

void test_dag_shortest_path() {
    Graph<long long> g(6);
    g.add_directed_edge(0, 1, 2);
    g.add_directed_edge(0, 2, 5);
    g.add_directed_edge(1, 2, -4);
    g.add_directed_edge(1, 4, 10);
    g.add_directed_edge(2, 3, 3);
    g.add_directed_edge(3, 4, 1);

    auto res = m1une::graph::dag_shortest_path(g, 0);
    assert(res.has_value());
    assert(res->dist[0] == 0);
    assert(res->dist[2] == -2);
    assert(res->dist[4] == 2);
    assert(!res->reachable(5));
    assert((res->path(4) == std::vector<int>{0, 1, 2, 3, 4}));
    assert(res->topological_order.size() == 6);

    auto multi = m1une::graph::dag_shortest_path(g, std::vector<int>{1, 5});
    assert(multi.has_value());
    assert(multi->dist[4] == 0);
    assert(multi->dist[5] == 0);

    g.add_directed_edge(4, 1, 1);
    auto cyclic = m1une::graph::dag_shortest_path(g, 0);
    assert(!cyclic.has_value());
}

void test_warshall_floyd() {
    Graph<long long> g(4);
    g.add_directed_edge(0, 1, 3);
    g.add_directed_edge(1, 2, 4);
    g.add_directed_edge(0, 2, 10);
    g.add_directed_edge(2, 3, -2);

    auto dist = m1une::graph::warshall_floyd(g);
    assert(dist[0][2] == 7);
    assert(dist[0][3] == 5);
    assert(!m1une::graph::has_negative_cycle(dist));

    bool changed = m1une::graph::warshall_floyd_add_directed_edge(dist, 3, 1, 1LL);
    assert(changed);
    assert(dist[0][1] == 3);
    assert(dist[2][1] == -1);
    assert(dist[3][2] == 5);

    changed = m1une::graph::warshall_floyd_add_directed_edge(dist, 0, 2, 100LL);
    assert(!changed);

    Graph<long long> undirected(4);
    undirected.add_edge(0, 1, 10);
    undirected.add_edge(1, 2, 10);
    undirected.add_edge(2, 3, 10);
    auto udist = m1une::graph::warshall_floyd(undirected);
    changed = m1une::graph::warshall_floyd_add_undirected_edge(udist, 0, 3, 1LL);
    assert(changed);
    assert(udist[0][3] == 1);
    assert(udist[3][0] == 1);
    assert(udist[1][3] == 11);
}

void test_topological_sort() {
    Graph<int> g(4);
    g.add_directed_edge(0, 1);
    g.add_directed_edge(0, 2);
    g.add_directed_edge(1, 3);
    g.add_directed_edge(2, 3);

    auto order = m1une::graph::topological_sort(g);
    assert(order.has_value());
    std::vector<int> pos(4);
    for (int i = 0; i < 4; i++) pos[(*order)[i]] = i;
    for (int v = 0; v < 4; v++) {
        for (const auto& e : g[v]) assert(pos[e.from] < pos[e.to]);
    }

    g.add_directed_edge(3, 0);
    assert(!m1une::graph::is_dag(g));
}

void test_scc() {
    Graph<int> g(4);
    g.add_directed_edge(0, 1);
    g.add_directed_edge(1, 0);
    g.add_directed_edge(1, 2);
    g.add_directed_edge(2, 3);
    g.add_directed_edge(3, 2);

    auto scc = m1une::graph::strongly_connected_components(g);
    assert(scc.count == 2);
    assert(scc.same(0, 1));
    assert(scc.same(2, 3));
    assert(!scc.same(0, 2));
    auto dag = scc.dag(g);
    assert(dag.size() == 2);
    assert(dag.edge_count() == 1);
}

void test_deep_paths() {
    constexpr int n = 200000;
    {
        Graph<int> chain(n);
        for (int v = 1; v < n; ++v) chain.add_edge(v - 1, v);
        chain.add_edge(0, 1);
        auto result = m1une::graph::lowlink(chain);
        assert(result.bridge_ids.size() == n - 2);
        assert(result.bridge_ids.front() == 1 && result.bridge_ids.back() == n - 2);
        assert(result.articulation.size() == n - 2);
    }
    m1une::graph::BipartiteMatching matching(n, n);
    for (int i = 0; i + 1 < n; ++i) {
        matching.add_edge(i, i);
        matching.add_edge(i, i + 1);
    }
    matching.add_edge(n - 1, 0);
    assert(matching.max_matching() == n);
}

void test_lowlink() {
    Graph<int> g(5);
    g.add_edge(0, 1);
    g.add_edge(1, 2);
    g.add_edge(2, 0);
    int b0 = g.add_edge(1, 3);
    int b1 = g.add_edge(3, 4);

    auto res = m1une::graph::lowlink(g);
    assert((res.articulation == std::vector<int>{1, 3}));
    assert((res.bridge_ids == std::vector<int>{b0, b1}));
}

void test_bipartite_and_components() {
    Graph<int> square(4);
    square.add_edge(0, 1);
    square.add_edge(1, 2);
    square.add_edge(2, 3);
    square.add_edge(3, 0);
    auto bp = m1une::graph::bipartite(square);
    assert(bp.is_bipartite);
    assert(bp.color[0] == bp.color[2]);
    assert((bp.left_vertices == std::vector<int>{0, 2}));
    assert((bp.right_vertices == std::vector<int>{1, 3}));
    assert(bp.left_id[2] == 1);
    assert(bp.right_id[3] == 1);
    auto built = m1une::graph::make_bipartite_matching(square);
    assert(built.has_value());
    assert(built->matching.left_size() == 2);
    assert(built->matching.right_size() == 2);
    assert(built->matching.max_matching() == 2);
    for (const auto& p : built->matching.matching()) {
        int u = built->left_vertex(p.left);
        int v = built->right_vertex(p.right);
        assert(bp.color[u] == 0);
        assert(bp.color[v] == 1);
        assert(square.is_edge_alive(built->original_edge(p.edge_id)));
    }

    Graph<int> triangle(3);
    triangle.add_edge(0, 1);
    triangle.add_edge(1, 2);
    triangle.add_edge(2, 0);
    assert(!m1une::graph::is_bipartite(triangle));
    assert(!m1une::graph::make_bipartite_matching(triangle).has_value());

    Graph<int> cc_graph(5);
    cc_graph.add_edge(0, 1);
    cc_graph.add_edge(2, 3);
    auto cc = m1une::graph::connected_components(cc_graph);
    assert(cc.count == 3);
    assert(cc.same(0, 1));
    assert(cc.same(2, 3));
    assert(!cc.same(0, 2));

    Graph<int> directed(2);
    directed.add_directed_edge(1, 0);
    assert(m1une::graph::is_bipartite(directed));
    auto weak = m1une::graph::connected_components(directed);
    assert(weak.count == 1);

    m1une::graph::BipartiteMatching bm(3, 2);
    int e00 = bm.add_edge(0, 0);
    int e10 = bm.add_edge(1, 0);
    int e11 = bm.add_edge(1, 1);
    int e21 = bm.add_edge(2, 1);
    assert(bm.left_size() == 3);
    assert(bm.right_size() == 2);
    assert(bm.edge_count() == 4);
    assert(bm.get_edge(e10).left == 1);
    assert(bm.max_matching() == 2);
    assert(bm.matching_size() == 2);
    auto pairs = bm.matching();
    assert(pairs.size() == 2);
    auto left_match = bm.left_match();
    auto right_match = bm.right_match();
    for (const auto& p : pairs) {
        assert(left_match[p.left] == p.right);
        assert(right_match[p.right] == p.left);
    }

    auto cover = bm.minimum_vertex_cover();
    assert(cover.left.empty());
    assert((cover.right == std::vector<int>{0, 1}));
    assert(cover.size() == 2);
    auto independent = bm.maximum_independent_set();
    assert((independent.left == std::vector<int>{0, 1, 2}));
    assert(independent.right.empty());

    auto edge_cover = bm.minimum_edge_cover();
    assert(edge_cover.has_value());
    assert(edge_cover->size() == 3);
    std::vector<bool> covered_left(3, false), covered_right(2, false);
    for (int id : *edge_cover) {
        auto edge = bm.get_edge(id);
        covered_left[edge.left] = true;
        covered_right[edge.right] = true;
    }
    assert((covered_left == std::vector<bool>{true, true, true}));
    assert((covered_right == std::vector<bool>{true, true}));

    bm.erase_edge(e11);
    bm.erase_edge(e21);
    assert(!bm.is_edge_alive(e21));
    assert(bm.edges().size() == 2);
    assert(bm.edges(true).size() == 4);
    assert(bm.max_matching() == 1);
    bm.revive_edge(e21);
    assert(bm.max_matching() == 2);

    m1une::graph::BipartiteMatching isolated(1, 1);
    assert(!isolated.minimum_edge_cover().has_value());

    (void)e00;
}

void test_general_matching() {
    m1une::graph::GeneralMatching blossom(6);
    int e01 = blossom.add_edge(0, 1);
    int e12 = blossom.add_edge(1, 2);
    int e23 = blossom.add_edge(2, 3);
    int e34 = blossom.add_edge(3, 4);
    int e40 = blossom.add_edge(4, 0);
    int e15 = blossom.add_edge(1, 5);
    (void)e12;
    (void)e23;
    (void)e34;
    (void)e40;

    assert(blossom.size() == 6);
    assert(blossom.edge_count() == 6);
    assert(blossom.get_edge(e01).other(0) == 1);
    assert(blossom.max_matching() == 3);
    assert(blossom.matching_size() == 3);
    auto mate = blossom.mate();
    auto mate_edge = blossom.mate_edge();
    for (int v = 0; v < 6; v++) {
        assert(mate[v] != -1);
        assert(mate[mate[v]] == v);
        assert(mate_edge[v] != -1);
    }
    auto pairs = blossom.matching();
    assert(pairs.size() == 3);
    for (const auto& p : pairs) {
        assert(mate[p.from] == p.to);
        assert(mate[p.to] == p.from);
    }

    auto edge_cover = blossom.minimum_edge_cover();
    assert(edge_cover.has_value());
    assert(edge_cover->size() == 3);
    std::vector<bool> covered(6, false);
    for (int id : *edge_cover) {
        auto edge = blossom.get_edge(id);
        covered[edge.from] = true;
        covered[edge.to] = true;
    }
    assert((covered == std::vector<bool>{true, true, true, true, true, true}));

    blossom.erase_edge(e15);
    assert(!blossom.is_edge_alive(e15));
    assert(blossom.edges().size() == 5);
    assert(blossom.edges(true).size() == 6);
    assert(blossom.max_matching() == 2);
    assert(!blossom.minimum_edge_cover().has_value());
    blossom.revive_edge(e15);
    assert(blossom.max_matching() == 3);

    m1une::graph::GeneralMatching tricky(6);
    tricky.add_edge(0, 1);
    tricky.add_edge(0, 4);
    tricky.add_edge(1, 2);
    tricky.add_edge(3, 4);
    tricky.add_edge(3, 5);
    tricky.add_edge(4, 5);
    assert(tricky.max_matching() == 3);
    for (const auto& p : tricky.matching()) {
        auto e = tricky.get_edge(p.edge_id);
        assert((e.from == p.from && e.to == p.to) || (e.from == p.to && e.to == p.from));
    }

    m1une::graph::GeneralMatching parallel(4);
    int p01_removed = parallel.add_edge(0, 1);
    parallel.add_edge(0, 1);
    parallel.add_edge(2, 3);
    parallel.erase_edge(p01_removed);
    assert(parallel.max_matching() == 2);
    auto parallel_mate_edge = parallel.mate_edge();
    for (int v = 0; v < 4; v++) assert(parallel.is_edge_alive(parallel_mate_edge[v]));

    m1une::graph::GeneralMatching path(3);
    path.add_edge(0, 1);
    path.add_edge(1, 2);
    auto path_cover = path.minimum_edge_cover();
    assert(path_cover.has_value());
    assert(path_cover->size() == 2);

    m1une::graph::GeneralMatching bipartite_general(8);
    int bg03 = bipartite_general.add_edge(0, 3);
    bipartite_general.add_edge(0, 7);
    bipartite_general.add_edge(1, 4);
    bipartite_general.add_edge(2, 5);
    bipartite_general.add_edge(6, 3);
    bipartite_general.add_edge(2, 7);
    bipartite_general.erase_edge(bg03);
    assert(bipartite_general.max_matching() == 4);
    auto bipartite_mate = bipartite_general.mate();
    for (int v = 0; v < 8; v++) {
        assert(bipartite_mate[v] != -1);
        assert(bipartite_mate[bipartite_mate[v]] == v);
    }

    m1une::graph::GeneralMatching isolated(1);
    assert(!isolated.minimum_edge_cover().has_value());

    Graph<int> g(4);
    int g01 = g.add_edge(0, 1);
    int g12 = g.add_edge(1, 2);
    int g20 = g.add_edge(2, 0);
    int g23 = g.add_edge(2, 3);
    (void)g01;
    (void)g12;
    (void)g20;
    auto built = m1une::graph::make_general_matching(g);
    assert(built.matching.max_matching() == 2);
    for (const auto& p : built.matching.matching()) {
        assert(g.is_edge_alive(built.original_edge(p.edge_id)));
    }
    assert(g.is_edge_alive(g23));
}

void test_maximum_clique_and_independent_set() {
    Graph<int> g(7);
    int removed_clique_edge = -1;
    for (int i = 0; i < 4; i++) {
        for (int j = i + 1; j < 4; j++) {
            int id = g.add_edge(i, j);
            if (i == 0 && j == 2) removed_clique_edge = id;
        }
    }
    g.add_edge(4, 0);
    g.add_edge(4, 1);
    g.add_edge(5, 1);
    g.add_edge(5, 2);

    auto clique = m1une::graph::maximum_clique(g);
    assert(clique.size() == 4);
    assert((clique.vertices == std::vector<int>{0, 1, 2, 3}));
    assert(m1une::graph::is_clique(g, clique.vertices));
    assert(m1une::graph::maximum_clique_size(g) == 4);

    auto independent = m1une::graph::maximum_independent_set(g);
    assert(independent.size() == 4);
    assert((independent.vertices == std::vector<int>{3, 4, 5, 6}));
    assert(m1une::graph::is_independent_set(g, independent.vertices));
    assert(m1une::graph::maximum_independent_set_size(g) == 4);

    auto cover = m1une::graph::minimum_vertex_cover(g);
    assert(cover.size() == 3);
    assert((cover.vertices == std::vector<int>{0, 1, 2}));
    assert(m1une::graph::is_vertex_cover(g, cover.vertices));
    assert(m1une::graph::minimum_vertex_cover_size(g) == 3);

    assert(!m1une::graph::is_clique(g, std::vector<int>{0, 2, 4}));
    assert(!m1une::graph::is_independent_set(g, std::vector<int>{4, 0}));
    assert(!m1une::graph::is_vertex_cover(g, std::vector<int>{0, 1}));

    g.erase_edge(removed_clique_edge);
    assert(m1une::graph::maximum_clique_size(g) == 3);
    g.revive_edge(removed_clique_edge);
    assert(m1une::graph::maximum_clique_size(g) == 4);

    Graph<int> directed(3);
    directed.add_directed_edge(0, 1);
    directed.add_directed_edge(1, 2);
    auto directed_clique = m1une::graph::maximum_clique(directed);
    auto directed_independent = m1une::graph::maximum_independent_set(directed);
    auto directed_cover = m1une::graph::minimum_vertex_cover(directed);
    assert(directed_clique.size() == 2);
    assert(directed_independent.size() == 2);
    assert((directed_independent.vertices == std::vector<int>{0, 2}));
    assert((directed_cover.vertices == std::vector<int>{1}));

    Graph<int> empty(4);
    assert(m1une::graph::maximum_clique_size(empty) == 1);
    assert(m1une::graph::maximum_independent_set_size(empty) == 4);
    assert(m1une::graph::minimum_vertex_cover(empty).empty());

    Graph<int> path(6);
    for (int i = 0; i + 1 < 6; i++) path.add_edge(i, i + 1);
    assert(m1une::graph::maximum_independent_set_size(path) == 3);
    assert(m1une::graph::minimum_vertex_cover_size(path) == 3);

    Graph<int> cycle(5);
    for (int i = 0; i < 5; i++) cycle.add_edge(i, (i + 1) % 5);
    assert(m1une::graph::maximum_independent_set_size(cycle) == 2);
    assert(m1une::graph::minimum_vertex_cover_size(cycle) == 3);

    Graph<int> none(0);
    assert(m1une::graph::maximum_clique(none).empty());
    assert(m1une::graph::maximum_independent_set(none).empty());
    assert(m1une::graph::minimum_vertex_cover(none).empty());
}

void test_cycle_detection() {
    Graph<int> dg(3);
    dg.add_directed_edge(0, 1);
    dg.add_directed_edge(1, 2);
    dg.add_directed_edge(2, 0);
    auto directed = m1une::graph::find_directed_cycle(dg);
    assert(!directed.empty());
    assert(directed.vertices.front() == directed.vertices.back());
    assert(directed.edge_ids.size() + 1 == directed.vertices.size());

    Graph<int> ug(4);
    ug.add_edge(0, 1);
    ug.add_edge(1, 2);
    ug.add_edge(2, 0);
    ug.add_edge(2, 3);
    auto undirected = m1une::graph::find_undirected_cycle(ug);
    assert(!undirected.empty());
    assert(undirected.vertices.front() == undirected.vertices.back());
}

void test_kruskal() {
    Graph<long long> g(4);
    g.add_edge(0, 1, 1);
    g.add_edge(1, 2, 2);
    g.add_edge(2, 3, 3);
    g.add_edge(0, 3, 10);
    g.add_edge(0, 2, 4);

    auto mst = m1une::graph::kruskal(g);
    assert(mst.cost == 6);
    assert(mst.edges.size() == 3);
    assert(mst.components == 1);
    assert(mst.is_spanning_tree(g.size()));
}

void test_grid() {
    m1une::graph::Grid grid(3, 4);
    assert(grid.height() == 3);
    assert(grid.width() == 4);
    assert(grid.size() == 12);
    assert(grid.inside(2, 3));
    assert(!grid.inside(3, 0));
    assert(grid.id(2, 3) == 11);
    assert(grid.pos(6) == std::make_pair(1, 2));

    for (int v = 0; v < grid.size(); ++v) {
        auto [i, j] = grid.pos(v);
        std::vector<int> ids4, ids8;
        grid.for_each_adj4_id(v, [&](int to) { ids4.push_back(to); });
        grid.for_each_adj8_id(v, [&](int to) { ids8.push_back(to); });
        std::vector<int> expected4, expected8;
        for (int k = 0; k < 8; k++) {
            int x = i + grid.di8[k], y = j + grid.dj8[k];
            if (grid.inside(x, y)) expected8.push_back(grid.id(x, y));
            if (k >= 4) continue;
            x = i + grid.di4[k], y = j + grid.dj4[k];
            if (grid.inside(x, y)) expected4.push_back(grid.id(x, y));
        }
        assert(ids4 == expected4 && ids4 == grid.adj4_ids(v));
        assert(ids8 == expected8 && ids8 == grid.adj8_ids(v));
    }
    auto adj4 = grid.adj4(0, 0);
    std::vector<std::pair<int, int>> expected_adj4 = {
        std::pair<int, int>{0, 1},
        std::pair<int, int>{1, 0},
    };
    assert(adj4 == expected_adj4);

    auto adj8 = grid.adj8(1, 1);
    assert(adj8.size() == 8);
    auto adj4_ids = grid.adj4_ids(grid.id(1, 1));
    std::set<int> expected_ids = {grid.id(0, 1), grid.id(1, 2), grid.id(2, 1), grid.id(1, 0)};
    assert(std::set<int>(adj4_ids.begin(), adj4_ids.end()) == expected_ids);

    std::vector<std::string> s = {
        "....",
        ".##.",
        "....",
    };
    auto passable = [&](int i, int j) {
        return s[i][j] != '#';
    };

    auto g4 = grid.graph4(passable);
    assert(g4.size() == grid.size());
    assert(g4[grid.id(1, 1)].empty());
    auto res = m1une::graph::bfs(g4, grid.id(0, 0));
    assert(res.dist[grid.id(2, 3)] == 5);
    assert(res.dist[grid.id(1, 1)] == -1);

    auto g8 = grid.graph8(passable);
    auto res8 = m1une::graph::bfs(g8, grid.id(0, 0));
    assert(res8.dist[grid.id(2, 3)] == 4);

    auto all4 = grid.graph4();
    assert(all4.edge_count() == 17);
}

void test_large_distances() {
    using namespace m1une::graph;
    Graph<int> g(4);
    g.add_directed_edge(0, 1, 600000000);
    g.add_directed_edge(1, 2, -599999999);
    auto b = bellman_ford(g, 0);
    auto dag = dag_shortest_path(g, 0);
    assert(b.reachable(2) && b.dist[2] == 1 && !b.reachable(3));
    assert(dag && dag->reachable(2) && dag->dist[2] == 1);
    assert(bellman_ford(g, 0, 600000000).reachable(1));
    assert(dag_shortest_path(g, 0, 0)->reachable(0));
    assert(warshall_floyd(g)[0][2] == 1);
    Graph<int> h(3);
    h.add_directed_edge(0, 1, -600000000);
    h.add_directed_edge(1, 2, 600000001);
    assert(dag_longest_path(h, 0)->dist[2] == 1);
    assert(dag_longest_path(h, 0, -600000000)->reachable(1));
    auto dist = warshall_floyd(Graph<int>(3));
    assert(warshall_floyd_add_directed_edge(dist, 0, 1, 600000000));
    assert(warshall_floyd_add_undirected_edge(dist, 1, 2, 1));
    assert(dist[0][2] == 600000001);
}

void test_sort_adjacency() {
    m1une::graph::Graph<int> g(3);
    const int arc = g.add_directed_edge(0, 2);
    const int edge = g.add_edge(1, 0);
    const int loop = g.add_edge(0, 0);
    g.erase_edge(loop);
    g.sort_adjacency([](const auto& a, const auto& b) { return a.to < b.to; });
    assert(g[0][0].to == 0 && g[0].back().to == 2);
    g.erase_edge(arc);
    g.revive_edge(loop);
    assert(g[0][0].alive && g[0][1].alive && !g[0].back().alive);
    g.erase_edge(edge);
    assert(!g[0][2].alive && !g[1][0].alive);
}

void test_zero_one_sentinels() {
    std::mt19937 rng(7);
    for (int n = 1; n <= 40; ++n) {
        Graph<int> g(n);
        for (int i = 0; i < n * 3; ++i) {
            g.add_directed_edge(rng() % n, rng() % n, rng() % 2);
        }
        for (const auto& sources : {std::vector<int>{}, std::vector<int>{0, 0, n - 1}}) {
            const auto expected = m1une::graph::dijkstra(g, sources);
            for (int inf : {-1, 0, 1, 2}) {
                const auto actual = m1une::graph::zero_one_bfs(g, sources, inf);
                for (int v = 0; v < n; ++v) {
                    assert(actual.reachable(v) == expected.reachable(v));
                    assert(actual.dist[v] == (expected.reachable(v) ? expected.dist[v] : inf));
                    if (actual.reachable(v)) assert(actual.path(v).back() == v);
                }
            }
        }
    }
}

int main() {
    test_zero_one_sentinels();
    test_sort_adjacency();
    test_large_distances();
    m1une::utilities::FastInput fast_input;
    m1une::utilities::FastOutput fast_output;

    test_graph_container();
    test_edge_alive();
    test_bfs();
    test_dijkstra();
    test_zero_one_bfs();
    test_bellman_ford();
    test_dag_shortest_path();
    test_warshall_floyd();
    test_topological_sort();
    test_scc();
    test_lowlink();
    test_deep_paths();
    test_bipartite_and_components();
    test_general_matching();
    test_maximum_clique_and_independent_set();
    test_cycle_detection();
    test_kruskal();
    test_grid();
    long long a, b;
    fast_input >> a >> b;
    fast_output << a + b << '\n';
}
