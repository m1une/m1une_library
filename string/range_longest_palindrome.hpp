#ifndef M1UNE_STRING_RANGE_LONGEST_PALINDROME_HPP
#define M1UNE_STRING_RANGE_LONGEST_PALINDROME_HPP 1

#include <algorithm>
#include <array>
#include <bit>
#include <cassert>
#include <limits>
#include <utility>
#include <vector>

#include "../ds/range_query/linear_rmq.hpp"
#include "manacher.hpp"

namespace m1une::string {

class RangeLongestPalindrome {
    // Palindromic suffix lengths, grouped by equal differences. A group
    // represents length, length-step, ... down to base. At base we
    // continue in the series at next, possibly partway through it.
    struct Series {
        int length = 0, step = 0, base = 0, next = 0, table = 0;
    };

    class Suffixes {
        // The step is the least period p. A border of length >= 2p
        // still has least period p, so changing step cuts the length
        // below 2/3 of the old one. Share a directory within a bucket.
        static constexpr int digits = (std::numeric_limits<int>::digits - 1) / 5;
        using Directory = std::array<int, digits>;
        std::vector<Series> groups;
        std::vector<Directory> jumps;

        static int bucket(int length) {
            return length ? (int(std::bit_width(unsigned(length))) - 1) / 5 : 0;
        }

        void set(int id, int length, int step, int base, int next) {
            int table = groups[next].table;
            int high = bucket(base), low = bucket(groups[next].base);
            if (high > low) {
                Directory row = jumps[table];
                // Slot j skips all bases at or above 32^(j+1).
                for (int j = low; j < high; ++j) row[j] = next;
                table = int(jumps.size());
                jumps.push_back(row);
            }
            groups[id] = {length, step, base, next, table};
        }

        // Find the first base below limit. Skip all higher buckets
        // at once, leaving only a bounded number of groups.
        int locate(int id, int limit) const {
            int b = bucket(limit);
            if (b < digits) {
                int jump = jumps[groups[id].table][b];
                if (jump) id = jump;
            }
            while (groups[id].base >= limit) id = groups[id].next;
            return id;
        }

       public:
        Suffixes(const std::vector<int>& lengths, bool reverse)
            : groups(lengths.size() / 2 + 1), jumps(1) {
            int n = int(lengths.size() / 2);
            // Centers are doubled. Once a center expires it can never
            // end a palindrome again, so both cursors only move right.
            int first = 1, second = 2;
            for (int r = 1; r <= n; ++r) {
                auto expired = [&](int c) {
                    return -lengths[reverse ? 2 * n - c : c] < 2 * r - c;
                };
                while (expired(first)) ++first;
                second = std::max(second, first + 1);
                while (second < 2 * r && expired(second)) ++second;
                int length = 2 * r - first, shorter = 2 * r - second;
                int step = length - shorter;
                // The second suffix is also a prefix of the longest.
                // Reuse its already indexed occurrence ending at r-step.
                int id = shorter ? locate(r - step, shorter) : 0;
                const Series& s = groups[id];
                if (step == s.step) {
                    set(r, length, step, s.base, s.next);
                } else {
                    set(r, length, step, shorter, id);
                }
            }
        }

        int longest(int r, int limit) const {
            if (groups[r].length <= limit) return groups[r].length;
            const Series& s = groups[locate(r, limit)];
            return s.base + (limit - s.base) / s.step * s.step;
        }
    };

    // At doubled center c = left + right, store the negative maximum
    // length. The leftmost minimum gives the tie-breaking rule for free.
    ds::LinearRMQ<int> centers;
    Suffixes suffix, prefix;

    static std::vector<int> lengths(ManacherResult radii) {
        int n = radii.size();
        assert(n <= std::numeric_limits<int>::max() / 2 && int(radii.even.size()) == n);
        std::vector<int> result(2 * n);
        for (int i = 0; i < n; ++i) {
            result[2 * i] = -2 * radii.even[i];
            result[2 * i + 1] = 1 - 2 * radii.odd[i];
        }
        return result;
    }

   public:
    template <class Sequence>
    explicit RangeLongestPalindrome(const Sequence& text)
        : RangeLongestPalindrome(manacher(text)) {}

    explicit RangeLongestPalindrome(ManacherResult radii)
        : centers(lengths(std::move(radii))),
          suffix(centers.values(), false),
          prefix(centers.values(), true) {}

    int size() const { return centers.size() / 2; }

    bool is_palindrome(int l, int r) const {
        assert(0 <= l && l <= r && r <= size());
        return l == r || -centers.values()[l + r] >= r - l;
    }

    std::pair<int, int> longest(int l, int r) const {
        assert(0 <= l && l <= r && r <= size());
        if (is_palindrome(l, r)) return {l, r};
        int a = prefix.longest(size() - l, r - l), b = suffix.longest(r, r - l);
        // Between these two centers every maximal palindrome fits.
        // Extending past either boundary would give a longer prefix/suffix.
        int left = 2 * l + a, right = 2 * r - b;
        if (left + 1 < right) {
            int c = centers.argmin(left + 1, right);
            int len = -centers.values()[c];
            if (len > a && len >= b) return {(c - len) / 2, (c + len) / 2};
        }
        return a >= b ? std::pair(l, l + a) : std::pair(r - b, r);
    }
};

}  // namespace m1une::string

#endif  // M1UNE_STRING_RANGE_LONGEST_PALINDROME_HPP
