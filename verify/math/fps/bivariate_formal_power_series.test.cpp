#define PROBLEM "https://judge.yosupo.jp/problem/inv_of_formal_power_series_2d"

#include "../../../math/fps/bivariate_formal_power_series.hpp"
#include "../../../utilities/fast_io.hpp"

#include <cassert>
#include <random>
#include <vector>

using Mint = m1une::math::modint998244353;
using m1une::fps::bivariate_fps_inv;

template <class T>
void check() {
    std::mt19937 rng(291);
    for (int trial = 0; trial < 50; ++trial) {
        int n = 1 + rng() % 13, m = 1 + rng() % 13;
        if (trial == 0) n = 1, m = 67;
        if (trial == 1) n = 73, m = 1;
        std::vector<std::vector<T>> f(n, std::vector<T>(m));
        for (auto& row : f) for (auto& x : row) x = rng();
        if (f[0][0] == T(0)) f[0][0] = 1;
        auto g = bivariate_fps_inv(f);
        assert(int(g.size()) == n);
        for (int i = 0; i < n; ++i) {
            assert(int(g[i].size()) == m);
            for (int j = 0; j < m; ++j) {
                T product = 0;
                for (int a = 0; a <= i; ++a) {
                    for (int b = 0; b <= j; ++b) product += f[a][b] * g[i - a][j - b];
                }
                assert(product == T(i == 0 && j == 0));
            }
        }
    }
}

int main() {
    check<Mint>();
    check<m1une::math::ModInt<257>>();
    check<m1une::math::modint1000000007>();
    m1une::utilities::FastInput in;
    m1une::utilities::FastOutput out;
    int n, m;
    if (!in.read(n, m)) return 0;
    std::vector<std::vector<Mint>> f(n, std::vector<Mint>(m));
    for (auto& row : f) in.read(row);
    for (const auto& row : bivariate_fps_inv(f)) out.println(row);
}
