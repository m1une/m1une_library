---
title: Library Guide and Conventions
layout: page
permalink: /guide.html
---

## Getting Started

Add the repository root to your include path and compile with C++20 or later.
Include the headers you use. A category's `all.hpp` includes its public headers
for convenience. The following example replaces one element and computes the
sum of the first two elements.

<!-- verify-run -->
```cpp
#include "ds/segtree/segtree.hpp"
#include "monoid/add.hpp"
#include <cassert>
#include <vector>

int main() {
    using Sum = m1une::monoid::Add<long long>;
    m1une::ds::Segtree<Sum> seg(std::vector<long long>{2, 4, 6});
    seg.set(1, 10);
    assert(seg.prod(0, 2) == 12);
}
```

Save the example as `main.cpp`. Set `LIB` to the repository root, then
compile and run the solution.

```sh
LIB=/path/to/m1une_library
g++ -std=c++20 -O2 -I "$LIB" main.cpp -o main
./main
```

### Contest Template

`pch.hpp` includes `template.hpp` and enables local debugging when `LOCAL`
is defined. The template uses the GNU C++ standard library. It defines
`all(v)` for iterator pairs, so call `bits.all_set()` on
[DynamicBitset](https://m1une.github.io/m1une_library/utilities/dynamic_bitset.hpp)
when using the template.

`LB(c, x)` and `UB(c, x)` return the lower and upper bound indices in a
sorted container, including a temporary. `UNIQUE(c)` sorts a mutable vector
and removes duplicates in place. Each function evaluates its arguments once.
Use a named container with the `all(c)` macro because it evaluates `c` twice.

The template imports [`to_bitstring`](https://m1une.github.io/m1une_library/utilities/bitstring.hpp).
Use `to_bitstring(5)` for `"101"` or `to_bitstring(5, 8)` for `"00000101"`.
A specified width keeps exactly that many low bits.

`FOR_subset(t, mask)` evaluates a nonnegative integer mask once, then enumerates
its submasks in descending order, including zero. The loop variable keeps the
mask's integer type, including `unsigned long long`. The bit helpers
`popcnt`, `popcnt_mod_2`, `lowbit` and `topbit` accept `size_t` and 128-bit
integers. Both bit positions are zero-based and return -1 for zero.

`infty<T>` is a finite sentinel. It is $10^9$ for 32-bit integers,
$2\cdot10^{18}$ for 64-bit integers and floating-point types, and
$4\cdot10^{36}$ for 128-bit integers. Unsupported types give a compile-time
error. Choose a larger sentinel if the answer can reach these values.

The [integer division header](https://m1une.github.io/m1une_library/math/integer_division.hpp)
exposes `floor_div`, `ceil_div` and `floor_divmod` without the contest template.
For integers of the same type, `floor(x, y)` and `ceil(x, y)` round $x/y$
down and up, respectively. `divmod(x, y)` returns the floor quotient and
remainder, and `bmod(x, y)` returns just the remainder. A nonzero remainder
has the sign of $y$. For example, `divmod(5, -2)` returns $(-3,-1)$ and
`ceil(5, -2)` returns $-2$. The divisor must be nonzero and the quotient
must fit in the input type.

### Submission Tools

Run the [expander](https://github.com/m1une/m1une_library/blob/main/expander.py)
on your solution to produce a single file for submission. It inlines local
headers and records their GitHub source links in comments.

```sh
python3 "$LIB/expander.py" main.cpp > combined.cpp
```

Only C++ source goes to standard output. The expander reports the expanded
size in UTF-8 bytes on standard error. If it cannot find a quoted header,
it warns with the file name and line number and keeps the `#include` in
the output. Check that the judge can resolve any remaining includes.

| Flags | Output |
| --- | --- |
| None | Expanded C++ with file and line markers |
| `--compress --no-rename` | Compact C++ preserving identifier names |
| `--compress` | Compact C++ with identifier shortening and aliases |

```sh
python3 "$LIB/expander.py" --compress --no-rename main.cpp > combined.cpp
```

The [compressor](https://github.com/m1une/m1une_library/blob/main/compressor.py)
uses token-based heuristics. Compile and test the result before submitting.
If shortening names changes your program, use `--compress --no-rename` or
plain expansion. Both compression modes report the original and final sizes.

The expander treats `LOCAL` as undefined for submission. If your solution
uses a different macro for local debugging, replace the default with
`--local-macro`.

```sh
python3 "$LIB/expander.py" --local-macro MY_DEBUG main.cpp > combined.cpp
```

This command removes branches guarded by `#ifdef MY_DEBUG` and leaves
`LOCAL` to the compiler. The judge's compiler also decides whether
`ONLINE_JUDGE` is defined. The library's `pch.hpp` uses `LOCAL` for debugging.

On a reference page, **Bundle** loads the expanded source for that file.
**Copy** copies whichever version is currently displayed.

For a strict source-size limit, add `--no-x86-simd` to the expander command
to omit the optional AVX2 convolution code. Large convolutions may run more
slowly with the scalar NTT.

For more control over compression, run `compressor.py` separately on an
expanded file generated without `--compress`.

```sh
python3 "$LIB/compressor.py" combined.cpp -o submission.cpp --stats
```

The compressor removes comments, redundant whitespace, line markers, and
duplicate unconditional includes. By default, it also shortens identifiers
and introduces aliases. Use `--no-rename` to keep the original names and
disable aliases.

Use `--extreme` only for a known judge environment. It moves direct includes
to the top, making conditional includes unconditional, removes `assert` and
`static_assert`, and uses macros for common keywords. Check that the judge
supports every included header and test the ordinary build first.

### Namespaces

Public names usually follow the top-level directory, such as `m1une::ds`,
`m1une::monoid`, and `m1une::utilities`. The following directories have
their own short namespaces.

| Directory | Namespace |
| --- | --- |
| `graph/flow/` | `m1une::flow` |
| `graph/tree/` | `m1une::tree` |
| `math/fps/` | `m1une::fps` |
| `math/matrix/` | `m1une::matrix` |
| `optimization/` | `m1une::opt` |

## Indices and Ranges

Array indices and graph vertex IDs are zero-based unless a page explicitly
specifies otherwise. A range `[l, r)` includes `l` and excludes `r`; its length
is `r - l`. For an array of length $N$, valid range endpoints satisfy
`0 <= l <= r <= N`, and a valid element index satisfies `0 <= p < N`.
Whether an empty range is accepted is part of each function's contract.

A monoid range product on an empty range is the identity. On a nonempty range,
`prod(l, r)` combines elements in array order, from `l` through `r - 1`.
Here, “product” means the monoid operation: it may be a sum, minimum,
concatenation, or composition rather than ordinary multiplication.

An `ord` returned by an argmin/argmax aggregate is relative to the queried
range. If `ord >= 0`, its array index is `l + ord`. Arithmetic-progression
updates also use a local index: in `apply(l, r, {a, b})`, the first element
uses index zero, so the progression is `b, a + b, 2 * a + b, ...`.

## Complexity Notation

Mathematical symbols such as $N$ denote quantities. Code such as `size()`
refers to the C++ API. Each page can override the defaults below.

| Symbol | Default meaning |
| --- | --- |
| $N$ | Number of elements or graph vertices; for one sequence, its length. |
| $M$ | Number of logical graph edges; for two sequences, the second length. |
| $Q$ | Number of queries or updates. |
| $w$ | Number of bits in one machine word, typically 64. |
| $K$, $B$, $H$ | A page-specific capacity, bit width, or history size; see that page. |

Bounds are worst-case unless marked **amortized** (averaged over a sequence of
operations) or **expected** (averaged over randomness). Construction includes
initializing the data structure. Outputting a vector also takes time and space
for its returned elements.

Generic data-structure bounds assume constant-time operations and copies on
their stored values. For a matrix monoid with dimension $D$, for example, each
matrix product costs $O(D^3)$, so a segment-tree range product costs
$O(D^3 \log N)$. Bit-count aggregates similarly introduce a factor of `BITS`.
Callback and predicate costs must also be included when they are not constant.

Complexity bounds generally omit fixed factors, additive constants and rounding.
Some pages name a fixed cost when it matters for small inputs or repeated
calls. For example, $\sigma=256$ counts all possible bytes in a lookup table,
even if the input uses only a few of them.

For a tight time or memory limit, check the notes alongside the bounds.
They give operation counts or storage estimates where the constants matter.
For example, a byte lookup table may be allocated once per call or once
per node. A packed array can also process a whole word in one loop iteration.

Scanning $N$ packed bits takes $O(N/w)$ word operations.
Count a partial word as one word. For small inputs, read size factors and
logarithms in these bounds as at least one. Exact lengths and return values
still include any required rounding.

Numeric types must represent all intermediate values; choosing `long long`
does not itself guarantee that sums or products cannot overflow.

## Choosing a Range Data Structure

For more options, including connectivity, ordered sets, and persistent
containers, browse the [data structure index](https://m1une.github.io/m1une_library/data-structures.html).

| Workload | Start with | Requirement |
| --- | --- | --- |
| Point addition and range sum | [Fenwick tree](https://m1une.github.io/m1une_library/ds/range_query/fenwick_tree.hpp) | Addition and subtraction. |
| Point addition and rectangle sum | [Dense 2D Fenwick tree](https://m1une.github.io/m1une_library/ds/range_query/dense_fenwick_tree_2d.hpp) or [sparse 2D Fenwick tree](https://m1une.github.io/m1une_library/ds/range_query/fenwick_tree_2d.hpp) | Use the dense version for a full grid and the sparse version for known update coordinates. |
| Equal-step updates, only final values needed | [Stride additions](https://m1une.github.io/m1une_library/algo/offline/stride_additions.hpp) | Add a constant at positions `l, l+d, ...` below `r`. |
| Range addition and range sum | [Range-add Fenwick tree](https://m1une.github.io/m1une_library/ds/range_query/range_add_fenwick_tree.hpp) | Addition, subtraction and multiplication by an index. |
| Point assignment and range aggregate | [Segment tree](https://m1une.github.io/m1une_library/ds/segtree/segtree.hpp) | A monoid. |
| Range update and range aggregate | [Lazy segment tree](https://m1une.github.io/m1une_library/ds/segtree/lazy_segtree.hpp) | An acted monoid whose updates apply to each aggregate. |
| Range chmin or chmax with minimum or maximum queries | [Lazy tree actions](https://m1une.github.io/m1une_library/acted_monoid/concept.hpp#range-chmin-and-chmax) | Initialize from actual values. |
| Circular indexing and constant-time rotation | [Ring](https://m1une.github.io/m1une_library/utilities/ring.hpp) | Use [RingIndex](https://m1une.github.io/m1une_library/utilities/ring_index.hpp) to split intervals over an existing segment tree. |
| Range update and point query | [Dual segment tree](https://m1une.github.io/m1une_library/ds/segtree/dual_segtree.hpp) | A monoid that composes the updates. |
| List or count occurrences of a value in a range | [OccurrenceIndex](https://m1une.github.io/m1une_library/algo/sequence/occurrence_index.hpp) | A static sequence with ordered keys. |
| Skip a whole run of equal values from any position | [RunLengthIndex](https://m1une.github.io/m1une_library/algo/sequence/run_length_encoding.hpp) | A static sequence with equality comparison. |
| Sparse range assignment and run enumeration | [Interval map](https://m1une.github.io/m1une_library/ds/interval_set/interval_map.hpp) | Equality-comparable labels; updates visit the overwritten runs. |
| Find the longest range without duplicates at each position | [Distinct subarrays](https://m1une.github.io/m1une_library/algo/sequence/distinct_subarray.hpp) | Linear time for bytes or dense keys with an explicit alphabet size. |
| Nearest smaller or greater value on either side | [Monotone stack](https://m1une.github.io/m1une_library/algo/sequence/monotone_stack.hpp) | Static sequence. Choose the tie rule on each side. |
| Count colors covering every position | [Colored intervals](https://m1une.github.io/m1une_library/algo/sequence/interval_distinct_counts.hpp) | Offline half-open intervals. Overlaps of the same color count once. |
| Count subarrays whose sum lies in a range | [count_subarray_sums](https://m1une.github.io/m1une_library/algo/sequence/subarray_sum_count.hpp) | Integer values. Linear time when all values are nonnegative. |
| Static range mex | [StaticRangeMex](https://m1une.github.io/m1une_library/ds/range_query/static_range_mex.hpp) | Online queries on a fixed integer array. |
| Sliding median, sum of the smallest k or minimum absolute deviation sum | [OrderedMultisetSum](https://m1une.github.io/m1une_library/ds/bst/ordered_multiset.hpp#sliding-medians-and-sums) | Integer keys. No coordinate compression. |
| Rank selection between versions | [PersistentFrequencySegtree](https://m1une.github.io/m1une_library/ds/segtree/persistent_frequency_segtree.hpp) | Two prefix histograms or compatible branches. |
| Minimum XOR in an array interval or a past version | [PersistentBinaryTrie](https://m1une.github.io/m1une_library/ds/binary_trie/persistent_binary_trie.hpp) | Unsigned keys, including duplicates. |
| Offline event lifetimes | [SegmentTreeOverTime](https://m1une.github.io/m1une_library/ds/segtree/segment_tree_over_time.hpp) | Requires snapshots and rollback. |
| Static minimum and leftmost argmin | [Linear RMQ](https://m1une.github.io/m1une_library/ds/range_query/linear_rmq.hpp) | Linear preprocessing and space, constant-time nonempty queries. |
| Static range minimum/maximum | [Sparse table](https://m1une.github.io/m1une_library/ds/range_query/sparse_table.hpp) | An idempotent monoid: `op(x, x) == x`. |
| Static range aggregate | [Disjoint sparse table](https://m1une.github.io/m1une_library/ds/range_query/disjoint_sparse_table.hpp) | Any monoid. |
| Queue with an aggregate | [Sliding window aggregation](https://m1une.github.io/m1une_library/ds/range_query/sliding_window_aggregation.hpp) | Any monoid. |

## Repeated Transitions

[Doubling](https://m1une.github.io/m1une_library/graph/doubling.hpp)
preprocesses a fixed successor and a value for every state. It returns the
destination and ordered monoid product after a specified number of steps.
Choose an explicit maximum step count to control preprocessing and memory.

## Monoids and Updates

A [monoid](https://m1une.github.io/m1une_library/monoid/concept.hpp) supplies
`value_type`, `id()`, and associative `op(a, b)`. The identity is neutral on both
sides. Commutativity is optional: array order still matters for matrices,
strings, and functions.

An [acted monoid](https://m1une.github.io/m1une_library/acted_monoid/concept.hpp)
also supplies `operator_type`, `op_id()`, `op_comp(f, g)`, and `mapping(f, x)`.
`op_comp(f, g)` always means **apply `g` first, then `f`**. A mapping returns a
new aggregate; the containing data structure performs the update.

Do not infer function-composition order from array order. In
[`Affine`](https://m1une.github.io/m1une_library/monoid/affine.hpp), `op(f, g)`
is `f(g(x))`; in
[`Permutation`](https://m1une.github.io/m1une_library/monoid/permutation.hpp),
`op(a, b)[i]` is `b[a[i]]`. Each page states its convention.

For length-aware aggregates, `id()` represents **zero elements**.
`LazySegtree<AM>(n)` fills the leaves with that identity; it does not create
`n` ordinary zero-valued elements. Initialize from a vector of raw elements
when `make(value)` is available, or build a vector of `AM::make(value)` nodes.
Point assignment with `set(p, x)` expects the aggregate type itself.

The C++ concepts check signatures, not mathematical laws. For custom operations,
verify associativity, identities, composition order, and the mapping laws
described on the concept page.

## Versions and Rollback

| Structure | Update behavior | How to read an older state |
| --- | --- | --- |
| Ordinary mutable structure | Changes the current object. | No history is retained. |
| Persistent structure | An update such as `set` returns a new version. Store the return value. An explicitly named `_inplace` method changes the current handle while preserving other versions. | Keep and query the old handle. |
| Partially persistent DSU | Each `merge`, even a redundant one, advances time. Updates apply to the latest state. | Pass the requested time to a query. |
| Rollback structure | Changes the current object and records history according to that structure's rules. | Save `snapshot()`, then use `rollback(state)` on the current history path. |

Snapshot tokens are specific to an object and its current history path. The
rollback DSUs use history positions and support `undo()`; many other rollback
containers require registered snapshots and invalidate newer tokens after a
rollback. Check the relevant page before reusing a token or clearing history.

## Graph Conventions

For a board, [Grid](https://m1une.github.io/m1une_library/graph/grid.hpp) searches four or eight directions without
building adjacency lists. To generate arbitrary moves on demand use
[implicit shortest paths](https://m1une.github.io/m1une_library/graph/implicit_shortest_path.hpp). Choose dense IDs for a known
vertex count or sparse keys to visit only the reachable states.

[`Graph<T>`](https://m1une.github.io/m1une_library/graph/graph.hpp) stores directed
edges with `add_directed_edge` and undirected edges with `add_edge`. One
undirected logical edge has two adjacency arcs sharing an edge ID. Unless
specified otherwise, $M$ counts logical edges, including inactive edges that
remain stored and must be scanned. The graph's `edge_count()` includes them.

Algorithm pages specify graph orientation, cost restrictions, unreachable
results, and failure behavior. For example, Dijkstra requires nonnegative
costs and its `reachable(v)` method distinguishes an unreachable vertex from a
finite distance equal to a sentinel.

For `x[u] <= x[v]` and `x[u] < x[v]`, encode each inequality as an edge
from u to v with cost 0 or 1. [Order constraints](https://m1une.github.io/m1une_library/graph/order_constraints.hpp)
finds the least nonnegative assignment in linear time. Use
[CowGame](https://m1une.github.io/m1une_library/graph/cow_game.hpp) for arbitrary difference bounds.

## Local Verification and Documentation Builds

From the repository root, compile a verification program and run it with
input for the problem named in its `PROBLEM` definition.

```sh
g++ -std=c++20 -O2 -Wall -Wextra -I. verify/ds/segtree/segtree.test.cpp -o verify-segtree
```

For randomized comparisons between a contest solution and a brute-force
implementation, follow the [stress-testing guide](https://m1une.github.io/m1une_library/utilities/random_testing.hpp).

CI checks standalone C++ examples on changed pages under `docs/` and on
pages whose `documentation_of` header changed.
Each C++ block containing a `main` function is compiled independently.
The default is `-fsyntax-only`. For a self-contained example with assertions,
place `<!-- verify-run -->` on the line immediately before the opening fence
to run it with empty stdin and a five-second timeout. Use `CXX` to select
a compiler (default `g++`).

```sh
python3 .verify-helper/docs/check_examples.py docs/ds/segtree/segtree.md
python3 .verify-helper/docs/check_examples.py --all
```

CI compiles changed headers individually on push. The weekly check covers
all headers. GCC and Clang run boundary cases and randomized comparisons
with AddressSanitizer and UndefinedBehaviorSanitizer for range queries,
monoid laws, rollback structures, offline queries, graph algorithms, string processing, knapsack DP and contest utilities. Linux runners with
AVX2 and BMI2 also compare three wavelet matrices against their scalar builds.

```sh
bash .github/check_headers.sh
bash .github/check_headers.sh ds/range_query/linear_rmq.hpp
CXX=g++ bash .github/check_range_queries.sh sanitize
CXX=clang++ bash .github/check_range_queries.sh sanitize
bash .github/check_range_queries.sh simd
```

CI also compares convolution with a quadratic reference in default and
forced scalar builds when the implementation changes. On GCC runners with
AVX2 and BMI, the test calls both SIMD kernels directly. A warning indicates
that the runner could only exercise scalar code.

### Local benchmarks

Build once and run each workload in its own process. The output includes
elapsed milliseconds, process peak RSS in MiB on Linux and macOS, live tree
nodes, and a checksum. Compare repeated runs with the same compiler and input.

```sh
g++ -std=gnu++20 -O2 benchmarks/library.cpp -o /tmp/library-bench
/tmp/library-bench dynamic
/tmp/library-bench persistent
/tmp/library-bench convolution
/tmp/library-bench modint
/tmp/library-bench offline pbs-early
/tmp/library-bench offline pbs-wide
/tmp/library-bench offline lcs-window
/tmp/library-bench offline lcs-full
```

The two tree modes use the same 100,000 operations on a billion elements
with seed 42. Both start with zeroes and grow without `reserve`. The persistent
mode uses `apply_inplace` and retains only the current version. The two checksums
should agree. To measure a Library Checker `range_affine_range_sum_large_array`
case, append `--stdin` and redirect the input file. Timings then include reading
the operations. Peak RSS includes I/O buffers and other process memory.

`convolution` multiplies two polynomials with $2^{19}$ coefficients each modulo
$998244353$. `modint` runs ten million rounds of modular additions and subtractions.
The `offline` workloads use seed 42. `pbs-early` and `pbs-wide` run 100,000
prefix threshold queries on one million positive events. Thresholds are below
1,000 and 1,500,000 respectively. The `applied` field counts calls to `apply`.
The LCS workloads use two strings of length 10,000. `lcs-window` asks about
100 characters of each string and `lcs-full` uses both complete strings.
These workloads run locally and add no benchmark time to CI.

### Range query benchmarks

Run `python3 benchmarks/compare.py /tmp/library-bench` after compiling as above.
To repeat one measurement, run `/tmp/library-bench compare rmq-linear` or use
another mode from the table. The script checks that all variants of each
workload produce the same checksum.

Each row gives the median of five separate processes on macOS ARM64 with
GCC 16.2, `-std=gnu++20 -O2`, 100,000 elements and 100,000 operations.
Time includes construction and operations. Input generation and final
destruction are excluded. Peak RSS includes the process, inputs and buffers.
Timings depend on the machine and query distribution.

| Workload | Mode | Time (ms) | Peak RSS (MiB) |
| --- | --- | ---: | ---: |
| Minimum | `rmq-linear` | 1.51 | 14.02 |
| Minimum | `rmq-sparse` | 3.66 | 19.08 |
| Minimum | `rmq-seg` | 8.09 | 13.94 |
| Point add and range sum | `sum-bit` | 1.98 | 13.31 |
| Point add and range sum | `sum-seg` | 5.43 | 14.33 |
| Range selection | `kth-wm` | 29.91 | 14.06 |
| Range selection | `kth-frequency` | 86.44 | 33.80 |
| Range selection | `kth-persistent` | 276.26 | 77.81 |
| Rectangle count | `rect-wm` | 69.99 | 16.80 |
| Rectangle count | `rect-bit` | 17.74 | 16.02 |
| Affine update and range sum | `affine-lazy` | 44.58 | 19.61 |
| Affine update and range sum | `affine-dynamic` | 72.13 | 18.17 |
| Affine update and range sum | `affine-persistent` | 79.84 | 19.44 |

All workloads use `mt19937` with seed 42. Static arrays contain random
integers in `[0, N)`. Update workloads start at zero and mix updates and
queries in roughly equal proportions. The persistent affine tree uses
`apply_inplace` and retains only the latest version.

For selection, `kth-persistent` keeps prefix histograms and
binary searches with two `prod` calls per step, taking $O(\log^2 N)$ per
query. `kth-frequency` descends the two versions together in $O(\log N)$.
The wavelet matrix also takes $O(\log N)$ and uses less memory on this fixed array.
Rectangle points are already
ordered by x with coordinates `(i, a[i])`. The Fenwick sweep sorts the full
query batch and uses dense y indices. The wavelet index handles online
queries and includes coordinate compression.

### Preprocessing benchmarks

Compare [revision 55d05d66](https://github.com/m1une/m1une_library/commit/55d05d66a95e652de3049d17000510a338124101)
with the current headers. Use the earlier benchmark driver for the baseline
because the LCA header changed. Compare the checksums and take the median of
five runs per mode.

```sh
base=$(mktemp -d)
git archive 55d05d66 -- graph string ds monoid | tar -xf - -C "$base"
git show 48b5d83a:benchmarks/preprocessing.cpp > "$base/pre.cpp"
g++ -std=gnu++20 -O2 -I"$base" "$base/pre.cpp" -o "$base/old"
g++ -std=gnu++20 -O2 -I. benchmarks/preprocessing.cpp -o "$base/new"
for mode in sa lce dst lca
do
    for run in 1 2 3 4 5
    do
        "$base/old" "$mode"
        "$base/new" "$mode"
    done
done
```

Measurements use the same platform and compiler as the range benchmarks.
The driver uses `mt19937` with seed 42, 500,000 queries and 500,000 elements
except for the disjoint sparse table, which uses $2^{19}$ elements.
The text uses four letters. Each tree vertex after the root chooses an
earlier vertex as its parent. Graph and input generation precede timing.
Peak RSS includes all process memory. The suffix array mode only scans
the result for a checksum after construction.

| Mode | Implementation | Build (ms) | Queries (ms) | Peak RSS (MiB) |
| --- | --- | ---: | ---: | ---: |
| `sa` | Earlier doubling | 27.62 | — | 30.17 |
| `sa` | SA-IS | 17.23 | — | 25.14 |
| `lce` | Earlier LCP sparse table and doubling | 39.44 | 6.58 | 58.58 |
| `lce` | Linear RMQ and SA-IS | 26.96 | 5.15 | 27.14 |
| `dst` | Earlier disjoint sparse table | 9.58 | 2.81 | 59.36 |
| `dst` | Compact disjoint sparse table | 7.18 | 2.53 | 55.36 |
| `lca` | Earlier Euler tour with a sparse table | 143.89 | 11.44 | 234.70 |
| `lca` | `Lca` with linear RMQ | 98.84 | 14.03 | 99.42 |

### Documentation builds

When adding a public header to a bundle, link it in the bundle's
**Included Headers** table. Use the repository-relative header path as the
label and the full published URL as the destination. CI checks that each
direct include is listed and that extra entries are reachable through nested
includes. Run the same check locally with PyYAML installed.

```sh
python3 .verify-helper/docs/check_header_tables.py
```

To preview the site, install `online-judge-verify-helper`, Ruby, and Bundler.
Run these commands from the repository root to generate the bundle pages
and search index before building the reference.

```sh
python3 .verify-helper/docs/generate_bundles.py
python3 .verify-helper/docs/search/generate_search_index.py
oj-verify docs
cd .verify-helper/markdown
bundle install
bundle exec jekyll serve
```
