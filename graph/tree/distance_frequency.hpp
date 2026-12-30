#ifndef M1UNE_TREE_DISTANCE_FREQUENCY_HPP
#define M1UNE_TREE_DISTANCE_FREQUENCY_HPP 1

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <utility>
#include <vector>

#include "../../math/fps/convolution.hpp"
#include "../../math/modint.hpp"
#include "vertex_ranking.hpp"

namespace m1une {
namespace tree {

namespace distance_frequency_detail {

template <class Mint, class T>
std::vector<Mint> count_ordered_pairs(
    const m1une::graph::Graph<T>& tree,
    const std::vector<int>& label
) {
    const int size = tree.size();
    std::vector<Mint> count(static_cast<std::size_t>(size));
    std::vector<Mint> histogram, longest, total;
    std::vector<std::pair<int, int>> stack;
    std::vector<int> parent(std::size_t(size), -1);

    for (int center = 0; center < size; ++center) {
        longest.clear();
        total.assign(1, Mint(1));
        for (const auto& edge : tree[center]) {
            if (!edge.alive || label[edge.to] >= label[center]) continue;

            histogram.clear();
            stack.clear();
            stack.emplace_back(edge.to, 1);
            parent[std::size_t(edge.to)] = center;
            while (!stack.empty()) {
                const auto [vertex, distance] = stack.back();
                stack.pop_back();
                if (int(histogram.size()) <= distance) {
                    histogram.resize(std::size_t(distance + 1));
                }
                histogram[std::size_t(distance)] += Mint(1);

                for (const auto& next : tree[vertex]) {
                    if (!next.alive || label[next.to] >= label[center]) continue;
                    if (next.to == parent[std::size_t(vertex)]) continue;
                    parent[std::size_t(next.to)] = vertex;
                    stack.emplace_back(next.to, distance + 1);
                }
            }

            // Keep one longest branch out of the sum to avoid squaring it.
            if (longest.size() < histogram.size()) longest.swap(histogram);
            if (histogram.empty()) continue;
            if (total.size() < histogram.size()) {
                total.resize(histogram.size());
            }
            for (std::size_t distance = 0; distance < histogram.size(); distance++) {
                total[distance] += histogram[distance];
            }

            const std::vector<Mint> within_component =
                m1une::fps::convolution(histogram, histogram);
            const std::size_t limit = std::min(count.size(), within_component.size());
            for (std::size_t distance = 0; distance < limit; distance++) {
                count[distance] -= within_component[distance];
            }
        }

        // For the remaining sum T (including the center) and longest branch B,
        // (T+B)^2 - B^2 = T*(T+2B). This also handles a long one-sided path.
        if (longest.empty()) {
            count[0] += Mint(1);
            continue;
        }
        for (auto& x : longest) x += x;
        for (std::size_t i = 0; i < total.size(); ++i) longest[i] += total[i];
        const std::vector<Mint> through_center =
            m1une::fps::convolution(total, longest);
        const std::size_t limit = std::min(count.size(), through_center.size());
        for (std::size_t distance = 0; distance < limit; distance++) {
            count[distance] += through_center[distance];
        }
    }
    return count;
}

inline std::uint64_t combine_residues(std::uint32_t first, std::uint32_t second) {
    using First = m1une::math::ModInt<998244353>;
    using Second = m1une::math::ModInt<924844033>;
    static const std::uint64_t inverse = Second(First::mod()).inv().val();
    const std::uint64_t offset =
        (std::uint64_t(second) + Second::mod() - first % Second::mod()) %
        Second::mod();
    const std::uint64_t multiplier = offset * inverse % Second::mod();
    return std::uint64_t(first) + std::uint64_t(First::mod()) * multiplier;
}

}  // namespace distance_frequency_detail

template <class T>
std::vector<long long> tree_distance_frequency(
    const m1une::graph::Graph<T>& tree
) {
    const int size = tree.size();
#ifndef NDEBUG
    int active = 0;
    for (int i = 0; i < tree.edge_count(); ++i) active += tree.is_edge_alive(i);
    assert(active == std::max(0, size - 1));
#endif
    if (size == 0) return {};

    const auto label = subtree_xor_labels(tree);

    using First = m1une::math::ModInt<998244353>;
    using Second = m1une::math::ModInt<924844033>;
    assert(
        std::uint64_t(size) * std::uint64_t(size - 1) <
        std::uint64_t(First::mod()) * Second::mod()
    );
    const std::vector<First> first =
        distance_frequency_detail::count_ordered_pairs<First>(
            tree,
            label
        );
    const std::vector<Second> second =
        distance_frequency_detail::count_ordered_pairs<Second>(
            tree,
            label
        );

    std::vector<long long> result(static_cast<std::size_t>(size));
    result[0] = size;
    for (int distance = 1; distance < size; distance++) {
        const std::uint64_t ordered =
            distance_frequency_detail::combine_residues(
                first[std::size_t(distance)].val(),
                second[std::size_t(distance)].val()
            );
        assert((ordered & 1) == 0);
        result[std::size_t(distance)] = static_cast<long long>(ordered / 2);
    }
    return result;
}

}  // namespace tree
}  // namespace m1une

#endif  // M1UNE_TREE_DISTANCE_FREQUENCY_HPP
