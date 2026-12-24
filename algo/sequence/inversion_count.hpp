#ifndef M1UNE_ALGO_SEQUENCE_INVERSION_COUNT_HPP
#define M1UNE_ALGO_SEQUENCE_INVERSION_COUNT_HPP 1

#include <algorithm>
#include <iterator>
#include <utility>
#include <vector>

namespace m1une {
namespace algo {

// Returns the number of pairs (i, j) with i < j and a[i] > a[j].
// The vector is taken by value because merge sort rearranges it.
template <typename T>
long long inversion_count(std::vector<T> a) {
    if (std::is_sorted(a.begin(), a.end())) return 0;
    const int n = int(a.size());
    std::vector<T> temp;
    temp.reserve(n / 2);

    auto merge_sort = [&](auto& self, int l, int r) -> long long {
        if (r - l <= 16) {
            long long inv = 0;
            for (int i = l + 1; i < r; ++i) {
                if (!(a[i] < a[i - 1])) continue;
                T value = std::move(a[i]);
                int j = i;
                do {
                    a[j] = std::move(a[j - 1]);
                    --j;
                } while (j > l && value < a[j - 1]);
                a[j] = std::move(value);
                inv += i - j;
            }
            return inv;
        }

        const int m = l + (r - l) / 2;
        long long inv = self(self, l, m) + self(self, m, r);
        if (!(a[m] < a[m - 1])) return inv;

        // While the left half has unread elements, k < j. When it runs
        // out, k == j and the remaining right suffix is already in place.
        temp.assign(std::make_move_iterator(a.begin() + l),
                    std::make_move_iterator(a.begin() + m));
        int i = 0, j = m, k = l;
        while (i < m - l && j < r) {
            if (a[j] < temp[i]) {
                a[k++] = std::move(a[j++]);
                inv += m - l - i;
            } else {
                a[k++] = std::move(temp[i++]);
            }
        }
        std::move(temp.begin() + i, temp.end(), a.begin() + k);
        return inv;
    };

    return merge_sort(merge_sort, 0, n);
}

}  // namespace algo
}  // namespace m1une

#endif  // M1UNE_ALGO_SEQUENCE_INVERSION_COUNT_HPP
