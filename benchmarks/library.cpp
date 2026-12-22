// Run each workload in its own process to keep peak RSS independent.
#include <algorithm>
#include <chrono>
#include <cstdio>
#include <random>
#include <string_view>
#include <string>
#include <utility>
#include <vector>
#if defined(__APPLE__) || defined(__linux__)
#include <sys/resource.h>
#endif

#include "../algo/offline/parallel_binary_search.hpp"
#include "../string/prefix_substring_lcs.hpp"
#include "../acted_monoid/range_affine_range_sum.hpp"
#include "../ds/range_query/fenwick_tree.hpp"
#include "../ds/range_query/linear_rmq.hpp"
#include "../ds/range_query/sparse_table.hpp"
#include "../ds/range_query/static_rectangle_count.hpp"
#include "../ds/segtree/dynamic_lazy_segtree.hpp"
#include "../ds/segtree/lazy_segtree.hpp"
#include "../ds/segtree/persistent_frequency_segtree.hpp"
#include "../ds/segtree/persistent_segtree.hpp"
#include "../ds/segtree/segtree.hpp"
#include "../monoid/add.hpp"
#include "../monoid/min.hpp"
#include "../ds/segtree/persistent_dynamic_lazy_segtree.hpp"
#include "../ds/wavelet_matrix/offline_point_update_wavelet_matrix_sum.hpp"
#include "../math/fps/convolution.hpp"
#include "../utilities/fast_io.hpp"

using Mint = m1une::math::modint998244353;
using AM = m1une::acted_monoid::RangeAffineRangeSum<Mint>;
using Clock = std::chrono::steady_clock;
using Checksum = unsigned long long;

double peak_mib() {
#if defined(__APPLE__) || defined(__linux__)
    rusage usage{};
    if (getrusage(RUSAGE_SELF, &usage) != 0) return -1;
#ifdef __APPLE__
    return usage.ru_maxrss / 1048576.0;
#else
    return usage.ru_maxrss / 1024.0;
#endif
#else
    return -1;
#endif
}

void report(Clock::time_point start, Checksum checksum, std::size_t nodes = 0) {
    double ms = std::chrono::duration<double, std::milli>(Clock::now() - start).count();
    std::printf("ms=%.2f peak_MiB=%.2f nodes=%zu checksum=%llu\n", ms, peak_mib(), nodes, checksum);
}

template <class Tree>
int tree(bool from_input) {
    std::mt19937 rng(42);
    m1une::utilities::FastInput input;
    int n = 1000000000, q = 100000;
    if (from_input && !input.read(n, q)) return 1;
    auto start = Clock::now();
    Tree seg(0, n, AM::make(0));
    Checksum checksum = 0;
    for (int i = 0; i < q; ++i) {
        int t, l, r;
        if (from_input) {
            if (!input.read(t, l, r)) return 1;
        } else {
            t = i % 4 == 3;
            l = rng() % n;
            r = rng() % n;
            if (l > r) std::swap(l, r);
            ++r;
        }
        if (t == 0) {
            int b, c;
            if (from_input) {
                if (!input.read(b, c)) return 1;
            } else {
                b = rng() % Mint::mod();
                c = rng() % Mint::mod();
            }
            AM::operator_type f{b, c};
            if constexpr (requires { seg.apply_inplace(l, r, f); }) seg.apply_inplace(l, r, f);
            else seg.apply(l, r, f);
        } else {
            checksum = checksum * 1000003 + seg.prod(l, r).sum.val();
        }
    }
    report(start, checksum, seg.node_count());
    return 0;
}

// One process per distribution and seed. Times are in milliseconds.
// near preserves weights in the mixed workload, near_w replaces them.
int wavelet_matrix(const std::string& mode, unsigned seed) {
    using WM = m1une::ds::OfflinePointUpdateWaveletMatrixSum<int>;
    constexpr int n = 200000, u = n, q = n;
    struct Query {
        int l, r, k, x;
    };
    if (mode != "wide" && mode != "tiny" && mode != "hot" && mode != "near" &&
        mode != "near_w")
        return 1;
    std::puts(
        "mode,seed,build,set,set_value,set_weight,kth_smallest,sum_k_smallest,"
        "range_freq,range_sum,rank,mixed,peak_MiB,checksum");
    std::printf("%s,%u", mode.c_str(), seed);
    std::mt19937 g(seed);
    int v = mode == "tiny" ? 16 : 1000000000;
    std::vector<int> a(n), w(n);
    std::vector<std::pair<int, int>> c(u);
    std::vector<Query> queries(q);
    auto key = [&]() { return int(g() % v); };
    for (int& x : a) x = key();
    for (int& x : w) x = g() % 1000;
    for (auto& [i, x] : c) {
        i = g() % (mode == "hot" ? n / 100 : n);
        x = (mode == "near" || mode == "near_w") ? a[i] + 1 + int(g() % 4) : key();
    }
    for (auto& [l, r, k, x] : queries) {
        l = g() % n;
        r = g() % n;
        if (l > r) std::swap(l, r);
        ++r;
        k = g() % (r - l);
        x = key();
    }
    const bool near = mode == "near";

    Clock::time_point start;
    auto lap = [&] {
        auto end = Clock::now();
        std::printf(",%.3f",
                    std::chrono::duration<double, std::milli>(end - start).count());
        start = Clock::now();
    };

    start = Clock::now();
    WM wm(a, w, c);
    lap();
    Checksum hash = 0;
    auto take = [&](long long x) { hash = hash * 1000003 + x; };
    auto reset = [&] {
        for (auto [i, x] : c) {
            take(wm[i]);
            take(wm.weight(i));
        }
        for (auto [i, x] : c) wm.set(i, a[i], w[i]);
        start = Clock::now();
    };
    for (auto [i, x] : c) wm.set(i, x, x % 1000);
    lap();
    reset();
    for (auto [i, x] : c) wm.set_value(i, x);
    lap();
    reset();
    for (auto [i, x] : c) wm.set_weight(i, x % 1000);
    lap();
    reset();
    for (auto [l, r, k, x] : queries) take(wm.kth_smallest(l, r, k));
    lap();
    for (auto [l, r, k, x] : queries) take(wm.sum_k_smallest(l, r, k));
    lap();
    for (auto [l, r, k, x] : queries) take(wm.range_freq(l, r, x));
    lap();
    for (auto [l, r, k, x] : queries) take(wm.range_sum(l, r, x));
    lap();
    for (auto [l, r, k, x] : queries) take(wm.rank(a[l], l, r));
    lap();
    for (int j = 0; j < u; ++j) {
        auto [i, y] = c[j];
        if (near)
            wm.set_value(i, y);
        else
            wm.set(i, y, y % 1000);
        auto [l, r, k, x] = queries[j];
        switch (j % 4) {
            case 0:
                take(wm.kth_smallest(l, r, k));
                break;
            case 1:
                take(wm.sum_k_smallest(l, r, k));
                break;
            case 2:
                take(wm.range_freq(l, r, x));
                break;
            case 3:
                take(wm.range_sum(l, r, x));
                break;
        }
    }
    lap();
    std::printf(",%.2f,%llu\n", peak_mib(), hash);
    return 0;
}

// Use identical inputs for each implementation and time construction plus queries.
int compare_ranges(std::string_view mode) {
    using namespace m1une::ds;
    using Add = m1une::monoid::Add<int>;
    using Min = m1une::monoid::Min<int>;
    constexpr int n = 100000;
    std::mt19937 rng(42);
    std::vector<int> a(n);
    for (auto& x : a) x = rng() % n;
    struct Query { int l, r, k; };
    std::vector<Query> queries(n);
    for (auto& [l, r, k] : queries) {
        l = rng() % n;
        r = rng() % n;
        if (r < l) std::swap(l, r);
        ++r;
        k = rng() % (r - l);
    }
    Checksum hash = 0;
    auto take = [&](int x) { hash = hash * 1000003 + x; };
    auto start = Clock::now();
    auto minimum = [&](const auto& rmq) {
        for (auto q : queries) take(rmq.prod(q.l, q.r));
        report(start, hash);
    };
    auto sums = [&](auto&& tree) {
        for (auto [l, r, k] : queries) {
            if (k % 2) {
                if constexpr (requires { tree.add(l, 1); }) tree.add(l, 1);
                else tree.set(l, tree.get(l) + 1);
            } else {
                if constexpr (requires { tree.sum(l, r); }) take(tree.sum(l, r));
                else take(tree.prod(l, r));
            }
        }
        report(start, hash);
    };
    auto affine = [&](auto&& tree) {
        for (auto [l, r, k] : queries) {
            if (k % 2) {
                AM::operator_type f{k, l};
                if constexpr (requires { tree.apply_inplace(l, r, f); }) tree.apply_inplace(l, r, f);
                else tree.apply(l, r, f);
            } else take(tree.prod(l, r).sum.val());
        }
        report(start, hash);
    };
    if (mode == "rmq-linear") minimum(LinearRMQ<int>(a));
    else if (mode == "rmq-sparse") minimum(SparseTable<Min>(a));
    else if (mode == "rmq-seg") minimum(Segtree<Min>(a));
    else if (mode == "sum-bit") sums(FenwickTree<int>(n));
    else if (mode == "sum-seg") sums(Segtree<Add>(n));
    else if (mode == "affine-lazy") affine(LazySegtree<AM>(std::vector<AM::value_type>(n, AM::make(0))));
    else if (mode == "affine-dynamic") affine(DynamicLazySegtree<AM, int>(0, n, AM::make(0)));
    else if (mode == "affine-persistent") affine(PersistentDynamicLazySegtree<AM, int>(0, n, AM::make(0)));
    else if (mode == "kth-wm") {
        WaveletMatrix<int> wm(a);
        for (auto [l, r, k] : queries) take(wm.kth_smallest(l, r, k));
        report(start, hash);
    } else if (mode == "kth-frequency") {
        PersistentFrequencySegtree tree(n, a);
        for (auto [l, r, k] : queries) take(tree.kth_smallest(l, r, k));
        report(start, hash);
    } else if (mode == "kth-persistent") {
        // Prefix histograms. The public prod API gives O(log^2 n) selection.
        std::vector<PersistentSegtree<Add>> versions;
        versions.reserve(n + 1);
        versions.emplace_back(n);
        for (int x : a) {
            const auto& prev = versions.back();
            versions.push_back(prev.set(x, prev.get(x) + 1));
        }
        for (auto [l, r, k] : queries) {
            int low = 0, high = n;
            while (high - low > 1) {
                int mid = (low + high) / 2;
                if (versions[r].prod(0, mid) - versions[l].prod(0, mid) <= k) low = mid;
                else high = mid;
            }
            take(low);
        }
        report(start, hash);
    } else if (mode == "rect-wm") {
        std::vector<std::pair<int, int>> points;
        points.reserve(n);
        for (int i = 0; i < n; ++i) points.emplace_back(i, a[i]);
        StaticRectangleCount<int> index(points);
        for (auto [l, r, k] : queries) take(index.count(l, r, k, k + n / 2));
        report(start, hash);
    } else if (mode == "rect-bit") {
        struct Event { int x, id, sign; };
        std::vector<Event> events;
        events.reserve(2 * n);
        for (int i = 0; i < n; ++i) {
            events.push_back({queries[i].l, i, -1});
            events.push_back({queries[i].r, i, 1});
        }
        std::sort(events.begin(), events.end(), [](Event u, Event v) { return u.x < v.x; });
        FenwickTree<int> bit(n);
        std::vector<int> answers(n);
        int pos = 0;
        for (auto [x, id, sign] : events) {
            while (pos < x) bit.add(a[pos++], 1);
            int k = queries[id].k;
            answers[id] += sign * bit.sum(k, std::min(n, k + n / 2));
        }
        for (int x : answers) take(x);
        report(start, hash);
    } else return 1;
    return 0;
}

int offline_queries(std::string_view mode) {
    std::mt19937 rng(42);
    Checksum checksum = 0;
    if (mode == "pbs-early" || mode == "pbs-wide") {
        std::vector<int> events(1000000), targets(100000);
        for (int& x : events) x = 1 + rng() % 2;
        for (int& x : targets) x = rng() % (mode == "pbs-early" ? 1000 : 1500000);
        int current = 0, applied = 0;
        auto start = Clock::now();
        auto answers = m1une::algo::parallel_binary_search(
            int(targets.size()), int(events.size()),
            [&](int i) { current += events[i]; ++applied; },
            [&](int i) { return current >= targets[i]; },
            [&] { current = 0; }
        );
        for (int x : answers) checksum = checksum * 1000003 + x;
        std::printf("applied=%d ", applied);
        report(start, checksum);
    } else if (mode == "lcs-window" || mode == "lcs-full") {
        std::string first(10000, 'a'), second(10000, 'a');
        for (char& c : first) c = char('a' + rng() % 5);
        for (char& c : second) c = char('a' + rng() % 5);
        m1une::string::PrefixSubstringLcs solver(std::move(first), std::move(second));
        if (mode == "lcs-window") solver.add_query(100, 9500, 9600);
        else solver.add_query(10000, 0, 10000);
        auto start = Clock::now();
        auto answers = solver.calculate();
        report(start, answers.front());
    } else return 1;
    return 0;
}

int main(int argc, char** argv) {
    std::string_view mode = argc > 1 ? argv[1] : "";
    if (argc == 3 && mode == "offline") return offline_queries(argv[2]);
    if (argc == 3 && mode == "compare") return compare_ranges(argv[2]);
    if (argc == 4 && mode == "wm") {
        return wavelet_matrix(argv[2], std::stoul(argv[3]));
    }
    bool input = argc == 3 && std::string_view(argv[2]) == "--stdin";
    if (argc == 2 || input) {
        if (mode == "dynamic") return tree<m1une::ds::DynamicLazySegtree<AM, int>>(input);
        if (mode == "persistent") return tree<m1une::ds::PersistentDynamicLazySegtree<AM, int>>(input);
    }
    if (argc == 2 && mode == "convolution") {
        std::mt19937 rng(42);
        std::vector<Mint> a(1 << 19), b(a.size());
        for (auto& v : a) v = rng();
        for (auto& v : b) v = rng();
        auto start = Clock::now();
        auto c = m1une::fps::convolution(a, b);
        Checksum checksum = 0;
        for (auto x : c) checksum = checksum * 1000003 + x.val();
        report(start, checksum);
        return 0;
    }
    if (argc == 2 && mode == "modint") {
        Mint a = 42, b = 43, c = 44, d = 45;
        auto start = Clock::now();
        for (int i = 0; i < 10000000; ++i) {
            a += b;
            b -= c;
            c += d;
            d -= a;
        }
        report(start, (a + b + c + d).val());
        return 0;
    }
    std::fputs("Usage: library {dynamic|persistent} [--stdin] | {convolution|modint}\n"
               "       library offline {pbs-early|pbs-wide|lcs-window|lcs-full}\n"
               "       library compare MODE (see guide for workloads)\n"
               "       library wm {wide|tiny|hot|near|near_w} SEED\n", stderr);
    return 1;
}
