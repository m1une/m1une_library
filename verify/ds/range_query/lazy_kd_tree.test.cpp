#define PROBLEM "https://judge.yosupo.jp/problem/dynamic_point_set_rectangle_affine_rectangle_sum"

#include "../../../acted_monoid/range_affine_range_sum.hpp"
#include "../../../ds/range_query/lazy_kd_tree.hpp"
#include "../../../math/modint.hpp"
#include "../../../utilities/fast_io.hpp"

#include <algorithm>
#include <cassert>
#include <random>
#include <vector>

using Mint = m1une::math::modint998244353;
template <class T, int K>
using Tree = m1une::ds::LazyKdTree<m1une::acted_monoid::RangeAffineRangeSum<T>, int, K>;

template <int K>
void check() {
    using Point = typename Tree<long long, K>::point_type;
    std::mt19937 rng(373 + K);
    for (int n = 0; n <= 32; ++n) {
        std::vector<Point> points(n);
        for (auto& p : points) for (int& x : p) x = int(rng() % 5) - 2;
        std::vector<long long> a(n / 2, 3);
        Tree<long long, K> tree(points, a);
        a.resize(n);
        std::vector<int> active(n);
        std::fill_n(active.begin(), n / 2, 1);
        for (int step = 0; step < 300; ++step) {
            Point l, r;
            for (int j = 0; j < K; ++j) {
                l[j] = int(rng() % 7) - 3;
                r[j] = int(rng() % 7) - 3;
                if (l[j] > r[j]) std::swap(l[j], r[j]);
            }
            if (step % 9 == 0) l.fill(-3), r.fill(3);
            auto inside = [&](int i) {
                for (int j = 0; j < K; ++j) {
                    if (points[i][j] < l[j] || points[i][j] >= r[j]) return false;
                }
                return true;
            };
            int mul = int(rng() % 3) - 1, b = int(rng() % 21) - 10;
            if (n && step % 4 == 1) {
                int i = rng() % n;
                if (rng() % 3) {
                    tree.set(i, b);
                    a[i] = b;
                    active[i] = 1;
                } else {
                    tree.erase(i);
                    active[i] = 0;
                }
            } else if (step % 3 != 2) {
                tree.apply(l, r, {mul, b});
                for (int i = 0; i < n; ++i) if (active[i] && inside(i)) a[i] = mul * a[i] + b;
            }
            int count = 0, total = 0;
            long long sum = 0;
            for (int i = 0; i < n; ++i) {
                assert(tree.active(i) == bool(active[i]));
                assert(tree.get(i).sum == (active[i] ? a[i] : 0));
                total += active[i];
                if (active[i] && inside(i)) sum += a[i], ++count;
            }
            const auto result = tree.prod(l, r);
            assert(tree.active_count() == total && result.sum == sum && result.size == count);
        }
    }
}

int main() {
    check<1>();
    check<2>();
    check<3>();
    m1une::utilities::FastInput in;
    m1une::utilities::FastOutput out;
    int n, q;
    if (!in.read(n, q)) return 0;
    using Point = Tree<Mint, 2>::point_type;
    struct Query {
        int type, index, a, b;
        Point l, r;
    };
    std::vector<Point> points(n);
    std::vector<int> weights(n);
    for (int i = 0; i < n; ++i) in >> points[i][0] >> points[i][1] >> weights[i];
    std::vector<Query> queries(q);
    for (auto& x : queries) {
        in >> x.type;
        if (x.type == 0) {
            in >> x.l[0] >> x.l[1] >> x.a;
            x.index = int(points.size());
            points.push_back(x.l);
        } else if (x.type == 1) {
            in >> x.index >> x.a;
        } else {
            in >> x.l[0] >> x.l[1] >> x.r[0] >> x.r[1];
            if (x.type == 3) in >> x.a >> x.b;
        }
    }
    Tree<Mint, 2> tree(points, weights);
    for (const auto& x : queries) {
        if (x.type <= 1) tree.set(x.index, x.a);
        else if (x.type == 2) out.println(tree.prod(x.l, x.r).sum);
        else tree.apply(x.l, x.r, {x.a, x.b});
    }
}
