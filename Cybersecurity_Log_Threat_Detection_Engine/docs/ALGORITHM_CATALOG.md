# DAA Algorithm Catalog and Complexity Notes

Complexities below describe standard implementations and assume conventional RAM models. Some constraints/representations are called out where they matter.

| Syllabus topic | Implementation / use | Time | Auxiliary space / constraint |
|---|---|---:|---:|
| Merge Sort | `mergeSort` and alert priority sort | O(n log n) | O(n), stable |
| Quick Sort | `quickSort`, benchmark comparison | Average O(n log n), worst O(n²) | Average O(log n), worst O(n) recursion; median-of-three pivot |
| Iterative Binary Search | `binarySearchIterative` | O(log n) | O(1); sorted input required |
| Recursive Binary Search | `binarySearchRecursive` | O(log n) | O(log n) recursion |
| Maximum subarray | Divide-and-conquer crossing-sum method | O(n log n) | O(log n) recursion |
| Fast powering | Exponentiation by squaring; optional modulus | O(log e) | O(1) |
| Celebrity | Candidate elimination + verification | O(n) | O(1), square acquaintance matrix |
| Classical matrix multiplication | `classicalMultiply` | O(n³) | O(n²) output |
| Strassen multiplication | Recursion with zero-padding to power of two | O(n^log₂7) asymptotically | O(n²) plus recursive temporaries; cutoff 32 |
| Activity selection | Earliest-finish-time greedy | O(n log n) including sort | O(n) output |
| Interval partitioning | Min-heap of current room finish times | O(n log n) | O(n) heap |
| Huffman coding | Min-priority-queue tree construction | O(k log k) | O(k), k unique symbols |
| Dijkstra | Directed weighted graph with non-negative costs | O((V+E) log V) | O(V+E) |
| Prim MST | Undirected weighted graph with min-heap | O(E log V) | O(V+E) |
| Kruskal MST | Edge sort + disjoint set union | O(E log E) | O(V) DSU plus edges |
| 0/1 Knapsack | One-dimensional DP | O(nW) | O(W) |
| Matrix-chain multiplication | Interval DP | O(n³) | O(n²) |
| LCS | Two-row dynamic programming | O(mn) | O(n) |
| Optimal BST | Successful-frequency interval DP | O(n³) | O(n²); successful frequencies only |
| Bellman–Ford | Repeated edge relaxation + negative cycle check | O(VE) | O(V) |
| Floyd–Warshall | All-pairs shortest path | O(V³) | O(V²) |
| Bounded TSP | Held–Karp subset DP | O(n² 2^n) | O(n 2^n); n ≤ 15 |
| N-Queens | Backtracking with column/diagonal masks | O(n!) upper bound | O(n) recursion plus solutions |
| Subset sum | Boolean 1D DP | O(nT) | O(T); non-negative values
| Subset sum backtracking | Include/exclude recursion with suffix-sum pruning | O(2^n) worst case | O(n) recursion; non-negative values |
| Branch-and-bound | FIFO, LIFO, and least-cost (negative fractional upper-bound) traversal for 0/1 knapsack | Exponential worst case | Exponential worst case |
| Ford–Fulkerson | BFS augmenting paths (Edmonds–Karp variant) | O(VE²) | O(V²) capacity/residual matrices |
| Bipartite matching | DFS augmenting-path algorithm | O(VE) | O(V) matching/visited state |
| Chinese Remainder Theorem | Generalized CRT with gcd consistency check | O(k log M) arithmetic operations | O(1), 64-bit overflow checked |
| Naive matching | Direct alignment scan | O(nm) worst case | O(1) excluding output |
| Rabin–Karp | Rolling hash with verification | Expected O(n+m), worst O(nm) | O(1) excluding output |
| Finite automaton | 256-character transition table | O(256m+n) | O(256m) |
| KMP | Prefix/failure function | O(n+m) | O(m) |

## Important interpretation

The complete DAA library is supplied as reusable implementations. The security-product workflow directly integrates event ingestion, signature matching, rule correlation, alert sorting/search, and Dijkstra analysis. Other algorithms are included as syllabus utilities, in the DAA showcase/test layer, not represented as a production security capability. In the defence, distinguish implemented library coverage from the modules actually integrated into the threat-detection workflow.
