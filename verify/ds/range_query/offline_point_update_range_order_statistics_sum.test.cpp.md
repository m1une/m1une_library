---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: ds/range_query/offline_point_update_range_order_statistics_sum.hpp
    title: Range Order Statistics and Sums with Point Updates (Pre-registered Keys)
  - icon: ':heavy_check_mark:'
    path: utilities/fast_io.hpp
    title: Fast IO
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/point_set_range_frequency
    links:
    - https://judge.yosupo.jp/problem/point_set_range_frequency
  bundledCode: "#line 1 \"verify/ds/range_query/offline_point_update_range_order_statistics_sum.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/point_set_range_frequency\"\
    \n\n#line 1 \"ds/range_query/offline_point_update_range_order_statistics_sum.hpp\"\
    \n\n\n\n#include <algorithm>\n#include <bit>\n#include <cassert>\n#include <concepts>\n\
    #include <cstddef>\n#include <limits>\n#include <optional>\n#include <type_traits>\n\
    #include <utility>\n#include <vector>\n\n#ifdef M1UNE_OFFLINE_POINT_UPDATE_RANGE_ORDER_STATISTICS_SUM_PROFILE\n\
    #include <chrono>\n#include <cstdint>\n#endif\n\nnamespace m1une {\nnamespace\
    \ ds {\n\nnamespace offline_point_update_range_order_statistics_sum_detail {\n\
    \n#ifdef M1UNE_OFFLINE_POINT_UPDATE_RANGE_ORDER_STATISTICS_SUM_PROFILE\nstruct\
    \ ConstructionProfile {\n    std::int64_t registration_nanoseconds = 0;\n    std::int64_t\
    \ flatten_nanoseconds = 0;\n    std::int64_t handle_nanoseconds = 0;\n    std::int64_t\
    \ initialization_nanoseconds = 0;\n};\n\ninline ConstructionProfile construction_profile;\n\
    \ninline ConstructionProfile get_construction_profile() {\n    return construction_profile;\n\
    }\n#endif\n\n}  // namespace offline_point_update_range_order_statistics_sum_detail\n\
    \n// Fixed-length point updates and range order statistics with offline keys.\n\
    template <class T, class Sum = std::conditional_t<\n    std::is_integral_v<T>\
    \ && (sizeof(T) <= 4), long long, T>>\nclass OfflinePointUpdateRangeOrderStatisticsSum\
    \ {\n   private:\n    struct Aggregate {\n        int count = 0;\n        Sum\
    \ sum{};\n    };\n\n    struct NodeInfo {\n        int position_offset = 0;\n\
    \        int position_count = 0;\n    };\n\n    int _size = 0;\n    int _key_count\
    \ = 0;\n    int _tree_base = 1;\n    int _height = 0;\n    std::vector<T> _compressed_keys;\n\
    \    std::vector<NodeInfo> _nodes;\n    std::vector<int> _registered_positions;\n\
    \    std::vector<int> _fenwick_counts;\n    std::vector<Sum> _fenwick_sums;\n\
    \    std::vector<int> _state_offsets;\n    std::vector<int> _state_keys;\n   \
    \ // Each state stores one local position per level, from root to leaf.\n    std::vector<int>\
    \ _local_positions;\n    std::vector<int> _current_states;\n    std::vector<Sum>\
    \ _current_weights;\n\n    static bool equivalent(const T& left, const T& right)\
    \ {\n        return !(left < right) && !(right < left);\n    }\n\n    static int\
    \ as_int(std::size_t value) {\n        assert(value <= std::size_t(std::numeric_limits<int>::max()));\n\
    \        return int(value);\n    }\n\n    int key_index(const T& key) const {\n\
    \        auto iterator =\n            std::lower_bound(_compressed_keys.begin(),\
    \ _compressed_keys.end(), key);\n        if (iterator == _compressed_keys.end()\
    \ ||\n            !equivalent(*iterator, key)) {\n            return -1;\n   \
    \     }\n        return int(iterator - _compressed_keys.begin());\n    }\n\n \
    \   int find_candidate_state(int position, const T& key) const {\n        assert(0\
    \ <= position && position < _size);\n        auto first = _state_keys.begin()\
    \ + _state_offsets[position];\n        auto last = _state_keys.begin() + _state_offsets[position\
    \ + 1];\n        auto iterator = std::lower_bound(\n            first,\n     \
    \       last,\n            key,\n            [&](int key_index, const T& value)\
    \ {\n                return _compressed_keys[key_index] < value;\n           \
    \ }\n        );\n        if (iterator == last ||\n            !equivalent(_compressed_keys[*iterator],\
    \ key)) {\n            return -1;\n        }\n        return int(iterator - _state_keys.begin());\n\
    \    }\n\n    int node_position_lower_bound(int node, int original_position) const\
    \ {\n        const NodeInfo& info = _nodes[node];\n        auto first =\n    \
    \        _registered_positions.begin() + info.position_offset;\n        auto last\
    \ = first + info.position_count;\n        return int(std::lower_bound(first, last,\
    \ original_position) - first);\n    }\n\n    int fenwick_prefix_count(int node,\
    \ int right) const {\n        const NodeInfo& info = _nodes[node];\n        int\
    \ result = 0;\n        for (int position = right; position > 0;\n            \
    \ position -= position & -position) {\n            result +=\n               \
    \ _fenwick_counts[info.position_offset + position - 1];\n        }\n        return\
    \ result;\n    }\n\n    Sum fenwick_prefix_sum(int node, int right) const {\n\
    \        const NodeInfo& info = _nodes[node];\n        Sum result{};\n       \
    \ for (int position = right; position > 0;\n             position -= position\
    \ & -position) {\n            result = result +\n                     _fenwick_sums[info.position_offset\
    \ + position - 1];\n        }\n        return result;\n    }\n\n    // The leaf\
    \ determines every ancestor, so no node IDs need to be stored.\n    template <int\
    \ CountDelta, class Update>\n    void update_state(int state, Update update_sum)\
    \ {\n        const int offset = state * (_height + 1);\n        const int leaf\
    \ = _tree_base + _state_keys[state];\n        for (int depth = 0; depth <= _height;\
    \ ++depth) {\n            const NodeInfo& info = _nodes[leaf >> (_height - depth)];\n\
    \            for (int i = _local_positions[offset + depth] + 1;\n            \
    \     i <= info.position_count; i += i & -i) {\n                int index = info.position_offset\
    \ + i - 1;\n                if constexpr (CountDelta != 0) _fenwick_counts[index]\
    \ += CountDelta;\n                _fenwick_sums[index] = update_sum(_fenwick_sums[index]);\n\
    \            }\n        }\n    }\n\n    void activate_state(int state, const Sum&\
    \ weight) {\n        update_state<1>(state, [&](const Sum& sum) { return sum +\
    \ weight; });\n    }\n\n    void deactivate_state(int state, const Sum& weight)\
    \ {\n        update_state<-1>(state, [&](const Sum& sum) { return sum - weight;\
    \ });\n    }\n\n    void add_to_state(int state, const Sum& delta) {\n       \
    \ update_state<0>(state, [&](const Sum& sum) { return sum + delta; });\n    }\n\
    \n    Aggregate range_query(int node, int left, int right) const {\n        assert(0\
    \ <= left && left <= right && right <= _size);\n        int local_left = node_position_lower_bound(node,\
    \ left);\n        int local_right = node_position_lower_bound(node, right);\n\
    \        return Aggregate{\n            fenwick_prefix_count(node, local_right)\
    \ -\n                fenwick_prefix_count(node, local_left),\n            fenwick_prefix_sum(node,\
    \ local_right) -\n                fenwick_prefix_sum(node, local_left)\n     \
    \   };\n    }\n\n    Aggregate key_range_query(\n        int left,\n        int\
    \ right,\n        int first_key,\n        int last_key\n    ) const {\n      \
    \  Aggregate result;\n        int first = _tree_base + first_key;\n        int\
    \ last = _tree_base + last_key;\n        while (first < last) {\n            if\
    \ (first & 1) {\n                Aggregate current = range_query(first++, left,\
    \ right);\n                result.count += current.count;\n                result.sum\
    \ = result.sum + current.sum;\n            }\n            if (last & 1) {\n  \
    \              Aggregate current = range_query(--last, left, right);\n       \
    \         result.count += current.count;\n                result.sum = result.sum\
    \ + current.sum;\n            }\n            first >>= 1;\n            last >>=\
    \ 1;\n        }\n        return result;\n    }\n\n    int fenwick_lower_bound_count(int\
    \ node, int target) const {\n        const NodeInfo& info = _nodes[node];\n  \
    \      assert(1 <= target);\n        assert(target <= fenwick_prefix_count(node,\
    \ info.position_count));\n        int position = 0;\n        int accumulated =\
    \ 0;\n        int step = std::bit_floor(unsigned(info.position_count));\n    \
    \    for (; step != 0; step >>= 1) {\n            int next = position + step;\n\
    \            if (next <= info.position_count &&\n                accumulated +\n\
    \                        _fenwick_counts[info.position_offset + next - 1] <\n\
    \                    target) {\n                position = next;\n           \
    \     accumulated +=\n                    _fenwick_counts[info.position_offset\
    \ + next - 1];\n            }\n        }\n        return position;\n    }\n\n\
    \    int fenwick_lower_bound_sum(int node, const Sum& target) const {\n      \
    \  const NodeInfo& info = _nodes[node];\n        int position = 0;\n        Sum\
    \ accumulated{};\n        int step = std::bit_floor(unsigned(info.position_count));\n\
    \        for (; step != 0; step >>= 1) {\n            int next = position + step;\n\
    \            if (next <= info.position_count) {\n                Sum candidate\
    \ =\n                    accumulated +\n                    _fenwick_sums[info.position_offset\
    \ + next - 1];\n                if (candidate < target) {\n                  \
    \  position = next;\n                    accumulated = candidate;\n          \
    \      }\n            }\n        }\n        return position;\n    }\n\n    int\
    \ fenwick_max_prefix_sum_at_most(\n        int node,\n        const Sum& target,\n\
    \        int maximum_length\n    ) const {\n        const NodeInfo& info = _nodes[node];\n\
    \        assert(0 <= maximum_length &&\n               maximum_length <= info.position_count);\n\
    \        int position = 0;\n        Sum accumulated{};\n        int step = std::bit_floor(unsigned(info.position_count));\n\
    \        for (; step != 0; step >>= 1) {\n            int next = position + step;\n\
    \            if (next <= maximum_length) {\n                Sum candidate =\n\
    \                    accumulated +\n                    _fenwick_sums[info.position_offset\
    \ + next - 1];\n                if (!(target < candidate)) {\n               \
    \     position = next;\n                    accumulated = candidate;\n       \
    \         }\n            }\n        }\n        return position;\n    }\n\n   \
    \ Sum sum_first_active(\n        int node,\n        int original_left,\n     \
    \   int original_right,\n        int count\n    ) const {\n        if (count ==\
    \ 0) return Sum{};\n        int local_left = node_position_lower_bound(node, original_left);\n\
    \        int local_right = node_position_lower_bound(node, original_right);\n\
    \        int count_before = fenwick_prefix_count(node, local_left);\n        int\
    \ range_count =\n            fenwick_prefix_count(node, local_right) - count_before;\n\
    \        assert(0 <= count && count <= range_count);\n        int boundary =\n\
    \            fenwick_lower_bound_count(node, count_before + count);\n        assert(boundary\
    \ < local_right);\n        return fenwick_prefix_sum(node, boundary + 1) -\n \
    \              fenwick_prefix_sum(node, local_left);\n    }\n\n    Sum sum_last_active(\n\
    \        int node,\n        int original_left,\n        int original_right,\n\
    \        int count\n    ) const {\n        if (count == 0) return Sum{};\n   \
    \     int local_left = node_position_lower_bound(node, original_left);\n     \
    \   int local_right = node_position_lower_bound(node, original_right);\n     \
    \   int count_through = fenwick_prefix_count(node, local_right);\n        int\
    \ range_count =\n            count_through - fenwick_prefix_count(node, local_left);\n\
    \        assert(0 <= count && count <= range_count);\n        int boundary =\n\
    \            fenwick_lower_bound_count(node, count_through - count + 1);\n   \
    \     assert(local_left <= boundary);\n        return fenwick_prefix_sum(node,\
    \ local_right) -\n               fenwick_prefix_sum(node, boundary);\n    }\n\n\
    \    int min_count_first_active_sum_at_least(\n        int node,\n        int\
    \ original_left,\n        int original_right,\n        const Sum& target\n   \
    \ ) const {\n        int local_left = node_position_lower_bound(node, original_left);\n\
    \        int local_right = node_position_lower_bound(node, original_right);\n\
    \        Sum sum_before = fenwick_prefix_sum(node, local_left);\n        int boundary\
    \ =\n            fenwick_lower_bound_sum(node, sum_before + target);\n       \
    \ assert(boundary < local_right);\n        return fenwick_prefix_count(node, boundary\
    \ + 1) -\n               fenwick_prefix_count(node, local_left);\n    }\n\n  \
    \  int min_count_last_active_sum_at_least(\n        int node,\n        int original_left,\n\
    \        int original_right,\n        const Sum& target\n    ) const {\n     \
    \   (void)original_left;\n        int local_right = node_position_lower_bound(node,\
    \ original_right);\n        Sum sum_through = fenwick_prefix_sum(node, local_right);\n\
    \        int prefix_length = fenwick_max_prefix_sum_at_most(\n            node,\n\
    \            sum_through - target,\n            local_right\n        );\n    \
    \    assert(\n            node_position_lower_bound(node, original_left) <= prefix_length\n\
    \        );\n        return fenwick_prefix_count(node, local_right) -\n      \
    \         fenwick_prefix_count(node, prefix_length);\n    }\n\n    void replace(int\
    \ position, int state, const Sum& weight) {\n        int old_state = _current_states[position];\n\
    \        Sum old_weight = _current_weights[position];\n        bool crosses_zero\
    \ = false;\n        if constexpr (std::numeric_limits<Sum>::is_integer &&\n  \
    \                    std::numeric_limits<Sum>::is_signed) {\n            crosses_zero\
    \ = (weight < 0) != (old_weight < 0);\n        }\n        if (state != old_state)\
    \ {\n            deactivate_state(old_state, old_weight);\n            activate_state(state,\
    \ weight);\n            _current_states[position] = state;\n        } else if\
    \ (crosses_zero) {\n            // The delta may overflow, but removing the old\
    \ weight first\n            // stays between the old and new sums.\n         \
    \   update_state<0>(state, [&](const Sum& sum) {\n                return (sum\
    \ - old_weight) + weight;\n            });\n        } else {\n            add_to_state(state,\
    \ weight - old_weight);\n        }\n        _current_weights[position] = weight;\n\
    \    }\n\n    template <class Weight>\n    void build(\n        const std::vector<T>&\
    \ initial_keys,\n        const std::vector<Weight>& initial_weights,\n       \
    \ const std::vector<std::pair<int, T>>& update_candidates\n    ) {\n#ifdef M1UNE_OFFLINE_POINT_UPDATE_RANGE_ORDER_STATISTICS_SUM_PROFILE\n\
    \        using ProfileClock = std::chrono::steady_clock;\n        using namespace\
    \ offline_point_update_range_order_statistics_sum_detail;\n        construction_profile\
    \ = ConstructionProfile();\n        auto registration_start = ProfileClock::now();\n\
    #endif\n        assert(initial_keys.size() == initial_weights.size());\n     \
    \   assert(initial_keys.size() <=\n               std::size_t(std::numeric_limits<int>::max()));\n\
    \        _size = int(initial_keys.size());\n        _compressed_keys = initial_keys;\n\
    \        _compressed_keys.reserve(initial_keys.size() + update_candidates.size());\n\
    \        for (const auto& candidate : update_candidates) {\n            assert(0\
    \ <= candidate.first && candidate.first < _size);\n            _compressed_keys.push_back(candidate.second);\n\
    \        }\n        std::sort(_compressed_keys.begin(), _compressed_keys.end());\n\
    \        _compressed_keys.erase(\n            std::unique(\n                _compressed_keys.begin(),\n\
    \                _compressed_keys.end(),\n                [](const T& left, const\
    \ T& right) {\n                    return equivalent(left, right);\n         \
    \       }\n            ),\n            _compressed_keys.end()\n        );\n  \
    \      _key_count = as_int(_compressed_keys.size());\n        assert(_key_count\
    \ <= std::numeric_limits<int>::max() / 2 + 1);\n        _tree_base = int(std::bit_ceil(unsigned(_key_count)));\n\
    \        _height = std::countr_zero(unsigned(_tree_base));\n\n        std::vector<std::vector<int>>\
    \ candidate_keys(_size);\n        for (int position = 0; position < _size; position++)\
    \ {\n            int compressed = key_index(initial_keys[position]);\n       \
    \     assert(compressed != -1);\n            candidate_keys[position].push_back(compressed);\n\
    \        }\n        for (const auto& candidate : update_candidates) {\n      \
    \      int compressed = key_index(candidate.second);\n            assert(compressed\
    \ != -1);\n            candidate_keys[candidate.first].push_back(compressed);\n\
    \        }\n\n        std::size_t state_count = 0;\n        for (auto& keys :\
    \ candidate_keys) {\n            std::sort(keys.begin(), keys.end());\n      \
    \      keys.erase(std::unique(keys.begin(), keys.end()), keys.end());\n      \
    \      state_count += keys.size();\n        }\n        assert(state_count <=\n\
    \               std::size_t(std::numeric_limits<int>::max()));\n        assert(state_count\
    \ * std::size_t(_height + 1) <=\n               std::size_t(std::numeric_limits<int>::max()));\n\
    \n        std::vector<std::vector<int>> registrations(2 * _tree_base);\n     \
    \   for (int position = 0; position < _size; position++) {\n            for (int\
    \ compressed : candidate_keys[position]) {\n                int leaf = _tree_base\
    \ + compressed;\n                for (int shift = _height; shift >= 0; shift--)\
    \ {\n                    registrations[leaf >> shift].push_back(position);\n \
    \               }\n            }\n        }\n#ifdef M1UNE_OFFLINE_POINT_UPDATE_RANGE_ORDER_STATISTICS_SUM_PROFILE\n\
    \        auto registration_end = ProfileClock::now();\n        construction_profile.registration_nanoseconds\
    \ =\n            std::chrono::duration_cast<std::chrono::nanoseconds>(\n     \
    \           registration_end - registration_start\n            ).count();\n  \
    \      auto flatten_start = ProfileClock::now();\n#endif\n\n        _nodes.assign(2\
    \ * _tree_base, NodeInfo());\n        _registered_positions.clear();\n       \
    \ _registered_positions.reserve(\n            state_count * std::size_t(_height\
    \ + 1)\n        );\n        for (int node = 1; node < 2 * _tree_base; node++)\
    \ {\n            auto& positions = registrations[node];\n            positions.erase(\n\
    \                std::unique(positions.begin(), positions.end()),\n          \
    \      positions.end()\n            );\n            NodeInfo& info = _nodes[node];\n\
    \            info.position_offset = as_int(_registered_positions.size());\n  \
    \          info.position_count = as_int(positions.size());\n            _registered_positions.insert(\n\
    \                _registered_positions.end(),\n                positions.begin(),\n\
    \                positions.end()\n            );\n        }\n        std::vector<std::vector<int>>().swap(registrations);\n\
    \        _fenwick_counts.assign(_registered_positions.size(), 0);\n        _fenwick_sums.assign(_registered_positions.size(),\
    \ Sum{});\n#ifdef M1UNE_OFFLINE_POINT_UPDATE_RANGE_ORDER_STATISTICS_SUM_PROFILE\n\
    \        auto flatten_end = ProfileClock::now();\n        construction_profile.flatten_nanoseconds\
    \ =\n            std::chrono::duration_cast<std::chrono::nanoseconds>(\n     \
    \           flatten_end - flatten_start\n            ).count();\n        auto\
    \ handle_start = ProfileClock::now();\n#endif\n\n        _state_offsets.assign(_size\
    \ + 1, 0);\n        _state_keys.clear();\n        _state_keys.reserve(state_count);\n\
    \        _local_positions.clear();\n        _local_positions.reserve(state_count\
    \ * std::size_t(_height + 1));\n        for (int position = 0; position < _size;\
    \ position++) {\n            _state_offsets[position] = as_int(_state_keys.size());\n\
    \            for (int compressed : candidate_keys[position]) {\n             \
    \   _state_keys.push_back(compressed);\n                int leaf = _tree_base\
    \ + compressed;\n                for (int shift = _height; shift >= 0; shift--)\
    \ {\n                    int node = leaf >> shift;\n                    int local_position\
    \ =\n                        node_position_lower_bound(node, position);\n    \
    \                assert(local_position < _nodes[node].position_count);\n     \
    \               assert(\n                        _registered_positions[\n    \
    \                        _nodes[node].position_offset + local_position\n     \
    \                   ] == position\n                    );\n                  \
    \  _local_positions.push_back(local_position);\n                }\n          \
    \  }\n        }\n        _state_offsets[_size] = as_int(_state_keys.size());\n\
    \        std::vector<std::vector<int>>().swap(candidate_keys);\n#ifdef M1UNE_OFFLINE_POINT_UPDATE_RANGE_ORDER_STATISTICS_SUM_PROFILE\n\
    \        auto handle_end = ProfileClock::now();\n        construction_profile.handle_nanoseconds\
    \ =\n            std::chrono::duration_cast<std::chrono::nanoseconds>(\n     \
    \           handle_end - handle_start\n            ).count();\n        auto initialization_start\
    \ = ProfileClock::now();\n#endif\n\n        _current_states.resize(_size);\n \
    \       _current_weights.assign(initial_weights.begin(), initial_weights.end());\n\
    \        for (int position = 0; position < _size; position++) {\n            int\
    \ state = find_candidate_state(position, initial_keys[position]);\n          \
    \  assert(state != -1);\n            _current_states[position] = state;\n    \
    \        activate_state(state, _current_weights[position]);\n        }\n#ifdef\
    \ M1UNE_OFFLINE_POINT_UPDATE_RANGE_ORDER_STATISTICS_SUM_PROFILE\n        auto\
    \ initialization_end = ProfileClock::now();\n        construction_profile.initialization_nanoseconds\
    \ =\n            std::chrono::duration_cast<std::chrono::nanoseconds>(\n     \
    \           initialization_end - initialization_start\n            ).count();\n\
    #endif\n    }\n\n   public:\n    OfflinePointUpdateRangeOrderStatisticsSum(\n\
    \        const std::vector<T>& initial_values,\n        const std::vector<std::pair<int,\
    \ T>>& update_candidates\n    ) requires std::convertible_to<T, Sum> {\n     \
    \   build(initial_values, initial_values, update_candidates);\n    }\n\n    template\
    \ <class Weight = Sum>\n    requires (std::same_as<Weight, Sum> ||\n         \
    \     (std::same_as<Weight, T> && std::integral<T> &&\n               sizeof(T)\
    \ <= 4 && std::same_as<Sum, long long>))\n    OfflinePointUpdateRangeOrderStatisticsSum(\n\
    \        const std::vector<T>& initial_keys,\n        const std::vector<Weight>&\
    \ initial_weights,\n        const std::vector<std::pair<int, T>>& update_candidates\n\
    \    ) {\n        build(initial_keys, initial_weights, update_candidates);\n \
    \   }\n\n    int size() const {\n        return _size;\n    }\n\n    bool empty()\
    \ const {\n        return _size == 0;\n    }\n\n    T access(int position) const\
    \ {\n        assert(0 <= position && position < _size);\n        return _compressed_keys[_state_keys[_current_states[position]]];\n\
    \    }\n\n    T operator[](int position) const {\n        return access(position);\n\
    \    }\n\n    Sum weight(int position) const {\n        assert(0 <= position &&\
    \ position < _size);\n        return _current_weights[position];\n    }\n\n  \
    \  std::pair<T, Sum> get(int position) const {\n        assert(0 <= position &&\
    \ position < _size);\n        return std::pair<T, Sum>(access(position), weight(position));\n\
    \    }\n\n    void set(int position, T key)\n        requires std::convertible_to<T,\
    \ Sum>\n    {\n        set(position, key, static_cast<Sum>(key));\n    }\n\n \
    \   void set(int position, T key, const Sum& new_weight) {\n        assert(0 <=\
    \ position && position < _size);\n        int state = find_candidate_state(position,\
    \ key);\n        assert(state != -1);\n        if (state == -1) return;\n    \
    \    replace(position, state, new_weight);\n    }\n\n    void set_value(int position,\
    \ T key) {\n        assert(0 <= position && position < _size);\n        int state\
    \ = find_candidate_state(position, key);\n        assert(state != -1);\n     \
    \   if (state == -1) return;\n        if (state == _current_states[position])\
    \ return;\n        replace(position, state, _current_weights[position]);\n   \
    \ }\n\n    void set_weight(int position, const Sum& new_weight) {\n        assert(0\
    \ <= position && position < _size);\n        replace(position, _current_states[position],\
    \ new_weight);\n    }\n\n    void add_weight(int position, const Sum& delta) {\n\
    \        assert(0 <= position && position < _size);\n        add_to_state(_current_states[position],\
    \ delta);\n        _current_weights[position] = _current_weights[position] + delta;\n\
    \    }\n\n    int rank(T key, int right) const {\n        assert(0 <= right &&\
    \ right <= _size);\n        return rank(key, 0, right);\n    }\n\n    int rank(T\
    \ key, int left, int right) const {\n        assert(0 <= left && left <= right\
    \ && right <= _size);\n        int compressed = key_index(key);\n        if (compressed\
    \ == -1) return 0;\n        return range_query(_tree_base + compressed, left,\
    \ right).count;\n    }\n\n    int range_freq(int left, int right, T upper) const\
    \ {\n        assert(0 <= left && left <= right && right <= _size);\n        int\
    \ upper_index = int(\n            std::lower_bound(\n                _compressed_keys.begin(),\n\
    \                _compressed_keys.end(),\n                upper\n            )\
    \ - _compressed_keys.begin()\n        );\n        return key_range_query(left,\
    \ right, 0, upper_index).count;\n    }\n\n    int range_freq(int left, int right,\
    \ T lower, T upper) const {\n        assert(0 <= left && left <= right && right\
    \ <= _size);\n        if (!(lower < upper)) return 0;\n        int lower_index\
    \ = int(\n            std::lower_bound(\n                _compressed_keys.begin(),\n\
    \                _compressed_keys.end(),\n                lower\n            )\
    \ - _compressed_keys.begin()\n        );\n        int upper_index = int(\n   \
    \         std::lower_bound(\n                _compressed_keys.begin(),\n     \
    \           _compressed_keys.end(),\n                upper\n            ) - _compressed_keys.begin()\n\
    \        );\n        return key_range_query(\n            left,\n            right,\n\
    \            lower_index,\n            upper_index\n        ).count;\n    }\n\n\
    \    T kth_smallest(int left, int right, int k) const {\n        assert(0 <= left\
    \ && left <= right && right <= _size);\n        assert(0 <= k && k < right - left);\n\
    \        int node = 1;\n        while (node < _tree_base) {\n            Aggregate\
    \ left_result = range_query(2 * node, left, right);\n            if (k < left_result.count)\
    \ {\n                node *= 2;\n            } else {\n                k -= left_result.count;\n\
    \                node = 2 * node + 1;\n            }\n        }\n        int compressed\
    \ = node - _tree_base;\n        assert(0 <= compressed && compressed < _key_count);\n\
    \        return _compressed_keys[compressed];\n    }\n\n    T kth_largest(int\
    \ left, int right, int k) const {\n        assert(0 <= left && left <= right &&\
    \ right <= _size);\n        assert(0 <= k && k < right - left);\n        int node\
    \ = 1;\n        while (node < _tree_base) {\n            Aggregate right_result\
    \ = range_query(2 * node + 1, left, right);\n            if (k < right_result.count)\
    \ {\n                node = 2 * node + 1;\n            } else {\n            \
    \    k -= right_result.count;\n                node *= 2;\n            }\n   \
    \     }\n        int compressed = node - _tree_base;\n        assert(0 <= compressed\
    \ && compressed < _key_count);\n        return _compressed_keys[compressed];\n\
    \    }\n\n    std::optional<T> prev_value(int left, int right, T upper) const\
    \ {\n        assert(0 <= left && left <= right && right <= _size);\n        int\
    \ count = range_freq(left, right, upper);\n        if (count == 0) return std::nullopt;\n\
    \        return kth_smallest(left, right, count - 1);\n    }\n\n    std::optional<T>\
    \ next_value(int left, int right, T lower) const {\n        assert(0 <= left &&\
    \ left <= right && right <= _size);\n        int count = range_freq(left, right,\
    \ lower);\n        if (count == right - left) return std::nullopt;\n        return\
    \ kth_smallest(left, right, count);\n    }\n\n    Sum range_sum(int left, int\
    \ right) const {\n        assert(0 <= left && left <= right && right <= _size);\n\
    \        return range_query(1, left, right).sum;\n    }\n\n    Sum range_sum(int\
    \ left, int right, T upper) const {\n        assert(0 <= left && left <= right\
    \ && right <= _size);\n        int upper_index = int(\n            std::lower_bound(\n\
    \                _compressed_keys.begin(),\n                _compressed_keys.end(),\n\
    \                upper\n            ) - _compressed_keys.begin()\n        );\n\
    \        return key_range_query(left, right, 0, upper_index).sum;\n    }\n\n \
    \   Sum range_sum(int left, int right, T lower, T upper) const {\n        assert(0\
    \ <= left && left <= right && right <= _size);\n        if (!(lower < upper))\
    \ return Sum{};\n        int lower_index = int(\n            std::lower_bound(\n\
    \                _compressed_keys.begin(),\n                _compressed_keys.end(),\n\
    \                lower\n            ) - _compressed_keys.begin()\n        );\n\
    \        int upper_index = int(\n            std::lower_bound(\n             \
    \   _compressed_keys.begin(),\n                _compressed_keys.end(),\n     \
    \           upper\n            ) - _compressed_keys.begin()\n        );\n    \
    \    return key_range_query(\n            left,\n            right,\n        \
    \    lower_index,\n            upper_index\n        ).sum;\n    }\n\n    Sum sum_k_smallest(int\
    \ left, int right, int k) const {\n        assert(0 <= left && left <= right &&\
    \ right <= _size);\n        assert(0 <= k && k <= right - left);\n        if (k\
    \ == 0) return Sum{};\n        Sum result{};\n        int node = 1;\n        while\
    \ (node < _tree_base) {\n            Aggregate left_result = range_query(2 * node,\
    \ left, right);\n            if (k <= left_result.count) {\n                node\
    \ *= 2;\n            } else {\n                result = result + left_result.sum;\n\
    \                k -= left_result.count;\n                node = 2 * node + 1;\n\
    \            }\n        }\n        return result + sum_first_active(node, left,\
    \ right, k);\n    }\n\n    Sum sum_k_largest(int left, int right, int k) const\
    \ {\n        assert(0 <= left && left <= right && right <= _size);\n        assert(0\
    \ <= k && k <= right - left);\n        if (k == 0) return Sum{};\n        Sum\
    \ result{};\n        int node = 1;\n        while (node < _tree_base) {\n    \
    \        Aggregate right_result = range_query(2 * node + 1, left, right);\n  \
    \          if (k <= right_result.count) {\n                node = 2 * node + 1;\n\
    \            } else {\n                result = result + right_result.sum;\n \
    \               k -= right_result.count;\n                node *= 2;\n       \
    \     }\n        }\n        return result + sum_last_active(node, left, right,\
    \ k);\n    }\n\n    std::optional<int> min_count_smallest_sum_at_least(\n    \
    \    int left,\n        int right,\n        const Sum& target\n    ) const {\n\
    \        assert(0 <= left && left <= right && right <= _size);\n        assert(Sum{}\
    \ < target);\n        Aggregate available = range_query(1, left, right);\n   \
    \     if (available.sum < target) return std::nullopt;\n        int answer = 0;\n\
    \        Sum remaining = target;\n        int node = 1;\n        while (node <\
    \ _tree_base) {\n            Aggregate left_result = range_query(2 * node, left,\
    \ right);\n            if (!(left_result.sum < remaining)) {\n               \
    \ node *= 2;\n            } else {\n                answer += left_result.count;\n\
    \                remaining = remaining - left_result.sum;\n                node\
    \ = 2 * node + 1;\n            }\n        }\n        return answer + min_count_first_active_sum_at_least(\n\
    \                            node,\n                            left,\n      \
    \                      right,\n                            remaining\n       \
    \                 );\n    }\n\n    std::optional<int> min_count_largest_sum_at_least(\n\
    \        int left,\n        int right,\n        const Sum& target\n    ) const\
    \ {\n        assert(0 <= left && left <= right && right <= _size);\n        assert(Sum{}\
    \ < target);\n        Aggregate available = range_query(1, left, right);\n   \
    \     if (available.sum < target) return std::nullopt;\n        int answer = 0;\n\
    \        Sum remaining = target;\n        int node = 1;\n        while (node <\
    \ _tree_base) {\n            Aggregate right_result = range_query(2 * node + 1,\
    \ left, right);\n            if (!(right_result.sum < remaining)) {\n        \
    \        node = 2 * node + 1;\n            } else {\n                answer +=\
    \ right_result.count;\n                remaining = remaining - right_result.sum;\n\
    \                node *= 2;\n            }\n        }\n        return answer +\
    \ min_count_last_active_sum_at_least(\n                            node,\n   \
    \                         left,\n                            right,\n        \
    \                    remaining\n                        );\n    }\n};\n\ntemplate\
    \ <class T, class Weight>\nrequires (!std::same_as<T, Weight>)\nOfflinePointUpdateRangeOrderStatisticsSum(\n\
    \    const std::vector<T>&, const std::vector<Weight>&,\n    const std::vector<std::pair<int,\
    \ T>>&\n) -> OfflinePointUpdateRangeOrderStatisticsSum<T, Weight>;\n\n}  // namespace\
    \ ds\n}  // namespace m1une\n\n\n#line 1 \"utilities/fast_io.hpp\"\n\n\n\n#line\
    \ 5 \"utilities/fast_io.hpp\"\n#include <array>\n#include <cerrno>\n#include <charconv>\n\
    #line 9 \"utilities/fast_io.hpp\"\n#include <cstdio>\n#include <cstdlib>\n#include\
    \ <cstdint>\n#include <cstring>\n#include <iterator>\n#include <string>\n#include\
    \ <sys/stat.h>\n#line 18 \"utilities/fast_io.hpp\"\n#include <unistd.h>\n#line\
    \ 20 \"utilities/fast_io.hpp\"\n\nnamespace m1une {\nnamespace utilities {\n\n\
    struct FastOutput;\n\nnamespace internal {\n\n// Shared with the convenience helpers\
    \ in template.hpp.\ninline FastOutput* standard_output_instance = nullptr;\n\n\
    // Detect std::begin(x), std::end(x).\ntemplate <class T, class = void>\nstruct\
    \ is_range : std::false_type {};\n\ntemplate <class T>\nstruct is_range<T, std::void_t<\n\
    \    decltype(std::begin(std::declval<T&>())),\n    decltype(std::end(std::declval<T&>()))\n\
    >> : std::true_type {};\n\ntemplate <class T>\ninline constexpr bool is_range_v\
    \ = is_range<T>::value;\n\ntemplate <class T>\nusing range_reference_t = decltype(*std::begin(std::declval<T&>()));\n\
    \ntemplate <class T>\nusing range_value_t = std::remove_cv_t<std::remove_reference_t<range_reference_t<T>>>;\n\
    \ntemplate <class T, class = void>\nstruct range_stored_value {\n    using type\
    \ = range_value_t<T>;\n};\n\ntemplate <class T>\nstruct range_stored_value<T,\
    \ std::void_t<typename std::remove_cv_t<std::remove_reference_t<T>>::value_type>>\
    \ {\n    using type = typename std::remove_cv_t<std::remove_reference_t<T>>::value_type;\n\
    };\n\ntemplate <class T>\nusing range_stored_value_t = typename range_stored_value<T>::type;\n\
    \n// Treat strings and C strings as scalar output objects, not as ranges.\ntemplate\
    \ <class T>\nstruct is_char_array : std::false_type {};\n\ntemplate <class T,\
    \ std::size_t N>\nstruct is_char_array<T[N]>\n    : std::bool_constant<std::is_same_v<std::remove_cv_t<T>,\
    \ char>> {};\n\ntemplate <class T>\nstruct is_string_like\n    : std::bool_constant<\n\
    \          std::is_same_v<std::decay_t<T>, std::string>\n          || std::is_same_v<std::decay_t<T>,\
    \ const char*>\n          || std::is_same_v<std::decay_t<T>, char*>\n        \
    \  || is_char_array<std::remove_reference_t<T>>::value\n      > {};\n\ntemplate\
    \ <class T>\ninline constexpr bool is_string_like_v = is_string_like<T>::value;\n\
    \n// ModInt-like type: x.val() is printable, and x can be assigned from long long.\n\
    template <class T, class = void>\nstruct has_val_method : std::false_type {};\n\
    \ntemplate <class T>\nstruct has_val_method<T, std::void_t<decltype(std::declval<const\
    \ T&>().val())>>\n    : std::true_type {};\n\ntemplate <class T>\ninline constexpr\
    \ bool has_val_method_v = has_val_method<T>::value;\n\ntemplate <class T, class\
    \ = void>\nstruct has_static_mod_raw : std::false_type {};\n\ntemplate <class\
    \ T>\nstruct has_static_mod_raw<\n    T, std::void_t<decltype(T::mod()), decltype(T::raw(std::declval<uint32_t>()))>>\n\
    \    : std::true_type {};\n\ntemplate <class T>\ninline constexpr bool has_static_mod_raw_v\
    \ = has_static_mod_raw<T>::value;\n\n// libstdc++ before GCC 16 does not classify\
    \ __int128 as an integral type in\n// strict ISO modes such as -std=c++23. Keep\
    \ the fast-I/O interface independent\n// of that implementation detail.\ntemplate\
    \ <class T>\ninline constexpr bool is_integral_v =\n    std::is_integral_v<T>\n\
    \    || std::is_same_v<std::remove_cv_t<T>, __int128_t>\n    || std::is_same_v<std::remove_cv_t<T>,\
    \ __uint128_t>;\n\ntemplate <class T>\ninline constexpr bool is_signed_v =\n \
    \   std::is_signed_v<T>\n    || std::is_same_v<std::remove_cv_t<T>, __int128_t>;\n\
    \ntemplate <class T>\nstruct make_unsigned {\n    using type = std::make_unsigned_t<T>;\n\
    };\n\ntemplate <>\nstruct make_unsigned<__int128_t> {\n    using type = __uint128_t;\n\
    };\n\ntemplate <>\nstruct make_unsigned<__uint128_t> {\n    using type = __uint128_t;\n\
    };\n\ntemplate <class T>\nusing make_unsigned_t = typename make_unsigned<std::remove_cv_t<T>>::type;\n\
    \n}  // namespace internal\n\nstruct FastInput {\n    static constexpr int buffer_size\
    \ = 1 << 20;\n\n   private:\n    std::FILE* _stream;\n    char _buffer[buffer_size];\n\
    \    int _position;\n    int _length;\n    int _file_descriptor;\n    bool _streaming;\n\
    \n    bool refill() {\n        _position = 0;\n        if (_streaming) {\n   \
    \         ssize_t length;\n            do {\n                length = ::read(_file_descriptor,\
    \ _buffer, buffer_size);\n            } while (length < 0 && errno == EINTR);\n\
    \            if (length <= 0) {\n                _length = 0;\n              \
    \  return false;\n            }\n            _length = int(length);\n        }\
    \ else {\n            _length = int(std::fread(_buffer, 1, buffer_size, _stream));\n\
    \        }\n        return _length != 0;\n    }\n\n    template <class T>\n  \
    \  bool read_integer_from_stream(T& value) {\n        if (!skip_spaces()) return\
    \ false;\n        int c = read_char_raw();\n\n        bool negative = false;\n\
    \        if (c == '-') {\n            negative = true;\n            c = read_char_raw();\n\
    \        }\n\n        if constexpr (internal::is_signed_v<T>) {\n            T\
    \ result = 0;\n            while ('0' <= c && c <= '9') {\n                result\
    \ = negative ? result * 10 - (c - '0')\n                                  : result\
    \ * 10 + (c - '0');\n                c = read_char_raw();\n            }\n   \
    \         value = result;\n        } else {\n            T result = 0;\n     \
    \       while ('0' <= c && c <= '9') {\n                result = result * 10 +\
    \ T(c - '0');\n                c = read_char_raw();\n            }\n         \
    \   value = negative ? T(0) - result : result;\n        }\n        return true;\n\
    \    }\n\n    bool prepare_number() {\n        if (_length - _position >= 64)\
    \ return true;\n        const int remaining = _length - _position;\n        if\
    \ (remaining > 0) std::memmove(_buffer, _buffer + _position, remaining);\n   \
    \     const int added = int(std::fread(_buffer + remaining, 1, buffer_size - remaining,\
    \ _stream));\n        _position = 0;\n        _length = remaining + added;\n \
    \       if (_length < buffer_size) _buffer[_length] = '\\0';\n        return _length\
    \ != 0;\n    }\n\n   public:\n    explicit FastInput(std::FILE* stream = stdin)\n\
    \        : _stream(stream),\n          _position(0),\n          _length(0),\n\
    \          _file_descriptor(::fileno(stream)),\n          _streaming([&] {\n \
    \             struct stat status;\n              return _file_descriptor >= 0\n\
    \                     && ::fstat(_file_descriptor, &status) == 0\n           \
    \          && !S_ISREG(status.st_mode);\n          }()) {}\n\n    FastInput(const\
    \ FastInput&) = delete;\n    FastInput& operator=(const FastInput&) = delete;\n\
    \n    int read_char_raw() {\n        if (_position == _length && !refill()) return\
    \ EOF;\n        return _buffer[_position++];\n    }\n\n    bool skip_spaces()\
    \ {\n        int c = read_char_raw();\n        while (c != EOF && c <= ' ') c\
    \ = read_char_raw();\n        if (c == EOF) return false;\n        --_position;\n\
    \        return true;\n    }\n\n    bool read(char& value) {\n        if (!skip_spaces())\
    \ return false;\n        value = char(read_char_raw());\n        return true;\n\
    \    }\n\n    bool read(std::string& value) {\n        if (!skip_spaces()) return\
    \ false;\n        value.clear();\n        while (true) {\n            const int\
    \ begin = _position;\n            while (_position < _length &&\n            \
    \       static_cast<unsigned char>(_buffer[_position]) > ' ') {\n            \
    \    ++_position;\n            }\n            value.append(_buffer + begin, _position\
    \ - begin);\n            if (_position < _length) {\n                ++_position;\n\
    \                return true;\n            }\n            if (!refill()) return\
    \ true;\n        }\n    }\n\n    bool read(bool& value) {\n        int x;\n  \
    \      if (!read(x)) return false;\n        value = x != 0;\n        return true;\n\
    \    }\n\n    template <class T>\n    std::enable_if_t<\n        internal::is_integral_v<T>\n\
    \            && !std::is_same_v<std::remove_cv_t<T>, bool>\n            && !std::is_same_v<std::remove_cv_t<T>,\
    \ char>,\n        bool\n    >\n    read(T& value) {\n        if (_streaming) return\
    \ read_integer_from_stream(value);\n        if (!prepare_number()) return false;\n\
    \        int c = static_cast<unsigned char>(_buffer[_position++]);\n        while\
    \ (c <= ' ') c = static_cast<unsigned char>(_buffer[_position++]);\n\n       \
    \ bool negative = false;\n        if (c == '-') {\n            negative = true;\n\
    \            c = static_cast<unsigned char>(_buffer[_position++]);\n        }\n\
    \n        if constexpr (internal::is_signed_v<T>) {\n            T result = 0;\n\
    \            while ('0' <= c && c <= '9') {\n                const int first =\
    \ c - '0';\n                const int second = static_cast<unsigned char>(_buffer[_position])\
    \ - '0';\n                if (0 <= second && second <= 9) {\n                \
    \    result = negative ? result * 100 - (first * 10 + second)\n              \
    \                        : result * 100 + (first * 10 + second);\n           \
    \         ++_position;\n                } else {\n                    result =\
    \ negative ? result * 10 - first : result * 10 + first;\n                }\n \
    \               c = static_cast<unsigned char>(_buffer[_position++]);\n      \
    \      }\n            value = result;\n        } else {\n            T result\
    \ = 0;\n            while ('0' <= c && c <= '9') {\n                const unsigned\
    \ first = unsigned(c - '0');\n                const int second = static_cast<unsigned\
    \ char>(_buffer[_position]) - '0';\n                if (0 <= second && second\
    \ <= 9) {\n                    result = result * 100 + T(first * 10 + unsigned(second));\n\
    \                    ++_position;\n                } else {\n                \
    \    result = result * 10 + T(first);\n                }\n                c =\
    \ static_cast<unsigned char>(_buffer[_position++]);\n            }\n         \
    \   value = negative ? T(0) - result : result;\n        }\n        if (_position\
    \ > _length) _position = _length;\n        return true;\n    }\n\n    template\
    \ <class T>\n    std::enable_if_t<std::is_floating_point_v<T>, bool>\n    read(T&\
    \ value) {\n        if (!skip_spaces()) return false;\n        int c = read_char_raw();\n\
    \        bool negative = false;\n        if (c == '-' || c == '+') {\n       \
    \     negative = c == '-';\n            c = read_char_raw();\n        }\n\n  \
    \      long double result = 0;\n        while ('0' <= c && c <= '9') {\n     \
    \       result = result * 10 + (c - '0');\n            c = read_char_raw();\n\
    \        }\n        if (c == '.') {\n            long double place = 0.1L;\n \
    \           c = read_char_raw();\n            while ('0' <= c && c <= '9') {\n\
    \                result += (c - '0') * place;\n                place *= 0.1L;\n\
    \                c = read_char_raw();\n            }\n        }\n        if (c\
    \ == 'e' || c == 'E') {\n            c = read_char_raw();\n            bool exponent_negative\
    \ = false;\n            if (c == '-' || c == '+') {\n                exponent_negative\
    \ = c == '-';\n                c = read_char_raw();\n            }\n         \
    \   int exponent = 0;\n            while ('0' <= c && c <= '9') {\n          \
    \      exponent = exponent * 10 + (c - '0');\n                c = read_char_raw();\n\
    \            }\n            long double scale = 1;\n            long double power\
    \ = 10;\n            while (exponent > 0) {\n                if (exponent & 1)\
    \ scale *= power;\n                power *= power;\n                exponent >>=\
    \ 1;\n            }\n            result = exponent_negative ? result / scale :\
    \ result * scale;\n        }\n        value = static_cast<T>(negative ? -result\
    \ : result);\n        return true;\n    }\n\n    template <class T>\n    std::enable_if_t<\n\
    \        internal::has_val_method_v<T>\n            && !internal::is_integral_v<T>\n\
    \            && !internal::is_range_v<T>,\n        bool\n    >\n    read(T& value)\
    \ {\n        long long x;\n        if (!read(x)) return false;\n        if constexpr\
    \ (internal::has_static_mod_raw_v<T>) {\n            if (x >= 0 && uint64_t(x)\
    \ < uint64_t(T::mod())) {\n                value = T::raw(uint32_t(x));\n    \
    \        } else {\n                value = T(x);\n            }\n        } else\
    \ {\n            value = T(x);\n        }\n        return true;\n    }\n\n   \
    \ template <class First, class Second>\n    bool read(std::pair<First, Second>&\
    \ value) {\n        if (!read(value.first)) return false;\n        return read(value.second);\n\
    \    }\n\n    template <class Range>\n    std::enable_if_t<\n        internal::is_range_v<Range>\n\
    \            && !internal::is_string_like_v<Range>,\n        bool\n    >\n   \
    \ read(Range& range) {\n        using StoredValue = internal::range_stored_value_t<Range>;\n\
    \        constexpr bool nested = internal::is_range_v<StoredValue>\n         \
    \                       && !internal::is_string_like_v<StoredValue>;\n\n     \
    \   for (auto&& value : range) {\n            if constexpr (std::is_same_v<StoredValue,\
    \ bool> && !nested) {\n                bool x;\n                if (!read(x))\
    \ return false;\n                value = x;\n            } else {\n          \
    \      if (!read(value)) return false;\n            }\n        }\n        return\
    \ true;\n    }\n\n    template <class First, class Second, class... Rest>\n  \
    \  bool read(First& first, Second& second, Rest&... rest) {\n        if (!read(first))\
    \ return false;\n        return read(second, rest...);\n    }\n\n    template\
    \ <class T>\n    FastInput& operator>>(T& value) {\n        if (!read(value))\
    \ std::abort();\n        return *this;\n    }\n};\n\nstruct FastOutput {\n   \
    \ static constexpr int buffer_size = 1 << 20;\n\n   private:\n    inline static\
    \ const auto digit_quads = [] {\n        std::array<char, 40000> result{};\n \
    \       for (int i = 0; i < 10000; i++) {\n            int value = i;\n      \
    \      for (int j = 3; j >= 0; j--) {\n                result[4 * i + j] = char('0'\
    \ + value % 10);\n                value /= 10;\n            }\n        }\n   \
    \     return result;\n    }();\n\n    std::FILE* _stream;\n    char _buffer[buffer_size];\n\
    \    int _position;\n    int _precision;\n    std::chars_format _float_format;\n\
    \    char _range_separator;\n    std::string* _capture = nullptr;\n\n    template\
    \ <class T>\n    std::string format_cell(const T& value) {\n        std::string\
    \ result;\n        struct CaptureGuard {\n            std::string*& target;\n\
    \            std::string* previous;\n            ~CaptureGuard() { target = previous;\
    \ }\n        } guard{_capture, _capture};\n        _capture = &result;\n     \
    \   write(value);\n        return result;\n    }\n\n    template <class Matrix>\n\
    \    void write_aligned_matrix(const Matrix& matrix) {\n        std::vector<std::vector<std::string>>\
    \ rows;\n        std::vector<std::size_t> widths;\n        for (const auto& row\
    \ : matrix) {\n            auto& cells = rows.emplace_back();\n            std::size_t\
    \ column = 0;\n            for (const auto& value : row) {\n                cells.push_back(format_cell(value));\n\
    \                if (column == widths.size()) widths.push_back(0);\n         \
    \       widths[column] = std::max(widths[column], cells.back().size());\n    \
    \            ++column;\n            }\n        }\n        bool first = true;\n\
    \        for (const auto& row : rows) {\n            if (!first) write_char('\\\
    n');\n            first = false;\n            for (std::size_t column = 0; column\
    \ < row.size(); ++column) {\n                if (column != 0) write_char(_range_separator);\n\
    \                for (std::size_t padding = row[column].size();\n            \
    \         padding < widths[column]; ++padding) {\n                    write_char('\
    \ ');\n                }\n                write(row[column]);\n            }\n\
    \        }\n    }\n\n   public:\n    explicit FastOutput(std::FILE* stream = stdout)\n\
    \        : _stream(stream),\n          _position(0),\n          _precision(6),\n\
    \          _float_format(std::chars_format::general),\n          _range_separator('\
    \ ') {\n        if (_stream == stdout\n            && internal::standard_output_instance\
    \ == nullptr) {\n            internal::standard_output_instance = this;\n    \
    \    }\n    }\n\n    FastOutput(const FastOutput&) = delete;\n    FastOutput&\
    \ operator=(const FastOutput&) = delete;\n\n    ~FastOutput() {\n        flush();\n\
    \        if (internal::standard_output_instance == this) {\n            internal::standard_output_instance\
    \ = nullptr;\n        }\n    }\n\n    void flush() {\n        if (_position !=\
    \ 0) {\n            std::fwrite(_buffer, 1, _position, _stream);\n           \
    \ _position = 0;\n        }\n        std::fflush(_stream);\n    }\n\n    void\
    \ write_char(char c) {\n        if (_capture != nullptr) {\n            _capture->push_back(c);\n\
    \            return;\n        }\n        if (_position == buffer_size) flush();\n\
    \        _buffer[_position++] = c;\n    }\n\n    void write(const char* s) {\n\
    \        while (*s != '\\0') write_char(*s++);\n    }\n\n    void write(const\
    \ std::string& s) {\n        if (_capture != nullptr) {\n            _capture->append(s);\n\
    \            return;\n        }\n        std::size_t position = 0;\n        while\
    \ (position < s.size()) {\n            if (_position == buffer_size) flush();\n\
    \            const std::size_t copied =\n                std::min<std::size_t>(buffer_size\
    \ - _position, s.size() - position);\n            std::memcpy(_buffer + _position,\
    \ s.data() + position, copied);\n            _position += int(copied);\n     \
    \       position += copied;\n        }\n    }\n\n    void write(char c) {\n  \
    \      write_char(c);\n    }\n\n    void write(bool value) {\n        write_char(value\
    \ ? '1' : '0');\n    }\n\n    template <class T>\n    std::enable_if_t<std::is_floating_point_v<T>>\n\
    \    write(T value) {\n        char digits[128];\n        auto [end, error] =\
    \ std::to_chars(\n            digits,\n            digits + sizeof(digits),\n\
    \            value,\n            _float_format,\n            _precision\n    \
    \    );\n        if (error != std::errc()) std::abort();\n        for (const char*\
    \ pointer = digits; pointer != end; pointer++) {\n            write_char(*pointer);\n\
    \        }\n    }\n\n    template <class T>\n    std::enable_if_t<\n        internal::is_integral_v<T>\n\
    \            && !std::is_same_v<std::remove_cv_t<T>, bool>\n            && !std::is_same_v<std::remove_cv_t<T>,\
    \ char>\n    >\n    write(T value) {\n        using Raw = std::remove_cv_t<T>;\n\
    \        using Unsigned = internal::make_unsigned_t<Raw>;\n\n        Unsigned\
    \ magnitude;\n        if constexpr (internal::is_signed_v<Raw>) {\n          \
    \  if (value < 0) {\n                write_char('-');\n                magnitude\
    \ = Unsigned(0) - Unsigned(value);\n            } else {\n                magnitude\
    \ = Unsigned(value);\n            }\n        } else {\n            magnitude =\
    \ value;\n        }\n\n        if (magnitude == 0) {\n            write_char('0');\n\
    \            return;\n        }\n\n        unsigned chunks[16];\n        int count\
    \ = 0;\n        while (magnitude >= 10000) {\n            const Unsigned quotient\
    \ = magnitude / 10000;\n            chunks[count++] = unsigned(magnitude - quotient\
    \ * 10000);\n            magnitude = quotient;\n        }\n        if (_capture\
    \ == nullptr && _position > buffer_size - 64) flush();\n        char captured[64];\n\
    \        char* const begin = _capture != nullptr ? captured : _buffer + _position;\n\
    \        char* destination = begin;\n        const unsigned leading = unsigned(magnitude);\n\
    \        const char* first = digit_quads.data() + 4 * leading;\n        int skip\
    \ = leading < 10 ? 3 : leading < 100 ? 2 : leading < 1000 ? 1 : 0;\n        for\
    \ (; skip < 4; skip++) *destination++ = first[skip];\n        while (count--)\
    \ {\n            const char* digits = digit_quads.data() + 4 * chunks[count];\n\
    \            std::memcpy(destination, digits, 4);\n            destination +=\
    \ 4;\n        }\n        if (_capture != nullptr) {\n            _capture->append(begin,\
    \ destination - begin);\n        } else {\n            _position += int(destination\
    \ - begin);\n        }\n    }\n\n    template <class T>\n    std::enable_if_t<\n\
    \        internal::has_val_method_v<T>\n            && !internal::is_integral_v<T>\n\
    \            && !internal::is_range_v<T>\n    >\n    write(const T& value) {\n\
    \        write(value.val());\n    }\n\n    template <class First, class Second>\n\
    \    void write(const std::pair<First, Second>& value) {\n        write(value.first);\n\
    \        write_char(' ');\n        write(value.second);\n    }\n\n    template\
    \ <class Range>\n    std::enable_if_t<\n        internal::is_range_v<Range>\n\
    \            && !internal::is_string_like_v<Range>\n    >\n    write(const Range&\
    \ range) {\n        using StoredValue = internal::range_stored_value_t<const Range>;\n\
    \        constexpr bool nested = internal::is_range_v<StoredValue>\n         \
    \                       && !internal::is_string_like_v<StoredValue>;\n\n     \
    \   bool first = true;\n        for (const auto& value : range) {\n          \
    \  if (!first) write_char(nested ? '\\n' : _range_separator);\n            first\
    \ = false;\n            if constexpr (std::is_same_v<StoredValue, bool> && !nested)\
    \ {\n                write(static_cast<bool>(value));\n            } else {\n\
    \                write(value);\n            }\n        }\n    }\n\n    template\
    \ <class First, class... Rest>\n    void print(const First& first, const Rest&...\
    \ rest) {\n        write(first);\n        ((write_char(' '), write(rest)), ...);\n\
    \    }\n\n    void println() {\n        write_char('\\n');\n    }\n\n    void\
    \ set_precision(int precision) {\n        _precision = precision;\n    }\n\n \
    \   void set_fixed(int precision = 6) {\n        _float_format = std::chars_format::fixed;\n\
    \        _precision = precision;\n    }\n\n    void set_general(int precision\
    \ = 6) {\n        _float_format = std::chars_format::general;\n        _precision\
    \ = precision;\n    }\n\n    void set_range_separator(char separator) {\n    \
    \    _range_separator = separator;\n    }\n\n    template <class Matrix>\n   \
    \ void write_aligned(const Matrix& matrix) {\n        using Row = internal::range_stored_value_t<const\
    \ Matrix>;\n        using Cell = internal::range_stored_value_t<const Row>;\n\
    \        static_assert(internal::is_range_v<Row> && !internal::is_string_like_v<Row>,\n\
    \                      \"write_aligned requires a two-dimensional range\");\n\
    \        static_assert(!internal::is_range_v<Cell> || internal::is_string_like_v<Cell>,\n\
    \                      \"write_aligned requires scalar cells\");\n        write_aligned_matrix(matrix);\n\
    \    }\n\n    template <class Matrix>\n    void println_aligned(const Matrix&\
    \ matrix) {\n        write_aligned(matrix);\n        write_char('\\n');\n    }\n\
    \n    template <class... Args>\n    void println(const Args&... args) {\n    \
    \    print(args...);\n        write_char('\\n');\n    }\n\n    template <class\
    \ T>\n    FastOutput& operator<<(const T& value) {\n        write(value);\n  \
    \      return *this;\n    }\n};\n\n}  // namespace utilities\n}  // namespace\
    \ m1une\n\n\n#line 5 \"verify/ds/range_query/offline_point_update_range_order_statistics_sum.test.cpp\"\
    \n\n#line 10 \"verify/ds/range_query/offline_point_update_range_order_statistics_sum.test.cpp\"\
    \n#include <random>\n#line 14 \"verify/ds/range_query/offline_point_update_range_order_statistics_sum.test.cpp\"\
    \n\nnamespace {\n\nvoid test_sum_types() {\n    using m1une::ds::OfflinePointUpdateRangeOrderStatisticsSum;\n\
    \    const std::vector<int> billion(3, 1'000'000'000);\n    const std::vector<int>\
    \ keys = {0, 1, 0};\n    OfflinePointUpdateRangeOrderStatisticsSum<int> values(billion,\
    \ {});\n    OfflinePointUpdateRangeOrderStatisticsSum<int> weighted(keys, billion,\
    \ {});\n    OfflinePointUpdateRangeOrderStatisticsSum deduced(keys, billion, {});\n\
    \    static_assert(std::is_same_v<decltype(deduced), decltype(values)>);\n   \
    \ static_assert(std::is_same_v<decltype(values.range_sum(0, 3)), long long>);\n\
    \    assert(values.range_sum(0, 3) == 3'000'000'000LL);\n    assert(weighted.sum_k_smallest(0,\
    \ 3, 3) == 3'000'000'000LL);\n    assert(weighted.range_sum(0, 3, 1) == 2'000'000'000LL);\n\
    \n    OfflinePointUpdateRangeOrderStatisticsSum<int, int> narrow(keys, {});\n\
    \    static_assert(std::is_same_v<decltype(narrow.range_sum(0, 3)), int>);\n \
    \   assert(narrow.range_sum(0, 3) == 1);\n}\n\nvoid test_weight_replacement()\
    \ {\n    using Tree = m1une::ds::OfflinePointUpdateRangeOrderStatisticsSum<int>;\n\
    \    constexpr auto low = std::numeric_limits<long long>::min();\n    constexpr\
    \ auto high = std::numeric_limits<long long>::max();\n    Tree tree(std::vector<int>{0},\
    \ std::vector<long long>{low}, {});\n    for (long long weight : {0LL, low, high,\
    \ low, 0LL}) {\n        tree.set_weight(0, weight);\n        assert(tree.weight(0)\
    \ == weight);\n        assert(tree.range_sum(0, 1) == weight);\n        assert(tree.sum_k_smallest(0,\
    \ 1, 1) == weight);\n    }\n\n    // Removing -1 before adding -2 would temporarily\
    \ exceed the sum type.\n    std::vector<int> keys(4, 0);\n    std::vector<long\
    \ long> weights = {-1, high, 1, 0};\n    Tree same_sign(keys, weights, {});\n\
    \    same_sign.set_weight(0, -2);\n    assert(same_sign.range_sum(0, 4) == high\
    \ - 1);\n}\n\nusing Tree = m1une::ds::OfflinePointUpdateRangeOrderStatisticsSum<int,\
    \ long long>;\n\nvoid check_range(\n    const Tree& tree, const std::vector<int>&\
    \ keys,\n    const std::vector<long long>& weights, int left, int right,\n   \
    \ int lower, int upper\n) {\n    std::vector<std::pair<int, int>> order;\n   \
    \ long long total = 0, below_sum = 0, between_sum = 0;\n    int below = 0, between\
    \ = 0;\n    std::optional<int> prev, next;\n    for (int i = left; i < right;\
    \ ++i) {\n        order.emplace_back(keys[i], i);\n        total += weights[i];\n\
    \        if (keys[i] < upper) {\n            ++below;\n            below_sum +=\
    \ weights[i];\n            if (!prev || *prev < keys[i]) prev = keys[i];\n   \
    \     }\n        if (lower <= keys[i] && keys[i] < upper) {\n            ++between;\n\
    \            between_sum += weights[i];\n        }\n        if (lower <= keys[i]\
    \ && (!next || keys[i] < *next)) next = keys[i];\n    }\n    assert(tree.rank(lower,\
    \ right) ==\n           std::count(keys.begin(), keys.begin() + right, lower));\n\
    \    assert(tree.range_freq(left, right, upper) == below);\n    assert(tree.range_freq(left,\
    \ right, lower, upper) == between);\n    assert(tree.range_sum(left, right) ==\
    \ total);\n    assert(tree.range_sum(left, right, upper) == below_sum);\n    assert(tree.range_sum(left,\
    \ right, lower, upper) == between_sum);\n    assert(tree.prev_value(left, right,\
    \ upper) == prev);\n    assert(tree.next_value(left, right, lower) == next);\n\
    \n    std::sort(order.begin(), order.end());\n    bool nonnegative = std::all_of(weights.begin(),\
    \ weights.end(),\n                                   [](long long w) { return\
    \ w >= 0; });\n    for (bool largest : {false, true}) {\n        if (largest)\
    \ std::reverse(order.begin(), order.end());\n        auto min_count = [&](long\
    \ long target) {\n            return largest ? tree.min_count_largest_sum_at_least(left,\
    \ right, target)\n                           : tree.min_count_smallest_sum_at_least(left,\
    \ right, target);\n        };\n        long long sum = 0;\n        for (int k\
    \ = 0; k <= right - left; ++k) {\n            assert((largest ? tree.sum_k_largest(left,\
    \ right, k)\n                            : tree.sum_k_smallest(left, right, k))\
    \ == sum);\n            if (k == right - left) break;\n            auto [key,\
    \ position] = order[k];\n            assert((largest ? tree.kth_largest(left,\
    \ right, k)\n                            : tree.kth_smallest(left, right, k))\
    \ == key);\n            if (nonnegative && weights[position] > 0) {\n        \
    \        // Both ends of the target interval must give the first such k.\n   \
    \             assert(min_count(sum + 1) == k + 1);\n                assert(min_count(sum\
    \ + weights[position]) == k + 1);\n            }\n            sum += weights[position];\n\
    \        }\n        if (nonnegative) assert(!min_count(total + 1));\n    }\n}\n\
    \nvoid test_randomized() {\n    std::mt19937 rng(712367);\n    for (int n = 0;\
    \ n <= 16; ++n) {\n        for (bool allow_negative : {false, true}) {\n     \
    \       std::vector<int> keys(n);\n            std::vector<long long> weights(n);\n\
    \            std::vector<std::pair<int, int>> candidates;\n            for (int\
    \ i = 0; i < n; ++i) {\n                keys[i] = int(rng() % 5) - 2;\n      \
    \          weights[i] = i % 3 == 1 ? 1LL << 34 : 0;\n                for (int\
    \ j = 0; j < 4; ++j) {\n                    candidates.emplace_back(i, int(rng()\
    \ % 7) - 3);\n                }\n            }\n            Tree tree(keys, weights,\
    \ candidates);\n            assert(tree.size() == n && tree.empty() == (n == 0));\n\
    \            check_range(tree, keys, weights, 0, n, -1, 2);\n            for (int\
    \ step = 0; n && step < 50; ++step) {\n                auto [i, key] = candidates[rng()\
    \ % candidates.size()];\n                long long w = int(rng() % 9) - (allow_negative\
    \ ? 4 : 0);\n                switch (step % 5) {\n                    case 0:\n\
    \                        if (key < 0 && !allow_negative) continue;\n         \
    \               tree.set(i, key);\n                        keys[i] = key;\n  \
    \                      weights[i] = key;\n                        break;\n   \
    \                 case 1:\n                        tree.set(i, key, w);\n    \
    \                    keys[i] = key;\n                        weights[i] = w;\n\
    \                        break;\n                    case 2:\n               \
    \         tree.set_value(i, key);\n                        keys[i] = key;\n  \
    \                      break;\n                    case 3:\n                 \
    \       tree.set_weight(i, w);\n                        weights[i] = w;\n    \
    \                    break;\n                    case 4:\n                   \
    \     tree.add_weight(i, w - weights[i]);\n                        weights[i]\
    \ = w;\n                        break;\n                }\n                assert(tree[i]\
    \ == keys[i] && tree.weight(i) == weights[i]);\n                assert(tree.get(i)\
    \ == std::make_pair(keys[i], weights[i]));\n                int left = rng() %\
    \ (n + 1), right = rng() % (n + 1);\n                if (left > right) std::swap(left,\
    \ right);\n                int lower = int(rng() % 9) - 4, upper = int(rng() %\
    \ 9) - 4;\n                check_range(tree, keys, weights, left, right, lower,\
    \ upper);\n                check_range(tree, keys, weights, 0, n, lower, upper);\n\
    \            }\n        }\n    }\n}\n\nstruct Query {\n    int type, left, right,\
    \ value;\n};\n\n}  // namespace\n\nint main() {\n    test_sum_types();\n    test_weight_replacement();\n\
    \    test_randomized();\n    m1une::utilities::FastInput input;\n    m1une::utilities::FastOutput\
    \ output;\n    int n, q;\n    input >> n >> q;\n    std::vector<int> values(n);\n\
    \    for (int& value : values) input >> value;\n    std::vector<Query> queries(q);\n\
    \    std::vector<std::pair<int, int>> candidates;\n    for (auto& [type, left,\
    \ right, value] : queries) {\n        input >> type >> left;\n        if (type\
    \ == 1) input >> right;\n        input >> value;\n        if (type == 0) candidates.emplace_back(left,\
    \ value);\n    }\n    Tree tree(values, candidates);\n    for (auto [type, left,\
    \ right, value] : queries) {\n        if (type == 0) tree.set(left, value);\n\
    \        else output << tree.rank(value, left, right) << '\\n';\n    }\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/point_set_range_frequency\"\
    \n\n#include \"../../../ds/range_query/offline_point_update_range_order_statistics_sum.hpp\"\
    \n#include \"../../../utilities/fast_io.hpp\"\n\n#include <algorithm>\n#include\
    \ <cassert>\n#include <limits>\n#include <optional>\n#include <random>\n#include\
    \ <type_traits>\n#include <utility>\n#include <vector>\n\nnamespace {\n\nvoid\
    \ test_sum_types() {\n    using m1une::ds::OfflinePointUpdateRangeOrderStatisticsSum;\n\
    \    const std::vector<int> billion(3, 1'000'000'000);\n    const std::vector<int>\
    \ keys = {0, 1, 0};\n    OfflinePointUpdateRangeOrderStatisticsSum<int> values(billion,\
    \ {});\n    OfflinePointUpdateRangeOrderStatisticsSum<int> weighted(keys, billion,\
    \ {});\n    OfflinePointUpdateRangeOrderStatisticsSum deduced(keys, billion, {});\n\
    \    static_assert(std::is_same_v<decltype(deduced), decltype(values)>);\n   \
    \ static_assert(std::is_same_v<decltype(values.range_sum(0, 3)), long long>);\n\
    \    assert(values.range_sum(0, 3) == 3'000'000'000LL);\n    assert(weighted.sum_k_smallest(0,\
    \ 3, 3) == 3'000'000'000LL);\n    assert(weighted.range_sum(0, 3, 1) == 2'000'000'000LL);\n\
    \n    OfflinePointUpdateRangeOrderStatisticsSum<int, int> narrow(keys, {});\n\
    \    static_assert(std::is_same_v<decltype(narrow.range_sum(0, 3)), int>);\n \
    \   assert(narrow.range_sum(0, 3) == 1);\n}\n\nvoid test_weight_replacement()\
    \ {\n    using Tree = m1une::ds::OfflinePointUpdateRangeOrderStatisticsSum<int>;\n\
    \    constexpr auto low = std::numeric_limits<long long>::min();\n    constexpr\
    \ auto high = std::numeric_limits<long long>::max();\n    Tree tree(std::vector<int>{0},\
    \ std::vector<long long>{low}, {});\n    for (long long weight : {0LL, low, high,\
    \ low, 0LL}) {\n        tree.set_weight(0, weight);\n        assert(tree.weight(0)\
    \ == weight);\n        assert(tree.range_sum(0, 1) == weight);\n        assert(tree.sum_k_smallest(0,\
    \ 1, 1) == weight);\n    }\n\n    // Removing -1 before adding -2 would temporarily\
    \ exceed the sum type.\n    std::vector<int> keys(4, 0);\n    std::vector<long\
    \ long> weights = {-1, high, 1, 0};\n    Tree same_sign(keys, weights, {});\n\
    \    same_sign.set_weight(0, -2);\n    assert(same_sign.range_sum(0, 4) == high\
    \ - 1);\n}\n\nusing Tree = m1une::ds::OfflinePointUpdateRangeOrderStatisticsSum<int,\
    \ long long>;\n\nvoid check_range(\n    const Tree& tree, const std::vector<int>&\
    \ keys,\n    const std::vector<long long>& weights, int left, int right,\n   \
    \ int lower, int upper\n) {\n    std::vector<std::pair<int, int>> order;\n   \
    \ long long total = 0, below_sum = 0, between_sum = 0;\n    int below = 0, between\
    \ = 0;\n    std::optional<int> prev, next;\n    for (int i = left; i < right;\
    \ ++i) {\n        order.emplace_back(keys[i], i);\n        total += weights[i];\n\
    \        if (keys[i] < upper) {\n            ++below;\n            below_sum +=\
    \ weights[i];\n            if (!prev || *prev < keys[i]) prev = keys[i];\n   \
    \     }\n        if (lower <= keys[i] && keys[i] < upper) {\n            ++between;\n\
    \            between_sum += weights[i];\n        }\n        if (lower <= keys[i]\
    \ && (!next || keys[i] < *next)) next = keys[i];\n    }\n    assert(tree.rank(lower,\
    \ right) ==\n           std::count(keys.begin(), keys.begin() + right, lower));\n\
    \    assert(tree.range_freq(left, right, upper) == below);\n    assert(tree.range_freq(left,\
    \ right, lower, upper) == between);\n    assert(tree.range_sum(left, right) ==\
    \ total);\n    assert(tree.range_sum(left, right, upper) == below_sum);\n    assert(tree.range_sum(left,\
    \ right, lower, upper) == between_sum);\n    assert(tree.prev_value(left, right,\
    \ upper) == prev);\n    assert(tree.next_value(left, right, lower) == next);\n\
    \n    std::sort(order.begin(), order.end());\n    bool nonnegative = std::all_of(weights.begin(),\
    \ weights.end(),\n                                   [](long long w) { return\
    \ w >= 0; });\n    for (bool largest : {false, true}) {\n        if (largest)\
    \ std::reverse(order.begin(), order.end());\n        auto min_count = [&](long\
    \ long target) {\n            return largest ? tree.min_count_largest_sum_at_least(left,\
    \ right, target)\n                           : tree.min_count_smallest_sum_at_least(left,\
    \ right, target);\n        };\n        long long sum = 0;\n        for (int k\
    \ = 0; k <= right - left; ++k) {\n            assert((largest ? tree.sum_k_largest(left,\
    \ right, k)\n                            : tree.sum_k_smallest(left, right, k))\
    \ == sum);\n            if (k == right - left) break;\n            auto [key,\
    \ position] = order[k];\n            assert((largest ? tree.kth_largest(left,\
    \ right, k)\n                            : tree.kth_smallest(left, right, k))\
    \ == key);\n            if (nonnegative && weights[position] > 0) {\n        \
    \        // Both ends of the target interval must give the first such k.\n   \
    \             assert(min_count(sum + 1) == k + 1);\n                assert(min_count(sum\
    \ + weights[position]) == k + 1);\n            }\n            sum += weights[position];\n\
    \        }\n        if (nonnegative) assert(!min_count(total + 1));\n    }\n}\n\
    \nvoid test_randomized() {\n    std::mt19937 rng(712367);\n    for (int n = 0;\
    \ n <= 16; ++n) {\n        for (bool allow_negative : {false, true}) {\n     \
    \       std::vector<int> keys(n);\n            std::vector<long long> weights(n);\n\
    \            std::vector<std::pair<int, int>> candidates;\n            for (int\
    \ i = 0; i < n; ++i) {\n                keys[i] = int(rng() % 5) - 2;\n      \
    \          weights[i] = i % 3 == 1 ? 1LL << 34 : 0;\n                for (int\
    \ j = 0; j < 4; ++j) {\n                    candidates.emplace_back(i, int(rng()\
    \ % 7) - 3);\n                }\n            }\n            Tree tree(keys, weights,\
    \ candidates);\n            assert(tree.size() == n && tree.empty() == (n == 0));\n\
    \            check_range(tree, keys, weights, 0, n, -1, 2);\n            for (int\
    \ step = 0; n && step < 50; ++step) {\n                auto [i, key] = candidates[rng()\
    \ % candidates.size()];\n                long long w = int(rng() % 9) - (allow_negative\
    \ ? 4 : 0);\n                switch (step % 5) {\n                    case 0:\n\
    \                        if (key < 0 && !allow_negative) continue;\n         \
    \               tree.set(i, key);\n                        keys[i] = key;\n  \
    \                      weights[i] = key;\n                        break;\n   \
    \                 case 1:\n                        tree.set(i, key, w);\n    \
    \                    keys[i] = key;\n                        weights[i] = w;\n\
    \                        break;\n                    case 2:\n               \
    \         tree.set_value(i, key);\n                        keys[i] = key;\n  \
    \                      break;\n                    case 3:\n                 \
    \       tree.set_weight(i, w);\n                        weights[i] = w;\n    \
    \                    break;\n                    case 4:\n                   \
    \     tree.add_weight(i, w - weights[i]);\n                        weights[i]\
    \ = w;\n                        break;\n                }\n                assert(tree[i]\
    \ == keys[i] && tree.weight(i) == weights[i]);\n                assert(tree.get(i)\
    \ == std::make_pair(keys[i], weights[i]));\n                int left = rng() %\
    \ (n + 1), right = rng() % (n + 1);\n                if (left > right) std::swap(left,\
    \ right);\n                int lower = int(rng() % 9) - 4, upper = int(rng() %\
    \ 9) - 4;\n                check_range(tree, keys, weights, left, right, lower,\
    \ upper);\n                check_range(tree, keys, weights, 0, n, lower, upper);\n\
    \            }\n        }\n    }\n}\n\nstruct Query {\n    int type, left, right,\
    \ value;\n};\n\n}  // namespace\n\nint main() {\n    test_sum_types();\n    test_weight_replacement();\n\
    \    test_randomized();\n    m1une::utilities::FastInput input;\n    m1une::utilities::FastOutput\
    \ output;\n    int n, q;\n    input >> n >> q;\n    std::vector<int> values(n);\n\
    \    for (int& value : values) input >> value;\n    std::vector<Query> queries(q);\n\
    \    std::vector<std::pair<int, int>> candidates;\n    for (auto& [type, left,\
    \ right, value] : queries) {\n        input >> type >> left;\n        if (type\
    \ == 1) input >> right;\n        input >> value;\n        if (type == 0) candidates.emplace_back(left,\
    \ value);\n    }\n    Tree tree(values, candidates);\n    for (auto [type, left,\
    \ right, value] : queries) {\n        if (type == 0) tree.set(left, value);\n\
    \        else output << tree.rank(value, left, right) << '\\n';\n    }\n}\n"
  dependsOn:
  - ds/range_query/offline_point_update_range_order_statistics_sum.hpp
  - utilities/fast_io.hpp
  isVerificationFile: true
  path: verify/ds/range_query/offline_point_update_range_order_statistics_sum.test.cpp
  requiredBy: []
  timestamp: '2026-12-20 20:04:24+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/ds/range_query/offline_point_update_range_order_statistics_sum.test.cpp
layout: document
redirect_from:
- /verify/verify/ds/range_query/offline_point_update_range_order_statistics_sum.test.cpp
- /verify/verify/ds/range_query/offline_point_update_range_order_statistics_sum.test.cpp.html
title: verify/ds/range_query/offline_point_update_range_order_statistics_sum.test.cpp
---
