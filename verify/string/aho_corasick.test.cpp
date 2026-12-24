#define PROBLEM "https://judge.yosupo.jp/problem/aho_corasick"

#include "../../string/aho_corasick.hpp"
#include "../../string/aho_corasick_weights.hpp"
#include <limits>

#include <algorithm>
#include <cassert>
#include <cstdint>
#include "../../utilities/fast_io.hpp"
#include <string>
#include <tuple>
#include <vector>

namespace {

void check(
    const std::vector<std::string>& patterns,
    const std::string& text
) {
    m1une::string::AhoCorasick<4, 'a'> automaton;
    std::size_t total_length = 1;
    for (const std::string& pattern : patterns) {
        total_length += pattern.size();
    }
    automaton.reserve(total_length);
    for (int id = 0; id < int(patterns.size()); ++id) {
        [[maybe_unused]] int inserted = automaton.insert(patterns[id]);
        assert(inserted == id);
        assert(automaton.pattern_length(id) == int(patterns[id].size()));
    }
    automaton.build();
    assert(automaton.built());
    m1une::string::AhoCorasickWeights<> weights(automaton);
    std::vector<long long> value(patterns.size());
    int state = automaton.root();
    for (int i = 0; i <= int(text.size()); ++i) {
        if (i) state = automaton.transition(state, text[i - 1]);
        if (!patterns.empty()) {
            int id = (3 * i + i / 2) % int(patterns.size());
            assert(weights.get(id) == value[id]);
            value[id] = (i % 4 == 0 ? 0 : i % 11 - 5);
            weights.set(id, value[id]);
        }
        long long sum = 0;
        for (int id = 0; id < int(patterns.size()); ++id) {
            int len = int(patterns[id].size());
            if (i >= len && text.compare(i - len, len, patterns[id]) == 0) sum += value[id];
        }
        assert(weights.sum(state) == sum);
    }
    assert(automaton.pattern_count() == int(patterns.size()));
    assert(automaton.nodes().size() == automaton.node_count());
    assert(automaton.bfs_order().size() == automaton.node_count());
    assert(automaton.bfs_order().front() == automaton.root());

    std::vector<int> failure_parent_count(automaton.node_count(), 0);
    for (const auto& node : automaton.nodes()) {
        for (int child : node.failure_children) {
            failure_parent_count[child]++;
        }
    }
    for (int node = 1; node < int(automaton.node_count()); ++node) {
        assert(failure_parent_count[node] == 1);
        assert(
            automaton.node(automaton.node(node).failure).depth
            < automaton.node(node).depth
        );
        assert(
            std::find(
                automaton.node(automaton.node(node).parent).children.begin(),
                automaton.node(automaton.node(node).parent).children.end(),
                node
            ) != automaton.node(automaton.node(node).parent).children.end()
        );
        assert(
            automaton.node(automaton.node(node).parent)
                .next[automaton.node(node).parent_symbol]
            == node
        );
    }
    for (int id = 0; id < int(patterns.size()); ++id) {
        [[maybe_unused]] int terminal = automaton.pattern_node(id);
        assert(automaton.node(terminal).depth == int(patterns[id].size()));
        assert(
            std::find(
                automaton.node(terminal).pattern_ids.begin(),
                automaton.node(terminal).pattern_ids.end(),
                id
            ) != automaton.node(terminal).pattern_ids.end()
        );
    }

    std::vector<std::tuple<int, int>> actual;
    automaton.match(text, [&actual](int end, int pattern_id) {
        actual.emplace_back(end, pattern_id);
    });
    std::sort(actual.begin(), actual.end());

    std::vector<std::tuple<int, int>> expected;
    std::vector<long long> expected_count(patterns.size(), 0);
    for (int end = 0; end <= int(text.size()); ++end) {
        for (int id = 0; id < int(patterns.size()); ++id) {
            int length = int(patterns[id].size());
            if (
                length <= end &&
                text.compare(end - length, length, patterns[id]) == 0
            ) {
                expected.emplace_back(end, id);
                expected_count[id]++;
            }
        }
    }
    std::sort(expected.begin(), expected.end());
    assert(actual == expected);
    assert(automaton.count_occurrences(text) == expected_count);
}

void test_fixed() {
    m1une::string::AhoCorasick<> original;
    original.insert("");
    original.insert("ab");
    original.insert("ab");
    original.build();
    auto copy = original;
    original.clear();
    original.build();
    assert(original.count_occurrences("ab").empty());
    assert(copy.count_occurrences("abab") == std::vector<long long>({5, 2, 2}));
    const auto ids = copy.node(copy.pattern_node(1)).pattern_ids;
    assert(ids.size() == 2 && ids[0] == 1 && ids[1] == 2);
    assert(copy.node(copy.root()).children.size() == 1);

    check({}, "abacaba");
    check({""}, "");
    check({"", "", "a", "a", "aa", "ba"}, "aaaaba");

    m1une::string::AhoCorasick<10, '0'> digits;
    [[maybe_unused]] int first = digits.insert(std::string("12"));
    [[maybe_unused]] int second = digits.insert(std::string("2"));
    digits.build();
    auto count = digits.count_occurrences(std::string("1212"));
    assert(count[first] == 2);
    assert(count[second] == 2);

    digits.clear();
    assert(!digits.built());
    assert(digits.pattern_count() == 0);
    assert(digits.node_count() == 1);
}

void test_randomized() {
    std::uint64_t state = 313;
    auto random = [&state]() {
        state ^= state << 7;
        state ^= state >> 9;
        return state;
    };

    for (int trial = 0; trial < 4000; ++trial) {
        int pattern_count = int(random() % 15);
        std::vector<std::string> patterns;
        for (int id = 0; id < pattern_count; ++id) {
            int length = int(random() % 8);
            std::string pattern(length, 'a');
            for (char& symbol : pattern) {
                symbol = char('a' + random() % 4);
            }
            patterns.push_back(std::move(pattern));
        }

        int text_length = int(random() % 35);
        std::string text(text_length, 'a');
        for (char& symbol : text) {
            symbol = char('a' + random() % 4);
        }
        check(patterns, text);
    }
}

}  // namespace

int main() {
    m1une::utilities::FastInput fast_input;
    m1une::utilities::FastOutput fast_output;

    test_fixed();
    test_randomized();
    int n;
    fast_input >> n;
    m1une::string::AhoCorasick<> automaton;
    for (int i = 0; i < n; i++) {
        std::string pattern;
        fast_input >> pattern;
        automaton.insert(pattern);
    }
    automaton.build();

#ifndef NDEBUG
    m1une::string::AhoCorasickWeights<> active(automaton);
    if (n) {
        active.set(0, std::numeric_limits<long long>::min());
        assert(active.sum(automaton.pattern_node(0)) == std::numeric_limits<long long>::min());
    }
    for (int i = 0; i < n; ++i) active.set(i, 1);
    std::vector<int> expected(automaton.node_count());
    for (int v : automaton.bfs_order()) {
        const auto& node = automaton.node(v);
        expected[v] = expected[node.failure] + int(node.pattern_ids.size());
        assert(active.sum(v) == expected[v]);
    }
#endif
    int node_count = int(automaton.node_count());
    fast_output << node_count << '\n';
    for (int id = 1; id < node_count; id++) {
        const auto& node = automaton.node(id);
        fast_output << node.parent << ' ' << node.failure << '\n';
    }
    for (int i = 0; i < n; i++) {
        if (i) fast_output << ' ';
        fast_output << automaton.pattern_node(i);
    }
    fast_output << '\n';
}
