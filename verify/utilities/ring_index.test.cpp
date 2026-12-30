#define PROBLEM "https://judge.yosupo.jp/problem/deque_operate_all_composite"

#include "../../utilities/ring_index.hpp"
#include "../../ds/segtree/segtree.hpp"
#include "../../monoid/affine.hpp"
#include "../../math/modint.hpp"
#include "../../utilities/fast_io.hpp"

#include <algorithm>
#include <cassert>
#include <climits>
#include <cstddef>
#include <random>
#include <vector>

using m1une::utilities::RingIndex;

namespace {

constexpr RingIndex circle(8);
static_assert(circle[-17] == 7 && circle.next(7) == 0 && circle.prev(0) == 7);
static_assert(circle.cw_dist(6, 1) == 3 && circle.ccw_dist(6, 1) == 5);
static_assert(circle.dist(7, 3) == 4 && circle.dist(0, 0) == 0);
static_assert(circle.split(0, 0).empty() && circle.split(0, 8).size() == 1);
static_assert(circle.split(6, 2)[0] == std::pair(6, 8));
static_assert(circle.split(6, 2)[1] == std::pair(0, 2));
constexpr RingIndex big(LLONG_MAX);
static_assert(big[LLONG_MIN] == LLONG_MAX - 1);
static_assert(big.advance(LLONG_MAX - 1, LLONG_MAX - 1) == LLONG_MAX - 2);
static_assert(big.advance(1, LLONG_MIN) == 0);
static_assert(big.split_length(LLONG_MAX - 1, LLONG_MAX)[1].second == LLONG_MAX - 1);
static_assert(RingIndex(std::size_t(7))[-9] == 5);

void check() {
    std::mt19937 rng(182);
    for (int n = 1; n <= 24; ++n) {
        RingIndex ring(n);
        assert(ring.size() == n);
        for (int l = 0; l < n; ++l) {
            assert(ring.next(l) == (l + 1) % n);
            assert(ring.prev(l) == (l + n - 1) % n);
            for (int r = 0; r <= n; ++r) {
                int len = r == n ? n - l : (r - l + n) % n;
                if (r < n) {
                    assert(ring.cw_dist(l, r) == len);
                    assert(ring.ccw_dist(l, r) == (n - len) % n);
                    assert(ring.dist(l, r) == std::min(len, n - len));
                }
                std::vector<int> expected, actual;
                for (int j = 0; j < len; ++j) expected.push_back((l + j) % n);
                for (auto [a, b] : ring.split(l, r)) {
                    assert(0 <= a && a < b && b <= n);
                    for (int x = a; x < b; ++x) actual.push_back(x);
                }
                assert(actual == expected);
                for (int x = 0; x < n; ++x) {
                    bool inside = std::find(expected.begin(), expected.end(), x) != expected.end();
                    assert(ring.contains(l, r, x) == inside);
                }
            }
            for (int len = 0; len <= n; ++len) {
                int pos = 0;
                auto parts = ring.split_length(l, len);
                assert(parts.size() <= 2 && parts.empty() == (len == 0));
                for (auto [a, b] : parts) {
                    assert(0 <= a && a < b && b <= n);
                    for (int x = a; x < b; ++x) {
                        assert(x == (l + pos) % n);
                        ++pos;
                    }
                }
                assert(pos == len);
            }
            for (int t = 0; t < 80; ++t) {
                long long k = static_cast<long long>(rng()) - rng();
                assert(ring.advance(l, k) == ((l + k) % n + n) % n);
            }
        }
    }
}

}  // namespace

struct Compose : m1une::monoid::Affine<m1une::math::modint998244353> {
    static value_type op(const value_type& f, const value_type& g) {
        return Affine::op(g, f);
    }
};

int main() {
    check();
    m1une::utilities::FastInput in;
    m1une::utilities::FastOutput out;
    int q;
    if (!in.read(q)) return 0;
    RingIndex ring(q);
    m1une::ds::Segtree<Compose> seg(q);
    int length = 0;
    for (int i = 0; i < q; ++i) {
        int type;
        in.read(type);
        if (type <= 1) {
            Compose::value_type f;
            in.read(f);
            if (type == 0) ring.rotate(-1);
            seg.set(ring[type == 0 ? 0 : length], f);
            ++length;
        } else if (type <= 3) {
            if (type == 2) ring.rotate(1);
            --length;
        } else {
            m1une::math::modint998244353 x;
            in.read(x);
            for (auto [l, r] : ring.split_length(0, length)) {
                auto [a, b] = seg.prod(l, r);
                x = a * x + b;
            }
            out.println(x);
        }
    }
}
