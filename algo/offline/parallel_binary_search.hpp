#ifndef M1UNE_ALGO_OFFLINE_PARALLEL_BINARY_SEARCH_HPP
#define M1UNE_ALGO_OFFLINE_PARALLEL_BINARY_SEARCH_HPP 1

#include <algorithm>
#include <cassert>
#include <limits>
#include <numeric>
#include <vector>

namespace m1une {
namespace algo {

template <class Apply, class Check, class Reset>
std::vector<int> parallel_binary_search(
    int query_count,
    int event_count,
    Apply apply,
    Check check,
    Reset reset
) {
    assert(0 <= query_count);
    assert(0 <= event_count && event_count < std::numeric_limits<int>::max());
    if (query_count == 0) return {};

    std::vector<int> low(query_count, -1);
    std::vector<int> high(query_count, event_count + 1);
    std::vector<int> head(event_count + 1, -1), next(query_count);

    while (true) {
        int last = -1;
        // Link in reverse so checks at the same prefix keep query order.
        for (int query = query_count - 1; query >= 0; --query) {
            if (low[query] + 1 == high[query]) continue;
            const int middle = std::midpoint(low[query], high[query]);
            next[query] = head[middle];
            head[middle] = query;
            last = std::max(last, middle);
        }
        if (last < 0) break;

        reset();
        for (int middle = 0; middle <= last; ++middle) {
            if (middle > 0) apply(middle - 1);
            for (int query = head[middle]; query != -1; query = next[query]) {
                if (check(query)) high[query] = middle;
                else low[query] = middle;
            }
            head[middle] = -1;
        }
    }

    return high;
}

}  // namespace algo
}  // namespace m1une

#endif  // M1UNE_ALGO_OFFLINE_PARALLEL_BINARY_SEARCH_HPP
