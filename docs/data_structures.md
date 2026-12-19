---
title: Data Structures
layout: page
permalink: /data-structures.html
---

## Choosing a Data Structure

Use `m1une::ds` for repeated queries on a collection, including static
structures such as cumulative sums. For a single computation such as LIS or
an offline query order such as Mo's algorithm, see
[Algorithms](https://m1une.github.io/m1une_library/algo/all.hpp).

Start with the [range query guide](https://m1une.github.io/m1une_library/guide.html#choosing-a-range-data-structure)
to compare Fenwick trees, segment trees, sparse tables, and other options.
For historical queries, check the [version and rollback rules](https://m1une.github.io/m1une_library/guide.html#versions-and-rollback).

For changing graphs, the [connectivity guide](https://m1une.github.io/m1une_library/ds/dynamic_connectivity/all.hpp#choosing-a-connectivity-algorithm)
compares insertions, undo operations and arbitrary deletions.

### Range Updates

| Use case | Structure |
| --- | --- |
| Every update can be applied directly to a node's aggregate | [Lazy segment tree](https://m1une.github.io/m1une_library/ds/segtree/lazy_segtree.hpp) |
| An update may require descending to child nodes | [Segment tree Beats](https://m1une.github.io/m1une_library/ds/segtree/segtree_beats.hpp) |
| Keep old versions after Beats updates | [Persistent segment tree Beats](https://m1une.github.io/m1une_library/ds/segtree/persistent_segtree_beats.hpp) |
| Undo Beats updates to a saved snapshot | [Rollback segment tree Beats](https://m1une.github.io/m1une_library/ds/segtree/rollback_segtree_beats.hpp) |
| Apply range `chmin`, `chmax`, and addition with a ready-made numeric type | [ChminChmaxAddSegtree](https://m1une.github.io/m1une_library/ds/segtree/chmin_chmax_add_segtree.hpp) |

{% assign home = site.pages | where: "layout", "toppage" | first %}
{% for category in home.data.libraryCategories %}
{% assign prefix = category.name | slice: 0, 3 %}
{% if prefix == "ds/" and category.name != "ds/detail" %}
{% comment %}Verification Helper uses the path as the title for undocumented files.{% endcomment %}
{% assign headers = category.pages | where_exp: "item", "item.title != item.path" %}
{% include file_list.html files=headers title=category.name %}
{% endif %}
{% endfor %}
