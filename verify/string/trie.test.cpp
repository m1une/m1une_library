#define PROBLEM "https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=ALDS1_4_C"

#include "../../string/trie.hpp"

#include <algorithm>
#include <cassert>
#include <cstdint>
#include "../../utilities/fast_io.hpp"
#include <map>
#include <string>
#include <vector>

namespace {

void test_features() {
    using Trie = m1une::string::Trie<>;
    Trie trie;
    assert(trie.empty());
    assert(trie.node_count() == 1);
    trie.reserve(128);

    const auto empty_node = trie.insert(std::string());
    const auto app_node = trie.insert(std::string("app"), 2);
    trie.insert(std::string("apple"));
    trie.insert(std::string("apt"));

    assert(empty_node == trie.root());
    assert(app_node == trie.find(std::string("app")));
    assert(trie.find(std::string("absent")) == Trie::null_node);
    const auto ap_node = trie.find(std::string("ap"));
    assert(ap_node != Trie::null_node);
    assert(trie.node(trie.root()).subtree_count == 5);
    assert(trie.node(app_node).terminal_count == 2);
    assert(trie.node(ap_node).terminal_count == 0);
    assert(trie.node(ap_node).subtree_count == 4);
    const auto a_node = trie.node(trie.root()).child[0];
    assert(a_node != Trie::null_node);
    assert(trie.node(a_node).subtree_count == 4);
    assert(trie.size() == 5);
    assert(trie.distinct_size() == 4);
    assert(trie.count(std::string("app")) == 2);
    assert(trie.prefix_count(std::string("ap")) == 4);
    assert(trie.prefix_count(std::string()) == 5);
    assert(trie.starts_with(std::string("appl")));
    assert(!trie.starts_with(std::string("b")));
    assert(trie.longest_prefix(std::string("apples")) == 5);
    assert(trie.longest_prefix(std::string("banana")) == 0);

    std::vector<std::pair<int, int>> prefixes;
    trie.for_each_prefix(std::string("applepie"), [&prefixes](int length, int count) {
        prefixes.emplace_back(length, count);
    });
    std::vector<std::pair<int, int>> expected;
    expected.emplace_back(0, 1);
    expected.emplace_back(3, 2);
    expected.emplace_back(5, 1);
    assert(prefixes == expected);

    assert(trie.erase_one(std::string("app")));
    assert(trie.count(std::string("app")) == 1);
    assert(trie.erase_all(std::string("app")) == 1);
    assert(!trie.contains(std::string("app")));
    assert(!trie.erase(std::string("app")));
    assert(trie.distinct_size() == 3);

    m1une::string::Trie<10, '0'> digits;
    digits.insert(std::string("012"));
    assert(digits.contains(std::string("012")));
}

void test_node_reuse() {
    m1une::string::Trie<> trie;
    const int prefix = trie.insert("a");
    trie.insert("abc", 2);
    assert(trie.erase("abc"));
    assert(trie.count(std::string("abc")) == 1);
    assert(trie.erase_all("abc") == 1);
    assert(trie.find("ab") == trie.null_node);
    assert(trie.find("a") == prefix);
    auto copy = trie;
    for (const char c : std::string("bcdef")) {
        const char key[] = {'a', c, c};
        trie.insert(key);
        assert(trie.prefix_count("a") == 2);
        assert(trie.node_count() == 4);
        assert(trie.erase(key));
    }
    copy.insert("axy");
    assert(copy.node_count() == 4 && !trie.contains("axy"));
    trie.clear();
    assert(trie.insert("") == trie.root());
    assert(trie.erase(""));
    trie.insert("xyz");
    assert(trie.node_count() == 4);

    m1une::string::Trie<26, 'a', false> stable;
    const int id = stable.insert("abc");
    assert(stable.erase("abc"));
    assert(stable.node(id).subtree_count == 0);
    stable.insert("xyz");
    assert(stable.insert("abc") == id);
}

void test_randomized() {
    std::uint64_t state = 37;
    auto random = [&state]() {
        state ^= state << 7;
        state ^= state >> 9;
        return state;
    };

    m1une::string::Trie<4, 'a'> trie;
    std::map<std::string, int> expected;

    for (int step = 0; step < 10000; step++) {
        int length = int(random() % 9);
        std::string word(length, 'a');
        for (char& character : word) character = char('a' + random() % 4);
        int type = int(random() % 6);

        if (type == 0) {
            int multiplicity = int(random() % 3) + 1;
            trie.insert(word, multiplicity);
            expected[word] += multiplicity;
        } else if (type == 1) {
            [[maybe_unused]] bool erased = trie.erase_one(word);
            bool expected_erased = expected[word] != 0;
            assert(erased == expected_erased);
            if (expected_erased) expected[word]--;
        } else if (type == 2) {
            [[maybe_unused]] int erased = trie.erase_all(word);
            assert(erased == expected[word]);
            expected[word] = 0;
        } else {
            assert(trie.count(word) == expected[word]);
            [[maybe_unused]] int prefix_count = 0;
            for (const auto& entry : expected) {
                if (
                    entry.first.size() >= word.size() &&
                    entry.first.compare(0, word.size(), word) == 0
                ) {
                    prefix_count += entry.second;
                }
            }
            assert(trie.prefix_count(word) == prefix_count);

            int longest = -1;
            for (const auto& entry : expected) {
                if (
                    entry.second != 0 &&
                    entry.first.size() <= word.size() &&
                    word.compare(0, entry.first.size(), entry.first) == 0
                ) {
                    longest = std::max(longest, int(entry.first.size()));
                }
            }
            assert(trie.longest_prefix(word) == longest);
        }

        [[maybe_unused]] int size = 0;
        [[maybe_unused]] int distinct = 0;
        for (const auto& entry : expected) {
            size += entry.second;
            if (entry.second != 0) distinct++;
        }
        assert(trie.size() == size);
        assert(trie.distinct_size() == distinct);
    }

    trie.clear();
    assert(trie.empty());
    assert(trie.distinct_size() == 0);
    assert(trie.node_count() == 1);
}

}  // namespace

int main() {
    m1une::utilities::FastInput fast_input;
    m1une::utilities::FastOutput fast_output;

    test_features();
    test_node_reuse();
    test_randomized();

    int q;
    fast_input >> q;
    m1une::string::Trie<26, 'A'> trie;
    while (q--) {
        std::string command;
        std::string word;
        fast_input >> command >> word;
        if (command == "insert") {
            trie.insert(word);
        } else {
            fast_output << (trie.contains(word) ? "yes" : "no") << '\n';
        }
    }
}
