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

#include "../acted_monoid/range_affine_range_sum.hpp"
#include "../ds/segtree/dynamic_lazy_segtree.hpp"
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

int main(int argc, char** argv) {
    std::string_view mode = argc > 1 ? argv[1] : "";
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
               "       library wm {wide|tiny|hot|near|near_w} SEED\n", stderr);
    return 1;
}
