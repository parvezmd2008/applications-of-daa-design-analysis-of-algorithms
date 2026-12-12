# Applications of DAA (Design Analysis of Algorithms)

These sources use **printf, scanf, fixed-size arrays, loops, structs, and ordinary functions**. There are no vectors, STL algorithms, templates, lambdas, streams, or shared headers. Each .cpp file is a complete standalone program with its own main function. Comments explain the steps. The algorithms themselves still require recursion, DP tables, or search states where appropriate.

The .cpp extension means C++. Including stdio.h is perfectly valid in C++; it supplies the familiar C-style input and output functions. These rewritten programs compile as C++11 or later and do not use C++17 features.

## Start here

1. Open [01_min_max.cpp](src/01_min_max.cpp) for a first divide-and-conquer example.
2. Read the input format at the top of the file.
3. Open its matching file in [samples](samples).
4. Run the program and type the sample values, or pipe the sample file as shown below.

All graph vertices are numbered from 0. Use names without spaces (Camera_Bag, for example), at most 49 characters. Input comes from the keyboard; there are **no --demo, --help, or --input flags** in this simpler version. Running a program without piped data waits for you to enter the input.

## Windows: run an existing executable

Open PowerShell in this folder:

```powershell
.\bin\01_min_max.exe
```

Then type:

```text
8
24 19 31 27 18 35 22 29
```

Expected output:

```text
Minimum: 18
Maximum: 35
```

To supply a sample automatically:

```powershell
Get-Content .\samples\01_min_max.txt | .\bin\01_min_max.exe
Get-Content .\samples\05_knapsack_dp.txt | .\bin\05_knapsack_dp.exe
powershell -ExecutionPolicy Bypass -File .\run_all.ps1
```

Windows x64 executables are included and statically linked. If using Command Prompt instead of PowerShell, use `bin\01_min_max.exe < samples\01_min_max.txt`.

## Compile one file

```powershell
g++ -std=c++11 -O2 src/01_min_max.cpp -o bin/01_min_max.exe
```

Or open any .cpp file in a C++ IDE and compile it on its own. You do not need any other project source file. To rebuild everything, run `powershell -ExecutionPolicy Bypass -File .\build.ps1`. CMake is also supplied: `cmake -S . -B build`, then `cmake --build build --config Release`. Linux/macOS: `g++ -std=c++11 -O2 src/01_min_max.cpp -o min_max`, then `./min_max < samples/01_min_max.txt`.

## Algorithms and applications

| Unit | Source | Application |
|---|---|---|
| I | [01_min_max](src/01_min_max.cpp) | Sensor range monitor |
| II | [02_fractional_knapsack](src/02_fractional_knapsack.cpp) | Divisible cargo loading |
| II | [03_huffman](src/03_huffman.cpp) | Text compression demonstrator |
| II | [04_job_scheduling](src/04_job_scheduling.cpp) | Deadline-based paid task planner |
| II | [05_knapsack_dp](src/05_knapsack_dp.cpp) | Equipment packing with indivisible items |
| II | [06_tsp_dp](src/06_tsp_dp.cpp) | Small delivery tour optimizer |
| II | [07_matrix_chain](src/07_matrix_chain.cpp) | Matrix computation cost planner |
| II | [08_lcs](src/08_lcs.cpp) | Document revision similarity |
| III | [09_n_queens](src/09_n_queens.cpp) | Nonattacking placement puzzle |
| III | [10_graph_coloring](src/10_graph_coloring.cpp) | Conflict-free exam slot assignment |
| III | [11_hamiltonian_cycle](src/11_hamiltonian_cycle.cpp) | Visit-every-site inspection loop |
| III | [12_knapsack_fifo_bb](src/12_knapsack_fifo_bb.cpp) | Budget selection using FIFO branch and bound |
| III | [13_tsp_lc_bb](src/13_tsp_lc_bb.cpp) | Delivery routing using least-cost branch and bound |
| IV | [14_dfs](src/14_dfs.cpp) | Network reachability explorer |
| IV | [15_biconnected_components](src/15_biconnected_components.cpp) | Network single-point failure analyzer |
| IV | [16_strongly_connected_components](src/16_strongly_connected_components.cpp) | Mutually reachable service clusters |
| IV | [17_topological_sort](src/17_topological_sort.cpp) | Dependency-aware build planner |
| IV | [18_dijkstra](src/18_dijkstra.cpp) | Nonnegative-cost route finder |
| IV | [19_bellman_ford](src/19_bellman_ford.cpp) | Route costs with credits and negative edges |
| IV | [20_floyd_warshall](src/20_floyd_warshall.cpp) | All-pairs travel cost table |
| V | [21_maximum_clique](src/21_maximum_clique.cpp) | Find the largest fully compatible team |
| V | [22_minimum_vertex_cover](src/22_minimum_vertex_cover.cpp) | Minimum link-monitoring station placement |
| V | [23_clique_cover_reduction](src/23_clique_cover_reduction.cpp) | Clique-to-vertex-cover reduction builder |
| I | [24_complexity_lab](src/24_complexity_lab.cpp) | Search performance and time-space trade-off lab |
| I | [25_recurrence_lab](src/25_recurrence_lab.cpp) | Divide-and-conquer work estimator |

## Details for each program

### 01_min_max

- Input: n (1..1000), then n integer sensor readings.
- Method: Divide and conquer: O(n) time, O(log n) recursion stack.
- [Sample input](samples/01_min_max.txt)

### 02_fractional_knapsack

- Input: n capacity; n lines: name weight value. n<=100; names have no spaces.
- Method: Greedy fractional knapsack; selection sort makes this version O(n^2) time and O(n) storage.
- Note: Items must be divisible. This is different from 0/1 knapsack.
- [Sample input](samples/02_fractional_knapsack.txt)

### 03_huffman

- Input: One complete line, including spaces, up to 10000 bytes.
- Method: Huffman coding with array scans: O(L + k^2 + B) time, where B is the encoded output length.
- Note: Prints bits as text, not a compressed binary file. Payload size excludes the codebook.
- [Sample input](samples/03_huffman.txt)

### 04_job_scheduling

- Input: n; n lines: name deadline profit. n<=100; every job takes one time slot.
- Method: Greedy job scheduling with selection sort: O(n^2) time, O(n) storage.
- Note: Single worker, unit-duration jobs, and nonnegative profits.
- [Sample input](samples/04_job_scheduling.txt)

### 05_knapsack_dp

- Input: n capacity; n lines: name integer_weight value. n<=100, capacity<=1000.
- Method: 0/1 dynamic programming: O(nW) time and space; pseudo-polynomial in capacity W.
- [Sample input](samples/05_knapsack_dp.txt)

### 06_tsp_dp

- Input: n (2..15); n x n directed cost matrix. Use -1 for missing edges. Depot is city 0.
- Method: Memoized subset DP: O(n^2 2^n) time, O(n 2^n) space.
- Note: Bit masks are explained in the source; they are needed to identify DP subsets efficiently.
- [Sample input](samples/06_tsp_dp.txt)

### 07_matrix_chain

- Input: n (1..100), then n+1 positive dimensions, each at most 100000.
- Method: Matrix-chain DP: O(n^3) time, O(n^2) space.
- Note: Finds the multiplication order and operation count; does not multiply actual matrices.
- [Sample input](samples/07_matrix_chain.txt)

### 08_lcs

- Input: Two complete lines, including spaces, each at most 1000 bytes.
- Method: LCS dynamic programming: O(nm) time and space.
- Note: A subsequence may skip characters; it need not be a contiguous substring.
- [Sample input](samples/08_lcs.txt)

### 09_n_queens

- Input: Board size n (1..12). Enter 8 for the syllabus 8-Queens problem.
- Method: Backtracking with a simple earlier-row safety scan; exponential search, O(n) auxiliary space.
- Note: This models the queen-placement constraint puzzle.
- [Sample input](samples/09_n_queens.txt)

### 10_graph_coloring

- Input: n m slots (n<=20); m undirected exam-conflict edges u v.
- Method: Graph-coloring backtracking: O(n k^n) conservative time bound, O(n^2) graph storage.
- Note: Finds a valid assignment for the supplied slot count; does not minimize slots.
- [Sample input](samples/10_graph_coloring.txt)

### 11_hamiltonian_cycle

- Input: n m (3<=n<=12); m undirected road edges u v.
- Method: Hamiltonian-cycle backtracking: O(n!) search time, O(n^2) graph storage.
- Note: Finds a valid cycle, not a minimum-cost cycle.
- [Sample input](samples/11_hamiltonian_cycle.txt)

### 12_knapsack_fifo_bb

- Input: n capacity; n lines: name positive_integer_weight value. n<=20; capacity<=1000000.
- Method: FIFO branch and bound with fractional upper bounds: exponential worst case; bounded array queue.
- Note: Stops with an explicit error if 100000 live states are exceeded, rather than returning an unverified optimum.
- [Sample input](samples/12_knapsack_fifo_bb.txt)

### 13_tsp_lc_bb

- Input: n (2..10); n x n directed nonnegative cost matrix, -1 for missing edges. Depot is 0.
- Method: LC branch and bound; factorial search in the worst case. Selecting a live state scans the waiting array.
- Note: At most 100000 live states. Hitting the limit reports an error, not an unverified optimum.
- [Sample input](samples/13_tsp_lc_bb.txt)

### 14_dfs

- Input: n m start (n<=100); m undirected edges u v.
- Method: Recursive DFS using an adjacency matrix: O(V^2 + E) time and O(V^2) storage.
- [Sample input](samples/14_dfs.txt)

### 15_biconnected_components

- Input: n m (n<=100, m<=1000); m undirected edges u v. Parallel edges allowed.
- Method: Tarjan DFS low-link method with an edge stack; simple edge-list scans take O(VE + V) time.
- Note: Prints vertex-biconnected blocks as edge lists; bridge edges are blocks of their own.
- [Sample input](samples/15_biconnected_components.txt)

### 16_strongly_connected_components

- Input: n m (n<=100); m directed edges u v.
- Method: Kosaraju two-pass DFS with adjacency matrices: O(V^2 + E) time, O(V^2) space.
- [Sample input](samples/16_strongly_connected_components.txt)

### 17_topological_sort

- Input: n m (n<=100); m directed edges prerequisite dependent.
- Method: DFS topological sorting with an adjacency matrix: O(V^2 + E) time, O(V^2) space.
- [Sample input](samples/17_topological_sort.txt)

### 18_dijkstra

- Input: n m source (n<=100); m directed edges from to nonnegative_cost.
- Method: Dijkstra with array-based minimum selection and an adjacency matrix: O(V^2 + E) time and O(V^2) space.
- Note: Negative costs are rejected. For an undirected road, enter both directions.
- [Sample input](samples/18_dijkstra.txt)

### 19_bellman_ford

- Input: n m source (n<=100, m<=1000); m directed edges from to signed_cost.
- Method: Bellman-Ford with array-based negative-cycle propagation: O(VE + V) time, O(V+E) storage.
- [Sample input](samples/19_bellman_ford.txt)

### 20_floyd_warshall

- Input: n m (n<=100); m directed edges from to signed_cost.
- Method: Floyd-Warshall DP: O(V^3) time, O(V^2) storage.
- Note: INF means unreachable; -INF means a negative cycle can be used on that source-to-destination route.
- [Sample input](samples/20_floyd_warshall.txt)

### 21_maximum_clique

- Input: n m (n<=25); m undirected compatibility edges u v.
- Method: Exact include/exclude backtracking with a size bound: O(n 2^n) time upper bound, O(n^2) storage.
- Note: Maximum clique is NP-hard. Its size-bounded decision version is NP-complete.
- [Sample input](samples/21_maximum_clique.txt)

### 22_minimum_vertex_cover

- Input: n m (n<=25); m undirected network edges u v.
- Method: Exact uncovered-edge branching: O((V+E) 2^V) conservative time bound, O(V+E) storage.
- Note: Minimum vertex cover is NP-hard. Its size-bounded decision version is NP-complete.
- [Sample input](samples/22_minimum_vertex_cover.txt)

### 23_clique_cover_reduction

- Input: n m k (n<=100, 0<=k<=n); m undirected edges. Produces a vertex-cover decision instance.
- Method: Polynomial clique-to-vertex-cover reduction: O(V^2 + E) time, O(V^2) storage.
- Note: Transforms a problem instance; does not solve NP-complete problems in polynomial time.
- [Sample input](samples/23_clique_cover_reduction.txt)

### 24_complexity_lab

- Input: n target, followed by n integer values. n<=2000.
- Method: Linear search O(n); selection-sort preprocessing O(n^2); binary lookup O(log n).
- Note: The average assumes a unique successful target position uniformly distributed over the array.
- [Sample input](samples/24_complexity_lab.txt)

### 25_recurrence_lab

- Input: a b p depth: T(b^d)=a*T(b^(d-1))+(b^d)^p, T(1)=1. a<=16, 2<=b<=16, p<=8, depth<=20.
- Method: Recursion-tree expansion and iterative evaluation: O(depth) arithmetic operations.
- Note: Restricted to f(n)=n^p. The Master theorem does not apply to every recurrence.
- [Sample input](samples/25_recurrence_lab.txt)

## Why some programs are still longer

Keeping the syntax simple does not remove the work an algorithm must do. For example, Huffman coding still needs a tree, dynamic programming needs tables, and branch and bound needs waiting states and bounds. Those structures are written explicitly with arrays rather than hidden inside library containers. The TSP DP program explains its bit masks in comments. All sources use a short readNumber function containing scanf and a range check. Text programs use fgets to preserve spaces. A few programs use pointers or structs where they make the steps clearer.

For easier reading, some implementations deliberately trade speed for simpler code: selection sort replaces library sorting, Dijkstra uses an array scan, DFS uses a matrix, and LC branch and bound selects a state by scanning an array. Their complexities above describe these actual implementations.

## Theory coverage

Divide and conquer, greedy methods, dynamic programming, backtracking, and branch and bound are design methods demonstrated by the problem programs. FIFO means oldest-state-first; LC means least-lower-bound-first. Greedy knapsack is interpreted as fractional knapsack.

Program 24 demonstrates best/worst/assumed-average search work and a time-space trade-off. Program 25 demonstrates iterative recurrence evaluation, expansion, recursion-tree work, and the Master theorem for its documented recurrence.

P contains decision problems solvable in polynomial time. NP contains decision problems with polynomial-time verifiable yes-certificates. NP-hard means every problem in NP can be polynomially reduced to the problem; it need not itself be a decision problem or be in NP. NP-complete means both NP-hard and in NP. Whether P=NP remains unresolved. A proposed clique can be verified by checking its vertex pairs; a proposed vertex cover by checking every edge. The clique and vertex-cover optimizers here are exact exponential algorithms. Their size-bounded decision versions are NP-complete. Program 23 demonstrates the polynomial reduction through a complement graph. These theory topics are not all separate executable algorithms.

## Limits

This is an educational collection of small command-line applications. Fixed-size arrays keep the implementation readable, so inputs must respect the limits printed in each source and above. Integer data must fit the documented ranges; malformed or unsupported input returns an error. Extra trailing input is ignored. Exact optimization searches can still take a long time; press Ctrl+C to interrupt. The two branch-and-bound programs explicitly report an error if their live-state arrays fill. They never silently discard states and claim an optimum. No network access is required, and input files are not modified. Huffman prints a bit string; matrix-chain planning prints an execution order.

See [VALIDATION.md](VALIDATION.md) for the checks on this rewritten version.
