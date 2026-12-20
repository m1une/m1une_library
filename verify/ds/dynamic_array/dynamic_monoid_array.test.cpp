#define PROBLEM "https://onlinejudge.u-aizu.ac.jp/problems/DSL_2_B"

#include "../../../utilities/fast_io.hpp"

#include <bits/stdc++.h>
using namespace std;

#include "../../../ds/dynamic_array/dynamic_monoid_array.hpp"
#include "../../../monoid/add.hpp"

struct Concat {
    using value_type = std::string;
    static value_type id() { return {}; }
    static value_type op(const value_type& a, const value_type& b) { return a + b; }
};

int main() {
    {
        m1une::ds::DynamicMonoidArray<Concat> words({"a", "b", "c", "d", "e"});
        words.reverse(1, 5);
        words.reverse();
        const auto& view = words;
        const std::string expected = "bcdea";
        for (int l = 0; l <= 5; ++l) {
            for (int r = l; r <= 5; ++r) {
                assert(view.prod(l, r) == expected.substr(l, r - l));
            }
        }
        assert(view.all_prod() == expected);
    }

    m1une::utilities::FastInput fast_input;
    m1une::utilities::FastOutput fast_output;

    int n, q;
    fast_input >> n >> q;
    using Monoid = m1une::monoid::Add<int>;
    using Array = m1une::ds::DynamicMonoidArray<Monoid>;
    Array a(n);
    while (q--) {
        int com, x, y;
        fast_input >> com >> x >> y;
        if (com == 0) {
            --x;
            a.set(x, a.get(x) + y);
        } else {
            --x;
            fast_output << a.prod(x, y) << '\n';
        }
    }
}
