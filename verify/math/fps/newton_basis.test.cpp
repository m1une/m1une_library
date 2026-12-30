#define PROBLEM "https://judge.yosupo.jp/problem/conversion_from_monomial_basis_to_newton_basis"

#include "../../../math/fps/multipoint_evaluation.hpp"
#include "../../../utilities/fast_io.hpp"

#include <cassert>
#include <random>
#include <vector>

using Mint = m1une::math::modint998244353;
using namespace m1une::fps;

template <class T>
void check() {
    std::mt19937 rng(825);
    for (int n : {0, 1, 2, 5, 31, 32, 33, 64, 65, 101, 128, 145}) {
        std::vector<T> f(n), nodes(n);
        for (auto& x : f) x = rng();
        if (n && n % 2) f.back() = 0;
        for (int type = 0; type < 3; ++type) {
            for (int i = 0; i < n; ++i) nodes[i] = type == 0 ? i : type == 1 ? 3 : rng() % 8;
            std::vector<T> work = f, expected(n);
            for (int i = 0; i < n; ++i) {
                for (int j = n - 1; j > i; --j) work[j - 1] += nodes[i] * work[j];
                expected[i] = work[i];
            }
            assert(monomial_to_newton(f, nodes) == expected);
            assert(newton_to_monomial(expected, nodes) == f);
            if (type == 0) {
                assert(monomial_to_newton(f) == expected);
                assert(newton_to_monomial(expected) == f);
            }
        }
    }
}

int main() {
    check<Mint>();
    check<m1une::math::modint1000000007>();
    m1une::utilities::FastInput in;
    m1une::utilities::FastOutput out;
    int n;
    if (!in.read(n)) return 0;
    std::vector<Mint> f(n), nodes(n);
    in.read(f, nodes);
    SubproductTree<Mint> tree(nodes);
    auto b = tree.monomial_to_newton(f);
    assert(tree.newton_to_monomial(b) == f);
    out.println(b);
}
