---
data:
  _extendedDependsOn: []
  _extendedRequiredBy: []
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/ds/range_query/offline_point_update_range_order_statistics_sum.test.cpp
    title: verify/ds/range_query/offline_point_update_range_order_statistics_sum.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 1 \"ds/range_query/offline_point_update_range_order_statistics_sum.hpp\"\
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
    \ ds\n}  // namespace m1une\n\n\n"
  code: "#ifndef M1UNE_DS_RANGE_QUERY_OFFLINE_POINT_UPDATE_RANGE_ORDER_STATISTICS_SUM_HPP\n\
    #define M1UNE_DS_RANGE_QUERY_OFFLINE_POINT_UPDATE_RANGE_ORDER_STATISTICS_SUM_HPP\
    \ 1\n\n#include <algorithm>\n#include <bit>\n#include <cassert>\n#include <concepts>\n\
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
    \ ds\n}  // namespace m1une\n\n#endif  // M1UNE_DS_RANGE_QUERY_OFFLINE_POINT_UPDATE_RANGE_ORDER_STATISTICS_SUM_HPP\n"
  dependsOn: []
  isVerificationFile: false
  path: ds/range_query/offline_point_update_range_order_statistics_sum.hpp
  requiredBy: []
  timestamp: '2026-12-20 20:04:24+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/ds/range_query/offline_point_update_range_order_statistics_sum.test.cpp
documentation_of: ds/range_query/offline_point_update_range_order_statistics_sum.hpp
layout: document
title: Range Order Statistics and Sums with Point Updates (Pre-registered Keys)
---

## What needs to be known in advance?

Maintain a fixed-length array of **keys** and **weights**. In any subarray,
you can find the $k$-th smallest key, sum the weights of the $k$ smallest
keys, or count how many keys you need to reach a target weight.

**Register possible keys offline, then update and query online.** For each
position, list the keys you might assign there. The initial key is always
allowed. You can decide which update to make after seeing a query result.
Weights and query bounds can be chosen freely at runtime.

If the keys are the values you want to sum, use the two-argument constructor
and `set(position, key)`. Both use the key as its own weight.

## Quick start

<!-- verify-run -->
```cpp
#include "ds/range_query/offline_point_update_range_order_statistics_sum.hpp"
#include <cassert>
#include <utility>
#include <vector>

int main() {
    using Tree =
        m1une::ds::OfflinePointUpdateRangeOrderStatisticsSum<int>;
    std::vector<int> values = {4, 1, 7};
    std::vector<std::pair<int, int>> candidates;
    candidates.emplace_back(2, 5);
    candidates.emplace_back(2, 9);
    Tree tree(values, candidates);

    int median = tree.kth_smallest(0, 3, 1);  // 4
    tree.set(2, median < 5 ? 5 : 9);         // [4, 1, 5]
    assert(tree.sum_k_largest(0, 3, 2) == 9);

    tree.set_weight(2, 100);  // key 5 now has weight 100
    assert(tree.sum_k_largest(0, 3, 2) == 104);
    assert(tree.min_count_largest_sum_at_least(0, 3, 101) == 2);
}
```

Here `set(2, 7)` would restore the initial value. `set(0, 5)` is invalid
because the example registered $5$ only at position $2$. If new keys arrive
without warning or you need insertions and erasures, consider
[Dynamic Wavelet Matrix with Sums](https://m1une.github.io/m1une_library/ds/wavelet_matrix/dynamic_wavelet_matrix_sum.hpp)
for integral keys.

## Construction

```cpp
template <class T, class Sum = std::conditional_t<
    std::is_integral_v<T> && (sizeof(T) <= 4), long long, T>>
class OfflinePointUpdateRangeOrderStatisticsSum;
```

| Constructor | Initial weights |
| --- | --- |
| `OfflinePointUpdateRangeOrderStatisticsSum(const std::vector<T>& initial_values, const std::vector<std::pair<int, T>>& update_candidates)` | Each key converted to `Sum`. |
| `template <class Weight = Sum> OfflinePointUpdateRangeOrderStatisticsSum(const std::vector<T>& initial_keys, const std::vector<Weight>& initial_weights, const std::vector<std::pair<int, T>>& update_candidates)` | One weight per key, in the same order. |

`Sum` defaults to `long long` for integral keys of at most four bytes and
to `T` otherwise. `Weight` defaults to `Sum`. When `T` is an integral type of at most four
bytes and `Sum` is `long long`, the constructor also accepts `std::vector<T>`
for weights. For example, you can pass two `std::vector<int>` arrays and
still get `long long` sums.

Pass candidates as `(position, key)` pairs in any order. Duplicates are
allowed. Positions are zero-based and all ranges are half-open. Invalid
positions and unregistered assignments trigger assertions in debug builds.

### Complexity

| Symbol | Meaning |
| --- | --- |
| $N$ | Array length, fixed at construction. |
| $C$ | Number of supplied candidate pairs, including duplicates. |
| $M$ | Number of distinct position–key pairs, including the initial pairs. |
| $V$ | Number of distinct keys across all $M$ pairs. |
| $H$ | Nodes on a root-to-leaf path, $1 + \lceil \log_2 \max(1,V) \rceil$. |

In the example, $N = 3$, $C = 2$, $M = 5$, $V = 5$ and $H = 4$.

Both constructors take $O((N+C)\log(N+C) + MH\log N)$ time and
$O(N+C+MH)$ memory. The first time term covers sorting and deduplication.
The second builds a path for each distinct pair. Logarithmic factors in
complexity bounds are at least one.

## Access and point updates

All accessors take $O(1)$ time.

| Method | Result |
| --- | --- |
| `int size() const` | Array length. |
| `bool empty() const` | Whether the array is empty. |
| `T access(int position) const` | Current key. |
| `T operator[](int position) const` | Same as `access(position)`. |
| `Sum weight(int position) const` | Current weight. |
| `std::pair<T, Sum> get(int position) const` | Current `(key, weight)` pair. |

All updates take $O(H\log N)$ time and change the array in place.

| Method | New key | New weight |
| --- | --- | --- |
| `void set(int position, T key)` | `key` | `key` converted to `Sum` |
| `void set(int position, T key, const Sum& new_weight)` | `key` | `new_weight` |
| `void set_value(int position, T key)` | `key` | Unchanged |
| `void set_weight(int position, const Sum& new_weight)` | Unchanged | `new_weight` |
| `void add_weight(int position, const Sum& delta)` | Unchanged | Old weight plus `delta` |

For signed integer weights, `set_weight` can replace a weight even when
the difference between the new and old weights would overflow `Sum`.
The weights and aggregate sums must still fit in `Sum`.

## Range queries

All queries below use `[left, right)` unless stated otherwise. Query keys
and bounds need no registration.

### Counts and sums

| Method | Result | Time |
| --- | --- | --- |
| `int rank(T key, int right) const` | Count of `key` in `[0, right)`. | $O(\log V + \log N)$ |
| `int rank(T key, int left, int right) const` | Count of `key`. | $O(\log V + \log N)$ |
| `int range_freq(int left, int right, T upper) const` | Count of keys below `upper`. | $O(H\log N)$ |
| `int range_freq(int left, int right, T lower, T upper) const` | Count of keys in `[lower, upper)`. | $O(H\log N)$ |
| `Sum range_sum(int left, int right) const` | Total weight. | $O(\log N)$ |
| `Sum range_sum(int left, int right, T upper) const` | Weight of keys below `upper`. | $O(H\log N)$ |
| `Sum range_sum(int left, int right, T lower, T upper) const` | Weight of keys in `[lower, upper)`. | $O(H\log N)$ |

`rank` first looks up the key among $V$ registered keys, then counts
positions in its leaf. Even a single position can have many candidate keys.

### Selection by key

Each method takes $O(H\log N)$ time. For a range of length $L$,
`kth_smallest` and `kth_largest` take a zero-based rank $0 \le k < L$.
`sum_k_smallest` and `sum_k_largest` take a count $0 \le k \le L$.

| Method | Result |
| --- | --- |
| `T kth_smallest(int left, int right, int k) const` | Key at rank $k$ in ascending order. |
| `T kth_largest(int left, int right, int k) const` | Key at rank $k$ in descending order. |
| `Sum sum_k_smallest(int left, int right, int k) const` | Total weight of the first $k$ entries in ascending order. |
| `Sum sum_k_largest(int left, int right, int k) const` | Total weight of the first $k$ entries in descending order. |
| `std::optional<T> prev_value(int left, int right, T upper) const` | Greatest key below `upper`, or `std::nullopt`. |
| `std::optional<T> next_value(int left, int right, T lower) const` | Smallest key at least `lower`, or `std::nullopt`. |

Equal keys use increasing position for ascending order and decreasing
position for descending order. This matters when their weights differ.

### Minimum count to reach a target

These two methods require a **positive target** and **nonnegative weights
throughout the array**. Each takes $O(H\log N)$ time.

| Method | Result |
| --- | --- |
| `std::optional<int> min_count_smallest_sum_at_least(int left, int right, const Sum& target) const` | Shortest prefix whose weight reaches `target` in ascending key order. |
| `std::optional<int> min_count_largest_sum_at_least(int left, int right, const Sum& target) const` | Shortest prefix whose weight reaches `target` in descending key order. |

The result is the prefix length, including any zero-weight entries before
the threshold. Both methods return `std::nullopt` if the total is too small.

## Type requirements

* `T` must be copyable and ordered by `operator<`. Two keys are equivalent
  if neither compares less than the other. The ordering must be a strict weak ordering.
* `Sum{}` must represent zero. `Sum` must support copying, addition and
  subtraction. Threshold searches also require comparison by `operator<`.
  Choose a type wide enough for intermediate sums. Overflow is unchecked.
* The key-only constructor and `set(position, key)` require implicit
  conversion from `T` to `Sum`.

## How registration speeds up updates

A segment tree over the compressed keys stores a Fenwick tree of counts and
weights at each node. Each Fenwick tree covers only the positions that can
reach that node. Registration precomputes the local index at every node on
each candidate's path. This takes $MH$ local indices. The compressed key
determines the leaf, so the tree can recover ancestor IDs during an update.

An update finds the candidate once, removes the old contribution and adds
the new one using those indices. Updates and queries allocate no memory.
Threshold searches descend the key tree once, then use a Fenwick prefix
search to break ties at the final leaf.
