#define PROBLEM "https://yukicoder.me/problems/no/2935"

#include "../../../ds/range_query/static_range_mex.hpp"
#include "../../../utilities/fast_io.hpp"

#include <algorithm>
#include <cassert>
#include <limits>
#include <random>
#include <vector>

using Mex = m1une::ds::StaticRangeMex;

void check() {
    assert(Mex().mex(0, 0) == 0);
    std::vector<unsigned long long> wide = {0, std::numeric_limits<unsigned long long>::max(), 1};
    assert(Mex(wide).mex(0, 3) == 2);
    std::mt19937 rng(42);
    for (int n = 0; n <= 65; ++n) {
        std::vector<int> a(n);
        for (int& x : a) x = int(rng() % 12) - 2;
        for (int k : {1, 2, 3, n + 1}) {
            Mex index(a, k);
            assert(index.size() == n && index.empty() == (n == 0));
            for (int l = 0; l <= n; ++l) {
                std::vector<int> freq(n + 1);
                for (int r = l; r <= n; ++r) {
                    if (l < r && 0 <= a[r - 1] && a[r - 1] < n) ++freq[a[r - 1]];
                    int x = 0;
                    while (freq[x] >= k) ++x;
                    assert(index.mex(l, r) == x);
                }
            }
        }
        for (int i = 0; i < n; ++i) a[i] = i;
        assert(Mex(a).mex(0, n) == n);
    }
}

int main() {
    check();
    m1une::utilities::FastInput input;
    m1une::utilities::FastOutput output;
    int n, q;
    if (!input.read(n)) return 0;
    std::vector<int> a(n);
    input.read(a);
    input.read(q);
    Mex first(a), second(a, 2), third(a, 3);
    int answer = 0;
    while (q--) {
        int l, r;
        input.read(l, r);
        l = (l ^ answer) - 1;
        r ^= answer;
        // Give the i-th copy of each value to group i. Groups without
        // a zero still need a filler, taken from a prefix end if necessary.
        int x = first.mex(l, r), y = second.mex(l, r), z = third.mex(l, r);
        int fillers = (x == 0) + (y == 0) + (z == 0);
        answer = std::min(x + y + z, r - l - fillers);
        output.println(answer);
    }
}
