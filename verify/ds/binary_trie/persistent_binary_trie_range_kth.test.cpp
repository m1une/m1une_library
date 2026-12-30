#define PROBLEM "https://judge.yosupo.jp/problem/range_kth_smallest"

#include "../../../ds/binary_trie/persistent_binary_trie.hpp"
#include "../../../utilities/fast_io.hpp"

#include <vector>

int main() {
    m1une::utilities::FastInput in;
    m1une::utilities::FastOutput out;
    int n, q;
    in >> n >> q;
    std::vector<unsigned> values(n);
    in.read(values);
    const m1une::ds::PersistentBinaryTrie<unsigned, 30> trie(values);
    while (q--) {
        int l, r, k;
        in >> l >> r >> k;
        out.println(trie.kth(l, r, k));
    }
}
