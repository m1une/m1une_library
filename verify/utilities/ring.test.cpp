#define PROBLEM "https://judge.yosupo.jp/problem/deque"

#include "../../utilities/ring.hpp"
#include "../../utilities/fast_io.hpp"

#include <algorithm>
#include <cassert>
#include <climits>
#include <iterator>
#include <numeric>
#include <random>
#include <ranges>
#include <string>
#include <utility>
#include <vector>

using m1une::utilities::Ring;

namespace {

static_assert(std::ranges::random_access_range<Ring<int>>);
static_assert(std::ranges::random_access_range<const Ring<int>>);
static_assert(!std::ranges::contiguous_range<Ring<int>>);

void check() {
    Ring<int> empty;
    empty.rotate(LLONG_MIN);
    assert(empty.empty() && empty.begin() == empty.end());
    Ring words = {std::string("abc"), std::string("de")};
    words.rotate(1);
    assert(words.begin()->size() == 2 && words[-1] == "abc");
    Ring flags(std::vector<bool>(5));
    flags[-1] = true;
    flags.rotate(-1);
    assert(std::as_const(flags).front());
    Ring a = {1, 2, 3, 4, 5};
    const int* old_front = &a.front();
    a.rotate(LLONG_MAX);
    assert(&a[3] == old_front && a.front() == 3);
    a.rotate(LLONG_MIN);
    assert(a.front() == 5 && a.back() == 4);
    assert(a.cbegin() == a.begin() && a.cend() - a.begin() == a.size());
    assert(a.next(4) == 0 && a.prev(0) == 4 && a.advance(2, -9) == 3);
    assert(a.cw_dist(4, 1) == 2 && a.ccw_dist(4, 1) == 3 && a.dist(1, 4) == 2);
    assert(a.contains(4, 1, 0) && !a.contains(4, 1, 1));
    a.push_back(a.front());
    assert(a.back() == 5);
    a.rotate(-2);
    a.resize(9, a[0]);
    assert(a[8] == 4 && a[0] == 4);
    a.clear();
    assert(a.empty());
    std::mt19937 rng(168);
    for (int n = 1; n <= 17; ++n) {
        std::vector<int> original(n);
        std::iota(original.begin(), original.end(), 0);
        Ring ring(original);
        for (int head = 0; head < n; ++head, ring.rotate(1)) {
            auto idx = ring.indices();
            for (int l = 0; l < n; ++l) {
                assert(ring.index(l) == (head + l) % n && ring[l] == idx[l]);
                for (int len = 0; len <= n; ++len) {
                    int used = 0;
                    auto parts = len == n ? ring.split_length(l, n) : ring.split(l, (l + len) % n);
                    for (auto [s, t] : parts) {
                        for (int i = s; i < t; ++i) {
                            assert(original[i] == ring[l + used]);
                            ++used;
                        }
                    }
                    assert(used == len);
                }
            }
        }
        for (int trial = 0; trial < 140; ++trial) {
            int len = int(original.size());
            int k = int(rng() % 301) - 150;
            switch (rng() % 7) {
                case 0:
                    ring.push_back(k);
                    original.push_back(k);
                    break;
                case 1:
                    if (len > 1) {
                        ring.pop_back();
                        original.pop_back();
                    }
                    break;
                case 2:
                    std::ranges::sort(ring);
                    std::ranges::sort(original);
                    break;
                case 3:
                    std::reverse(ring.begin(), ring.end());
                    std::reverse(original.begin(), original.end());
                    break;
                case 4:
                    ring[k] = trial;
                    original[(k % len + len) % len] = trial;
                    break;
                default:
                    ring.rotate(k);
                    std::rotate(original.begin(), original.begin() + (k % len + len) % len, original.end());
            }
            const auto& view = ring;
            assert(view.to_vector() == original);
            assert(std::equal(view.rbegin(), view.rend(), original.rbegin()));
            assert(view.front() == original.front() && view.back() == original.back());
        }
    }
}

}  // namespace

int main() {
    check();
    m1une::utilities::FastInput in;
    m1une::utilities::FastOutput out;
    int q;
    if (!in.read(q)) return 0;
    Ring<int> ring(q);
    int length = 0;
    for (int i = 0; i < q; ++i) {
        int type;
        in.read(type);
        if (type == 0) {
            ring.rotate(-1);
            in.read(ring[0]);
            ++length;
        } else if (type == 1) {
            in.read(ring[length++]);
        } else if (type == 2) {
            ring.rotate(1);
            --length;
        } else if (type == 3) {
            --length;
        } else {
            int index;
            in.read(index);
            out.println(ring[index]);
        }
    }
}
