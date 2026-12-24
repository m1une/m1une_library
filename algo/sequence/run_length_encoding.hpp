#ifndef M1UNE_ALGO_SEQUENCE_RUN_LENGTH_ENCODING_HPP
#define M1UNE_ALGO_SEQUENCE_RUN_LENGTH_ENCODING_HPP 1

#include <cassert>
#include <iterator>
#include <limits>
#include <utility>
#include <vector>

namespace m1une {
namespace algo {

template <typename Container>
auto run_length_encoding(const Container& values) {
    using T = typename Container::value_type;
    std::vector<std::pair<T, long long>> result;

    auto it = std::begin(values);
    auto last = std::end(values);
    if (it == last) {
        return result;
    }

    T current = *it;
    long long count = 0;
    for (; it != last; ++it) {
        if (*it == current) {
            ++count;
        } else {
            result.emplace_back(current, count);
            current = *it;
            count = 1;
        }
    }
    result.emplace_back(current, count);
    return result;
}

// Index the original positions only when random access to runs is needed.
class RunLengthIndex {
    std::vector<int> _id;
    std::vector<int> _start;

   public:
    template <class Sequence>
    explicit RunLengthIndex(const Sequence& values) {
        assert(values.size() <= std::numeric_limits<int>::max());
        _id.resize(values.size());
        for (int i = 0; i < size(); ++i) {
            if (i == 0 || !(values[i] == values[i - 1])) _start.push_back(i);
            _id[i] = int(_start.size()) - 1;
        }
        _start.push_back(size());
    }

    int size() const { return int(_id.size()); }
    int run_count() const { return int(_start.size() - 1); }

    int run_id(int i) const {
        assert(0 <= i && i < size());
        return _id[i];
    }

    int run_start(int i) const { return _start[run_id(i)]; }
    int run_end(int i) const { return _start[run_id(i) + 1]; }

    std::pair<int, int> range(int id) const {
        assert(0 <= id && id < run_count());
        return {_start[id], _start[id + 1]};
    }
};

}  // namespace algo
}  // namespace m1une

#endif  // M1UNE_ALGO_SEQUENCE_RUN_LENGTH_ENCODING_HPP
