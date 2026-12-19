---
title: Dynamic Connectivity
documentation_of: ../../../ds/dynamic_connectivity/all.hpp
---

## Included Headers

| Header | Use case |
| --- | --- |
| [`ds/dynamic_connectivity/online_dynamic_connectivity.hpp`](https://m1une.github.io/m1une_library/ds/dynamic_connectivity/online_dynamic_connectivity.hpp) | Operations must be answered immediately. |
| [`ds/dynamic_connectivity/offline_dynamic_connectivity.hpp`](https://m1une.github.io/m1une_library/ds/dynamic_connectivity/offline_dynamic_connectivity.hpp) | The operation log may be processed together for faster deletion handling. |

Both structures maintain an undirected multigraph and erase edges by id.
