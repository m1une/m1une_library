#ifndef M1UNE_STRING_PALINDROME_PARTITION_HPP
#define M1UNE_STRING_PALINDROME_PARTITION_HPP 1

#include <algorithm>
#include <utility>
#include <vector>

#include "eertree.hpp"

namespace m1une::string {

namespace detail {

template <int A, int F>
std::vector<int> partition_rows(const Eertree<A, F>& tree, std::vector<int>* previous) {
    const int n = tree.text_length();
    std::vector<int> dp(n + 1), best(tree.node_count());
    if (previous) previous->resize(n + 1);
    for (int i = 1; i <= n; ++i) {
        dp[i] = i + 1;
        int v = tree.longest_suffix_node(i);
        while (tree.node(v).length > 0) {
            const auto& node = tree.node(v);
            int next = node.series_link, link = node.suffix_link;
            // The shortest member has length len[next] + diff. The remaining
            // cuts are exactly those cached for link at prefix i - diff.
            int j = i - tree.node(next).length - node.diff;
            if (node.diff == tree.node(link).diff && dp[best[link]] < dp[j]) j = best[link];
            best[v] = j;
            if (dp[j] + 1 < dp[i]) {
                dp[i] = dp[j] + 1;
                if (previous) (*previous)[i] = j;
            }
            v = next;
        }
    }
    return dp;
}

}  // namespace detail

template <int A, int F>
std::vector<int> minimum_palindrome_partition_dp(const Eertree<A, F>& tree) {
    return detail::partition_rows(tree, nullptr);
}

template <int A = 26, int F = 'a', class Sequence>
std::vector<int> minimum_palindrome_partition_dp(const Sequence& text) {
    return minimum_palindrome_partition_dp(Eertree<A, F>(text));
}

template <int A, int F>
int minimum_palindrome_partition_count(const Eertree<A, F>& tree) {
    return minimum_palindrome_partition_dp(tree).back();
}

template <int A = 26, int F = 'a', class Sequence>
int minimum_palindrome_partition_count(const Sequence& text) {
    return minimum_palindrome_partition_dp<A, F>(text).back();
}

template <int A, int F>
std::vector<std::pair<int, int>> minimum_palindrome_partition(const Eertree<A, F>& tree) {
    std::vector<int> previous;
    detail::partition_rows(tree, &previous);
    std::vector<std::pair<int, int>> parts;
    for (int i = tree.text_length(); i > 0; i = previous[i]) parts.emplace_back(previous[i], i);
    std::reverse(parts.begin(), parts.end());
    return parts;
}

template <int A = 26, int F = 'a', class Sequence>
std::vector<std::pair<int, int>> minimum_palindrome_partition(const Sequence& text) {
    return minimum_palindrome_partition(Eertree<A, F>(text));
}

}  // namespace m1une::string

#endif  // M1UNE_STRING_PALINDROME_PARTITION_HPP
