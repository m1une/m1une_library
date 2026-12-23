#define PROBLEM "https://judge.yosupo.jp/problem/staticrmq"

#include "../../../ds/range_query/disjoint_sparse_table.hpp"
#include "../../../ds/range_query/sparse_table.hpp"
#include "../../../ds/range_query/sqrt_decomposition.hpp"
#include "../../../ds/segtree/segtree.hpp"
#include "../../../monoid/gcd.hpp"
#include "../../../monoid/max.hpp"
#include "../../../monoid/min.hpp"

#include "../../../utilities/fast_io.hpp"
#include <algorithm>
#include <cassert>
#include <limits>
#include <random>
#include <utility>
#include <vector>

struct Minimum {
    struct value_type {
        int x;
        explicit value_type(int v) : x(v) {}
    };
    static value_type id() { return value_type(std::numeric_limits<int>::max()); }
    static value_type op(value_type a, value_type b) { return a.x < b.x ? a : b; }
    static value_type make(int x, int i) { return value_type(x + i); }
};

void check_constructors() {
    using Table = m1une::ds::SparseTable<Minimum>;
    std::mt19937 rng(42);
    for (int n = 0; n <= 70; ++n) {
        std::vector<int> a(n);
        std::vector<Minimum::value_type> leaves;
        for (int i = 0; i < n; ++i) {
            a[i] = int(rng() % 100) - 50;
            leaves.emplace_back(a[i] + i);
        }
        Table copied(leaves), moved(std::move(leaves)), converted(a);
        const auto& rows = copied.table();
        assert(rows.empty() == (n == 0));
        for (int k = 0; k < int(rows.size()); k++) {
            assert(int(rows[k].size()) == n - (1 << k) + 1);
            for (int i = 0; i < int(rows[k].size()); i++) {
                assert(rows[k][i].x == copied.prod(i, i + (1 << k)).x);
            }
        }
        for (int l = 0; l <= n; ++l) {
            int best = Minimum::id().x;
            for (int r = l; r <= n; ++r) {
                if (r > l) best = std::min(best, a[r - 1] + r - 1);
                assert(copied.prod(l, r).x == best);
                assert(moved.prod(l, r).x == best);
                assert(converted.prod(l, r).x == best);
            }
        }
    }
}

template <class M>
void check_idempotent_monoid(const std::vector<int>& samples) {
    using namespace m1une::ds;
    for (int a : samples) {
        assert(M::op(a, M::id()) == a && M::op(M::id(), a) == a);
        assert(M::op(a, a) == a);
        for (int b : samples) {
            for (int c : samples) {
                assert(M::op(M::op(a, b), c) == M::op(a, M::op(b, c)));
            }
        }
    }
    for (int n = 0; n <= int(samples.size()); ++n) {
        const std::vector<int> values(samples.begin(), samples.begin() + n);
        const Segtree<M> tree(values);
        const SparseTable<M> sparse(values);
        const DisjointSparseTable<M> disjoint(values);
        const SqrtDecomposition<M> blocks(values);
        for (int l = 0; l <= n; ++l) {
            int expected = M::id();
            for (int r = l; r <= n; ++r) {
                if (r > l) expected = M::op(expected, values[r - 1]);
                assert(tree.prod(l, r) == expected && blocks.prod(l, r) == expected);
                assert(sparse.prod(l, r) == expected && disjoint.prod(l, r) == expected);
                if (l == 0 && r == n) {
                    assert(tree.all_prod() == expected && blocks.all_prod() == expected);
                }
            }
        }
    }
}

int main() {
    using namespace m1une::monoid;
    using G = Gcd<int>;
    static_assert(G::make(-6) == 6 && G::make(0) == 0);
    static_assert(Gcd<unsigned>::make(7) == 7);
    const int hi = std::numeric_limits<int>::max();
    check_idempotent_monoid<G>({G::make(-6), 0, 9, 12, 0, 18, 1, hi, hi});
    const std::vector<int> samples = {hi, 0, -2, -2, 7, std::numeric_limits<int>::lowest()};
    check_idempotent_monoid<Min<int>>(samples);
    check_idempotent_monoid<Max<int>>(samples);
    check_constructors();
    m1une::utilities::FastInput fast_input;
    m1une::utilities::FastOutput fast_output;

    int N, Q;
    fast_input >> N >> Q;

    std::vector<long long> A(N);
    for (int i = 0; i < N; ++i) {
        fast_input >> A[i];
    }

    m1une::ds::SparseTable<m1une::monoid::Min<long long>> st(A);

    for (int q = 0; q < Q; ++q) {
        int l, r;
        fast_input >> l >> r;

        fast_output << st.prod(l, r) << "\n";
    }

    return 0;
}
