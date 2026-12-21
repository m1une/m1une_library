#ifndef M1UNE_DS_WAVELET_MATRIX_OFFLINE_POINT_UPDATE_WAVELET_MATRIX_SUM_HPP
#define M1UNE_DS_WAVELET_MATRIX_OFFLINE_POINT_UPDATE_WAVELET_MATRIX_SUM_HPP 1

#include <algorithm>
#include <bit>
#include <cassert>
#include <concepts>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <type_traits>
#include <utility>
#include <vector>

#ifdef M1UNE_OFFLINE_POINT_UPDATE_WAVELET_MATRIX_SUM_PROFILE
#include <chrono>
#endif

#include "../detail/wavelet_matrix_bit_vector.hpp"

namespace m1une {
namespace ds {

namespace offline_point_update_wavelet_matrix_sum_detail {

#ifdef M1UNE_OFFLINE_POINT_UPDATE_WAVELET_MATRIX_SUM_PROFILE
struct ConstructionProfile {
    std::int64_t registration_nanoseconds = 0;
    std::int64_t flatten_nanoseconds = 0;
    std::int64_t handle_nanoseconds = 0;
    std::int64_t initialization_nanoseconds = 0;
};

inline ConstructionProfile construction_profile;

inline ConstructionProfile get_construction_profile() {
    return construction_profile;
}
#endif

}  // namespace offline_point_update_wavelet_matrix_sum_detail

// Fixed-length point updates and range order statistics with offline keys.
template <class T, class Sum = std::conditional_t<
                       std::is_integral_v<T> && (sizeof(T) <= 4), long long, T>>
class OfflinePointUpdateWaveletMatrixSum {
   private:
    // Unsigned arithmetic avoids signed overflow in transient BIT sums,
    // e.g. when replacing LLONG_MIN. Returned results must fit Sum.
    using Acc =
        typename std::conditional_t<std::is_integral_v<Sum> && std::is_signed_v<Sum>,
                                    std::make_unsigned<Sum>,
                                    std::type_identity<Sum>>::type;

    static bool equiv(const T& x, const T& y) {
        return !(x < y) && !(y < x);
    }

    static bool unchanged(const Acc& x, const Acc& y) {
        if constexpr (requires { bool(x == y); }) return bool(x == y);
        return false;
    }

    struct Aggregate {
        int count = 0;
        Acc sum{};
    };
    struct Level {
        detail::WaveletMatrixBitVector routing;
        std::vector<int> count;
        std::vector<Acc> sum;
        // Natural key prefix -> physical block in bit-reversed WM order.
        struct Block {
            int start = 0, length = 0;
        };
        std::vector<Block> blocks;
        int mid = 0;

        explicit Level(int m)
            : routing(m), count(std::size_t(m) + 1), sum(count.size()) {}
        int map(int i, bool bit) const {
            int r = routing.rank1(i);
            return bit ? mid + r : i - r;
        }

        void build() {
            routing.build();
            for (auto [start, length] : blocks)
                for (int i = 1; i < length; ++i) {
                    if ((i & -i) <= length - i) {
                        int j = i + (i & -i);
                        count[start + j] += count[start + i];
                        sum[start + j] = sum[start + j] + sum[start + i];
                    }
                }
        }

        // Sorted Fenwick paths. Advance the smaller index until both meet or exit.
        void move_in_block(int i, int j, Acc old, Acc now, int key, bool same_weight) {
            auto [s, n] = blocks[key];
            unsigned x = i - s + 1, y = j - s + 1;
            while (x != y && (x <= unsigned(n) || y <= unsigned(n))) {
                if (x < y) {
                    --count[s + x];
                    sum[s + x] = sum[s + x] - old;
                    x += x & -x;
                } else {
                    ++count[s + y];
                    sum[s + y] = sum[s + y] + now;
                    y += y & -y;
                }
            }
            if (!same_weight)
                for (; x <= unsigned(n); x += x & -x)
                    sum[s + x] = (sum[s + x] - old) + now;
        }

        void change(int i, int dc, Acc old, Acc now, int key) {
            auto [start, length] = blocks[key];
            for (unsigned z = i - start + 1; z <= unsigned(length); z += z & -z) {
                i = start + z;
                count[i] += dc;
                sum[i] = (sum[i] - old) + now;
            }
        }

        template <bool C = true, bool S = true>
        Aggregate range(int l, int r, int key) const {
            if (l == r) return {};
            int start = blocks[key].start;
            l -= start;
            r -= start;
            assert(0 <= l && l < r && r <= blocks[key].length);
            Aggregate a;
            for (; r; r &= r - 1) {
                if constexpr (C) a.count += count[start + r];
                if constexpr (S) a.sum = a.sum + sum[start + r];
            }
            for (; l; l &= l - 1) {
                if constexpr (C) a.count -= count[start + l];
                if constexpr (S) a.sum = a.sum - sum[start + l];
            }
            return a;
        }

        // Longest block-local prefix accepted by a monotone predicate.
        template <class Predicate>
        Aggregate max_prefix(int key, Predicate accept) const {
            auto [start, length] = blocks[key];
            Aggregate a;
            int i = 0;
            for (int step = std::bit_floor(unsigned(length)); step; step >>= 1) {
                int j = i + step;
                if (j > length) continue;
                Aggregate next = a;
                next.sum = next.sum + sum[start + j];
                next.count += count[start + j];
                if (accept(next)) {
                    i = j;
                    a = next;
                }
            }
            return a;
        }
    };
    // With few levels, two rank operations per level are cheaper than
    // binary searches in long leaves. The cutoff is a tuning parameter.
    static constexpr int shallow_levels = 6;
    std::vector<T> keys;
    // States for position i occupy [offset[i], offset[i+1]) in key order.
    std::vector<int> offset, code, current;
    std::vector<int> leaf_position;
    std::vector<Acc> weights;
    std::vector<Level> levels;
    // At the root every position is active: a sum-only BIT suffices.
    std::vector<Acc> root;
    void root_change(int i, Acc old, Acc now) {
        for (unsigned j = i + 1; j < root.size(); j += j & -j)
            root[j] = (root[j] - old) + now;
    }

    Acc root_sum(int l, int r) const {
        Acc ans{};
        for (; r; r &= r - 1) ans = ans + root[r];
        for (; l; l &= l - 1) ans = ans - root[l];
        return ans;
    }

    void check_range(int l, int r) const {
        assert(0 <= l && l <= r && r <= size());
        (void)l;
        (void)r;
    }

    void check_index(int i) const {
        assert(0 <= i && i < size());
        (void)i;
    }

    int lower(const T& x) const {
        return std::lower_bound(keys.begin(), keys.end(), x) - keys.begin();
    }

    template <bool C, bool S>
    Aggregate below(int l, int r, const T& x) const {
        int v = lower(x);
        if (!v) return {};
        if (v == int(keys.size())) return {r - l, S ? root_sum(l, r) : Acc{}};
        l = offset[l];
        r = offset[r];
        int d = int(levels.size());
        Aggregate res;
        for (auto& a : levels) {
            int i = a.routing.rank1(l), j = a.routing.rank1(r);
            if ((v >> --d) & 1) {
                auto b = a.template range<C, S>(l - i, r - j, (v >> d) ^ 1);
                res.count += b.count;
                res.sum = res.sum + b.sum;
                l = a.mid + i;
                r = a.mid + j;
            } else {
                l -= i;
                r -= j;
            }
        }

        return res;
    }

    enum class Selection { Key, SumK, MinCount };
    // k is one-based for key selection and a count for SumK.
    template <Selection Mode, bool Desc>
    auto select(int l, int r, int k, Acc target = {}) const {
        l = offset[l];
        r = offset[r];
        int v = 0, used = 0;
        Acc acc{};
        for (auto& a : levels) {
            int i = a.routing.rank1(l), j = a.routing.rank1(r);
            int l0 = l - i, r0 = r - j, l1 = a.mid + i, r1 = a.mid + j;
            auto first = a.template range<true, Mode != Selection::Key>(
                Desc ? l1 : l0, Desc ? r1 : r0, 2 * v + Desc);
            bool skip;
            if constexpr (Mode == Selection::MinCount)
                skip = first.sum < target;
            else
                skip = first.count < k;
            if (skip) {
                if constexpr (Mode == Selection::MinCount) {
                    used += first.count;
                    target = target - first.sum;
                } else {
                    k -= first.count;
                    if constexpr (Mode == Selection::SumK) acc = acc + first.sum;
                }
            }
            bool bit = Desc != skip;
            v = 2 * v + bit;
            l = bit ? l1 : l0;
            r = bit ? r1 : r0;
        }

        if constexpr (Mode == Selection::Key)
            return T(keys[v]);
        else {
            // Equal keys retain original position order; descending reverses ties.
            auto& a = levels.back();
            auto base = a.range(a.blocks[v].start, Desc ? r : l, v);
            if constexpr (Mode == Selection::SumK) {
                int limit = base.count + (Desc ? -k : k);
                auto cut = a.max_prefix(
                    v, [&](const Aggregate& x) { return x.count <= limit; });
                return Acc(acc + (Desc ? base.sum - cut.sum : cut.sum - base.sum));
            } else if constexpr (Desc) {
                Acc limit = base.sum - target;
                auto cut = a.max_prefix(
                    v, [&](const Aggregate& x) { return !(limit < x.sum); });
                return used + (base.count - cut.count);
            } else {
                // A strict comparison stops before the first qualifying prefix.
                Acc limit = base.sum + target;
                auto cut =
                    a.max_prefix(v, [&](const Aggregate& x) { return x.sum < limit; });
                return used + (cut.count - base.count) + 1;
            }
        }
    }

    template <class Weight>
    void build(const std::vector<T>& initial_keys,
               const std::vector<Weight>& initial_weights,
               const std::vector<std::pair<int, T>>& update_candidates) {
#ifdef M1UNE_OFFLINE_POINT_UPDATE_WAVELET_MATRIX_SUM_PROFILE
        using ProfileClock = std::chrono::steady_clock;
        using namespace offline_point_update_wavelet_matrix_sum_detail;
        construction_profile = ConstructionProfile();
        auto start = ProfileClock::now();
        auto elapsed = [&] {
            auto end = ProfileClock::now();
            auto duration = end - start;
            start = end;
            return std::chrono::duration_cast<std::chrono::nanoseconds>(duration)
                .count();
        };
#endif
        assert(initial_keys.size() == initial_weights.size());
        assert(initial_keys.size() <= std::size_t(std::numeric_limits<int>::max()));
        const auto& init = initial_keys;
        const auto& candidates = update_candidates;
        int n = int(init.size());
        offset.resize(init.size() + 1);
        current.resize(init.size());
        weights.reserve(n);
        for (const auto& value : initial_weights)
            weights.push_back(static_cast<Sum>(value));
        root.resize(init.size() + 1);
        std::vector<std::pair<int, T>> pairs;
        pairs.reserve(init.size() + candidates.size());
        pairs.insert(pairs.end(), candidates.begin(), candidates.end());
        for (int i = 0; i < n; ++i) pairs.emplace_back(i, init[i]);
        std::sort(pairs.begin(), pairs.end(), [](const auto& a, const auto& b) {
            return a.first != b.first ? a.first < b.first : a.second < b.second;
        });
        pairs.erase(std::unique(pairs.begin(), pairs.end(),
                                [](const auto& a, const auto& b) {
                                    return a.first == b.first &&
                                           equiv(a.second, b.second);
                                }),
                    pairs.end());
        assert(pairs.size() <= std::size_t(std::numeric_limits<int>::max()));
        int m = int(pairs.size());
        keys.reserve(m);
        for (auto& [i, x] : pairs) {
            assert(0 <= i && i < n);
            keys.push_back(x);
        }

        std::sort(keys.begin(), keys.end());
        keys.erase(std::unique(keys.begin(), keys.end(), equiv), keys.end());
#ifdef M1UNE_OFFLINE_POINT_UPDATE_WAVELET_MATRIX_SUM_PROFILE
        construction_profile.registration_nanoseconds = elapsed();
#endif
        code.resize(m);
        std::vector<int> order(m), next(m);
        for (int p = 0; p < m; ++p) {
            const auto& [i, x] = pairs[p];
            ++offset[i + 1];
            code[p] = lower(x);
            order[p] = p;
            if (equiv(init[i], x)) current[i] = p;
        }
#ifdef M1UNE_OFFLINE_POINT_UPDATE_WAVELET_MATRIX_SUM_PROFILE
        construction_profile.flatten_nanoseconds = elapsed();
#endif
        for (int i = 0; i < n; ++i) {
            offset[i + 1] += offset[i];
            root[i + 1] = root[i + 1] + weights[i];
            int step = (i + 1) & -(i + 1);
            if (step <= n - (i + 1))
                root[i + 1 + step] = root[i + 1 + step] + root[i + 1];
        }

#ifdef M1UNE_OFFLINE_POINT_UPDATE_WAVELET_MATRIX_SUM_PROFILE
        construction_profile.handle_nanoseconds = elapsed();
#endif
        const int max_key = std::max(0, int(keys.size()) - 1);
        const int h = std::max(1, int(std::bit_width(unsigned(max_key))));
        levels.reserve(h);
        for (int d = h - 1; d >= 0; --d) {
            auto& a = levels.emplace_back(m);
            for (int i = 0; i < m; ++i) {
                if ((code[order[i]] >> d) & 1)
                    a.routing.bits[i / 64] |= std::uint64_t(1) << (i % 64);
                else
                    ++a.mid;
            }
            int dest[] = {0, a.mid};
            for (int p : order) {
                int j = dest[(code[p] >> d) & 1]++;
                next[j] = p;
                int i = pairs[p].first;
                if (current[i] == p) {
                    a.count[j + 1] = 1;
                    a.sum[j + 1] = weights[i];
                }
            }
            // Equal prefixes occupy contiguous runs after stable partition.
            a.blocks.resize(1 + (max_key >> d));
            for (int j = 0; j < m; ++j) {
                auto& b = a.blocks[code[next[j]] >> d];
                if (b.length == 0) b.start = j;
                assert(b.start + b.length == j);
                ++b.length;
            }
            a.build();
            order.swap(next);
        }

        // Within a leaf, positions are sorted and unique. Reuse the
        // construction permutation for direct rank queries.
        if (h > shallow_levels) {
            for (int& p : order) p = pairs[p].first;
            leaf_position.swap(order);
        }
#ifdef M1UNE_OFFLINE_POINT_UPDATE_WAVELET_MATRIX_SUM_PROFILE
        construction_profile.initialization_nanoseconds = elapsed();
#endif
    }

    void replace(int i, int p, const Sum& value, bool keep_weight = false) {
        const Acc w = value;
        const Acc old = weights[i];
        const bool same_weight = keep_weight || unchanged(old, w);
        if (p == current[i]) {
            if (same_weight) return;
            int key = code[p], d = int(levels.size());
            for (auto& level : levels) {
                int prefix = key >> --d;
                p = level.map(p, prefix & 1);
                level.change(p, 0, old, w, prefix);
            }
            root_change(i, old, w);
            weights[i] = w;
            return;
        }

        int q = current[i], next = p;
        int d = int(levels.size()), x0 = code[q], x1 = code[p];
        // Both keys follow the same prefix above their highest differing bit.
        const int h = std::bit_width(unsigned(x0 ^ x1));
        // Candidates of one position are consecutive and sorted by key.
        // Every intervening candidate has this common prefix too. Each
        // stable partition therefore preserves their signed distance.
        const int gap = p - q;
        auto a = levels.begin();
        for (; d > h; ++a) {
            --d;
            const int prefix = x0 >> d;
            q = a->map(q, prefix & 1);
#ifdef M1UNE_CHECK_WM_GAP
            assert(q + gap == a->map(next, prefix & 1));
#endif
            next = q + gap;
            a->move_in_block(q, next, old, w, prefix, same_weight);
        }

        for (; d > 0; ++a) {
            --d;
            q = a->map(q, (x0 >> d) & 1);
            next = a->map(next, (x1 >> d) & 1);
            a->change(q, -1, old, {}, x0 >> d);
            a->change(next, 1, {}, w, x1 >> d);
        }

        if (!same_weight) root_change(i, old, w);
        current[i] = p;
        weights[i] = w;
    }

    int find_candidate_state(int position, const T& key) const {
        auto first = code.begin() + offset[position];
        auto last = code.begin() + offset[position + 1];
        auto iterator = std::lower_bound(
            first, last, key,
            [&](int key_index, const T& value) { return keys[key_index] < value; });
        if (iterator == last || !equiv(keys[*iterator], key)) {
            return -1;
        }

        return int(iterator - code.begin());
    }

   public:
    using value_type = T;
    using sum_type = Sum;

    OfflinePointUpdateWaveletMatrixSum(
        const std::vector<T>& initial_values,
        const std::vector<std::pair<int, T>>& update_candidates)
        requires std::convertible_to<T, Sum>
    {
        build(initial_values, initial_values, update_candidates);
    }

    template <class Weight = Sum>
        requires(std::same_as<Weight, Sum> ||
                 (std::same_as<Weight, T> && std::integral<T> && sizeof(T) <= 4 &&
                  std::same_as<Sum, long long>))
    OfflinePointUpdateWaveletMatrixSum(
        const std::vector<T>& initial_keys, const std::vector<Weight>& initial_weights,
        const std::vector<std::pair<int, T>>& update_candidates) {
        build(initial_keys, initial_weights, update_candidates);
    }

    int size() const {
        return int(current.size());
    }

    bool empty() const {
        return current.empty();
    }

    T access(int position) const {
        check_index(position);
        return keys[code[current[position]]];
    }

    T operator[](int position) const {
        return access(position);
    }

    Sum weight(int position) const {
        check_index(position);
        return weights[position];
    }

    std::pair<T, Sum> get(int position) const {
        check_index(position);
        return std::pair<T, Sum>(access(position), weight(position));
    }

    void set(int position, T key)
        requires std::convertible_to<T, Sum>
    {
        set(position, key, static_cast<Sum>(key));
    }

    void set(int position, T key, const Sum& new_weight) {
        check_index(position);
        int state = find_candidate_state(position, key);
        assert(state != -1);
        if (state == -1) return;
        replace(position, state, new_weight);
    }

    void set_value(int position, T key) {
        check_index(position);
        int state = find_candidate_state(position, key);
        assert(state != -1);
        if (state == -1) return;
        if (state == current[position]) return;
        replace(position, state, weights[position], true);
    }

    void set_weight(int position, const Sum& new_weight) {
        check_index(position);
        replace(position, current[position], new_weight);
    }

    void add_weight(int position, const Sum& delta) {
        check_index(position);
        set_weight(position, Sum(weights[position] + Acc(delta)));
    }

    int rank(T x, int l, int r) const {
        check_range(l, r);
        int v = lower(x);
        if (v == int(keys.size()) || !equiv(keys[v], x)) return 0;
        const auto& a = levels.back();
        if (leaf_position.empty()) {
            l = offset[l];
            r = offset[r];
            int d = int(levels.size());
            for (const auto& level : levels) {
                bool bit = (v >> --d) & 1;
                l = level.map(l, bit);
                r = level.map(r, bit);
            }
            return a.template range<true, false>(l, r, v).count;
        }

        auto [start, len] = a.blocks[v];
        auto first = leaf_position.begin() + start;
        auto last = first + len;
        auto left = std::lower_bound(first, last, l);
        auto right = std::lower_bound(left, last, r);
        return a
            .template range<true, false>(int(left - leaf_position.begin()),
                                         int(right - leaf_position.begin()), v)
            .count;
    }

    int rank(T x, int r) const {
        return rank(x, 0, r);
    }

    int range_freq(int l, int r, T x) const {
        check_range(l, r);
        return below<true, false>(l, r, x).count;
    }

    int range_freq(int l, int r, T x, T y) const {
        check_range(l, r);
        if (!(x < y)) return 0;
        return range_freq(l, r, y) - range_freq(l, r, x);
    }

    Sum range_sum(int l, int r) const {
        check_range(l, r);
        return Sum(root_sum(l, r));
    }

    Sum range_sum(int l, int r, T x) const {
        check_range(l, r);
        return Sum(below<false, true>(l, r, x).sum);
    }

    Sum range_sum(int l, int r, T x, T y) const {
        check_range(l, r);
        if (!(x < y)) return {};
        return Sum(below<false, true>(l, r, y).sum - below<false, true>(l, r, x).sum);
    }

    T kth_smallest(int l, int r, int k) const {
        check_range(l, r);
        assert(0 <= k && k < r - l);
        return select<Selection::Key, false>(l, r, k + 1);
    }

    T kth_largest(int l, int r, int k) const {
        check_range(l, r);
        assert(0 <= k && k < r - l);
        return select<Selection::Key, true>(l, r, k + 1);
    }

    Sum sum_k_smallest(int l, int r, int k) const {
        check_range(l, r);
        assert(0 <= k && k <= r - l);
        return k ? Sum(select<Selection::SumK, false>(l, r, k)) : Sum{};
    }

    Sum sum_k_largest(int l, int r, int k) const {
        check_range(l, r);
        assert(0 <= k && k <= r - l);
        return k ? Sum(select<Selection::SumK, true>(l, r, k)) : Sum{};
    }

    std::optional<T> prev_value(int l, int r, T x) const {
        int k = range_freq(l, r, x);
        if (!k) return {};
        return kth_smallest(l, r, k - 1);
    }

    std::optional<T> next_value(int l, int r, T x) const {
        int k = range_freq(l, r, x);
        if (k == r - l) return {};
        return kth_smallest(l, r, k);
    }

    std::optional<int> min_count_smallest_sum_at_least(int l, int r,
                                                       const Sum& t) const {
        check_range(l, r);
        assert(Sum{} < t);
        if (range_sum(l, r) < t) return {};
        return select<Selection::MinCount, false>(l, r, 0, t);
    }

    std::optional<int> min_count_largest_sum_at_least(int l, int r,
                                                      const Sum& t) const {
        check_range(l, r);
        assert(Sum{} < t);
        if (range_sum(l, r) < t) return {};
        return select<Selection::MinCount, true>(l, r, 0, t);
    }
};

template <class T, class Weight>
    requires(!std::same_as<T, Weight>)
OfflinePointUpdateWaveletMatrixSum(const std::vector<T>&, const std::vector<Weight>&,
                                   const std::vector<std::pair<int, T>>&)
    -> OfflinePointUpdateWaveletMatrixSum<T, Weight>;

}  // namespace ds
}  // namespace m1une

#endif  // M1UNE_DS_WAVELET_MATRIX_OFFLINE_POINT_UPDATE_WAVELET_MATRIX_SUM_HPP
