# Validation of the simple stdio.h version

All 25 rewritten standalone .cpp files compiled using GCC with -std=c++11 -O2 -Wall -Wextra -pedantic -static.

681 assertions passed in the deterministic verification run (seed 20261212).

- All 25 sample cases matched expected outputs; empty input was rejected. Every source was checked for stdio.h, its own main, and absence of STL vectors, lambdas, templates, and shared project headers.
- 30 small knapsack instances were checked against exhaustive subset enumeration for both DP and FIFO branch and bound.
- 20 directed TSP instances were checked against exhaustive permutations for both DP and LC branch and bound. Returned routes and their costs were checked, including missing and zero-cost edges.
- 25 small graphs were checked by exhaustive enumeration for maximum clique and minimum vertex cover, including complement reduction equivalence.
- 15 directed nonnegative graph instances were checked for Dijkstra, Bellman-Ford and Floyd-Warshall against an independent relaxation oracle.
- Targeted checks covered empty/repeated-symbol Huffman inputs, empty LCS, zero-capacity packing, impossible coloring and Hamiltonian cycles, 8-Queens' 92 solutions, duplicate edges, parallel-edge biconnected blocks, isolated vertices, SCCs, topological cycles, negative cycles, invalid ranges, and all three supported Master-theorem cases.

Sample runs also passed through the supplied PowerShell runner. Checks are evidence for the documented models, not exhaustive proofs over every input. Exact searches remain exponential and fixed arrays impose documented limits.
