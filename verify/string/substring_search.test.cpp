#define PROBLEM "https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=ALDS1_14_D"

#include "../../string/substring_search.hpp"
#include "../../utilities/fast_io.hpp"

#include <algorithm>
#include <cassert>
#include <random>
#include <string>
#include <vector>

using m1une::string::SubstringSearch;

template <class Sequence>
void check(const Sequence& s, const Sequence& p) {
    SubstringSearch index(s);
    const int n = int(s.size()), m = int(p.size());
    const auto& sa = index.lce().suffix_array();
    int lo = 0, hi = 0;
    for (int pos : sa) {
        Sequence prefix(s.begin() + pos, s.begin() + std::min(n, pos + m));
        lo += prefix < p;
        hi += prefix <= p;
    }
    assert(index.equal_range(p) == std::make_pair(lo, hi));
    assert(index.count_occurrences(p) == hi - lo + int(!m));
    for (int l = 0; l <= n; ++l) for (int r = l; r <= n; ++r) {
        std::vector<int> hits;
        for (int i = l; i + m <= r; ++i) {
            if (std::equal(p.begin(), p.end(), s.begin() + i)) hits.push_back(i);
        }
        assert(index.count_occurrences(p, l, r) == int(hits.size()));
        assert(index.first_occurrence(p, l, r) == (hits.empty() ? -1 : hits.front()));
        for (int k = 0; k < int(hits.size()); ++k) {
            assert(index.kth_occurrence(p, l, r, k) == hits[k]);
        }
        assert(index.kth_occurrence(p, l, r, int(hits.size())) == -1);
    }
}

void test_search() {
    SubstringSearch banana("banana");
    assert(banana.first_occurrence("ana", 2, 6) == 3);
    assert(banana.count_occurrences("ana", 1, 5) == 1);
    assert(banana.count_occurrences("") == 7);
    SubstringSearch bytes(std::string("a\0b\xff", 4));
    assert(bytes.count_occurrences("\0b") == 1);
    assert(bytes.first_occurrence("\xff", 0, 4) == 3);
    std::string alphabet;
    for (int i = 0; i < 256; ++i) alphabet += char(i);
    SubstringSearch all_bytes(alphabet + alphabet);
    for (int i = 0; i < 256; ++i) {
        std::vector<unsigned char> p{static_cast<unsigned char>(i)};
        assert(all_bytes.count_occurrences(p, 0, 512) == 2);
        assert(all_bytes.first_occurrence(p, 1, 512) == (i == 0 ? 256 : i));
        assert(all_bytes.equal_range(p) == all_bytes.equal_range(std::string(1, char(i))));
        assert(all_bytes.count_occurrences(std::vector<int>{i}) == 2);
    }
    assert(all_bytes.equal_range(std::vector<int>{-1}) == std::make_pair(0, 0));
    assert(all_bytes.equal_range(std::vector<int>{256}) == std::make_pair(512, 512));
    assert(all_bytes.first_occurrence(std::vector<int>{254, 255, 0}, 0, 512) == 254);
    std::mt19937 rng(184);
    for (int t = 0; t < 400; ++t) {
        std::vector<int> s(rng() % 16), p(rng() % 7);
        for (int& x : s) x = int(rng() % 4) - 2;
        for (int& x : p) x = int(rng() % 4) - 2;
        if (t % 2 && p.size() <= s.size()) {
            std::copy_n(s.begin() + rng() % (s.size() - p.size() + 1), p.size(), p.begin());
        }
        check(s, p);
        check(std::string(s.begin(), s.end()), std::string(p.begin(), p.end()));
    }
    SubstringSearch repeated(std::string(100000, 'a'));
    assert(repeated.count_occurrences(std::string(40000, 'a')) == 60001);
}

int main() {
    test_search();
    m1une::utilities::FastInput in;
    m1une::utilities::FastOutput out;
    std::string s, pattern;
    int q;
    in >> s >> q;
    const SubstringSearch index(std::move(s));
    while (q--) {
        in >> pattern;
        out << int(index.first_occurrence(pattern, 0, index.size()) != -1) << '\n';
    }
}
