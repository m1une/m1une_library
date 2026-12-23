#define PROBLEM "https://judge.yosupo.jp/problem/convolution_mod_1000000007"

#include <cassert>
#include <vector>

#include "../../../math/fps/convolution.hpp"
#include "../../../math/modint.hpp"
#include "../../../utilities/fast_io.hpp"

using mint = m1une::math::modint1000000007;

int main() {
    m1une::utilities::FastInput input;
    m1une::utilities::FastOutput output;

    for (int n : {1, 32, 33, 64, 65}) {
        std::vector<mint> a(n, mint(-1)), b(n + 1, mint(-2));
        b.back() = 0;
        std::vector<mint> expected(2 * n);
        for (int i = 0; i < n; i++) {
            for (int j = 0; j <= n; j++) expected[i + j] += a[i] * b[j];
        }
        assert(m1une::fps::convolution(a, b) == expected);
    }
    int n, m;
    input.read(n, m);
    std::vector<mint> a(n), b(m);
    input.read(a);
    input.read(b);
    std::vector<mint> result = m1une::fps::convolution(a, b);
    output.println(result);
}
