---
layout: page
permalink: /data-structures.html
title: Data Structures
---

## Choosing a Data Structure

Use `m1une::ds` for repeated queries on a collection, including static
structures such as cumulative sums. For a single computation such as LIS or
an offline query order such as Mo's algorithm, see
[Algorithms](https://m1une.github.io/m1une_library/algo/all.hpp).

Start with the [range query guide](https://m1une.github.io/m1une_library/guide.html#choosing-a-range-data-structure)
to compare Fenwick trees, segment trees, sparse tables, and other options.
For static minima and their first positions, [Linear RMQ](https://m1une.github.io/m1une_library/ds/range_query/linear_rmq.hpp) uses linear space.
For historical queries, check the [version and rollback rules](https://m1une.github.io/m1une_library/guide.html#versions-and-rollback).

For changing graphs, the [connectivity guide](https://m1une.github.io/m1une_library/ds/dynamic_connectivity/all.hpp#choosing-a-connectivity-algorithm)
compares insertions, undo operations and arbitrary deletions.

### Tree queries

| What changes? | Structure |
| --- | --- |
| Path and subtree updates on a fixed tree, including per-query roots | [LazyTreePathProduct](https://m1une.github.io/m1une_library/graph/tree/lazy_path_product.hpp) |
| The root changes on a fixed tree | [Lca](https://m1une.github.io/m1une_library/graph/tree/lca.hpp#changing-the-root) for LCA, parents and subtree ranges |
| Edges change and updates affect a whole component or one side of an edge | [EulerTourTree](https://m1une.github.io/m1une_library/ds/dynamic_tree/euler_tour_tree.hpp) |
| Edges change and updates affect paths | [LazyPathLinkCutTree](https://m1une.github.io/m1une_library/ds/dynamic_tree/lazy_path_link_cut_tree.hpp) |
| Edges change and both path updates and rooted subtree queries are needed with a commutative group | [LazyLinkCutTree](https://m1une.github.io/m1une_library/ds/dynamic_tree/lazy_link_cut_tree.hpp) |

### Range queries and versions

| Use case | Structure |
| --- | --- |
| Online point additions and rectangle sums | [DenseFenwickTree2D](https://m1une.github.io/m1une_library/ds/range_query/dense_fenwick_tree_2d.hpp) for a full board or [FenwickTree2D](https://m1une.github.io/m1une_library/ds/range_query/fenwick_tree_2d.hpp) for registered coordinates |
| Range addition and range sum | [Range-add Fenwick tree](https://m1une.github.io/m1une_library/ds/range_query/range_add_fenwick_tree.hpp) |
| First missing nonnegative integer in a fixed array interval | [Static range mex](https://m1une.github.io/m1une_library/ds/range_query/static_range_mex.hpp) |
| Select by rank across prefix histograms or branch from an earlier histogram | [Persistent frequency segment tree](https://m1une.github.io/m1une_library/ds/segtree/persistent_frequency_segtree.hpp) |
| Query XOR extrema and ranks in an array interval or branch from an old multiset | [Persistent binary trie](https://m1une.github.io/m1une_library/ds/binary_trie/persistent_binary_trie.hpp) |
| Apply events during specified time intervals with rollback | [Segment tree over time](https://m1une.github.io/m1une_library/ds/segtree/segment_tree_over_time.hpp) |
| Test the active graph for odd cycles after edge updates | [Offline dynamic bipartiteness](https://m1une.github.io/m1une_library/ds/dynamic_connectivity/offline_dynamic_bipartiteness.hpp) |

### Range Updates

| Use case | Structure |
| --- | --- |
| Add `a*i + b` on an interval and find its minimum or leftmost minimizer | [RangeLinearAddRangeMin](https://m1une.github.io/m1une_library/ds/range_query/range_linear_add_range_min.hpp) |
| Activate known coordinates online and apply rectangle updates or aggregates | [LazyKdTree](https://m1une.github.io/m1une_library/ds/range_query/lazy_kd_tree.hpp) |
| Every update can be applied directly to a node's aggregate | [Lazy segment tree](https://m1une.github.io/m1une_library/ds/segtree/lazy_segtree.hpp) |
| An update may require descending to child nodes | [Segment tree Beats](https://m1une.github.io/m1une_library/ds/segtree/segtree_beats.hpp) |
| Keep old versions after Beats updates | [Persistent segment tree Beats](https://m1une.github.io/m1une_library/ds/segtree/persistent_segtree_beats.hpp) |
| Undo Beats updates to a saved snapshot | [Rollback segment tree Beats](https://m1une.github.io/m1une_library/ds/segtree/rollback_segtree_beats.hpp) |
| Apply range `chmin`, `chmax`, and addition with a ready-made numeric type | [ChminChmaxAddSegtree](https://m1une.github.io/m1une_library/ds/segtree/chmin_chmax_add_segtree.hpp) |

### Choosing a Wavelet Matrix

| Sequence and updates | Queries | Structure |
| --- | --- | --- |
| Static integral keys | Ranks, frequencies and order statistics | [WaveletMatrix](https://m1une.github.io/m1une_library/ds/wavelet_matrix/wavelet_matrix.hpp) |
| Static integral keys and weights | Also sum by key interval or rank | [WaveletMatrixSum](https://m1une.github.io/m1une_library/ds/wavelet_matrix/wavelet_matrix_sum.hpp) |
| Fixed positions, ordered keys registered per position, online key and weight changes | Counts, order statistics, sums and minimum counts to reach a weight | [OfflinePointUpdateWaveletMatrixSum](https://m1une.github.io/m1une_library/ds/wavelet_matrix/offline_point_update_wavelet_matrix_sum.hpp) |
| Integral keys, arbitrary assignments, insertions and erasures | Ranks, frequencies and order statistics | [DynamicWaveletMatrix](https://m1une.github.io/m1une_library/ds/wavelet_matrix/dynamic_wavelet_matrix.hpp) |
| Dynamic integral keys with independent weights | Also sum by key interval or rank | [DynamicWaveletMatrixSum](https://m1une.github.io/m1une_library/ds/wavelet_matrix/dynamic_wavelet_matrix_sum.hpp) |
| Static points with repeated coordinates allowed | Count points in a rectangle | [StaticRectangleCount](https://m1une.github.io/m1une_library/ds/range_query/static_rectangle_count.hpp) |
| Static weighted points | Count points or sum weights in a rectangle | [StaticRectangleSum](https://m1une.github.io/m1une_library/ds/range_query/static_rectangle_sum.hpp) |
| Static sequence of ordered pairs | Filter by index and first coordinate, count or select by second coordinate | [WaveletMatrix2D](https://m1une.github.io/m1une_library/ds/wavelet_matrix/wavelet_matrix_2d.hpp) |

For fixed positions, estimate memory from the number of distinct
(position, key) pairs. Only possible keys need registration. Weights,
query bounds and operation order can depend on earlier answers. Use a
dynamic variant when new keys can arrive without warning or positions
can shift.

{% assign home = site.pages | where: "layout", "toppage" | first %}
{% for category in home.data.libraryCategories %}
{% assign prefix = category.name | slice: 0, 3 %}
{% if prefix == "ds/" and category.name != "ds/detail" %}
{% comment %}Verification Helper uses the path as the title for undocumented files.{% endcomment %}
{% assign headers = category.pages | where_exp: "item", "item.title != item.path" %}
{% include file_list.html files=headers title=category.name %}
{% endif %}
{% endfor %}
