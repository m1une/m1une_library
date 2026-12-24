---
title: Offline Algorithms All
documentation_of: ../../../algo/offline/all.hpp
---

## Overview

`algo/offline/all.hpp` includes offline query-processing techniques. The public
namespace is `m1une::algo`.

## Included Headers

| Header | Contents |
| --- | --- |
| [`algo/offline/mo.hpp`](https://m1une.github.io/m1une_library/algo/offline/mo.hpp) | Mo's algorithm for reordering static range queries. |
| [`algo/offline/mo_with_updates.hpp`](https://m1une.github.io/m1une_library/algo/offline/mo_with_updates.hpp) | Mo's algorithm for range queries interleaved with point updates, including historical times and apply/undo callbacks. |
| [`algo/offline/parallel_binary_search.hpp`](https://m1une.github.io/m1une_library/algo/offline/parallel_binary_search.hpp) | Parallel binary search for batched monotone prefix decisions. |
| [`algo/offline/stride_additions.hpp`](https://m1une.github.io/m1une_library/algo/offline/stride_additions.hpp) | Apply a batch of additions at regularly spaced positions and return the final array. |
| [`algo/offline/cdq_divide_and_conquer.hpp`](https://m1une.github.io/m1une_library/algo/offline/cdq_divide_and_conquer.hpp) | Generic CDQ divide-and-conquer recursion helper. |
