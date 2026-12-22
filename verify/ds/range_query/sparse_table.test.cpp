#define PROBLEM "https://judge.yosupo.jp/problem/staticrmq"

#include "../../../ds/range_query/sparse_table.hpp"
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

int main() {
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
