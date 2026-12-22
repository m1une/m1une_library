#define PROBLEM "https://judge.yosupo.jp/problem/static_range_sum"

#include "../../../ds/range_query/disjoint_sparse_table.hpp"
#include "../../../monoid/add.hpp"

#include "../../../utilities/fast_io.hpp"
#include "../../../monoid/affine.hpp"
#include <cassert>
#include <random>
#include <utility>
#include <vector>

void check_composition() {
    using M = m1une::monoid::Affine<unsigned>;
    using Table = m1une::ds::DisjointSparseTable<M>;
    std::mt19937 rng(43);
    for (int n = 0; n <= 130; ++n) {
        std::vector<M::value_type> a;
        for (int i = 0; i < n; ++i) a.emplace_back(rng(), rng());
        Table table(a);
        auto copy = a;
        Table moved(std::move(copy));
        std::vector<int> ones(n, 1);
        m1une::ds::DisjointSparseTable<m1une::monoid::Add<long long>> converted(ones);
        for (int l = 0; l <= n; ++l) {
            auto expected = M::id();
            for (int r = l; r <= n; ++r) {
                if (l < r) expected = M::op(expected, a[r - 1]);
                assert(table.prod(l, r) == expected);
                assert(moved.prod(l, r) == expected);
                assert(converted.prod(l, r) == r - l);
            }
        }
    }
}

int main() {
    check_composition();
    m1une::utilities::FastInput fast_input;
    m1une::utilities::FastOutput fast_output;

    int N, Q;
    fast_input >> N >> Q;

    std::vector<long long> A(N);
    for (int i = 0; i < N; ++i) {
        fast_input >> A[i];
    }

    m1une::ds::DisjointSparseTable<m1une::monoid::Add<long long>> dst(A);

    for (int q = 0; q < Q; ++q) {
        int l, r;
        fast_input >> l >> r;

        fast_output << dst.prod(l, r) << "\n";
    }

    return 0;
}
