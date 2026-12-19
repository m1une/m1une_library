#!/usr/bin/env bash
# Expand and compress both examples together so CI only compiles once.
set -euo pipefail

root=$(cd "$(dirname "$0")/../.." && pwd)
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT

# Compare the selected branches without building more executables.
cat > "$work/shared.hpp" <<'CPP'
#pragma once
constexpr int shared = 42;
CPP
cat > "$work/flags.cpp" <<'CPP'
#ifndef FALLBACK
#define FALLBACK 2
#endif
#ifdef MY_DEBUG
#include "debug_only.hpp"
#elif defined(ONLINE_JUDGE)
#include "shared.hpp"
constexpr int mode = 1;
#else
#include "shared.hpp"
constexpr int mode = FALLBACK;
#endif
#include "shared.hpp"
#if defined(MY_DEBUG) || defined(LOCAL)
constexpr int extra = 3;
#endif
CPP
python3 "$root/expander.py" --local-macro MY_DEBUG "$work/flags.cpp" > "$work/flags-expanded.cpp"
if grep -q 'debug_only.hpp' "$work/flags-expanded.cpp"; then
    echo "The local-only include survived expansion" >&2
    exit 1
fi
for flag in -UONLINE_JUDGE -DONLINE_JUDGE -DLOCAL; do
    "${CXX:-g++}" -E -P "$flag" "$work/flags.cpp" | awk 'NF' > "$work/expected"
    "${CXX:-g++}" -E -P "$flag" -DMY_DEBUG "$work/flags-expanded.cpp" | awk 'NF' > "$work/actual"
    diff -u "$work/expected" "$work/actual"
done

cat > "$work/main.cpp" <<'CPP'
#ifdef LOCAL
#error This branch must be removed.
#elif !defined(LOCAL)
#include "ds/segtree/segtree.hpp"
#endif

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
"${CXX:-g++}" -std=c++20 -DLOCAL "$work/submission.cpp" -o "$work/submission"
"$work/submission"
