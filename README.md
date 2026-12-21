# algorithms-coursework

Consolidated set of 2021 C++ (and some Assembly/C) coursework projects, originally
maintained as separate repositories. Each subdirectory is one original project,
keeping its own sources and `Makefile`; build artifacts (`*.o`, test binaries) were
excluded from this consolidation.

## Contents

| Subdirectory | Topic |
|---|---|
| `AVL_balance_factor` | AVL tree balance-factor computation |
| `Binary_Search_Tree` | Binary search tree, incl. successor queries |
| `Burrow-Wheeler_Transform` | Burrows–Wheeler transform |
| `Graph_Properties` | Graph properties (reachability/connectivity) |
| `Huffman_Coding` | Huffman coding (`compress` / `uncompress`) |
| `Suffix_Array` | Suffix array construction and lookup |
| `allCaps` | Assembly program converting a string to upper case (`gcc -g -o allcaps allcaps.s`) |
| `bloom_filter_and_min_sketch` | Bloom filter and Count-Min sketch |
| `floating_point_converter` | Floating-point conversion in C/Assembly (ARM-oriented) |
| `queue_` | Queue ADT |
| `set_ADT` | Set ADT: array list, hash table, linked list, trie, red-black tree |
| `sorting_with_vector` | Sorting with a vector-based approach |
| `spamFilter` | Hash-table-based spam filter (C) |
| `swap_by_reference` | Swapping values by reference |

## Build

Each project builds independently from its own directory:

```sh
cd <project-dir>
make        # build
make clean  # remove built artifacts
```

`allCaps` has no Makefile: `gcc -g -o allcaps allcaps.s && ./allcaps`.

## Known issues

Verified with a clean `make` on x86-64 Linux at consolidation time:

- `Binary_Search_Tree` — fails to compile: `NULL` used without `<cstddef>`/`<stddef.h>` in `BST.cpp`.
- `floating_point_converter` — Assembly targets ARM (`armv6`); does not assemble on x86-64.
- `spamFilter` — Makefile references a missing `util.o`; does not link as-is.

All other projects build cleanly. The original standalone repositories are unchanged;
this repo is a consolidation only.
