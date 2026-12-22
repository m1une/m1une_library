// Compile with -I pointing to the revision under test. Run one mode per process.
#include <algorithm>
#include <chrono>
#include <cstdio>
#include <random>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#if defined(__APPLE__) || defined(__linux__)
#include <sys/resource.h>
#endif

#include "ds/range_query/disjoint_sparse_table.hpp"
#include "graph/tree/sparse_table_lca.hpp"
#if __has_include("graph/tree/linear_lca.hpp")
#include "graph/tree/linear_lca.hpp"
#endif
#include "monoid/add.hpp"
#include "string/longest_common_extension.hpp"

using Clock = std::chrono::steady_clock;
using Time = Clock::time_point;
using Hash = unsigned long long;

void report(Time start, Time built, Hash checksum) {
    auto end = Clock::now();
    double peak = -1;
#if defined(__APPLE__) || defined(__linux__)
    rusage usage{};
    if (getrusage(RUSAGE_SELF, &usage) == 0) {
        peak = usage.ru_maxrss / 1024.0;
#ifdef __APPLE__
        peak /= 1024;
#endif
    }
#endif
    std::printf("build=%.2f queries=%.2f peak_MiB=%.2f checksum=%llu\n",
                std::chrono::duration<double, std::milli>(built - start).count(),
                std::chrono::duration<double, std::milli>(end - built).count(), peak, checksum);
}

int main(int argc, char** argv) {
    if (argc != 2) return 1;
    std::string_view mode = argv[1];
    const int n = mode == "dst" ? 1 << 19 : 500000;
    std::mt19937 rng(42);
    std::vector<std::pair<int, int>> queries(500000);
    for (auto& [l, r] : queries) {
        l = rng() % n;
        r = rng() % n;
    }
    Hash hash = 0;
    auto take = [&](int x) { hash = hash * 1000003 + x; };
    if (mode == "lca" || mode == "linear") {
        m1une::graph::Graph<> graph(n);
        for (int i = 1; i < n; ++i) graph.add_edge(i, rng() % i);
        auto start = Clock::now();
        auto run = [&](const auto& index) {
            auto built = Clock::now();
            for (auto [u, v] : queries) take(index.lca(u, v));
            report(start, built, hash);
        };
        if (mode == "lca") run(m1une::tree::SparseTableLca<>(graph));
#if __has_include("graph/tree/linear_lca.hpp")
        else run(m1une::tree::LinearLca<>(graph));
#else
        else return 1;
#endif
    } else if (mode == "dst") {
        std::vector<int> a(n);
        for (int& x : a) x = rng() % 100;
        auto start = Clock::now();
        m1une::ds::DisjointSparseTable<m1une::monoid::Add<int>> index(a);
        auto built = Clock::now();
        for (auto [l, r] : queries) take(index.prod(std::min(l, r), std::max(l, r) + 1));
        report(start, built, hash);
    } else if (mode == "sa" || mode == "lce") {
        std::string s(n, 'a');
        for (char& c : s) c += rng() % 4;
        auto start = Clock::now();
        if (mode == "sa") {
            auto sa = m1une::string::suffix_array(s);
            auto built = Clock::now();
            for (int x : sa) take(x);
            report(start, built, hash);
        } else {
            m1une::string::LongestCommonExtension<> index(s);
            auto built = Clock::now();
            for (auto [l, r] : queries) take(index.lcp(l, r));
            report(start, built, hash);
        }
    } else return 1;
}
