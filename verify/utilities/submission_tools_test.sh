#!/usr/bin/env bash
# Expand and compress both examples together so CI only compiles once.
set -euo pipefail

root=$(cd "$(dirname "$0")/../.." && pwd)
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT

cat > "$work/main.cpp" <<'CPP'
#include "ds/segtree/segtree.hpp"
#include "ds/segtree/lazy_segtree.hpp"
#include "monoid/add.hpp"
#include "acted_monoid/range_add_range_sum.hpp"
#include <vector>

template <class Container>
typename Container::size_type element_count(const Container& values) {
    return values.size();
}

int main() {
    const std::vector<long long> values{2, 4, 6};
    // The local alias must not change the name of std::vector's member.
    using size_type = int;
    const size_type n = element_count(values);
    using Sum = m1une::monoid::Add<long long>;
    m1une::ds::Segtree<Sum> seg(values);
    seg.set(1, 10);
    if (seg.prod(0, 2) != 12) return 1;

    using RangeSum = m1une::acted_monoid::RangeAddRangeSum<long long>;
    m1une::ds::LazySegtree<RangeSum> lazy(values);
    lazy.apply(0, 2, 3);
    if (lazy.prod(0, n).sum != 18) return 2;
}
CPP

python3 "$root/expander.py" "$work/main.cpp" > "$work/combined.cpp"
python3 "$root/compressor.py" "$work/combined.cpp" -o "$work/submission.cpp"
"${CXX:-g++}" -std=c++20 "$work/submission.cpp" -o "$work/submission"
"$work/submission"
