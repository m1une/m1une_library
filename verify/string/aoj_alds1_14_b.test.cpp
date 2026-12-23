#define PROBLEM "https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=ALDS1_14_B"

#include "../../string/rolling_hash.hpp"
#include "../../utilities/fast_io.hpp"
#include "../../monoid/rolling_hash.hpp"
#include "../../string/trie.hpp"
#include <cassert>
#include <string>
#include <vector>

using RH = m1une::string::RollingHash<10007, 2305843009213693951LL>;

void test_bytes() {
    using M = m1une::monoid::RollingHash<>;
    assert(RH().get(0, 0) == 0);
    std::string bytes;
    for (int i = 0; i < 256; ++i) bytes += char(i);
    RH rh(bytes);
    auto state = M::id();
    for (int i = 0; i < 256; ++i) {
        const auto one = M::make(bytes[i]);
        assert(one.first == i && rh.get(i, i + 1) == i);
        assert(RH::compute_hash(bytes.substr(i, 1)) == i);
        state = M::op(state, one);
        assert(state.first == rh.get(0, i + 1));
        assert(rh.concat(0, i, i, i + 1) == state.first);
        if (i) assert(rh.compare(i - 1, i, i, i + 1) < 0);
    }
    assert(RH::compute_hash(bytes) == state.first);
    assert(M::make(-1).first == -1);
    m1une::string::Trie<256, 0> trie;
    trie.insert(bytes);
    assert(trie.count(std::vector<unsigned char>(bytes.begin(), bytes.end())) == 1);
    m1une::string::Trie<3, -1> signed_trie;
    signed_trie.insert(std::vector<int>{-1, 0, 1});
    assert(signed_trie.count(std::vector<signed char>{-1, 0, 1}) == 1);
}

int main() {
    test_bytes();
    m1une::utilities::FastInput fast_input;
    m1une::utilities::FastOutput fast_output;

    std::string T, P;
    fast_input >> T >> P;

    if (T.size() < P.size()) return 0;

    RH rh(T);

    long long p_hash = RH::compute_hash(P);

    int n = T.size(), m = P.size();
    for (int i = 0; i <= n - m; ++i) {
        if (rh.get(i, i + m) == p_hash) {
            fast_output << i << "\n";
        }
    }

    return 0;
}
