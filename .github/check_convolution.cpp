#include <cassert>
#include <iostream>
#include <random>
#include <vector>

#include "../math/fps/convolution.hpp"

using Mint = m1une::math::modint998244353;
using Poly = std::vector<Mint>;
namespace fps = m1une::fps;

#if defined(__GNUC__) && !defined(__clang__) && (defined(__x86_64__) || defined(__i386__)) && \
    !defined(M1UNE_FPS_DISABLE_X86_SIMD)
#define CHECK_AVX2
#endif

void check(const Poly& a, const Poly& b) {
    const auto expected = fps::convolution_naive(a, b);
    assert(fps::convolution(a, b) == expected);
    if (a.empty() || b.empty()) return;
    // Use a short transform to exercise multiple blocks with a small oracle.
    assert(fps::internal::convolution_998244353_blocked(a, b, 128) == expected);
#ifdef CHECK_AVX2
    if (__builtin_cpu_supports("avx2") && __builtin_cpu_supports("bmi")) {
        if (a.size() + b.size() - 1 >= 64)
            assert(fps::internal::convolution_998244353_simd(a, b) == expected);
        assert(fps::internal::convolution_998244353_blocked_simd(a, b, 128) == expected);
    }
#endif
}

int main() {
    std::mt19937 rng(42);
    auto generate = [&](int size) {
        Poly p(size);
        for (auto& x : p) x = rng();
        return p;
    };
    for (int n : {0, 1, 31, 32, 33, 63, 64, 65, 127, 128, 129, 511, 1025}) {
        auto a = generate(n);
        check(a, a);
        check(a, generate(n + 1));
        check(a, generate(67));
    }
    check(Poly(129, -1), Poly(257, -1));
    check(Poly(65, 0), generate(99));
#ifdef CHECK_AVX2
    if (__builtin_cpu_supports("avx2") && __builtin_cpu_supports("bmi")) {
        std::cout << "AVX2 and blocked AVX2 checks passed\n";
        return 0;
    }
#endif
#ifdef M1UNE_FPS_DISABLE_X86_SIMD
    std::cout << "Forced scalar checks passed\n";
#else
    std::cout << "::warning::AVX2 unavailable, checked default scalar dispatch only\n";
#endif
}
