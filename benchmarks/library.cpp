// Run each workload in its own process to keep peak RSS independent.
#include <algorithm>
#include <chrono>
#include <cstdio>
#include <random>
#include <string_view>
#include <vector>
#if defined(__APPLE__) || defined(__linux__)
#include <sys/resource.h>
#endif

#include "../acted_monoid/range_affine_range_sum.hpp"
#include "../ds/segtree/dynamic_lazy_segtree.hpp"
#include "../ds/segtree/persistent_dynamic_lazy_segtree.hpp"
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

int main(int argc, char** argv) {
    std::string_view mode = argc > 1 ? argv[1] : "";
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
    std::fputs("Usage: library {dynamic|persistent} [--stdin] | {convolution|modint}\n", stderr);
    return 1;
}
