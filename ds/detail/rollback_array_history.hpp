#ifndef M1UNE_DS_DETAIL_ROLLBACK_ARRAY_HISTORY_HPP
#define M1UNE_DS_DETAIL_ROLLBACK_ARRAY_HISTORY_HPP 1

#include <cstddef>
#include <utility>
#include <vector>

namespace m1une {
namespace ds {
namespace detail {

// Structural edits only need positions. Store values separately so an
// insertion, reversal or rotation never reserves space for a T or a vector.
template <class T>
class RollbackArrayHistory {
    enum class Kind { insert, erase, erase_range, set, reverse, rotate };
    struct Entry {
        Kind kind;
        int first, second, third;
    };

    std::vector<Entry> entries;
    std::vector<T> values;
    std::vector<std::vector<T>> ranges;

   public:
    std::size_t size() const { return entries.size(); }

    void clear() {
        entries.clear();
        values.clear();
        ranges.clear();
    }

    void insert(int pos, int count) {
        if (count) entries.push_back(Entry{Kind::insert, pos, count, 0});
    }

    void erase(int pos, T value) {
        values.push_back(std::move(value));
        entries.push_back(Entry{Kind::erase, pos, 0, 0});
    }

    void erase_range(int pos, std::vector<T> removed) {
        if (removed.empty()) return;
        ranges.push_back(std::move(removed));
        entries.push_back(Entry{Kind::erase_range, pos, 0, 0});
    }

    void set(int pos, T value) {
        values.push_back(std::move(value));
        entries.push_back(Entry{Kind::set, pos, 0, 0});
    }

    void reverse(int left, int right) {
        if (right - left > 1) entries.push_back(Entry{Kind::reverse, left, right, 0});
    }

    void rotate(int left, int middle, int right) {
        if (left == middle || middle == right) return;
        entries.push_back(Entry{Kind::rotate, left, left + (right - middle), right});
    }

    template <class Array>
    void restore(Array& data, std::size_t target) {
        while (entries.size() > target) {
            auto [kind, a, b, c] = entries.back();
            entries.pop_back();
            switch (kind) {
                case Kind::insert:
                    data.erase(a, a + b);
                    break;
                case Kind::erase:
                    data.insert(a, std::move(values.back()));
                    values.pop_back();
                    break;
                case Kind::erase_range:
                    data.insert(a, std::move(ranges.back()));
                    ranges.pop_back();
                    break;
                case Kind::set:
                    data.set(a, std::move(values.back()));
                    values.pop_back();
                    break;
                case Kind::reverse:
                    data.reverse(a, b);
                    break;
                case Kind::rotate:
                    data.rotate(a, b, c);
                    break;
            }
        }
    }
};

}  // namespace detail
}  // namespace ds
}  // namespace m1une

#endif  // M1UNE_DS_DETAIL_ROLLBACK_ARRAY_HISTORY_HPP
