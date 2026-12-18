[![verify](https://github.com/m1une/m1une_library/actions/workflows/verify.yml/badge.svg?branch=main)](https://github.com/m1une/m1une_library/actions/workflows/verify.yml)  [![GitHub Pages](https://img.shields.io/static/v1?label=GitHub+Pages&message=m1une's+library+&color=brightgreen&logo=github)](https://m1une.github.io/m1une_library/)

# m1une's library

C++20 library for competitive programming by [m1une](https://atcoder.jp/users/m1une).

Released under [CC0 1.0 Universal](LICENSE). Anyone may use, copy, modify, and
redistribute the library and its documentation for any purpose, including
commercial use, without permission or attribution. No copyright or license
notice needs to be retained. Provided as-is, without warranty.

This repository is organized as header-only building blocks. Convex tools such
as Li Chao tree, CHT, slope trick, Alien Trick, and Monge optimizations live
under `convex/`. Use `ds/` for non-convex stateful query/update objects, and
`algo/` for one-shot, domain-neutral techniques such as sequence algorithms,
search-over-answer helpers, offline query ordering, and enumeration. A header
that builds an object and answers repeated queries, even with no updates, belongs
to `ds/`; for example, cumulative sums stay in `ds/range_query/`.
Graph-specialized algorithms, including tree and flow routines, live under
`graph/`; algebraic and numeric
tools, including FPS and matrices, live under `math/`. Reusable algebraic
definitions live in `monoid/`, `acted_monoid/`, and `beats_acted_monoid/` so
they can be combined without rewriting boilerplate during a contest.

## Documentation

Start with the [library guide and conventions](https://m1une.github.io/m1une_library/guide.html)
for indexing, complexity notation, algebraic operations, and version semantics.
The [published reference](https://m1une.github.io/m1une_library/) lists every
header with its interface, examples, and verification results.

Press `/` to search by name, header path, alias, or method. Use the arrow keys
and Enter to open a result. The **Bundle** button in the Code section loads
the expanded source on demand. **Copy** copies the currently displayed code.

To build the reference locally, run these commands from the repository root
with `online-judge-verify-helper` installed. The first two commands generate
the bundle page templates and search index used by Jekyll.

```sh
python3 .verify-helper/docs/generate_bundles.py
python3 .verify-helper/docs/search/generate_search_index.py
oj-verify docs
cd .verify-helper/markdown
bundle install
bundle exec jekyll serve
```

## Structure

| Directory | Contents |
| --- | --- |
| `convex/` | Convex-structure and convex-optimization tools, including CHT, Li Chao tree, slope trick, Alien Trick, Monge/SMAWK matrix and DP optimization, and structured min-plus/max-plus convolution. |
| `algo/` | One-shot algorithms that are not tied to a graph/string/geometry/convex domain, including interval merging, sequence, search, offline, and enumeration helpers. |
| `graph/` | General graph algorithms and builders, doubling with monoid aggregates, functional-graph decomposition, successor/orbit queries, visit counting, and synchronized meetings, plus `graph/tree/` for Euler tours, rooted-tree tools, cumulative path sums, offline Mo path queries, Cartesian tree construction, and `graph/flow/` for flow networks. |
| `optimization/` | Combinatorial and numeric optimization solvers such as binary and k-valued project selection, Hungarian assignment, simplex LP, and integer LP. |
| `heuristic/` | Hill climbing, simulated annealing, and memory-bounded beam search for approximate optimization. |
| `matroid/` | Uniform, partition, graphic, and linear matroids, plus weighted, unweighted, and randomized linear matroid intersection. |
| `game/` | Nim and nimber arithmetic, classic impartial games, partisan outcomes, DAG minimax, Sprague-Grundy numbers, and retrograde directed-game analysis. |
| `geometry/` | 2D geometry with built-in or exact rational coordinates, [points carrying indices or other metadata](docs/geometry/point.md#points-with-metadata), lines, rays, segments, Manhattan segment intersections, perpendicular bisectors, [polygons and scalar multiplication](docs/geometry/polygon.md), [convex polygon queries, Minkowski addition, and scalar multiplication](docs/geometry/convex_polygon.md), convex decomposition, circle coverage multiplicities, circle- and rectangle-union area, convex hulls, Delaunay triangulations, Voronoi diagrams, half-plane intersection, lattice-point counting, and circles. |
| `ds/` | Categorized data structures for range queries, online/offline dynamic connectivity, dynamic sequences and trees, ordered sets, heaps, intervals, and hash tables. |
| `monoid/` | Reusable monoids for generic data structures such as `Segtree`. |
| `acted_monoid/` | Ordinary acted monoids for lazy propagation structures such as `LazySegtree`, including [range addition/range GCD](https://m1une.github.io/m1une_library/acted_monoid/range_add_range_gcd.hpp), generic range assignment/range product and combined bitwise AND/OR/XOR updates with range sums. |
| `beats_acted_monoid/` | Fallible acted monoids intended for generic Beats structures such as `SegtreeBeats`, including chmin/chmax/add and bitwise AND/OR updates with range sums. |
| `math/` | Number theory, modular arithmetic, Gaussian integers, combinatorics and partition functions, set power series and FPS/polynomials, XOR bases and bitwise transforms, matrices, exact rationals, and integer arithmetic. |
| `string/` | Z/KMP, wildcard matching, edit distance, Manacher, palindrome lexicographic rank/select, minimum rotation, Lyndon factorization, run enumeration, longest common extension/subsequence/substring, eertrees, suffix trees/automata/arrays, tries, Aho-Corasick, and string hashes. |
| `utilities/` | Fast I/O, Base64 packing for embedded numeric sequences, fixed-width 256-, 512-, and 1024-bit integers, convolution-backed arbitrary-precision integers, parsing, dice, 2D grid transforms, integer helpers, compression, random generation, and stream-ready property, constructive, and interactive stress testing. |
| `verify/` | Online Judge Verify Helper tests. |
| `docs/` | Markdown documentation for the public headers. |

### Namespace map

Namespaces intentionally do not mirror nested directories. Public APIs use one
short namespace segment after `m1une::`; nested directories are for browsing.

| Directory | Namespace |
| --- | --- |
| `convex/` | `m1une::convex` |
| `algo/` | `m1une::algo` |
| `ds/` | `m1une::ds` |
| `graph/` | `m1une::graph` |
| `graph/flow/` | `m1une::flow` |
| `graph/tree/` | `m1une::tree` |
| `math/` | `m1une::math` |
| `math/fps/` | `m1une::fps` |
| `math/matrix/` | `m1une::matrix` |
| `optimization/` | `m1une::opt` |
| `game/` | `m1une::game` |
| `geometry/`, `string/`, `matroid/`, `monoid/`, `acted_monoid/`, `beats_acted_monoid/` | Matching short top-level namespaces. |

### Algorithm categories

| Directory | Use it for |
| --- | --- |
| `algo/sequence/` | Array and sequence algorithms such as mex, interval merging, LIS, inversion count, non-adjacent exact-count selection, distinct-subsequence counting, run-length encoding, and meet-in-the-middle subset sum. |
| `algo/search/` | Search-over-answer and unimodal optimization helpers. |
| `algo/offline/` | Static Mo and Mo with point updates, CDQ divide-and-conquer, and parallel binary search. |
| `algo/enumeration/` | Enumeration helpers for combinations, permutations, bitmasks, Gray codes, and aligned segment-tree ranges. |
| `algo/dp/` | DP helpers such as knapsack and Knuth interval optimization. |

Rule of thumb: if you call a function once and use its returned result directly,
look in `algo/`. If you construct an object and then call query methods such as
`sum`, `prod`, `fold`, or `get`, look in `ds/`. Small syntax helpers and contest
plumbing live in `utilities/`.

### Convex categories

| Directory | Use it for |
| --- | --- |
| `convex/convex_hull_trick.hpp` | Monotone-slope CHT for adding lines and querying an optimum at `x`. |
| `convex/li_chao_tree.hpp` | Dynamic Li Chao tree for arbitrary line and line-segment insertion. |
| `convex/monge/` | Matrix primitives: SMAWK, monotone minima, online LARSCH, and ordered Monge/anti-Monge checks. |
| `convex/monge_transition.hpp` | Finalized-layer monotone, Monge, anti-Monge, and ordered matrix transitions. |
| `convex/monge_shortest_path.hpp` | Monge and anti-Monge forward DAG recurrences with a minimum step. |
| `convex/min_plus_convolution.hpp` | Structured sequence min-plus/max-plus convolution. |
| `convex/slope_trick.hpp` | Slope trick for maintaining convex piecewise-linear functions. |
| `convex/alien_trick.hpp` | Exact-count optimization through Lagrangian relaxation. |

For Monge optimization, start with the [algorithm selection guide](docs/convex/monge/all.md).
It explains how to express a recurrence as a matrix, choose an algorithm,
handle Monge and anti-Monge orientation, and respect DP dependencies.
Each page specifies its callback, ordering and tie rules, assumptions, and
complexity. Knuth interval optimization is in `algo/dp/knuth_optimization.hpp`
under `m1une::algo`.

### Data structure categories

| Directory | Use it for |
| --- | --- |
| `ds/dsu/` | Connectivity, component aggregation, potentials, range-parallel merging, persistent union-find, and rollback variants. |
| `ds/segtree/` | Dense and dynamic segment trees, lazy propagation, dual segment trees, generic Beats, and persistent or rollback variants. |
| `ds/range_query/` | Objects built for repeated range queries, including cumulative sums, range LIS/modes/majorities and distinct counting, Fenwick and k-d trees, and static sparse-table queries. |
| `ds/wavelet_matrix/` | Static and dynamic wavelet matrices for range order statistics, frequencies, dynamically updated weighted range sums, and multidimensional orthogonal queries. |
| `ds/dynamic_array/` | Implicit-treap sequences with insertion, deletion, reversal, aggregation, persistence, or rollback. |
| `ds/bst/` | Weight-balanced ordered sets and multisets, a fixed-universe predecessor set, a dynamic mex multiset, and persistent or rollback red-black-tree variants. |
| `ds/binary_trie/` | Binary tries for integer xor queries and optional monoid aggregates. |
| `ds/dynamic_tree/` | Link-cut trees and rake-compress trees for changing forests. |
| `ds/dynamic_connectivity/` | Online and offline connectivity under edge insertions and deletions. |
| `ds/heap/` | Double-ended and meldable priority queues. |
| `ds/deque/` | Persistent and rollback real-time double-ended queues. |
| `ds/queue/` | Persistent and rollback real-time FIFO queues. |
| `ds/stack/` | Persistent and rollback constant-time LIFO stacks. |
| `ds/interval_set/` | Disjoint interval sets and piecewise-constant interval maps with assignment, erasure, and callbacks. |
| `ds/hash_table/` | Hash maps and hash sets. |

See [`ds/README.md`](ds/README.md) for the complete header index.

## Usage

Include headers directly from the repository root and compile with C++20:

```cpp
#include "ds/segtree/segtree.hpp"
#include "monoid/add.hpp"
```

Most generic data structures are parameterized by a monoid or acted monoid, so
prefer the ready-made definitions in `monoid/`, `acted_monoid/`, and
`beats_acted_monoid/` when possible.

For readable matrix debugging with `template.hpp`, use `print_aligned(matrix)`
to right-align columns. Ordinary `print(matrix)` keeps its usual spacing.
See [Fast I/O](docs/utilities/fast_io.md) for the `FastOutput` interface.

```cpp
using Sum = m1une::monoid::Add<long long>;
m1une::ds::Segtree<Sum> seg(std::vector<long long>{1, 2, 3, 4});

seg.set(1, 10);
long long answer = seg.prod(0, 3);  // 1 + 10 + 3
```

Create a single-file submission with the expander:

```sh
python3 expander.py main.cpp > bundled.cpp
```

Each inlined library header is annotated with a link to its source file in the
GitHub repository.

The FPS convolution headers include an optional x86 AVX2 implementation. On a
judge with a strict source-size limit, omit that implementation from the bundle:

```sh
python3 expander.py --no-x86-simd main.cpp > bundled.cpp
```

The resulting source uses the scalar NTT implementation and remains portable,
but large convolutions can be slower.

To shrink an expanded submission, run the dependency-free compressor. It removes
comments and redundant whitespace, shortens file-owned variables, fields, types,
namespaces, and unqualified functions, and introduces profitable short aliases
for builtin types, namespaces, and standard templates such as `std::vector` and
`std::pair`:

```sh
python3 compressor.py bundled.cpp -o submission.cpp --stats
```

The default aggressive mode assumes the input is a self-contained translation
unit whose names are not consumed by another file. Pass `--no-rename` to keep all
identifiers unchanged and disable generated aliases. Line-control directives
(`#line` and compiler line markers) and duplicate unconditional direct includes
are removed in both modes. The compressor
preserves the C++ preprocessing-token stream across removed whitespace, handles
comments and escaped newlines in translation-phase order, and preserves other
preprocessor directives, user-defined literals, string and character literals,
and raw strings.

For a fixed judge target with an unusually strict source-size limit, enable the
additional source-golfing pass:

```sh
python3 compressor.py bundled.cpp -o submission.cpp --extreme --stats
```

`--extreme` keeps algorithm implementations (including x86 SIMD code), but
hoists direct includes, removes `assert` and `static_assert` calls, and replaces
profitable C++ keywords with short macros. Hoisting makes conditional includes
unconditional, so use this mode only after expanding the source and only when
all of its included headers are valid on the target judge. Run and test the
ordinary build before relying on the assertion-free output.

## Contest Stress Testing

Keep your normal solution in `main.cpp`, write `brute.cpp`, and have `gen.cpp`
print one input using `Random(std::stoull(argv[1]))`. From the contest directory:

```sh
python3 /Users/Reito/Desktop/atcoder/m1une_library/stress.py --seed 42 --cases 1000
```

The runner compiles with C++23 and GCC 16 on your Mac, works with the normal
`FastInput`/`FastOutput` template, and reports mismatches, crashes, and timeouts.
Failures include input, both outputs, seeds, saved files, and a replay command.
See the [stress-testing guide](https://m1une.github.io/m1une_library/utilities/random_testing.hpp)
for a complete example, options, and the existing faster function-level helpers.

## Documentation Conventions

* Ranges are half-open: `[l, r)` includes `l` and excludes `r`.
* Indices are zero-based.
* `prod(l, r)` means "fold the values in `[l, r)` with the selected monoid".
* Lazy segment trees use acted monoids: the value monoid describes queries, and
  the operator monoid describes updates.
* Some monoids store metadata in their `value_type`. When a monoid provides
  `make(value)` or `make(value, index)`, the data structures use it automatically
  while building from a vector of another type.

## Verification

The repository is configured for `online-judge-verify-helper`. Locally, the core verification files can also be compiled with:

```sh
g++ -std=c++20 -O2 -Wall -Wextra -I. verify/ds/segtree/segtree.test.cpp
```
